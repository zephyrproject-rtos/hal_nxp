/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FSL_POWER_H
#define FSL_POWER_H

#include "fsl_common.h"

/*!
 * @addtogroup power
 * @{
 */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @name Driver version */
/*@{*/
/*! @brief power driver version 1.0.0. */
#define FSL_POWER_DRIVER_VERSION (MAKE_VERSION(1, 0, 0))
/*@}*/

/*!
 * @brief The four low-power modes of the PMRC, matching POWER_EnterSleep() / POWER_EnterDeepSleep() /
 *        POWER_EnterPowerDown() / POWER_EnterDeepPowerDown().
 *
 * | Mode            | VDD_DIG | VDD_MEM          | RAM                   | Wakes on                       | Wake-up |
 * |-----------------|---------|------------------|-----------------------|--------------------------------|---------|
 * | Sleep           | on      | on               | kept                  | any enabled interrupt          | resume  |
 * | Deep-sleep      | lowered | lowered          | kept (*Lp setting)    | wake-up source, pin, LF timer  | resume  |
 * | Power-down      | off     | retention level  | selected ones kept    | pin, LF timer                  | reboot  |
 * | Deep-power-down | off     | off              | lost                  | pin, LF timer                  | reboot  |
 */
typedef enum _power_low_power_mode
{
    kPOWER_Sleep         = 0U, /*!< POWER_EnterSleep(). The PMRC is not involved. */
    kPOWER_DeepSleep     = 1U, /*!< POWER_EnterDeepSleep(), ModeControl.LpMode = 0. */
    kPOWER_PowerDown     = 2U, /*!< POWER_EnterPowerDown(), ModeControl.LpMode = 1. */
    kPOWER_DeepPowerDown = 3U, /*!< POWER_EnterDeepPowerDown(), ModeControl.LpMode = 2. */
} power_low_power_mode_t;

/*!
 * @brief Active power modes (APM): VDD_DIG and VDD_MEM levels for a maximum clock speed.
 *
 * | Mode | VDD_DIG | VDD_MEM | Max CPU clock |
 * |------|---------|---------|---------------|
 * | APM0 | 0.5 V   | 0.75 V  | 100 MHz       |
 * | APM1 | 0.6 V   | 0.75 V  | 100 MHz       |
 * | APM2 | 0.7 V   | 0.8 V   | 200 MHz       |
 * | APM3 | 0.8 V   | 0.8 V   | 300 MHz       |
 * | APM4 | 0.9 V   | 0.9 V   | 400 MHz       |
 */
typedef enum _power_active_mode
{
    kPOWER_ActiveMode0 = 0U, /*!< APM0, ultra low power. */
    kPOWER_ActiveMode1 = 1U, /*!< APM1, low power. */
    kPOWER_ActiveMode2 = 2U, /*!< APM2, intermediate power and performance. Reset default. */
    kPOWER_ActiveMode3 = 3U, /*!< APM3, high performance. */
    kPOWER_ActiveMode4 = 4U, /*!< APM4, overdrive. */
} power_active_mode_t;

/*!
 * @name Memories
 * @{
 */

/*!
 * @brief Builds a memory id: PMRC memory register index (0 = CtrlssCm55Ram), first field and number of fields.
 *
 * Every field is one RAM instance (2 bits in the *Active and *Lp registers).
 */
#define POWER_MEM_ID(reg, first, count) (((uint32_t)(reg) << 16U) | ((uint32_t)(first) << 8U) | (uint32_t)(count))

/*!
 * @brief One instance of a memory group, e.g. POWER_MEM_INSTANCE(kPOWER_MemCtrlssItcm, 3U) for ITCM3.
 *
 * @p n must be lower than the number of instances of the group. The result is not one of the enumerators of
 * power_memory_t.
 */
#define POWER_MEM_INSTANCE(mem, n) \
    ((power_memory_t)(((uint32_t)(mem)&0xFFFF0000U) | (((((uint32_t)(mem) >> 8U) & 0xFFU) + (uint32_t)(n)) << 8U) | 1U))

/*!
 * @brief Memories whose power the PMRC controls, as groups of RAM instances.
 *
 * A group sets all its instances with one register write; use POWER_MEM_INSTANCE() for a single instance.
 * The NSS U85 RAM is supplied by VDD_DIG and is not controlled here. The CTRLSS ROMs are controlled through the
 * deep-sleep configuration (see power_deep_sleep_config_t::romPowerDownMask). The CTRLSS CM55 cache RAMs may only
 * leave the active mode while the CM55 cache is disabled.
 */
typedef enum _power_memory
{
    /* CTRLSS CM55 */
    kPOWER_MemCtrlssItcm      = POWER_MEM_ID(0U, 0U, 8U),  /*!< ITCM0-7 */
    kPOWER_MemCtrlssDtcm      = POWER_MEM_ID(0U, 8U, 8U),  /*!< DTCM0-7 */
    kPOWER_MemCtrlssDcache    = POWER_MEM_ID(1U, 0U, 8U),  /*!< D-cache data RAM 0-7 */
    kPOWER_MemCtrlssIcache    = POWER_MEM_ID(1U, 8U, 2U),  /*!< I-cache data RAM 0-1 */
    kPOWER_MemCtrlssIcacheTag = POWER_MEM_ID(1U, 10U, 2U), /*!< I-cache tag RAM 0-1 */
    kPOWER_MemCtrlssDcacheTag = POWER_MEM_ID(1U, 12U, 4U), /*!< D-cache tag RAM 0-3 */
    kPOWER_MemCtrlssOtpShadow = POWER_MEM_ID(2U, 0U, 1U),  /*!< OTP shadow RAM */
    kPOWER_MemCtrlssPkc       = POWER_MEM_ID(2U, 1U, 2U),  /*!< PKC RAM 0-1 */

    /* NSS */
    kPOWER_MemNssDma       = POWER_MEM_ID(3U, 0U, 1U),  /*!< AXI DMA RAM */
    kPOWER_MemNssXspXram   = POWER_MEM_ID(3U, 1U, 1U),  /*!< XSP X RAM */
    kPOWER_MemNssXspYram   = POWER_MEM_ID(3U, 2U, 1U),  /*!< XSP Y RAM */
    kPOWER_MemNssXspPram   = POWER_MEM_ID(3U, 3U, 4U),  /*!< XSP P RAM 0-3 */
    kPOWER_MemNssDcache    = POWER_MEM_ID(4U, 0U, 8U),  /*!< CM55 D-cache data RAM 0-7 */
    kPOWER_MemNssIcache    = POWER_MEM_ID(4U, 8U, 2U),  /*!< CM55 I-cache data RAM 0-1 */
    kPOWER_MemNssIcacheTag = POWER_MEM_ID(4U, 10U, 2U), /*!< CM55 I-cache tag RAM 0-1 */
    kPOWER_MemNssDcacheTag = POWER_MEM_ID(4U, 12U, 4U), /*!< CM55 D-cache tag RAM 0-3 */
    kPOWER_MemNssDnnRam0   = POWER_MEM_ID(5U, 0U, 8U),  /*!< DNN RAM 00-07 */
    kPOWER_MemNssDnnRam1   = POWER_MEM_ID(5U, 8U, 8U),  /*!< DNN RAM 10-17 */
    kPOWER_MemNssDnnRam2   = POWER_MEM_ID(6U, 0U, 8U),  /*!< DNN RAM 20-27 */
    kPOWER_MemNssDnnRam3   = POWER_MEM_ID(6U, 8U, 8U),  /*!< DNN RAM 30-37 */
    kPOWER_MemNssDnnRam4   = POWER_MEM_ID(7U, 0U, 8U),  /*!< DNN RAM 40-47 */

    /* ADSS */
    kPOWER_MemAdssPram0 = POWER_MEM_ID(8U, 0U, 6U),   /*!< DSP P RAM 00-05 */
    kPOWER_MemAdssPram1 = POWER_MEM_ID(8U, 6U, 6U),   /*!< DSP P RAM 10-15 */
    kPOWER_MemAdssPram2 = POWER_MEM_ID(9U, 0U, 10U),  /*!< DSP P RAM 20-29 */
    kPOWER_MemAdssXram  = POWER_MEM_ID(10U, 0U, 16U), /*!< DSP X RAM 0-15 */
    kPOWER_MemAdssYram  = POWER_MEM_ID(11U, 0U, 8U),  /*!< DSP Y RAM 0-7 */
} power_memory_t;

/*! @brief Power mode of a RAM instance (2-bit field of the *Active and *Lp registers). */
typedef enum _power_mem_mode
{
    kPOWER_MemActive    = 0U, /*!< Active. */
    kPOWER_MemRetention = 1U, /*!< Retention (the RAM "deep sleep" state): periphery off, content kept. */
    kPOWER_MemShutdown  = 2U, /*!< Shutdown: power gated, content lost. */
} power_mem_mode_t;

/*! @brief Source biasing of all RAMs in retention (MemoryLpControl.memory_source_bias). */
typedef enum _power_mem_source_bias
{
    kPOWER_MemSourceBiasBypass = 0U, /*!< Bypass switch (reset default). */
    kPOWER_MemSourceBiasDiode  = 1U, /*!< Diode switch: lower leakage at reduced VDD_MEM. */
} power_mem_source_bias_t;

/*! @} */

/*!
 * @name Wake-up
 * @{
 */

/*!
 * @brief Peripheral wake-up sources from deep-sleep (WakeupSrc1/2), numbered as the PMRC wake-up bus.
 *
 * Set in power_deep_sleep_config_t::wakeupSources: power-down and deep-power-down wake only on pins and the LF
 * timer. A source whose wake-up needs a clock (WWDT, CTIMER, UTICK, OSTIMER, Flexcomm FIFO, SDMA) only wakes the
 * chip if that clock is kept running in deep-sleep through the CGU deep-sleep configuration (fsl_clock).
 */
typedef enum _power_wakeup_source
{
    kPOWER_WakeupWwdt          = 0U,  /*!< WWDT */
    kPOWER_WakeupGint0         = 1U,  /*!< GINT0 */
    kPOWER_WakeupGpioIntA      = 2U,  /*!< GPIO_INTA */
    kPOWER_WakeupGpioIntB      = 3U,  /*!< GPIO_INTB */
    kPOWER_WakeupGpioPint0     = 4U,  /*!< GPIO PINT0 */
    kPOWER_WakeupGpioPint1     = 5U,  /*!< GPIO PINT1 */
    kPOWER_WakeupGpioPint2     = 6U,  /*!< GPIO PINT2 */
    kPOWER_WakeupGpioPint3     = 7U,  /*!< GPIO PINT3 */
    kPOWER_WakeupGpioPint4     = 8U,  /*!< GPIO PINT4 */
    kPOWER_WakeupGpioPint5     = 9U,  /*!< GPIO PINT5 */
    kPOWER_WakeupGpioPint6     = 10U, /*!< GPIO PINT6 */
    kPOWER_WakeupGpioPint7     = 11U, /*!< GPIO PINT7 */
    kPOWER_WakeupSecGpioIntA   = 12U, /*!< SEC_GPIO_INTA */
    kPOWER_WakeupSecGpioIntB   = 13U, /*!< SEC_GPIO_INTB */
    kPOWER_WakeupSecGpioPint0  = 14U, /*!< SEC_GPIO PINT0 */
    kPOWER_WakeupSecGpioPint1  = 15U, /*!< SEC_GPIO PINT1 */
    kPOWER_WakeupCtimer0       = 16U, /*!< CTIMER0 */
    kPOWER_WakeupCtimer1       = 17U, /*!< CTIMER1 */
    kPOWER_WakeupCtimer2       = 18U, /*!< CTIMER2 */
    kPOWER_WakeupCtimer3       = 19U, /*!< CTIMER3 */
    kPOWER_WakeupCtimer4       = 20U, /*!< CTIMER4 */
    kPOWER_WakeupUtick         = 21U, /*!< UTICK */
    kPOWER_WakeupOstimer       = 22U, /*!< OSTIMER */
    kPOWER_WakeupI3c           = 23U, /*!< I3C */
    kPOWER_WakeupFlexcomm0Fifo = 24U, /*!< FLEXCOMM0 FIFO */
    kPOWER_WakeupFlexcomm1Fifo = 25U, /*!< FLEXCOMM1 FIFO */
    kPOWER_WakeupFlexcomm2Fifo = 26U, /*!< FLEXCOMM2 FIFO */
    kPOWER_WakeupFlexcomm3Fifo = 27U, /*!< FLEXCOMM3 FIFO */
    kPOWER_WakeupFlexcomm4Fifo = 28U, /*!< FLEXCOMM4 FIFO */
    kPOWER_WakeupFlexcomm5Fifo = 29U, /*!< FLEXCOMM5 FIFO */
    kPOWER_WakeupFlexcomm0     = 30U, /*!< FLEXCOMM0 */
    kPOWER_WakeupFlexcomm1     = 31U, /*!< FLEXCOMM1 */
    kPOWER_WakeupFlexcomm2     = 32U, /*!< FLEXCOMM2 */
    kPOWER_WakeupFlexcomm3     = 33U, /*!< FLEXCOMM3 */
    kPOWER_WakeupFlexcomm4     = 34U, /*!< FLEXCOMM4 */
    kPOWER_WakeupFlexcomm5     = 35U, /*!< FLEXCOMM5 */
    kPOWER_WakeupSdma0         = 36U, /*!< SDMA0 */
    kPOWER_WakeupSdma1         = 37U, /*!< SDMA1 */
    kPOWER_WakeupIwic          = 38U, /*!< IWIC WAKEUP */
    kPOWER_WakeupNmi           = 39U, /*!< NMI, always wakes the chip, enabling it is not needed. */
} power_wakeup_source_t;

/*!
 * @brief DSWM pins the PMRC handles: wake-up and reset pins (ExtResetEnable/Polarity1/2), pin reset and wake-up
 *        causes (ResetCause1/2) and the configuration hold after power-down (DswmCfgHold1/2).
 *
 * Used as bits of 64-bit masks, see POWER_PIN_MASK().
 */
typedef enum _power_pin
{
    kPOWER_PinSwm0_00 = 0U,
    kPOWER_PinSwm0_01,
    kPOWER_PinSwm0_02,
    kPOWER_PinSwm0_03,
    kPOWER_PinSwm0_04,
    kPOWER_PinSwm0_05,
    kPOWER_PinSwm0_06,
    kPOWER_PinSwm0_07,
    kPOWER_PinSwm0_08,
    kPOWER_PinSwm0_09,
    kPOWER_PinSwm0_10,
    kPOWER_PinSwm0_11,
    kPOWER_PinSwm1_00, /*!< 12 */
    kPOWER_PinSwm1_01,
    kPOWER_PinSwm1_02,
    kPOWER_PinSwm1_03,
    kPOWER_PinSwm1_04,
    kPOWER_PinSwm1_05,
    kPOWER_PinSwm1_06,
    kPOWER_PinSwm1_07,
    kPOWER_PinSwm1_08,
    kPOWER_PinSwm1_09,
    kPOWER_PinSwm1_10,
    kPOWER_PinSwm1_11,
    kPOWER_PinSwm2_00, /*!< 24 */
    kPOWER_PinSwm2_01,
    kPOWER_PinSwm2_02,
    kPOWER_PinSwm2_03,
    kPOWER_PinSwm2_04,
    kPOWER_PinSwm2_05,
    kPOWER_PinSwm2_06,
    kPOWER_PinSwm2_07,
    kPOWER_PinSwm2_08,
    kPOWER_PinSwm2_09,
    kPOWER_PinSwm2_10,
    kPOWER_PinSwm2_11,
    kPOWER_PinSwm3_00, /*!< 36 */
    kPOWER_PinSwm3_01,
    kPOWER_PinSwm3_02,
    kPOWER_PinSwm3_03,
    kPOWER_PinSwm3_04,
    kPOWER_PinSwm3_05,
    kPOWER_PinSwm3_06,
    kPOWER_PinSwm3_07,
    kPOWER_PinSwm3_08,
    kPOWER_PinSwm3_09,
    kPOWER_PinSwm3_10,
    kPOWER_PinSwm3_11,
    kPOWER_PinSwm3_12,
    kPOWER_PinSwm3_13,
    kPOWER_PinSwm3_14,
    kPOWER_PinSwm3_15, /*!< 51 */
    kPOWER_PinCount,   /*!< Number of pins. */
} power_pin_t;

/*! @brief Mask bit of a pin in the 64-bit pin masks. */
#define POWER_PIN_MASK(pin) (1ULL << (uint32_t)(pin))

/*!
 * @brief Mask bit of a wake-up source, for power_deep_sleep_config_t::wakeupSources and
 *        power_deep_sleep_wakeup_cause_t::sources.
 */
#define POWER_WAKEUP_SOURCE_MASK(source) (1ULL << (uint32_t)(source))

/*!
 * @brief Wake-up from a low-power mode by pin and by LF timer, common to the deep-sleep, power-down and
 *        deep-power-down configurations.
 *
 * The pins are enabled only during the low-power entry: in active mode an enabled pin is a warm reset request,
 * so it must be inactive when the mode is entered. They are disabled again after the wake-up.
 */
typedef struct _power_wakeup_config
{
    uint64_t pins;           /*!< Wake-up pins, a mask of POWER_PIN_MASK(power_pin_t). */
    uint64_t pinsActiveHigh; /*!< Pins of @ref pins that wake on high; the others wake on low. */
    uint32_t timerTicks;     /*!< Maximum time in the mode in LF oscillator periods (~10 us, +/-20 %);
                                  0 = no timer wake-up. */
} power_wakeup_config_t;

/*!
 * @brief What woke the chip from the last deep-sleep, for POWER_GetDeepSleepWakeupCause().
 *
 * Mirrors the wake-up settings of power_deep_sleep_config_t. A wake-up from power-down or deep-power-down is a
 * reboot and shows in the reset cause instead (kPOWER_ResetCauseLowPowerWakeup and power_reset_cause_t::pins).
 */
typedef struct _power_deep_sleep_wakeup_cause
{
    uint64_t sources; /*!< Peripheral sources, a mask of POWER_WAKEUP_SOURCE_MASK(power_wakeup_source_t)
                           (WakeupCause1/2). */
    uint64_t pins;    /*!< Wake-up pins, a mask of POWER_PIN_MASK(power_pin_t): the pin bits of
                           ResetCause1/2 set during this deep-sleep. A pin whose bit was already set before the
                           entry is not seen; clear it first with POWER_ClearResetCause() if that matters. */
    bool timer;       /*!< LF timer: true when neither a source nor a pin woke the chip. */
} power_deep_sleep_wakeup_cause_t;

/*! @} */

/*!
 * @name Low-power mode configurations
 * @{
 */

/*!
 * @brief Deep-sleep configuration for POWER_EnterDeepSleep().
 *
 * Also needed before entry, outside this structure:
 * - the deep-sleep state of the memories with POWER_SetMemoryLowPowerMode() (a memory not set keeps the reset
 *   value of its *Lp register);
 * - the deep-sleep clock configuration of the CGU (fsl_clock); the driver gates the CM55 clock itself.
 *
 * The voltages apply when the chip makes VDD_DIG and VDD_MEM itself (EXT_PMIC low); with an external PMIC its
 * deep-sleep levels are selected through POWER_SetPmicMode().
 */
typedef struct _power_deep_sleep_config
{
    power_wakeup_config_t wakeup; /*!< Pin and timer wake-up. */
    uint64_t wakeupSources;       /*!< Peripheral wake-up sources, a mask of
                                       POWER_WAKEUP_SOURCE_MASK(power_wakeup_source_t) (WakeupSrc1/2). Not in
                                       @ref wakeup because only deep-sleep has them. NMI always wakes the chip. */
    uint16_t vddDigMv;            /*!< VDD_DIG in deep-sleep in mV (DcdcControl.VsetDigDeepSleep). */
    uint16_t vddMemMv;            /*!< VDD_MEM in deep-sleep in mV (DcdcControl.VsetMemDeepSleep). */
    bool vddMemOnLdo;             /*!< Supply VDD_MEM from the memory LDO instead of the memory DCDC in deep-sleep
                                       (DcdcMemControl2.DeepsleepOnLdo). Not with an external PMIC. */
    uint8_t romPowerDownMask;     /*!< CTRLSS ROMs 0-4 power gated in deep-sleep, bit n = ROM n
                                       (RomCtrl.CtrlSSCm55_Rom_n_Ds_Pgen). */
} power_deep_sleep_config_t;

/*!
 * @brief Where the boot ROM resumes the application after a power-down (fast boot).
 *
 * After the wake-up the ROM skips the full boot and jumps to @ref entry, with @ref arg in R0 and the stack set up.
 * This structure, the code it points to and the stack must be in RAM kept through power-down. The ROM keeps the
 * address of this structure and its CRC in PowerDownSafe1/2: these registers are not free for other data. Fast
 * boot can be disabled in OTP (RETAIN_IMG_WAKEUP_DIS); the ROM then does a full boot.
 */
typedef struct _power_wakeup_entry
{
    void (*entry)(uint32_t arg); /*!< Function the ROM jumps to after the wake-up; it must not return. */
    uint32_t arg;                /*!< Argument passed to @ref entry. */
    void *stack;                 /*!< Initial stack pointer (top of the stack). */
    void *stackLimit;            /*!< Stack limit; the ROM needs at least 8 KB of stack. */
} power_wakeup_entry_t;

/*!
 * @brief Power-down configuration for POWER_EnterPowerDown().
 *
 * The memories to retain are set to kPOWER_MemRetention, the others to kPOWER_MemShutdown, with
 * POWER_SetMemoryLowPowerMode() before entry.
 */
typedef struct _power_down_config
{
    power_wakeup_config_t wakeup; /*!< Pin and timer wake-up. */
    uint16_t vddMemRetentionMv;   /*!< VDD_MEM from the memory LDO during power-down in mV, 500-990
                                       (LdoMemControl.set). Ignored with an external PMIC. */
    uint64_t holdPins;            /*!< Pins whose configuration stays frozen after the wake-up until software
                                       releases it with POWER_ReleasePinHold(), so they do not glitch during the
                                       boot; a mask of POWER_PIN_MASK() (DswmCfgHold1/2). The other pins return to
                                       their reset configuration. */
    /*! Where to resume after the wake-up (fast boot); NULL for a full boot. Must stay valid through power-down. */
    const power_wakeup_entry_t *wakeupEntry;
} power_down_config_t;

/*! @brief Deep-power-down configuration for POWER_EnterDeepPowerDown(). */
typedef struct _power_deep_power_down_config
{
    power_wakeup_config_t wakeup; /*!< Pin and timer wake-up. */
    uint64_t holdPins;            /*!< As power_down_config_t::holdPins. */
} power_deep_power_down_config_t;

/*! @} */

/*!
 * @name Reset cause
 * @{
 */

/*! @brief Reset causes other than pins (ResetCause1/2/3), flags of power_reset_cause_t::flags. */
enum _power_reset_cause_flags
{
    kPOWER_ResetCauseCtrlssCold     = (1UL << 0U),  /*!< Cold reset requested by the CTRLSS. */
    kPOWER_ResetCauseCtrlssWarm     = (1UL << 1U),  /*!< Warm reset requested by the CTRLSS. */
    kPOWER_ResetCauseAdssError      = (1UL << 2U),  /*!< ADSS error detection unit. */
    kPOWER_ResetCauseNssError       = (1UL << 3U),  /*!< NSS error detection unit. */
    kPOWER_ResetCauseLowPowerWakeup = (1UL << 4U),  /*!< Wake-up from power-down or deep-power-down. */
    kPOWER_ResetCauseSupplyFail     = (1UL << 5U),  /*!< VDD_DIG, VDD_MEM, VDD_ANA or VDD_CGU failure. */
    kPOWER_ResetCauseVddMemLdo      = (1UL << 6U),  /*!< Memory LDO failure during power-down. */
    kPOWER_ResetCauseCosmicRay      = (1UL << 7U),  /*!< Redundant register mismatch. */
    kPOWER_ResetCauseVdd            = (1UL << 8U),  /*!< VDD brown-out. */
    kPOWER_ResetCauseVddDig         = (1UL << 9U),  /*!< VDD_DIG failure. */
    kPOWER_ResetCauseVddMem         = (1UL << 10U), /*!< VDD_MEM (DCDC) failure. */
    kPOWER_ResetCauseVddAna         = (1UL << 11U), /*!< VDD_ANA or VDD_CGU failure. */
    kPOWER_ResetCauseSoftwarePor    = (1UL << 12U), /*!< Software power-on reset (POWER_SoftwarePor()). */
    kPOWER_ResetCauseResetPin       = (1UL << 13U), /*!< RESET_N pin. */
    kPOWER_ResetCauseShortCircuit   = (1UL << 14U), /*!< ADSS short-circuit detection. */
    kPOWER_ResetCauseAnalogGlitch   = (1UL << 15U), /*!< Analog glitch detector. */
};

/*! @brief Reset causes. They accumulate over resets until POWER_ClearResetCause() or a VDD power-on. */
typedef struct _power_reset_cause
{
    uint32_t flags; /*!< Mask of _power_reset_cause_flags. */
    uint64_t pins;  /*!< DSWM pins that requested a reset or woke the chip (also from deep-sleep, without a
                         reset), a mask of POWER_PIN_MASK(power_pin_t). */
} power_reset_cause_t;

/*! @} */

/*!
 * @name Supplies
 * @{
 */

/*!
 * @brief Supply monitors (brown-out detectors).
 *
 * The level passed to POWER_SetBodLevel() is the register code:
 * | Monitor            | Codes | Threshold                                       |
 * |--------------------|-------|-------------------------------------------------|
 * | kPOWER_BodVdd      | 0-7   | 0.9 V + 64 mV * code                            |
 * | kPOWER_BodVddIo0-3 | 0-3   | 0.95 V, 1.05 V, 1.55 V, 1.65 V                  |
 * | all others         | 0-7   | (77.5 + 2.5 * code) % of the regulator setpoint |
 */
typedef enum _power_bod
{
    kPOWER_BodVdd       = 0U, /*!< VDD main supply. */
    kPOWER_BodVddDig    = 1U, /*!< VDD_DIG from the digital DCDC. */
    kPOWER_BodVddMem    = 2U, /*!< VDD_MEM from the memory DCDC. */
    kPOWER_BodVddMemLdo = 3U, /*!< VDD_MEM from the memory LDO (power-down). */
    kPOWER_BodVddAna    = 4U, /*!< Analog LDO. */
    kPOWER_BodVddCgu    = 5U, /*!< CGU LDO. */
    kPOWER_BodVddIo0    = 6U, /*!< VDD_IO0. */
    kPOWER_BodVddIo1    = 7U, /*!< VDD_IO1. */
    kPOWER_BodVddIo2    = 8U, /*!< VDD_IO2. */
    kPOWER_BodVddIo3    = 9U, /*!< VDD_IO3. */
} power_bod_t;

/*!
 * @brief Pin patterns the PMRC drives to an external PMIC in each power mode (PmicMode).
 *
 * Each value is a 4-bit pattern on the PMIC mode pins (2 pins for the PCA9422: STBY_MODE1, SLEEP_MODE0).
 * The PMIC itself must be programmed with the matching voltages beforehand.
 */
typedef struct _power_pmic_mode_config
{
    uint8_t active;        /*!< Active and sleep (reset 0). */
    uint8_t deepSleep;     /*!< Deep-sleep (reset 1). */
    uint8_t powerDown;     /*!< Power-down (reset 2). */
    uint8_t deepPowerDown; /*!< Deep-power-down (reset 3). */
} power_pmic_mode_config_t;

/*! @} */

/*!
 * @brief PMRC interrupt and event flags (IntStatus), for POWER_EnableInterrupts() and POWER_GetEventFlags().
 *
 * The flags are set whether the interrupt is enabled or not.
 */
enum _power_interrupt
{
    kPOWER_InterruptLfTimer           = (1UL << 0U),  /*!< LF timer timeout in active mode. */
    kPOWER_InterruptShutdown          = (1UL << 1U),  /*!< Transition to shutdown. */
    kPOWER_InterruptConfigure         = (1UL << 2U),  /*!< PMU reconfiguration done. */
    kPOWER_InterruptDcdcDigRatioUp    = (1UL << 3U),  /*!< Digital DCDC ratio up. */
    kPOWER_InterruptDcdcMemRatioUp    = (1UL << 4U),  /*!< Memory DCDC ratio up. */
    kPOWER_InterruptDcdcDigRatioDown  = (1UL << 5U),  /*!< Digital DCDC ratio down. */
    kPOWER_InterruptDcdcMemRatioDown  = (1UL << 6U),  /*!< Memory DCDC ratio down. */
    kPOWER_InterruptDcdcDigMpoRatioUp = (1UL << 7U),  /*!< Digital DCDC ratio up on MPO request. */
    kPOWER_InterruptDcdcMemMpoRatioUp = (1UL << 8U),  /*!< Memory DCDC ratio up on MPO request. */
    kPOWER_InterruptVddDigNotOk       = (1UL << 9U),  /*!< VDD_DIG out of range. */
    kPOWER_InterruptVddMemLdoNotOk    = (1UL << 10U), /*!< Memory LDO out of range. */
    kPOWER_InterruptVddNotOk          = (1UL << 11U), /*!< VDD below its threshold. */
    kPOWER_InterruptGlitchVdd         = (1UL << 12U), /*!< Glitch on VDD. */
    kPOWER_InterruptVddAnaNotOk       = (1UL << 13U), /*!< Analog LDO out of range. */
    kPOWER_InterruptVddCguNotOk       = (1UL << 14U), /*!< CGU LDO out of range. */
    kPOWER_InterruptFsmTimer          = (1UL << 15U), /*!< FSM timer timeout. */
    kPOWER_InterruptZeroization       = (1UL << 16U), /*!< PKC RAM zeroization failed. */
    kPOWER_InterruptTamper            = (1UL << 17U), /*!< Tamper event. */
    kPOWER_InterruptDeepSleepWakeup   = (1UL << 18U), /*!< Wake-up from deep-sleep. */
    kPOWER_InterruptCosmicRay         = (1UL << 19U), /*!< Redundant register mismatch. */
    kPOWER_InterruptVddMemNotOk       = (1UL << 20U), /*!< VDD_MEM (DCDC) out of range. */
    kPOWER_InterruptGlitchVddDig      = (1UL << 21U), /*!< Glitch on VDD_DIG. */
    kPOWER_InterruptGlitchVddMem      = (1UL << 22U), /*!< Glitch on VDD_MEM. */
    kPOWER_InterruptSarAdc            = (1UL << 23U), /*!< New SAR ADC measurement. */
};

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * @name Active power mode
 * @{
 */

/*!
 * @brief Sets VDD_DIG and VDD_MEM for an active power mode and waits until the PMU has settled.
 *
 * Raise the mode before raising the clocks, lower it after lowering them.
 *
 * @param mode  Active power mode.
 * @retval kStatus_Success  The supplies are at the new level.
 * @retval kStatus_Fail     VDD_DIG and VDD_MEM come from an external PMIC (EXT_PMIC high).
 * @retval kStatus_Timeout  The PMRC did not report the end of the PMU reconfiguration.
 */
status_t POWER_SetActivePowerMode(power_active_mode_t mode);

/*!
 * @brief Gets the active power mode the DCDCs are set to.
 *
 * @return Active power mode; the nearest lower mode if the DCDCs were set to other levels.
 */
power_active_mode_t POWER_GetActivePowerMode(void);

/*! @} */

/*!
 * @name Memories
 * @{
 */

/*!
 * @brief Sets the power mode of a memory in active mode (*Active register).
 *
 * The memory must not be accessed meanwhile. Waits until the PMRC has applied the previous change and this one, so
 * a RAM set to active can be used on return. After a wake-up from power-down, call POWER_SyncMemoryRunMode() first.
 *
 * @param mem   Memory group, or one instance (POWER_MEM_INSTANCE()).
 * @param mode  Power mode.
 * @retval kStatus_Success          Mode set.
 * @retval kStatus_InvalidArgument  Unknown memory or mode.
 * @retval kStatus_Timeout          The PMRC did not finish the previous change.
 */
status_t POWER_SetMemoryRunMode(power_memory_t mem, power_mem_mode_t mode);

/*!
 * @brief Gets the power mode of a memory in active mode.
 *
 * @param mem  One instance (POWER_MEM_INSTANCE()); for a group, the mode of its first instance.
 * @return Power mode.
 */
power_mem_mode_t POWER_GetMemoryRunMode(power_memory_t mem);

/*!
 * @brief Sets the power mode of a memory in deep-sleep and power-down (*Lp register).
 *
 * The *Lp registers are reset when power-down is entered: set them again before every entry.
 *
 * @param mem   Memory group, or one instance (POWER_MEM_INSTANCE()).
 * @param mode  kPOWER_MemRetention to retain the content, kPOWER_MemShutdown to switch it off;
 *              kPOWER_MemActive keeps it active in deep-sleep.
 * @retval kStatus_Success          Mode set.
 * @retval kStatus_InvalidArgument  Unknown memory or mode.
 */
status_t POWER_SetMemoryLowPowerMode(power_memory_t mem, power_mem_mode_t mode);

/*!
 * @brief Gets the power mode of a memory in deep-sleep and power-down.
 *
 * @param mem  One instance (POWER_MEM_INSTANCE()); for a group, the mode of its first instance.
 * @return Power mode.
 */
power_mem_mode_t POWER_GetMemoryLowPowerMode(power_memory_t mem);

/*!
 * @brief Sets the source biasing of all RAMs in retention.
 *
 * @param bias  Source biasing.
 * @retval kStatus_Success  Biasing set.
 * @retval kStatus_Fail     A RAM is in retention; the biasing may only change while none is.
 */
status_t POWER_SetMemorySourceBias(power_mem_source_bias_t bias);

/*!
 * @brief Brings the active-mode memory settings back in line with the RAMs after a wake-up from power-down.
 *
 * During power-down the RAMs keep their low-power mode and the CTRLSS CM55 RAMs return to active on the wake-up,
 * so the *Active registers no longer match the RAM states. This copies the actual states into them
 * (MemoryLpControl.start_pwrmode_transfer). Call it once after a power-down wake-up, before
 * POWER_SetMemoryRunMode() or POWER_GetMemoryRunMode().
 *
 * @retval kStatus_Success  The settings match the RAMs, or already did.
 * @retval kStatus_Timeout  The PMRC reported a timeout of the transfer.
 * @retval kStatus_Fail     The device has no such transfer.
 */
status_t POWER_SyncMemoryRunMode(void);

/*! @} */

/*!
 * @name Wake-up
 * @{
 */

/*!
 * @brief Gets what woke the chip from the last deep-sleep: peripheral sources, pins or the LF timer.
 *
 * @param cause  Wake-up cause. Must not be NULL.
 */
void POWER_GetDeepSleepWakeupCause(power_deep_sleep_wakeup_cause_t *cause);

/*! @} */

/*!
 * @name Low-power modes
 * @{
 */

/*!
 * @brief Gets the default deep-sleep configuration, the register reset values: no wake-up source, pin or timer
 *        (only NMI wakes the chip), VDD_DIG 600 mV, VDD_MEM 600 mV from the memory DCDC, all CTRLSS ROMs power
 *        gated.
 *
 * @param config  Configuration to fill. Must not be NULL.
 */
void POWER_GetDefaultDeepSleepConfig(power_deep_sleep_config_t *config);

/*!
 * @brief Gets the default power-down configuration: no wake-up pin or timer (only RESET_N wakes the chip),
 *        VDD_MEM retention 600 mV, no pin held, full boot after the wake-up.
 *
 * @param config  Configuration to fill. Must not be NULL.
 */
void POWER_GetDefaultPowerDownConfig(power_down_config_t *config);

/*!
 * @brief Gets the default deep-power-down configuration: no wake-up pin or timer (only RESET_N wakes the chip),
 *        no pin held.
 *
 * @param config  Configuration to fill. Must not be NULL.
 */
void POWER_GetDefaultDeepPowerDownConfig(power_deep_power_down_config_t *config);

/*!
 * @brief Enters sleep: the CM55 clock stops until an enabled interrupt.
 *
 * Clears ModeControl.LpEnable first, so the WFI does not enter the low-power mode of a previous call.
 *
 * @retval kStatus_Success  Woken up.
 */
status_t POWER_EnterSleep(void);

/*!
 * @brief Enters deep-sleep and returns after the wake-up.
 *
 * The NSS and ADSS must be idle. The driver enables kPOWER_InterruptDeepSleepWakeup, which the PMRC needs for the
 * wake-up, and PMRC_IRQn with interrupts masked around the WFI; it clears the event before unmasking, so no PMRC
 * interrupt handler runs for it. After the return the wake-up pins are disabled again and a later WFI is a plain
 * sleep; POWER_GetDeepSleepWakeupCause() tells what woke the chip.
 *
 * @param config  Deep-sleep configuration. Must not be NULL.
 * @retval kStatus_Success          Woken up.
 * @retval kStatus_InvalidArgument  @p config is NULL or holds an invalid value.
 * @retval kStatus_Timeout          The PMRC did not accept the configuration.
 */
status_t POWER_EnterDeepSleep(const power_deep_sleep_config_t *config);

/*!
 * @brief Enters power-down. Does not return: after the wake-up the boot ROM resumes at
 *        power_down_config_t::wakeupEntry (fast boot) or, without one, does a full boot.
 *
 * No eFuse write may be ongoing.
 *
 * @param config  Power-down configuration. Must not be NULL.
 * @retval kStatus_InvalidArgument  @p config is NULL or holds an invalid value.
 * @retval kStatus_Timeout          The PMRC did not accept the configuration.
 * @retval kStatus_Fail             The chip did not go down.
 */
status_t POWER_EnterPowerDown(const power_down_config_t *config);

/*!
 * @brief Enters deep-power-down. Does not return: the wake-up is a full boot. No RAM is retained, so no fast boot.
 *
 * No eFuse write may be ongoing.
 *
 * @param config  Deep-power-down configuration. Must not be NULL.
 * @retval kStatus_InvalidArgument  @p config is NULL or holds an invalid value.
 * @retval kStatus_Timeout          The PMRC did not accept the configuration.
 * @retval kStatus_Fail             The chip did not go down.
 */
status_t POWER_EnterDeepPowerDown(const power_deep_power_down_config_t *config);

/*!
 * @brief Releases the configuration hold of pins after a wake-up from (deep-)power-down.
 *
 * During (deep-)power-down the PMRC freezes the configuration of every DSWM pin (level, direction, pulls), and the
 * pins selected in holdPins stay frozen after the wake-up. That keeps a pin that drives an external device (an
 * enable, a chip select) from glitching to its reset state during the boot. Reconfigure the pin to the same state
 * first, then release it here.
 *
 * @param pins  Pins to release, a mask of POWER_PIN_MASK(power_pin_t).
 * @retval kStatus_Success  Released.
 * @retval kStatus_Timeout  The PMRC did not accept the write.
 */
status_t POWER_ReleasePinHold(uint64_t pins);

/*!
 * @brief Enters a low-power mode.
 *
 * @param mode    Low-power mode.
 * @param config  Configuration matching @p mode: NULL for kPOWER_Sleep, else a pointer to
 *                power_deep_sleep_config_t, power_down_config_t or power_deep_power_down_config_t.
 * @return As the matching POWER_Enter*() function.
 */
status_t POWER_EnterLowPowerMode(power_low_power_mode_t mode, const void *config);

/*! @} */

/*!
 * @name Reset
 * @{
 */

/*!
 * @brief Gets the reset causes since the last POWER_ClearResetCause() or VDD power-on.
 *
 * @param cause  Reset causes. Must not be NULL.
 */
void POWER_GetResetCause(power_reset_cause_t *cause);

/*!
 * @brief Clears all reset causes (ResetCauseClear).
 *
 * The causes accumulate over resets; clear them after reading at boot, so the next boot shows only its own cause.
 */
void POWER_ClearResetCause(void);

/*!
 * @brief Resets the chip as a power-on reset would (ModeControl.Por). Does not return.
 *
 * The PMRC restarts from scratch: supply startup, eFuse read and boot, as after switching VDD on. Unlike a
 * software reset with NVIC_SystemReset(), this also resets what survives other resets: the persistent PMRC
 * registers (fast-boot vector, LF timer delay, PMIC mode, tamper configuration and keys, pin hold) and the RAM
 * contents. Only the reset causes are kept, with kPOWER_ResetCauseSoftwarePor added.
 *
 * Use NVIC_SystemReset() for a normal software reset; use this one to bring the whole chip, PMRC included, back
 * to its power-on state.
 */
void POWER_SoftwarePor(void);

/*! @} */

/*!
 * @name Supplies
 * @{
 */

/*!
 * @brief Sets the threshold of a supply monitor.
 *
 * Setting kPOWER_BodVddDig or kPOWER_BodVddMem reconfigures the PMU and waits until it has settled.
 *
 * @param bod    Supply monitor.
 * @param level  Register code, see power_bod_t.
 * @retval kStatus_Success          Threshold set.
 * @retval kStatus_InvalidArgument  Unknown monitor or code out of range.
 * @retval kStatus_Timeout          The PMRC did not accept the write.
 */
status_t POWER_SetBodLevel(power_bod_t bod, uint32_t level);

/*!
 * @brief Enables or disables a supply monitor.
 *
 * Only kPOWER_BodVdd and kPOWER_BodVddIo0-3 can be switched; the others run whenever their supply is on. The VDD
 * monitor is otherwise switched on by hardware when the chip becomes active: this call puts it under software
 * control (SupMon.VddBodEnSelect).
 *
 * @param bod     kPOWER_BodVdd or kPOWER_BodVddIo0-3.
 * @param enable  True to enable.
 * @retval kStatus_Success          Done; an enabled monitor is running when the function returns.
 * @retval kStatus_InvalidArgument  The monitor cannot be switched.
 */
status_t POWER_EnableBod(power_bod_t bod, bool enable);

/*!
 * @brief Lets a supply failure reset the chip (PowerFailConfig).
 *
 * A supply failure then causes a cold reset (kPOWER_BodVdd: a reset of the digital core). kPOWER_BodVddAna and
 * kPOWER_BodVddCgu share one setting. kPOWER_BodVddMemLdo only acts during power-down. The VDD_IO monitors cannot
 * reset the chip, nor raise an interrupt: read them with POWER_IsSupplyOk(). To get an interrupt instead of a
 * reset, enable the matching kPOWER_Interrupt*NotOk.
 *
 * @param bod     Supply monitor.
 * @param enable  True to reset on failure.
 * @retval kStatus_Success          Done.
 * @retval kStatus_InvalidArgument  The monitor cannot reset the chip.
 * @retval kStatus_Timeout          The PMRC did not accept the write.
 */
status_t POWER_EnableBodReset(power_bod_t bod, bool enable);

/*!
 * @brief Tells whether a supply is above its monitor threshold (PmuStatus).
 *
 * @param bod  Supply monitor.
 * @return True if the supply is ok.
 */
bool POWER_IsSupplyOk(power_bod_t bod);

/*!
 * @brief Tells whether VDD_DIG and VDD_MEM come from an external PMIC (EXT_PMIC pin high).
 *
 * @return True with an external PMIC.
 */
bool POWER_IsExternalPmic(void);

/*!
 * @brief Sets the pin patterns the PMRC drives to an external PMIC in each power mode.
 *
 * @param config  Pin patterns. Must not be NULL.
 * @retval kStatus_Success          Done.
 * @retval kStatus_InvalidArgument  @p config is NULL or a pattern does not fit in 4 bits.
 * @retval kStatus_Timeout          The PMRC did not accept the write.
 */
status_t POWER_SetPmicMode(const power_pmic_mode_config_t *config);

/*! @} */

/*!
 * @name Interrupts
 * @{
 */

/*!
 * @brief Enables PMRC interrupts.
 *
 * All PMRC events share PMRC_IRQn; an event only reaches the NVIC once enabled here, so EnableIRQ(PMRC_IRQn)
 * alone is not enough.
 *
 * @param mask  Mask of _power_interrupt.
 */
void POWER_EnableInterrupts(uint32_t mask);

/*!
 * @brief Disables PMRC interrupts.
 *
 * @param mask  Mask of _power_interrupt.
 */
void POWER_DisableInterrupts(uint32_t mask);

/*!
 * @brief Gets the PMRC event flags.
 *
 * @return Mask of _power_interrupt.
 */
uint32_t POWER_GetEventFlags(void);

/*!
 * @brief Clears PMRC event flags.
 *
 * @param mask  Mask of _power_interrupt.
 */
void POWER_ClearEventFlags(uint32_t mask);

/*! @} */

#if defined(__cplusplus)
}
#endif

/*!
 * @}
 */

#endif /* FSL_POWER_H */
