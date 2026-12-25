/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FSL_POWER_H
#define FSL_POWER_H

#include "fsl_common.h"
#include "fsl_pmu.h"
#include "fsl_pdcon.h"
#include "fsl_memcon.h"
#include "fsl_vbatcon.h"
#include "fsl_powercon.h"

/*!
 * @addtogroup power
 * @{
 */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @name Driver version */
/*@{*/
/*! @brief power driver version 2.2.0. */
#define FSL_POWER_DRIVER_VERSION (MAKE_VERSION(2, 2, 0))
/*@}*/

/*! @brief The output does not support the requested operation. */
enum
{
    kStatus_POWER_RegulatorUnsupported = MAKE_STATUS(kStatusGroup_POWER, 91),
};

/*! @brief Logical output identity; no caller-provided peripheral address. */
typedef enum _power_regulator
{
    kPOWER_RegulatorDcdc,    /*!< On chip DCDC(VDD_CORE) regulator. */
    kPOWER_RegulatorLdo0V8,  /*!< On chip LDO_0V8 regulator. */
    kPOWER_RegulatorLdo1V8,  /*!< On chip LDO_1V8 regulator. */
    kPOWER_RegulatorLdoVdda, /*!< On chip LDO_VDDA regulator. */
    kPOWER_RegulatorLdoa,    /*!< On chip LDOA regulator. */
    kPOWER_RegulatorLdoq,    /*!< On chip LDOQ regulator. */
} power_regulator_t;

/*!
 * @brief PMU analog state - word-sized bitfield union that overlays
 *        POWERCON_SOC_CTRL.PMUCFG_ACTIVE / PMUCFG_STBY.
 *
 * Write `.word` directly to the PMUCFG register via POWERCON P-Channel.
 */
typedef union _power_pmu_state
{
    struct
    {
        uint32_t sensorTemp : 1;     /*!< bit[0]      Temperature sensor enable */
        uint32_t sensor0V8 : 1;      /*!< bit[1]      VDD_0V8 sensor enable */
        uint32_t sensor1V8 : 1;      /*!< bit[2]      VDD_1V8 sensor enable */
        uint32_t sensorVdda : 1;     /*!< bit[3]      VDDA_1V8 sensor enable */
        uint32_t sensorCore : 1;     /*!< bit[4]      VDD_CORE sensor enable */
        uint32_t sensorPmu : 1;      /*!< bit[5]      VDD_PMU sensor enable */
        uint32_t hqref : 1;          /*!< bit[6]      High-quality reference enable */
        uint32_t dcdcMode : 1;       /*!< bit[7]      DCDC mode: 0=PFM, 1=PWM */
        uint32_t ldo0V8Mode : 2;     /*!< bits[9:8]   LDO_VDD_0V8:  0=off, 1=HP, 2=LP */
        uint32_t ldo1V8Mode : 2;     /*!< bits[11:10] LDO_VDD_1V8:  0=off, 1=HP, 2=LP */
        uint32_t ldoVdda1V8Mode : 2; /*!< bits[13:12] LDO_VDDA_1V8: 0=off, 1=HP, 2=LP, 3=ULP */
        uint32_t dcdcOffPmuRet : 1;  /*!< bit[14]     DCDC off when PMU_MODE=RET/BB */
        uint32_t coreLvl : 5;        /*!< bits[19:15] VDD_CORE DAC: 0x00=0.8 V (others TBD) */
        uint32_t pmuMode : 3;        /*!< bits[22:20] PMU mode: 0=HP, 1=HP-prog, 2=LP,
                                                       3=RET, 4=BB */
        uint32_t : 9;                /*!< bits[31:23] Reserved; write as zero */
    };
    uint32_t word;                   /*!< Raw 32-bit value; write directly to PMUCFG_ACTIVE / PMUCFG_STBY */
} power_pmu_state_t;

/*! @brief CMC/SSC step operating mode. */
typedef enum _power_step_mode
{
    kPOWER_StepModeHandshake = 0U, /*!< Wait for handshake ACK (hardware reset default) */
    kPOWER_StepModeCount     = 1U, /*!< Advance after a fixed count of POWERCON clocks */
} power_step_mode_t;

/*!
 * @brief Configuration for one CMC or SSC step (sleep and wakeup directions).
 *
 * `countValue` is used only when sleepMode or wakeupMode is kPOWER_StepModeCount.
 * All steps within the same CMC/SSC block share one COUNT register - if multiple
 * steps use count mode their countValue fields MUST be identical.
 */
typedef struct _power_step_config
{
    power_step_mode_t sleepMode;  /*!< Mode for the sleep (entry) direction */
    power_step_mode_t wakeupMode; /*!< Mode for the wakeup (exit) direction */
    uint32_t countValue;          /*!< POWERCON clock cycles; ignored for Handshake mode */
} power_step_config_t;

/*!
 * @brief Step configuration for one CMC instance (5 steps).
 *
 * Each CMC instance (CMC0, CMC1, CMC2) has its own step-mode mask and COUNT register.
 * Different CMC instances may require different step modes or count values.
 */
typedef struct _power_cmc_step_config
{
    power_step_config_t busMasterLpcg; /*!< STEP1: Bus master LPCG handshake/gate */
    power_step_config_t busSlaveLpcg;  /*!< STEP2: Bus slave LPCG handshake/gate */
    power_step_config_t rootClockGate; /*!< STEP3: SS root clock gate/ungate */
    power_step_config_t clockSource;   /*!< STEP4: Clock source via P-Channel */
    power_step_config_t powerDomain;   /*!< STEP5: Power domain control (PDCON) */
} power_cmc_step_config_t;

/*!
 * @brief Init-time SoC handshake routing configuration.
 *
 * Configures the routing of root clocks and clock sources to CMC handshake
 * partners (POWERCON HSK_SEL registers) and PDCON per-domain handshake masks.
 * Pass via @ref power_policy_config_t::handshakeRouting (or NULL for POR defaults),
 * or pass directly to POWER_SetHandshakeRouting() for post-init reconfiguration.
 */
typedef struct _power_handshake_routing_config
{
    uint32_t rcgcfgHskSel;               /*!< POWERCON RCGCFG_HSK_SEL: root clock -> CMC routing. */
    uint32_t csrccfgHskSel;              /*!< POWERCON CSRCCFG_HSK_SEL: clock source -> CMC routing, word 0. */
    uint32_t csrccfgHskSel1;             /*!< POWERCON CSRCCFG_HSK_SEL1: clock source -> CMC routing, word 1. */
    pdcon_handshake_mask_t domainHsk[6]; /*!< PDCON HSKCTRL per-domain handshake mask, indexed by domain (0-5). */
} power_handshake_routing_config_t;

/*! @name Run-mode VDD_CORE DCDC set-point codes.
 *
 * These are on-chip DCDC VOUT_ADJ codes (zero = 0.8 V, otherwise 0.225 V + N x 0.025 V).
 * Run entry points accept millivolts and encode on-chip PMU/POWERCON targets internally.
 * External regulator hooks receive millivolts directly; these codes are not hook arguments.
 * @{
 */
#define POWER_PMUCFG_CORELEVEL_090V 0x1BU /*!< 0.9 V (VOUT_ADJ=27) - HP run mode. */
#define POWER_PMUCFG_CORELEVEL_080V 0U    /*!< 0.8 V (VOUT_ADJ=0) - NP / LP run mode. */
/*! @} */

/*!
 * @brief The four low-power modes `fsl_power` supports, matching `POWER_EnterSleep`/
 *        `EnterDeepSleep`/`EnterPowerDown`/`EnterDeepPowerDown`. Passed to
 *        `power_ext_regulator_hooks_t::setStandbyTarget` so a board-registered hook can tell
 *        which entry point is in progress. Not a raw PF9453 (or other PMIC) register value.
 */
typedef enum _power_low_power_mode
{
    kPOWER_Sleep         = 0U, /*!< POWER_EnterSleep() - hook is not called for this mode. */
    kPOWER_DeepSleep     = 1U, /*!< POWER_EnterDeepSleep(). */
    kPOWER_PowerDown     = 2U, /*!< POWER_EnterPowerDown(). */
    kPOWER_DeepPowerDown = 3U, /*!< POWER_EnterDeepPowerDown(). */
} power_low_power_mode_t;

/*!
 * @brief Board-supplied hooks that let an external PMIC supply VDD_CORE (and other rails the
 *        board wires to that PMIC) instead of the on-chip DCDC/LDOs. Registered via
 *        `POWER_SetExtRegulatorHooks()`. `fsl_power` has no PMIC-specific knowledge; both
 *        members are generic and board/PMIC-specific translation lives entirely in board code.
 */
typedef struct _power_ext_regulator_hooks
{
    /*!< Run-mode VDD_CORE voltage set. `voltageMv` is the requested voltage in integer millivolts.
     *   The board validates its PMIC's range and representable steps, then returns success or
     *   an explicit failure status. No on-chip DAC code is passed to this hook. */
    status_t (*setCoreVoltage)(uint32_t voltageMv);
    /*!< Low-power entry. `mode` identifies which `POWER_Enter*()` call is in progress. The
     *   board's implementation is responsible for whatever its PMIC needs at this transition
     *   (e.g. selecting a PMIC standby profile, reconfiguring other rails), and must write a
     *   board/PMIC-specific code into `*pmicModeCode` for `fsl_power` to forward to
     *   `POWERCON_SOC_CTRL->PMICCFG_STBY`'s `PMIC_MODE[1:0]` field. Return `kStatus_Success`, or
     *   a failure status that `fsl_power` treats as fatal for this transition. */
    status_t (*setStandbyTarget)(power_low_power_mode_t mode, uint8_t *pmicModeCode);
} power_ext_regulator_hooks_t;

/*! @brief Configuration passed to POWER_SetPolicy(). */
typedef struct _power_policy_config
{
    /* Per-CMC instance step configuration (RT2660-specific mapping) */
    power_cmc_step_config_t cmcCpu;  /*!< CMC0 - CPU / M85 core (COMPUTE_SS domain) */
    power_cmc_step_config_t cmcMain; /*!< CMC1 - MAIN domain (eDMA3 + eDMA5 DMA wakeup) */
    power_cmc_step_config_t cmcWake; /*!< CMC2 - WAKE domain (eDMA3 DMA wakeup) */

    /* SSC steps */
    power_step_config_t sscPmu;  /*!< SSC STEP1: PMU standby/exit via P-Channel */
    power_step_config_t sscPmic; /*!< SSC STEP2: PMIC standby/exit */

    /*!< Init-time SoC handshake routing (HSK_SEL routing and PDCON HSKCTRL).
     *   NULL = apply POR-default values (hardware reset defaults).
     *   Non-NULL = apply *handshakeRouting directly (skips internal default lookup). */
    const power_handshake_routing_config_t *handshakeRouting;
} power_policy_config_t;

/*!
 * @brief Encoded wakeup source for POWER_EnableWakeupSource() / POWER_DisableWakeupSource().
 *
 * Encoding: bits[31:28] = wakeup path; remaining bits = source index.
 *   0x0xxxxxxx : IRQ wakeup   -> CMC0 IRQ_WAKEUP_MASK  (NVIC index 0-383)
 *   0x1xxxxxxx : MAIN DMA     -> CMC1 DMA_WAKEUP_MASK  (RM wakeup source index 0-63)
 *   0x2xxxxxxx : WAKE DMA     -> CMC2 DMA_WAKEUP_MASK  (RM wakeup source index 31-43)
 *
 * DMA wakeup source index is the RM Chapter 4 peripheral index - NOT an eDMA channel number.
 * One peripheral maps to one index regardless of how many DMA request lines it uses.
 *
 * Use the named enum members for known peripherals.
 * Use the constructor macros (POWER_WAKEUP_IRQ / POWER_WAKEUP_MAIN_DMA /
 * POWER_WAKEUP_WAKE_DMA) when the source index is determined at run time.
 *
 * Wakeup sources are accumulated in SW state; POWERCON registers are written
 * inside POWER_Enter*() via the internal POWER_ApplyWakeupSources() call.
 *
 * Power-mode applicability (RT2660 domain power map):
 *   WAKE domain : Sleep, Deep Sleep, Power Down
 *   VBAT domain : Sleep, Deep Sleep, Power Down, Deep Power Down (DPD1)
 *   HSP  domain : Sleep, Deep Sleep - HSP is in PD_MAIN (on in Sleep and Deep Sleep,
 *                 off in Power Down and deeper). In Deep Sleep the functional clock is
 *                 gated, so an HSP wakeup source must use a clock-less event (e.g. the
 *                 LPUART RX active-edge, BAUD[RXEDGIE]); a clocked interrupt fires in
 *                 Sleep only.
 *   MAIN DMA (CMC1) : Sleep, Deep Sleep
 *   WAKE DMA (CMC2) : Sleep, Deep Sleep, Power Down
 */
typedef enum _power_wakeup_source
{
    /* ----------------------------------------------------------------
     * CMPT domain - CMC0 IRQ_WAKEUP_MASK (IRQn 0-24)
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_CmptCm85Cti      = CMPT__CM85_CTI_IRQn,       /*!< CMPT CM85 CTI (0) */
    kPOWER_WakeupIrq_CmptCm85EccError = CMPT__CM85_ECC_ERROR_IRQn, /*!< CMPT CM85 ECC error (3) */
    kPOWER_WakeupIrq_CmptCm85Mcm      = CMPT__CM85_MCM_IRQn,       /*!< CMPT CM85 MCM (6) */
    kPOWER_WakeupIrq_CmptTrdc         = CMPT__TRDC_MGR_IRQn,           /*!< CMPT TRDC (7) */
#if defined(MIMXRT2663_SERIES) || defined(MIMXRT2661_SERIES)
    kPOWER_WakeupIrq_CmptNpu = CMPT__NPU_IRQn,                     /*!< CMPT NPU (8) */
#endif
    kPOWER_WakeupIrq_CmptSramctl0 = CMPT__SRAMCTL_0_IRQn,          /*!< CMPT SRAMCTL0 (9) */
    kPOWER_WakeupIrq_CmptSramctl1 = CMPT__SRAMCTL_1_IRQn,          /*!< CMPT SRAMCTL1 (10) */
    kPOWER_WakeupIrq_CmptSramctl2 = CMPT__SRAMCTL_2_IRQn,          /*!< CMPT SRAMCTL2 (11) */
    kPOWER_WakeupIrq_CmptFreqme   = CMPT__FREQME_IRQn,             /*!< CMPT FREQME (16) */
    kPOWER_WakeupIrq_CmptLlc      = CMPT__LLC_IRQn,                /*!< CMPT LLC (20) */
    kPOWER_WakeupIrq_CmptDap      = CMPT__DAP_IRQn,                /*!< CMPT DAP (24) */

    /* ----------------------------------------------------------------
     * MAIN + SYSCON domain - CMC0 IRQ_WAKEUP_MASK (IRQn 25-96)
     * PD_MAIN powered in Sleep and Deep Sleep; off in Power Down and deeper.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_MainTrdc       = MAIN__TRDC_MGR_IRQn,          /*!< MAIN TRDC (25) */
    kPOWER_WakeupIrq_MainAhb2Axi    = MAIN__AHB2AXI_IRQn,       /*!< MAIN AHB2AXI bus error (26) */
    kPOWER_WakeupIrq_MainMmu        = MAIN__MMU_IRQn,           /*!< MAIN MMU (28) */
    kPOWER_WakeupIrq_MainEdma3Ch0   = MAIN__EDMA3_CH0_IRQn,     /*!< MAIN eDMA3 ch 0 IRQ (29) */
    kPOWER_WakeupIrq_MainEdma3Ch1   = MAIN__EDMA3_CH1_IRQn,     /*!< MAIN eDMA3 ch 1 IRQ (30) */
    kPOWER_WakeupIrq_MainEdma3Ch2   = MAIN__EDMA3_CH2_IRQn,     /*!< MAIN eDMA3 ch 2 IRQ (31) */
    kPOWER_WakeupIrq_MainEdma3Ch3   = MAIN__EDMA3_CH3_IRQn,     /*!< MAIN eDMA3 ch 3 IRQ (32) */
    kPOWER_WakeupIrq_MainEdma3Ch4   = MAIN__EDMA3_CH4_IRQn,     /*!< MAIN eDMA3 ch 4 IRQ (33) */
    kPOWER_WakeupIrq_MainEdma3Ch5   = MAIN__EDMA3_CH5_IRQn,     /*!< MAIN eDMA3 ch 5 IRQ (34) */
    kPOWER_WakeupIrq_MainEdma3Ch6   = MAIN__EDMA3_CH6_IRQn,     /*!< MAIN eDMA3 ch 6 IRQ (35) */
    kPOWER_WakeupIrq_MainEdma3Ch7   = MAIN__EDMA3_CH7_IRQn,     /*!< MAIN eDMA3 ch 7 IRQ (36) */
    kPOWER_WakeupIrq_MainEdma3Ch8   = MAIN__EDMA3_CH8_IRQn,     /*!< MAIN eDMA3 ch 8 IRQ (37) */
    kPOWER_WakeupIrq_MainEdma3Ch9   = MAIN__EDMA3_CH9_IRQn,     /*!< MAIN eDMA3 ch 9 IRQ (38) */
    kPOWER_WakeupIrq_MainEdma3Ch10  = MAIN__EDMA3_CH10_IRQn,    /*!< MAIN eDMA3 ch 10 IRQ (39) */
    kPOWER_WakeupIrq_MainEdma3Ch11  = MAIN__EDMA3_CH11_IRQn,    /*!< MAIN eDMA3 ch 11 IRQ (40) */
    kPOWER_WakeupIrq_MainEdma3Ch12  = MAIN__EDMA3_CH12_IRQn,    /*!< MAIN eDMA3 ch 12 IRQ (41) */
    kPOWER_WakeupIrq_MainEdma3Ch13  = MAIN__EDMA3_CH13_IRQn,    /*!< MAIN eDMA3 ch 13 IRQ (42) */
    kPOWER_WakeupIrq_MainEdma3Ch14  = MAIN__EDMA3_CH14_IRQn,    /*!< MAIN eDMA3 ch 14 IRQ (43) */
    kPOWER_WakeupIrq_MainEdma3Ch15  = MAIN__EDMA3_CH15_IRQn,    /*!< MAIN eDMA3 ch 15 IRQ (44) */
    kPOWER_WakeupIrq_MainEdma3Ch16  = MAIN__EDMA3_CH16_IRQn,    /*!< MAIN eDMA3 ch 16 IRQ (45) */
    kPOWER_WakeupIrq_MainEdma3Ch17  = MAIN__EDMA3_CH17_IRQn,    /*!< MAIN eDMA3 ch 17 IRQ (46) */
    kPOWER_WakeupIrq_MainEdma3Ch18  = MAIN__EDMA3_CH18_IRQn,    /*!< MAIN eDMA3 ch 18 IRQ (47) */
    kPOWER_WakeupIrq_MainEdma3Ch19  = MAIN__EDMA3_CH19_IRQn,    /*!< MAIN eDMA3 ch 19 IRQ (48) */
    kPOWER_WakeupIrq_MainEdma3Ch20  = MAIN__EDMA3_CH20_IRQn,    /*!< MAIN eDMA3 ch 20 IRQ (49) */
    kPOWER_WakeupIrq_MainEdma3Ch21  = MAIN__EDMA3_CH21_IRQn,    /*!< MAIN eDMA3 ch 21 IRQ (50) */
    kPOWER_WakeupIrq_MainEdma3Ch22  = MAIN__EDMA3_CH22_IRQn,    /*!< MAIN eDMA3 ch 22 IRQ (51) */
    kPOWER_WakeupIrq_MainEdma3Ch23  = MAIN__EDMA3_CH23_IRQn,    /*!< MAIN eDMA3 ch 23 IRQ (52) */
    kPOWER_WakeupIrq_MainEdma3Ch24  = MAIN__EDMA3_CH24_IRQn,    /*!< MAIN eDMA3 ch 24 IRQ (53) */
    kPOWER_WakeupIrq_MainEdma3Ch25  = MAIN__EDMA3_CH25_IRQn,    /*!< MAIN eDMA3 ch 25 IRQ (54) */
    kPOWER_WakeupIrq_MainEdma3Ch26  = MAIN__EDMA3_CH26_IRQn,    /*!< MAIN eDMA3 ch 26 IRQ (55) */
    kPOWER_WakeupIrq_MainEdma3Ch27  = MAIN__EDMA3_CH27_IRQn,    /*!< MAIN eDMA3 ch 27 IRQ (56) */
    kPOWER_WakeupIrq_MainEdma3Ch28  = MAIN__EDMA3_CH28_IRQn,    /*!< MAIN eDMA3 ch 28 IRQ (57) */
    kPOWER_WakeupIrq_MainEdma3Ch29  = MAIN__EDMA3_CH29_IRQn,    /*!< MAIN eDMA3 ch 29 IRQ (58) */
    kPOWER_WakeupIrq_MainEdma3Ch30  = MAIN__EDMA3_CH30_IRQn,    /*!< MAIN eDMA3 ch 30 IRQ (59) */
    kPOWER_WakeupIrq_MainEdma3Ch31  = MAIN__EDMA3_CH31_IRQn,    /*!< MAIN eDMA3 ch 31 IRQ (60) */
    kPOWER_WakeupIrq_MainEdma5Ch0   = MAIN__EDMA5_CH0_IRQn,     /*!< MAIN eDMA5 ch 0 IRQ (61) */
    kPOWER_WakeupIrq_MainEdma5Ch1   = MAIN__EDMA5_CH1_IRQn,     /*!< MAIN eDMA5 ch 1 IRQ (62) */
    kPOWER_WakeupIrq_MainEdma5Ch2   = MAIN__EDMA5_CH2_IRQn,     /*!< MAIN eDMA5 ch 2 IRQ (63) */
    kPOWER_WakeupIrq_MainEdma5Ch3   = MAIN__EDMA5_CH3_IRQn,     /*!< MAIN eDMA5 ch 3 IRQ (64) */
    kPOWER_WakeupIrq_MainEdma5Ch4   = MAIN__EDMA5_CH4_IRQn,     /*!< MAIN eDMA5 ch 4 IRQ (65) */
    kPOWER_WakeupIrq_MainEdma5Ch5   = MAIN__EDMA5_CH5_IRQn,     /*!< MAIN eDMA5 ch 5 IRQ (66) */
    kPOWER_WakeupIrq_MainEdma5Ch6   = MAIN__EDMA5_CH6_IRQn,     /*!< MAIN eDMA5 ch 6 IRQ (67) */
    kPOWER_WakeupIrq_MainEdma5Ch7   = MAIN__EDMA5_CH7_IRQn,     /*!< MAIN eDMA5 ch 7 IRQ (68) */
    kPOWER_WakeupIrq_MainEdma5Ch8   = MAIN__EDMA5_CH8_IRQn,     /*!< MAIN eDMA5 ch 8 IRQ (69) */
    kPOWER_WakeupIrq_MainEdma5Ch9   = MAIN__EDMA5_CH9_IRQn,     /*!< MAIN eDMA5 ch 9 IRQ (70) */
    kPOWER_WakeupIrq_MainEdma5Ch10  = MAIN__EDMA5_CH10_IRQn,    /*!< MAIN eDMA5 ch 10 IRQ (71) */
    kPOWER_WakeupIrq_MainEdma5Ch11  = MAIN__EDMA5_CH11_IRQn,    /*!< MAIN eDMA5 ch 11 IRQ (72) */
    kPOWER_WakeupIrq_MainEdma5Ch12  = MAIN__EDMA5_CH12_IRQn,    /*!< MAIN eDMA5 ch 12 IRQ (73) */
    kPOWER_WakeupIrq_MainEdma5Ch13  = MAIN__EDMA5_CH13_IRQn,    /*!< MAIN eDMA5 ch 13 IRQ (74) */
    kPOWER_WakeupIrq_MainEdma5Ch14  = MAIN__EDMA5_CH14_IRQn,    /*!< MAIN eDMA5 ch 14 IRQ (75) */
    kPOWER_WakeupIrq_MainEdma5Ch15  = MAIN__EDMA5_CH15_IRQn,    /*!< MAIN eDMA5 ch 15 IRQ (76) */
    kPOWER_WakeupIrq_MainFreqme     = MAIN__FREQME_IRQn,        /*!< MAIN FREQME (77) */
    kPOWER_WakeupIrq_HspStm         = HSP__STM_IRQn,            /*!< HSP STM (78) */
    kPOWER_WakeupIrq_MainXspi0      = MAIN__XSPI_0_IRQn,         /*!< MAIN XSPI0 (82) */
    kPOWER_WakeupIrq_MainXspi1      = MAIN__XSPI_1_IRQn,         /*!< MAIN XSPI1 (83) */
    kPOWER_WakeupIrq_SysconCguInt0  = SYSCON__CGU_INT0_IRQn,    /*!< SYSCON CGU Vdda0V8 (86) */
    kPOWER_WakeupIrq_SysconCguInt1  = SYSCON__CGU_INT1_IRQn,    /*!< SYSCON CGU AudioPLL (87) */
    kPOWER_WakeupIrq_SysconCguInt2  = SYSCON__CGU_INT2_IRQn,    /*!< SYSCON CGU VideoPLL (88) */
    kPOWER_WakeupIrq_MainCssi       = MAIN__CSSI_IRQn,          /*!< MAIN CSSI (89) */
    kPOWER_WakeupIrq_MainCssiMu0a   = MAIN__CSSI_SENTMU0A_IRQn, /*!< MAIN CSSI MU0A (90) */
    kPOWER_WakeupIrq_MainCssiMu1a   = MAIN__CSSI_SENTMU1A_IRQn, /*!< MAIN CSSI MU1A (91) */
    kPOWER_WakeupIrq_SysconPmuInt0  = SYSCON__PMU_INT0_IRQn,    /*!< SYSCON PMU sensor/monitor (93) */
    kPOWER_WakeupIrq_SysconPmuInt1  = SYSCON__PMU_INT1_IRQn,    /*!< SYSCON PMU body bias (94) */
    kPOWER_WakeupIrq_SysconResetcon = SYSCON__RESETCON_IRQn,    /*!< SYSCON RESETCON (95) */
    kPOWER_WakeupIrq_SysconFreqme   = SYSCON__FREQME_IRQn,      /*!< SYSCON FREQME (96) */

    /* ----------------------------------------------------------------
     * HSP domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 100-199)
     * HSP domain is powered off in Deep Sleep and deeper modes.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_HspXbar0Ch0      = HSP__XBAR_0_CH0_IRQn,       /*!< HSP XBAR0 ch 0 (100) */
    kPOWER_WakeupIrq_HspXbar0Ch1      = HSP__XBAR_0_CH1_IRQn,       /*!< HSP XBAR0 ch 1 (101) */
    kPOWER_WakeupIrq_HspXbar0Ch2      = HSP__XBAR_0_CH2_IRQn,       /*!< HSP XBAR0 ch 2 (102) */
    kPOWER_WakeupIrq_HspXbar0Ch3      = HSP__XBAR_0_CH3_IRQn,       /*!< HSP XBAR0 ch 3 (103) */
    kPOWER_WakeupIrq_HspXbar0Ch4      = HSP__XBAR_0_CH4_IRQn,       /*!< HSP XBAR0 ch 4 (104) */
    kPOWER_WakeupIrq_HspXbar0Ch5      = HSP__XBAR_0_CH5_IRQn,       /*!< HSP XBAR0 ch 5 (105) */
    kPOWER_WakeupIrq_HspXbar0Ch6      = HSP__XBAR_0_CH6_IRQn,       /*!< HSP XBAR0 ch 6 (106) */
    kPOWER_WakeupIrq_HspXbar0Ch7      = HSP__XBAR_0_CH7_IRQn,       /*!< HSP XBAR0 ch 7 (107) */
    kPOWER_WakeupIrq_HspAdc0          = HSP__ADC_0_IRQn,            /*!< HSP ADC0 (112) */
    kPOWER_WakeupIrq_HspAdc1          = HSP__ADC_1_IRQn,            /*!< HSP ADC1 (113) */
    kPOWER_WakeupIrq_HspDac           = HSP__DAC_IRQn,             /*!< HSP DAC (114) */
    kPOWER_WakeupIrq_HspLpit0         = HSP__LPIT_0_IRQn,           /*!< HSP LPIT0 (115) */
    kPOWER_WakeupIrq_HspLpit1         = HSP__LPIT_1_IRQn,           /*!< HSP LPIT1 (116) */
    kPOWER_WakeupIrq_HspEflexPwm0Ch0  = HSP__EFLEXPWM_0_CH0_IRQn,   /*!< HSP EFLEXPWM0 ch 0 (117) */
    kPOWER_WakeupIrq_HspEflexPwm0Ch1  = HSP__EFLEXPWM_0_CH1_IRQn,   /*!< HSP EFLEXPWM0 ch 1 (118) */
    kPOWER_WakeupIrq_HspEflexPwm0Ch2  = HSP__EFLEXPWM_0_CH2_IRQn,   /*!< HSP EFLEXPWM0 ch 2 (119) */
    kPOWER_WakeupIrq_HspEflexPwm0Ch3  = HSP__EFLEXPWM_0_CH3_IRQn,   /*!< HSP EFLEXPWM0 ch 3 (120) */
    kPOWER_WakeupIrq_HspEflexPwm0Err  = HSP__EFLEXPWM_0_ERROR_IRQn, /*!< HSP EFLEXPWM0 fault (121) */
    kPOWER_WakeupIrq_HspEflexPwm1Ch0  = HSP__EFLEXPWM_1_CH0_IRQn,   /*!< HSP EFLEXPWM1 ch 0 (122) */
    kPOWER_WakeupIrq_HspEflexPwm1Ch1  = HSP__EFLEXPWM_1_CH1_IRQn,   /*!< HSP EFLEXPWM1 ch 1 (123) */
    kPOWER_WakeupIrq_HspEflexPwm1Ch2  = HSP__EFLEXPWM_1_CH2_IRQn,   /*!< HSP EFLEXPWM1 ch 2 (124) */
    kPOWER_WakeupIrq_HspEflexPwm1Ch3  = HSP__EFLEXPWM_1_CH3_IRQn,   /*!< HSP EFLEXPWM1 ch 3 (125) */
    kPOWER_WakeupIrq_HspEflexPwm1Err  = HSP__EFLEXPWM_1_ERROR_IRQn, /*!< HSP EFLEXPWM1 fault (126) */
    kPOWER_WakeupIrq_HspEflexPwm2Ch0  = HSP__EFLEXPWM_2_CH0_IRQn,   /*!< HSP EFLEXPWM2 ch 0 (127) */
    kPOWER_WakeupIrq_HspEflexPwm2Ch1  = HSP__EFLEXPWM_2_CH1_IRQn,   /*!< HSP EFLEXPWM2 ch 1 (128) */
    kPOWER_WakeupIrq_HspEflexPwm2Ch2  = HSP__EFLEXPWM_2_CH2_IRQn,   /*!< HSP EFLEXPWM2 ch 2 (129) */
    kPOWER_WakeupIrq_HspEflexPwm2Ch3  = HSP__EFLEXPWM_2_CH3_IRQn,   /*!< HSP EFLEXPWM2 ch 3 (130) */
    kPOWER_WakeupIrq_HspEflexPwm2Err  = HSP__EFLEXPWM_2_ERROR_IRQn, /*!< HSP EFLEXPWM2 fault (131) */
    kPOWER_WakeupIrq_HspEflexPwm3Ch0  = HSP__EFLEXPWM_3_CH0_IRQn,   /*!< HSP EFLEXPWM3 ch 0 (132) */
    kPOWER_WakeupIrq_HspEflexPwm3Ch1  = HSP__EFLEXPWM_3_CH1_IRQn,   /*!< HSP EFLEXPWM3 ch 1 (133) */
    kPOWER_WakeupIrq_HspEflexPwm3Ch2  = HSP__EFLEXPWM_3_CH2_IRQn,   /*!< HSP EFLEXPWM3 ch 2 (134) */
    kPOWER_WakeupIrq_HspEflexPwm3Ch3  = HSP__EFLEXPWM_3_CH3_IRQn,   /*!< HSP EFLEXPWM3 ch 3 (135) */
    kPOWER_WakeupIrq_HspEflexPwm3Err  = HSP__EFLEXPWM_3_ERROR_IRQn, /*!< HSP EFLEXPWM3 fault (136) */
    kPOWER_WakeupIrq_HspQtpm0Ch0      = HSP__QTPM_0_IRQn,           /*!< HSP QTPM0 (137) */
    kPOWER_WakeupIrq_HspQtpm0Ch1      = HSP__QTPM_1_IRQn,           /*!< HSP QTPM1 (138) */
    kPOWER_WakeupIrq_HspQtpm0Ch2      = HSP__QTPM_2_IRQn,           /*!< HSP QTPM2 (139) */
    kPOWER_WakeupIrq_HspQtpm0Ch3      = HSP__QTPM_3_IRQn,           /*!< HSP QTPM3 (140) */
    kPOWER_WakeupIrq_HspQtmr0         = HSP__QTMR_0_IRQn,           /*!< HSP QTMR0 (149) */
    kPOWER_WakeupIrq_HspQtmr1         = HSP__QTMR_1_IRQn,           /*!< HSP QTMR1 (150) */
    kPOWER_WakeupIrq_HspQtmr2         = HSP__QTMR_2_IRQn,           /*!< HSP QTMR2 (151) */
    kPOWER_WakeupIrq_HspQtmr3         = HSP__QTMR_3_IRQn,           /*!< HSP QTMR3 (152) */
    kPOWER_WakeupIrq_HspEqdc0         = HSP__EQDC_0_IRQn,           /*!< HSP EQDC0 (153) */
    kPOWER_WakeupIrq_HspEqdc1         = HSP__EQDC_1_IRQn,           /*!< HSP EQDC1 (154) */
    kPOWER_WakeupIrq_HspEqdc2         = HSP__EQDC_2_IRQn,           /*!< HSP EQDC2 (155) */
    kPOWER_WakeupIrq_HspEqdc3         = HSP__EQDC_3_IRQn,           /*!< HSP EQDC3 (156) */
    kPOWER_WakeupIrq_HspSinc0Ch0      = HSP__SINC_0_CH0_IRQn,       /*!< HSP SINC0 ch 0 (157) */
    kPOWER_WakeupIrq_HspSinc0Ch1      = HSP__SINC_0_CH1_IRQn,       /*!< HSP SINC0 ch 1 (158) */
    kPOWER_WakeupIrq_HspSinc0Ch2      = HSP__SINC_0_CH2_IRQn,       /*!< HSP SINC0 ch 2 (159) */
    kPOWER_WakeupIrq_HspSinc0Ch3      = HSP__SINC_0_CH3_IRQn,       /*!< HSP SINC0 ch 3 (160) */
    kPOWER_WakeupIrq_HspSinc1Ch0      = HSP__SINC_1_CH0_IRQn,       /*!< HSP SINC1 ch 0 (161) */
    kPOWER_WakeupIrq_HspSinc1Ch1      = HSP__SINC_1_CH1_IRQn,       /*!< HSP SINC1 ch 1 (162) */
    kPOWER_WakeupIrq_HspSinc1Ch2      = HSP__SINC_1_CH2_IRQn,       /*!< HSP SINC1 ch 2 (163) */
    kPOWER_WakeupIrq_HspSinc1Ch3      = HSP__SINC_1_CH3_IRQn,       /*!< HSP SINC1 ch 3 (164) */
    kPOWER_WakeupIrq_HspFlexCan0      = HSP__FLEXCAN_0_IRQn,        /*!< HSP FlexCAN0 (165) */
    kPOWER_WakeupIrq_HspFlexCan0Error = HSP__FLEXCAN_0_ERROR_IRQn,  /*!< HSP FlexCAN0 error (166) */
    kPOWER_WakeupIrq_HspFlexCan1      = HSP__FLEXCAN_1_IRQn,        /*!< HSP FlexCAN1 (167) */
    kPOWER_WakeupIrq_HspFlexCan1Error = HSP__FLEXCAN_1_ERROR_IRQn,  /*!< HSP FlexCAN1 error (168) */
    kPOWER_WakeupIrq_HspFlexCan2      = HSP__FLEXCAN_2_IRQn,        /*!< HSP FlexCAN2 (169) */
    kPOWER_WakeupIrq_HspFlexCan2Error = HSP__FLEXCAN_2_ERROR_IRQn,  /*!< HSP FlexCAN2 error (170) */
    kPOWER_WakeupIrq_HspFlexIo0       = HSP__FLEXIO_0_IRQn,         /*!< HSP FlexIO0 (171) */
    kPOWER_WakeupIrq_HspFlexIo1       = HSP__FLEXIO_1_IRQn,         /*!< HSP FlexIO1 (172) */
    kPOWER_WakeupIrq_HspFlexIo2       = HSP__FLEXIO_2_IRQn,         /*!< HSP FlexIO2 (173) */
    kPOWER_WakeupIrq_HspI3c           = HSP__I3C_IRQn,             /*!< HSP I3C (174) */
    kPOWER_WakeupIrq_HspLpi2c0        = HSP__LPI2C_0_IRQn,          /*!< HSP LPI2C0 (175) */
    kPOWER_WakeupIrq_HspLpi2c1        = HSP__LPI2C_1_IRQn,          /*!< HSP LPI2C1 (176) */
    kPOWER_WakeupIrq_HspLpspi0        = HSP__LPSPI_0_IRQn,          /*!< HSP LPSPI0 (179) */
    kPOWER_WakeupIrq_HspLpspi1        = HSP__LPSPI_1_IRQn,          /*!< HSP LPSPI1 (180) */
    kPOWER_WakeupIrq_HspLpspi2        = HSP__LPSPI_2_IRQn,          /*!< HSP LPSPI2 (181) */
    kPOWER_WakeupIrq_HspLpspi3        = HSP__LPSPI_3_IRQn,          /*!< HSP LPSPI3 (182) */
    kPOWER_WakeupIrq_HspLpspi4        = HSP__LPSPI_4_IRQn,          /*!< HSP LPSPI4 (183) */
    kPOWER_WakeupIrq_HspLpuart0       = HSP__LPUART_0_IRQn,         /*!< HSP LPUART0 (184) */
    kPOWER_WakeupIrq_HspLpuart1       = HSP__LPUART_1_IRQn,         /*!< HSP LPUART1 (185) */
    kPOWER_WakeupIrq_HspLpuart2       = HSP__LPUART_2_IRQn,         /*!< HSP LPUART2 (186) */
    kPOWER_WakeupIrq_HspLpuart3       = HSP__LPUART_3_IRQn,         /*!< HSP LPUART3 (187) */
    kPOWER_WakeupIrq_HspLpuart4       = HSP__LPUART_4_IRQn,         /*!< HSP LPUART4 (188) */
    kPOWER_WakeupIrq_HspLpuart5       = HSP__LPUART_5_IRQn,         /*!< HSP LPUART5 (189) */
    kPOWER_WakeupIrq_HspGpio0Ch0      = HSP__GPIO_0_CH0_IRQn,       /*!< HSP GPIO0 ch 0 (190) */
    kPOWER_WakeupIrq_HspGpio0Ch1      = HSP__GPIO_0_CH1_IRQn,       /*!< HSP GPIO0 ch 1 (191) */
    kPOWER_WakeupIrq_HspGpio1Ch0      = HSP__GPIO_1_CH0_IRQn,       /*!< HSP GPIO1 ch 0 (192) */
    kPOWER_WakeupIrq_HspGpio1Ch1      = HSP__GPIO_1_CH1_IRQn,       /*!< HSP GPIO1 ch 1 (193) */
    kPOWER_WakeupIrq_HspGpio2Ch0      = HSP__GPIO_2_CH0_IRQn,       /*!< HSP GPIO2 ch 0 (194) */
    kPOWER_WakeupIrq_HspGpio2Ch1      = HSP__GPIO_2_CH1_IRQn,       /*!< HSP GPIO2 ch 1 (195) */
    kPOWER_WakeupIrq_HspGpio3Ch0      = HSP__GPIO_3_CH0_IRQn,       /*!< HSP GPIO3 ch 0 (196) */
    kPOWER_WakeupIrq_HspGpio3Ch1      = HSP__GPIO_3_CH1_IRQn,       /*!< HSP GPIO3 ch 1 (197) */
    kPOWER_WakeupIrq_HspGpio4Ch0      = HSP__GPIO_4_CH0_IRQn,       /*!< HSP GPIO4 ch 0 (198) */
    kPOWER_WakeupIrq_HspGpio4Ch1      = HSP__GPIO_4_CH1_IRQn,       /*!< HSP GPIO4 ch 1 (199) */

    /* ----------------------------------------------------------------
     * WAKE domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 205-245)
     * PD_WAKE stays powered through Sleep, Deep Sleep, and Power Down.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_WakeTrdc    = WAKE__TRDC_MGR_IRQn,     /*!< WAKE TRDC (205) */
    kPOWER_WakeupIrq_WakeXbarCh0 = WAKE__XBAR_CH0_IRQn, /*!< WAKE XBAR ch 0 (206) */
    kPOWER_WakeupIrq_WakeXbarCh1 = WAKE__XBAR_CH1_IRQn, /*!< WAKE XBAR ch 1 (207) */
    /* WAKE eDMA3 channel-completion IRQ wakeup (use DMA variant for request-level wakeup) */
    kPOWER_WakeupIrq_WakeEdma3Ch0      = WAKE__EDMA3_CH0_IRQn,       /*!< WAKE eDMA3 ch 0 IRQ (208) */
    kPOWER_WakeupIrq_WakeEdma3Ch1      = WAKE__EDMA3_CH1_IRQn,       /*!< WAKE eDMA3 ch 1 IRQ (209) */
    kPOWER_WakeupIrq_WakeEdma3Ch2      = WAKE__EDMA3_CH2_IRQn,       /*!< WAKE eDMA3 ch 2 IRQ (210) */
    kPOWER_WakeupIrq_WakeEdma3Ch3      = WAKE__EDMA3_CH3_IRQn,       /*!< WAKE eDMA3 ch 3 IRQ (211) */
    kPOWER_WakeupIrq_WakeEdma3Ch4      = WAKE__EDMA3_CH4_IRQn,       /*!< WAKE eDMA3 ch 4 IRQ (212) */
    kPOWER_WakeupIrq_WakeEdma3Ch5      = WAKE__EDMA3_CH5_IRQn,       /*!< WAKE eDMA3 ch 5 IRQ (213) */
    kPOWER_WakeupIrq_WakeEdma3Ch6      = WAKE__EDMA3_CH6_IRQn,       /*!< WAKE eDMA3 ch 6 IRQ (214) */
    kPOWER_WakeupIrq_WakeEdma3Ch7      = WAKE__EDMA3_CH7_IRQn,       /*!< WAKE eDMA3 ch 7 IRQ (215) */
    kPOWER_WakeupIrq_WakeAcmp0         = WAKE__ACMP_0_IRQn,           /*!< WAKE CMP0 (216) */
    kPOWER_WakeupIrq_WakeAcmp1         = WAKE__ACMP_1_IRQn,           /*!< WAKE CMP1 (217) */
    kPOWER_WakeupIrq_WakeAcmp2         = WAKE__ACMP_2_IRQn,           /*!< WAKE CMP2 (218) */
    kPOWER_WakeupIrq_WakeAcmp3         = WAKE__ACMP_3_IRQn,           /*!< WAKE CMP3 (219) */
    kPOWER_WakeupIrq_WakeEwm           = WAKE__EWM_IRQn,             /*!< WAKE EWM watchdog (220) */
    kPOWER_WakeupIrq_WakeFreqme        = WAKE__FREQME_IRQn,          /*!< WAKE FREQME (221) */
    kPOWER_WakeupIrq_WakeLptmr0        = WAKE__LPTMR_0_IRQn,          /*!< WAKE LPTMR0 (222) */
    kPOWER_WakeupIrq_WakeLptmr1        = WAKE__LPTMR_1_IRQn,          /*!< WAKE LPTMR1 (223) */
    kPOWER_WakeupIrq_WakeQtpmCh0       = WAKE__QTPM_0_IRQn,           /*!< WAKE QTPM0 (224) */
    kPOWER_WakeupIrq_WakeQtpmCh1       = WAKE__QTPM_1_IRQn,           /*!< WAKE QTPM1 (225) */
    kPOWER_WakeupIrq_WakeQtpmCh2       = WAKE__QTPM_2_IRQn,           /*!< WAKE QTPM2 (226) */
    kPOWER_WakeupIrq_WakeQtpmCh3       = WAKE__QTPM_3_IRQn,           /*!< WAKE QTPM3 (227) */
    kPOWER_WakeupIrq_WakeSwt0          = WAKE__SWT_0_IRQn,            /*!< WAKE SWT0 (228) */
    kPOWER_WakeupIrq_WakeSwt1          = WAKE__SWT_1_IRQn,            /*!< WAKE SWT1 (229) */
    kPOWER_WakeupIrq_WakeI3c           = WAKE__I3C_IRQn,             /*!< WAKE I3C (234) */
    kPOWER_WakeupIrq_WakeLpi2c0        = WAKE__LPI2C_0_IRQn,          /*!< WAKE LPI2C0 (235) */
    kPOWER_WakeupIrq_WakeLpi2c1        = WAKE__LPI2C_1_IRQn,          /*!< WAKE LPI2C1 (236) */
    kPOWER_WakeupIrq_WakeLpspi         = WAKE__LPSPI_IRQn,           /*!< WAKE LPSPI (237) */
    kPOWER_WakeupIrq_WakeLpuart0       = WAKE__LPUART_0_IRQn,         /*!< WAKE LPUART0 (238) */
    kPOWER_WakeupIrq_WakeLpuart1       = WAKE__LPUART_1_IRQn,         /*!< WAKE LPUART1 (239) */
    kPOWER_WakeupIrq_WakeGpioCh0       = WAKE__GPIO_CH0_IRQn,        /*!< WAKE GPIO ch 0 (240) */
    kPOWER_WakeupIrq_WakeGpioCh1       = WAKE__GPIO_CH1_IRQn,        /*!< WAKE GPIO ch 1 (241) */
    kPOWER_WakeupIrq_WakePdmEvent      = WAKE__MICFIL_EVENT_IRQn,       /*!< WAKE MICFIL FIFO event (242) */
    kPOWER_WakeupIrq_WakePdmError      = WAKE__MICFIL_ERROR_IRQn,       /*!< WAKE MICFIL error (243) */
    kPOWER_WakeupIrq_WakePdmHwvadEvent = WAKE__MICFIL_HWVAD_EVENT_IRQn, /*!< WAKE MICFIL HWVAD event (244) */
    kPOWER_WakeupIrq_WakePdmHwvadError = WAKE__MICFIL_HWVAD_ERROR_IRQn, /*!< WAKE MICFIL HWVAD error (245) */

    /* ----------------------------------------------------------------
     * VBAT domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 247-254)
     * PD_BAT/VBAT stays powered in all modes including Deep Power Down.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_VbatBbsmInt0 = VBAT__BBSM_0_IRQn, /*!< VBAT BBSM alarm 0 (247) */
    kPOWER_WakeupIrq_VbatTdet     = VBAT__TDET_IRQn,      /*!< VBAT tamper detect (249) */
    kPOWER_WakeupIrq_VbatLptmr    = VBAT__LPTMR_IRQn,     /*!< VBAT LPTMR (250) */
    kPOWER_WakeupIrq_VbatRtc      = VBAT__RTC_IRQn,       /*!< VBAT RTC (251) */
    kPOWER_WakeupIrq_VbatGpioCh0  = VBAT__GPIO_CH0_IRQn,  /*!< VBAT GPIO ch 0 / AON pad (252) */
    kPOWER_WakeupIrq_VbatGpioCh1  = VBAT__GPIO_CH1_IRQn,  /*!< VBAT GPIO ch 1 / AON pad (253) */
    kPOWER_WakeupIrq_VbatVbatcon  = VBAT__VBATCON_IRQn,   /*!< VBAT VBATCON (254) */

    /* ----------------------------------------------------------------
     * AUDIO domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 255-289)
     * Part of PD_MAIN; powered in Sleep and Deep Sleep.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_AudioTrdc     = AUDIO__TRDC_MGR_IRQn,      /*!< AUDIO TRDC (255) */
    kPOWER_WakeupIrq_AudioSai0     = AUDIO__SAI_0_IRQn,      /*!< AUDIO SAI0 (256) */
    kPOWER_WakeupIrq_AudioSai1     = AUDIO__SAI_1_IRQn,      /*!< AUDIO SAI1 (257) */
    kPOWER_WakeupIrq_AudioSai2     = AUDIO__SAI_2_IRQn,      /*!< AUDIO SAI2 (258) */
    kPOWER_WakeupIrq_AudioPdmEvent = AUDIO__MICFIL_EVENT_IRQn, /*!< AUDIO MICFIL FIFO event (262) */
    kPOWER_WakeupIrq_AudioPdmError = AUDIO__MICFIL_ERROR_IRQn, /*!< AUDIO MICFIL error (263) */
    kPOWER_WakeupIrq_AudioSpdif    = AUDIO__SPDIF_IRQn,     /*!< AUDIO SPDIF (270) */
    kPOWER_WakeupIrq_AudioEdma3Ch0 = AUDIO__EDMA3_CH0_IRQn, /*!< AUDIO eDMA3 ch 0 IRQ (271) */
    kPOWER_WakeupIrq_AudioEdma3Ch1 = AUDIO__EDMA3_CH1_IRQn, /*!< AUDIO eDMA3 ch 1 IRQ (272) */
    kPOWER_WakeupIrq_AudioEdma3Ch2 = AUDIO__EDMA3_CH2_IRQn, /*!< AUDIO eDMA3 ch 2 IRQ (273) */
    kPOWER_WakeupIrq_AudioEdma3Ch3 = AUDIO__EDMA3_CH3_IRQn, /*!< AUDIO eDMA3 ch 3 IRQ (274) */
    kPOWER_WakeupIrq_AudioEdma3Ch4 = AUDIO__EDMA3_CH4_IRQn, /*!< AUDIO eDMA3 ch 4 IRQ (275) */
    kPOWER_WakeupIrq_AudioEdma3Ch5 = AUDIO__EDMA3_CH5_IRQn, /*!< AUDIO eDMA3 ch 5 IRQ (276) */
    kPOWER_WakeupIrq_AudioEdma3Ch6 = AUDIO__EDMA3_CH6_IRQn, /*!< AUDIO eDMA3 ch 6 IRQ (277) */
    kPOWER_WakeupIrq_AudioEdma3Ch7 = AUDIO__EDMA3_CH7_IRQn, /*!< AUDIO eDMA3 ch 7 IRQ (278) */
    kPOWER_WakeupIrq_AudioAsrc     = AUDIO__ASRC_IRQn,      /*!< AUDIO ASRC (288) */
    kPOWER_WakeupIrq_AudioFreqme   = AUDIO__FREQME_IRQn,    /*!< AUDIO FREQME (289) */

    /* ----------------------------------------------------------------
     * COMM domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 295-314)
     * PD_COMM powered in Sleep and Deep Sleep.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_CommTrdc         = COMM__TRDC_MGR_IRQn,          /*!< COMM TRDC (295) */
    kPOWER_WakeupIrq_CommEnetQos      = COMM__ENET_QOS_IRQn,      /*!< COMM ENET_QOS (296) */
    kPOWER_WakeupIrq_CommEnetQosTx    = COMM__ENET_QOS_TX_IRQn,   /*!< COMM ENET_QOS TX per-ch (297) */
    kPOWER_WakeupIrq_CommEnetQosRx    = COMM__ENET_QOS_RX_IRQn,   /*!< COMM ENET_QOS RX per-ch (298) */
    kPOWER_WakeupIrq_CommEnetTx       = COMM__ENET_TX_IRQn,       /*!< COMM ENET TX (299) */
    kPOWER_WakeupIrq_CommEnetRx       = COMM__ENET_RX_IRQn,       /*!< COMM ENET RX (300) */
    kPOWER_WakeupIrq_CommEnetOther    = COMM__ENET_OTHER_IRQn,    /*!< COMM ENET other (301) */
    kPOWER_WakeupIrq_CommEnet1588     = COMM__ENET_1588_IRQn,     /*!< COMM ENET 1588 timer (302) */
    kPOWER_WakeupIrq_CommFlexspiSlv   = COMM__XSPI_FLR_IRQn,   /*!< COMM FlexSPI follower (303) */
    kPOWER_WakeupIrq_CommUsb0         = COMM__USBHS_IRQn,          /*!< COMM USB0 (304) */
    kPOWER_WakeupIrq_CommUsbPhy       = COMM__USBPHY_IRQn,        /*!< COMM USBPHY (305) */
    kPOWER_WakeupIrq_CommUsb1         = COMM__USBFS_IRQn,          /*!< COMM USB1 (306) */
    kPOWER_WakeupIrq_CommUsdhc0       = COMM__USDHC_0_IRQn,        /*!< COMM uSDHC0 (307) */
    kPOWER_WakeupIrq_CommUsdhc1       = COMM__USDHC_1_IRQn,        /*!< COMM uSDHC1 (308) */
    kPOWER_WakeupIrq_CommTenbaseTphy0 = COMM__TENBASET_PHY0_IRQn, /*!< COMM 10BASE-T PHY0 (310) */
    kPOWER_WakeupIrq_CommTenbaseTphy1 = COMM__TENBASET_PHY1_IRQn, /*!< COMM 10BASE-T PHY1 (312) */
    kPOWER_WakeupIrq_CommFreqme       = COMM__FREQME_IRQn,        /*!< COMM FREQME (314) */

    /* ----------------------------------------------------------------
     * MEDIA domain IRQ wakeup sources - CMC0 IRQ_WAKEUP_MASK (IRQn 315-333)
     * PD_MEDIA powered in Sleep and Deep Sleep.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupIrq_MediaTrdc        = MEDIA__TRDC_MGR_IRQn,        /*!< MEDIA TRDC (315) */
    kPOWER_WakeupIrq_MediaDcifCh0     = MEDIA__DCIF_CH0_IRQn,    /*!< MEDIA DCIF ch 0 (317) */
    kPOWER_WakeupIrq_MediaDcifCh1     = MEDIA__DCIF_CH1_IRQn,    /*!< MEDIA DCIF ch 1 (318) */
    kPOWER_WakeupIrq_MediaDcifCh2     = MEDIA__DCIF_CH2_IRQn,    /*!< MEDIA DCIF ch 2 (319) */
    kPOWER_WakeupIrq_MediaDcifCh3     = MEDIA__DCIF_CH3_IRQn,    /*!< MEDIA DCIF ch 3 (320) */
    kPOWER_WakeupIrq_MediaDcifCh4     = MEDIA__DCIF_CH4_IRQn,    /*!< MEDIA DCIF ch 4 (321) */
    kPOWER_WakeupIrq_MediaDcifCh5     = MEDIA__DCIF_CH5_IRQn,    /*!< MEDIA DCIF ch 5 (322) */
    kPOWER_WakeupIrq_MediaDcifCh6     = MEDIA__DCIF_CH6_IRQn,    /*!< MEDIA DCIF ch 6 (323) */
    kPOWER_WakeupIrq_MediaDcifCh7     = MEDIA__DCIF_CH7_IRQn,    /*!< MEDIA DCIF ch 7 (324) */
    kPOWER_WakeupIrq_MediaDcifCh8     = MEDIA__DCIF_CH8_IRQn,    /*!< MEDIA DCIF ch 8 (325) */
#if defined(MIMXRT2662_SERIES) || defined(MIMXRT2663_SERIES)
    kPOWER_WakeupIrq_MediaCsi         = MEDIA__CSI_IRQn,         /*!< MEDIA CSI (326) */
#endif
    kPOWER_WakeupIrq_MediaReformatter = MEDIA__REFORMATTER_IRQn, /*!< MEDIA Reformatter (327) */
    kPOWER_WakeupIrq_MediaIsi         = MEDIA__ISI_IRQn,         /*!< MEDIA ISI (328) */
    kPOWER_WakeupIrq_MediaTingpu      = MEDIA__FLEXGPU_IRQn,      /*!< MEDIA TinyGPU (329) */
    kPOWER_WakeupIrq_MediaJpegDec     = MEDIA__JPEGDEC_IRQn,     /*!< MEDIA JPEG decoder (330) */
#if defined(MIMXRT2662_SERIES) || defined(MIMXRT2663_SERIES)
    kPOWER_WakeupIrq_MediaMipiCsi     = MEDIA__MIPI_CSI_IRQn,    /*!< MEDIA MIPI CSI (331) */
    kPOWER_WakeupIrq_MediaMipiDsi     = MEDIA__MIPI_DSI_IRQn,    /*!< MEDIA MIPI DSI (332) */
#endif
    kPOWER_WakeupIrq_MediaFreqme      = MEDIA__FREQME_IRQn,      /*!< MEDIA FREQME (333) */

    /* ----------------------------------------------------------------
     * MAIN domain DMA wakeup sources - CMC1 DMA_WAKEUP_MASK
     * Triggered by a DMA transfer request (before the channel-completion IRQ).
     * Index = RM DMA wakeup source index (Chapter 4 Tables 16/17/18) - NOT an eDMA channel.
     * AUDIO_EDMA3 requests also route through CMC1 (indices 44-48).
     * Index 0-31 -> CMC1 DMA_WAKEUP_MASK_0; index 32-63 -> CMC1 DMA_WAKEUP_MASK_1.
     * ---------------------------------------------------------------- */
    /* Table 16 - MAIN_EDMA5 (HSP_ADC_0/1 and DAC) */
    kPOWER_WakeupMainDma_Adc0 = (0x10000000 | 0), /*!< HSP_ADC_0 FIFO0+1 (index 0) */
    kPOWER_WakeupMainDma_Adc1 = (0x10000000 | 1), /*!< HSP_ADC_1 FIFO0+1 (index 1) */
    kPOWER_WakeupMainDma_Dac  = (0x10000000 | 2), /*!< HSP_DAC (index 2) */
    /* Table 17 - MAIN_EDMA3 (HSP peripherals) */
    kPOWER_WakeupMainDma_Qtpm0   = (0x10000000 | 3),  /*!< HSP_QTPM_0 (index 3) */
    kPOWER_WakeupMainDma_FlexIo0 = (0x10000000 | 6),  /*!< HSP_FLEXIO_0 (index 6) */
    kPOWER_WakeupMainDma_FlexIo1 = (0x10000000 | 7),  /*!< HSP_FLEXIO_1 (index 7) */
    kPOWER_WakeupMainDma_FlexIo2 = (0x10000000 | 8),  /*!< HSP_FLEXIO_2 (index 8) */
    kPOWER_WakeupMainDma_Lpi2c0  = (0x10000000 | 9),  /*!< HSP_LPI2C_0 (index 9) */
    kPOWER_WakeupMainDma_Lpi2c1  = (0x10000000 | 10), /*!< HSP_LPI2C_1 (index 10) */
    kPOWER_WakeupMainDma_Lpspi0  = (0x10000000 | 13), /*!< HSP_LPSPI_0 (index 13) */
    kPOWER_WakeupMainDma_Lpspi1  = (0x10000000 | 14), /*!< HSP_LPSPI_1 (index 14) */
    kPOWER_WakeupMainDma_Lpspi2  = (0x10000000 | 15), /*!< HSP_LPSPI_2 (index 15) */
    kPOWER_WakeupMainDma_Lpspi3  = (0x10000000 | 16), /*!< HSP_LPSPI_3 (index 16) */
    kPOWER_WakeupMainDma_Lpspi4  = (0x10000000 | 17), /*!< HSP_LPSPI_4 (index 17) */
    kPOWER_WakeupMainDma_Lpuart0 = (0x10000000 | 18), /*!< HSP_LPUART_0 (index 18) */
    kPOWER_WakeupMainDma_Lpuart1 = (0x10000000 | 19), /*!< HSP_LPUART_1 (index 19) */
    kPOWER_WakeupMainDma_Lpuart2 = (0x10000000 | 20), /*!< HSP_LPUART_2 (index 20) */
    kPOWER_WakeupMainDma_Lpuart3 = (0x10000000 | 21), /*!< HSP_LPUART_3 (index 21) */
    kPOWER_WakeupMainDma_Lpuart4 = (0x10000000 | 22), /*!< HSP_LPUART_4 (index 22) */
    kPOWER_WakeupMainDma_Lpuart5 = (0x10000000 | 23), /*!< HSP_LPUART_5 (index 23) */
    kPOWER_WakeupMainDma_Gpio0   = (0x10000000 | 24), /*!< HSP_GPIO_0 (index 24) */
    kPOWER_WakeupMainDma_Gpio1   = (0x10000000 | 25), /*!< HSP_GPIO_1 (index 25) */
    kPOWER_WakeupMainDma_Gpio2   = (0x10000000 | 26), /*!< HSP_GPIO_2 (index 26) */
    kPOWER_WakeupMainDma_Gpio3   = (0x10000000 | 27), /*!< HSP_GPIO_3 (index 27) */
    kPOWER_WakeupMainDma_Gpio4   = (0x10000000 | 28), /*!< HSP_GPIO_4 (index 28) */
    /* Table 18 - AUDIO_EDMA3 (routes through CMC1) */
    kPOWER_WakeupMainDma_AudioMicfil = (0x10000000 | 44), /*!< AUDIO_MICFIL (index 44) */
    kPOWER_WakeupMainDma_AudioSai0   = (0x10000000 | 46), /*!< AUDIO_SAI_0 (index 46) */
    kPOWER_WakeupMainDma_AudioSai1   = (0x10000000 | 47), /*!< AUDIO_SAI_1 (index 47) */
    kPOWER_WakeupMainDma_AudioSai2   = (0x10000000 | 48), /*!< AUDIO_SAI_2 (index 48) */

    /* ----------------------------------------------------------------
     * WAKE domain DMA wakeup sources - CMC2 DMA_WAKEUP_MASK
     * Triggered by a DMA transfer request on WAKE_EDMA3 (before completion IRQ).
     * Index = RM DMA wakeup source index (Chapter 4 Table 19) - NOT an eDMA channel.
     * Index 31    -> CMC2 DMA_WAKEUP_MASK_0 bit 31.
     * Index 32-43 -> CMC2 DMA_WAKEUP_MASK_1 bits 0-11.
     * ---------------------------------------------------------------- */
    kPOWER_WakeupWakeDma_Lptmr0    = (0x20000000 | 31), /*!< WAKE_LPTMR_0 (index 31) */
    kPOWER_WakeupWakeDma_Lptmr1    = (0x20000000 | 32), /*!< WAKE_LPTMR_1 (index 32) */
    kPOWER_WakeupWakeDma_Qtpm      = (0x20000000 | 33), /*!< WAKE_QTPM (index 33) */
    kPOWER_WakeupWakeDma_Lpi2c0    = (0x20000000 | 34), /*!< WAKE_LPI2C_0 (index 34) */
    kPOWER_WakeupWakeDma_Lpi2c1    = (0x20000000 | 35), /*!< WAKE_LPI2C_1 (index 35) */
    kPOWER_WakeupWakeDma_Lpspi     = (0x20000000 | 36), /*!< WAKE_LPSPI (index 36) */
    kPOWER_WakeupWakeDma_Lpuart0   = (0x20000000 | 37), /*!< WAKE_LPUART_0 (index 37) */
    kPOWER_WakeupWakeDma_Lpuart1   = (0x20000000 | 38), /*!< WAKE_LPUART_1 (index 38) */
    kPOWER_WakeupWakeDma_Gpio      = (0x20000000 | 39), /*!< WAKE_GPIO (index 39) */
    kPOWER_WakeupWakeDma_Micfil    = (0x20000000 | 40), /*!< WAKE_MICFIL (index 40) */
    kPOWER_WakeupWakeDma_VbatLptmr = (0x20000000 | 42), /*!< VBAT_LPTMR (index 42) */
    kPOWER_WakeupWakeDma_VbatGpio  = (0x20000000 | 43), /*!< VBAT_GPIO (index 43) */
} power_wakeup_source_t;

/*!
 * @brief CGU analog LDO configuration, shared by LDOA and LDOQ.
 *
 * voltSel is the base VOUT_SEL target in millivolts: 700, 750, 800, 825, 850, 900,
 * 950 or 1000. The driver converts this selection to the CGUA encoding internally.
 * Existing BIAS_SEL boost and bypass settings are not controlled by this structure
 * and remain unchanged by Set. The base selection is not a measurement of the
 * boosted or bypassed output. enabled is the dedicated Active request; clock
 * consumers can keep the FSM ready without it.
 */
typedef struct _power_cgu_ldo_config
{
    uint16_t voltSel; /*!< Base VOUT_SEL target in millivolts, excluding boost. */
    bool enabled;     /*!< Request the rail in Active. */
} power_cgu_ldo_config_t;

/*!
 * @brief Run-mode regulator configuration bundle.
 *
 * Each member is optional: NULL preserves that output or monitor. A non-NULL
 * member points to a complete configuration, so an explicit disabled request
 * differs from omission. Static analog, sensor thresholds and protection actions
 * belong to PMU initialization. Power Set uses each output's dynamic members
 * described by POWER_SetRunSingleRegulatorConfig; vddPmu uses only sensorEnable.
 * An all-NULL bundle performs no hardware operation.
 * Initialize omitted members to NULL. The caller owns the pointed-to objects
 * and keeps them unchanged and valid until this synchronous call returns.
 */
typedef struct _power_run_regulators_config
{
    const pmu_dcdc_config_t *dcdc;           /*!< Optional DCDC target. */
    const pmu_ldo_vdd0v8_config_t *ldo0V8;   /*!< Optional LDO_VDD_0V8 target. */
    const pmu_ldo_vdd1v8_config_t *ldo1V8;   /*!< Optional LDO_VDD_1V8 target. */
    const pmu_ldo_vdda1v8_config_t *ldoVdda; /*!< Optional LDO_VDDA_1V8 target. */
    const pmu_vdd_pmu_config_t *vddPmu;      /*!< Optional VDD_PMU sensor gate target. */
    const power_cgu_ldo_config_t *ldoa0V8;   /*!< Optional LDOA target. */
    const power_cgu_ldo_config_t *ldoq0V8;   /*!< Optional LDOQ target. */
} power_run_regulators_config_t;

/*!
 * @brief RT2660 memory identifiers for MEMCON active-mode control.
 *
 * Encodes (sliceIndex << 8) | blockIndex.  Slice 0-11 map to
 * SYSCON__MEMCON_S0–S11.
 */
typedef enum _power_memory
{
    /* WAKE_SS */
    kPOWER_Mem_WakeSram        = (0U << 8U) | 0U, /*!< WAKE_SS SRAM 8KB (S0 B0, 0x2600_0000-0x2600_1FFF, 8 KB) */
    kPOWER_Mem_WakeEdma3TcdRam = (1U << 8U) | 0U, /*!< WAKE eDMA3 TCD / MICFIL FIR (S1 B0, no CPU-view range) */

    /* COMPUTE_SS */
    kPOWER_Mem_ComputeSram01 =
        (2U << 8U) | 0U, /*!< SRAMCTL_0 Mem 0/1 (S2 B0, block 0x2200_0000-0x2201_1FFF = 72 KB with ECC;
                             usable 0x2200_0000-0x2200_FFFF = 64 KB, 8 KB ECC).
                             Unique: in Power Down, MEM_SLPCFG=01 routes this block to an always-on
                             retention supply so contents survive. It is the only block that retains
                             content across Power Down. */
    kPOWER_Mem_ComputeSram23 = (2U << 8U) | 1U, /*!< SRAMCTL_0 Mem 2/3 (S2 B1, block 0x2201_2000-0x2202_3FFF = 72 KB
                                                   with ECC; usable 0x2201_2000-0x2202_1FFF = 64 KB, 8 KB ECC) */
    kPOWER_Mem_ComputeSram4 = (2U << 8U) | 2U, /*!< SRAMCTL_0 Mem 4   (S2 B2, block 0x2202_4000-0x2203_3FFF = 64 KB with
                                                  ECC; usable size pending vendor confirmation, est. ~56 KB) */
    kPOWER_Mem_ComputeSram5 = (2U << 8U) | 3U, /*!< SRAMCTL_0 Mem 5   (S2 B3, block 0x2203_4000-0x2203_FFFF = 48 KB with
                                                  ECC; usable size pending vendor confirmation, est. ~42 KB) */
    kPOWER_Mem_ComputeSram6 = (2U << 8U) | 4U, /*!< SRAMCTL_1 Mem 0   (S2 B4, block 0x2204_0000-0x2206_3FFF = 144 KB
                                                  with ECC; usable 0x2204_0000-0x2205_FFFF = 128 KB, 16 KB ECC) */
    kPOWER_Mem_ComputeSram7 = (2U << 8U) | 5U, /*!< SRAMCTL_1 Mem 1   (S2 B5, block 0x2206_4000-0x2207_FFFF = 112 KB
                                                  with ECC; usable size pending vendor confirmation, est. ~99 KB) */
    kPOWER_Mem_ComputeSram8 = (2U << 8U) | 6U, /*!< SRAMCTL_2 Mem 0   (S2 B6, block 0x2208_0000-0x220A_3FFF = 144 KB
                                                  with ECC; usable 0x2208_0000-0x2209_FFFF = 128 KB, 16 KB ECC) */
    kPOWER_Mem_ComputeSram9 = (2U << 8U) | 7U, /*!< SRAMCTL_2 Mem 1   (S2 B7, block 0x220A_4000-0x220B_FFFF = 112 KB
                                                  with ECC; usable size pending vendor confirmation, est. ~99 KB) */
    kPOWER_Mem_LlcCacheBuffer = (2U << 8U) | 8U, /*!< LLC Cache buffer  (S2 B8, block 0x220C_0000-0x220F_7FFF = 224 KB
                                                    with ECC; usable size pending vendor confirmation, est. ~199 KB) */
    kPOWER_Mem_Audio8Kb = (2U << 8U) | 10U,      /*!< Audio SRAM 8KB (S2 B10, 0x2800_0000-0x2800_1FFF, 8 KB audio).
                                                   Note: MEMCON block B10 is shared with MMU lookup table,
                                                   ELE Instr&Data, MICFIL FIR, and ASRC RAM - retention here
                                                   affects all five modules. */

    /* M85 CPU (PD_CPU) */
    kPOWER_Mem_CpuICache     = (4U << 8U) | 0U, /*!< M85 I-Cache (S4 B0, no CPU-view range) */
    kPOWER_Mem_CpuDCacheData = (4U << 8U) | 1U, /*!< M85 D-Cache data (S4 B1, no CPU-view range) */
    kPOWER_Mem_CpuITCM       = (4U << 8U) | 2U, /*!< M85 I-TCM (S4 B2, 0x0000_0000-0x0003_FFFF, 256 KB) */
    kPOWER_Mem_CpuDTCM       = (4U << 8U) | 3U, /*!< M85 D-TCM (S4 B3, 0x2000_0000-0x2003_FFFF, 256 KB) */
    kPOWER_Mem_CpuDCacheTag  = (5U << 8U) | 0U, /*!< M85 D-Cache tag (S5 B0, no CPU-view range) */

    /* NPU (PD_NPU) */
    kPOWER_Mem_NpuWeightCache = (6U << 8U) | 0U,   /*!< NPU Zen-V I-TCM/D-TCM/Zone TCM/Weight cache
                                                       (S6 B0, 0x0010_8000-0x0011_FFFF, 96 KB) */
    kPOWER_Mem_NpuResultBuffers = (7U << 8U) | 0U, /*!< NPU result buffers (S7 B0, no CPU-view range) */

    /* MEDIA_SS (PD_MEDIA) */
    kPOWER_Mem_MediaShared = (9U << 8U) | 0U, /*!< MEDIA_SS shared block (S9 B0, no CPU-view range).
                                                   Shared: DCIF / JPEGDEC / MIPI_DSI / ISI / CSI / TinGPU. */

    /* COMM_SS (PD_COMM) */
    kPOWER_Mem_CommShared = (10U << 8U) | 0U, /*!< COMM_SS ENET_QOS EST/RX/TX (S10 B0, no CPU-view range) */
    kPOWER_Mem_CommType2  = (11U << 8U) | 0U, /*!< COMM_SS shared block (S11 B0, no CPU-view range).
                                                   Shared: ENET_1G / uSDHC0/1 / USBHS / FlexSPI FLR / ENET RXP. */
} power_memory_t;

/*!
 * @brief RT2660 subsystem root clock identifier.
 *
 * Each value is the bit index within POWERCON_SOC_CTRL.RCGCFG_ACTIVE.
 * A set bit enables the root clock. A cleared bit gates it.
 * Note: NPU has no separate RCGCFG_ACTIVE bit. The NPU lives inside the Compute
 * subsystem (CMPT_SS) and is gated by the COMPUTE_SS root clock (bit 0), shared
 * with CM85. Clock and power are not 1:1: bit 0 clocks both CM85 (PD_CPU) and
 * NPU (PD_NPU), which remain independent PDCON power domains.
 */
typedef enum _power_root_clock
{
    kPOWER_RootClock_COMPUTE_SS   = 0U, /*!< Compute subsystem (CMPT_SS): CM85 + NPU root clock - bit 0 */
    kPOWER_RootClock_MAIN_SS      = 1U, /*!< Main subsystem root clock - bit 1 */
    kPOWER_RootClock_WAKE_SS      = 2U, /*!< Wake subsystem root clock - bit 2 */
    kPOWER_RootClock_COMM_SS      = 3U, /*!< Communication subsystem root clock - bit 3 */
    kPOWER_RootClock_MEDIA_SS     = 4U, /*!< Media subsystem root clock - bit 4 */
    kPOWER_RootClock_AUDIO_SS     = 5U, /*!< Audio subsystem root clock - bit 5 */
    kPOWER_RootClock_WAKE_SS_1MHz = 6U, /*!< Wake subsystem 1 MHz root clock - bit 6 */
    kPOWER_RootClock_WAKE_SS_2MHz = 7U, /*!< Wake subsystem 2 MHz root clock - bit 7 */
} power_root_clock_t;

/*!
 * @brief RT2660 clock source identifier.
 *
 * Each value is the bit index within POWERCON_SOC_CTRL.CSRCCFG_ACTIVE.
 * A set bit requests the clock source.
 * Modifying CSRCCFG_ACTIVE requires a P-Channel trigger (POWERCON_TriggerSocUpdate).
 */
typedef enum _power_clock_source
{
    kPOWER_ClockSource_FRO192M   = 1U, /*!< Internal 192 MHz FRO - bit 1 */
    kPOWER_ClockSource_FRO12M    = 2U, /*!< Internal 12 MHz FRO - bit 2 */
    kPOWER_ClockSource_MAINPLL   = 3U, /*!< Main PLL - bit 3 */
    kPOWER_ClockSource_COREPLL   = 4U, /*!< Core PLL - bit 4 */
    kPOWER_ClockSource_SYSPLL    = 5U, /*!< System PLL - bit 5 */
    kPOWER_ClockSource_SXOSC     = 7U, /*!< External crystal oscillator - bit 7 */
    kPOWER_ClockSource_FRO12M_LP = 8U, /*!< Low-power 12 MHz FRO (wake) - bit 8 */
} power_clock_source_t;

/*! @brief Callback type for run-mode clock frequency changes. */
typedef void (*power_clock_cb_t)(void);

/*!
 * @brief Active run mode, classified from the CPU core clock frequency.
 *
 * Returned by @ref POWER_GetCurrentRunMode.  The PMU pmuMode field cannot
 * distinguish HP from Normal run (both use pmuMode=0), so the run mode is
 * detected from the CGU MAIN root clock frequency instead.
 */
typedef enum _power_run_mode
{
    kPOWER_RunModeHp     = 0U, /*!< Over Drive Run (~1 GHz, FBB, recommended 0.9 V). */
    kPOWER_RunModeNormal = 1U, /*!< Normal Drive Run (~800 MHz, recommended 0.8 V). */
    kPOWER_RunModeLl     = 2U, /*!< Low Leakage Run (~600 MHz, ZBB, recommended 0.8 V). */
} power_run_mode_t;

/*!
 * @brief RT2660 software-controllable power domain identifiers.
 *
 * These map directly to PDCON domain indices.  Only these four domains
 * are SW-triggerable on RT2660.
 */
typedef enum _power_domain
{
    kPOWER_DomainWake  = 0U, /*!< PD_WAKE - wake subsystem */
    kPOWER_DomainMain  = 1U, /*!< PD_MAIN - main subsystem */
    kPOWER_DomainCpu   = 2U, /*!< PD_CPU - M85 compute domain */
    kPOWER_DomainNpu   = 3U, /*!< PD_NPU - neural processing unit */
    kPOWER_DomainMedia = 4U, /*!< PD_MEDIA - media subsystem */
    kPOWER_DomainComm  = 5U, /*!< PD_COMM - communication subsystem */
} power_domain_t;

/*!
 * @brief Sleep config.
 *
 * Wakeup sources are configured separately via POWER_EnableWakeupSource().
 * PD_MAIN, PD_WAKE, PD_BAT always ON.  PMU stays in HP mode (same voltage as
 * the preceding run mode; Sleep does not change body bias).
 *
 * Fields marked [EXPERIMENTAL] may be removed or renamed in a future release.
 */
typedef struct _power_sleep_config
{
    /* Power domain events (PDCON.PDSLPCFG).
     * RT2660 does not integrate PDCON domain retention (omitted for die size), so the only
     * valid values are kPDCON_EventNoneOrActive (On) and kPDCON_EventPowerOff.
     * kPDCON_EventRetention must not be used on RT2660. */
    pdcon_event_t setCpuDomainEvent;   /*!< PD_CPU:   On (NoneOrActive) or PowerOff */
    pdcon_event_t setNpuDomainEvent;   /*!< PD_NPU:   On (NoneOrActive) or PowerOff */
    pdcon_event_t setCommDomainEvent;  /*!< PD_COMM:  On (NoneOrActive) or PowerOff */
    pdcon_event_t setMediaDomainEvent; /*!< PD_MEDIA: On (NoneOrActive) or PowerOff */

    /* [EXPERIMENTAL] PMU analog state written to POWERCON_SOC_CTRL.PMUCFG_STBY.
     * In Sleep the SSC P-Channel is not triggered, so these do not cause actual
     * PMU analog transitions.  Defaults match the preceding PMUCFG_ACTIVE value. */
    uint8_t setPmuMode;           /*!< [EXPERIMENTAL] PMU mode bits[22:20]: 0=HP, 2=LP, 3=RET */
    pmu_dcdc_mode_t setDcdcMode;  /*!< [EXPERIMENTAL] DCDC mode bit[7] */
    uint8_t setCoreLevel;         /*!< [EXPERIMENTAL] VDD_CORE DAC code bits[19:15] */
    pmu_ldo_mode_t setLdo0V8Mode; /*!< [EXPERIMENTAL] LDO_VDD_0V8 bits[9:8] */
    pmu_ldo_mode_t setLdo1V8Mode; /*!< [EXPERIMENTAL] LDO_VDD_1V8 bits[11:10] */
    uint8_t setLdoVdda1V8Mode;    /*!< [EXPERIMENTAL] LDO_VDDA_1V8 bits[13:12]: 0=off, 1=HP, 2=LP, 3=ULP */
    bool enableHqref;             /*!< [EXPERIMENTAL] High-quality reference enable bit[6] */
    uint8_t enableSensors;        /*!< [EXPERIMENTAL] Sensor enable mask bits[5:0]:
                                    [0]=Temp, [1]=0V8, [2]=1V8, [3]=Vdda, [4]=Core, [5]=PMU */

    /* [EXPERIMENTAL] Clock source standby enable (POWERCON_SOC_CTRL.CSRCCFG_STBY).
     * true  = keep source enabled in standby (sets the corresponding bit).
     * false = allow source to turn off in standby (clears the corresponding bit).
     * Register polarity: bit=1 means source enabled in standby.
     * Default: all true (no gating). */
    bool enableLdoa0V8ClockSource;  /*!< [EXPERIMENTAL] LDOA 0V8 supply (bit 0) */
    bool enableFro192MClockSource;  /*!< [EXPERIMENTAL] FRO 192 MHz (bit 1) */
    bool enableFro12MClockSource;   /*!< [EXPERIMENTAL] FRO 12 MHz (bit 2) */
    bool enableMainPllClockSource;  /*!< [EXPERIMENTAL] Main PLL (bit 3) */
    bool enableCorePllClockSource;  /*!< [EXPERIMENTAL] Core PLL (bit 4) */
    bool enableSysPllClockSource;   /*!< [EXPERIMENTAL] System PLL (bit 5) */
    bool enableLdoq0V8ClockSource;  /*!< [EXPERIMENTAL] LDOQ 0V8 supply (bit 6) */
    bool enableSxoscClockSource;    /*!< [EXPERIMENTAL] SXOSC (bit 7) */
    bool enableFro12MLpClockSource; /*!< [EXPERIMENTAL] FRO 12 MHz LP (bit 8) */

    /* [EXPERIMENTAL] Root clock standby enable (POWERCON_SOC_CTRL.RCGCFG_STBY).
     * true  = keep root clock on in standby (sets  the corresponding bit).
     * false = gate root clock in standby    (clears the corresponding bit).
     * Register polarity: bit=1 means clock ENABLED (active-high).
     * Default for Sleep: all true (no root clock gating during shallow sleep). */
    bool enableComputeRootClock; /*!< [EXPERIMENTAL] COMPUTE_SS root clock (bit 0) */
    bool enableMainRootClock;    /*!< [EXPERIMENTAL] MAIN_SS root clock (bit 1) */
    bool enableWakeRootClock;    /*!< [EXPERIMENTAL] WAKE_SS root clock (bit 2) */
    bool enableCommRootClock;    /*!< [EXPERIMENTAL] COMM_SS root clock (bit 3) */
    bool enableMediaRootClock;   /*!< [EXPERIMENTAL] MEDIA_SS root clock (bit 4) */
    bool enableAudioRootClock;   /*!< [EXPERIMENTAL] AUDIO_SS root clock (bit 5) */
    bool enableWake1MRootClock;  /*!< [EXPERIMENTAL] WAKE_1M root clock (bit 6) */
    bool enableWake2MRootClock;  /*!< [EXPERIMENTAL] WAKE_2M root clock (bit 7) */

    /* Sleep does not physically transition memories (no supply is removed). But for state
     * hygiene, POWER_EnterSleep() explicitly writes MEM_SLPCFG=Active to every fsl_power-
     * managed block so stale Retention/PowerDown values left by a prior Deep-Sleep or
     * Power-Down entry are cleared. That Active mode is hard-coded in the driver — this
     * struct exposes no per-block memcon fields because Active is the only meaningful
     * value in Sleep. Per-block memory configuration is exposed by power_deep_sleep_config_t
     * (Deep Sleep is where MEM_SLPCFG per-block choice actually drives hardware). */
} power_sleep_config_t;

/*!
 * @brief Deep Sleep config.
 *
 * PD_MAIN, PD_WAKE, PD_BAT always ON.
 * The SSC P-Channel IS triggered in Deep Sleep, so PMU analog fields cause
 * actual hardware state transitions.
 *
 * @note RT2660 does not integrate PDCON domain retention (omitted for die size).
 *       The SW-controllable domain events below are only ever On
 *       (kPDCON_EventNoneOrActive) or PowerOff (kPDCON_EventPowerOff); Deep Sleep
 *       power saving comes from PMU analog/clock state and from powering domains
 *       fully off, not from domain retention.
 *
 * Fields marked [EXPERIMENTAL] may be removed or renamed in a future release.
 *
 * @note Active mode (@ref kMEMCON_PowerModeNormal) is NOT valid for most memory
 *       fields in Deep Sleep — only Retention and PowerDown are allowed. The two
 *       exceptions are @ref setWakeSramMode (WAKE_SS is always-on, so Active is
 *       safe and is the default) and @ref setComputeSram01Mode (the block has a
 *       hardware retention supply that makes Active valid, though Retention is
 *       the default). See each field's own docstring.
 */
typedef struct _power_deep_sleep_config
{
    /* Power domain events (PDCON.PDSLPCFG).
     * RT2660 has no domain retention: use kPDCON_EventNoneOrActive (On) or
     * kPDCON_EventPowerOff only. */
    pdcon_event_t setCpuDomainEvent;   /*!< PD_CPU:   On (NoneOrActive) or PowerOff */
    pdcon_event_t setNpuDomainEvent;   /*!< PD_NPU:   On (NoneOrActive) or PowerOff */
    pdcon_event_t setCommDomainEvent;  /*!< PD_COMM:  On (NoneOrActive) or PowerOff */
    pdcon_event_t setMediaDomainEvent; /*!< PD_MEDIA: On (NoneOrActive) or PowerOff */

    /* [EXPERIMENTAL] PMU analog state (POWERCON_SOC_CTRL.PMUCFG_STBY).
     * SSC P-Channel IS triggered; these fields drive actual analog transitions. */
    uint8_t setPmuMode;           /*!< [EXPERIMENTAL] PMU mode bits[22:20]: 0=HP, 2=LP, 3=RET */
    pmu_dcdc_mode_t setDcdcMode;  /*!< [EXPERIMENTAL] DCDC mode bit[7] */
    uint8_t setCoreLevel;         /*!< [EXPERIMENTAL] VDD_CORE DAC code bits[19:15] */
    pmu_ldo_mode_t setLdo0V8Mode; /*!< [EXPERIMENTAL] LDO_VDD_0V8 bits[9:8] */
    pmu_ldo_mode_t setLdo1V8Mode; /*!< [EXPERIMENTAL] LDO_VDD_1V8 bits[11:10] */
    uint8_t setLdoVdda1V8Mode;    /*!< [EXPERIMENTAL] LDO_VDDA_1V8 bits[13:12]: 0=off, 1=HP, 2=LP, 3=ULP */
    bool enableHqref;             /*!< [EXPERIMENTAL] High-quality reference enable bit[6] */
    uint8_t enableSensors;        /*!< [EXPERIMENTAL] Sensor enable mask bits[5:0]:
                                    [0]=Temp, [1]=0V8, [2]=1V8, [3]=Vdda, [4]=Core, [5]=PMU */

    /* [EXPERIMENTAL] Clock source standby enable (POWERCON_SOC_CTRL.CSRCCFG_STBY).
     * true  = keep source enabled; false = allow source to turn off.
     * Register polarity: bit=1 means source enabled in standby.
     * Default: all false (all sources gated). */
    bool enableLdoa0V8ClockSource;  /*!< [EXPERIMENTAL] LDOA 0V8 supply (bit 0) */
    bool enableFro192MClockSource;  /*!< [EXPERIMENTAL] FRO 192 MHz (bit 1) */
    bool enableFro12MClockSource;   /*!< [EXPERIMENTAL] FRO 12 MHz (bit 2) */
    bool enableMainPllClockSource;  /*!< [EXPERIMENTAL] Main PLL (bit 3) */
    bool enableCorePllClockSource;  /*!< [EXPERIMENTAL] Core PLL (bit 4) */
    bool enableSysPllClockSource;   /*!< [EXPERIMENTAL] System PLL (bit 5) */
    bool enableLdoq0V8ClockSource;  /*!< [EXPERIMENTAL] LDOQ 0V8 supply (bit 6) */
    bool enableSxoscClockSource;    /*!< [EXPERIMENTAL] SXOSC (bit 7) */
    bool enableFro12MLpClockSource; /*!< [EXPERIMENTAL] FRO 12 MHz LP (bit 8) */

    /* [EXPERIMENTAL] Root clock standby enable (POWERCON_SOC_CTRL.RCGCFG_STBY).
     * true  = keep root clock on in standby (sets  the corresponding bit).
     * false = gate root clock in standby    (clears the corresponding bit).
     * Register polarity: bit=1 means clock ENABLED (active-high).
     * Default for Deep Sleep: only enableWake1MRootClock and enableWake2MRootClock are true; all others false
     * (POWERCON wakeup-detection logic requires the 1M/2M WAKE clocks to run). */
    bool enableComputeRootClock; /*!< [EXPERIMENTAL] COMPUTE_SS root clock (bit 0) */
    bool enableMainRootClock;    /*!< [EXPERIMENTAL] MAIN_SS root clock (bit 1) */
    bool enableWakeRootClock;    /*!< [EXPERIMENTAL] WAKE_SS root clock (bit 2) */
    bool enableCommRootClock;    /*!< [EXPERIMENTAL] COMM_SS root clock (bit 3) */
    bool enableMediaRootClock;   /*!< [EXPERIMENTAL] MEDIA_SS root clock (bit 4) */
    bool enableAudioRootClock;   /*!< [EXPERIMENTAL] AUDIO_SS root clock (bit 5) */
    bool enableWake1MRootClock;  /*!< [EXPERIMENTAL] WAKE_1M root clock (bit 6); keep true for wakeup logic */
    bool enableWake2MRootClock;  /*!< [EXPERIMENTAL] WAKE_2M root clock (bit 7); keep true for wakeup logic */

    /* [EXPERIMENTAL] Memory standby modes (MEMCON_SLICE.MEM_SLPCFG).
     * Two blocks have hardware retention paths and are handled specially:
     *   - setWakeSramMode (S0 B0, Wake SRAM 8 KB): WAKE_SS is always-on across
     *     Sleep/DS/PD, so Active is a safe and valid choice in DS (and the
     *     recommended default). Retention and PowerDown are also valid; on this
     *     block they are effectively hygiene — the block cannot lose contents
     *     regardless of the SLPCFG bit value because its supply is not gated.
     *   - setComputeSram01Mode (S2 B0, OCRAM0 Memory 0/1, 72 KB / 64 KB usable):
     *     first-class always-retained slot; Retention keeps it alive across DS
     *     and PD via a hardware retention supply. Active is valid in DS but the
     *     block is on the standby voltage rail — see the field docstring.
     *     PowerDown in DS is a foot-gun (the front 64 KB of OCRAM0 commonly
     *     holds stack/heap); the driver does NOT police the value.
     * The other 7 SRAMCTL memory blocks (S2 B1-B7), the LLC cache buffer, the
     * Audio 8 KB block, and the domain TCM groups accept Retention or PowerDown
     * only (Active is not valid on those blocks in DS). */
    memcon_power_mode_t
        setWakeSramMode; /*!< [EXPERIMENTAL] Wake SRAM (S0 B0, 8 KB). Valid in DS: {Active, Retention, PowerDown}. */
    memcon_power_mode_t setComputeSram01Mode; /*!< [EXPERIMENTAL] OCRAM0 Memory 0/1 (S2 B0, 72 KB total, 64 KB usable).
                                                 Valid in DS: {Active, Retention, PowerDown}. Recommended: Retention.
                                                 WARNING: PowerDown in DS loses the front 64 KB of OCRAM0 — do not
                                                 select unless caller guarantees no live data in this block. */
    memcon_power_mode_t
        setOcram0M23Mode; /*!< [EXPERIMENTAL] OCRAM0 Memory 2/3 (S2 B1, 72 KB total, ~64 KB usable est.) */
    memcon_power_mode_t
        setOcram0M4Mode;  /*!< [EXPERIMENTAL] OCRAM0 Memory 4   (S2 B2, 64 KB total, ~56 KB usable est.) */
    memcon_power_mode_t
        setOcram0M5Mode;  /*!< [EXPERIMENTAL] OCRAM0 Memory 5   (S2 B3, 48 KB total, ~42 KB usable est.) */
    memcon_power_mode_t setOcram1M0Mode; /*!< [EXPERIMENTAL] OCRAM1 Memory 0   (S2 B4, 144 KB total, 128 KB usable) */
    memcon_power_mode_t
        setOcram1M1Mode; /*!< [EXPERIMENTAL] OCRAM1 Memory 1   (S2 B5, 112 KB total, ~99 KB usable est.) */
    memcon_power_mode_t setOcram2M0Mode; /*!< [EXPERIMENTAL] OCRAM2 Memory 0   (S2 B6, 144 KB total, 128 KB usable) */
    memcon_power_mode_t
        setOcram2M1Mode; /*!< [EXPERIMENTAL] OCRAM2 Memory 1   (S2 B7, 112 KB total, ~99 KB usable est.) */
    memcon_power_mode_t setLlcCacheMode; /*!< [EXPERIMENTAL] LLC cache 224KB (S2 B8) */
    memcon_power_mode_t setAudio8KbMode; /*!< [EXPERIMENTAL] Audio SRAM 8KB (S2 B10; block is shared with MMU LUT / ELE
                                            Instr&Data / MICFIL FIR / ASRC RAM) */
    memcon_power_mode_t setM85TcmMode;   /*!< [EXPERIMENTAL] M85 CPU TCM + cache (S4 B0–B3, S5 B0) */
    memcon_power_mode_t setNpuTcmMode;   /*!< [EXPERIMENTAL] NPU TCM (S6 B0, S7 B0) */
    memcon_power_mode_t setCommTcmMode;  /*!< [EXPERIMENTAL] COMM SRAM (S10 B0, S11 B0) */
    memcon_power_mode_t setMediaTcmMode; /*!< [EXPERIMENTAL] Media SRAM (S9 B0) */
} power_deep_sleep_config_t;

/*!
 * @brief Power Down config.
 *
 * Two memcon fields — one per block whose retention supply survives Power Down.
 * All other memcon blocks lose their supply and their contents in Power Down
 * regardless of `MEM_SLPCFG` value, so no field is exposed for them and the
 * driver issues no writes for them.
 *
 * Domain events and PMU state are fixed by the driver (all SW-controllable
 * domains power off; PMU→RET; DCDC off).
 *
 * @note Valid values for both memory fields in Power Down:
 *       @ref kMEMCON_PowerModeRetention and @ref kMEMCON_PowerModePowerDown.
 *       @ref kMEMCON_PowerModeNormal (Active) is semantically null in PD
 *       (VDD_CORE is off, no bus clock) and is not offered as a valid caller
 *       choice by the demo `g_powerModeTable`; the driver does not reject it if
 *       written but treats it functionally as Retention on both blocks (they
 *       are on always-on retention paths that do not depend on the SLPCFG bit
 *       being 0 vs 1).
 *
 * @note POWER_EnterPowerDown() does NOT return.  Wakeup triggers a fast PoR.
 */
typedef struct _power_down_config
{
    memcon_power_mode_t setWakeSramMode; /*!< Wake SRAM (S0 B0, 8 KB). Valid in PD: {Retention, PowerDown}. */
    memcon_power_mode_t
        setComputeSram01Mode; /*!< OCRAM0 Memory 0/1 (S2 B0, 64 KB usable). Valid in PD: {Retention, PowerDown}. This is
                                 the only block whose contents can survive Power Down; select Retention when the
                                 application needs OCRAM0 M0/1 contents preserved across the PoR wakeup boot. */
} power_down_config_t;

/*!
 * @brief Deep Power Down config - covers both DPD1 and DPD2 variants.
 *
 * DPD1 (retainVbatSram=true):  VBAT_SS powered; 2 KB VBAT SRAM retained.
 * DPD2 (retainVbatSram=false): VBAT_SS off; PMIC_CTRL asserted (VDD_PMU removed).
 *
 * @note This function does NOT return.  Wakeup via PMIC restoring VDD_PMU.
 */
typedef struct _power_deep_power_down_config
{
    bool retainVbatSram; /*!< true=DPD1 (VBAT_SS powered, SRAM retained), false=DPD2 (PMIC_CTRL asserted). */
} power_deep_power_down_config_t;

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * @name Initialisation
 * @{
 */

/*!
 * @brief One-time hardware baseline setup: POWERCON/PDCON function clocks and original body-bias mode,
 *        standby gating baseline, active-mode clock sources, NPU/Media/Comm domain power-up,
 *        and MEMCON slice init.
 *
 * Call once at boot, before POWER_SetPolicy(), Run transitions or deep standby entry.
 * With PMU_DRIVER_UPDATE_TRIM_VALUE enabled, cache ANA_CFG12/13 mode_sel using
 * TRIM_SEL; the fuse shadow must be loaded and fuse-read errors are asserted.
 * Otherwise no mode cache or fuse initializer is used; Run entry directly selects
 * FBB Full for HP/Normal and ZBB for Low Leakage.
 * Run and standby changes do not overwrite a cached fuse mode or ROM-applied well trims.
 * Successful initialization is a precondition for
 * subsequent Run transitions and deep standby entry; no initialization status is retained.
 * Not safe to call more than once (re-runs the one-time PDCON/MEMCON bring-up).
 */
void POWER_Init(void);

/*!
 * @brief Fill power_policy_config_t with hardware reset defaults.
 *
 * All CMC and SSC steps set to Handshake mode; CSSI enabled and unlocked;
 * handshakeRouting set to NULL (POWER_SetPolicy will apply POR-default routing).
 *
 * @param config  Pointer to config struct to populate.  Must not be NULL.
 */
void POWER_GetDefaultPolicyConfig(power_policy_config_t *config);

/*!
 * @brief Applies CMC and SSC step settings and optional handshake routing.
 *
 * Call after POWER_Init(). A NULL handshakeRouting leaves the current routing
 * unchanged. Updating the policy does not repeat domain or memory initialization.
 *
 * @param config  Pointer to policy configuration. Must not be NULL.
 *                Call POWER_GetDefaultPolicyConfig() first to populate defaults,
 *                then adjust fields as needed before passing to this function.
 */
void POWER_SetPolicy(const power_policy_config_t *config);

/*!
 * @brief Register (or clear) board-supplied external-regulator hooks.
 *
 * When a non-NULL @p hooks is registered, `POWER_EnterHpRun`/`EnterNormalRun`/`EnterLlRun` call
 * `hooks->setCoreVoltage()` instead of programming the on-chip DCDC, and `POWER_EnterDeepSleep`/
 * `EnterPowerDown`/`EnterDeepPowerDown` call `hooks->setStandbyTarget()` for their low-power entry.
 * Pass NULL to fall back to the on-chip DCDC path (the default). Call before the first
 * `POWER_Enter*()` call if the board wants the external-regulator path from the very first
 * transition — in particular, before the boot-clock ramp to HP run, which needs VDD_CORE already
 * at its HP set point.
 *
 * @param hooks  Pointer to a board-owned, statically-allocated `power_ext_regulator_hooks_t`
 *               (the driver stores the pointer, not a copy), or NULL to clear.
 */
void POWER_SetExtRegulatorHooks(const power_ext_regulator_hooks_t *hooks);

/*!
 * @brief Fill power_handshake_routing_config_t with POR-default routing values.
 *
 * All HSK_SEL fields are set to 0 (hardware reset default).
 * All domainHsk entries are set to 0 (no explicit handshake units).
 *
 * @param config  Pointer to config struct to populate.  Must not be NULL.
 */
void POWER_GetDefaultHandshakeRoutingConfig(power_handshake_routing_config_t *config);

/*!
 * @brief Apply the init-time SoC handshake routing configuration.
 *
 * Writes POWERCON HSK_SEL registers and PDCON HSKCTRL for all six domains.
 * Must be called after POWER_InitStepCtrl() and before the first standby entry.
 * Call with POR-default config (from POWER_GetDefaultHandshakeRoutingConfig()) for the
 * standard routing, or customize fields for non-default routing.
 *
 * @param config  Pointer to handshake routing config.  Must not be NULL.
 */
void POWER_SetHandshakeRouting(const power_handshake_routing_config_t *config);

/*! @} */

/*!
 * @name Wakeup Source Control
 * @{
 */

/*!
 * @brief Accumulates a wakeup source into the driver-private SW state.
 *
 * No register access; registers are written inside POWER_Enter*() via
 * POWER_ApplyWakeupSources().  State persists across Sleep/Deep Sleep entries.
 *
 * @param source  Encoded wakeup source.  Construct with @ref POWER_WAKEUP_IRQ,
 *                @ref POWER_WAKEUP_MAIN_DMA, or @ref POWER_WAKEUP_WAKE_DMA.
 */
void POWER_EnableWakeupSource(power_wakeup_source_t source);

/*!
 * @brief Removes a wakeup source from the driver-private SW state.
 *
 * @param source  Encoded wakeup source, same value as passed to
 *                @ref POWER_EnableWakeupSource.
 */
void POWER_DisableWakeupSource(power_wakeup_source_t source);

/*!
 * @brief Masks all accumulated wakeup sources (IRQ, DMA, debug).
 *
 * Call before re-configuring the wakeup source between consecutive standby entries.
 */
void POWER_ClearAllWakeupSources(void);

/*!
 * @brief Flushes the accumulated SW wakeup masks to the CMC0/1/2 hardware registers.
 *
 * Writes each driver-private shadow mask to the CMC that owns it on RT2660:
 *   - CMC0 IRQ_WAKEUP_MASK  <- IRQ wakeup shadow (CPU / M85 core)
 *   - CMC1 DMA_WAKEUP_MASK  <- MAIN-domain DMA wakeup shadow
 *   - CMC2 DMA_WAKEUP_MASK  <- WAKE-domain DMA wakeup shadow
 *
 * This is called automatically inside every POWER_Enter*() before WFI, so an
 * application that always enters low power through those APIs does not need to
 * call it.  It is exposed for callers that arm wakeup sources ahead of a bare
 * @c __WFI() outside the POWER_Enter*() paths, or that want the CMC mask
 * registers written immediately after POWER_EnableWakeupSource() /
 * POWER_DisableWakeupSource() (e.g. for inspection).  The function is idempotent
 * — it rewrites all CMC masks from the shadow arrays — so an extra call before a
 * POWER_Enter*() is harmless.
 */
void POWER_ApplyWakeupSources(void);

/*! @} */

/*!
 * @name Active Mode Control
 * @{
 */

/*!
 * @brief Software-triggered power domain state change during active operation.
 *
 * @param domain  Target power domain. See @ref power_domain_t.
 * @param event   Target event. See @ref pdcon_event_t. RT2660 does not integrate PDCON
 *                domain retention, so use kPDCON_EventNoneOrActive (On) or
 *                kPDCON_EventPowerOff only; kPDCON_EventRetention must not be used.
 * @retval kStatus_Success  Transition completed.
 */
status_t POWER_SetDomainRunMode(power_domain_t domain, pdcon_event_t event);

/*!
 * @brief Set SRAM block active-mode power state and apply immediately.
 *
 * @param mem   Memory identifier.  See @ref power_memory_t.
 * @param mode  Target power mode.  See @ref memcon_power_mode_t.
 * @retval kStatus_Success            Configuration applied.
 * @retval kStatus_InvalidArgument    Memory does not support SW trigger.
 */
status_t POWER_SetMemoryRunMode(power_memory_t mem, memcon_power_mode_t mode);

/*!
 * @brief Enable a subsystem root clock during active mode.
 *
 * RMW sets the corresponding bit in POWERCON_SOC_CTRL.RCGCFG_ACTIVE.
 * Direct register write - no P-Channel trigger required.
 *
 * @param ss  Subsystem root clock identifier.
 */
void POWER_EnableRunRootClock(power_root_clock_t ss);

/*!
 * @brief Disable a subsystem root clock during active mode.
 *
 * RMW clears the corresponding bit in POWERCON_SOC_CTRL.RCGCFG_ACTIVE.
 * Caller MUST ensure no active consumer depends on this root clock.
 * Direct register write - no P-Channel trigger required.
 *
 * @param ss  Subsystem root clock identifier.
 */
void POWER_DisableRunRootClock(power_root_clock_t ss);

/*!
 * @brief Start a Run clock source and its LDO under one Blocking ownership interval.
 *
 * POWER_Init() must have enabled the controller function clocks before use.
 * Called by SDK CLOCK after source analog setup. Require VDDA HP. First enable
 * HQREF and request its supplying LDO, preserving VOUT_SEL and BIAS_SEL, including
 * configured boost. Complete LDO startup and its dedicated Active request before
 * transferring the source request and starting its FSM if needed. Both steps
 * share one ownership interval. Supply activation does not use regulator Get/Set.
 * FRO12M_LP has no independent ready indication. Audio and Video PLL reference
 * gates are controlled by SDK CLOCK and have no Power clock-source identifiers.
 * Preserve voltage trims, other consumers and PMU Active settings. Wait without
 * a timeout; do not call while owning the regulator-control lock or from an ISR
 * that may have preempted its owner. The caller controls global IRQ policy.
 * @param src Logical clock source from power_clock_source_t.
 */
void POWER_EnableRunClockSource(power_clock_source_t src);

/*!
 * @brief Stop a Run source while retaining its LDO request, using Blocking ownership.
 *
 * The caller first quiesces every user of this clock. Release the source Active
 * request and send source OFF. No LDO OFF
 * is sent. Its owner must explicitly release the LDO after consumers stop.
 * Use Single Set or batch for LDO disable.
 * Do not call while already owning the regulator-control lock.
 * @param src Logical clock source from power_clock_source_t.
 */
void POWER_DisableRunClockSource(power_clock_source_t src);

/*!
 * @brief Apply the complete regulator batch using Blocking ownership.
 *
 * Preserve the legacy void signature. The caller provides valid configurations
 * and satisfies the hardware prerequisites. Wait for one owner, apply non-NULL
 * members and complete their transfers, then release once. No whole-batch
 * validation or rollback is provided. See the NonBlocking entry for status.
 * The bundle pointer must be non-NULL; this caller precondition is asserted.
 * An empty bundle with all members NULL is valid and preserves every output.
 * @param config Optional output and VDD_PMU monitor targets; bundle must be non-NULL.
 */
void POWER_SetRunRegulatorsConfig(const power_run_regulators_config_t *config);

/*!
 * @brief Assert or deassert the PMIC standby request while the chip is in Run mode.
 *
 * Writes PMICCFG_ACTIVE: enable=true sets PMIC_MODE[1:0]=1 (standby request asserted);
 * enable=false clears the field (no standby request).
 * Takes effect immediately - no P-Channel trigger is required.
 *
 * @param enable  true = assert PMIC standby request; false = deassert.
 */
void POWER_EnableRunPmicStandbyRequest(bool enable);

/*!
 * @brief Request system power removal through PMIC_ON_REQ in non-PMIC mode.
 *
 * Sets only VBATCON CTRL[TOSP], preserving the other CTRL fields. The caller
 * must configure wake sources and finish system shutdown preparation first.
 * This is the final power-off request, not a reversible regulator disable.
 * VDD_PMU can disappear before this function returns; a return does not confirm
 * that power has been removed. This function does not execute a DPD sequence.
 *
 */
void POWER_RequestSystemPowerOff(void);

/*!
 * @brief Try once to own all shared Run regulator control registers.
 *
 * Does not mask global interrupts or wait for another owner. On this single-core
 * CM85 target, the SDK local compare-and-set uses exclusive word accesses.
 * It retries interrupted exclusive stores, not ownership contention. Hold it
 * across Get, target construction, Set, completion and caller bookkeeping.
 * The caller also owns interrupt and scheduler policy. A Zephyr caller that
 * requires a non-preemptible sequence establishes it before TryLock and
 * restores that policy only after Unlock. Neither API changes IRQ state.
 * @retval kStatus_Success Ownership acquired.
 * @retval kStatus_Busy Ownership was unavailable.
 */
status_t POWER_TryLockRunRegulatorCtrl(void);

/*!
 * @brief Release ownership acquired by this caller; leave global IRQ state unchanged.
 *
 * A release barrier precedes one naturally aligned 32-bit store to the local
 * ownership flag. Complete protected register access and bookkeeping first.
 * This is not a read-modify-write; no exclusive loop or IRQ masking is needed.
 */
void POWER_UnlockRunRegulatorCtrl(void);

/*!
 * @brief Read one output's coordinated Run state with ownership held.
 *
 * POWER_Init() and a valid Run controller/supply configuration are caller preconditions.
 * ID-to-type mapping: Dcdc -> pmu_dcdc_config_t; Ldo0V8 ->
 * pmu_ldo_vdd0v8_config_t; Ldo1V8 -> pmu_ldo_vdd1v8_config_t; LdoVdda ->
 * pmu_ldo_vdda1v8_config_t; Ldoa/Ldoq -> power_cgu_ldo_config_t.
 * The caller supplies a correctly typed, aligned object of sufficient size.
 * A void pointer cannot identify a mismatched object type. Get fills every member
 * of the selected configuration. PMU analog settings, limiter, sensor thresholds
 * and IRQ/reset routes are read from PMU; mode and sensorEnable come from POWERCON.
 * Set still updates only dynamic members. Initialize static settings through PMU
 * APIs; PWM compensation is separate and is not read by this interface.
 * Bypass and DCDC fine trim are read-only observations used to interpret
 * connection and voltage.
 * DCDC mode comes from POWERCON Active; coarse/fine voltage fields are read from
 * the PMU analog register, not inferred from the POWERCON request.
 * Main LDO mode reports the effective mode: global PMU_HP overrides stored
 * LP/Off fields and is returned as HP. Writing this result back can therefore
 * normalize a previously overridden per-output field to HP.
 * CGU enabled is the dedicated Active request. Get does not report readiness;
 * Set performs any required startup and waits until the requested rail is ready.
 * CGU voltSel is the base VOUT_SEL selection, even when BIAS_SEL boost is enabled.
 * Get does not report boost, bypass policy or actual output voltage.
 * @param id Output identity.
 * @param config Destination object selected by id. Must not be NULL.
 * @retval kStatus_Success Configuration read.
 * @retval kStatus_InvalidArgument Invalid output identity.
 */
status_t POWER_GetRunSingleRegulatorConfig(power_regulator_t id, void *config);

/*!
 * @brief Apply one output's dynamic configuration with ownership held.
 *
 * Uses the same ID-to-type mapping as Get. The caller preserves dynamic fields it does
 * not intend to change, normally by Get/modify/Set under one ownership interval.
 * The controller must have been initialized by POWER_Init().
 * The caller provides valid field encodings and satisfies sensor, PMU mode,
 * body-bias, protection and upstream-supply prerequisites. CGU trim changes
 * require a quiescent rail. Apply the configuration directly; no whole-target
 * validation or rollback is performed. Preserve unrelated outputs and Standby.
 * Wait for P_OVER and any required FSM completion. P_OVER uses POWERCON_PSTATE_UPDATE_TIMEOUT;
 * a timeout does not cancel the transfer. Resolve the controller before retrying.
 * This function neither
 * acquires nor releases ownership. CGU has no bypass control.
 * DCDC analog/PWM/threshold/protection settings must first be programmed with
 * PMU_ConfigDcdc and the separate PMU_ConfigDcdcPwmMode. This Set uses
 * only DCDC mode, coarse voutAdj and sensorEnable. Initialize the fine adjustment
 * to zero for exact 25 mV targets. The PMU coarse field and POWERCON request are
 * updated together; fine adjustment is preserved. Main LDOs use mode, voltSel, lpVoltSel where present,
 * and sensorEnable; PMU_ConfigLdo* initializes their limiter, bypass, thresholds
 * and actions separately. Static members are not rewritten by Power Set.
 * Initialize sensor actions even for an initially Off output so later enable
 * needs only its sensor gate. CGU voltSel is base millivolts, converted internally;
 * existing BIAS_SEL and bypass bits are preserved.
 * @param id Output identity.
 * @param config Const object selected by id, with its dynamic members initialized. Must not be NULL.
 * @retval kStatus_Success Target completed.
 * @retval kStatus_InvalidArgument Unsupported CGU millivolts.
 * @retval kStatus_Timeout POWERCON completion polling budget expired.
 */
status_t POWER_SetRunSingleRegulatorConfig(power_regulator_t id, const void *config);

/*!
 * @brief Try once for complete batch ownership, then synchronously finish the batch.
 *
 * All supplied targets participate in one ownership interval. The caller
 * provides valid configurations and hardware prerequisites after POWER_Init(). Apply explicitly
 * disabled CGU LDOs, PMU voltage trims and Active requests, then enabled CGU LDOs;
 * wait for their transfers without dropping ownership. NULL members preserve their outputs. An all-NULL
 * bundle performs no hardware operation. Invalid configurations are outside
 * the contract; there is no whole-batch validation or rollback. Initialize the
 * VDD_PMU monitor thresholds/actions with PMU_ConfigVddPmu before using its gate.
 * The bundle pointer must be non-NULL; this caller precondition is asserted.
 * There is no NULL-pointer error return. NULL members of a valid bundle omit targets.
 * @param config Optional output and VDD_PMU monitor targets; bundle must be non-NULL.
 * @retval kStatus_Success Batch completed or all members are NULL.
 * @retval kStatus_Busy Ownership unavailable.
 * @retval kStatus_InvalidArgument Unsupported CGU millivolt target.
 * @retval kStatus_Timeout POWERCON completion polling budget expired; transfer is not cancelled.
 */
status_t POWER_SetRunRegulatorsConfigNonBlocking(const power_run_regulators_config_t *config);

/*!
 * @brief Switch to HP Run with a caller-selected DCDC voltage; recommended target 900 mV.
 *
 * Run performance upgrades and same-mode updates apply voltage, then body bias,
 * before the clock callback; downgrades change clocks, then voltage, then body bias.
 * The voltage setter encodes the PMU coarse adjustment and clears fine adjustment, then
 * synchronizes POWERCON. Protection and monitoring settings remain unchanged.
 * The external-regulator path passes millivolts directly to the board hook without
 * reading or changing on-chip DAC voltage fields. The caller qualifies the target voltage.
 * When PMU_DRIVER_UPDATE_TRIM_VALUE is enabled, restore mode_sel cached by POWER_Init()
 * (zero is valid ZBB). Otherwise directly request FBB Full without a mode cache.
 * Runtime changes never overwrite the fuse cache or re-read the fuse.
 * Apply the selected body-bias target once, including zero. ROM-applied well trims
 * remain unchanged, including legitimate zero trims. Uses Blocking power steps.
 *
 * @param dcdcVoltageMv DCDC target, 700..975 mV inclusive in 25 mV steps.
 *        The caller qualifies voltage against its clock, load and protection policy.
 * @param clockCb  Callback invoked at the point in the sequence where CCM
 *                 frequencies should be changed to HP values.  May be NULL.
 */
void POWER_EnterHpRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb);

/*!
 * @brief Switch to Normal Run with a caller-selected DCDC voltage; recommended target 800 mV.
 *
 * Use the body-bias policy in POWER_EnterHpRun(), preserving ROM trim.
 *
 * @param dcdcVoltageMv DCDC target, 700..975 mV inclusive in 25 mV steps.
 *        The caller qualifies voltage against its clock, load and protection policy.
 * @param clockCb  Callback invoked at the point where CCM frequencies should
 *                 be changed to Normal run values.  May be NULL.
 */
void POWER_EnterNormalRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb);

/*!
 * @brief Switch to Low Leakage Run (ZBB) with a caller-selected DCDC voltage; recommended target 800 mV.
 *
 * Set the hardware BB mode to zero without changing a cached fuse mode.
 * Later HP/Normal transitions use the body-bias policy in POWER_EnterHpRun().
 *
 * @param dcdcVoltageMv DCDC target, 700..975 mV inclusive in 25 mV steps.
 *        The caller qualifies voltage against its clock, load and protection policy.
 * @param clockCb  Callback invoked at the point where CCM frequencies should
 *                 be changed to Low Leakage Run values.  May be NULL.
 */
void POWER_EnterLlRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb);

/*!
 * @brief Get the current active run mode.
 *
 * Classifies the run mode from the CPU core clock frequency
 * (`CLOCK_GetRootClockFreq(kCLOCK_Root_CMPT_cpu_clk)`): >= 900 MHz -> HP,
 * >= 700 MHz -> Normal, otherwise -> Low Leakage. Thresholds carry margin because
 * Normal Run is typically ~792 MHz rather than an exact 800 MHz.
 *
 * Reflects the instantaneous core frequency, so query it from a settled
 * operating point (not mid-transition, and not while the CPU is transiently
 * parked on a low-frequency source).
 *
 * @return The current @ref power_run_mode_t.
 */
power_run_mode_t POWER_GetCurrentRunMode(void);

/*!
 * @brief Unified run-mode entry point.
 *
 * The Run entry owns the power phases, releasing ownership only around the
 * synchronous void clock callback. Without a callback, one ownership interval
 * covers the complete sequence. The caller serializes the full V/f sequence
 * across the callback. Failed power operations assert in debug builds; use
 * NonBlocking for status reporting. The caller configures and qualifies clocks.
 * POWER_Init() and the required Run supply configuration are preconditions.
 *
 * @param runMode  Target run mode.
 * @param dcdcVoltageMv DCDC target, 700..975 mV inclusive in 25 mV steps.
 *        The caller qualifies voltage against its clock, load and protection policy.
 * @param clockCb  Callback invoked at the point in the sequence where CCM
 *                 frequencies should be changed to @p runMode's values.  May be NULL.
 */
void POWER_EnterRunMode(power_run_mode_t runMode, uint32_t dcdcVoltageMv, power_clock_cb_t clockCb);

/*!
 * @brief Enter a Run mode using one ownership attempt per power phase.
 *
 * Only ownership acquisition is nonblocking. POWERCON completion uses
 * POWERCON_PSTATE_UPDATE_TIMEOUT; CGU still waits for readiness, and body-bias updates honor
 * PMU_BB_UPDATE_TIMEOUT when configured.
 * Release ownership before calling the existing void clockCb;
 * the callback may call SDK CLOCK, whose Power source operations remain Blocking.
 * Reacquire only when a post-callback power phase is needed. With NULL, retain
 * ownership throughout. The caller serializes the complete voltage/body-bias/clock
 * sequence and qualifies the resulting clocks; no end-of-sequence readback is done.
 * A later Busy result does not undo an earlier completed power step or callback.
 * On-chip voltage updates both PMU and POWERCON fields.
 * External targets are passed directly to the board setter, whose status reports
 * voltage completion; on-chip DAC fields are not used to infer or confirm PMIC voltage.
 * For both regulator paths, current and target Run modes determine ordering:
 * upgrades/same-mode updates apply voltage, then body bias, then clocks;
 * downgrades apply clocks, then voltage, then body bias.
 * HP/Normal use the cached fuse mode when PMU_DRIVER_UPDATE_TRIM_VALUE is enabled,
 * otherwise FBB Full directly. Low Leakage always requests ZBB. Neither path uses
 * well trim or the current mode to infer the target, and all modes preserve ROM trim.
 * @param runMode Target HP, Normal or Low Leakage Run mode.
 * @param dcdcVoltageMv DCDC target, 700..975 mV inclusive in 25 mV steps.
 *        The caller qualifies voltage against its clock, load and protection policy.
 * @param clockCb Optional synchronous void clock callback.
 * @retval kStatus_Success Sequence completed.
 * @retval kStatus_Busy Ownership unavailable.
 * @retval kStatus_OutOfRange Voltage outside 700..975 mV.
 * @retval kStatus_InvalidArgument Voltage not on the 25 mV grid.
 * @retval kStatus_Fail Body-bias update or board voltage hook failed.
 * @retval kStatus_Timeout POWERCON or configured body-bias polling budget expired.
 */
status_t POWER_EnterRunModeNonBlocking(power_run_mode_t runMode, uint32_t dcdcVoltageMv, power_clock_cb_t clockCb);

/*! @} */

/*!
 * @name Standby Entry
 * @{
 */

/*!
 * @brief Configure whether the CSSI/ELS LP handshake is bypassed on standby entry.
 *
 * The full production handshake communicates with the CSSI (S110 / ELE) security
 * subsystem via MU before each low-power entry.  CSSI must grant permission before
 * the entry sequence proceeds; if CSSI denies, POWER_EnterSleep() and
 * POWER_EnterDeepSleep() return @ref kStatus_Fail.
 *
 * @warning TEST ONLY - bypass mode is the default (bypass=true) because CSSI
 *          firmware is not yet available for early bring-up testing.  Call
 *          POWER_SetCssiLpHandshakeBypass(false) before production validation
 *          once CSSI firmware is ready.  Do NOT ship products with bypass=true.
 *
 * Communication with CSSI uses the Messaging Unit (MU).  The full handshake
 * sequence will be added here when the CSSI firmware MU protocol is finalised.
 *
 * @param bypass  true  = skip CSSI handshake entirely (TEST ONLY, default).
 *                false = perform the full MU + MODCON handshake.
 */
void POWER_SetCssiLpHandshakeBypass(bool bypass);

/*!
 * @brief Enter Sleep mode; returns after wakeup.
 *
 * @note PLL clock outputs: if MAINPLL or SYSPLL was kept enabled in standby
 *       (config->enableMainPllClockSource / config->enableSysPllClockSource = true), only the DIV4 output of each
 *       PLL is automatically re-enabled by hardware on wakeup.  All other outputs
 *       (DIV5, DIV8, DIV10, DIV20, PFD0/1/2) remain gated.  The caller must
 *       re-enable any required non-DIV4 PLL outputs after this function returns.
 *
 * @param config  Pointer to sleep configuration.
 * @retval kStatus_Success         Wakeup occurred normally.
 * @retval kStatus_InvalidArgument config is NULL.
 * @retval kStatus_Fail            CSSI denied LP entry (bypass=false only).
 */
status_t POWER_EnterSleep(const power_sleep_config_t *config);

/*!
 * @brief Enter Deep Sleep mode; returns after wakeup (~150 µs restore).
 *
 * WAKE-domain LPUART clocks are gated during Deep Sleep.  If a WAKE-domain
 * LPUART is active, the caller must stop transmitting and deinitialize the
 * peripheral before entry, and reinitialize it after return.
 *
 * @pre The M85 CPU core clock (SYSCON CCM root clock 1) must be sourced from
 *      COREPLL before calling this function.  MAINPLL and SYSPLL are typically
 *      gated during Deep Sleep standby; running the CPU from a MAINPLL/SYSPLL-
 *      derived clock at WFI will cause the CPU to stall when those PLLs are
 *      gated by POWERCON.  COREPLL frequency is preserved across Deep Sleep
 *      without a reset, so no CPU clock restoration is needed after return.
 *
 * @note PLL clock outputs: on wakeup from Deep Sleep, only the DIV4 output of
 *       MAINPLL and SYSPLL is automatically re-enabled by hardware.  All other
 *       outputs (DIV5, DIV8, DIV10, DIV20, PFD0/1/2) remain gated.  The caller
 *       must re-enable any required non-DIV4 PLL outputs after this function
 *       returns before using peripherals that depend on them.
 *
 * @note This function returns only when M85 TCM and stack memory were retained
 *       (setM85TcmMode = kMEMCON_PowerModeRetention).  If TCM was powered off the
 *       wakeup path is a PoR reboot and this function never returns.
 *
 * Save the current body-bias mode and MAIN TCM force-alive bit before switching
 * to ZBB. Restore them on wakeup and on aborted entry. Well trims are preserved.
 * A timeout may leave a bias update in progress. Neither failure status guarantees
 * that Run bias has been restored.
 *
 * @param config  Pointer to deep sleep configuration.
 * @retval kStatus_Success         Wakeup occurred normally.
 * @retval kStatus_InvalidArgument config is NULL.
 * @retval kStatus_Fail            CSSI or PMIC rejected entry, or body bias was not ready or failed.
 * @retval kStatus_Timeout         Body-bias update or restoration did not complete.
 */
status_t POWER_EnterDeepSleep(const power_deep_sleep_config_t *config);

/*!
 * @brief Enter Power Down mode.
 *
 * On successful entry the CPU does not return: wakeup triggers a fast PoR.
 * A failed PMIC standby hook restores the preceding Run policy's body
 * bias (or ZBB for Low Leakage) before returning its failure. Body-bias update/restoration
 * errors are propagated. Successful PoR wakeup reloads the ROM configuration.
 *
 * @param config  Pointer to power down configuration.  Must not be NULL.
 * @retval kStatus_Fail CSSI or body-bias update/restoration failed.
 * @retval kStatus_Timeout Body-bias update timed out when configured.
 */
status_t POWER_EnterPowerDown(const power_down_config_t *config);

/*!
 * @brief Enter Deep Power Down mode.
 *
 * On successful entry the CPU does not return: wakeup via PMIC restoring
 * VDD_PMU triggers a PoR.  Configure VBATCON wakeup latches directly before
 * calling this function.
 * A failed PMIC standby hook restores the preceding Run policy's body
 * bias (or ZBB for Low Leakage) before returning its failure. Body-bias update/restoration
 * errors are propagated. Successful PoR wakeup reloads the ROM configuration.
 *
 * @param config  Pointer to deep power down configuration.  Must not be NULL.
 * @retval kStatus_Fail CSSI or body-bias update/restoration failed.
 * @retval kStatus_Timeout Body-bias update timed out when configured.
 */
status_t POWER_EnterDeepPowerDown(const power_deep_power_down_config_t *config);

/*!
 * @brief Unified low-power entry point.
 *
 * Dispatches to POWER_EnterSleep() / POWER_EnterDeepSleep() / POWER_EnterPowerDown() /
 * POWER_EnterDeepPowerDown() based on @p lowPowerMode.
 *
 * @param lowPowerMode  Target low-power mode.
 * @param lpModeConfig  Pointer to the config struct matching @p lowPowerMode:
 *                       power_sleep_config_t for kPOWER_Sleep,
 *                       power_deep_sleep_config_t for kPOWER_DeepSleep,
 *                       power_down_config_t for kPOWER_PowerDown,
 *                       power_deep_power_down_config_t for kPOWER_DeepPowerDown.
 *                       Must not be NULL.
 * @retval kStatus_Success         Wakeup occurred normally (Sleep / Deep Sleep only).
 * @retval kStatus_InvalidArgument lpModeConfig is NULL.
 * @retval kStatus_Fail            CSSI denied LP entry (bypass=false only).
 */
status_t POWER_EnterLowPowerMode(power_low_power_mode_t lowPowerMode, const void *lpModeConfig);

/*!
 * @brief Set the low-power mode for a memory region.
 *
 * @param mem  Target memory region.
 * @param mode  Low-power mode to set.
 * @retval kStatus_Success         Operation completed successfully.
 * @retval kStatus_InvalidArgument Invalid memory region or power mode.
 */
status_t POWER_SetMemoryLowPowerMode(power_memory_t mem, memcon_power_mode_t mode);
/*! @} */

#if defined(__cplusplus)
}
#endif

/*!
 * @}
 */
#endif /* FSL_POWER_H */
