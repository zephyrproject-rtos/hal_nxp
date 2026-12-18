/*
 * Copyright 2024-2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_pmu.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* PMU_BODYBIAS_CONFIG_REG field positions */
#define BB_MODE_SHIFT       (0U)
#define BB_MODE_MASK        (0x7U)
#define BB_PWELL_CLK_SHIFT  (4U)
#define BB_RAMP_CLK_SHIFT   (6U)
#define BB_ADVC_EN_POS      (15U)
#define BB_NWELL_VOL_SHIFT  (16U)
#define BB_NWELL_VOL_MASK   (0x7F0000U)
#define BB_PWELL_VOL_SHIFT  (24U)
#define BB_PWELL_VOL_MASK   (0x7F000000U)

/* PMU_BODYBIAS_COMMAND_REG commands */
#define BB_CMD_UPDATE       (1U)

/* PMU_BODYBIAS_STATUS_STS field positions used to verify WBIAS settled. */
#define BB_STATUS_NWELL_OK_MASK      (1UL << 0U)
#define BB_STATUS_PWELL_OK_MASK      (1UL << 1U)
#define BB_STATUS_SAFE_STATE_MASK    (1UL << 2U)
#define BB_STATUS_NWELL_STATE_SHIFT  (16U)
#define BB_STATUS_PWELL_STATE_SHIFT  (24U)
#define BB_STATUS_VSTATE_MASK        (0x7FU)

/* PMU_TEMP_SENSOR field positions */
#define TEMP_HT_THRE_SHIFT  (0U)
#define TEMP_LT_THRE_SHIFT  (2U)
#define TEMP_TRIM_EN_POS    (4U)

/*******************************************************************************
 * Code
 ******************************************************************************/

static bool PMU_IsBodyBiasStable(PMU_Type *base, const pmu_body_bias_config_t *config)
{
    uint32_t sts = base->PMU_BODYBIAS_STATUS_STS;
    bool stable = ((sts & BB_STATUS_SAFE_STATE_MASK) != 0UL);

    if (config->mode == kPMU_BodyBiasFBBFull)
    {
        uint32_t nwellState = (sts >> BB_STATUS_NWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;
        uint32_t pwellState = (sts >> BB_STATUS_PWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;

        stable = stable && ((sts & BB_STATUS_NWELL_OK_MASK) != 0UL) &&
                 ((sts & BB_STATUS_PWELL_OK_MASK) != 0UL) &&
                 (nwellState == config->nwellVolSel) && (pwellState == config->pwellVolSel);
    }
    else if (config->mode == kPMU_BodyBiasFBBPWell)
    {
        uint32_t pwellState = (sts >> BB_STATUS_PWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;

        stable = stable && ((sts & BB_STATUS_PWELL_OK_MASK) != 0UL) &&
                 (pwellState == config->pwellVolSel);
    }
    else if (config->mode == kPMU_BodyBiasFBBNWell)
    {
        uint32_t nwellState = (sts >> BB_STATUS_NWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;

        stable = stable && ((sts & BB_STATUS_NWELL_OK_MASK) != 0UL) &&
                 (nwellState == config->nwellVolSel);
    }
    else if (config->mode == kPMU_BodyBiasZBB)
    {
        uint32_t nwellState = (sts >> BB_STATUS_NWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;
        uint32_t pwellState = (sts >> BB_STATUS_PWELL_STATE_SHIFT) & BB_STATUS_VSTATE_MASK;

        stable = stable && (nwellState == 0U) && (pwellState == 0U);
    }

    return stable;
}

uint32_t PMU_GetStatus(PMU_Type *base)
{
    return base->PMU_STS;
}

pmu_boot_error_reason_t PMU_GetBootErrorReason(PMU_Type *base)
{
    /* Extract the boot error reason code from the PMU status register. */
    return (pmu_boot_error_reason_t)((base->PMU_STS & PMU_PMU_STS_PMU_BOOT_ERROR_STS_MASK) >>
                                     PMU_PMU_STS_PMU_BOOT_ERROR_STS_SHIFT);
}

/* -------------------------------------------------------------------------- */
/* DCDC                                                                       */
/* -------------------------------------------------------------------------- */

/*!
 * @brief Replace one output's protection routes while preserving other outputs.
 */
static void PMU_SetRegulatorRoutes(PMU_Type *base, uint32_t mask, uint32_t irq, uint32_t warm, uint32_t cold)
{
    base->PMU_DIG_IRQ_EN_REG     = (base->PMU_DIG_IRQ_EN_REG & ~mask) | irq;
    base->PMU_RESETCON_WARM_CTRL = (base->PMU_RESETCON_WARM_CTRL & ~mask) | warm;
    base->PMU_RESETCON_COLD_CTRL = (base->PMU_RESETCON_COLD_CTRL & ~mask) | cold;
}

/*!
 * @brief Program the DCDC analog settings, sensor thresholds and protection routes.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigDcdc(PMU_Type *base, const pmu_dcdc_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG;
    reg &= ~(PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_FINE_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_IPK_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_VTH_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VSENSOR_VOUT_ADJ_EN_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_BYPASS_EN_MASK |
             PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_PD_EN_MASK);
    reg |= PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ(config->voutAdj) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_FINE_ADJ(config->voutFineAdj) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_IPK_ADJ(config->mode) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_VTH_ADJ(config->ovlVthAdj) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VSENSOR_VOUT_ADJ_EN(config->vsensorVoutAdjEn) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_BYPASS_EN(config->bypassEn) |
           PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_PD_EN(config->ovlPdEn);
    base->PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG = reg;

    /* Sensor thresholds in SENSOR_CTRL0_REG bits [3:0]. */
    reg = base->PMU_SENSOR_CTRL0_REG;
    reg &= ~(PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_UPPER_THRES_MASK);
    reg |= PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_LOWER_THRES(config->sensorLowerThres) |
           PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_UPPER_THRES(config->sensorUpperThres);
    base->PMU_SENSOR_CTRL0_REG = reg;

    uint32_t mask = PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_CLK_LOST_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_IRQ_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_OCL_WARN_IRQ_EN_MASK;
    uint32_t irq = (config->irqOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnClkLost ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_CLK_LOST_IRQ_EN_MASK : 0U) |
                   (config->irqOnUvlo ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_IRQ_IRQ_EN_MASK : 0U) |
                   (config->irqOnOclWarn ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_OCL_WARN_IRQ_EN_MASK : 0U);
    uint32_t warm =
        (config->warmResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnClkLost ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_CLK_LOST_IRQ_EN_MASK : 0U) |
        (config->warmResetOnUvlo ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_IRQ_IRQ_EN_MASK : 0U) |
        (config->warmResetOnOclWarn ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_OCL_WARN_IRQ_EN_MASK : 0U);
    uint32_t cold =
        (config->coldResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnClkLost ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_CLK_LOST_IRQ_EN_MASK : 0U) |
        (config->coldResetOnUvlo ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_IRQ_IRQ_EN_MASK : 0U) |
        (config->coldResetOnOclWarn ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_OCL_WARN_IRQ_EN_MASK : 0U);
    PMU_SetRegulatorRoutes(base, mask, irq, warm, cold);
}

void PMU_SetDcdcVoltage(PMU_Type *base, uint8_t voutAdj, bool clearFine)
{
    assert(base != NULL);
    assert(voutAdj <= (PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_MASK >>
                       PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_SHIFT));

    uint32_t mask = PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_MASK;
    if (clearFine)
    {
        mask |= PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_FINE_ADJ_MASK;
    }
    uint32_t reg    = base->PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG;
    uint32_t target = (reg & ~mask) | PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ(voutAdj);
    if (target != reg)
    {
        base->PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG = target;
    }
}

void PMU_GetDcdcOutputConfig(PMU_Type *base, pmu_dcdc_config_t *config)
{
    assert(base != NULL);
    assert(config != NULL);

    uint32_t reg    = base->PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG;
    uint32_t sensor = base->PMU_SENSOR_CTRL0_REG;
    uint32_t irq    = base->PMU_DIG_IRQ_EN_REG;
    uint32_t warm   = base->PMU_RESETCON_WARM_CTRL;
    uint32_t cold   = base->PMU_RESETCON_COLD_CTRL;

    config->voutAdj     = (uint8_t)((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_MASK) >>
                                PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_ADJ_SHIFT);
    config->voutFineAdj = (uint8_t)((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_FINE_ADJ_MASK) >>
                                    PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VOUT_FINE_ADJ_SHIFT);
    config->ovlVthAdj   = (uint8_t)((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_VTH_ADJ_MASK) >>
                                  PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_VTH_ADJ_SHIFT);
    config->vsensorVoutAdjEn =
        ((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_VSENSOR_VOUT_ADJ_EN_MASK) != 0U) ? true : false;
    config->bypassEn =
        ((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_BYPASS_EN_MASK) != 0U) ? true : false;
    config->ovlPdEn =
        ((reg & PMU_PMU_BUCK_VDDCORE_ANACTRL_SETTING_REG_BUCK_VDDCORE_OVL_PD_EN_MASK) != 0U) ? true : false;
    config->sensorUpperThres =
        (pmu_sensor_upper_thres_0v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_UPPER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_UPPER_THRES_SHIFT);
    config->sensorLowerThres =
        (pmu_sensor_lower_thres_0v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_LOWER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD_CORE_LOWER_THRES_SHIFT);
    config->irqOnVmaxError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnVminError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnClkLost =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_CLK_LOST_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnUvlo = ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_IRQ_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnOclWarn =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_BUCK_VDDCORE_OCL_WARN_IRQ_EN_MASK) != 0U) ? true : false;
    config->warmResetOnVmaxError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->warmResetOnVminError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->warmResetOnClkLost =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_BUCK_VDDCORE_CLK_LOST_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                             false;
    config->warmResetOnUvlo =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_BUCK_VDDCORE_IRQ_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true : false;
    config->warmResetOnOclWarn =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_BUCK_VDDCORE_OCL_WARN_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                             false;
    config->coldResetOnVmaxError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDDCORE_VMAX_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->coldResetOnVminError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDDCORE_VMIN_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->coldResetOnClkLost =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_BUCK_VDDCORE_CLK_LOST_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                             false;
    config->coldResetOnUvlo =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_BUCK_VDDCORE_IRQ_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true : false;
    config->coldResetOnOclWarn =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_BUCK_VDDCORE_OCL_WARN_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                             false;
}

/*!
 * @brief Program the PWM part of the DCDC configuration.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigDcdcPwmMode(PMU_Type *base, const pmu_dcdc_pwm_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_BUCK_VDDCORE_CTRL_PWM_REG;
    reg &= ~(PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_LOOPFILTER_RES_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_LOOPFILTER_CAP_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_SAWTOOTH_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_ADJ_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_OVL_PULLUP_DIS_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_INI_COND_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_IPK_OVR_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_PULSESKIP_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_PEAKP_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_SAWTOOTH_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_SET_PWM_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_OCL_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_ZCS_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_DIS_PULSESKIPING_MASK |
             PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_VOUT_STEPS_MASK);
    reg |= PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_LOOPFILTER_RES_ADJ(config->loopFilterResAdj) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_LOOPFILTER_CAP_ADJ(config->loopFilterCapAdj) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_SAWTOOTH_ADJ(config->sawtoothAdj) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_ADJ(config->gmAdj) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_OVL_PULLUP_DIS(config->gmOvlPullupDis) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_GM_INI_COND(config->gmIniCond) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_IPK_OVR(config->ipkOvr) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_PULSESKIP(config->pulseSkip) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_PEAKP(config->maskPeakP) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_SAWTOOTH(config->maskSawtooth) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_SET_PWM(config->setPwm) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_OCL(config->maskOcl) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_MASK_ZCS(config->maskZcs) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_DIS_PULSESKIPING(config->disPulseSkipping) |
           PMU_PMU_BUCK_VDDCORE_CTRL_PWM_REG_BUCK_VDDCORE_VOUT_STEPS(config->voutSteps);
    base->PMU_BUCK_VDDCORE_CTRL_PWM_REG = reg;
}

/* -------------------------------------------------------------------------- */
/* LDOs                                                                       */
/* -------------------------------------------------------------------------- */

void PMU_GetLdoVdd0V8OutputConfig(PMU_Type *base, pmu_ldo_vdd0v8_config_t *config)
{
    assert(base != NULL);
    assert(config != NULL);

    uint32_t reg    = base->PMU_LDO_CTRL_REG;
    uint32_t sensor = base->PMU_SENSOR_CTRL0_REG;
    uint32_t irq    = base->PMU_DIG_IRQ_EN_REG;
    uint32_t warm   = base->PMU_RESETCON_WARM_CTRL;
    uint32_t cold   = base->PMU_RESETCON_COLD_CTRL;

    config->voltSel      = (pmu_ldo_volt_sel_t)((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL_MASK) >>
                                           PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL_SHIFT);
    config->lpVoltSel    = (pmu_ldo_volt_sel_t)((reg & PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL_MASK) >>
                                             PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL_SHIFT);
    config->bypassEn     = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_BYPASS_MASK) != 0U) ? true : false;
    config->limitDisable = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_DISILIM_MASK) != 0U) ? true : false;
    config->sensorUpperThres =
        (pmu_sensor_upper_thres_0v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_UPPER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_UPPER_THRES_SHIFT);
    config->sensorLowerThres =
        (pmu_sensor_lower_thres_0v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_LOWER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_LOWER_THRES_SHIFT);
    config->irqOnVmaxError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnVminError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->warmResetOnVmaxError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->warmResetOnVminError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->coldResetOnVmaxError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->coldResetOnVminError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                               false;
}

void PMU_SetLdoVdd0V8Voltage(PMU_Type *base, pmu_ldo_volt_sel_t voltSel, pmu_ldo_volt_sel_t lpVoltSel)
{
    assert(base != NULL);
    assert((uint32_t)voltSel <= (uint32_t)kPMU_LdoVoltSelNomP20);
    assert((uint32_t)lpVoltSel <= (uint32_t)kPMU_LdoVoltSelNomP20);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    uint32_t target =
        (reg & ~(PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL_MASK | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL_MASK)) |
        PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL(voltSel) | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL(lpVoltSel);
    if (target != reg)
    {
        base->PMU_LDO_CTRL_REG = target;
    }
}

void PMU_GetLdoVdd1V8OutputConfig(PMU_Type *base, pmu_ldo_vdd1v8_config_t *config)
{
    assert(base != NULL);
    assert(config != NULL);

    uint32_t reg    = base->PMU_LDO_CTRL_REG;
    uint32_t sensor = base->PMU_SENSOR_CTRL0_REG;
    uint32_t irq    = base->PMU_DIG_IRQ_EN_REG;
    uint32_t warm   = base->PMU_RESETCON_WARM_CTRL;
    uint32_t cold   = base->PMU_RESETCON_COLD_CTRL;

    config->voltSel      = (pmu_ldo_volt_sel_t)((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL_MASK) >>
                                           PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL_SHIFT);
    config->lpVoltSel    = (pmu_ldo_volt_sel_t)((reg & PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL_MASK) >>
                                             PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL_SHIFT);
    config->bypassEn     = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_BYPASS_MASK) != 0U) ? true : false;
    config->limitDisable = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_DISILIM_MASK) != 0U) ? true : false;
    config->sensorUpperThres =
        (pmu_sensor_upper_thres_1v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_UPPER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_UPPER_THRES_SHIFT);
    config->sensorLowerThres =
        (pmu_sensor_lower_thres_1v8_t)((sensor & PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_LOWER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_LOWER_THRES_SHIFT);
    config->irqOnMonitorOk =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDD1V8_OK_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnVmaxError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnVminError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->warmResetOnMonitorOk =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_MONITOR_VDD1V8_OK_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true : false;
    config->warmResetOnVmaxError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->warmResetOnVminError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->coldResetOnMonitorOk =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_MONITOR_VDD1V8_OK_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true : false;
    config->coldResetOnVmaxError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                               false;
    config->coldResetOnVminError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                               false;
}

void PMU_SetLdoVdd1V8Voltage(PMU_Type *base, pmu_ldo_volt_sel_t voltSel, pmu_ldo_volt_sel_t lpVoltSel)
{
    assert(base != NULL);
    assert((uint32_t)voltSel <= (uint32_t)kPMU_LdoVoltSelNomP20);
    assert((uint32_t)lpVoltSel <= (uint32_t)kPMU_LdoVoltSelNomP20);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    uint32_t target =
        (reg & ~(PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL_MASK | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL_MASK)) |
        PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL(voltSel) | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL(lpVoltSel);
    if (target != reg)
    {
        base->PMU_LDO_CTRL_REG = target;
    }
}

void PMU_GetLdoVdda1V8OutputConfig(PMU_Type *base, pmu_ldo_vdda1v8_config_t *config)
{
    assert(base != NULL);
    assert(config != NULL);

    uint32_t reg    = base->PMU_LDO_CTRL_REG;
    uint32_t sensor = base->PMU_SENSOR_CTRL1_REG;
    uint32_t irq    = base->PMU_DIG_IRQ_EN_REG;
    uint32_t warm   = base->PMU_RESETCON_WARM_CTRL;
    uint32_t cold   = base->PMU_RESETCON_COLD_CTRL;

    config->voltSel      = (pmu_ldo_volt_sel_t)((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL_MASK) >>
                                           PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL_SHIFT);
    config->bypassEn     = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_BYPASS_MASK) != 0U) ? true : false;
    config->limitDisable = ((reg & PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_DISILIM_MASK) != 0U) ? true : false;
    config->sensorUpperThres =
        (pmu_sensor_upper_thres_1v8_t)((sensor & PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_UPPER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_UPPER_THRES_SHIFT);
    config->sensorLowerThres =
        (pmu_sensor_lower_thres_1v8_t)((sensor & PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_LOWER_THRES_MASK) >>
                                       PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_LOWER_THRES_SHIFT);
    config->irqOnVmaxError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->irqOnVminError =
        ((irq & PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_IRQ_EN_MASK) != 0U) ? true : false;
    config->warmResetOnVmaxError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->warmResetOnVminError =
        ((warm & PMU_PMU_RESETCON_WARM_CTRL_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_ASYNC_RESET_WARM_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->coldResetOnVmaxError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                                false;
    config->coldResetOnVminError =
        ((cold & PMU_PMU_RESETCON_COLD_CTRL_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_ASYNC_RESET_COLD_EN_MASK) != 0U) ? true :
                                                                                                                false;
}

void PMU_SetLdoVdda1V8Voltage(PMU_Type *base, pmu_ldo_volt_sel_t voltSel)
{
    assert(base != NULL);
    assert((uint32_t)voltSel <= (uint32_t)kPMU_LdoVoltSelNomP20);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    uint32_t target =
        (reg & ~PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL_MASK) | PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL(voltSel);
    if (target != reg)
    {
        base->PMU_LDO_CTRL_REG = target;
    }
}

/*!
 * @brief Program VDD_0V8 trims, sensor thresholds and protection routes.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigLdoVdd0V8(PMU_Type *base, const pmu_ldo_vdd0v8_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    reg &= ~(PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL_MASK | PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_BYPASS_MASK |
             PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_DISILIM_MASK | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL_MASK);
    reg |= PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_SEL(config->voltSel) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_BYPASS(config->bypassEn) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDD_0V8_DISILIM(config->limitDisable) |
           PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_0V8_SEL(config->lpVoltSel);
    base->PMU_LDO_CTRL_REG = reg;
    reg                    = base->PMU_SENSOR_CTRL0_REG;
    reg &= ~(PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_UPPER_THRES_MASK);
    reg |= PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_LOWER_THRES(config->sensorLowerThres) |
           PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD0V8_UPPER_THRES(config->sensorUpperThres);
    base->PMU_SENSOR_CTRL0_REG = reg;
    uint32_t mask              = PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_IRQ_EN_MASK;
    uint32_t irq = (config->irqOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    uint32_t warm =
        (config->warmResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    uint32_t cold =
        (config->coldResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD0V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    PMU_SetRegulatorRoutes(base, mask, irq, warm, cold);
}

/*!
 * @brief Program VDD_1V8 trims, sensor thresholds and protection routes.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigLdoVdd1V8(PMU_Type *base, const pmu_ldo_vdd1v8_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    reg &= ~(PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL_MASK | PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_BYPASS_MASK |
             PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_DISILIM_MASK | PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL_MASK);
    reg |= PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_SEL(config->voltSel) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_BYPASS(config->bypassEn) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDD_1V8_DISILIM(config->limitDisable) |
           PMU_PMU_LDO_CTRL_REG_PMU_LPVDDREG_1V8_SEL(config->lpVoltSel);
    base->PMU_LDO_CTRL_REG = reg;
    reg                    = base->PMU_SENSOR_CTRL0_REG;
    reg &= ~(PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_UPPER_THRES_MASK);
    reg |= PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_LOWER_THRES(config->sensorLowerThres) |
           PMU_PMU_SENSOR_CTRL0_REG_PMU_SENSOR_VDD1V8_UPPER_THRES(config->sensorUpperThres);
    base->PMU_SENSOR_CTRL0_REG = reg;
    uint32_t mask              = PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDD1V8_OK_IRQ_EN_MASK;
    uint32_t irq = (config->irqOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnMonitorOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDD1V8_OK_IRQ_EN_MASK : 0U);
    uint32_t warm =
        (config->warmResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnMonitorOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDD1V8_OK_IRQ_EN_MASK : 0U);
    uint32_t cold =
        (config->coldResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD1V8_VMAX_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnMonitorOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDD1V8_OK_IRQ_EN_MASK : 0U);
    PMU_SetRegulatorRoutes(base, mask, irq, warm, cold);
}

/*!
 * @brief Program VDDA_1V8 trims, sensor thresholds and protection routes.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigLdoVdda1V8(PMU_Type *base, const pmu_ldo_vdda1v8_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_LDO_CTRL_REG;
    reg &= ~(PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL_MASK | PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_BYPASS_MASK |
             PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_DISILIM_MASK);
    reg |= PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_SEL(config->voltSel) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_BYPASS(config->bypassEn) |
           PMU_PMU_LDO_CTRL_REG_PMU_VDDA_1V8_DISILIM(config->limitDisable);
    base->PMU_LDO_CTRL_REG = reg;
    reg                    = base->PMU_SENSOR_CTRL1_REG;
    reg &= ~(PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_UPPER_THRES_MASK);
    reg |= PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_LOWER_THRES(config->sensorLowerThres) |
           PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDDA1V8_UPPER_THRES(config->sensorUpperThres);
    base->PMU_SENSOR_CTRL1_REG = reg;
    uint32_t mask              = PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_IRQ_EN_MASK;
    uint32_t irq = (config->irqOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
                   (config->irqOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    uint32_t warm =
        (config->warmResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->warmResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    uint32_t cold =
        (config->coldResetOnVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->coldResetOnVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDDA1V8_VMAX_ERROR_IRQ_EN_MASK : 0U);
    PMU_SetRegulatorRoutes(base, mask, irq, warm, cold);
}

/* -------------------------------------------------------------------------- */
/* VDD_PMU Monitor                                                            */
/* -------------------------------------------------------------------------- */

/*!
 * @brief Program the VDD_PMU monitor thresholds and protection routes.
 * @param base PMU register base.
 * @param config Caller-validated configuration; non-NULL.
 */
void PMU_ConfigVddPmu(PMU_Type *base, const pmu_vdd_pmu_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = base->PMU_SENSOR_CTRL1_REG;
    reg &= ~(PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU1V8_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU1V8_UPPER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU3V_LOWER_THRES_MASK |
             PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU3V_UPPER_THRES_MASK);
    reg |= PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU1V8_LOWER_THRES(config->sensor1V8LowerThres) |
           PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU1V8_UPPER_THRES(config->sensor1V8UpperThres) |
           PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU3V_LOWER_THRES(config->sensor3VLowerThres) |
           PMU_PMU_SENSOR_CTRL1_REG_PMU_SENSOR_VDD_PMU3V_UPPER_THRES(config->sensor3VUpperThres);
    base->PMU_SENSOR_CTRL1_REG = reg;
    uint32_t mask              = PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDDPMU_3V_OK_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMAX_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMIN_ERROR_IRQ_EN_MASK |
                    PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMAX_ERROR_IRQ_EN_MASK;
    uint32_t irq =
        (config->irqOnMonitor3VOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDDPMU_3V_OK_IRQ_EN_MASK : 0U) |
        (config->irqOnSensor1V8VminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMIN_ERROR_IRQ_EN_MASK :
                                           0U) |
        (config->irqOnSensor1V8VmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMAX_ERROR_IRQ_EN_MASK :
                                           0U) |
        (config->irqOnSensor3VVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMIN_ERROR_IRQ_EN_MASK : 0U) |
        (config->irqOnSensor3VVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMAX_ERROR_IRQ_EN_MASK : 0U);
    uint32_t warm =
        (config->warmResetOnMonitor3VOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDDPMU_3V_OK_IRQ_EN_MASK : 0U) |
        (config->warmResetOnSensor1V8VminError ?
             PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMIN_ERROR_IRQ_EN_MASK :
             0U) |
        (config->warmResetOnSensor1V8VmaxError ?
             PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMAX_ERROR_IRQ_EN_MASK :
             0U) |
        (config->warmResetOnSensor3VVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMIN_ERROR_IRQ_EN_MASK :
                                                0U) |
        (config->warmResetOnSensor3VVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMAX_ERROR_IRQ_EN_MASK :
                                                0U);
    uint32_t cold =
        (config->coldResetOnMonitor3VOk ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_MONITOR_VDDPMU_3V_OK_IRQ_EN_MASK : 0U) |
        (config->coldResetOnSensor1V8VminError ?
             PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMIN_ERROR_IRQ_EN_MASK :
             0U) |
        (config->coldResetOnSensor1V8VmaxError ?
             PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU1V8_VMAX_ERROR_IRQ_EN_MASK :
             0U) |
        (config->coldResetOnSensor3VVminError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMIN_ERROR_IRQ_EN_MASK :
                                                0U) |
        (config->coldResetOnSensor3VVmaxError ? PMU_PMU_DIG_IRQ_EN_REG_PMU_DIG_SENSE_VDD_PMU3V_VMAX_ERROR_IRQ_EN_MASK :
                                                0U);
    PMU_SetRegulatorRoutes(base, mask, irq, warm, cold);
}

/* -------------------------------------------------------------------------- */
/* Body Bias                                                                  */
/* -------------------------------------------------------------------------- */

void PMU_ConfigBodyBias(PMU_Type *base, const pmu_body_bias_config_t *config)
{
    assert(config != NULL);

    /* Fields this call always owns. NWELL_VOL/PWELL_VOL are added to the mask only when
     * PMU_DRIVER_UPDATE_TRIM_VALUE is enabled; otherwise this is a read-modify-write that
     * never clobbers whatever well-bias trim is already latched into the register (e.g. ROM). */
    uint32_t ownedFieldsMask =
        (BB_MODE_MASK << BB_MODE_SHIFT) | (0x3U << BB_PWELL_CLK_SHIFT) | (0x3U << BB_RAMP_CLK_SHIFT) | (1UL << BB_ADVC_EN_POS);
#if PMU_DRIVER_UPDATE_TRIM_VALUE
    ownedFieldsMask |= BB_NWELL_VOL_MASK | BB_PWELL_VOL_MASK;
#endif /* PMU_DRIVER_UPDATE_TRIM_VALUE */

    uint32_t reg = base->PMU_BODYBIAS_CONFIG_REG & ~ownedFieldsMask;
    reg |= ((uint32_t)config->mode & BB_MODE_MASK) << BB_MODE_SHIFT;
    reg |= ((uint32_t)config->pwellClkSel & 0x3U) << BB_PWELL_CLK_SHIFT;
    reg |= ((uint32_t)config->rampClkSel & 0x3U) << BB_RAMP_CLK_SHIFT;
    if (config->advcEnable) { reg |= (1UL << BB_ADVC_EN_POS); }
#if PMU_DRIVER_UPDATE_TRIM_VALUE
    reg |= ((uint32_t)config->nwellVolSel & 0x7FU) << BB_NWELL_VOL_SHIFT;
    reg |= ((uint32_t)config->pwellVolSel & 0x7FU) << BB_PWELL_VOL_SHIFT;
#endif /* PMU_DRIVER_UPDATE_TRIM_VALUE */
    base->PMU_BODYBIAS_CONFIG_REG = reg;

    /* Interrupt enable register. */
    uint32_t intEn = 0U;
    if (config->irqOnCfgDone)  { intEn |= (1UL << 0U); }
    if (config->irqOnCfgError) { intEn |= (1UL << 1U); }
    base->PMU_BODYBIAS_INTENABLE_REG = intEn;
}

status_t PMU_ApplyBodyBiasModeBlocking(PMU_Type *base, pmu_body_bias_mode_t mode)
{
    assert(base != NULL);

    uint32_t reg = base->PMU_BODYBIAS_CONFIG_REG;
    base->PMU_BODYBIAS_CONFIG_REG =
        (reg & ~PMU_PMU_BODYBIAS_CONFIG_REG_PMU_BB_MODE_SEL_MASK) | PMU_PMU_BODYBIAS_CONFIG_REG_PMU_BB_MODE_SEL(mode);
    return PMU_ApplyBodyBiasBlocking(base);
}

status_t PMU_ApplyBodyBiasBlocking(PMU_Type *base)
{
    uint32_t configReg = base->PMU_BODYBIAS_CONFIG_REG;
    pmu_body_bias_config_t appliedConfig;

    appliedConfig.mode        = (pmu_body_bias_mode_t)((configReg >> BB_MODE_SHIFT) & BB_MODE_MASK);
    appliedConfig.nwellVolSel = (uint8_t)((configReg & BB_NWELL_VOL_MASK) >> BB_NWELL_VOL_SHIFT);
    appliedConfig.pwellVolSel = (uint8_t)((configReg & BB_PWELL_VOL_MASK) >> BB_PWELL_VOL_SHIFT);

    /* Clear previous status. */
    base->PMU_BODYBIAS_INTCLEAR_REG = 0x3U;

    /* Issue update command. */
    base->PMU_BODYBIAS_COMMAND_REG = BB_CMD_UPDATE;

    /* Poll for completion or error. */
#if PMU_BB_UPDATE_TIMEOUT
    uint32_t timeout = PMU_BB_UPDATE_TIMEOUT;
#endif
    while (true)
    {
        uint32_t sts = base->PMU_BODYBIAS_INTSTATUS_STS;
        if ((sts & (1UL << 1U)) != 0UL)
        {
            return kStatus_Fail; /* Error */
        }
        if ((sts & (1UL << 0U)) != 0UL)
        {
            break; /* Done */
        }
#if PMU_BB_UPDATE_TIMEOUT
        if ((--timeout) == 0U)
        {
            return kStatus_Timeout;
        }
#endif
    }

#if PMU_BB_UPDATE_TIMEOUT
    timeout = PMU_BB_UPDATE_TIMEOUT;
#endif
    while (!PMU_IsBodyBiasStable(base, &appliedConfig))
    {
#if PMU_BB_UPDATE_TIMEOUT
        if ((--timeout) == 0U)
        {
            return kStatus_Timeout;
        }
#endif
    }

    return kStatus_Success;
}

void PMU_ApplyBodyBiasNonBlocking(PMU_Type *base)
{
    base->PMU_BODYBIAS_INTCLEAR_REG = 0x3U;
    base->PMU_BODYBIAS_COMMAND_REG  = BB_CMD_UPDATE;
}

void PMU_GetDefaultBodyBiasConfig(pmu_body_bias_config_t *config)
{
    assert(config != NULL);

    config->mode          = kPMU_BodyBiasZBB;
    config->nwellVolSel   = 0U;
    config->pwellVolSel   = 0U;
    config->advcEnable    = false;
    config->rampClkSel    = kPMU_BbRampClk750kHz;
    config->pwellClkSel   = kPMU_BbPwellClkDiv1;
    config->irqOnCfgDone  = false;
    config->irqOnCfgError = false;
}

/* -------------------------------------------------------------------------- */
/* Temperature Sensor                                                         */
/* -------------------------------------------------------------------------- */

void PMU_ConfigTemperatureSensor(PMU_Type *base, const pmu_temperature_sensor_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = 0U;
    reg |= ((uint32_t)config->htThreshold & 0x3U) << TEMP_HT_THRE_SHIFT;
    reg |= ((uint32_t)config->ltThreshold & 0x3U) << TEMP_LT_THRE_SHIFT;
    if (config->trimEnable) { reg |= (1UL << TEMP_TRIM_EN_POS); }
    base->PMU_TEMP_SENSOR = reg;

    /* IRQ: TEMP bits at [18:17] of PMU_DIG_IRQ_EN_REG. */
    uint32_t irqEn = base->PMU_DIG_IRQ_EN_REG;
    irqEn &= ~(0x3UL << 17U);
    if (config->irqOnHtOk) { irqEn |= (1UL << 17U); }
    if (config->irqOnLtOk) { irqEn |= (1UL << 18U); }
    base->PMU_DIG_IRQ_EN_REG = irqEn;

    /* Warm reset: TEMP bits at [18:17] of RESETCON_WARM_CTRL. */
    uint32_t warm = base->PMU_RESETCON_WARM_CTRL;
    warm &= ~(0x3UL << 17U);
    if (config->warmResetOnHtOk) { warm |= (1UL << 17U); }
    if (config->warmResetOnLtOk) { warm |= (1UL << 18U); }
    base->PMU_RESETCON_WARM_CTRL = warm;

    /* Cold reset: TEMP bits at [18:17] of RESETCON_COLD_CTRL. */
    uint32_t cold = base->PMU_RESETCON_COLD_CTRL;
    cold &= ~(0x3UL << 17U);
    if (config->coldResetOnHtOk) { cold |= (1UL << 17U); }
    if (config->coldResetOnLtOk) { cold |= (1UL << 18U); }
    base->PMU_RESETCON_COLD_CTRL = cold;
}

/* -------------------------------------------------------------------------- */
/* Oscillators                                                                */
/* -------------------------------------------------------------------------- */

void PMU_ConfigXOSC32K(PMU_Type *base, const pmu_xosc32k_config_t *config)
{
    assert(config != NULL);

    uint32_t reg = 0U;
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_CLKOUT_EN(config->clkoutEnable ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_MODE(config->tcxoMode ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_BYPASS_EN(config->bypassEnable ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_CLKMON_EN(config->clkMonEnable ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_GM_SEL0(config->gmSel0 ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_GM_SEL1(config->gmSel1 ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_DLL0(config->dll0 ? 1UL : 0UL);
    reg |= PMU_PMU_XOSC32KNP_CTRL_REG_XOSC32KNP_DLL1(config->dll1 ? 1UL : 0UL);
    base->PMU_XOSC32KNP_CTRL_REG = reg;
}

/* -------------------------------------------------------------------------- */
/* Reset Gate Control                                                         */
/* -------------------------------------------------------------------------- */

void PMU_ConfigWarmResetGates(PMU_Type *base, uint32_t mask, bool enable)
{
    if (enable)
    {
        base->PMU_RESETCON_WARM_CTRL |= mask;
    }
    else
    {
        base->PMU_RESETCON_WARM_CTRL &= ~mask;
    }
}

void PMU_ConfigColdResetGates(PMU_Type *base, uint32_t mask, bool enable)
{
    if (enable)
    {
        base->PMU_RESETCON_COLD_CTRL |= mask;
    }
    else
    {
        base->PMU_RESETCON_COLD_CTRL &= ~mask;
    }
}

/* -------------------------------------------------------------------------- */
/* Interrupts                                                                 */
/* -------------------------------------------------------------------------- */

void PMU_EnableInterrupts(PMU_Type *base, uint32_t mask)
{
    base->PMU_DIG_IRQ_EN_REG |= mask;
}

void PMU_DisableInterrupts(PMU_Type *base, uint32_t mask)
{
    base->PMU_DIG_IRQ_EN_REG &= ~mask;
}

void PMU_ClearInterruptStatusFlags(PMU_Type *base, uint32_t clearMask)
{
    base->PMU_DIG_IRQ_FLAG_CLEAR_REG = clearMask;
}

uint32_t PMU_GetInterruptStatusFlags(PMU_Type *base)
{
    return base->PMU_DIG_IRQ_FLAG_REG;
}

uint32_t PMU_GetInterruptStatus(PMU_Type *base)
{
    return base->PMU_DIG_IRQ_STATUS_STS;
}
