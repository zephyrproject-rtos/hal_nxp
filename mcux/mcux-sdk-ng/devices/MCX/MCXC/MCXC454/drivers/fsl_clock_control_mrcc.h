/*
 * SPDX-FileCopyrightText: Copyright 2026 NXP
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef FSL_CLOCK_CONTROL_MRCC_H_
#define FSL_CLOCK_CONTROL_MRCC_H_

#include <errno.h>
#include <stdint.h>
#include <zephyr/dt-bindings/clock/nxp_mrcc_clock.h>
#include <zephyr/sys/util_macro.h>

#define MCX_MRCC_GATE_BANKS(X) \
	X(0)                  \
	X(1)                  \
	X(2)

#define MCXC454_MRCC_RATE_LIST \
	(MRCC_PERIPH_LPUART, FSL_FEATURE_SOC_LPUART_COUNT, CLOCK_GetLpuartClkFreq(instance)), \
	(MRCC_PERIPH_CTIMER, FSL_FEATURE_SOC_CTIMER_COUNT, CLOCK_GetCTimerClkFreq(instance)), \
	(MRCC_PERIPH_LPI2C, FSL_FEATURE_SOC_LPI2C_COUNT, CLOCK_GetLpi2cClkFreq(instance)), \
	(MRCC_PERIPH_LPSPI, FSL_FEATURE_SOC_LPSPI_COUNT, CLOCK_GetLpspiClkFreq(instance)), \
	(MRCC_PERIPH_I3C, 1U, CLOCK_GetI3CFClkFreq()), \
	(MRCC_PERIPH_LPTMR, 1U, CLOCK_GetLptmrClkFreq()), \
	(MRCC_PERIPH_ADC, FSL_FEATURE_SOC_LPADC_COUNT, CLOCK_GetAdcClkFreq(instance)), \
	(MRCC_PERIPH_CMP_F, FSL_FEATURE_SOC_LPCMP_COUNT, CLOCK_GetCmpFClkFreq(instance)), \
	(MRCC_PERIPH_CMP_RR, FSL_FEATURE_SOC_LPCMP_COUNT, CLOCK_GetCmpRRClkFreq(instance)), \
	(MRCC_PERIPH_WWDT, FSL_FEATURE_SOC_WWDT_COUNT, CLOCK_GetWwdtClkFreq(instance)), \
	(MRCC_PERIPH_SLCD, 1U, CLOCK_GetSlcdClkFreq()), \
	(MRCC_PERIPH_TSI, 1U, CLOCK_GetTsiClkFreq())

#define MCXC454_MRCC_RATE_CASE(entry) MCXC454_MRCC_RATE_CASE_IMPL entry
#define MCXC454_MRCC_RATE_CASE_IMPL(type, count, get_freq) \
	case type:                                       \
		return instance < (count) ? (int64_t)(get_freq) : -EINVAL

/* Return the SDK frequency in Hz, or a negative errno for an invalid query. */
static inline int64_t CLOCK_GetPeriphFreq(uint32_t periph, uint32_t instance)
{
	switch (periph) {
		FOR_EACH(MCXC454_MRCC_RATE_CASE, (;), MCXC454_MRCC_RATE_LIST);
	default:
		return -ENOTSUP;
	}
}

#undef MCXC454_MRCC_RATE_CASE_IMPL
#undef MCXC454_MRCC_RATE_CASE
#undef MCXC454_MRCC_RATE_LIST

#endif /* FSL_CLOCK_CONTROL_MRCC_H_ */
