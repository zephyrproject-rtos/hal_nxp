/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_power.h"
#include "fsl_modcon.h"
#include "fsl_clock.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "platform.drivers.power"
#endif

/* Number of 32-bit words covering all 384 NVIC IRQs and 64 DMA sources. */
#define POWER_IRQ_WAKEUP_MASK_COUNT 12U
#define POWER_DMA_WAKEUP_MASK_COUNT 2U
#define POWER_PDCON_DOMAIN_COUNT    6U /*!< RT2660 PDCON sleep-event flags cover domains 0..5. */

/*
 * Standby configuration constants.
 */
#define POWER_CSRCCFG_STBY_ALL_OFF (0x00000000u)       /*!< Turn off all clock sources in standby */
#define POWER_CSRCCFG_STBY_ALL_ON  ((1UL << 9U) - 1UL) /*!< Keep all clock sources enabled in standby */

/*
 * RCGCFG_STBY helper macro - builds the 8-bit root-clock enable word from
 * the individual bool fields in power_sleep_config_t / power_deep_sleep_config_t.
 * RCGCFG_STBY is active-high: bit=1 keeps the root clock enabled in standby.
 */
#define POWER_BUILD_RCGCFG_STBY(cfg)                                                                          \
    (((cfg)->enableComputeRootClock ? (1UL << 0U) : 0UL) | ((cfg)->enableMainRootClock ? (1UL << 1U) : 0UL) | \
     ((cfg)->enableWakeRootClock ? (1UL << 2U) : 0UL) | ((cfg)->enableCommRootClock ? (1UL << 3U) : 0UL) |    \
     ((cfg)->enableMediaRootClock ? (1UL << 4U) : 0UL) | ((cfg)->enableAudioRootClock ? (1UL << 5U) : 0UL) |  \
     ((cfg)->enableWake1MRootClock ? (1UL << 6U) : 0UL) | ((cfg)->enableWake2MRootClock ? (1UL << 7U) : 0UL))

/* CSRCCFG_STBY is active-high for standby source retention: bit=1 keeps the
 * corresponding clock source enabled in standby; bit=0 lets it turn off. */
#define POWER_BUILD_CSRCCFG_STBY(cfg)                                                           \
    (((cfg)->enableLdoa0V8ClockSource ? CLOCK_CGUANA_FSM_LDOA : 0UL) |                         \
     ((cfg)->enableFro192MClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_FRO192M) : 0UL) |  \
     ((cfg)->enableFro12MClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_FRO12M) : 0UL) |    \
     ((cfg)->enableMainPllClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_MAINPLL) : 0UL) |  \
     ((cfg)->enableCorePllClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_COREPLL) : 0UL) |  \
     ((cfg)->enableSysPllClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_SYSPLL) : 0UL) |    \
     ((cfg)->enableLdoq0V8ClockSource ? CLOCK_CGUANA_FSM_LDOQ : 0UL) |                         \
     ((cfg)->enableSxoscClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_SXOSC) : 0UL) |      \
     ((cfg)->enableFro12MLpClockSource ? (1UL << (uint32_t)kPOWER_ClockSource_FRO12M_LP) : 0UL))

/* RT2660 MEMCON layout constants. */
#define POWER_MEMCON_MAX_BLOCKS_PER_SLICE 12U /*!< Maximum blocks configurable per MEMCON slice */

/* PMUCFG.pmuMode bitfield values (RT2660 PMU mode encoding). */
#define POWER_PMU_MODE_LP  2U /*!< Low Power (ZBB, 0.8 V DCDC) */
#define POWER_PMU_MODE_RET 3U /*!< Retention (DCDC off) */
#define POWER_PMU_MODE_BB  4U /*!< Body Bias mode (Deep Power Down) */

/* PMUCFG LDO mode field encoding (shared by ldo0V8Mode, ldo1V8Mode, ldoVdda1V8Mode). */
#define POWER_LDO_MODE_LP 2U /*!< LDO Low Power mode */

/* Original body-bias mode in FSB shadow ANA_CFG12/13 bits [2:0].
 * ANA_CFG13 TRIM_SEL chooses BACKUP, including zero (ZBB). ROM owns the well trims. */
#define POWER_BODYBIAS_FUSE_WORD_ANA_CFG12 (50U)
#define POWER_BODYBIAS_FUSE_WORD_ANA_CFG13 (51U)

#define POWER_ANA_CFG_MODE_SEL_MASK     (0x00000007U) /* [2:0]   */
#define POWER_ANA_CFG_MODE_SEL_SHIFT    (0U)

/* CFG13-only select bit. */
#define POWER_ANA_CFG13_TRIM_SEL_MASK (0x80000000U) /* [31] */

/* POWERCON GPR_COLD_0 bit 0 is a force-alive override for MAIN-domain TCM.
 * 1 = keep the MAIN-domain TCM powered; 0 = allow the configured low-power
 * sequence to power the TCM down.  Clear before deep low-power entry so the
 * low-power sequence is not blocked by a stale retention override while keeping
 * all other cold-GPR application bits intact. */
#define POWER_GPR_COLD0_MAIN_TCM_FORCE_ALIVE_MASK (1UL << 0U)

/* Root clocks that must remain enabled during Power Down standby:
 * bit 7 = WAKE_2M, bit 6 = WAKE_1M, bit 2 = WAKE_SS, bit 1 = MAIN_SS.
 * MAIN_SS is intentionally kept on because wakeup from Power Down resets the
 * system and the reset flow reloads OTP trim values; OTP needs a MAIN clock. */
#define POWER_RCGCFG_STBY_POWERDOWN_REQUIRED                                                               \
    ((1UL << (uint32_t)kPOWER_RootClock_WAKE_SS_2MHz) | (1UL << (uint32_t)kPOWER_RootClock_WAKE_SS_1MHz) | \
     (1UL << (uint32_t)kPOWER_RootClock_WAKE_SS) | (1UL << (uint32_t)kPOWER_RootClock_MAIN_SS))

/* Root clocks required for Deep Sleep wakeup detection. */
#define POWER_RCGCFG_STBY_DEEPSLEEP_REQUIRED \
    ((1UL << (uint32_t)kPOWER_RootClock_WAKE_SS_2MHz) | (1UL << (uint32_t)kPOWER_RootClock_WAKE_SS_1MHz))

/* VDD_CORE set-point codes (VOUT = 0.225 V + N x 0.025 V, with N=0 meaning 0.8 V).
 * On-chip targets are programmed in PMU and synchronized through POWERCON.
 * External regulator hooks receive the original millivolt target, not these codes.
 * POWER_PMUCFG_CORELEVEL_090V / _080V are declared in fsl_power.h. */
#define POWER_PMUCFG_CORELEVEL_065V 17U /*!< 0.65 V - Deep Sleep standby (0.225 + 17 x 0.025). */

/* Core-frequency classification thresholds (Hz) for POWER_GetCurrentRunMode(). Margins are
 * deliberate: Normal Run cannot always be divided to exactly 800 MHz (typically ~792 MHz),
 * and Low Leakage Run is ~600 MHz.  The public power_run_mode_t enum is defined in fsl_power.h. */
#define POWER_RUNMODE_HP_FREQ_THRESHOLD_HZ (900000000U) /*!< >= 900 MHz -> HP (~1 GHz). */
#define POWER_RUNMODE_NP_FREQ_THRESHOLD_HZ \
    (700000000U) /*!< >= 700 MHz -> Normal (~792/800 MHz); below -> Low Leakage Run (~600 MHz). */

/*
 * MEMCON slice indices for each power domain's TCM memories.
 * Derived from power_memory_t encoding: (slice << 8) | block.
 */
#define POWER_CPU_TCM_SLICES \
    {kPOWER_Mem_CpuICache, kPOWER_Mem_CpuDCacheData, kPOWER_Mem_CpuITCM, kPOWER_Mem_CpuDTCM, kPOWER_Mem_CpuDCacheTag}
#define POWER_NPU_TCM_SLICES   {kPOWER_Mem_NpuWeightCache, kPOWER_Mem_NpuResultBuffers}
#define POWER_COMM_TCM_SLICES  {kPOWER_Mem_CommShared, kPOWER_Mem_CommType2}
#define POWER_MEDIA_TCM_SLICES {kPOWER_Mem_MediaShared}

/* Slice 2 SRAM: OCRAM per-block plus LLC/Audio/WakeSram are 1-block writes issued via
 * POWER_SetMemBlockSleepMode() with the enum constant directly (no macro/array needed).
 * S2 B0 (kPOWER_Mem_ComputeSram01) is hardcoded to Retention in the driver — see
 * POWER_EnterDeepSleep(). */

/* All fsl_power-managed memcon-controllable blocks. Used by POWER_EnterSleep to write
 * MEM_SLPCFG=Active explicitly for state hygiene (Sleep does not physically transition
 * memories, but this clears stale Retention/PowerDown values left by a prior Deep-Sleep
 * or Power-Down entry). Keep this list in sync with the per-group macros above +
 * POWER_{CPU,NPU,COMM,MEDIA}_TCM_SLICES. */
#define POWER_ALL_MEMORY_SLICES                                                                                 \
    {kPOWER_Mem_WakeSram,       kPOWER_Mem_ComputeSram01,    kPOWER_Mem_ComputeSram23, kPOWER_Mem_ComputeSram4, \
     kPOWER_Mem_ComputeSram5,   kPOWER_Mem_ComputeSram6,     kPOWER_Mem_ComputeSram7,  kPOWER_Mem_ComputeSram8, \
     kPOWER_Mem_ComputeSram9,   kPOWER_Mem_LlcCacheBuffer,   kPOWER_Mem_Audio8Kb,      kPOWER_Mem_CpuICache,    \
     kPOWER_Mem_CpuDCacheData,  kPOWER_Mem_CpuITCM,          kPOWER_Mem_CpuDTCM,       kPOWER_Mem_CpuDCacheTag, \
     kPOWER_Mem_NpuWeightCache, kPOWER_Mem_NpuResultBuffers, kPOWER_Mem_MediaShared,   kPOWER_Mem_CommShared,   \
     kPOWER_Mem_CommType2}

/* PMU standby word for Power Down: pmuMode=RET, DCDC off, all LDOs off. */
#define POWER_PMU_STATE_PD_WORD                          \
    ((power_pmu_state_t){.dcdcMode       = 0U,           \
                         .ldo0V8Mode     = 2U,           \
                         .ldo1V8Mode     = 0U,           \
                         .ldoVdda1V8Mode = 0U,           \
                         .dcdcOffPmuRet  = 1U,           \
                         .coreLvl        = 0U,           \
                         .pmuMode        = POWER_PMU_MODE_RET}) \
        .word

/* One owner covers shared Active words, analog registers and their completion.
 * Only TryLock/Unlock touch this flag; no global IRQ save/restore is hidden here.
 * The SDK atomic primitive retries an interrupted exclusive store, but never
 * waits for a different owner to release the flag.
 */
static volatile uint32_t s_runRegulatorCtrlLocked = 0U;

/* CGUA VOUT_SEL codes 0..7; the public configuration carries millivolts. */
static const uint16_t s_cguLdoVoltagesMv[] = {800U, 850U, 900U, 950U, 1000U, 700U, 750U, 825U};
/*******************************************************************************
 * Variables
 ******************************************************************************/

/*
 * Driver-private SW wakeup state - one shadow mask per CMC wakeup register array.
 * Polarity: 0 = wakeup enabled, 1 = masked (matches hardware register polarity).
 * All sources start masked (all bits = 1) and are written to hardware inside
 * POWER_ApplyWakeupSources() before every POWER_Enter*() call.
 *
 * RT2660 CMC routing:
 *   s_irqWakeupMask[]      -> CMC0 IRQ_WAKEUP_MASK  (CPU / M85 core, any NVIC interrupt)
 *   s_mainDmaWakeupMask[]  -> CMC1 DMA_WAKEUP_MASK  (MAIN domain DMA wakeup source indices 0-63)
 *   s_wakeDmaWakeupMask[]  -> CMC2 DMA_WAKEUP_MASK  (WAKE domain DMA wakeup source indices 31-43)
 */
static uint32_t s_irqWakeupMask[POWER_IRQ_WAKEUP_MASK_COUNT];
static uint32_t s_mainDmaWakeupMask[POWER_DMA_WAKEUP_MASK_COUNT];
static uint32_t s_wakeDmaWakeupMask[POWER_DMA_WAKEUP_MASK_COUNT];

#if PMU_DRIVER_UPDATE_TRIM_VALUE
/* Written only during POWER_Init(); Run and standby transitions preserve this mode. */
static pmu_body_bias_mode_t s_initialBodyBiasMode;
#endif

/* File-scope MEMCON slice base pointers. Shared by every helper that touches MEMCON
 * so the array is not redeclared on the stack of each callee. */
static MEMCON_SLICE_Type *const s_memconSliceBases[] = MEMCON_SLICE_BASE_PTRS;

/* Four RT2660 SW-controllable power domains (PD_CPU/NPU/COMM/MEDIA). */
static const uint8_t s_swPowerDomains[] = {
    (uint8_t)kPOWER_DomainCpu,
    (uint8_t)kPOWER_DomainNpu,
    (uint8_t)kPOWER_DomainComm,
    (uint8_t)kPOWER_DomainMedia,
};

/*
 * CSSI/ELS LP handshake bypass flag.
 *
 * Default: true (bypass enabled) - CSSI firmware is not yet available for early
 * bring-up.  Set to false via POWER_SetCssiLpHandshakeBypass() when CSSI firmware
 * is ready for production validation.
 *
 * TEST ONLY: this bypass MUST be disabled before production use.
 */
static bool s_cssiBypass = true;

/* Board-registered external-regulator hooks (NULL = use the on-chip DCDC/LDOs, the default).
 * fsl_power stores only the pointer; the board owns the pointed-to struct's lifetime. */
static const power_ext_regulator_hooks_t *s_extRegHooks = NULL;

/*******************************************************************************
 * Private helpers
 ******************************************************************************/

/*
 * Builds step-mode masks from a power_cmc_step_config_t and applies them to
 * the given CMC instance register block.
 */
static void POWER_ApplyCmcStepConfig(POWERCON_CMC_CTRL_Type *base, const power_cmc_step_config_t *cfg)
{
    /* Map the five CMC step fields to a pointer array for uniform iteration. */
    const power_step_config_t *steps[] = {
        &cfg->busMasterLpcg, &cfg->busSlaveLpcg, &cfg->rootClockGate, &cfg->clockSource, &cfg->powerDomain,
    };
    uint8_t sleepMask   = 0U;
    uint8_t wakeupMask  = 0U;
    uint32_t countValue = 0U;

    /* Build sleep and wakeup count-mode masks; capture the shared countValue. */
    for (uint8_t i = 0U; i < ARRAY_SIZE(steps); i++)
    {
        if (steps[i]->sleepMode == kPOWER_StepModeCount)
        {
            sleepMask |= (uint8_t)((1U << i) & 0xFFU);
            countValue = steps[i]->countValue;
        }
        if (steps[i]->wakeupMode == kPOWER_StepModeCount)
        {
            wakeupMask |= (uint8_t)((1U << i) & 0xFFU);
            countValue = steps[i]->countValue;
        }
    }

    /* Write mode mask; set count value only when at least one step uses count mode. */
    POWERCON_SetCmcStepModeMask(base, sleepMask, wakeupMask);
    if ((sleepMask | wakeupMask) != 0U)
    {
        POWERCON_SetCmcCountValue(base, countValue);
    }
}

/*!
 * brief Flushes the accumulated SW wakeup masks to the CMC0/1/2 hardware registers.
 *
 * Writes accumulated wakeup masks to the three CMC instances according to the
 * RT2660-specific CMC-to-domain routing:
 *   CMC0 <- s_irqWakeupMask     (CPU / M85 core, any NVIC interrupt)
 *   CMC1 <- s_mainDmaWakeupMask (MAIN domain DMA wakeup source indices 0-63)
 *   CMC2 <- s_wakeDmaWakeupMask (WAKE domain DMA wakeup source indices 31-43)
 *
 * Each CMC receives only its relevant wakeup type; the other register array is
 * written as all-masked so it cannot generate spurious wakeups.
 *
 * Called automatically before every POWER_Enter*() including Power Down (PD_WAKE
 * remains powered in Power Down, so the CMC2 DMA mask is always relevant).  Also
 * public so an application can apply the masks ahead of a bare __WFI() or inspect
 * the CMC registers; the function is idempotent.
 */
void POWER_ApplyWakeupSources(void)
{
    uint32_t allMasked[POWER_IRQ_WAKEUP_MASK_COUNT]; /* large enough for both arrays */
    uint32_t enableMask[POWER_IRQ_WAKEUP_MASK_COUNT];
    uint32_t i;

    /* CMC0: IRQ wakeup only. */
    for (i = 0U; i < POWER_IRQ_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i]  = 0xFFFFFFFFU;
        enableMask[i] = ~s_irqWakeupMask[i]; /* 1 = enable for wakeup */
    }
    POWERCON_DisableWakeupIRQ(SYSCON__POWERCON_CMC0_CTRL, allMasked);
    POWERCON_EnableWakeupIRQ(SYSCON__POWERCON_CMC0_CTRL, enableMask);
    /* CMC0 DMA - keep all-masked (no DMA wakeup sources on CPU domain). */
    for (i = 0U; i < POWER_DMA_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i] = 0xFFFFFFFFU;
    }
    POWERCON_DisableWakeupDMA(SYSCON__POWERCON_CMC0_CTRL, allMasked);

    /* CMC1: MAIN domain DMA wakeup only. */
    for (i = 0U; i < POWER_DMA_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i]  = 0xFFFFFFFFU;
        enableMask[i] = ~s_mainDmaWakeupMask[i];
    }
    POWERCON_DisableWakeupDMA(SYSCON__POWERCON_CMC1_CTRL, allMasked);
    POWERCON_EnableWakeupDMA(SYSCON__POWERCON_CMC1_CTRL, enableMask);
    /* CMC1 IRQ - keep all-masked. */
    for (i = 0U; i < POWER_IRQ_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i] = 0xFFFFFFFFU;
    }
    POWERCON_DisableWakeupIRQ(SYSCON__POWERCON_CMC1_CTRL, allMasked);

    /* CMC2: WAKE domain DMA wakeup only (PD_WAKE remains powered in Power Down). */
    for (i = 0U; i < POWER_DMA_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i]  = 0xFFFFFFFFU;
        enableMask[i] = ~s_wakeDmaWakeupMask[i];
    }
    POWERCON_DisableWakeupDMA(SYSCON__POWERCON_CMC2_CTRL, allMasked);
    POWERCON_EnableWakeupDMA(SYSCON__POWERCON_CMC2_CTRL, enableMask);
    /* CMC2 IRQ - keep all-masked. */
    for (i = 0U; i < POWER_IRQ_WAKEUP_MASK_COUNT; i++)
    {
        allMasked[i] = 0xFFFFFFFFU;
    }
    POWERCON_DisableWakeupIRQ(SYSCON__POWERCON_CMC2_CTRL, allMasked);
}

#if PMU_DRIVER_UPDATE_TRIM_VALUE
static status_t POWER_InitBodyBiasConfig(void)
{
    const uint32_t errMask = FSB_FUSE_STAT_RD_ERR_MASK | FSB_FUSE_STAT_RLD_ERR_MASK | FSB_FUSE_STAT_FUSE_ERR_MASK |
                             FSB_FUSE_STAT_ADDR_ERR_MASK;
    if ((MAIN__FSB->FSB_STATUS & FSB_FSB_STATUS_VALL_MASK) == 0U)
    {
        return kStatus_Busy;
    }

    MAIN__FSB->FUSE_STAT = MAIN__FSB->FUSE_STAT;
    uint32_t selected    = MAIN__FSB->FUSE[POWER_BODYBIAS_FUSE_WORD_ANA_CFG13];
    if ((MAIN__FSB->FUSE_STAT & errMask) != 0U)
    {
        return kStatus_Fail;
    }
    if ((selected & POWER_ANA_CFG13_TRIM_SEL_MASK) == 0U)
    {
        MAIN__FSB->FUSE_STAT = MAIN__FSB->FUSE_STAT;
        selected             = MAIN__FSB->FUSE[POWER_BODYBIAS_FUSE_WORD_ANA_CFG12];
        if ((MAIN__FSB->FUSE_STAT & errMask) != 0U)
        {
            return kStatus_Fail;
        }
    }

    uint32_t modeSel      = (selected & POWER_ANA_CFG_MODE_SEL_MASK) >> POWER_ANA_CFG_MODE_SEL_SHIFT;
    s_initialBodyBiasMode = (pmu_body_bias_mode_t)modeSel;
    return kStatus_Success;
}
#endif /* PMU_DRIVER_UPDATE_TRIM_VALUE */

/*
 * Clears PDCON sleep-event flags before entering a low-power mode so stale
 * PDSEF state from a previous transition cannot be mistaken for this entry.
 * RESETCON sticky reset status is intentionally left to the example/application.
 */
static void POWER_ClearPdsef(void)
{
    for (uint8_t domain = 0U; domain < POWER_PDCON_DOMAIN_COUNT; domain++)
    {
        (void)PDCON_GetAndClearEvent(SYSCON__PDCON, domain, true);
    }
}

/*
 * Allow the low-power sequence to power down MAIN-domain TCM by clearing the
 * GPR_COLD_0 force-alive override. Other GPR_COLD_0 bits are application owned
 * and must be preserved.
 */
static void POWER_ClearMainTcmForceAlive(void)
{
    uint32_t gprCold0 = POWERCON_GetColdGPR(SYSCON__POWERCON_SOC_CTRL, 0U);
    gprCold0 &= ~POWER_GPR_COLD0_MAIN_TCM_FORCE_ALIVE_MASK;
    POWERCON_SetColdGPR(SYSCON__POWERCON_SOC_CTRL, 0U, gprCold0);
}

/*
 * Switches every SW-controllable power domain from software to hardware trigger.
 * Used before every standby entry so CMC/SSC drives the standby sequence rather
 * than software.
 */
static inline void POWER_ForceAllDomainsToHwTrigger(void)
{
    for (uint32_t i = 0U; i < ARRAY_SIZE(s_swPowerDomains); i++)
    {
        PDCON_EnableDomainSwTrigger(SYSCON__PDCON, s_swPowerDomains[i], false);
    }
}

/*
 * Configures MEMCON sleep-mode power state for a single memory identifier.
 * Convenience wrapper for the common 1-block case (OCRAM per-block, LLC, Audio, WakeSram)
 * that avoids the 1-element array boilerplate of POWER_SetMemSlicesSleepMode().
 */
static void POWER_SetMemBlockSleepMode(power_memory_t mem, memcon_power_mode_t mode)
{
    uint8_t sliceIdx = (uint8_t)((uint32_t)mem >> 8U);
    uint8_t blockIdx = (uint8_t)((uint32_t)mem & 0xFFU);
    MEMCON_SLICE_SetSleepBlockMode(s_memconSliceBases[sliceIdx], blockIdx, mode);
}

/*
 * Configures MEMCON sleep-mode power state for a list of memory identifiers that share
 * the same mode. Use POWER_SetMemBlockSleepMode() for the 1-block case.
 */
static void POWER_SetMemSlicesSleepMode(const power_memory_t *mems, uint32_t count, memcon_power_mode_t mode)
{
    for (uint32_t i = 0U; i < count; i++)
    {
        uint8_t sliceIdx = (uint8_t)((uint32_t)mems[i] >> 8U);
        uint8_t blockIdx = (uint8_t)((uint32_t)mems[i] & 0xFFU);
        MEMCON_SLICE_SetSleepBlockMode(s_memconSliceBases[sliceIdx], blockIdx, mode);
    }
}

/*
 * Standby/run-mode helpers used by every POWER_Enter*() path.
 */
/*!
 * brief Perform the CSSI/ELS LP handshake before standby entry.
 *
 * When bypass is disabled (production mode), this function:
 *   1. Sends an LP permission request to CSSI firmware via MU.
 *   2. Waits for CSSI firmware to respond allow/deny via MU reply.
 *   3. If allowed, asserts MAIN__MODCON ELS_LP_HDSK.ELS_LP_REQ to notify
 *      the ELS hardware block that LP entry is imminent.
 *
 * Communication with CSSI uses the Messaging Unit (MU).  The exact MU
 * message protocol will be defined when CSSI firmware is ready.
 *
 * Returns true if LP entry is allowed (or bypass is active),
 * false if CSSI denied the LP request.
 */
static bool POWER_RequestCssiLpEntry(void)
{
    if (s_cssiBypass)
    {
        /*
         * TEST ONLY: CSSI handshake bypassed.
         * CSSI firmware is not yet available for this bring-up phase.
         * Remove this bypass before production validation - call
         * POWER_SetCssiLpHandshakeBypass(false) when CSSI firmware is ready.
         */
        SYSCON__POWERCON_CMC0_CTRL->NON_IRQ_CS &= ~POWERCON_CMC_CTRL_NON_IRQ_CS_CSSI_EN_MASK;
        SYSCON__POWERCON_CMC1_CTRL->NON_IRQ_CS &= ~POWERCON_CMC_CTRL_NON_IRQ_CS_CSSI_EN_MASK;
        SYSCON__POWERCON_CMC2_CTRL->NON_IRQ_CS &= ~POWERCON_CMC_CTRL_NON_IRQ_CS_CSSI_EN_MASK;
        return true;
    }

    /*
     * Production path - CSSI firmware required.
     *
     * Step 1: Send LP request to CSSI via MU and wait for allow/deny response.
     *         Communication protocol (message codes and MU channel assignment)
     *         will be defined when CSSI firmware is available.
     *         TODO: implement MU send + receive when CSSI firmware is ready.
     *
     * Step 2: If CSSI allows LP entry, assert ELS_LP_REQ via MAIN__MODCON
     *         ELS_LP_HDSK register (IP[53].CFG[3], bit 16) to notify the ELS
     *         hardware block.  CSSI then asserts allow_lp to POWERCON.
     *
     * Step 3: If CSSI denies, return false - the caller must not issue WFI.
     */

    /* Placeholder: always allow until MU protocol is finalized. */
    /* TODO: replace with actual MU send/receive and MODCON write. */
    MAIN__MODCON->IP[53U].CFG[3U] |= MODCON_CFG_ELS_LP_REQ_MASK;

    return true; /* TODO: return false if CSSI MU response is deny. */
}

static status_t POWER_PrepareStandby(void)
{
    POWER_ClearPdsef();
    POWER_ClearMainTcmForceAlive();
    return PMU_ApplyBodyBiasModeBlocking(SYSCON__PMU, kPMU_BodyBiasZBB);
}

static bool POWER_BodyBiasReady(void)
{
    return PMU_GetBodyBiasNwellVoltageOk(SYSCON__PMU) && PMU_GetBodyBiasPwellVoltageOk(SYSCON__PMU);
}

static inline void POWER_ExecuteWfi(void)
{
    SCB->SCR |= SCB_SCR_SLEEPDEEP_Msk;
    __DSB();
    __WFI();
    __ISB();

    /* A subsequent WFI in Run mode must enter shallow sleep. */
    SCB->SCR &= ~SCB_SCR_SLEEPDEEP_Msk;
}

static inline void POWER_RestoreActiveXmcMask(void)
{
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x07U);
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL &= ~(POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);
}

static inline uint32_t POWER_BuildPmucfgStbyWord(uint32_t pmuMode,
                                                 pmu_dcdc_mode_t dcdcMode,
                                                 uint32_t coreLevel,
                                                 pmu_ldo_mode_t ldo0V8Mode,
                                                 pmu_ldo_mode_t ldo1V8Mode,
                                                 uint32_t ldoVdda1V8Mode,
                                                 bool hqref,
                                                 uint8_t sensorMask)
{
    power_pmu_state_t pmucfgStby = {0};
    pmucfgStby.pmuMode           = pmuMode;
    pmucfgStby.dcdcMode          = (dcdcMode == kPMU_DcdcModePWM) ? 1U : 0U;
    pmucfgStby.coreLvl           = coreLevel;
    pmucfgStby.ldo0V8Mode        = (uint32_t)ldo0V8Mode;
    pmucfgStby.ldo1V8Mode        = (uint32_t)ldo1V8Mode;
    pmucfgStby.ldoVdda1V8Mode    = ldoVdda1V8Mode;
    pmucfgStby.hqref             = hqref ? 1U : 0U;
    pmucfgStby.sensorTemp        = (sensorMask >> 0U) & 1U;
    pmucfgStby.sensor0V8         = (sensorMask >> 1U) & 1U;
    pmucfgStby.sensor1V8         = (sensorMask >> 2U) & 1U;
    pmucfgStby.sensorVdda        = (sensorMask >> 3U) & 1U;
    pmucfgStby.sensorCore        = (sensorMask >> 4U) & 1U;
    pmucfgStby.sensorPmu         = (sensorMask >> 5U) & 1U;
    return pmucfgStby.word;
}

static inline void POWER_ConfigureAllDomainSleepEvents(
    pdcon_event_t cpu, pdcon_event_t npu, pdcon_event_t comm, pdcon_event_t media, pdcon_event_t main)
{
    const pdcon_event_t events[] = {cpu, npu, comm, media};
    for (uint32_t i = 0U; i < ARRAY_SIZE(s_swPowerDomains); i++)
    {
        (void)PDCON_SetEventInLowPowerModes(SYSCON__PDCON, s_swPowerDomains[i], events[i]);
    }
    (void)PDCON_SetEventInLowPowerModes(SYSCON__PDCON, kPOWER_DomainMain, main);
}

/*
 * Applies a single wakeup-source update to the SW shadow masks.
 *
 * Decodes the opaque power_wakeup_source_t encoding and applies enable / disable
 * to the correct CMC shadow array (IRQ / MAIN DMA / WAKE DMA). Inverted polarity:
 * enable = clear the bit; disable = set the bit (matches hardware register).
 *
 * bits[31:28] = 0x0 -> IRQ (CMC0),     index = bits[8:0] (0-383)
 * bits[31:28] = 0x1 -> MAIN DMA (CMC1), index = bits[5:0] (0-63)
 * bits[31:28] = 0x2 -> WAKE DMA (CMC2), index = bits[5:0] (0-63)
 */
static inline void POWER_UpdateWakeupMask(power_wakeup_source_t source, bool enable)
{
    uint32_t type      = ((uint32_t)source >> 28U) & 0xFU;
    uint32_t index     = (uint32_t)source & 0x1FFU;
    uint32_t *mask     = NULL;
    uint32_t wordCount = 0U;

    switch (type)
    {
        case 0x0U: /* IRQ -> CMC0 (9-bit index) */
            mask      = s_irqWakeupMask;
            wordCount = POWER_IRQ_WAKEUP_MASK_COUNT;
            break;
        case 0x1U: /* MAIN domain DMA -> CMC1 (6-bit index) */
            index     = (uint32_t)source & 0x3FU;
            mask      = s_mainDmaWakeupMask;
            wordCount = POWER_DMA_WAKEUP_MASK_COUNT;
            break;
        case 0x2U: /* WAKE domain DMA -> CMC2 (6-bit index) */
            index     = (uint32_t)source & 0x3FU;
            mask      = s_wakeDmaWakeupMask;
            wordCount = POWER_DMA_WAKEUP_MASK_COUNT;
            break;
        default:
            return; /* Unknown source type - no action. */
    }

    if (index >= (wordCount * 32U))
    {
        return;
    }

    uint32_t bit = 1UL << (index % 32U);
    if (enable)
    {
        mask[index / 32U] &= ~bit;
    }
    else
    {
        mask[index / 32U] |= bit;
    }
}

/*
 * Media MIPI CSI/DSI PHY 0.8 V supply, controlled by WAKE_MODCON MIPI_0V8_CFG
 * (PWR_EN bit 0: power switch; DATA_EN bit 1: data isolation).
 * The PHY must never be powered while PD_MEDIA is unpowered, and must be isolated
 * before the domain loses power.
 */
/*
 * Powers the WAKE_MIPI_0V8 PHY on or off with the correct isolation sequence.
 *   off: isolate first (DATA_EN=0), then drop PHY supply (PWR_EN=0).
 *   on : ensure fully isolated/off, raise PHY supply (PWR_EN=1), then de-isolate (DATA_EN=1).
 */
static inline void POWER_MediaMipiPhySetPower(bool on)
{
    uint32_t cfg = MODCON_GetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U);

    if (on)
    {
        cfg &= ~(MODCON_CFG_DATA_EN_MASK | MODCON_CFG_PWR_EN_MASK);
        MODCON_SetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U, cfg);
        cfg |= MODCON_CFG_PWR_EN_MASK;
        MODCON_SetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U, cfg);
        cfg |= MODCON_CFG_DATA_EN_MASK;
        MODCON_SetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U, cfg);
    }
    else
    {
        cfg &= ~MODCON_CFG_DATA_EN_MASK;
        MODCON_SetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U, cfg);
        cfg &= ~MODCON_CFG_PWR_EN_MASK;
        MODCON_SetCFG((uint32_t)kModCon_WAKE_MIPI_0V8, 0U, cfg);
    }
}

static inline void POWER_MediaMipiPhyPowerOff(void)
{
    POWER_MediaMipiPhySetPower(false);
}
static inline void POWER_MediaMipiPhyPowerOn(void)
{
    POWER_MediaMipiPhySetPower(true);
}

/*!
 * @brief Power down the VBAT retention SRAM (Deep Power Down 2, no retention).
 *
 * VBAT__SRAM CTRL PWR_MODE [5:2] must not step ACTIVE->SHUTDOWN directly - the RM
 * requires the INTERMEDIATE state in between - so step ACTIVE(6) -> INTERMEDIATE(2)
 * -> SHUTDOWN(0).  For Deep Power Down 1 (retain) the SRAM is left ACTIVE and held
 * by the always-on VBAT domain (VDD_PMU stays on), so this is not called.
 * [hw-defer] pending silicon confirmation of the VBAT SRAM power sequence.
 */
static void POWER_ShutdownVbatSram(void)
{
    uint32_t ctrl    = VBAT__SRAM->CTRL & ~(uint32_t)SRAM_CTRL_PWR_MODE_MASK;
    VBAT__SRAM->CTRL = ctrl | SRAM_CTRL_PWR_MODE(2U); /* INTERMEDIATE (INT) */
    VBAT__SRAM->CTRL = 0UL;                           /* SHUTDOWN (SD = 0)  */
}

/*!
 * brief Acquire ownership once or repeat Busy results for a Blocking SDK caller.
 *
 * No interrupt or scheduler state is changed. A Blocking caller must not
 * preempt an existing owner that cannot run until this call returns.
 */
static status_t POWER_LockRunRegulatorCtrl(bool blocking)
{
    status_t status = kStatus_Success;
    do
    {
        status = POWER_TryLockRunRegulatorCtrl();
    } while (blocking && (status == kStatus_Busy));
    return status;
}

/*!
 * brief Read CLOCK-owned PLL reference gates before allowing an LDOQ supply change.
 *
 * Audio and Video PLL references are controlled by CLOCK, outside POWERCON.
 * Their live enable bits still prevent retuning or stopping their LDOQ supply.
 */
static bool POWER_CguAnalogConsumer(power_regulator_t id)
{
    uint32_t mask = CGUANA_CGUA_CTRL_REG_CGUA_CLKGEN_CKREF_AUDIOPLL_EN_MASK |
                    CGUANA_CGUA_CTRL_REG_CGUA_CLKGEN_CKREF_VIDEOPLL_EN_MASK;
    return (id == kPOWER_RegulatorLdoq) && ((SYSCON__CGUANA->CGUA_CTRL_REG & mask) != 0U);
}

/*!
 * brief Select the POWERCON and FSM source bits supplied by one CGU LDO.
 */
static uint32_t POWER_CguConsumers(power_regulator_t id)
{
    return id == kPOWER_RegulatorLdoa ? 0x13EU : 0x80U;
}

/*!
 * brief Keep HQREF requested while an output or sensor requires it.
 */
static bool POWER_HqrefRequired(uint32_t active, uint32_t sources)
{
    uint32_t sensors =
        POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_TEMP_MASK | POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_0V8_MASK |
        POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_1V8_MASK | POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_VDDA_MASK |
        POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_CORE_MASK | POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_PMU_MASK;
    if (((active & sensors) != 0U) || (sources != 0U) ||
        (((active & POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE_MASK) >> POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE_SHIFT) ==
         kPMU_ModeHP))
    {
        return true;
    }
    return ((active & POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_0V8_MASK) ==
            POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_0V8(kPMU_LdoModeHP)) ||
           ((active & POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_1V8_MASK) ==
            POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_1V8(kPMU_LdoModeHP)) ||
           ((active & POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDDA_1V8_MASK) ==
            POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDDA_1V8(kPMU_LdoVdda1V8HP));
}

/*!
 * brief Generate an FSM request edge; an ON request waits for readiness.
 */
static void POWER_StartCguFsm(uint32_t mask, bool enable)
{
    uint32_t reg = SYSCON__CGUANA->CGUAD_CTRL_REG;
    reg &= ~(CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_ON_REQ(mask) | CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_OFF_REQ(mask));
    SYSCON__CGUANA->CGUAD_CTRL_REG = reg;
    SYSCON__CGUANA->CGUAD_CTRL_REG = reg | (enable ? CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_ON_REQ(mask) :
                                                     CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_OFF_REQ(mask));
    if (enable)
    {
        mask &= CGUANA_CGUAD_CTRL_STS_CGUAD_FSM_RDY_MASK;
        while ((SYSCON__CGUANA->CGUAD_CTRL_STS & mask) != mask)
        {
        }
    }
}

/* Supply-only startup; the caller holds regulator ownership and has enabled HQREF. */
static status_t POWER_EnableRunCguLdoRequest(uint32_t mask)
{
    if ((SYSCON__CGUANA->CGUAD_CTRL_STS & mask) == 0U)
    {
        POWER_StartCguFsm(mask, true);
    }
    uint32_t sources = POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL);
    if ((sources & mask) == 0U)
    {
        return POWERCON_UpdateCsrccfgActive(SYSCON__POWERCON_SOC_CTRL, sources | mask);
    }
    return kStatus_Success;
}

/*!
 * brief Apply the PMU members of a caller-validated bundle under existing ownership.
 *
 * Static analog settings, sensor thresholds and protection routes are initialized
 * separately through PMU_Config*. DCDC updates its PMU coarse voltage and POWERCON
 * fields, preserving fine adjustment. Main LDOs update their adjustable voltage
 * banks, preserving limiter, bypass and other outputs. Accumulate Active fields for one transfer.
 * The caller supplies valid encodings and satisfies mode, sensor and supply
 * prerequisites. Read the current Active word once, merge all targets locally,
 * then submit one combined transfer when the request changes.
 */
static status_t POWER_SetRunPmuRegulatorsConfig(const power_run_regulators_config_t *config)
{
    const void *const pmu[] = {config->dcdc, config->ldo0V8, config->ldo1V8, config->ldoVdda};
    uint32_t active         = POWERCON_GetPmucfgActive(SYSCON__POWERCON_SOC_CTRL);
    uint32_t sources        = POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL);
    uint32_t initialPstate  = POWERCON_MAKE_ACTIVE_PSTATE(active, sources);

    for (power_regulator_t id = kPOWER_RegulatorDcdc; id <= kPOWER_RegulatorLdoVdda; id++)
    {
        if (pmu[id] == NULL)
        {
            continue;
        }
        uint32_t sensorMask;
        uint32_t mode;
        bool sensor;

        switch (id)
        {
            case kPOWER_RegulatorDcdc:
            {
                const pmu_dcdc_config_t *cfg = pmu[id];
                PMU_SetDcdcVoltage(SYSCON__PMU, cfg->voutAdj, false);
                active     = ((active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_CORE_LVL_MASK) |
                          POWERCON_SOC_CTRL_PMUCFG_ACTIVE_CORE_LVL(cfg->voutAdj));
                active     = ((active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_DCDC_MODE_MASK) |
                          POWERCON_SOC_CTRL_PMUCFG_ACTIVE_DCDC_MODE(cfg->mode == kPMU_DcdcModePWM ? 1U : 0U));
                sensor     = cfg->sensorEnable;
                sensorMask = POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_CORE_MASK;
                mode       = 1U;
                break;
            }
            case kPOWER_RegulatorLdo0V8:
            {
                const pmu_ldo_vdd0v8_config_t *cfg = pmu[id];
                PMU_SetLdoVdd0V8Voltage(SYSCON__PMU, cfg->voltSel, cfg->lpVoltSel);
                active = (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_0V8_MASK) |
                         POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_0V8(cfg->mode);
                mode       = cfg->mode;
                sensor     = cfg->sensorEnable;
                sensorMask = POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_0V8_MASK;
                break;
            }
            case kPOWER_RegulatorLdo1V8:
            {
                const pmu_ldo_vdd1v8_config_t *cfg = pmu[id];
                PMU_SetLdoVdd1V8Voltage(SYSCON__PMU, cfg->voltSel, cfg->lpVoltSel);
                active = (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_1V8_MASK) |
                         POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDD_1V8(cfg->mode);
                mode       = cfg->mode;
                sensor     = cfg->sensorEnable;
                sensorMask = POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_1V8_MASK;
                break;
            }
            default:
            {
                const pmu_ldo_vdda1v8_config_t *cfg = pmu[id];
                PMU_SetLdoVdda1V8Voltage(SYSCON__PMU, cfg->voltSel);
                active = (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDDA_1V8_MASK) |
                         POWERCON_SOC_CTRL_PMUCFG_ACTIVE_LDO_VDDA_1V8(cfg->mode);
                mode       = cfg->mode;
                sensor     = cfg->sensorEnable;
                sensorMask = POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_VDDA_MASK;
                break;
            }
        }
        if (id != kPOWER_RegulatorDcdc)
        {
            bool pmuHp = (((active & POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE_MASK) >>
                           POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE_SHIFT) == kPMU_ModeHP) ?
                             true :
                             false;
            sensor     = (sensor && (pmuHp || (mode != 0U))) ? true : false;
        }
        active = (active & ~sensorMask) | (sensor ? sensorMask : 0U);
    }
    if (config->vddPmu != NULL)
    {
        active = (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_PMU_MASK) |
                 (config->vddPmu->sensorEnable ? POWERCON_SOC_CTRL_PMUCFG_ACTIVE_SENSOR_PMU_MASK : 0U);
    }
    if (POWER_HqrefRequired(active, sources))
    {
        active |= POWERCON_SOC_CTRL_PMUCFG_ACTIVE_HQREF_MASK;
    }
    uint32_t pstate = POWERCON_MAKE_ACTIVE_PSTATE(active, sources);
    if (pstate != initialPstate)
    {
        return POWERCON_UpdateActivePstate(SYSCON__POWERCON_SOC_CTRL, pstate);
    }
    return kStatus_Success;
}

/*!
 * brief Apply one CGU LDO config under existing caller ownership.
 *
 * The caller arranges VDDA supply and a quiescent rail before changing trim.
 * Enabling starts a non-ready FSM before submitting its dedicated Active bit.
 * Disabling releases only that bit; clock and PLL-reference consumers retain
 * their supply. Once no consumer remains, request OFF and wait before returning
 * so a following caller can lower the upstream supply.
 */
static status_t POWER_SetRunCguLdoConfig(power_regulator_t id, const power_cgu_ldo_config_t *config)
{
    uint32_t voltageCode;
    for (voltageCode = 0U; voltageCode < ARRAY_SIZE(s_cguLdoVoltagesMv); voltageCode++)
    {
        if (s_cguLdoVoltagesMv[voltageCode] == config->voltSel)
        {
            break;
        }
    }
    if (voltageCode == ARRAY_SIZE(s_cguLdoVoltagesMv))
    {
        return kStatus_InvalidArgument;
    }

    uint32_t mask    = ((id == kPOWER_RegulatorLdoa) ? CLOCK_CGUANA_FSM_LDOA : CLOCK_CGUANA_FSM_LDOQ);
    uint32_t sources = POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL);
    status_t status  = kStatus_Success;
    if (config->enabled && !POWERCON_GetHqrefActive(SYSCON__POWERCON_SOC_CTRL))
    {
        status = POWERCON_UpdateHqrefActive(SYSCON__POWERCON_SOC_CTRL, true);
        if (status != kStatus_Success)
        {
            return status;
        }
    }
    uint32_t reg = SYSCON__CGUANA->CGUA_CTRL_REG;
    uint32_t target;
    if (id == kPOWER_RegulatorLdoa)
    {
        target = (reg & ~CGUANA_CGUA_CTRL_REG_CGUA_LDOA0P8V_VOUT_SEL_MASK) |
                 CGUANA_CGUA_CTRL_REG_CGUA_LDOA0P8V_VOUT_SEL(voltageCode);
    }
    else
    {
        target = (reg & ~CGUANA_CGUA_CTRL_REG_CGUA_LDOQ0P8V_VOUT_SEL_MASK) |
                 CGUANA_CGUA_CTRL_REG_CGUA_LDOQ0P8V_VOUT_SEL(voltageCode);
    }
    if (target != reg)
    {
        SYSCON__CGUANA->CGUA_CTRL_REG = target;
    }
    if (config->enabled)
    {
        return POWER_EnableRunCguLdoRequest(mask);
    }
    else
    {
        if ((sources & mask) != 0U)
        {
            status = POWERCON_UpdateCsrccfgActive(SYSCON__POWERCON_SOC_CTRL, sources & ~mask);
        }
        if (status != kStatus_Success)
        {
            return status;
        }
        uint32_t consumers = POWER_CguConsumers(id);
        uint32_t requests  = ((SYSCON__CGUANA->CGUAD_CTRL_REG & CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_ON_REQ_MASK) >>
                             CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_ON_REQ_SHIFT);
        uint32_t ready     = SYSCON__CGUANA->CGUAD_CTRL_STS & CGUANA_CGUAD_CTRL_STS_CGUAD_FSM_RDY_MASK;
        if (!POWER_CguAnalogConsumer(id) && (((sources | requests | ready) & consumers) == 0U))
        {
            POWER_StartCguFsm(mask, false);
            while ((SYSCON__CGUANA->CGUAD_CTRL_STS & mask) != 0U)
            {
            }
        }
    }
    return kStatus_Success;
}

/*!
 * brief Apply optional batch members inside one ownership interval.
 *
 * Input encodings and cross-output prerequisites belong to the caller. Stop
 * explicitly disabled CGU LDOs first, update PMU voltage trims and Active
 * requests, then start explicitly enabled CGU LDOs. Every phase writes directly;
 * this function provides no whole-batch validation, rollback or zero-write
 * guarantee for an invalid later member. NULL members preserve their outputs.
 */
static status_t POWER_SetRunRegulatorsConfigInternal(const power_run_regulators_config_t *config, bool blocking)
{
    assert(config != NULL);
    status_t status = POWER_LockRunRegulatorCtrl(blocking);
    if (status != kStatus_Success)
    {
        return status;
    }

    if ((config->dcdc == NULL) && (config->ldo0V8 == NULL) && (config->ldo1V8 == NULL) && (config->ldoVdda == NULL) &&
        (config->vddPmu == NULL) && (config->ldoa0V8 == NULL) && (config->ldoq0V8 == NULL))
    {
        POWER_UnlockRunRegulatorCtrl();
        return kStatus_Success;
    }
    const power_cgu_ldo_config_t *ldos[] = {config->ldoa0V8, config->ldoq0V8};
    /* Off targets complete before changing their upstream PMU/VDDA supply. */
    for (uint32_t i = 0U; (i < 2U) && (status == kStatus_Success); i++)
    {
        if ((ldos[i] != NULL) && !ldos[i]->enabled)
        {
            status = POWER_SetRunCguLdoConfig((power_regulator_t)(kPOWER_RegulatorLdoa + i), ldos[i]);
        }
    }
    if (status == kStatus_Success)
    {
        status = POWER_SetRunPmuRegulatorsConfig(config);
    }
    /* On targets start after upstream setup. Each target matches only one phase. */
    for (uint32_t i = 0U; (i < 2U) && (status == kStatus_Success); i++)
    {
        if ((ldos[i] != NULL) && ldos[i]->enabled)
        {
            status = POWER_SetRunCguLdoConfig((power_regulator_t)(kPOWER_RegulatorLdoa + i), ldos[i]);
        }
    }
    POWER_UnlockRunRegulatorCtrl();
    return status;
}

/*!
 * @brief Set Run voltage with regulator ownership held by the caller.
 *
 * DCDC analog, OVL, sensor and PWM compensation are initialized through PMU.
 * On-chip voltage updates the PMU coarse field and clears fine adjustment. POWERCON
 * PMU_MODE, DCDC_MODE and CORE_LVL are synchronized through the P-Channel.
 * Other analog settings and Active fields are preserved. External hooks receive millivolts.
 */
static status_t POWER_SetRunVoltage(uint32_t voltageMv)
{
    uint32_t status = kStatus_Success;
    uint32_t active = POWERCON_GetPmucfgActive(SYSCON__POWERCON_SOC_CTRL);
    active          = (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE_MASK) |
             POWERCON_SOC_CTRL_PMUCFG_ACTIVE_PMU_MODE(kPMU_ModeHP) | POWERCON_SOC_CTRL_PMUCFG_ACTIVE_HQREF_MASK;
    if ((s_extRegHooks != NULL) && (s_extRegHooks->setCoreVoltage != NULL))
    {
        status = s_extRegHooks->setCoreVoltage(voltageMv);
    }
    else
    {
        uint8_t code = (voltageMv == 800U) ? 0U : (uint8_t)((voltageMv - 225U) / 25U);
        PMU_SetDcdcVoltage(SYSCON__PMU, code, true);
        active =
            (active & ~POWERCON_SOC_CTRL_PMUCFG_ACTIVE_CORE_LVL_MASK) | POWERCON_SOC_CTRL_PMUCFG_ACTIVE_CORE_LVL(code);
        uint32_t pstate = POWERCON_MAKE_ACTIVE_PSTATE(active, POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL));
        if (pstate != POWERCON_GetActivePstate(SYSCON__POWERCON_SOC_CTRL))
        {
            status = POWERCON_UpdateActivePstate(SYSCON__POWERCON_SOC_CTRL, pstate);
        }
    }
    return status;
}

/*!
 * @brief Order voltage and body-bias steps around the synchronous clock callback.
 *
 * Targets are applied before Run performance upgrades or same-mode updates and
 * after downgrades. The caller qualifies the target voltage for its Run clock
 * and serializes the complete sequence. This entry owns each power phase and
 * releases ownership only around the void CLOCK callback.
 */
static status_t POWER_EnterRunModeInternal(power_run_mode_t mode,
                                           uint32_t dcdcVoltageMv,
                                           power_clock_cb_t clockCb,
                                           bool blocking)
{
    power_run_mode_t currentMode;
    pmu_body_bias_mode_t targetBias;
    bool voltageFirst;

    if ((dcdcVoltageMv < 700U) || (dcdcVoltageMv > 975U))
    {
        return kStatus_OutOfRange;
    }
    if (((dcdcVoltageMv - 700U) % 25U) != 0U)
    {
        return kStatus_InvalidArgument;
    }
    status_t status = POWER_LockRunRegulatorCtrl(blocking);
    if (status != kStatus_Success)
    {
        return status;
    }
    currentMode  = POWER_GetCurrentRunMode();
    voltageFirst = (mode <= currentMode) ? true : false;
#if PMU_DRIVER_UPDATE_TRIM_VALUE
    targetBias = (mode == kPOWER_RunModeLl) ? kPMU_BodyBiasZBB : s_initialBodyBiasMode;
#else
    targetBias = (mode == kPOWER_RunModeLl) ? kPMU_BodyBiasZBB : kPMU_BodyBiasFBBFull;
#endif
    if (!voltageFirst && (clockCb != NULL))
    {
        POWER_UnlockRunRegulatorCtrl();
        clockCb();
        status = POWER_LockRunRegulatorCtrl(blocking);
        if (status != kStatus_Success)
        {
            return status;
        }
    }
    status = POWER_SetRunVoltage(dcdcVoltageMv);
    if (status == kStatus_Success)
    {
        status = PMU_ApplyBodyBiasModeBlocking(SYSCON__PMU, targetBias);
    }
    POWER_UnlockRunRegulatorCtrl();
    if ((status == kStatus_Success) && voltageFirst && (clockCb != NULL))
    {
        clockCb();
    }
    return status;
}

/*******************************************************************************
 * Public API
 ******************************************************************************/

/*!
 * brief Fills power_policy_config_t with hardware reset defaults.
 *
 * All CMC and SSC steps set to Handshake mode; CSSI enabled and unlocked;
 * handshakeRouting set to NULL (POWER_SetPolicy will apply POR-default routing).
 */
void POWER_GetDefaultPolicyConfig(power_policy_config_t *config)
{
    assert(config != NULL);

    /* CMC/SSC step modes: hardware reset default is Handshake for all steps.
     * countValue reset = 0 (only relevant when mode = kPOWER_StepModeCount). */
    const power_step_config_t kStepDefault = {
        .sleepMode  = kPOWER_StepModeHandshake,
        .wakeupMode = kPOWER_StepModeHandshake,
        .countValue = 0U,
    };
    const power_cmc_step_config_t kCmcStepDefault = {
        .busMasterLpcg = kStepDefault,
        .busSlaveLpcg  = kStepDefault,
        .rootClockGate = kStepDefault,
        .clockSource   = kStepDefault,
        .powerDomain   = kStepDefault,
    };
    config->cmcCpu  = kCmcStepDefault;
    config->cmcMain = kCmcStepDefault;
    config->cmcWake = kCmcStepDefault;
    config->sscPmu  = kStepDefault;
    config->sscPmic = kStepDefault;

    /* handshakeRouting == NULL: POWER_SetPolicy will apply POR-default HSK_SEL and HSKCTRL. */
    config->handshakeRouting = NULL;
}

/*!
 * brief Fill power_handshake_routing_config_t with POR-default routing values.
 */
void POWER_GetDefaultHandshakeRoutingConfig(power_handshake_routing_config_t *config)
{
    assert(config != NULL);

    config->rcgcfgHskSel   = 0x77777777UL;
    config->csrccfgHskSel  = 0x77777777UL;
    config->csrccfgHskSel1 = 0x7UL;
    for (uint8_t i = 0U; i < 6U; i++)
    {
        config->domainHsk[i] = kPDCON_HandshakeAll;
    }
}

/*!
 * brief Apply or override the SoC handshake routing configuration.
 */
void POWER_SetHandshakeRouting(const power_handshake_routing_config_t *config)
{
    assert(config != NULL);

    powercon_topology_config_t pcTopo = {
        .rcgcfgHskSel   = config->rcgcfgHskSel,
        .csrccfgHskSel  = config->csrccfgHskSel,
        .csrccfgHskSel1 = config->csrccfgHskSel1,
    };
    POWERCON_SetTopologyConfig(SYSCON__POWERCON_SOC_CTRL, &pcTopo);

    for (uint8_t i = 0U; i < 6U; i++)
    {
        PDCON_SetHandshake(SYSCON__PDCON, i, config->domainHsk[i]);
    }
}

/*!
 * brief One-time hardware baseline setup: POWERCON/PDCON function clocks and original BB mode,
 *       standby gating baseline, active-mode clock sources, NPU/Media/Comm domain power-up,
 *       and MEMCON slice init. Call once at boot, before POWER_SetPolicy(). Not safe to call
 *       more than once (re-runs the one-time PDCON/MEMCON bring-up).
 */
void POWER_Init(void)
{
    /* 1. Enable POWERCON function clock FIRST (must precede all POWERCON accesses). */
    POWERCON_EnableFunctionClock(SYSCON__POWERCON_SOC_CTRL);

    /* 2. Enable PDCON function clock. */
    PDCON_EnableFunctionClock(SYSCON__PDCON, true);

#if PMU_DRIVER_UPDATE_TRIM_VALUE
    status_t bodyBiasStatus = POWER_InitBodyBiasConfig();
    assert(bodyBiasStatus == kStatus_Success);
    (void)bodyBiasStatus;
#endif

    /* 3. A plain WFI must neither request standby nor stall on the reset hold.
     *    Each POWER_Enter*() sets its own standby mask and CMC trigger selection. */
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x07U);
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL &= ~(POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);

    /* 4. Configure PDCON trigger mode for the four SW-controllable domains.
     *    Default: HW trigger enabled (CMC drives standby transitions).
     *             SW trigger disabled (enabled transiently in POWER_SetDomainRunMode). */
    for (uint32_t i = 0U; i < ARRAY_SIZE(s_swPowerDomains); i++)
    {
        PDCON_EnableDomainHwTrigger(SYSCON__PDCON, s_swPowerDomains[i], true);
        PDCON_EnableDomainSwTrigger(SYSCON__PDCON, s_swPowerDomains[i], false);
        (void)PDCON_SetEventInLowPowerModes(SYSCON__PDCON, s_swPowerDomains[i], kPDCON_EventNoneOrActive);
    }
    /* PD_MAIN (domain 1) is not SW-triggerable and not in s_swPowerDomains, but it DOES have a
     * PDSLPCFG field. Its low-power event is driver-fixed: NoneOrActive everywhere except
     * Power Down / Deep Power Down (set to PowerOff in those entry paths). Establish the
     * active-mode default here. */
    (void)PDCON_SetEventInLowPowerModes(SYSCON__PDCON, kPOWER_DomainMain, kPDCON_EventNoneOrActive);

    /* 5. Request all active-mode clock sources before bringing up the domains. */
    for (uint8_t i = 0U; i <= 8U; i++)
    {
        POWERCON_EnableClockSourceInActiveMode(SYSCON__POWERCON_SOC_CTRL, i);
    }

    /* 6. Only NPU, MEDIA and COMM have Run targets. PDST reports the current
     *    state, while PDRUNCFG selects the state to restore on wakeup. A domain
     *    left on by the bootloader can still have a PowerOff target. */
    static const power_domain_t kActiveDomains[] = {kPOWER_DomainNpu, kPOWER_DomainMedia, kPOWER_DomainComm};
    for (uint8_t i = 0U; i < ARRAY_SIZE(kActiveDomains); i++)
    {
        if (PDCON_GetDomainState(SYSCON__PDCON, (uint8_t)kActiveDomains[i]) != kPDCON_EventNoneOrActive)
        {
            (void)POWER_SetDomainRunMode(kActiveDomains[i], kPDCON_EventNoneOrActive);
        }
    }

    /* 7. Enable MEMCON function clock; set all slices to HW-trigger mode with all
     *    blocks in NormalPower (Active) active state.  SLPCFG (standby registers)
     *    are NOT written here - they are configured only at standby entry. */
    MEMCON_GLOBAL_EnableFunctionClock(SYSCON__MEMCON_GLOBAL, true);
    for (uint32_t i = 0U; i < ARRAY_SIZE(s_memconSliceBases); i++)
    {
        /* Write RUNCFG = Active for every block (hardware reset default made explicit;
         * hardware applies this on wakeup from standby - no SW restore needed). */
        MEMCON_SLICE_SetTriggerMode(s_memconSliceBases[i], kMEMCON_TriggerSoftware);
        for (uint8_t blk = 0U; blk < POWER_MEMCON_MAX_BLOCKS_PER_SLICE; blk++)
        {
            MEMCON_SLICE_SetActiveBlockMode(s_memconSliceBases[i], blk, kMEMCON_PowerModeActive);
        }
        MEMCON_SLICE_SoftwareTrigger(s_memconSliceBases[i]);
        /* HW-trigger mode: CMC/SSC drives standby transitions. */
        MEMCON_SLICE_SetTriggerMode(s_memconSliceBases[i], kMEMCON_TriggerHardware);
    }

    /* 8. Initialise SW wakeup state: mask all sources. */
    (void)memset(s_irqWakeupMask, 0xFF, sizeof(s_irqWakeupMask));
    (void)memset(s_mainDmaWakeupMask, 0xFF, sizeof(s_mainDmaWakeupMask));
    (void)memset(s_wakeDmaWakeupMask, 0xFF, sizeof(s_wakeDmaWakeupMask));

    s_runRegulatorCtrlLocked = 0UL;
}

/*!
 * brief Applies CMC and SSC step settings and optional handshake routing.
 *       POWER_Init() owns domain power-up and memory initialization.
 */
void POWER_SetPolicy(const power_policy_config_t *config)
{
    assert(config != NULL);

    /* 1. Only replace the current handshake routing when supplied by the caller. */
    if (config->handshakeRouting != NULL)
    {
        POWER_SetHandshakeRouting(config->handshakeRouting);
    }

    /* 2. Apply per-CMC step-mode configuration. */
    POWER_ApplyCmcStepConfig(SYSCON__POWERCON_CMC0_CTRL, &config->cmcCpu);
    POWER_ApplyCmcStepConfig(SYSCON__POWERCON_CMC1_CTRL, &config->cmcMain);
    POWER_ApplyCmcStepConfig(SYSCON__POWERCON_CMC2_CTRL, &config->cmcWake);

    /* 3. Build SSC step-mode bitmasks. */
    uint8_t sscSleepMask                  = 0U;
    uint8_t sscWakeupMask                 = 0U;
    uint32_t sscCountValue                = 0U;
    const power_step_config_t *sscSteps[] = {&config->sscPmu, &config->sscPmic};
    for (uint8_t i = 0U; i < ARRAY_SIZE(sscSteps); i++)
    {
        if (sscSteps[i]->sleepMode == kPOWER_StepModeCount)
        {
            sscSleepMask |= (uint8_t)(1U << i);
            sscCountValue = sscSteps[i]->countValue;
        }
        if (sscSteps[i]->wakeupMode == kPOWER_StepModeCount)
        {
            sscWakeupMask |= (uint8_t)(1U << i);
            sscCountValue = sscSteps[i]->countValue;
        }
    }
    POWERCON_EnableSysSleepCtrlStepMode(SYSCON__POWERCON_SYS_SLEEP_CTRL, sscSleepMask, sscWakeupMask);

    if ((sscSleepMask | sscWakeupMask) != 0U)
    {
        /* In case of step-mode count being used, set the SSC count value. */
        POWERCON_SetSysSleepCtrlCountValue(SYSCON__POWERCON_SYS_SLEEP_CTRL, sscCountValue);
    }
}

void POWER_SetExtRegulatorHooks(const power_ext_regulator_hooks_t *hooks)
{
    s_extRegHooks = hooks;
}

/*!
 * brief Accumulates a wakeup source into SW state.
 *
 * Decodes the opaque power_wakeup_source_t encoding and clears the corresponding
 * bit (inverted polarity: clear = enable wakeup).
 */
void POWER_EnableWakeupSource(power_wakeup_source_t source)
{
    POWER_UpdateWakeupMask(source, true);
}

/*!
 * brief Removes a wakeup source from SW state.
 *
 * Sets the bit for the decoded source (inverted polarity: set = mask wakeup).
 */
void POWER_DisableWakeupSource(power_wakeup_source_t source)
{
    POWER_UpdateWakeupMask(source, false);
}

/*!
 * brief Masks all accumulated wakeup sources.
 *
 * Resets all three CMC shadow arrays to all-masked (0xFF = all sources masked).
 */
void POWER_ClearAllWakeupSources(void)
{
    (void)memset(s_irqWakeupMask, 0xFF, sizeof(s_irqWakeupMask));
    (void)memset(s_mainDmaWakeupMask, 0xFF, sizeof(s_mainDmaWakeupMask));
    (void)memset(s_wakeDmaWakeupMask, 0xFF, sizeof(s_wakeDmaWakeupMask));
}

/*!
 * brief Software-triggered power domain state change.
 */
status_t POWER_SetDomainRunMode(power_domain_t domain, pdcon_event_t event)
{
    status_t status;

    /* For PD_MEDIA, isolate and power off the MIPI PHY supply BEFORE the domain loses power. */
    if ((domain == kPOWER_DomainMedia) && (event == kPDCON_EventPowerOff))
    {
        POWER_MediaMipiPhyPowerOff();
    }

    /* SW trigger must be enabled before PDCON_SoftwareTrigger() will fire. */
    PDCON_EnableDomainSwTrigger(SYSCON__PDCON, (uint8_t)domain, true);

    status = PDCON_SetEventInActiveMode(SYSCON__PDCON, (uint8_t)domain, event);
    if (status != kStatus_Success)
    {
        /* Disable SW trigger before returning on error. */
        PDCON_EnableDomainSwTrigger(SYSCON__PDCON, (uint8_t)domain, false);
        return status;
    }

    status = PDCON_SoftwareTrigger(SYSCON__PDCON, (uint8_t)domain);

    /* Always disable SW trigger after attempt; HW trigger is the standby-safe default. */
    PDCON_EnableDomainSwTrigger(SYSCON__PDCON, (uint8_t)domain, false);

    /* For PD_MEDIA, restore the MIPI PHY supply AFTER the domain is powered on. */
    if ((domain == kPOWER_DomainMedia) && (event == kPDCON_EventNoneOrActive) && (status == kStatus_Success))
    {
        POWER_MediaMipiPhyPowerOn();
    }

    return status;
}

/*!
 * brief Set SRAM block active-mode power state and apply immediately.
 */
status_t POWER_SetMemoryRunMode(power_memory_t mem, memcon_power_mode_t mode)
{
    uint8_t sliceIdx = (uint8_t)((uint32_t)mem >> 8U);
    uint8_t blockIdx = (uint8_t)((uint32_t)mem & 0xFFU);

    /* Switch to SW trigger to apply the change immediately, then restore HW trigger
     * so CMC/SSC remains in control of standby transitions. */
    MEMCON_SLICE_SetTriggerMode(s_memconSliceBases[sliceIdx], kMEMCON_TriggerSoftware);
    MEMCON_SLICE_SetActiveBlockMode(s_memconSliceBases[sliceIdx], blockIdx, mode);
    MEMCON_SLICE_SoftwareTrigger(s_memconSliceBases[sliceIdx]);
    MEMCON_SLICE_SetTriggerMode(s_memconSliceBases[sliceIdx], kMEMCON_TriggerHardware);
    return kStatus_Success;
}

/*!
 * brief Enable a subsystem root clock during active mode.
 *
 * Direct register write - no P-Channel trigger required.
 */
void POWER_EnableRunRootClock(power_root_clock_t ss)
{
    POWERCON_EnableRootClockInActiveMode(SYSCON__POWERCON_SOC_CTRL, (uint8_t)ss);
}

/*!
 * brief Disable a subsystem root clock during active mode.
 *
 * Direct register write - no P-Channel trigger required.
 */
void POWER_DisableRunRootClock(power_root_clock_t ss)
{
    POWERCON_DisableRootClockInActiveMode(SYSCON__POWERCON_SOC_CTRL, (uint8_t)ss);
}

/*!
 * brief Request system power removal through PMIC_ON_REQ in non-PMIC mode.
 */
void POWER_RequestSystemPowerOff(void)
{
    VBAT__VBATCON->CTRL |= VBATCON_CTRL_TOSP_MASK;
}

/*!
 * brief Try once to own all shared Run regulator control registers.
 *
 * Use the SDK local compare-and-set primitive and an acquire barrier. A held
 * lock returns Busy; the primitive retries only failed exclusive stores. On
 * RT2660 the primitive uses LDREX/STREX without changing PRIMASK or BASEPRI.
 * The caller provides any required protection against preemption and releases
 * only a successful acquisition.
 */
status_t POWER_TryLockRunRegulatorCtrl(void)
{
    if (!SDK_ATOMIC_LOCAL_COMPARE_AND_SET(&s_runRegulatorCtrlLocked, 0U, 1U))
    {
        return kStatus_Busy;
    }
    __DMB();
    return kStatus_Success;
}

/*!
 * brief Release ownership acquired by this caller; leave global IRQ state unchanged.
 *
 * Publish prior register and memory writes before clearing the ownership flag.
 * Only the owner writes zero, using one naturally aligned 32-bit store on CM85.
 * An interrupt before that store sees Busy; one after it can acquire ownership.
 * There is no later flag write that could erase the new owner's acquisition.
 * This release is a store, not a read-modify-write, so it needs no exclusive loop.
 * Finish protected bookkeeping before calling; restore IRQ policy afterwards.
 */
void POWER_UnlockRunRegulatorCtrl(void)
{
    __DMB();
    s_runRegulatorCtrlLocked = 0U;
}

/*!
 * brief Read coordinated Run state and effective LDO mode with ownership held.
 *
 * Read analog settings, sensor thresholds and protection routes from PMU,
 * then complete mode and sensor-enable requests from POWERCON.
 * Bypass and DCDC fine trim remain read-only observations needed to interpret
 * the output connection and voltage; Power Set does not change either field.
 */
status_t POWER_GetRunSingleRegulatorConfig(power_regulator_t id, void *config)
{
    assert(config != NULL);

    bool pmuHp = (POWERCON_GetPmuModeActive(SYSCON__POWERCON_SOC_CTRL) == kPMU_ModeHP) ? true : false;
    switch (id)
    {
        case kPOWER_RegulatorDcdc:
        {
            pmu_dcdc_config_t *cfg = config;
            PMU_GetDcdcOutputConfig(SYSCON__PMU, cfg);
            cfg->mode =
                (POWERCON_GetDcdcModeActive(SYSCON__POWERCON_SOC_CTRL) != 0U) ? kPMU_DcdcModePWM : kPMU_DcdcModePFM;
            cfg->sensorEnable = POWERCON_GetSensorCoreActive(SYSCON__POWERCON_SOC_CTRL);
            break;
        }
        case kPOWER_RegulatorLdo0V8:
        {
            pmu_ldo_vdd0v8_config_t *cfg = config;
            PMU_GetLdoVdd0V8OutputConfig(SYSCON__PMU, cfg);
            cfg->mode =
                pmuHp ? kPMU_LdoModeHP : (pmu_ldo_mode_t)POWERCON_GetLdoVdd0V8ModeActive(SYSCON__POWERCON_SOC_CTRL);
            cfg->sensorEnable = POWERCON_GetSensor0V8Active(SYSCON__POWERCON_SOC_CTRL);
            break;
        }
        case kPOWER_RegulatorLdo1V8:
        {
            pmu_ldo_vdd1v8_config_t *cfg = config;
            PMU_GetLdoVdd1V8OutputConfig(SYSCON__PMU, cfg);
            cfg->mode =
                pmuHp ? kPMU_LdoModeHP : (pmu_ldo_mode_t)POWERCON_GetLdoVdd1V8ModeActive(SYSCON__POWERCON_SOC_CTRL);
            cfg->sensorEnable = POWERCON_GetSensor1V8Active(SYSCON__POWERCON_SOC_CTRL);
            break;
        }
        case kPOWER_RegulatorLdoVdda:
        {
            pmu_ldo_vdda1v8_config_t *cfg = config;
            PMU_GetLdoVdda1V8OutputConfig(SYSCON__PMU, cfg);
            cfg->mode         = pmuHp ? kPMU_LdoVdda1V8HP :
                                        (pmu_ldo_vdda1v8_mode_t)POWERCON_GetLdoVdda1V8ModeActive(SYSCON__POWERCON_SOC_CTRL);
            cfg->sensorEnable = POWERCON_GetSensorVddaActive(SYSCON__POWERCON_SOC_CTRL);
            break;
        }
        case kPOWER_RegulatorLdoa:
        case kPOWER_RegulatorLdoq:
        {
            power_cgu_ldo_config_t *cfg = config;
            uint32_t reg                = SYSCON__CGUANA->CGUA_CTRL_REG;
            uint32_t mask;
            if (id == kPOWER_RegulatorLdoa)
            {
                cfg->voltSel = s_cguLdoVoltagesMv[(reg & CGUANA_CGUA_CTRL_REG_CGUA_LDOA0P8V_VOUT_SEL_MASK) >>
                                                  CGUANA_CGUA_CTRL_REG_CGUA_LDOA0P8V_VOUT_SEL_SHIFT];
                mask         = CLOCK_CGUANA_FSM_LDOA;
            }
            else
            {
                cfg->voltSel = s_cguLdoVoltagesMv[(reg & CGUANA_CGUA_CTRL_REG_CGUA_LDOQ0P8V_VOUT_SEL_MASK) >>
                                                  CGUANA_CGUA_CTRL_REG_CGUA_LDOQ0P8V_VOUT_SEL_SHIFT];
                mask         = CLOCK_CGUANA_FSM_LDOQ;
            }
            cfg->enabled = ((POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL) & mask) != 0U) ? true : false;
            break;
        }
        default:
            return kStatus_InvalidArgument;
    }
    return kStatus_Success;
}

/*!
 * brief Apply one caller-validated output config while caller ownership is held.
 */
status_t POWER_SetRunSingleRegulatorConfig(power_regulator_t id, const void *config)
{
    assert(config != NULL);

    if (id >= kPOWER_RegulatorLdoa)
    {
        return POWER_SetRunCguLdoConfig(id, config);
    }
    else
    {
        power_run_regulators_config_t pmuConfig = {0};
        switch (id)
        {
            case kPOWER_RegulatorDcdc:
                pmuConfig.dcdc = config;
                break;
            case kPOWER_RegulatorLdo0V8:
                pmuConfig.ldo0V8 = config;
                break;
            case kPOWER_RegulatorLdo1V8:
                pmuConfig.ldo1V8 = config;
                break;
            default:
                pmuConfig.ldoVdda = config;
                break;
        }
        return POWER_SetRunPmuRegulatorsConfig(&pmuConfig);
    }
}

/*!
 * brief Apply the caller-validated regulator batch using Blocking ownership.
 */
void POWER_SetRunRegulatorsConfig(const power_run_regulators_config_t *config)
{
    status_t status = POWER_SetRunRegulatorsConfigInternal(config, true);
    assert(status == kStatus_Success);
    (void)status;
}

/*!
 * brief Try once for batch ownership, then apply the supplied configurations.
 */
status_t POWER_SetRunRegulatorsConfigNonBlocking(const power_run_regulators_config_t *config)
{
    return POWER_SetRunRegulatorsConfigInternal(config, false);
}

/*!
 * brief Start a Run clock source and its LDO under one Blocking ownership interval.
 *
 * CLOCK owns oscillator/PLL analog setup; Power owns the shared supply and
 * source requests. Complete both inside one lock pair. Run releases ownership
 * before its CLOCK callback reaches this Blocking entry.
 */
void POWER_EnableRunClockSource(power_clock_source_t src)
{
    uint32_t ldo;
    uint32_t mask;
    uint32_t ready;
    uint32_t requested;

    status_t status = POWER_LockRunRegulatorCtrl(true);
    if (status != kStatus_Success)
    {
        assert(false);
        return;
    }
    /* Step 1: request the supply without interpreting or changing its voltage/boost. */
    ldo = (src == kPOWER_ClockSource_SXOSC) ? CLOCK_CGUANA_FSM_LDOQ : CLOCK_CGUANA_FSM_LDOA;
    if (((POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL) & ldo) == 0U) ||
        ((SYSCON__CGUANA->CGUAD_CTRL_STS & ldo) == 0U))
    {
        if (!POWERCON_GetHqrefActive(SYSCON__POWERCON_SOC_CTRL))
        {
            status = POWERCON_UpdateHqrefActive(SYSCON__POWERCON_SOC_CTRL, true);
        }
        if (status == kStatus_Success)
        {
            status = POWER_EnableRunCguLdoRequest(ldo);
        }
    }

    /* FRO12M_WAKE has a request bit but no independent ready indication. */
    if (status == kStatus_Success)
    {
        mask             = 1UL << (uint32_t)src;
        uint32_t sources = POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL);
        if ((sources & mask) == 0U)
        {
            status = POWERCON_UpdateCsrccfgActive(SYSCON__POWERCON_SOC_CTRL, sources | mask);
        }
        if (status == kStatus_Success)
        {
            ready     = mask & CGUANA_CGUAD_CTRL_STS_CGUAD_FSM_RDY_MASK;
            requested = CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_ON_REQ(mask);
            if (((ready != 0U) && ((SYSCON__CGUANA->CGUAD_CTRL_STS & ready) != ready)) ||
                ((ready == 0U) && ((SYSCON__CGUANA->CGUAD_CTRL_REG & requested) == 0U)))
            {
                POWER_StartCguFsm(mask, true);
            }
        }
    }
    POWER_UnlockRunRegulatorCtrl();
    assert(status == kStatus_Success);
}

/*!
 * brief Stop a Run source while retaining its LDO request, using Blocking ownership.
 */
void POWER_DisableRunClockSource(power_clock_source_t src)
{
    uint32_t mask;
    uint32_t ready;

    /* Releasing a clock source never releases its LDO. The supply owner must
     * request LDO disable explicitly after the last source consumer stops.
     */
    status_t status = POWER_LockRunRegulatorCtrl(true);
    if (status != kStatus_Success)
    {
        assert(false);
        return;
    }
    mask             = 1UL << (uint32_t)src;
    uint32_t sources = POWERCON_GetCsrccfgActive(SYSCON__POWERCON_SOC_CTRL);
    if ((sources & mask) != 0U)
    {
        status = POWERCON_UpdateCsrccfgActive(SYSCON__POWERCON_SOC_CTRL, sources & ~mask);
    }
    if (status == kStatus_Success)
    {
        if ((SYSCON__CGUANA->CGUAD_CTRL_REG & CGUANA_CGUAD_CTRL_REG_CGUAD_FSM_SW_OFF_REQ(mask)) == 0U)
        {
            POWER_StartCguFsm(mask, false);
        }
        ready = mask & CGUANA_CGUAD_CTRL_STS_CGUAD_FSM_RDY_MASK;
        while ((SYSCON__CGUANA->CGUAD_CTRL_STS & ready) != 0U)
        {
        }
    }
    POWER_UnlockRunRegulatorCtrl();
    assert(status == kStatus_Success);
}

/*!
 * brief Assert or deassert the PMIC standby request while the chip is in Run mode.
 */
void POWER_EnableRunPmicStandbyRequest(bool enable)
{
    /* Assert or deassert the PMIC standby request in the active PMIC config register. */
    POWERCON_SetPmiccfgActive(SYSCON__POWERCON_SOC_CTRL, enable ? 1U : 0U);
}

/*!
 * brief Get the current active run mode (classified from the CPU core clock frequency).
 */
power_run_mode_t POWER_GetCurrentRunMode(void)
{
    uint32_t coreFreq = CLOCK_GetRootClockFreq(kCLOCK_Root_CMPT_cpu_clk);
    power_run_mode_t mode;

    if (coreFreq >= POWER_RUNMODE_HP_FREQ_THRESHOLD_HZ)
    {
        mode = kPOWER_RunModeHp;
    }
    else if (coreFreq >= POWER_RUNMODE_NP_FREQ_THRESHOLD_HZ)
    {
        mode = kPOWER_RunModeNormal;
    }
    else
    {
        mode = kPOWER_RunModeLl;
    }

    return mode;
}

/*!
 * brief Switch to HP Run with a caller-selected DCDC voltage; previously 900 mV.
 */
void POWER_EnterHpRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb)
{
    POWER_EnterRunMode(kPOWER_RunModeHp, dcdcVoltageMv, clockCb);
}

/*!
 * brief Switch to Normal Run with a caller-selected DCDC voltage; previously 800 mV.
 */
void POWER_EnterNormalRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb)
{
    POWER_EnterRunMode(kPOWER_RunModeNormal, dcdcVoltageMv, clockCb);
}

/*!
 * brief Switch to Low Leakage Run with a caller-selected DCDC voltage; previously 800 mV.
 */
void POWER_EnterLlRun(uint32_t dcdcVoltageMv, power_clock_cb_t clockCb)
{
    POWER_EnterRunMode(kPOWER_RunModeLl, dcdcVoltageMv, clockCb);
}

/*!
 * brief Unified run-mode entry point.
 */
void POWER_EnterRunMode(power_run_mode_t runMode, uint32_t dcdcVoltageMv, power_clock_cb_t clockCb)
{
    status_t status = POWER_EnterRunModeInternal(runMode, dcdcVoltageMv, clockCb, true);
    assert(status == kStatus_Success);
    (void)status;
}

/*!
 * brief Enter a Run mode using one ownership attempt per complete power step.
 */
status_t POWER_EnterRunModeNonBlocking(power_run_mode_t runMode, uint32_t dcdcVoltageMv, power_clock_cb_t clockCb)
{
    return POWER_EnterRunModeInternal(runMode, dcdcVoltageMv, clockCb, false);
}

/*!
 * brief Set the CSSI/ELS LP handshake bypass flag.
 */
void POWER_SetCssiLpHandshakeBypass(bool bypass)
{
    s_cssiBypass = bypass;
}

/*!
 * brief Enters Sleep mode and returns on wakeup.
 */
status_t POWER_EnterSleep(const power_sleep_config_t *config)
{
    if (config == NULL)
    {
        return kStatus_InvalidArgument;
    }

    /* 0. CSSI/ELS LP handshake - abort if CSSI denies LP entry. */
    if (!POWER_RequestCssiLpEntry())
    {
        return kStatus_Fail;
    }

    /* 1. Explicitly set every fsl_power-managed MEMCON block to Active for state hygiene.
     *
     *    Sleep does not physically transition the memories (SSC P-Channel is not triggered
     *    and the supply rails are unchanged), but MEMCON MEM_SLPCFG retains the value the
     *    previous Deep-Sleep / Power-Down entry wrote. Leaving those bits as Retention or
     *    PowerDown while resuming active operation makes the register state inconsistent
     *    with the physical memory state - a debugging trap. Writing Active here clears any
     *    stale entry-mode value from a previous cycle. */
    const power_memory_t allMems[] = POWER_ALL_MEMORY_SLICES;
    POWER_SetMemSlicesSleepMode(allMems, ARRAY_SIZE(allMems), kMEMCON_PowerModeActive);

    /* 2. Ensure all SW-controllable domains use HW trigger (CMC drives standby sequence). */
    POWER_ForceAllDomainsToHwTrigger();

    /* 3. Configure PDCON sleep events for each domain (PDSLPCFG standby registers). */
    POWER_ConfigureAllDomainSleepEvents(config->setCpuDomainEvent, config->setNpuDomainEvent,
                                        config->setCommDomainEvent, config->setMediaDomainEvent,
                                        kPDCON_EventNoneOrActive);

    /* 4. Build PMUCFG_STBY via helper. */
    uint32_t pmucfgStby = POWER_BuildPmucfgStbyWord(
        config->setPmuMode, config->setDcdcMode, config->setCoreLevel, config->setLdo0V8Mode, config->setLdo1V8Mode,
        config->setLdoVdda1V8Mode, config->enableHqref, config->enableSensors);

    powercon_soc_standby_config_t socCfg;
    socCfg.rcgcfgStby  = POWER_BUILD_RCGCFG_STBY(config);
    socCfg.csrccfgStby = POWER_BUILD_CSRCCFG_STBY(config);
    socCfg.pmucfgStby  = pmucfgStby;
    socCfg.pmiccfgStby = 0U;
    POWERCON_SetSocStandbyConfig(SYSCON__POWERCON_SOC_CTRL, &socCfg);

    /* Sleep = CMC0-only internal standby flow, SSC not triggered:
     *  - XMC_STBY_MASK = 0x6: enable CMC0's flow, keep CMC1/CMC2 flows disabled.
     *  - CMC0 TRIGGER_SS = 0: CMC0's standby entry must not trigger the SSC. */
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x6U);
    POWERCON_DisableSystemSleepTrigger(SYSCON__POWERCON_CMC0_CTRL);

    /* 5. Apply accumulated wakeup sources. */
    POWER_ApplyWakeupSources();
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL |= (POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);

    /* 6. Clear PDCON sleep event flags before arming WFI so stale flags cannot
     *    persist into the next LP entry, then arm and execute WFI. */
    POWER_ClearPdsef();
    //    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL &= ~(POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);
    POWER_ExecuteWfi();

    /* Restore the active-mode baseline so a later bare WFI stays a bare WFI. */
    POWER_RestoreActiveXmcMask();

    return kStatus_Success;
}

static status_t POWER_RunDeepSleepSequence(const power_deep_sleep_config_t *config)
{
    /* 1. Configure MEMCON SLPCFG.
     *
     *    Every fsl_power-managed memcon block is driven from `config`. Two blocks
     *    have hardware retention paths that make Active a valid choice in DS:
     *      - S0 B0 (WakeSram): WAKE_SS is always-on across Sleep/DS/PD, so Active
     *        is safe (and is the recommended default).
     *      - S2 B0 (OCRAM0 M0/1): first-class always-retained slot; Retention is
     *        the recommended default. Callers may set PowerDown, but this block
     *        holds the first 64 KB of OCRAM0 (commonly stack/heap) - the driver
     *        does not police the value.
     *    S2 B1-B7 and the other rows come from per-field config. */
    POWER_SetMemBlockSleepMode(kPOWER_Mem_WakeSram, config->setWakeSramMode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram01, config->setComputeSram01Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram23, config->setOcram0M23Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram4, config->setOcram0M4Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram5, config->setOcram0M5Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram6, config->setOcram1M0Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram7, config->setOcram1M1Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram8, config->setOcram2M0Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram9, config->setOcram2M1Mode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_LlcCacheBuffer, config->setLlcCacheMode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_Audio8Kb, config->setAudio8KbMode);
    /* Multi-block groups: one mode across every block in the group. */
    const power_memory_t cpuMems[]   = POWER_CPU_TCM_SLICES;
    const power_memory_t npuMems[]   = POWER_NPU_TCM_SLICES;
    const power_memory_t commMems[]  = POWER_COMM_TCM_SLICES;
    const power_memory_t mediaMems[] = POWER_MEDIA_TCM_SLICES;
    POWER_SetMemSlicesSleepMode(cpuMems, ARRAY_SIZE(cpuMems), config->setM85TcmMode);
    POWER_SetMemSlicesSleepMode(npuMems, ARRAY_SIZE(npuMems), config->setNpuTcmMode);
    POWER_SetMemSlicesSleepMode(commMems, ARRAY_SIZE(commMems), config->setCommTcmMode);
    POWER_SetMemSlicesSleepMode(mediaMems, ARRAY_SIZE(mediaMems), config->setMediaTcmMode);

    /* 2. Ensure HW trigger for all domains (CMC drives standby sequence). */
    POWER_ForceAllDomainsToHwTrigger();

    /* 3. Configure PDCON sleep events (PDSLPCFG standby registers only;
     *    PDRUNCFG active registers are NOT modified here). */
    POWER_ConfigureAllDomainSleepEvents(config->setCpuDomainEvent, config->setNpuDomainEvent,
                                        config->setCommDomainEvent, config->setMediaDomainEvent,
                                        kPDCON_EventNoneOrActive);

    /* 4. Build PMUCFG_STBY via helper. */
    uint32_t pmucfgStby = POWER_BuildPmucfgStbyWord(
        config->setPmuMode, config->setDcdcMode, config->setCoreLevel, config->setLdo0V8Mode, config->setLdo1V8Mode,
        config->setLdoVdda1V8Mode, config->enableHqref, config->enableSensors);

    /* 5. Configure SoC standby for Deep Sleep. */
    powercon_soc_standby_config_t socCfg;
    socCfg.rcgcfgStby  = POWER_BUILD_RCGCFG_STBY(config) | POWER_RCGCFG_STBY_DEEPSLEEP_REQUIRED;
    socCfg.csrccfgStby = POWER_BUILD_CSRCCFG_STBY(config);
    socCfg.pmucfgStby  = pmucfgStby;
    socCfg.pmiccfgStby = 0U;
    if ((s_extRegHooks != NULL) && (s_extRegHooks->setStandbyTarget != NULL))
    {
        /* Board hook selects the external regulator's STANDBY profile via I2C
         * and reports the PMICCFG_STBY.PMIC_MODE code fsl_power forwards to hardware below. */
        if (s_extRegHooks->setStandbyTarget(kPOWER_DeepSleep, &socCfg.pmiccfgStby) != kStatus_Success)
        {
            return kStatus_Fail;
        }
    }
    POWERCON_SetSocStandbyConfig(SYSCON__POWERCON_SOC_CTRL, &socCfg);
    /* Deep Sleep: enable all CMC internal standby flows (XMC_STBY_MASK = 0) and
     * have every CMC trigger the SSC (explicit; also repairs the CMC0 TRIGGER_SS
     * clear left by a previous POWER_EnterSleep). */
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x00U);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC0_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC1_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC2_CTRL);

    /* 6. Apply accumulated wakeup sources. */
    POWER_ApplyWakeupSources();
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL |= (POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);

    /* 6b. If PD_MEDIA will be powered off in standby, isolate and power off the MIPI PHY
     *     supply before WFI so it is never powered while the domain is unpowered. */
    bool restoreMediaMipiPhy = (config->setMediaDomainEvent == kPDCON_EventPowerOff);
    if (restoreMediaMipiPhy)
    {
        POWER_MediaMipiPhyPowerOff();
    }

    /* 7. Execute WFI. WFI is the hardware-triggered low-power entry request. */
    POWER_ExecuteWfi();

    /* 8. On return: hardware has already applied PDRUNCFG (PDCON active registers)
     *    and MEMCON RUNCFG.
     *    PLL clock outputs: hardware only re-enables the DIV4 output of MAINPLL
     *    and SYSPLL on wakeup.  All other outputs (DIV5/8/10/20, PFD0/1/2) remain
     *    gated.  The caller must re-enable any required non-DIV4 PLL outputs after
     *    this function returns.  COREPLL frequency is preserved without a reset;
     *    if the CPU was running from COREPLL before entry no clock restoration
     *    is needed for the core. */
    /* Restore the active-mode baseline so a later bare WFI stays a bare WFI. */
    POWER_RestoreActiveXmcMask();

    /* 8b. Deep Sleep wake resumes in place (no reset) and hardware restores PD_MEDIA,
     *     so restore the MIPI PHY supply if it was powered off on entry. */
    if (restoreMediaMipiPhy)
    {
        POWER_MediaMipiPhyPowerOn();
    }

    return kStatus_Success;
}

status_t POWER_EnterDeepSleep(const power_deep_sleep_config_t *config)
{
    if (config == NULL)
    {
        return kStatus_InvalidArgument;
    }

    if (!POWER_BodyBiasReady() || !POWER_RequestCssiLpEntry())
    {
        return kStatus_Fail;
    }

    /* The current bias can differ from the boot setting. */
    pmu_body_bias_mode_t runBias = (pmu_body_bias_mode_t)((SYSCON__PMU->PMU_BODYBIAS_CONFIG_REG &
                                                           PMU_PMU_BODYBIAS_CONFIG_REG_PMU_BB_MODE_SEL_MASK) >>
                                                          PMU_PMU_BODYBIAS_CONFIG_REG_PMU_BB_MODE_SEL_SHIFT);
    uint32_t tcmForceAlive =
        POWERCON_GetColdGPR(SYSCON__POWERCON_SOC_CTRL, 0U) & POWER_GPR_COLD0_MAIN_TCM_FORCE_ALIVE_MASK;

    status_t status = POWER_PrepareStandby();
    if (status == kStatus_Success)
    {
        status = POWER_RunDeepSleepSequence(config);
    }

    /* Restore only the TCM bit. The PMIC hook or a wake event may have changed other bits. */
    uint32_t gpr = POWERCON_GetColdGPR(SYSCON__POWERCON_SOC_CTRL, 0U);
    gpr          = (gpr & ~POWER_GPR_COLD0_MAIN_TCM_FORCE_ALIVE_MASK) | tcmForceAlive;
    POWERCON_SetColdGPR(SYSCON__POWERCON_SOC_CTRL, 0U, gpr);

    /* A timeout can leave the ZBB command in flight. Do not start a second update. */
    if (((status == kStatus_Timeout) && !PMU_CheckBodyBiasUpdateDone(SYSCON__PMU) &&
         !PMU_CheckBodyBiasUpdateError(SYSCON__PMU)) ||
        !POWER_BodyBiasReady())
    {
        return kStatus_Timeout;
    }

    status_t restoreStatus = PMU_ApplyBodyBiasModeBlocking(SYSCON__PMU, runBias);
    return (restoreStatus == kStatus_Success) ? status : restoreStatus;
}

/*!
 * brief Enters Power Down mode.  Does not return; wakeup triggers PoR.
 */
status_t POWER_EnterPowerDown(const power_down_config_t *config)
{
    assert(config != NULL);

    if (!POWER_RequestCssiLpEntry() || (POWER_PrepareStandby() != kStatus_Success))
    {
        return kStatus_Fail;
    }

    /* 1. Configure MEMCON for Power Down.
     *
     *    In Power Down the DCDC that supplies VDD_CORE is off. Only two blocks
     *    have retention supplies that survive PD, both driven from `config`:
     *      - S0 B0 (WakeSram):    WAKE_SS is always-on so contents survive
     *                             regardless of the SLPCFG bit; caller selects
     *                             Retention or PowerDown (Active is not offered
     *                             as a valid caller choice - see the field
     *                             docstring in power_down_config_t).
     *      - S2 B0 (OCRAM0 M0/1): hardware retention supply routes the array to
     *                             an always-on rail when MEM_SLPCFG=Retention.
     *                             Select Retention to preserve contents across
     *                             the PoR wakeup boot; PowerDown to drop them.
     *    Every other memcon block loses its supply regardless of SLPCFG value,
     *    so those writes would be no-ops - not issued. */
    POWER_SetMemBlockSleepMode(kPOWER_Mem_WakeSram, config->setWakeSramMode);
    POWER_SetMemBlockSleepMode(kPOWER_Mem_ComputeSram01, config->setComputeSram01Mode);

    /* 2. Ensure HW trigger; configure all domains to power-off in standby. */
    POWER_ForceAllDomainsToHwTrigger();
    POWER_ConfigureAllDomainSleepEvents(kPDCON_EventPowerOff, kPDCON_EventPowerOff, kPDCON_EventPowerOff,
                                        kPDCON_EventPowerOff, kPDCON_EventPowerOff);

    /* 3. Configure SoC standby: retain the clocks required by the Power Down reset flow.
     * MAIN domain is powered off directly in Power Down, and CGU is inside MAIN domain,
     * so the driver does not need to micro-manage individual CGU clock-source state here.
     * Keeping all clock sources marked enabled reduces handshake latency during the reset,
     * OTP trim-load, and CGU restore sequence after wakeup. */
    powercon_soc_standby_config_t socCfg;
    socCfg.rcgcfgStby  = POWER_RCGCFG_STBY_POWERDOWN_REQUIRED;
    socCfg.csrccfgStby = POWER_CSRCCFG_STBY_ALL_ON;
    socCfg.pmucfgStby  = POWER_PMU_STATE_PD_WORD;
    socCfg.pmiccfgStby = 0U;
    if ((s_extRegHooks != NULL) && (s_extRegHooks->setStandbyTarget != NULL))
    {
        /* Board hook selects the external regulator's STANDBY profile via I2C
         * (the same profile Deep Sleep selects — Power Down is distinguished from Deep Sleep by
         * the board's I2C enableMode rewrite inside the hook, not by the profile) and
         * reports the PMICCFG_STBY.PMIC_MODE code fsl_power forwards to hardware below. */
        if (s_extRegHooks->setStandbyTarget(kPOWER_PowerDown, &socCfg.pmiccfgStby) != kStatus_Success)
        {
            return kStatus_Fail;
        }
    }
    POWERCON_SetSocStandbyConfig(SYSCON__POWERCON_SOC_CTRL, &socCfg);

    /* Power Down: enable all CMC internal standby flows (XMC_STBY_MASK = 0) and
     * have every CMC trigger the SSC (explicit; also repairs the CMC0 TRIGGER_SS
     * clear left by a previous POWER_EnterSleep). No restore - wakeup is PoR. */
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x00U);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC0_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC1_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC2_CTRL);

    /* 4. Apply wakeup sources: CMC0 IRQ, CMC1 MAIN DMA, CMC2 WAKE DMA. */
    POWER_ApplyWakeupSources();
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL |= (POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);

    /* 4b. PD_MEDIA is powered off in Power Down: isolate and power off the MIPI PHY supply
     *     before WFI. No restore here - wakeup triggers PoR; the post-reset app re-runs the
     *     power-on sequence. */
    POWER_MediaMipiPhyPowerOff();

    /* 5. Execute WFI - wakeup triggers PoR; no return. */
    POWER_ExecuteWfi();

    while (true) /* Safety net - should never reach here. */
    {
    }
}

/*!
 * brief Enters Deep Power Down mode.
 */
status_t POWER_EnterDeepPowerDown(const power_deep_power_down_config_t *config)
{
    assert(config != NULL);

    if (!POWER_RequestCssiLpEntry() || (POWER_PrepareStandby() != kStatus_Success))
    {
        return kStatus_Fail;
    }

    /* 1. MEMCON: Deep Power Down removes VDD_PMU and every memcon-controlled memory
     *    array loses its supply, so MEM_SLPCFG bits have no effect on retention.
     *    No memcon writes are issued here - same reasoning as POWER_EnterPowerDown.
     *    VBAT SRAM lives in the always-on VBAT domain (not MEMCON) and follows
     *    retainVbatSram: DPD1 leaves it powered by VBAT; DPD2 shuts it down (ACT
     *    -> INT -> SD) before the PMIC removes VDD_PMU. */
    if (config->retainVbatSram == false)
    {
        POWER_ShutdownVbatSram();
    }

    /* 2. Ensure HW trigger; configure all domains to power-off in standby. */
    POWER_ForceAllDomainsToHwTrigger();
    POWER_ConfigureAllDomainSleepEvents(kPDCON_EventPowerOff, kPDCON_EventPowerOff, kPDCON_EventPowerOff,
                                        kPDCON_EventPowerOff, kPDCON_EventPowerOff);

    /* 3. Configure SoC standby: all off, PMU to BB mode. */
    power_pmu_state_t dpd_pmucfg = {0};
    dpd_pmucfg.dcdcOffPmuRet     = 1U;                /* DCDC off */
    dpd_pmucfg.pmuMode           = POWER_PMU_MODE_BB; /* BB */

    powercon_soc_standby_config_t socCfg;
    socCfg.rcgcfgStby = 0x00U; /* All root clocks gated in DPD (RCGCFG_STBY active-high: 0=gated) */
    /* CSRCCFG_STBY controls main clock sources only (FRO192M, PLLs, SXOSC etc.).
     * XOSC_32K and FRO_32K are VBAT_AON-domain clocks - they remain alive in DPD
     * regardless of CSRCCFG_STBY. Main clock sources are turned off in DPD. */
    socCfg.csrccfgStby = POWER_CSRCCFG_STBY_ALL_OFF;
    socCfg.pmucfgStby  = dpd_pmucfg.word;
    socCfg.pmiccfgStby = 0U;
    if ((s_extRegHooks != NULL) && (s_extRegHooks->setStandbyTarget != NULL))
    {
        /* Board hook selects the external regulator's DPSTANDBY profile via I2C
         * - the one profile distinct from Deep Sleep/Power Down's STANDBY - and reports the
         * PMICCFG_STBY.PMIC_MODE code fsl_power forwards to hardware below. This call did not
         * exist before this change; POWER_EnterDeepPowerDown() had no external-regulator-related code, and
         * `socCfg.pmiccfgStby` was left uninitialized (a pre-existing bug, now fixed). */
        if (s_extRegHooks->setStandbyTarget(kPOWER_DeepPowerDown, &socCfg.pmiccfgStby) != kStatus_Success)
        {
            return kStatus_Fail;
        }
    }

    POWERCON_SetSocStandbyConfig(SYSCON__POWERCON_SOC_CTRL, &socCfg);

    /* 4. Apply wakeup sources (must be called even in DPD for IRQ masks). */
    POWER_ApplyWakeupSources();
    SYSCON__POWERCON_CMC0_CTRL->CMC_CTRL |= (POWERCON_CMC_CTRL_CMC_CTRL_SLEEP_HOLD_EN_MASK);

    /* 4b. PD_MEDIA is powered off in Deep Power Down: isolate and power off the MIPI PHY
     *     supply before WFI. No restore - wakeup triggers PoR. */
    POWER_MediaMipiPhyPowerOff();

    /* 5. Deep Power Down: enable all CMC internal standby flows (XMC_STBY_MASK = 0)
     *    and have every CMC trigger the SSC (explicit; also repairs the CMC0
     *    TRIGGER_SS clear left by a previous POWER_EnterSleep). No restore -
     *    wakeup is PoR. Then execute WFI. */
    POWERCON_SetXmcStandbyMask(SYSCON__POWERCON_GLOBAL, 0x00U);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC0_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC1_CTRL);
    POWERCON_EnableSystemSleepTrigger(SYSCON__POWERCON_CMC2_CTRL);
    POWER_ExecuteWfi();

    while (true) /* Should not reach here. */
    {
    }
}

/*!
 * brief Unified low-power entry: dispatches to POWER_EnterSleep/DeepSleep/PowerDown/DeepPowerDown.
 */
status_t POWER_EnterLowPowerMode(power_low_power_mode_t lowPowerMode, const void *lpModeConfig)
{
    if (lpModeConfig == NULL)
    {
        return kStatus_InvalidArgument;
    }

    switch (lowPowerMode)
    {
        case kPOWER_Sleep:
            return POWER_EnterSleep((const power_sleep_config_t *)lpModeConfig);
        case kPOWER_DeepSleep:
            return POWER_EnterDeepSleep((const power_deep_sleep_config_t *)lpModeConfig);
        case kPOWER_PowerDown:
            return POWER_EnterPowerDown((const power_down_config_t *)lpModeConfig);                /* does not return */
        case kPOWER_DeepPowerDown:
            return POWER_EnterDeepPowerDown((const power_deep_power_down_config_t *)lpModeConfig); /* does not return */
        default:
            return kStatus_InvalidArgument;
    }
}

/*!
 * brief Set the low-power mode for a memory region.
 *
 * param mem  Target memory region.
 * param mode  Low-power mode to set.
 *
 * retval kStatus_Success         Operation completed successfully.
 * retval kStatus_InvalidArgument Invalid memory region or power mode.
 */
status_t POWER_SetMemoryLowPowerMode(power_memory_t mem, memcon_power_mode_t mode)
{
    POWER_SetMemBlockSleepMode(mem, mode);

    return kStatus_Success;
}
