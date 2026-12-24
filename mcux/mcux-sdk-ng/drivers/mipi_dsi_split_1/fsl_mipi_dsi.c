/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_mipi_dsi.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Component ID definition, used by tools. */
#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "platform.drivers.mipi_dsi_1"
#endif

/* The timeout cycles to wait for DSI state machine idle. */
#ifndef FSL_MIPI_DSI_IDLE_TIMEOUT
#define FSL_MIPI_DSI_IDLE_TIMEOUT 0x1000U
#endif

/* PLL CN should be in the range of 1 to 32. */
#define DSI_DPHY_PLL_CN_MIN 1U
#define DSI_DPHY_PLL_CN_MAX 32U

/* PLL refClk / CN should be in the range of 24M to 30M. */
#define DSI_DPHY_PLL_REFCLK_CN_MIN 24000000U
#define DSI_DPHY_PLL_REFCLK_CN_MAX 50000000U

/* PLL CM should be in the range of 16 to 255. */
#define DSI_DPHY_PLL_CM_MIN 16U
#define DSI_DPHY_PLL_CM_MAX 255U

#define PKT_CONTROL_WORD_COUNT(wc)  ((uint32_t)(wc) << 0U)
#define PKT_CONTROL_VC(vc)          ((uint32_t)(vc) << 16U)
#define PKT_CONTROL_HEADER_TYPE(ht) ((uint32_t)(ht) << 18U)
#define PKT_CONTROL_HS_MASK         (1UL << 24U)
#define PKT_CONTROL_BTA_MASK        (1UL << 25U)
#define PKT_CONTROL_BTA_ONLY_MASK   (1UL << 26U)

/* Macro used for D-PHY timing setting. */
#define DSI_TCLK_ZERO_BYTE_CLK_BASE        5U
#define DSI_THS_ZERO_BYTE_CLK_BASE         6U
#define DSI_TCLK_PREPARE_HALF_ESC_CLK_BASE 2U
#define DSI_THS_PREPARE_HALF_ESC_CLK_BASE  2U
#define DSI_TCLK_PREPARE_HALF_ESC_CLK_MAX  5U
#define DSI_THS_PREPARE_HALF_ESC_CLK_MAX   5U
#define DSI_TCLK_SETTLE_RX_ESC_CLK_BASE    2U
#define DSI_THS_SETTLE_RX_ESC_CLK_BASE     3U

/* Convert ns to byte clock. */
#define DSI_NS_TO_BYTE_CLK(ns, byte_clk_khz) ((ns) * (byte_clk_khz) / 1000000U)
/* Convert ns+UI to byte clock. */
#define DSI_NS_UI_TO_BYTE_CLK(ns, UI, byte_clk_khz) ((((ns) * (byte_clk_khz)) + ((UI)*125000U)) / 1000000U)

#define DSI_INT_STATUS_TRIGGER_MASK \
    ((uint32_t)(kDSI_HostResetTriggerReceived | kDSI_HostTearTriggerReceived | \
     kDSI_HostAckTriggerReceived | kDSI_HostTearFailTriggerReceived))
#define DSI_INT_STATUS_ERROR_REPORT_MASK \
    ((uint32_t)(kDSI_HostSoTError | kDSI_HostSoTSyncError | kDSI_HostEoTSyncError | \
        kDSI_HostEscEntryCmdError | kDSI_HostLpTxSyncError | kDSI_HostPeriphToError | \
        kDSI_HostFalseControlError | kDSI_HostContentionError))
#define DSI_INT_STATUS_INVALID_MASK \
    ((uint32_t)(kDSI_HostInvalidDataTypeError | kDSI_HostInvalidVcIdError |kDSI_HostInvalidTxLengthError))

/*! @brief Typedef for MIPI DSI interrupt handler. */
typedef void (*dsi_isr_t)(const MIPI_DSI_Type *base, dsi_handle_t *handle);

typedef union
{
    dsi_config_t _host_config; /* 5 words long */
    uint32_t _u32;
} dsi_reg32_convert_t;

/*******************************************************************************
 * Variables
 ******************************************************************************/
/* Array of DSI IRQ number. */
static const IRQn_Type s_dsiIRQ[] = DSI2_HOST_IRQS;
/*! @brief Pointers to MIPI DSI bases for each instance. */
static DSI2_HOST_Type *const s_dsiBases[] = DSI2_HOST_BASE_PTRS;
/*! @brief MIPI DSI internal handle pointer array */
static dsi_handle_t *s_dsiHandle[ARRAY_SIZE(s_dsiBases)];
/*! @brief Pointer to IRQ handler. */
static dsi_isr_t s_dsiIsr;

#if !(defined(FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL) && FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL)
/*! @brief Pointers to MIPI DSI clocks for each instance. */
static const clock_ip_name_t s_dsiClocks[] = DSI2_HOST_CLOCKS;
#endif /* FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL */

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
/*!
 * @brief Get the MIPI DSI controller instance from peripheral base address.
 *
 * @param base MIPI DSI peripheral base address.
 * @return MIPI DSI instance.
 */
static uint32_t DSI_GetInstance(const MIPI_DSI_Type *base);

/*!
 * @brief Convert the D-PHY PLL CN to the value could be set to register.
 *
 * @param cn The CN value.
 * @return The register value.
 */
static uint8_t DSI_EncodeDphyPllCn(uint8_t cn);

/*!
 * @brief Calculate the D-PHY PLL dividers to generate the desired output frequency.
 *
 * Calculate the PLL dividers to generate the most close desired output PLL frequency.
 *
 * txHsBitClk_Hz = refClkFreq_Hz * CM / (CN * CO).
 * CM: 16 ~ 255
 * CN: 1 ~ 32
 * CO: 1, 2, 4, 8, 16, 32
 *
 * @param cn The CN value, convert using @ref DSI_EncodeDphyPllCn before setting to register.
 * @param cm The CM value, could set to register directly.
 * @param co The CO value, could set to register directly.
 * @param refClkFreq_Hz The D-PHY input reference clock frequency (REF_CLK).
 * @param desiredOutFreq_Hz Desired PLL output frequency.
 * @return The actually output frequency using the returned dividers. If could not
 * find suitable dividers, return 0.
 */
static uint32_t DSI_DphyGetPllDivider(
    uint32_t *cn, uint32_t *cm, uint32_t *co, uint32_t refClkFreq_Hz, uint32_t desiredOutFreq_Hz);

/*!
 * @brief Clear the RX FIFO.
 *
 * @param base MIPI DSI peripheral base address.
 */
static void DSI_ApbClearRxFifo(const MIPI_DSI_Type *base);

/*!
 * @brief Disable video mode, if currently enabled, before an APB transfer.
 *
 * An APB (command-mode) packet transfer must not run while the DPI video
 * interface is actively streaming, so callers disable it here immediately
 * before starting a transfer, and restore it with @ref DSI_RestoreVideoMode
 * once that transfer completes.
 *
 * @param base MIPI DSI peripheral base address.
 * @return true if video mode was enabled (and has now been disabled), false
   if it was already disabled.
 */
static bool DSI_DisableVideoModeForApbTransfer(const MIPI_DSI_Type *base);

/*!
 * @brief Re-enable video mode after an APB transfer, if it was disabled for it.
 *
 * @param base MIPI DSI peripheral base address.
 * @param videoModeWasEnabled The return value of the @ref DSI_DisableVideoModeForApbTransfer
   call made before the transfer that has now completed.
 */
static void DSI_RestoreVideoMode(const MIPI_DSI_Type *base, bool videoModeWasEnabled);

/*!
 * @brief Handle the DSI transfer result.
 *
 * @param base MIPI DSI peripheral base address.
 * @param xfer The transfer definition.
 * @param intFlags Interrupt flags.
 * @retval kStatus_Success No error happens.
 * @retval kStatus_Timeout Hardware timeout detected.
 * @retval kStatus_DSI_RxDataError RX data error.
 * @retval kStatus_DSI_ErrorReportReceived Error Report packet received.
 * @retval kStatus_DSI_Invalid The transmission is invalid.
 * @retval kStatus_Fail Transfer failed for other reasons.
 */
static status_t DSI_HandleResult(const MIPI_DSI_Type *base,
                                 uint32_t intFlags,
                                 dsi_transfer_t *xfer);

/*!
 * @brief Prepare for the DSI APB transfer.
 *
 * This function fills TX data to DSI TX FIFO and sets the packet control
 * register. Packet transfer could start using @ref DSI_SendApbPacket after
 * this function.
 *
 * @param base MIPI DSI peripheral base address.
 * @param xfer The transfer definition.
 * @retval kStatus_Success It is ready to start transfer.
 * @retval kStatus_DSI_NotSupported The transfer format is not supported.
 */
static status_t DSI_PrepareApbTransfer(const MIPI_DSI_Type *base, dsi_transfer_t *xfer);

/*!
 * @brief Convert time from nano-second to count of byte clock.
 *
 * @param ns Time in nano-second.
 * @param byteclk_khz Byte clock frequency in kHz.
 * @return Time in byte clock.
 */
static uint32_t DSI_NsToByteClk(uint32_t ns, uint32_t byteclk_khz)
{
    return (ns * byteclk_khz) / 1000000UL;
}

/*!
 * @brief Convert the time to count of byte clock.
 *
 * The time is the sum of nano-second specified by ns and count of UI.
 *
 * @param ns Time in nano-second.
 * @param UI Count of UI.
 * @param byteclk_khz Byte clock frequency in kHz.
 * @return Time in byte clock.
 */
static uint32_t DSI_NsUiToByteClk(uint32_t ns, uint32_t UI, uint32_t byteclk_khz)
{
    return ((ns * byteclk_khz) + (UI * 125000UL)) / 1000000UL;
}

/*******************************************************************************
 * Code
 ******************************************************************************/

static uint32_t DSI_GetInstance(const MIPI_DSI_Type *base)
{
    uint32_t instance;

    /* Find the instance index from base address mappings. */
    for (instance = 0; instance < ARRAY_SIZE(s_dsiBases); instance++)
    {
        if (MSDK_REG_NONSECURE_ADDR(s_dsiBases[instance]) == MSDK_REG_NONSECURE_ADDR(base->host))
        {
            break;
        }
    }

    assert(instance < ARRAY_SIZE(s_dsiBases));

    return instance;
}

static uint8_t DSI_EncodeDphyPllCn(uint8_t cn)
{
    uint8_t ret = 0U;

    assert((cn >= 1U) && (cn <= 32U));

    if (1U == cn)
    {
        ret = 0x1FU;
    }
    else
    {
        ret = (uint8_t)((0x65BD44E0UL >> ((uint32_t)cn - 2U)) & 0x1FU);
    }

    return ret;
}

static uint32_t DSI_DphyGetPllDivider(
    uint32_t *cn, uint32_t *cm, uint32_t *co, uint32_t refClkFreq_Hz, uint32_t desiredOutFreq_Hz)
{
    uint32_t cnCur;
    uint32_t cmCur;
    uint32_t coShiftCur;
    uint32_t pllFreqCur;
    uint32_t diffCur;
    uint32_t vcoFreq;
    uint32_t refClk_CN;
    uint32_t diff             = 0xFFFFFFFFU;
    uint32_t pllFreqCandidate = 0U;

    /* CO available values are 1, 2, 4, 8, 16, 32, so the shift values are 0, 1, 2, 3, 4, 5.  */
    for (coShiftCur = 0U; coShiftCur <= 5U; coShiftCur++)
    {
        /* Desired VCO output frequency. */
        vcoFreq = desiredOutFreq_Hz << coShiftCur;

        /* If desired VCO output frequency is too small, try larger CO value. */
        if (vcoFreq < DSI_DPHY_PLL_VCO_MIN)
        {
            continue;
        }

        /* If desired VCO output frequency is too large, search finished. */
        if (vcoFreq > DSI_DPHY_PLL_VCO_MAX)
        {
            break;
        }

        /* Now search the best CN and CM to generate disired VCO output frequency. */
        for (cnCur = DSI_DPHY_PLL_CN_MIN; cnCur <= DSI_DPHY_PLL_CN_MAX; cnCur++)
        {
            /* REF_CLK / CN. */
            refClk_CN = refClkFreq_Hz / cnCur;

            /* If desired REF_CLK / CN frequency is too large, try larger CN value. */
            if (refClk_CN > DSI_DPHY_PLL_REFCLK_CN_MAX)
            {
                continue;
            }

            /* If desired REF_CLK / CN frequency is too small, stop search. */
            if (refClk_CN < DSI_DPHY_PLL_REFCLK_CN_MIN)
            {
                break;
            }

            /* Get the CM most close. */
            cmCur = (vcoFreq + (refClk_CN / 2U)) / refClk_CN;

            /* If calculated value is (DSI_DPHY_PLL_CM_MAX + 1), use DSI_DPHY_PLL_CM_MAX. */
            if ((DSI_DPHY_PLL_CM_MAX + 1U) == cmCur)
            {
                cmCur = DSI_DPHY_PLL_CM_MAX;
            }

            if ((cmCur < DSI_DPHY_PLL_CM_MIN) || (cmCur > DSI_DPHY_PLL_CM_MAX))
            {
                continue;
            }

            /* Output frequency using current dividers. */
            pllFreqCur = (refClk_CN * cmCur) >> coShiftCur;

            if (pllFreqCur > desiredOutFreq_Hz)
            {
                diffCur = (pllFreqCur - desiredOutFreq_Hz);
            }
            else
            {
                diffCur = (desiredOutFreq_Hz - pllFreqCur);
            }

            /* If the dividers is better. */
            if (diffCur < diff)
            {
                diff             = diffCur;
                *cm              = cmCur;
                *cn              = cnCur;
                *co              = coShiftCur;
                pllFreqCandidate = pllFreqCur;

                /* If the output PLL frequency is exactly the disired value, return directly. */
                if (0U == diff)
                {
                    break;
                }
            }
        }

        /* If the output PLL frequency is exactly the disired value, return directly. */
        if (0U == diff)
        {
            break;
        }
    }

    return pllFreqCandidate;
}

static void DSI_ApbClearRxFifo(const MIPI_DSI_Type *base)
{
    /* Drain any residual RX packet queued from a previous transfer. */
    if (0U != (base->apb->CFG_APB_IRQ_STATUS & (uint32_t)kDSI_ApbRxPacketReceived))
    {
        uint32_t           hdr = DSI_GetRxPacketHeader(base);
        dsi_rx_data_type_t typ = DSI_GetRxPacketType(hdr);

        if ((kDSI_RxDataGenLongRdResponse == typ) || (kDSI_RxDataDcsLongRdResponse == typ))
        {
            volatile uint32_t dummy;
            uint32_t          bytes = (uint32_t)DSI_GetRxPacketWordCount(hdr);
            if (bytes > FSL_DSI_RX_MAX_PAYLOAD_BYTE)
            {
                bytes = FSL_DSI_RX_MAX_PAYLOAD_BYTE;
            }
            uint32_t words = (bytes + 3U) / 4U;
            while (words-- != 0U)
            {
                dummy = base->apb->CFG_PKT_RX_PAYLOAD;
            }
            (void)dummy;
        }
    }

    /* Clear residual RX status/error bits so the next transfer starts fresh. */
    DSI_ClearApbInterruptStatus(base,
        (uint32_t)(kDSI_ApbRxPacketReceived | kDSI_ApbRxHeaderReceived |
                   kDSI_ApbRxOverflow       | kDSI_ApbRxUnderflow));
}

static bool DSI_DisableVideoModeForApbTransfer(const MIPI_DSI_Type *base)
{
    DSI2_HOST_VID_IF_Type *dpi = base->dpi;
    bool videoModeWasEnabled = (0U != (dpi->CFG_VID_MODE & DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_ENABLE_MASK));

    if (videoModeWasEnabled)
    {
        dpi->CFG_VID_MODE &= ~DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_ENABLE_MASK;
    }

    return videoModeWasEnabled;
}

static void DSI_RestoreVideoMode(const MIPI_DSI_Type *base, bool videoModeWasEnabled)
{
    if (videoModeWasEnabled)
    {
        base->dpi->CFG_VID_MODE |= DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_ENABLE_MASK;
    }
}

/*!
 * brief Initializes an MIPI DSI with the user configuration.
 *
 * This function initializes the MIPI DSI with the configuration, it should
 * be called first before other MIPI DSI driver functions.
 *
 * param base MIPI DSI peripheral base address.
 * param config Pointer to a user-defined configuration structure.
 */
void DSI_Init(const MIPI_DSI_Type *base, const dsi_config_t *config)
{
    assert(NULL != config);
    assert(config->numLanes != 0U);
    assert(config->numLanes <= 2U);

#if !(defined(FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL) && (0 != FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL))
    (void)CLOCK_EnableClock(s_dsiClocks[DSI_GetInstance(base)]);
#endif /* FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL */

    DSI2_HOST_Type *host = base->host;

    dsi_reg32_convert_t pid;
    pid._host_config = *config;

    uint32_t configAddr = (uint32_t) & (pid._u32);

    /* First word is to configure the CFG_MODE register, containing numLanes, ppiWidth
       enableContinuousHsClk, autoInsertEoTp, disableBurst, disableCrcCheck, enableScramble
       and enable.
     */
    host->CFG_MODE = *(uint32_t *)configAddr;

    /* Next word is to configure CFG_HTX_TO_COUNT register, containing htxTo_ByteClk. */
    configAddr += 4U;
    host->CFG_HTX_TO_COUNT = *(uint32_t *)configAddr;

    /* Next word is to configure CFG_LRX_H_TO_COUNT register, containing lrxHostTo_ByteClk. */
    configAddr += 4U;
    host->CFG_LRX_H_TO_COUNT = *(uint32_t *)configAddr;

    /* Next word is to configure CFG_BTA_H_TO_COUNT register, containing btaTo_ByteClk. */
    configAddr += 4U;
    host->CFG_BTA_H_TO_COUNT = *(uint32_t *)configAddr;

    DSI_ApbClearRxFifo(base);

    /* Disable all interrupts by default, user could enable
     * the desired interrupts later.
     */
    host->PERIPH_IRQ_MASK = 0U;
    base->apb->CFG_APB_IRQ_MASK = 0U;
}

/*!
 * brief Deinitializes an MIPI DSI.
 *
 * This function should be called after all bother MIPI DSI driver functions.
 *
 * param base MIPI DSI peripheral base address.
 */
void DSI_Deinit(const MIPI_DSI_Type *base)
{
#if !(defined(FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL) && (0 != FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL))
    (void)CLOCK_DisableClock(s_dsiClocks[DSI_GetInstance(base)]);
#endif /* FSL_SDK_DISABLE_DRIVER_CLOCK_CONTROL */
}

/*!
 * brief Get the default configuration to initialize the MIPI DSI.
 *
 * The default value is:
 * code
    config->enable                = true;
    config->numLanes              = 2;
    config->enableContinuousHsClk = true;
    config->autoInsertEoTp        = true;
    config->disableBurst          = false;
    config->disableCrcCheck       = false;
    config->enableScramble        = false;
    config->htxTo_ByteClk         = 0;
    config->lrxHostTo_ByteClk     = 0;
    config->btaTo_ByteClk         = 0;
   endcode
 *
 * param config Pointer to a user-defined configuration structure.
 */
void DSI_GetDefaultConfig(dsi_config_t *config)
{
    assert(NULL != config);

    /* Initializes the configure structure to zero. */
    (void)memset(config, 0, sizeof(*config));

    config->enable                = true;
    config->numLanes              = 2;
    config->enableContinuousHsClk = false;
    config->autoInsertEoTp        = true;
    config->disableBurst          = false;
    config->disableCrcCheck       = false;
    config->enableScramble        = false;
    config->htxTo_ByteClk         = 0x100000U;
    config->lrxHostTo_ByteClk     = 0x100000U;
    config->btaTo_ByteClk         = 0x100000U;
}

/*!
 * brief Configure the DPI interface core.
 *
 * This function sets the DPI interface configuration, it should be used in
 * video mode.
 *
 * param base MIPI DSI peripheral base address.
 * param config Pointer to the DPI interface configuration.
 */
void DSI_SetDpiConfig(const MIPI_DSI_Type *base, const dsi_dpi_config_t *config)
{
    assert(NULL != config);

    DSI2_HOST_VID_IF_Type *dpi = base->dpi;

    /* Configure the timing parameters. */
    dpi->CFG_VID_HFP     = config->hfp;
    dpi->CFG_VID_HBP     = config->hbp;
    dpi->CFG_VID_HSA     = config->hsw;
    dpi->CFG_VID_VBP     = config->vbp;
    dpi->CFG_VID_VFP     = config->vfp;
    dpi->CFG_VID_VACTIVE = config->panelHeight;

    dpi->CFG_VID_PIXELS_PER_PACKET = config->pixelPerPacket;
    dpi->CFG_VID_PIXEL_PAYLOAD_SIZE = 0U; /* Not use when using one packet per line. */
    dpi->CFG_VID_PAYLOAD_PER_PACKET = 0U; /* Not use when using one packet per line. */
    dpi->CFG_VID_VSS_PAYLOAD = config->vssPayload;

    /* Disable safe mode by default. Otherwise any error of the first frame will cause the output being gated. */
    dpi->CFG_VID_SAFE_MODE = 0U;

    /* Buffer 20% pixels for each line before sending the packet to avoid underflow. */
    dpi->CFG_VID_START_DELAY = config->pixelPerPacket / 5U;

    /* Configure the CFG_VID_MODE register, containing pixelPacket,
     * virtualChannel, externalPacket, packetPerLine, videoMode, polarityFlags, bllpMode
     * overrideTimingParam, alignment and enable.
     */
    dpi->CFG_VID_MODE =
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_PIXEL_FORMAT(config->pixelPacketFormat) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_VC(config->virtualChannel) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_EXT_PKT_EN(config->externalPacket) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_PACKETS_PER_LINE(1U) | /* One packet per line */
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_VIDEO_MODE(config->videoMode) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_HSYNC_POLARITY(
            (0U != ((uint32_t)config->polarityFlags & (uint32_t)kDSI_DpiHsyncActiveHigh)) ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_VSYNC_POLARITY(
            (0U != ((uint32_t)config->polarityFlags & (uint32_t)kDSI_DpiVsyncActiveHigh)) ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_USE_NULL_PKT_BLLP(
            (0U != ((uint32_t)config->bllpMode & (uint32_t)kDSI_DpiBllpNull)) ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_V_BLLP_MODE(
            (0U != ((uint32_t)config->bllpMode & (uint32_t)kDSI_DpiBllpVerticalLowPower)) ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_H_BLLP_MODE(
            (0U != ((uint32_t)config->bllpMode & (uint32_t)kDSI_DpiBllpHorizontalLowPower)) ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_OVERRIDE(config->overrideTiming ? 1U : 0U) |
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_PIXEL_ALIGNMENT(0U) | /* Not used. */
        DSI2_HOST_VID_IF_CFG_VID_MODE_CFG_VID_ENABLE(config->enable ? 1U : 0U);
}

/*!
 * brief Configure the DBI interface core.
 *
 * This function sets the DBI interface configuration.
 *
 * param base MIPI DSI peripheral base address.
 * param config Pointer to the DBI interface configuration.
 */
void DSI_SetDbiConfig(const MIPI_DSI_Type *base, const dsi_dbi_config_t *config)
{
    assert(NULL != config);

    DSI2_HOST_DBI_IF_Type *dbi = base->dbi;

    dbi->CFG_DBI_ENABLE = config->enable ? 1U : 0U;
    dbi->CFG_DBI_HOST_VC = config->virtualChannel;
    dbi->CFG_DBI_PIXEL_FORMAT = config->format;
}

/*!
 * brief Initializes the D-PHY
 *
 * This function configures the D-PHY timing and setups the D-PHY PLL based on
 * user configuration. The configuration structure could be got by the function
 * ref DSI_GetDphyDefaultConfig.
 *
 * param base MIPI DSI peripheral base address.
 * param config Pointer to the D-PHY configuration.
 * param refClkFreq_Hz The REFCLK frequency in Hz.
 * return The actual D-PHY PLL output frequency. If could not configure the
 * PLL to the target frequency, the return value is 0.
 */
uint32_t DSI_InitDphy(const MIPI_DSI_Type *base, const dsi_dphy_config_t *config, uint32_t refClkFreq_Hz)
{
    assert(NULL != config);

    DSI2_TX_PHY_Type *dphy = base->dphy;
    DSI2_HOST_Type *host   = base->host;

    uint32_t cn = 0x0U;
    uint32_t cm = 0x0U;
    uint32_t co = 0x0U;
    uint32_t outputPllFreq;

    outputPllFreq = DSI_DphyGetPllDivider(&cn, &cm, &co, refClkFreq_Hz, config->txHsBitClk_Hz);

    /* If could not find dividers for the output PLL frequency. */
    if (0U == outputPllFreq)
    {
        return 0U;
    }

    /* Configure host controller timing. */
    host->CFG_TIMING  = DSI2_HOST_CFG_TIMING_CFG_T_CLK_GAP(config->tClkGap_ByteClk) |
                        DSI2_HOST_CFG_TIMING_CFG_TX_GAP(config->tHsExit_ByteClk) |
                        DSI2_HOST_CFG_TIMING_CFG_T_POST(config->tClkPost_ByteClk) |
                        DSI2_HOST_CFG_TIMING_CFG_T_PRE(config->tClkPre_ByteClk);
    host->CFG_TWAKEUP = config->tWakeup_EscClk;

    /* Enable clock and data lanes. */
    host->CLOCK_LANE |= DSI2_HOST_CLOCK_LANE_CFG_CLK_LANE_EN_MASK;
    host->LANE_0     |= DSI2_HOST_LANE_0_CFG_DATA_LANE_EN_LN0_MASK;
    host->LANE_1     |= DSI2_HOST_LANE_1_CFG_DATA_LANE_EN_LN1_MASK | DSI2_HOST_LANE_1_CFG_LANE1_SEL(1U);

    /* Set the DPHY parameters. */
    dphy->CFG_MIXEL_PLL = DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_CO(co) |
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_CM(cm) |
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_CN((uint32_t)DSI_EncodeDphyPllCn((uint8_t)cn)) |
                          /* Donot bypass PLL, use the cm/cn/co value for the clock generation. */
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_BYPASS_PLL(0) |
                          /* Assert LOCK_LATCH, de-asserting it is for test/characterization only).
                           * Latching keeps the MIXEL_LOCK status level stable so the lock poll
                           * below is reliable. */
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_LOCK_LATCH(1) |
                          /* Donot bypass lock, PLL LOCK signal will gate TxWordClkHS clock */
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_LOCK_BYP(0) |
                          /* Keep the PLL powered down while configuring it. */
                          DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_PD_PLL(1);

    /* Select lane 0 for physical lane 0, lane 1 for physical lane 1. */
    dphy->CFG_MIXEL_LANE_SEL = 0x2U;

    /* Powered down PLL when PHY enters ULPS. */
    dphy->CFG_MIXEL_ULPS_PLL_CTRL = 1U;

    /* Powered down PHY when PHY enters ULPS. */
    dphy->CFG_MIXEL_ULPS_PHY_CTRL = 1U;

    /* Powers down inactive lanes. */
    dphy->CFG_MIXEL_AUTO_PD_EN = 1U;

    /* Set the timing parameters. */
    dphy->CFG_MIXEL_U_PRG_HS_PREPARE   = (uint32_t)config->tHsPrepare_HalfTxEscClk - DSI_THS_PREPARE_HALF_ESC_CLK_BASE;
    dphy->CFG_MIXEL_UC_PRG_HS_PREPARE  = (uint32_t)config->tClkPrepare_HalfTxEscClk - DSI_TCLK_PREPARE_HALF_ESC_CLK_BASE;
    dphy->CFG_MIXEL_U_PRG_HS_ZERO      = (uint32_t)config->tHsZero_ByteClk - DSI_THS_ZERO_BYTE_CLK_BASE;
    dphy->CFG_MIXEL_UC_PRG_HS_ZERO     = (uint32_t)config->tClkZero_ByteClk - DSI_TCLK_ZERO_BYTE_CLK_BASE;
    dphy->CFG_MIXEL_U_PRG_HS_TRAIL     = config->tHsTrail_ByteClk;
    dphy->CFG_MIXEL_UC_PRG_HS_TRAIL    = config->tClkTrail_ByteClk;
    dphy->CFG_MIXEL_U_PRG_RXHS_SETTLE  = config->tHsSettle_RxEscClk - DSI_THS_SETTLE_RX_ESC_CLK_BASE;
    dphy->CFG_MIXEL_UC_PRG_RXHS_SETTLE = config->tClkSettle_RxEscClk - DSI_TCLK_SETTLE_RX_ESC_CLK_BASE;

    /* Program the number of active data lanes on the D-PHY. */
    dphy->CFG_MIXEL_NUM_LANES = DSI2_TX_PHY_CFG_MIXEL_NUM_LANES_CFG_MIXEL_NUM_LANES(1U);

    /* Power up the PLL now that it is fully configured, then wait for it to lock
     * before bringing up the PHY. */
    dphy->CFG_MIXEL_PLL &= ~DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_PD_PLL_MASK;

    while (0U == (dphy->CFG_MIXEL_PLL & DSI2_TX_PHY_CFG_MIXEL_PLL_MIXEL_LOCK_MASK))
    {
    }

    /* Disable PHY Power down. */
    dphy->CFG_MIXEL_PD_PHY = 0U;

    /* Wait for the initial calibration is completed. */
    while (0UL == dphy->MIXEL_PHY_INIT_DONE)
    {
    }

    return config->txHsBitClk_Hz;
}

/*!
 * brief Deinitializes the D-PHY
 *
 * Power down the D-PHY PLL and shut down D-PHY.
 *
 * param base MIPI DSI peripheral base address.
 */
void DSI_DeinitDphy(const MIPI_DSI_Type *base)
{
    /* Power down the PLL. */
    base->dphy->CFG_MIXEL_PLL |= DSI2_TX_PHY_CFG_MIXEL_PLL_CFG_MIXEL_PD_PLL_MASK;

    /* Power down the DPHY. */
    base->dphy->CFG_MIXEL_PD_PHY = 1U;
}

/*!
 * brief Get the default D-PHY configuration.
 *
 * Gets the default D-PHY configuration, the timing parameters are set according
 * to D-PHY specification. User could use the configuration directly, or change
 * some parameters according to the special device.
 *
 * param config Pointer to the D-PHY configuration.
 * param txHsBitClk_Hz High speed bit clock in Hz.
 * param txEscClk_Hz tx Esc clock in Hz.
 * param rxEscClk_Hz rx Esc clock in Hz.
 */
void DSI_GetDphyDefaultConfig(dsi_dphy_config_t *config, uint32_t txHsBitClk_Hz, uint32_t txEscClk_Hz, uint32_t rxEscClk_Hz)
{
    assert(NULL != config);

    /* Initializes the configure structure to zero. */
    (void)memset(config, 0, sizeof(*config));

    uint32_t byteClkFreq_kHz = txHsBitClk_Hz / 8U / 1000U;
    uint32_t txEscClk_kHz    = txEscClk_Hz / 1000U;
    uint32_t rxEscClk_kHz    = rxEscClk_Hz / 1000U;

    config->txHsBitClk_Hz = txHsBitClk_Hz;

    /* THS-PREPARE. 40ns+4*UI to 85ns+6*UI. */
    config->tHsPrepare_HalfTxEscClk =
        (uint8_t)(((40U * txEscClk_kHz * 2U) / 1000000U) + (4U * txEscClk_Hz * 2U / txHsBitClk_Hz) + 1U);
    if (config->tHsPrepare_HalfTxEscClk < DSI_THS_PREPARE_HALF_ESC_CLK_BASE)
    {
        config->tHsPrepare_HalfTxEscClk = DSI_THS_PREPARE_HALF_ESC_CLK_BASE;
    }
    else if (config->tHsPrepare_HalfTxEscClk > DSI_THS_PREPARE_HALF_ESC_CLK_MAX)
    {
        config->tHsPrepare_HalfTxEscClk = DSI_THS_PREPARE_HALF_ESC_CLK_MAX;
    }
    else
    {
        /* For MISRA check. */
    }

    /* TCLK-PREPARE. 38ns to 95ns. */
    config->tClkPrepare_HalfTxEscClk = (uint8_t)((38U * txEscClk_kHz * 2U) / 1000000U + 1U);
    if (config->tClkPrepare_HalfTxEscClk < DSI_TCLK_PREPARE_HALF_ESC_CLK_BASE)
    {
        config->tClkPrepare_HalfTxEscClk = DSI_TCLK_PREPARE_HALF_ESC_CLK_BASE;
    }
    else if (config->tClkPrepare_HalfTxEscClk > DSI_TCLK_PREPARE_HALF_ESC_CLK_MAX)
    {
        config->tClkPrepare_HalfTxEscClk = DSI_TCLK_PREPARE_HALF_ESC_CLK_MAX;
    }
    else
    {
        /* For MISRA check. */
    }

    /* THS-ZERO, At least 105ns+6*UI. */
    config->tHsZero_ByteClk = (uint8_t)(DSI_NsUiToByteClk(105U, 6U, byteClkFreq_kHz) + 1U);
    if (config->tHsZero_ByteClk < DSI_THS_ZERO_BYTE_CLK_BASE)
    {
        config->tHsZero_ByteClk = DSI_THS_ZERO_BYTE_CLK_BASE;
    }

    /* TCLK-ZERO, At least 262ns. */
    config->tClkZero_ByteClk = (uint8_t)(DSI_NsToByteClk(262U, byteClkFreq_kHz) + 1U);
    if (config->tClkZero_ByteClk < DSI_TCLK_ZERO_BYTE_CLK_BASE)
    {
        config->tClkZero_ByteClk = DSI_TCLK_ZERO_BYTE_CLK_BASE;
    }

    /* THS-TRAIL, 60ns+4*UI to 105ns+12UI. */
    /* Due to IP design, extra 4*UI should be added. */
    config->tHsTrail_ByteClk = (uint8_t)(DSI_NsUiToByteClk(60U, 8U, byteClkFreq_kHz) + 1U);

    /* TCLK-TRAIL, at least 60ns. */
    /* Due to IP design, extra 4*UI should be added. */
    config->tClkTrail_ByteClk = (uint8_t)(DSI_NsUiToByteClk(60U, 4U, byteClkFreq_kHz) + 1U);

    /* T-CLK-SETTLE, 95ns to 300ns for all circumstances, recomended 160ns in spec. */
    config->tClkSettle_RxEscClk = 160U * rxEscClk_kHz / 1000000U;
    if (config->tClkSettle_RxEscClk < DSI_TCLK_SETTLE_RX_ESC_CLK_BASE)
    {
        config->tClkSettle_RxEscClk = DSI_TCLK_SETTLE_RX_ESC_CLK_BASE;
    }

    /* T-HS-SETTLE, 85ns+6*UI to 145ns+10*UI */
    config->tHsSettle_RxEscClk = 85U * rxEscClk_kHz / 1000000U + 4000U * rxEscClk_kHz / txHsBitClk_Hz;
    if (config->tHsSettle_RxEscClk < DSI_THS_SETTLE_RX_ESC_CLK_BASE)
    {
        config->tHsSettle_RxEscClk = DSI_THS_SETTLE_RX_ESC_CLK_BASE;
    }

    /*
     * T_LPX + T_CLK-PREPARE + T_CLK-ZERO + T_CLK-PRE
     * T_LPX >= 50ns
     * T_CLK-PREPARE >= 38ns
     * T_CLK-ZERO >= 262ns
     * T_CLK-PRE >= 8*UI
     */
    config->tClkPre_ByteClk = (uint8_t)(DSI_NsUiToByteClk(88U, 8U, byteClkFreq_kHz) + 1U) + config->tClkZero_ByteClk;

    /*
     * T_CLK-POST + T_CLK-TRAIL
     * T_CLK-POST >= 60ns + 52*UI.
     * T_CLK-TRAIL >= 60ns
     */
    config->tClkPost_ByteClk = (uint8_t)(DSI_NsUiToByteClk(60U, 52U, byteClkFreq_kHz) + 1U) + config->tClkTrail_ByteClk;

    /* THS-EXIT in byte clock. At least 100ns. */
    config->tHsExit_ByteClk = (uint8_t)(DSI_NsToByteClk(100U, byteClkFreq_kHz) + 1U);

    /* The number of byte clock the controller waits when changing from continous clock to non-continuous clock. */
    config->tClkGap_ByteClk = 10U;

    /* T-WAKEUP. At least 1ms. */
    config->tWakeup_EscClk = (txEscClk_Hz / 1000U) + 1U;
}

/*!
 * brief Configure the APB packet to send.
 *
 * This function configures the next APB packet transfer. After configuration,
 * the packet transfer could be started with function ref DSI_SendApbPacket.
 * If the packet is long packet, Use ref DSI_WriteApbTxPayload to fill the payload
 * before start transfer.
 *
 * param base MIPI DSI peripheral base address.
 * param wordCount For long packet, this is the byte count of the payload.
 * For short packet, this is (data1 << 8) | data0.
 * param virtualChannel Virtual channel.
 * param dataType The packet data type, (DI).
 * param flags The transfer control flags, see ref _dsi_transfer_flags.
 */
void DSI_SetApbPacketControl(
    const MIPI_DSI_Type *base, uint16_t wordCount, uint8_t virtualChannel, dsi_tx_data_type_t dataType, uint8_t flags)
{
    uint32_t pktCtrl = PKT_CONTROL_WORD_COUNT(wordCount) | PKT_CONTROL_VC(virtualChannel) |
                       PKT_CONTROL_HEADER_TYPE(dataType);

    if (0U != (flags & (uint8_t)kDSI_TransferUseHighSpeed))
    {
        pktCtrl |= PKT_CONTROL_HS_MASK;
    }

    if (0U != (flags & (uint8_t)kDSI_TransferPerformBTA))
    {
        pktCtrl |= PKT_CONTROL_BTA_MASK;
    }

    base->apb->CFG_PKT_CONTROL = pktCtrl;
}

/*!
 * brief Fill the long APB packet payload.
 *
 * Write the long packet payload to TX FIFO.
 *
 * param base MIPI DSI peripheral base address.
 * param payload Pointer to the payload.
 * param payloadSize Payload size in byte.
 */
void DSI_WriteApbTxPayload(const MIPI_DSI_Type *base, const uint8_t *payload, uint16_t payloadSize)
{
    DSI_WriteApbTxPayloadExt(base, payload, payloadSize, false, 0U);
}

void DSI_WriteApbTxPayloadExt(
    const MIPI_DSI_Type *base, const uint8_t *payload, uint16_t payloadSize, bool sendDcsCmd, uint8_t dcsCmd)
{
    uint32_t firstWord;
    uint16_t i;
    uint32_t payloadSizeLocal   = (uint32_t)payloadSize;
    const uint8_t *payloadLocal = payload;

    DSI2_HOST_APB_PKT_IF_Type *apb = base->apb;

    if (sendDcsCmd)
    {
        payloadSizeLocal += 1U;
    }

    assert(payloadSizeLocal <= FSL_DSI_TX_MAX_PAYLOAD_BYTE);

    /* The first 4-byte. */
    if (sendDcsCmd)
    {
        firstWord = dcsCmd;
    }
    else
    {
        firstWord = *payloadLocal;
        payloadLocal++;
    }

    payloadSizeLocal--;

    for (i = 1U; i < 4U; i++)
    {
        if (payloadSizeLocal > 0U)
        {
            firstWord |= ((uint32_t)(*payloadLocal) << (i << 3U));
            payloadLocal++;
            payloadSizeLocal--;
        }
        else
        {
            break;
        }
    }

    apb->CFG_TX_PAYLOAD = firstWord;

    /* Write the payloadLocal to the FIFO. */
    for (i = 0; i < (payloadSizeLocal / 4U); i++)
    {
        apb->CFG_TX_PAYLOAD = ((uint32_t)payloadLocal[3] << 24U) | ((uint32_t)payloadLocal[2] << 16U) |
                          ((uint32_t)payloadLocal[1] << 8U) | payloadLocal[0];
        payloadLocal = &payloadLocal[4];
    }

    /* Write the remaining data. */
    switch (payloadSizeLocal & 0x03U)
    {
        case 3:
            apb->CFG_TX_PAYLOAD = ((uint32_t)payloadLocal[2] << 16U) | ((uint32_t)payloadLocal[1] << 8U) | payloadLocal[0];
            break;
        case 2:
            apb->CFG_TX_PAYLOAD = ((uint32_t)payloadLocal[1] << 8U) | payloadLocal[0];
            break;
        case 1:
            apb->CFG_TX_PAYLOAD = payloadLocal[0];
            break;
        default:
            /* For MISRA 2012 16.4 */
            break;
    }
}

static status_t DSI_PrepareApbTransfer(const MIPI_DSI_Type *base, dsi_transfer_t *xfer)
{
    /* The receive data size should be smaller than the RX FIFO. */
    assert(xfer->rxDataSize <= FSL_DSI_RX_MAX_PAYLOAD_BYTE);
    assert(xfer->txDataSize <= FSL_DSI_TX_MAX_PAYLOAD_BYTE);

    uint8_t txDataIndex;
    uint16_t wordCount;
    uint32_t txDataSize;
    status_t status;

    if (xfer->rxDataSize > FSL_DSI_RX_MAX_PAYLOAD_BYTE)
    {
        status = kStatus_DSI_NotSupported;
    }
    else
    {
        if (xfer->rxDataSize != 0U)
        {
            xfer->flags |= (uint8_t)kDSI_TransferPerformBTA;
        }

        /* ========================== Prepare TX. ========================== */
        /* If xfer->sendDcsCmd is true, then the DCS command is not included in the
           xfer->txData, but specified by xfer->dcsCmd.
         */
        if (xfer->sendDcsCmd)
        {
            txDataSize = (uint32_t)xfer->txDataSize + 1U;
        }
        else
        {
            txDataSize = (uint32_t)xfer->txDataSize;
        }

        /* Compute the wordCount value first. For short packets it carries
         * (data1 << 8) | data0; for long packets it is the payload byte
         * count. */
        if (txDataSize <= 2U)
        {
            if (0U == txDataSize)
            {
                wordCount = 0U;
            }
            else
            {
                txDataIndex = 0;

                if (xfer->sendDcsCmd)
                {
                    wordCount = xfer->dcsCmd;
                }
                else
                {
                    wordCount = xfer->txData[txDataIndex++];
                }

                if (2U == txDataSize)
                {
                    wordCount |= ((uint16_t)xfer->txData[txDataIndex] << 8U);
                }
            }
        }
        else
        {
            wordCount = (uint16_t)txDataSize;
        }

        /* Fill the payload FIFO BEFORE writing CFG_PKT_CONTROL, then trigger
         * CFG_SEND_PACKET. */
        if (txDataSize > 2U)
        {
            DSI_WriteApbTxPayloadExt(base, xfer->txData, xfer->txDataSize, xfer->sendDcsCmd, xfer->dcsCmd);
        }

        DSI_SetApbPacketControl(base, wordCount, xfer->virtualChannel, xfer->txDataType, xfer->flags);

        /* Clear all possible interrupt flags that were set by previous transfer. */
        DSI_ClearHostInterruptStatus(base, 0xFFFFFFU);
        DSI_ClearApbInterruptStatus(base, 0x1FFFU);

        status = kStatus_Success;
    }

    return status;
}

/*!
 * brief Read the long APB packet payload.
 *
 * Read the long packet payload from RX FIFO. This function reads directly but
 * does not check the RX FIFO status. Upper layer should make sure there are
 * available data.
 *
 * param base MIPI DSI peripheral base address.
 * param payload Pointer to the payload.
 * param payloadSize Payload size in byte.
 */
void DSI_ReadApbRxPayload(const MIPI_DSI_Type *base, uint8_t *payload, uint16_t payloadSize)
{
    uint32_t tmp;
    uint16_t i;
    uint8_t *payloadLocal = payload;

    for (i = 0; i < payloadSize / 4U; i++)
    {
        tmp             = base->apb->CFG_PKT_RX_PAYLOAD;
        payloadLocal[0] = (uint8_t)(tmp & 0xFFU);
        payloadLocal[1] = (uint8_t)((tmp >> 8U) & 0xFFU);
        payloadLocal[2] = (uint8_t)((tmp >> 16U) & 0xFFU);
        payloadLocal[3] = (uint8_t)((tmp >> 24U) & 0xFFU);
        payloadLocal    = &payloadLocal[4];
    }

    /* Read out the remaining data. */
    if (0U != (payloadSize & 0x03U))
    {
        tmp = base->apb->CFG_PKT_RX_PAYLOAD;

        for (i = 0; i < (payloadSize & 0x3U); i++)
        {
            payloadLocal[i] = (uint8_t)(tmp & 0xFFU);
            tmp >>= 8U;
        }
    }
}

/*!
 * brief APB data transfer using blocking method.
 *
 * Perform APB data transfer using blocking method. This function waits until all
 * data send or received, or timeout happens.
 *
 * param base MIPI DSI peripheral base address.
 * param xfer Pointer to the transfer structure.
 * retval kStatus_Success Data transfer finished with no error.
 * retval kStatus_Timeout Transfer failed because of timeout.
 * retval kStatus_DSI_RxDataError RX data error, user could use ref DSI_GetRxErrorStatus
 * to check the error details.
 * retval kStatus_DSI_ErrorReportReceived Error Report packet received, user could use
 *        ref DSI_GetAndClearHostStatus to check the error report status.
 * retval kStatus_DSI_NotSupported Transfer format not supported.
 * retval kStatus_DSI_Invalid The transmission is invalid.
 * retval kStatus_Fail Transfer failed for other reasons.
 */
status_t DSI_TransferBlocking(const MIPI_DSI_Type *base, dsi_transfer_t *xfer)
{
    status_t status;
    uint32_t intFlags;
    bool videoModeWasEnabled;

    DSI2_HOST_APB_PKT_IF_Type *apb = base->apb;

    /* Wait for the packet state machine to be idle. */
    while (0U != (apb->CFG_PKT_STATUS & (uint32_t)kDSI_ApbNotIdle))
    {
    }

    /* This APB transfer must not run while DPI video mode is actively
     * streaming; disable it here and restore it (if it was enabled) before
     * returning.
     */
    videoModeWasEnabled = DSI_DisableVideoModeForApbTransfer(base);

    status = DSI_PrepareApbTransfer(base, xfer);

    if (kStatus_Success == status)
    {
        DSI_SendApbPacket(base);

        /* Wait until the live CFG_PKT_STATUS reaches TxDone(bit1)=1 AND idle (bit0)=0. */
        while ((apb->CFG_PKT_STATUS & (uint32_t)(kDSI_ApbNotIdle | kDSI_ApbTxDone)) != (uint32_t)kDSI_ApbTxDone)
        {
        }

        intFlags = DSI_GetApbInterruptStatus(base);

        /* If this transfer performs receive, check for rx status. */
        if ((xfer->flags & (uint8_t)kDSI_TransferPerformBTA) != 0U)
        {
            while (true)
            {
                intFlags |= DSI_GetApbInterruptStatus(base);

                if (0U != (intFlags & (uint32_t)kDSI_ApbRxPacketReceived))
                {
                    break;
                }

                /* Check for receive timeout. */
                if (0U != (intFlags & (uint32_t)(kDSI_ApbBtaTo | kDSI_ApbLrxTo)))
                {
                    DSI_ClearApbInterruptStatus(base, intFlags);
                    status = kStatus_Timeout;
                    break;
                }
            }
        }

        if (kStatus_Timeout != status)
        {
            DSI_ClearApbInterruptStatus(base, intFlags);
            status = DSI_HandleResult(base, intFlags, xfer);
        }
    }

    DSI_RestoreVideoMode(base, videoModeWasEnabled);

    return status;
}

static status_t DSI_HandleResult(const MIPI_DSI_Type *base,
                                 uint32_t intFlags,
                                 dsi_transfer_t *xfer)
{
    uint32_t rxPktHeader;
    uint16_t actualRxByteCount;
    dsi_rx_data_type_t rxDataType;
    bool readRxDataFromPayload;
    uint32_t errFlags = DSI_GetHostInterruptStatus(base);

    DSI_ClearHostInterruptStatus(base, errFlags);

    /* If received data error. */
    if (0U != ((uint32_t)(kDSI_HostEccOneBitError | kDSI_HostEccMultiBitError | kDSI_HostCrcError) & errFlags))
    {
        return kStatus_DSI_RxDataError;
    }

    if (0U != (intFlags & (uint32_t)(kDSI_ApbBtaTo | kDSI_ApbLrxTo | kDSI_ApbHtxTo)))
    {
        return kStatus_Timeout;
    }

    /* If BTA is performed. */
    if (0U != (xfer->flags & (uint32_t)kDSI_TransferPerformBTA))
    {
        if (0U != (errFlags & DSI_INT_STATUS_ERROR_REPORT_MASK))
        {
            return kStatus_DSI_ErrorReportReceived;
        }

        if (0U != (errFlags & DSI_INT_STATUS_INVALID_MASK))
        {
            return kStatus_DSI_Invalid;
        }

        if (0U != (errFlags & kDSI_HostProtocolViolationError))
        {
            return kStatus_Fail;
        }

        if (0U != ((uint32_t)kDSI_ApbRxHeaderReceived & intFlags))
        {
            rxPktHeader = DSI_GetRxPacketHeader(base);
            rxDataType  = DSI_GetRxPacketType(rxPktHeader);

            /* If received error report. */
            if (kDSI_RxDataAckAndErrorReport == rxDataType)
            {
                return kStatus_DSI_ErrorReportReceived;
            }
            else
            {
                if ((kDSI_RxDataGenShortRdResponseOneByte == rxDataType) ||
                    (kDSI_RxDataDcsShortRdResponseOneByte == rxDataType))
                {
                    readRxDataFromPayload = false;
                    actualRxByteCount     = 1U;
                }
                else if ((kDSI_RxDataGenShortRdResponseTwoByte == rxDataType) ||
                         (kDSI_RxDataDcsShortRdResponseTwoByte == rxDataType))
                {
                    readRxDataFromPayload = false;
                    actualRxByteCount     = 2U;
                }
                else if ((kDSI_RxDataGenLongRdResponse == rxDataType) || (kDSI_RxDataDcsLongRdResponse == rxDataType))
                {
                    readRxDataFromPayload = true;
                    actualRxByteCount     = DSI_GetRxPacketWordCount(rxPktHeader);
                }
                else
                {
                    readRxDataFromPayload = false;
                    xfer->rxDataSize      = 0U;
                    actualRxByteCount     = 0U;
                }

                xfer->rxDataSize = MIN(xfer->rxDataSize, actualRxByteCount);

                if (xfer->rxDataSize > 0U)
                {
                    if (readRxDataFromPayload)
                    {
                        DSI_ReadApbRxPayload(base, xfer->rxData, xfer->rxDataSize);
                    }
                    else
                    {
                        xfer->rxData[0] = (uint8_t)(rxPktHeader & 0xFFU);

                        if (2U == xfer->rxDataSize)
                        {
                            xfer->rxData[1] = (uint8_t)((rxPktHeader >> 8U) & 0xFFU);
                        }
                    }
                }
            }
        }
    }
    return kStatus_Success;
}

/*!
 * brief Create the MIPI DSI handle.
 *
 * This function initializes the MIPI DSI handle which can be used for other transactional APIs.
 *
 * param base MIPI DSI peripheral base address.
 * param handle Handle pointer.
 * param callback Callback function.
 * param userData User data.
 */
status_t DSI_TransferCreateHandle(const MIPI_DSI_Type *base,
                                  dsi_handle_t *handle,
                                  dsi_callback_t callback,
                                  void *userData)
{
    assert(NULL != handle);

    uint32_t instance = DSI_GetInstance(base);

    /* Zero the handle */
    (void)memset(handle, 0, sizeof(*handle));

    /* Initialize the handle */
    s_dsiHandle[instance] = handle;
    handle->callback      = callback;
    handle->userData      = userData;
    handle->isBusy        = false;
    handle->dsi           = base;
    s_dsiIsr              = DSI_TransferHandleIRQ;

    /* Enable interrupt in NVIC. */
    (void)EnableIRQ(s_dsiIRQ[instance]);

    return kStatus_Success;
}

/*!
 * brief APB data transfer using interrupt method.
 *
 * Perform APB data transfer using interrupt method, when transfer finished,
 * upper layer could be informed through callback function.
 *
 * param base MIPI DSI peripheral base address.
 * param handle pointer to dsi_handle_t structure which stores the transfer state.
 * param xfer Pointer to the transfer structure.
 *
 * retval kStatus_Success Data transfer started successfully.
 * retval kStatus_DSI_Busy Failed to start transfer because DSI is busy with pervious transfer.
 * retval kStatus_DSI_NotSupported Transfer format not supported.
 */
status_t DSI_TransferNonBlocking(const MIPI_DSI_Type *base, dsi_handle_t *handle, dsi_transfer_t *xfer)
{
    status_t status;

    if (handle->isBusy)
    {
        status = kStatus_DSI_Busy;
    }
    else if (0U != (base->apb->CFG_APB_IRQ_STATUS & (uint32_t)kDSI_ApbNotIdle))
    {
        status = kStatus_DSI_Busy;
    }
    else
    {
        handle->xfer = *xfer;

        /* This APB transfer must not run while DPI video mode is actively
         * streaming; disable it here and restore it (if it was enabled) once
         * the transfer completes -- DSI_TransferHandleIRQ()/DSI_TransferAbort(),
         * or right below if it never actually starts.
         */
        handle->videoModeWasEnabled = DSI_DisableVideoModeForApbTransfer(base);

        status = DSI_PrepareApbTransfer(base, &handle->xfer);

        if (kStatus_Success == status)
        {
            DSI_SendApbPacket(base);
            handle->isBusy = true;

            /* Enable the interrupts. */
            if (0U != (handle->xfer.flags & (uint32_t)kDSI_TransferPerformBTA))
            {
                DSI_EnableHostInterrupts(
                    base, DSI_INT_STATUS_TRIGGER_MASK | DSI_INT_STATUS_ERROR_REPORT_MASK |
                    (uint32_t)(kDSI_HostEccOneBitError | kDSI_HostEccMultiBitError |
                    kDSI_HostCrcError | kDSI_HostAckTriggerReceived));
                DSI_EnableApbInterrupts(
                    base, (uint32_t)(kDSI_ApbBtaTo | kDSI_ApbLrxTo | kDSI_ApbHtxTo |
                    kDSI_ApbRxHeaderReceived | kDSI_ApbRxPacketReceived));
            }
            else
            {
                DSI_EnableApbInterrupts(base, (uint32_t)(kDSI_ApbHtxTo | kDSI_ApbTxDone));
            }
        }
        else
        {
            /* Prepare failed: no transfer starts, so nothing will restore
             * video mode later -- do it now.
             */
            DSI_RestoreVideoMode(base, handle->videoModeWasEnabled);
        }
    }

    return status;
}

/*!
 * brief Abort current APB data transfer.
 *
 * param base MIPI DSI peripheral base address.
 * param handle pointer to dsi_handle_t structure which stores the transfer state.
 */
void DSI_TransferAbort(const MIPI_DSI_Type *base, dsi_handle_t *handle)
{
    assert(NULL != handle);

    if (handle->isBusy)
    {
        /* Disable the interrupts. */
                DSI_DisableHostInterrupts(
                    base, DSI_INT_STATUS_TRIGGER_MASK | DSI_INT_STATUS_ERROR_REPORT_MASK |
                    (uint32_t)(kDSI_HostEccOneBitError | kDSI_HostEccMultiBitError |
                    kDSI_HostCrcError | kDSI_HostAckTriggerReceived));
                DSI_DisableApbInterrupts(
                    base, (uint32_t)(kDSI_ApbBtaTo | kDSI_ApbLrxTo | kDSI_ApbHtxTo |
                    kDSI_ApbRxHeaderReceived | kDSI_ApbRxPacketReceived |
                    kDSI_ApbHtxTo | kDSI_ApbTxDone));
        /* Reset transfer info. */
        (void)memset(&handle->xfer, 0, sizeof(handle->xfer));

        /* Reset the state to idle. */
        handle->isBusy = false;

        /* Restore video mode, if this transfer had disabled it. */
        DSI_RestoreVideoMode(base, handle->videoModeWasEnabled);
    }
}

/*!
 * brief Interrupt handler for the DSI.
 *
 * param base MIPI DSI peripheral base address.
 * param handle pointer to dsi_handle_t structure which stores the transfer state.
 */
void DSI_TransferHandleIRQ(const MIPI_DSI_Type *base, dsi_handle_t *handle)
{
    assert(NULL != handle);

    status_t status;
    uint32_t flags;
    uint32_t timeout;
    const MIPI_DSI_Type *dsi = handle->dsi;

    /* If no transfer in progress, return directly. */
    if (handle->isBusy)
    {
        /* Make sure the transfer is completed. */
        timeout = FSL_MIPI_DSI_IDLE_TIMEOUT;
        while (0U != (timeout--))
        {
            if (0U == (dsi->apb->CFG_APB_IRQ_STATUS & (uint32_t)kDSI_ApbNotIdle))
            {
                break;
            }
        }

        if (0U == timeout)
        {
            DSI_TransferAbort(dsi, handle);
            status = kStatus_Timeout;
        }
        else
        {
            /* Disable the interrupts. */
            DSI_DisableHostInterrupts(
                base, DSI_INT_STATUS_TRIGGER_MASK | DSI_INT_STATUS_ERROR_REPORT_MASK |
                (uint32_t)(kDSI_HostEccOneBitError | kDSI_HostEccMultiBitError |
                kDSI_HostCrcError | kDSI_HostAckTriggerReceived));
            DSI_DisableApbInterrupts(
                base, (uint32_t)(kDSI_ApbBtaTo | kDSI_ApbLrxTo | kDSI_ApbHtxTo |
                kDSI_ApbRxHeaderReceived | kDSI_ApbRxPacketReceived |
                kDSI_ApbHtxTo | kDSI_ApbTxDone));

            flags = DSI_GetApbInterruptStatus(base);
            DSI_ClearApbInterruptStatus(dsi, flags);
            status = DSI_HandleResult(dsi, flags, &handle->xfer);
            handle->isBusy = false;

            /* Restore video mode, if this transfer had disabled it. */
            DSI_RestoreVideoMode(dsi, handle->videoModeWasEnabled);
        }

        if (NULL != handle->callback)
        {
            handle->callback(dsi, handle, status, handle->userData);
        }
    }

    return;
}

#if defined(DSI2_HOST)
void MIPI_DSI_DriverIRQHandler(void);
void MIPI_DSI_DriverIRQHandler(void)
{
    /* The first parameter is not used, use the peripheral address defined in
     * handle.
     */
    s_dsiIsr(NULL, s_dsiHandle[0]);
}
#endif

void MIPI_DSI_CommonDriverIRQHandler(uint32_t instance);
void MIPI_DSI_CommonDriverIRQHandler(uint32_t instance)
{
    if (instance < ARRAY_SIZE(s_dsiBases))
    {
        s_dsiIsr(NULL, s_dsiHandle[instance]);
    }
    SDK_ISR_EXIT_BARRIER;
}
