/* SPDX-License-Identifier: Apache-2.0 */
/* SPDX-FileCopyrightText: Copyright 2026 NXP */

#ifndef NXP_MCX_MCXC_CLOCK_MCX_MRCC_CLOCK_CONTROL_H_
#define NXP_MCX_MCXC_CLOCK_MCX_MRCC_CLOCK_CONTROL_H_

#ifdef __DTS__

/* These offset names match SDK register fields, so expose them only to DTS. */
#define MRCC_GLB_CC0          0x60
#define MRCC_GLB_CC1          0x70
#define MRCC_GLB_CC2          0x80
#define MRCC_LPI2C0_CLKSEL    0x100
#define MRCC_LPI2C0_CLKDIV    0x104
#define MRCC_LPI2C1_CLKSEL    0x108
#define MRCC_LPI2C1_CLKDIV    0x10c
#define MRCC_LPSPI0_CLKSEL    0x110
#define MRCC_LPSPI0_CLKDIV    0x114
#define MRCC_LPSPI1_CLKSEL    0x118
#define MRCC_LPSPI1_CLKDIV    0x11c
#define MRCC_LPUART0_CLKSEL   0x120
#define MRCC_LPUART0_CLKDIV   0x124
#define MRCC_LPUART1_CLKSEL   0x128
#define MRCC_LPUART1_CLKDIV   0x12c
#define MRCC_LPUART2_CLKSEL   0x130
#define MRCC_LPUART2_CLKDIV   0x134
#define MRCC_LPUART3_CLKSEL   0x138
#define MRCC_LPUART3_CLKDIV   0x13c
#define MRCC_LPUART4_CLKSEL   0x140
#define MRCC_LPUART4_CLKDIV   0x144
#define MRCC_LPTMR0_CLKSEL    0x148
#define MRCC_LPTMR0_CLKDIV    0x14c
#define MRCC_CTIMER0_CLKSEL   0x150
#define MRCC_CTIMER0_CLKDIV   0x154
#define MRCC_CTIMER1_CLKSEL   0x158
#define MRCC_CTIMER1_CLKDIV   0x15c
#define MRCC_CTIMER2_CLKSEL   0x160
#define MRCC_CTIMER2_CLKDIV   0x164
#define MRCC_ADC_CLKSEL       0x168
#define MRCC_ADC_CLKDIV       0x16c
#define MRCC_CMP0_FUNC_CLKDIV 0x174
#define MRCC_CMP0_RR_CLKSEL   0x178
#define MRCC_CMP0_RR_CLKDIV   0x17c
#define MRCC_SLCD0_CLKSEL     0x180
#define MRCC_TSI0_CLKSEL      0x188
#define MRCC_TSI0_CLKDIV      0x18c
#define MRCC_LPI2C2_CLKSEL    0x190
#define MRCC_LPI2C2_CLKDIV    0x194
#define MRCC_I3C0_FCLK_CLKSEL 0x198
#define MRCC_I3C0_FCLK_CLKDIV 0x19c
#define MRCC_WWDT0_CLKDIV     0x1a4
#define MRCC_WWDT1_CLKSEL     0x1a8
#define MRCC_WWDT1_CLKDIV     0x1ac
#define MRCC_DBG_TRACE_CLKSEL 0x1b0
#define MRCC_DBG_TRACE_CLKDIV 0x1b4
#define MRCC_CLKOUT_CLKSEL    0x1b8
#define MRCC_CLKOUT_CLKDIV    0x1bc
#define MRCC_SYSTICK_CLKSEL   0x1c0
#define MRCC_SYSTICK_CLKDIV   0x1c4

/* Raw MRCC selector values from the MCXC454 SDK clock_attach_id_t. */
#define MRCC_MUX_LPI2C0_FRO_LF_DIV      0
#define MRCC_MUX_LPI2C0_FRO_HF_DIV      2
#define MRCC_MUX_LPI2C0_CLK_IN          3
#define MRCC_MUX_LPI2C0_CLK_1M          5

#define MRCC_MUX_LPI2C1_FRO_LF_DIV      0
#define MRCC_MUX_LPI2C1_FRO_HF_DIV      2
#define MRCC_MUX_LPI2C1_CLK_IN          3
#define MRCC_MUX_LPI2C1_CLK_1M          5

#define MRCC_MUX_LPI2C2_FRO_LF_DIV      0
#define MRCC_MUX_LPI2C2_FRO_HF_DIV      2
#define MRCC_MUX_LPI2C2_CLK_IN          3
#define MRCC_MUX_LPI2C2_CLK_1M          5

#define MRCC_MUX_LPSPI0_FRO_LF_DIV      0
#define MRCC_MUX_LPSPI0_FRO_HF_DIV      2
#define MRCC_MUX_LPSPI0_CLK_IN          3
#define MRCC_MUX_LPSPI0_CLK_1M          5

#define MRCC_MUX_LPSPI1_FRO_LF_DIV      0
#define MRCC_MUX_LPSPI1_FRO_HF_DIV      2
#define MRCC_MUX_LPSPI1_CLK_IN          3
#define MRCC_MUX_LPSPI1_CLK_1M          5

#define MRCC_MUX_LPUART0_FRO_LF_DIV     0
#define MRCC_MUX_LPUART0_FRO_HF_DIV     2
#define MRCC_MUX_LPUART0_CLK_IN         3
#define MRCC_MUX_LPUART0_CLK_32K        4
#define MRCC_MUX_LPUART0_CLK_1M         5

#define MRCC_MUX_LPUART1_FRO_LF_DIV     0
#define MRCC_MUX_LPUART1_FRO_HF_DIV     2
#define MRCC_MUX_LPUART1_CLK_IN         3
#define MRCC_MUX_LPUART1_CLK_32K        4
#define MRCC_MUX_LPUART1_CLK_1M         5

#define MRCC_MUX_LPUART2_FRO_LF_DIV     0
#define MRCC_MUX_LPUART2_FRO_HF_DIV     2
#define MRCC_MUX_LPUART2_CLK_IN         3
#define MRCC_MUX_LPUART2_CLK_32K        4
#define MRCC_MUX_LPUART2_CLK_1M         5

#define MRCC_MUX_LPUART3_FRO_LF_DIV     0
#define MRCC_MUX_LPUART3_FRO_HF_DIV     2
#define MRCC_MUX_LPUART3_CLK_IN         3
#define MRCC_MUX_LPUART3_CLK_32K        4
#define MRCC_MUX_LPUART3_CLK_1M         5

#define MRCC_MUX_LPUART4_FRO_LF_DIV     0
#define MRCC_MUX_LPUART4_FRO_HF_DIV     2
#define MRCC_MUX_LPUART4_CLK_IN         3
#define MRCC_MUX_LPUART4_CLK_32K        4
#define MRCC_MUX_LPUART4_CLK_1M         5

#define MRCC_MUX_LPTMR0_FRO_LF_DIV      0
#define MRCC_MUX_LPTMR0_FRO_HF_DIV      2
#define MRCC_MUX_LPTMR0_CLK_IN          3
#define MRCC_MUX_LPTMR0_CLK_1M          5

#define MRCC_MUX_CTIMER0_FRO_LF_DIV     0
#define MRCC_MUX_CTIMER0_FRO_HF         1
#define MRCC_MUX_CTIMER0_CLK_IN         3
#define MRCC_MUX_CTIMER0_CLK_16K        4
#define MRCC_MUX_CTIMER0_CLK_1M         5

#define MRCC_MUX_CTIMER1_FRO_LF_DIV     0
#define MRCC_MUX_CTIMER1_FRO_HF         1
#define MRCC_MUX_CTIMER1_CLK_IN         3
#define MRCC_MUX_CTIMER1_CLK_16K        4
#define MRCC_MUX_CTIMER1_CLK_1M         5

#define MRCC_MUX_CTIMER2_FRO_LF_DIV     0
#define MRCC_MUX_CTIMER2_FRO_HF         1
#define MRCC_MUX_CTIMER2_CLK_IN         3
#define MRCC_MUX_CTIMER2_CLK_16K        4
#define MRCC_MUX_CTIMER2_CLK_1M         5

#define MRCC_MUX_ADC_FRO_LF_DIV         0
#define MRCC_MUX_ADC_FRO_HF             1
#define MRCC_MUX_ADC_CLK_IN             3
#define MRCC_MUX_ADC_CLK_48M            4

#define MRCC_MUX_CMP0_FRO_LF_DIV        0
#define MRCC_MUX_CMP0_FRO_HF_DIV        2
#define MRCC_MUX_CMP0_CLK_IN            3
#define MRCC_MUX_CMP0_CLK_1M            5

#define MRCC_MUX_SLCD0_CLK_16K          0
#define MRCC_MUX_SLCD0_CLK_32K          1

#define MRCC_MUX_TSI0_FRO_LF_DIV        0
#define MRCC_MUX_TSI0_FRO_HF_DIV        2
#define MRCC_MUX_TSI0_CLK_IN            3
#define MRCC_MUX_TSI0_CLK_1M            5
#define MRCC_MUX_TSI0_FRO12M            6

#define MRCC_MUX_I3C0FCLK_FRO_LF_DIV    0
#define MRCC_MUX_I3C0FCLK_FRO_HF        1
#define MRCC_MUX_I3C0FCLK_FRO_HF_DIV    2
#define MRCC_MUX_I3C0FCLK_CLK_IN        3
#define MRCC_MUX_I3C0FCLK_CLK_1M        5
#define MRCC_MUX_I3C0FCLK_FRO12M        6

#define MRCC_MUX_WWDT1_CLK_16K          0
#define MRCC_MUX_WWDT1_FRO_HF_DIV       1
#define MRCC_MUX_WWDT1_CLK_1M           2

#define MRCC_MUX_TRACE_CPU_CLK          0
#define MRCC_MUX_TRACE_CLK_1M           1
#define MRCC_MUX_TRACE_CLK_16K          2

#define MRCC_MUX_CLKOUT_FRO12M          0
#define MRCC_MUX_CLKOUT_FRO_HF_DIV      1
#define MRCC_MUX_CLKOUT_CLK_IN          2
#define MRCC_MUX_CLKOUT_CLK_16K         3
#define MRCC_MUX_CLKOUT_SLOW_CLK        6

#define MRCC_MUX_SYSTICK_CPU_CLK        0
#define MRCC_MUX_SYSTICK_CLK_1M         1
#define MRCC_MUX_SYSTICK_CLK_16K        2

#endif /* __DTS__ */

#endif /* NXP_MCX_MCXC_CLOCK_MCX_MRCC_CLOCK_CONTROL_H_ */
