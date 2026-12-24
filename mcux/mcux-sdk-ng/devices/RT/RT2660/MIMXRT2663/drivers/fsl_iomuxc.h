/*
 * Copyright 2016 Freescale Semiconductor, Inc.
 * Copyright 2016-2025 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _FSL_IOMUXC_H_
#define _FSL_IOMUXC_H_

#include "fsl_common.h"

/*!
 * @addtogroup iomuxc_driver
 * @{
 */

/*! @file */

/*******************************************************************************
 * Definitions
 ******************************************************************************/
/* Component ID definition, used by tools. */
#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "platform.drivers.iomuxc"
#endif

/*! @name Driver version */
/*@{*/
/*! @brief IOMUXC driver version 2.0.0. */
#define FSL_IOMUXC_DRIVER_VERSION (MAKE_VERSION(2, 0, 0))
/*@}*/

/*!
 * @name Pin function ID
 * The pin function ID is a tuple of \<muxRegister muxMode inputRegister inputDaisy configRegister\>
 *
 * @{
 */
#define IOMUXC_PIO2_0_HSP__GPIO_0_GPIO0                                                       0x421C0000U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_0_HSP__LPUART_0_CTS_B                                                     0x421C0000U, 0x1U, 0x421C8260U, 0x0U
#define IOMUXC_PIO2_0_HSP__FLEXIO_0_FXIO_D00                                                  0x421C0000U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_0_AUDIO__SAI_0_TX_DATA0                                                   0x421C0000U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_0_HSP__EFLEXPWM_0_PWM_A0                                                  0x421C0000U, 0x4U, 0x421C8138U, 0x0U
#define IOMUXC_PIO2_0_MAIN__AHB_SRAMC_SRAMC_DA00                                              0x421C0000U, 0x5U, 0x421C83C8U, 0x0U
#define IOMUXC_PIO2_0_HSP__QTPM_CH0                                                           0x421C0000U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_0_MEDIA__DCIF_DATA00                                                      0x421C0000U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_0_HSP__LPI2C_0_SDA                                                        0x421C0000U, 0x8U, 0x421C81D0U, 0x0U
#define IOMUXC_PIO2_0_HSP__XBAR_0_INOUT00                                                     0x421C0000U, 0xAU, 0x421C82E8U, 0x0U
#define IOMUXC_PIO2_0_HSP__XBAR_1_INOUT00                                                     0x421C0000U, 0xBU, 0x421C8358U, 0x0U

#define IOMUXC_PIO2_1_HSP__GPIO_0_GPIO1                                                       0x421C0004U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_HSP__LPUART_0_RTS_B                                                     0x421C0004U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_HSP__FLEXIO_0_FXIO_D01                                                  0x421C0004U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_AUDIO__SAI_0_RX_DATA0                                                   0x421C0004U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_HSP__EFLEXPWM_0_PWM_B0                                                  0x421C0004U, 0x4U, 0x421C8144U, 0x0U
#define IOMUXC_PIO2_1_MAIN__AHB_SRAMC_SRAMC_DA01                                              0x421C0004U, 0x5U, 0x421C83CCU, 0x0U
#define IOMUXC_PIO2_1_HSP__QTPM_CH1                                                           0x421C0004U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_MEDIA__DCIF_DATA01                                                      0x421C0004U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_1_HSP__LPI2C_0_SCL                                                        0x421C0004U, 0x8U, 0x421C81CCU, 0x0U
#define IOMUXC_PIO2_1_HSP__XBAR_0_INOUT01                                                     0x421C0004U, 0xAU, 0x421C82ECU, 0x0U
#define IOMUXC_PIO2_1_HSP__XBAR_1_INOUT01                                                     0x421C0004U, 0xBU, 0x421C835CU, 0x0U

#define IOMUXC_PIO2_2_HSP__GPIO_0_GPIO2                                                       0x421C0008U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_2_HSP__LPUART_0_TXD                                                       0x421C0008U, 0x1U, 0x421C8268U, 0x0U
#define IOMUXC_PIO2_2_HSP__FLEXIO_0_FXIO_D02                                                  0x421C0008U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_2_AUDIO__SAI_0_TX_BCLK                                                    0x421C0008U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_2_HSP__EFLEXPWM_0_PWM_A1                                                  0x421C0008U, 0x4U, 0x421C813CU, 0x0U
#define IOMUXC_PIO2_2_MAIN__AHB_SRAMC_SRAMC_DA02                                              0x421C0008U, 0x5U, 0x421C83D0U, 0x0U
#define IOMUXC_PIO2_2_HSP__QTPM_CH2                                                           0x421C0008U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_2_MEDIA__DCIF_DATA02                                                      0x421C0008U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_2_HSP__LPI2C_1_SDA                                                        0x421C0008U, 0x8U, 0x421C81D8U, 0x0U
#define IOMUXC_PIO2_2_HSP__XBAR_0_INOUT02                                                     0x421C0008U, 0xAU, 0x421C82F0U, 0x0U
#define IOMUXC_PIO2_2_HSP__XBAR_1_INOUT02                                                     0x421C0008U, 0xBU, 0x421C8360U, 0x0U

#define IOMUXC_PIO2_3_HSP__GPIO_0_GPIO3                                                       0x421C000CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_3_HSP__LPUART_0_RXD                                                       0x421C000CU, 0x1U, 0x421C8264U, 0x0U
#define IOMUXC_PIO2_3_HSP__FLEXIO_0_FXIO_D03                                                  0x421C000CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_3_AUDIO__SAI_0_TX_SYNC                                                    0x421C000CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_3_HSP__EFLEXPWM_0_PWM_B1                                                  0x421C000CU, 0x4U, 0x421C8148U, 0x0U
#define IOMUXC_PIO2_3_MAIN__AHB_SRAMC_SRAMC_DA03                                              0x421C000CU, 0x5U, 0x421C83D4U, 0x0U
#define IOMUXC_PIO2_3_HSP__QTPM_CH3                                                           0x421C000CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_3_MEDIA__DCIF_DATA03                                                      0x421C000CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_3_HSP__LPI2C_1_SCL                                                        0x421C000CU, 0x8U, 0x421C81D4U, 0x0U
#define IOMUXC_PIO2_3_HSP__XBAR_0_INOUT03                                                     0x421C000CU, 0xAU, 0x421C82F4U, 0x0U
#define IOMUXC_PIO2_3_HSP__XBAR_1_INOUT03                                                     0x421C000CU, 0xBU, 0x421C8364U, 0x0U

#define IOMUXC_PIO2_4_HSP__GPIO_0_GPIO4                                                       0x421C0010U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_HSP__LPUART_1_CTS_B                                                     0x421C0010U, 0x1U, 0x421C826CU, 0x0U
#define IOMUXC_PIO2_4_HSP__FLEXIO_0_FXIO_D04                                                  0x421C0010U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_AUDIO__SAI_0_MCLK                                                       0x421C0010U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_HSP__EFLEXPWM_0_PWM_A2                                                  0x421C0010U, 0x4U, 0x421C8140U, 0x0U
#define IOMUXC_PIO2_4_MAIN__AHB_SRAMC_SRAMC_DA04                                              0x421C0010U, 0x5U, 0x421C83D8U, 0x0U
#define IOMUXC_PIO2_4_HSP__QTPM_CH4                                                           0x421C0010U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_MEDIA__DCIF_DATA04                                                      0x421C0010U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_HSP__LPSPI_0_PCS0                                                       0x421C0010U, 0x8U, 0x421C81DCU, 0x0U
#define IOMUXC_PIO2_4_MAIN__TRACE3                                                            0x421C0010U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_4_HSP__XBAR_0_INOUT04                                                     0x421C0010U, 0xAU, 0x421C82F8U, 0x0U
#define IOMUXC_PIO2_4_HSP__XBAR_1_INOUT04                                                     0x421C0010U, 0xBU, 0x421C8368U, 0x0U

#define IOMUXC_PIO2_5_HSP__GPIO_0_GPIO5                                                       0x421C0014U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_HSP__LPUART_1_RTS_B                                                     0x421C0014U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_HSP__FLEXIO_0_FXIO_D05                                                  0x421C0014U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_AUDIO__SAI_0_RX_BCLK                                                    0x421C0014U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_HSP__EFLEXPWM_0_PWM_B2                                                  0x421C0014U, 0x4U, 0x421C814CU, 0x0U
#define IOMUXC_PIO2_5_MAIN__AHB_SRAMC_SRAMC_DA05                                              0x421C0014U, 0x5U, 0x421C83DCU, 0x0U
#define IOMUXC_PIO2_5_HSP__QTPM_CH5                                                           0x421C0014U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_MEDIA__DCIF_DATA05                                                      0x421C0014U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_HSP__LPSPI_0_SOUT                                                       0x421C0014U, 0x8U, 0x421C81F4U, 0x0U
#define IOMUXC_PIO2_5_MAIN__TRACE2                                                            0x421C0014U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_5_HSP__XBAR_0_INOUT05                                                     0x421C0014U, 0xAU, 0x421C82FCU, 0x0U
#define IOMUXC_PIO2_5_HSP__XBAR_1_INOUT05                                                     0x421C0014U, 0xBU, 0x421C836CU, 0x0U

#define IOMUXC_PIO2_6_HSP__GPIO_0_GPIO6                                                       0x421C0018U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_HSP__LPUART_1_TXD                                                       0x421C0018U, 0x1U, 0x421C8274U, 0x0U
#define IOMUXC_PIO2_6_HSP__FLEXIO_0_FXIO_D06                                                  0x421C0018U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_AUDIO__SAI_0_RX_SYNC                                                    0x421C0018U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_HSP__EFLEXPWM_0_PWM_A3                                                  0x421C0018U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_MAIN__AHB_SRAMC_SRAMC_DA06                                              0x421C0018U, 0x5U, 0x421C83E0U, 0x0U
#define IOMUXC_PIO2_6_HSP__QTPM_CH6                                                           0x421C0018U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_MEDIA__DCIF_DATA06                                                      0x421C0018U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_HSP__LPSPI_0_SIN                                                        0x421C0018U, 0x8U, 0x421C81F0U, 0x0U
#define IOMUXC_PIO2_6_MAIN__TRACE1                                                            0x421C0018U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_6_HSP__XBAR_0_INOUT06                                                     0x421C0018U, 0xAU, 0x421C8300U, 0x0U
#define IOMUXC_PIO2_6_HSP__XBAR_1_INOUT06                                                     0x421C0018U, 0xBU, 0x421C8370U, 0x0U

#define IOMUXC_PIO2_7_HSP__GPIO_0_GPIO7                                                       0x421C001CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_HSP__LPUART_1_RXD                                                       0x421C001CU, 0x1U, 0x421C8270U, 0x0U
#define IOMUXC_PIO2_7_HSP__FLEXIO_0_FXIO_D07                                                  0x421C001CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_AUDIO__SAI_0_TX_DATA1                                                   0x421C001CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_HSP__EFLEXPWM_0_PWM_B3                                                  0x421C001CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_MAIN__AHB_SRAMC_SRAMC_DA07                                              0x421C001CU, 0x5U, 0x421C83E4U, 0x0U
#define IOMUXC_PIO2_7_HSP__QTPM_CH7                                                           0x421C001CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_MEDIA__DCIF_DATA07                                                      0x421C001CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_HSP__LPSPI_0_SCK                                                        0x421C001CU, 0x8U, 0x421C81ECU, 0x0U
#define IOMUXC_PIO2_7_MAIN__TRACE0                                                            0x421C001CU, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_7_HSP__XBAR_0_INOUT07                                                     0x421C001CU, 0xAU, 0x421C8304U, 0x0U
#define IOMUXC_PIO2_7_HSP__XBAR_1_INOUT07                                                     0x421C001CU, 0xBU, 0x421C8374U, 0x0U

#define IOMUXC_PIO2_8_HSP__GPIO_0_GPIO8                                                       0x421C0020U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_HSP__LPUART_2_TXD                                                       0x421C0020U, 0x1U, 0x421C8280U, 0x0U
#define IOMUXC_PIO2_8_HSP__FLEXIO_0_FXIO_D08                                                  0x421C0020U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_AUDIO__SAI_0_RX_DATA1                                                   0x421C0020U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_HSP__SINC_0_MCLK0                                                       0x421C0020U, 0x4U, 0x421C82B8U, 0x0U
#define IOMUXC_PIO2_8_MAIN__AHB_SRAMC_SRAMC_LBB                                               0x421C0020U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_HSP__SINC_0_MCLK_OUT0                                                   0x421C0020U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_MEDIA__DCIF_DATA08                                                      0x421C0020U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_HSP__LPSPI_0_PCS1                                                       0x421C0020U, 0x8U, 0x421C81E0U, 0x0U
#define IOMUXC_PIO2_8_MAIN__TRACE_CLK                                                         0x421C0020U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_8_HSP__XBAR_0_INOUT08                                                     0x421C0020U, 0xAU, 0x421C8308U, 0x0U
#define IOMUXC_PIO2_8_HSP__XBAR_1_INOUT08                                                     0x421C0020U, 0xBU, 0x421C8378U, 0x0U

#define IOMUXC_PIO2_9_HSP__GPIO_0_GPIO9                                                       0x421C0024U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_9_HSP__LPUART_2_RXD                                                       0x421C0024U, 0x1U, 0x421C827CU, 0x0U
#define IOMUXC_PIO2_9_HSP__FLEXIO_0_FXIO_D09                                                  0x421C0024U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_9_AUDIO__SAI_0_TX_DATA2                                                   0x421C0024U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_9_HSP__SINC_0_MCLK1                                                       0x421C0024U, 0x4U, 0x421C82BCU, 0x0U
#define IOMUXC_PIO2_9_MAIN__AHB_SRAMC_SRAMC_DA08                                              0x421C0024U, 0x5U, 0x421C83E8U, 0x0U
#define IOMUXC_PIO2_9_HSP__SINC_0_MCLK_OUT1                                                   0x421C0024U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_9_MEDIA__DCIF_DATA09                                                      0x421C0024U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_9_HSP__LPSPI_0_PCS2                                                       0x421C0024U, 0x8U, 0x421C81E4U, 0x0U
#define IOMUXC_PIO2_9_HSP__XBAR_0_INOUT09                                                     0x421C0024U, 0xAU, 0x421C830CU, 0x0U
#define IOMUXC_PIO2_9_HSP__XBAR_1_INOUT09                                                     0x421C0024U, 0xBU, 0x421C837CU, 0x0U

#define IOMUXC_PIO2_10_HSP__GPIO_0_GPIO10                                                     0x421C0028U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_10_HSP__LPUART_2_CTS_B                                                    0x421C0028U, 0x1U, 0x421C8278U, 0x0U
#define IOMUXC_PIO2_10_HSP__FLEXIO_0_FXIO_D10                                                 0x421C0028U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_10_AUDIO__SAI_0_RX_DATA2                                                  0x421C0028U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_10_HSP__SINC_0_MCLK2                                                      0x421C0028U, 0x4U, 0x421C82C0U, 0x0U
#define IOMUXC_PIO2_10_MAIN__AHB_SRAMC_SRAMC_DA09                                             0x421C0028U, 0x5U, 0x421C83ECU, 0x0U
#define IOMUXC_PIO2_10_HSP__SINC_0_MCLK_OUT2                                                  0x421C0028U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_10_MEDIA__DCIF_DATA10                                                     0x421C0028U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_10_HSP__LPSPI_0_PCS3                                                      0x421C0028U, 0x8U, 0x421C81E8U, 0x0U
#define IOMUXC_PIO2_10_HSP__XBAR_0_INOUT10                                                    0x421C0028U, 0xAU, 0x421C8310U, 0x0U
#define IOMUXC_PIO2_10_HSP__XBAR_1_INOUT10                                                    0x421C0028U, 0xBU, 0x421C8380U, 0x0U

#define IOMUXC_PIO2_11_HSP__GPIO_0_GPIO11                                                     0x421C002CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_11_HSP__LPUART_2_RTS_B                                                    0x421C002CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_11_HSP__FLEXIO_0_FXIO_D11                                                 0x421C002CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_11_AUDIO__SAI_0_TX_DATA3                                                  0x421C002CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_11_HSP__SINC_0_MCLK3                                                      0x421C002CU, 0x4U, 0x421C82C4U, 0x0U
#define IOMUXC_PIO2_11_MAIN__AHB_SRAMC_SRAMC_DA10                                             0x421C002CU, 0x5U, 0x421C83F0U, 0x0U
#define IOMUXC_PIO2_11_MEDIA__DCIF_DATA11                                                     0x421C002CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_11_HSP__XBAR_0_INOUT11                                                    0x421C002CU, 0xAU, 0x421C8314U, 0x0U
#define IOMUXC_PIO2_11_HSP__XBAR_1_INOUT11                                                    0x421C002CU, 0xBU, 0x421C8384U, 0x0U

#define IOMUXC_PIO2_12_HSP__GPIO_0_GPIO12                                                     0x421C0030U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_12_HSP__LPUART_3_TXD                                                      0x421C0030U, 0x1U, 0x421C828CU, 0x0U
#define IOMUXC_PIO2_12_HSP__FLEXIO_0_FXIO_D12                                                 0x421C0030U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_12_AUDIO__SAI_0_RX_DATA3                                                  0x421C0030U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_12_HSP__SINC_0_MBIT0                                                      0x421C0030U, 0x4U, 0x421C82A8U, 0x0U
#define IOMUXC_PIO2_12_MAIN__AHB_SRAMC_SRAMC_DA11                                             0x421C0030U, 0x5U, 0x421C83F4U, 0x0U
#define IOMUXC_PIO2_12_MEDIA__DCIF_DATA12                                                     0x421C0030U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_12_HSP__LPI2C_0_SDA                                                       0x421C0030U, 0x8U, 0x421C81D0U, 0x1U
#define IOMUXC_PIO2_12_HSP__XBAR_0_INOUT12                                                    0x421C0030U, 0xAU, 0x421C8318U, 0x0U
#define IOMUXC_PIO2_12_HSP__XBAR_1_INOUT12                                                    0x421C0030U, 0xBU, 0x421C8388U, 0x0U

#define IOMUXC_PIO2_13_HSP__GPIO_0_GPIO13                                                     0x421C0034U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_13_HSP__LPUART_3_RXD                                                      0x421C0034U, 0x1U, 0x421C8288U, 0x0U
#define IOMUXC_PIO2_13_HSP__FLEXIO_0_FXIO_D13                                                 0x421C0034U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_13_WAKE__EWM_OUT_B                                                        0x421C0034U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_13_HSP__SINC_0_MBIT1                                                      0x421C0034U, 0x4U, 0x421C82ACU, 0x0U
#define IOMUXC_PIO2_13_MAIN__AHB_SRAMC_SRAMC_DA12                                             0x421C0034U, 0x5U, 0x421C83F8U, 0x0U
#define IOMUXC_PIO2_13_HSP__EFLEXPWM_0_PWM_X0                                                 0x421C0034U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_13_MEDIA__DCIF_DATA13                                                     0x421C0034U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_13_HSP__LPI2C_0_SCL                                                       0x421C0034U, 0x8U, 0x421C81CCU, 0x1U
#define IOMUXC_PIO2_13_HSP__XBAR_0_INOUT13                                                    0x421C0034U, 0xAU, 0x421C831CU, 0x0U
#define IOMUXC_PIO2_13_HSP__XBAR_1_INOUT13                                                    0x421C0034U, 0xBU, 0x421C838CU, 0x0U

#define IOMUXC_PIO2_14_HSP__GPIO_0_GPIO14                                                     0x421C0038U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_HSP__LPUART_3_CTS_B                                                    0x421C0038U, 0x1U, 0x421C8284U, 0x0U
#define IOMUXC_PIO2_14_HSP__FLEXIO_0_FXIO_D14                                                 0x421C0038U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_AUDIO__MICFIL_PDM_CLK                                                  0x421C0038U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_HSP__SINC_0_MBIT2                                                      0x421C0038U, 0x4U, 0x421C82B0U, 0x0U
#define IOMUXC_PIO2_14_MAIN__AHB_SRAMC_SRAMC_DA13                                             0x421C0038U, 0x5U, 0x421C83FCU, 0x0U
#define IOMUXC_PIO2_14_HSP__EFLEXPWM_0_PWM_X1                                                 0x421C0038U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_MEDIA__DCIF_DATA14                                                     0x421C0038U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_HSP__FLEXCAN_0_CAN_TX                                                  0x421C0038U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_14_HSP__XBAR_0_INOUT14                                                    0x421C0038U, 0xAU, 0x421C8320U, 0x0U
#define IOMUXC_PIO2_14_HSP__XBAR_1_INOUT14                                                    0x421C0038U, 0xBU, 0x421C8390U, 0x0U

#define IOMUXC_PIO2_15_HSP__GPIO_0_GPIO15                                                     0x421C003CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_HSP__LPUART_3_RTS_B                                                    0x421C003CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_HSP__FLEXIO_0_FXIO_D15                                                 0x421C003CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_AUDIO__MICFIL_PDM_DATA45                                               0x421C003CU, 0x3U, 0x421C8008U, 0x0U
#define IOMUXC_PIO2_15_HSP__SINC_0_MBIT3                                                      0x421C003CU, 0x4U, 0x421C82B4U, 0x0U
#define IOMUXC_PIO2_15_MAIN__AHB_SRAMC_SRAMC_DA14                                             0x421C003CU, 0x5U, 0x421C8400U, 0x0U
#define IOMUXC_PIO2_15_HSP__EFLEXPWM_0_PWM_X2                                                 0x421C003CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_MEDIA__DCIF_DATA15                                                     0x421C003CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_HSP__FLEXCAN_0_CAN_RX                                                  0x421C003CU, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_15_HSP__XBAR_0_INOUT15                                                    0x421C003CU, 0xAU, 0x421C8324U, 0x0U
#define IOMUXC_PIO2_15_HSP__XBAR_1_INOUT15                                                    0x421C003CU, 0xBU, 0x421C8394U, 0x0U

#define IOMUXC_PIO2_16_HSP__GPIO_0_GPIO16                                                     0x421C0040U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_HSP__LPUART_4_TXD                                                      0x421C0040U, 0x1U, 0x421C8298U, 0x0U
#define IOMUXC_PIO2_16_HSP__FLEXIO_0_FXIO_D16                                                 0x421C0040U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_AUDIO__MICFIL_PDM_DATA23                                               0x421C0040U, 0x3U, 0x421C8004U, 0x0U
#define IOMUXC_PIO2_16_HSP__SINC_0_BREAK                                                      0x421C0040U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_MAIN__AHB_SRAMC_SRAMC_DA15                                             0x421C0040U, 0x5U, 0x421C8404U, 0x0U
#define IOMUXC_PIO2_16_HSP__EFLEXPWM_0_PWM_X3                                                 0x421C0040U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_MEDIA__DCIF_DATA16                                                     0x421C0040U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_HSP__FLEXCAN_1_CAN_TX                                                  0x421C0040U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_16_HSP__XBAR_0_INOUT16                                                    0x421C0040U, 0xAU, 0x421C8328U, 0x0U
#define IOMUXC_PIO2_16_HSP__XBAR_1_INOUT16                                                    0x421C0040U, 0xBU, 0x421C8398U, 0x0U

#define IOMUXC_PIO2_17_HSP__GPIO_0_GPIO17                                                     0x421C0044U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_17_HSP__LPUART_4_RXD                                                      0x421C0044U, 0x1U, 0x421C8294U, 0x0U
#define IOMUXC_PIO2_17_HSP__FLEXIO_0_FXIO_D17                                                 0x421C0044U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_17_AUDIO__MICFIL_PDM_DATA01                                               0x421C0044U, 0x3U, 0x421C8000U, 0x0U
#define IOMUXC_PIO2_17_AUDIO__MQS_MQS_LEFT                                                    0x421C0044U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_17_MAIN__AHB_SRAMC_SRAMC_UBB                                              0x421C0044U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_17_AUDIO__SAI_1_MCLK                                                      0x421C0044U, 0x6U, 0x421C800CU, 0x0U
#define IOMUXC_PIO2_17_MEDIA__DCIF_DATA17                                                     0x421C0044U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_17_HSP__FLEXCAN_1_CAN_RX                                                  0x421C0044U, 0x8U, 0x421C8110U, 0x0U
#define IOMUXC_PIO2_17_HSP__XBAR_0_INOUT17                                                    0x421C0044U, 0xAU, 0x421C832CU, 0x0U
#define IOMUXC_PIO2_17_HSP__XBAR_1_INOUT17                                                    0x421C0044U, 0xBU, 0x421C839CU, 0x0U

#define IOMUXC_PIO2_18_HSP__GPIO_0_GPIO18                                                     0x421C0048U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_18_HSP__LPUART_4_CTS_B                                                    0x421C0048U, 0x1U, 0x421C8290U, 0x0U
#define IOMUXC_PIO2_18_HSP__FLEXIO_0_FXIO_D18                                                 0x421C0048U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_18_AUDIO__MQS_MQS_RIGHT                                                   0x421C0048U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_18_MAIN__AHB_SRAMC_SRAMC_WEB                                              0x421C0048U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_18_AUDIO__SAI_1_TX_BCLK                                                   0x421C0048U, 0x6U, 0x421C8020U, 0x0U
#define IOMUXC_PIO2_18_MEDIA__DCIF_DATA18                                                     0x421C0048U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_18_HSP__XBAR_0_INOUT18                                                    0x421C0048U, 0xAU, 0x421C8330U, 0x0U
#define IOMUXC_PIO2_18_HSP__XBAR_1_INOUT18                                                    0x421C0048U, 0xBU, 0x421C83A0U, 0x0U

#define IOMUXC_PIO2_19_HSP__GPIO_0_GPIO19                                                     0x421C004CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_19_HSP__LPUART_4_RTS_B                                                    0x421C004CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_19_HSP__FLEXIO_0_FXIO_D19                                                 0x421C004CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_19_HSP__EFLEXPWM_1_PWM_X0                                                 0x421C004CU, 0x4U, 0x421C8170U, 0x0U
#define IOMUXC_PIO2_19_MAIN__AHB_SRAMC_SRAMC_OEB                                              0x421C004CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_19_AUDIO__SAI_1_TX_SYNC                                                   0x421C004CU, 0x6U, 0x421C8024U, 0x0U
#define IOMUXC_PIO2_19_MEDIA__DCIF_DATA19                                                     0x421C004CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_19_HSP__XBAR_0_INOUT19                                                    0x421C004CU, 0xAU, 0x421C8334U, 0x0U
#define IOMUXC_PIO2_19_HSP__XBAR_1_INOUT19                                                    0x421C004CU, 0xBU, 0x421C83A4U, 0x0U

#define IOMUXC_PIO2_20_HSP__GPIO_0_GPIO20                                                     0x421C0050U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_20_HSP__LPUART_5_TXD                                                      0x421C0050U, 0x1U, 0x421C82A4U, 0x0U
#define IOMUXC_PIO2_20_HSP__FLEXIO_0_FXIO_D20                                                 0x421C0050U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_20_COMM__USBHS_PWR                                                        0x421C0050U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_20_HSP__EFLEXPWM_1_PWM_A3                                                 0x421C0050U, 0x4U, 0x421C815CU, 0x0U
#define IOMUXC_PIO2_20_MAIN__AHB_SRAMC_SRAMC_WP0                                              0x421C0050U, 0x5U, 0x421C8408U, 0x0U
#define IOMUXC_PIO2_20_AUDIO__SAI_1_TX_DATA0                                                  0x421C0050U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_20_MEDIA__DCIF_DATA20                                                     0x421C0050U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_20_HSP__XBAR_0_INOUT20                                                    0x421C0050U, 0xAU, 0x421C8338U, 0x0U
#define IOMUXC_PIO2_20_HSP__XBAR_1_INOUT20                                                    0x421C0050U, 0xBU, 0x421C83A8U, 0x0U

#define IOMUXC_PIO2_21_HSP__GPIO_0_GPIO21                                                     0x421C0054U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_21_HSP__LPUART_5_RXD                                                      0x421C0054U, 0x1U, 0x421C82A0U, 0x0U
#define IOMUXC_PIO2_21_HSP__FLEXIO_0_FXIO_D21                                                 0x421C0054U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_21_COMM__USBHS_OC                                                         0x421C0054U, 0x3U, 0x421C80A8U, 0x0U
#define IOMUXC_PIO2_21_HSP__EFLEXPWM_1_PWM_B3                                                 0x421C0054U, 0x4U, 0x421C816CU, 0x0U
#define IOMUXC_PIO2_21_MAIN__AHB_SRAMC_SRAMC_WP1                                              0x421C0054U, 0x5U, 0x421C840CU, 0x0U
#define IOMUXC_PIO2_21_AUDIO__SAI_1_RX_DATA0                                                  0x421C0054U, 0x6U, 0x421C8014U, 0x0U
#define IOMUXC_PIO2_21_MEDIA__DCIF_DATA21                                                     0x421C0054U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_21_HSP__LPSPI_1_PCS3                                                      0x421C0054U, 0x9U, 0x421C8204U, 0x0U
#define IOMUXC_PIO2_21_HSP__XBAR_0_INOUT21                                                    0x421C0054U, 0xAU, 0x421C833CU, 0x0U
#define IOMUXC_PIO2_21_HSP__XBAR_1_INOUT21                                                    0x421C0054U, 0xBU, 0x421C83ACU, 0x0U

#define IOMUXC_PIO2_22_HSP__GPIO_0_GPIO22                                                     0x421C0058U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_22_HSP__LPUART_5_CTS_B                                                    0x421C0058U, 0x1U, 0x421C829CU, 0x0U
#define IOMUXC_PIO2_22_HSP__FLEXIO_0_FXIO_D22                                                 0x421C0058U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_22_COMM__USBHS_ID                                                         0x421C0058U, 0x3U, 0x421C80ACU, 0x0U
#define IOMUXC_PIO2_22_HSP__EFLEXPWM_1_PWM_A2                                                 0x421C0058U, 0x4U, 0x421C8158U, 0x0U
#define IOMUXC_PIO2_22_MAIN__XSPI_0_INTA                                                      0x421C0058U, 0x5U, 0x421C8410U, 0x0U
#define IOMUXC_PIO2_22_AUDIO__SAI_1_MCLK                                                      0x421C0058U, 0x6U, 0x421C800CU, 0x1U
#define IOMUXC_PIO2_22_MEDIA__DCIF_DATA22                                                     0x421C0058U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_22_HSP__LPSPI_1_PCS2                                                      0x421C0058U, 0x9U, 0x421C8200U, 0x0U
#define IOMUXC_PIO2_22_HSP__XBAR_0_INOUT22                                                    0x421C0058U, 0xAU, 0x421C8340U, 0x0U
#define IOMUXC_PIO2_22_HSP__XBAR_1_INOUT22                                                    0x421C0058U, 0xBU, 0x421C83B0U, 0x0U

#define IOMUXC_PIO2_23_HSP__GPIO_0_GPIO23                                                     0x421C005CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_23_HSP__LPUART_5_RTS_B                                                    0x421C005CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_23_HSP__FLEXIO_0_FXIO_D23                                                 0x421C005CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_23_MAIN__TRACE_SWO                                                        0x421C005CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_23_HSP__EFLEXPWM_1_PWM_B2                                                 0x421C005CU, 0x4U, 0x421C8168U, 0x0U
#define IOMUXC_PIO2_23_HSP__EFLEXPWM_1_PWM_X0                                                 0x421C005CU, 0x5U, 0x421C8170U, 0x1U
#define IOMUXC_PIO2_23_AUDIO__SAI_1_RX_BCLK                                                   0x421C005CU, 0x6U, 0x421C8010U, 0x0U
#define IOMUXC_PIO2_23_MEDIA__DCIF_DATA23                                                     0x421C005CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_23_HSP__LPSPI_1_PCS1                                                      0x421C005CU, 0x9U, 0x421C81FCU, 0x0U
#define IOMUXC_PIO2_23_HSP__XBAR_0_INOUT23                                                    0x421C005CU, 0xAU, 0x421C8344U, 0x0U
#define IOMUXC_PIO2_23_HSP__XBAR_1_INOUT23                                                    0x421C005CU, 0xBU, 0x421C83B4U, 0x0U

#define IOMUXC_PIO2_24_HSP__GPIO_0_GPIO24                                                     0x421C0060U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_24_HSP__LPI2C_1_SDA                                                       0x421C0060U, 0x1U, 0x421C81D8U, 0x1U
#define IOMUXC_PIO2_24_HSP__FLEXIO_0_FXIO_D24                                                 0x421C0060U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_24_HSP__I3C_SDA                                                           0x421C0060U, 0x3U, 0x421C81C8U, 0x0U
#define IOMUXC_PIO2_24_HSP__EFLEXPWM_1_PWM_A1                                                 0x421C0060U, 0x4U, 0x421C8154U, 0x0U
#define IOMUXC_PIO2_24_AUDIO__SPDIF_IN                                                        0x421C0060U, 0x5U, 0x421C8044U, 0x0U
#define IOMUXC_PIO2_24_AUDIO__SAI_1_RX_SYNC                                                   0x421C0060U, 0x6U, 0x421C801CU, 0x0U
#define IOMUXC_PIO2_24_MEDIA__DCIF_HSYNC                                                      0x421C0060U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_24_HSP__LPSPI_1_PCS0                                                      0x421C0060U, 0x9U, 0x421C81F8U, 0x0U
#define IOMUXC_PIO2_24_HSP__XBAR_0_INOUT24                                                    0x421C0060U, 0xAU, 0x421C8348U, 0x0U
#define IOMUXC_PIO2_24_HSP__XBAR_1_INOUT24                                                    0x421C0060U, 0xBU, 0x421C83B8U, 0x0U

#define IOMUXC_PIO2_25_HSP__GPIO_0_GPIO25                                                     0x421C0064U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_HSP__LPI2C_1_SCL                                                       0x421C0064U, 0x1U, 0x421C81D4U, 0x1U
#define IOMUXC_PIO2_25_HSP__FLEXIO_0_FXIO_D25                                                 0x421C0064U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_HSP__I3C_SCL                                                           0x421C0064U, 0x3U, 0x421C81C4U, 0x0U
#define IOMUXC_PIO2_25_HSP__EFLEXPWM_1_PWM_B1                                                 0x421C0064U, 0x4U, 0x421C8164U, 0x0U
#define IOMUXC_PIO2_25_AUDIO__SPDIF_OUT                                                       0x421C0064U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_AUDIO__SAI_1_TX_DATA1                                                  0x421C0064U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_MEDIA__DCIF_VSYNC                                                      0x421C0064U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_HSP__FLEXCAN_1_CAN_TX                                                  0x421C0064U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_25_HSP__LPSPI_1_SCK                                                       0x421C0064U, 0x9U, 0x421C8208U, 0x0U
#define IOMUXC_PIO2_25_HSP__XBAR_0_INOUT25                                                    0x421C0064U, 0xAU, 0x421C834CU, 0x0U
#define IOMUXC_PIO2_25_HSP__XBAR_1_INOUT25                                                    0x421C0064U, 0xBU, 0x421C83BCU, 0x0U

#define IOMUXC_PIO2_26_HSP__GPIO_0_GPIO26                                                     0x421C0068U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_26_HSP__FLEXIO_0_FXIO_D26                                                 0x421C0068U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_26_HSP__I3C_PUR                                                           0x421C0068U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_26_HSP__EFLEXPWM_1_PWM_A0                                                 0x421C0068U, 0x4U, 0x421C8150U, 0x0U
#define IOMUXC_PIO2_26_AUDIO__MQS_MQS_LEFT                                                    0x421C0068U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_26_AUDIO__SAI_1_RX_DATA1                                                  0x421C0068U, 0x6U, 0x421C8018U, 0x0U
#define IOMUXC_PIO2_26_MEDIA__DCIF_DE                                                         0x421C0068U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_26_HSP__FLEXCAN_1_CAN_RX                                                  0x421C0068U, 0x8U, 0x421C8110U, 0x1U
#define IOMUXC_PIO2_26_HSP__LPSPI_1_SIN                                                       0x421C0068U, 0x9U, 0x421C820CU, 0x0U
#define IOMUXC_PIO2_26_HSP__XBAR_0_INOUT26                                                    0x421C0068U, 0xAU, 0x421C8350U, 0x0U
#define IOMUXC_PIO2_26_HSP__XBAR_1_INOUT26                                                    0x421C0068U, 0xBU, 0x421C83C0U, 0x0U

#define IOMUXC_PIO2_27_HSP__GPIO_0_GPIO27                                                     0x421C006CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_HSP__FLEXIO_0_FXIO_D27                                                 0x421C006CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_COMM__CCM_CLKREF_25M                                                   0x421C006CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_HSP__EFLEXPWM_1_PWM_B0                                                 0x421C006CU, 0x4U, 0x421C8160U, 0x0U
#define IOMUXC_PIO2_27_AUDIO__MQS_MQS_RIGHT                                                   0x421C006CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_COMM__USBFS_VBUS_GPIO                                                  0x421C006CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_MEDIA__DCIF_PIXEL_CLK                                                  0x421C006CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO2_27_HSP__LPSPI_1_SOUT                                                      0x421C006CU, 0x9U, 0x421C8210U, 0x0U
#define IOMUXC_PIO2_27_HSP__XBAR_0_INOUT27                                                    0x421C006CU, 0xAU, 0x421C8354U, 0x0U
#define IOMUXC_PIO2_27_HSP__XBAR_1_INOUT27                                                    0x421C006CU, 0xBU, 0x421C83C4U, 0x0U

#define IOMUXC_PIO3_0_HSP__GPIO_1_GPIO0                                                       0x421C0080U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_0_COMM__ENET_QOS_TX_CLK_IO                                                0x421C0080U, 0x1U, 0x421C8050U, 0x0U
#define IOMUXC_PIO3_0_HSP__FLEXIO_1_FXIO_D00                                                  0x421C0080U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_0_MEDIA__CSI_DATA00                                                       0x421C0080U, 0x4U, 0x421C8414U, 0x0U
#define IOMUXC_PIO3_0_MAIN__AHB_SRAMC_SRAMC_ADDR00                                            0x421C0080U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_0_MEDIA__DCIF_DATA00                                                      0x421C0080U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_0_MEDIA__DCIF_DBI_AB_DATA00                                               0x421C0080U, 0x7U, 0x421C8460U, 0x0U
#define IOMUXC_PIO3_0_HSP__EFLEXPWM_1_PWM_A0                                                  0x421C0080U, 0x8U, 0x421C8150U, 0x1U
#define IOMUXC_PIO3_0_COMM__ENET_QOS_REF_CLK1                                                 0x421C0080U, 0x9U, 0x421C8048U, 0x0U
#define IOMUXC_PIO3_0_HSP__XBAR_0_INOUT00                                                     0x421C0080U, 0xAU, 0x421C82E8U, 0x1U
#define IOMUXC_PIO3_0_HSP__XBAR_1_INOUT00                                                     0x421C0080U, 0xBU, 0x421C8358U, 0x1U

#define IOMUXC_PIO3_1_HSP__GPIO_1_GPIO1                                                       0x421C0084U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_1_COMM__ENET_QOS_TX_DATA0                                                 0x421C0084U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_1_HSP__FLEXIO_1_FXIO_D01                                                  0x421C0084U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_1_MEDIA__CSI_DATA01                                                       0x421C0084U, 0x4U, 0x421C8418U, 0x0U
#define IOMUXC_PIO3_1_MAIN__AHB_SRAMC_SRAMC_ADDR01                                            0x421C0084U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_1_MEDIA__DCIF_DATA01                                                      0x421C0084U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_1_MEDIA__DCIF_DBI_AB_DATA01                                               0x421C0084U, 0x7U, 0x421C8464U, 0x0U
#define IOMUXC_PIO3_1_HSP__EFLEXPWM_1_PWM_B0                                                  0x421C0084U, 0x8U, 0x421C8160U, 0x1U
#define IOMUXC_PIO3_1_HSP__XBAR_0_INOUT01                                                     0x421C0084U, 0xAU, 0x421C82ECU, 0x1U
#define IOMUXC_PIO3_1_HSP__XBAR_1_INOUT01                                                     0x421C0084U, 0xBU, 0x421C835CU, 0x1U

#define IOMUXC_PIO3_2_HSP__GPIO_1_GPIO2                                                       0x421C0088U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_COMM__ENET_QOS_TX_DATA1                                                 0x421C0088U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_HSP__FLEXIO_1_FXIO_D02                                                  0x421C0088U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_COMM__TENBASET_PHY0_TX                                                  0x421C0088U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_MEDIA__CSI_DATA02                                                       0x421C0088U, 0x4U, 0x421C841CU, 0x0U
#define IOMUXC_PIO3_2_MAIN__AHB_SRAMC_SRAMC_ADDR02                                            0x421C0088U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_MEDIA__DCIF_DATA02                                                      0x421C0088U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_2_MEDIA__DCIF_DBI_AB_DATA02                                               0x421C0088U, 0x7U, 0x421C8468U, 0x0U
#define IOMUXC_PIO3_2_HSP__EFLEXPWM_1_PWM_A1                                                  0x421C0088U, 0x8U, 0x421C8154U, 0x1U
#define IOMUXC_PIO3_2_HSP__LPUART_0_TXD                                                       0x421C0088U, 0x9U, 0x421C8268U, 0x1U
#define IOMUXC_PIO3_2_HSP__XBAR_0_INOUT02                                                     0x421C0088U, 0xAU, 0x421C82F0U, 0x1U
#define IOMUXC_PIO3_2_HSP__XBAR_1_INOUT02                                                     0x421C0088U, 0xBU, 0x421C8360U, 0x1U

#define IOMUXC_PIO3_3_HSP__GPIO_1_GPIO3                                                       0x421C008CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_3_COMM__ENET_QOS_TX_EN                                                    0x421C008CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_3_HSP__FLEXIO_1_FXIO_D03                                                  0x421C008CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_3_MAIN__XSPI_0_INTA                                                       0x421C008CU, 0x3U, 0x421C8410U, 0x1U
#define IOMUXC_PIO3_3_MEDIA__CSI_DATA03                                                       0x421C008CU, 0x4U, 0x421C8420U, 0x0U
#define IOMUXC_PIO3_3_MAIN__AHB_SRAMC_SRAMC_ADDR03                                            0x421C008CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_3_MEDIA__DCIF_DATA03                                                      0x421C008CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_3_MEDIA__DCIF_DBI_AB_DATA03                                               0x421C008CU, 0x7U, 0x421C846CU, 0x0U
#define IOMUXC_PIO3_3_HSP__EFLEXPWM_1_PWM_B1                                                  0x421C008CU, 0x8U, 0x421C8164U, 0x1U
#define IOMUXC_PIO3_3_HSP__LPUART_0_RXD                                                       0x421C008CU, 0x9U, 0x421C8264U, 0x1U
#define IOMUXC_PIO3_3_HSP__XBAR_0_INOUT03                                                     0x421C008CU, 0xAU, 0x421C82F4U, 0x1U
#define IOMUXC_PIO3_3_HSP__XBAR_1_INOUT03                                                     0x421C008CU, 0xBU, 0x421C8364U, 0x1U

#define IOMUXC_PIO3_4_HSP__GPIO_1_GPIO4                                                       0x421C0090U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_4_COMM__ENET_QOS_RX_DATA0                                                 0x421C0090U, 0x1U, 0x421C8060U, 0x0U
#define IOMUXC_PIO3_4_HSP__FLEXIO_1_FXIO_D04                                                  0x421C0090U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_4_AUDIO__MICFIL_PDM_CLK                                                   0x421C0090U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_4_MEDIA__CSI_DATA04                                                       0x421C0090U, 0x4U, 0x421C8424U, 0x0U
#define IOMUXC_PIO3_4_MAIN__AHB_SRAMC_SRAMC_ADDR04                                            0x421C0090U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_4_MEDIA__DCIF_DATA04                                                      0x421C0090U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_4_MEDIA__DCIF_DBI_AB_DATA04                                               0x421C0090U, 0x7U, 0x421C8470U, 0x0U
#define IOMUXC_PIO3_4_HSP__EFLEXPWM_1_PWM_A2                                                  0x421C0090U, 0x8U, 0x421C8158U, 0x1U
#define IOMUXC_PIO3_4_HSP__LPUART_0_CTS_B                                                     0x421C0090U, 0x9U, 0x421C8260U, 0x1U
#define IOMUXC_PIO3_4_HSP__XBAR_0_INOUT04                                                     0x421C0090U, 0xAU, 0x421C82F8U, 0x1U
#define IOMUXC_PIO3_4_HSP__XBAR_1_INOUT04                                                     0x421C0090U, 0xBU, 0x421C8368U, 0x1U

#define IOMUXC_PIO3_5_HSP__GPIO_1_GPIO5                                                       0x421C0094U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_5_COMM__ENET_QOS_RX_DATA1                                                 0x421C0094U, 0x1U, 0x421C8064U, 0x0U
#define IOMUXC_PIO3_5_HSP__FLEXIO_1_FXIO_D05                                                  0x421C0094U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_5_AUDIO__MICFIL_PDM_DATA45                                                0x421C0094U, 0x3U, 0x421C8008U, 0x1U
#define IOMUXC_PIO3_5_MEDIA__CSI_DATA05                                                       0x421C0094U, 0x4U, 0x421C8428U, 0x0U
#define IOMUXC_PIO3_5_MAIN__AHB_SRAMC_SRAMC_ADDR05                                            0x421C0094U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_5_MEDIA__DCIF_DATA05                                                      0x421C0094U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_5_MEDIA__DCIF_DBI_AB_DATA05                                               0x421C0094U, 0x7U, 0x421C8474U, 0x0U
#define IOMUXC_PIO3_5_HSP__EFLEXPWM_1_PWM_B2                                                  0x421C0094U, 0x8U, 0x421C8168U, 0x1U
#define IOMUXC_PIO3_5_HSP__LPUART_0_RTS_B                                                     0x421C0094U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_5_HSP__XBAR_0_INOUT05                                                     0x421C0094U, 0xAU, 0x421C82FCU, 0x1U
#define IOMUXC_PIO3_5_HSP__XBAR_1_INOUT05                                                     0x421C0094U, 0xBU, 0x421C836CU, 0x1U

#define IOMUXC_PIO3_6_HSP__GPIO_1_GPIO6                                                       0x421C0098U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_6_COMM__ENET_QOS_CRS                                                      0x421C0098U, 0x1U, 0x421C805CU, 0x0U
#define IOMUXC_PIO3_6_HSP__FLEXIO_1_FXIO_D06                                                  0x421C0098U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_6_AUDIO__MICFIL_PDM_DATA23                                                0x421C0098U, 0x3U, 0x421C8004U, 0x1U
#define IOMUXC_PIO3_6_MEDIA__CSI_DATA06                                                       0x421C0098U, 0x4U, 0x421C842CU, 0x0U
#define IOMUXC_PIO3_6_MAIN__AHB_SRAMC_SRAMC_ADDR06                                            0x421C0098U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_6_MEDIA__DCIF_DATA06                                                      0x421C0098U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_6_MEDIA__DCIF_DBI_AB_DATA06                                               0x421C0098U, 0x7U, 0x421C8478U, 0x0U
#define IOMUXC_PIO3_6_HSP__EFLEXPWM_1_PWM_A3                                                  0x421C0098U, 0x8U, 0x421C815CU, 0x1U
#define IOMUXC_PIO3_6_HSP__LPUART_1_CTS_B                                                     0x421C0098U, 0x9U, 0x421C826CU, 0x1U
#define IOMUXC_PIO3_6_HSP__XBAR_0_INOUT06                                                     0x421C0098U, 0xAU, 0x421C8300U, 0x1U
#define IOMUXC_PIO3_6_HSP__XBAR_1_INOUT06                                                     0x421C0098U, 0xBU, 0x421C8370U, 0x1U

#define IOMUXC_PIO3_7_HSP__GPIO_1_GPIO7                                                       0x421C009CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_7_COMM__ENET_QOS_RX_ER                                                    0x421C009CU, 0x1U, 0x421C8074U, 0x0U
#define IOMUXC_PIO3_7_HSP__FLEXIO_1_FXIO_D07                                                  0x421C009CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_7_AUDIO__MICFIL_PDM_DATA01                                                0x421C009CU, 0x3U, 0x421C8000U, 0x1U
#define IOMUXC_PIO3_7_MEDIA__CSI_DATA07                                                       0x421C009CU, 0x4U, 0x421C8430U, 0x0U
#define IOMUXC_PIO3_7_MAIN__AHB_SRAMC_SRAMC_ADDR07                                            0x421C009CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_7_MEDIA__DCIF_DATA07                                                      0x421C009CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_7_MEDIA__DCIF_DBI_AB_DATA07                                               0x421C009CU, 0x7U, 0x421C847CU, 0x0U
#define IOMUXC_PIO3_7_HSP__EFLEXPWM_1_PWM_B3                                                  0x421C009CU, 0x8U, 0x421C816CU, 0x1U
#define IOMUXC_PIO3_7_HSP__LPUART_1_RTS_B                                                     0x421C009CU, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_7_HSP__XBAR_0_INOUT07                                                     0x421C009CU, 0xAU, 0x421C8304U, 0x1U
#define IOMUXC_PIO3_7_HSP__XBAR_1_INOUT07                                                     0x421C009CU, 0xBU, 0x421C8374U, 0x1U

#define IOMUXC_PIO3_8_HSP__GPIO_1_GPIO8                                                       0x421C00A0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_8_COMM__ENET_QOS_MDIO                                                     0x421C00A0U, 0x1U, 0x421C8054U, 0x0U
#define IOMUXC_PIO3_8_HSP__FLEXIO_1_FXIO_D08                                                  0x421C00A0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_8_COMM__TENBASET_PHY0_ED                                                  0x421C00A0U, 0x3U, 0x421C80D4U, 0x0U
#define IOMUXC_PIO3_8_MEDIA__CSI_DATA08                                                       0x421C00A0U, 0x4U, 0x421C8434U, 0x0U
#define IOMUXC_PIO3_8_MAIN__AHB_SRAMC_SRAMC_ADDR08                                            0x421C00A0U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_8_MEDIA__DCIF_DATA08                                                      0x421C00A0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_8_MEDIA__DCIF_DBI_AB_DATA08                                               0x421C00A0U, 0x7U, 0x421C8480U, 0x0U
#define IOMUXC_PIO3_8_HSP__LPI2C_1_SDA                                                        0x421C00A0U, 0x8U, 0x421C81D8U, 0x2U
#define IOMUXC_PIO3_8_HSP__LPUART_1_TXD                                                       0x421C00A0U, 0x9U, 0x421C8274U, 0x1U
#define IOMUXC_PIO3_8_HSP__XBAR_0_INOUT08                                                     0x421C00A0U, 0xAU, 0x421C8308U, 0x1U
#define IOMUXC_PIO3_8_HSP__XBAR_1_INOUT08                                                     0x421C00A0U, 0xBU, 0x421C8378U, 0x1U
#define IOMUXC_PIO3_8_HSP__EFLEXPWM_2_PWM_A0                                                  0x421C00A0U, 0xCU, 0x421C8174U, 0x0U

#define IOMUXC_PIO3_9_HSP__GPIO_1_GPIO9                                                       0x421C00A4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_9_COMM__ENET_QOS_MDC                                                      0x421C00A4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_9_HSP__FLEXIO_1_FXIO_D09                                                  0x421C00A4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_9_COMM__TENBASET_PHY0_RX                                                  0x421C00A4U, 0x3U, 0x421C80D8U, 0x0U
#define IOMUXC_PIO3_9_MEDIA__CSI_DATA09                                                       0x421C00A4U, 0x4U, 0x421C8438U, 0x0U
#define IOMUXC_PIO3_9_MAIN__AHB_SRAMC_SRAMC_ADDR09                                            0x421C00A4U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_9_MEDIA__DCIF_DATA09                                                      0x421C00A4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_9_MEDIA__DCIF_DBI_AB_DATA09                                               0x421C00A4U, 0x7U, 0x421C8484U, 0x0U
#define IOMUXC_PIO3_9_HSP__LPI2C_1_SCL                                                        0x421C00A4U, 0x8U, 0x421C81D4U, 0x2U
#define IOMUXC_PIO3_9_HSP__LPUART_1_RXD                                                       0x421C00A4U, 0x9U, 0x421C8270U, 0x1U
#define IOMUXC_PIO3_9_HSP__XBAR_0_INOUT09                                                     0x421C00A4U, 0xAU, 0x421C830CU, 0x1U
#define IOMUXC_PIO3_9_HSP__XBAR_1_INOUT09                                                     0x421C00A4U, 0xBU, 0x421C837CU, 0x1U
#define IOMUXC_PIO3_9_HSP__EFLEXPWM_2_PWM_B0                                                  0x421C00A4U, 0xCU, 0x421C8184U, 0x0U

#define IOMUXC_PIO3_10_HSP__GPIO_1_GPIO10                                                     0x421C00A8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_10_COMM__ENET_QOS_TX_DATA2                                                0x421C00A8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_10_HSP__FLEXIO_1_FXIO_D10                                                 0x421C00A8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_10_AUDIO__SAI_1_MCLK                                                      0x421C00A8U, 0x3U, 0x421C800CU, 0x2U
#define IOMUXC_PIO3_10_MEDIA__CSI_DATA10                                                      0x421C00A8U, 0x4U, 0x421C843CU, 0x0U
#define IOMUXC_PIO3_10_MAIN__AHB_SRAMC_SRAMC_ADDR10                                           0x421C00A8U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_10_MEDIA__DCIF_DATA10                                                     0x421C00A8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_10_MEDIA__DCIF_DBI_AB_DATA10                                              0x421C00A8U, 0x7U, 0x421C8488U, 0x0U
#define IOMUXC_PIO3_10_HSP__LPSPI_1_PCS3                                                      0x421C00A8U, 0x8U, 0x421C8204U, 0x1U
#define IOMUXC_PIO3_10_HSP__LPUART_2_CTS_B                                                    0x421C00A8U, 0x9U, 0x421C8278U, 0x1U
#define IOMUXC_PIO3_10_HSP__XBAR_0_INOUT10                                                    0x421C00A8U, 0xAU, 0x421C8310U, 0x1U
#define IOMUXC_PIO3_10_HSP__XBAR_1_INOUT10                                                    0x421C00A8U, 0xBU, 0x421C8380U, 0x1U
#define IOMUXC_PIO3_10_HSP__EFLEXPWM_2_PWM_A1                                                 0x421C00A8U, 0xCU, 0x421C8178U, 0x0U

#define IOMUXC_PIO3_11_HSP__GPIO_1_GPIO11                                                     0x421C00ACU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_COMM__ENET_QOS_TX_DATA3                                                0x421C00ACU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_HSP__FLEXIO_1_FXIO_D11                                                 0x421C00ACU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_AUDIO__SAI_1_TX_BCLK                                                   0x421C00ACU, 0x3U, 0x421C8020U, 0x1U
#define IOMUXC_PIO3_11_MEDIA__CSI_DATA11                                                      0x421C00ACU, 0x4U, 0x421C8440U, 0x0U
#define IOMUXC_PIO3_11_MAIN__AHB_SRAMC_SRAMC_ADDR11                                           0x421C00ACU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_MEDIA__DCIF_DATA11                                                     0x421C00ACU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_MEDIA__DCIF_DBI_AB_DATA11                                              0x421C00ACU, 0x7U, 0x421C848CU, 0x0U
#define IOMUXC_PIO3_11_HSP__LPSPI_1_PCS2                                                      0x421C00ACU, 0x8U, 0x421C8200U, 0x1U
#define IOMUXC_PIO3_11_HSP__LPUART_2_RTS_B                                                    0x421C00ACU, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_11_HSP__XBAR_0_INOUT11                                                    0x421C00ACU, 0xAU, 0x421C8314U, 0x1U
#define IOMUXC_PIO3_11_HSP__XBAR_1_INOUT11                                                    0x421C00ACU, 0xBU, 0x421C8384U, 0x1U
#define IOMUXC_PIO3_11_HSP__EFLEXPWM_2_PWM_B1                                                 0x421C00ACU, 0xCU, 0x421C8188U, 0x0U

#define IOMUXC_PIO3_12_HSP__GPIO_1_GPIO12                                                     0x421C00B0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_12_COMM__ENET_QOS_TX_ER                                                   0x421C00B0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_12_HSP__FLEXIO_1_FXIO_D12                                                 0x421C00B0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_12_AUDIO__SAI_1_TX_SYNC                                                   0x421C00B0U, 0x3U, 0x421C8024U, 0x1U
#define IOMUXC_PIO3_12_MEDIA__CSI_DATA12                                                      0x421C00B0U, 0x4U, 0x421C8444U, 0x0U
#define IOMUXC_PIO3_12_MAIN__AHB_SRAMC_SRAMC_ADDR12                                           0x421C00B0U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_12_MEDIA__DCIF_DATA12                                                     0x421C00B0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_12_MEDIA__DCIF_DBI_AB_DATA12                                              0x421C00B0U, 0x7U, 0x421C8490U, 0x0U
#define IOMUXC_PIO3_12_HSP__LPSPI_1_PCS1                                                      0x421C00B0U, 0x8U, 0x421C81FCU, 0x1U
#define IOMUXC_PIO3_12_HSP__LPUART_2_TXD                                                      0x421C00B0U, 0x9U, 0x421C8280U, 0x1U
#define IOMUXC_PIO3_12_HSP__XBAR_0_INOUT12                                                    0x421C00B0U, 0xAU, 0x421C8318U, 0x1U
#define IOMUXC_PIO3_12_HSP__XBAR_1_INOUT12                                                    0x421C00B0U, 0xBU, 0x421C8388U, 0x1U
#define IOMUXC_PIO3_12_HSP__EFLEXPWM_2_PWM_A3                                                 0x421C00B0U, 0xCU, 0x421C8180U, 0x0U

#define IOMUXC_PIO3_13_HSP__GPIO_1_GPIO13                                                     0x421C00B4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_13_COMM__ENET_QOS_RX_CLK                                                  0x421C00B4U, 0x1U, 0x421C804CU, 0x0U
#define IOMUXC_PIO3_13_HSP__FLEXIO_1_FXIO_D13                                                 0x421C00B4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_13_AUDIO__SAI_1_TX_DATA0                                                  0x421C00B4U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_13_MEDIA__CSI_DATA13                                                      0x421C00B4U, 0x4U, 0x421C8448U, 0x0U
#define IOMUXC_PIO3_13_MAIN__AHB_SRAMC_SRAMC_ADDR13                                           0x421C00B4U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_13_MEDIA__DCIF_DATA13                                                     0x421C00B4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_13_MEDIA__DCIF_DBI_AB_DATA13                                              0x421C00B4U, 0x7U, 0x421C8494U, 0x0U
#define IOMUXC_PIO3_13_HSP__LPSPI_1_PCS0                                                      0x421C00B4U, 0x8U, 0x421C81F8U, 0x1U
#define IOMUXC_PIO3_13_HSP__LPUART_2_RXD                                                      0x421C00B4U, 0x9U, 0x421C827CU, 0x1U
#define IOMUXC_PIO3_13_HSP__XBAR_0_INOUT13                                                    0x421C00B4U, 0xAU, 0x421C831CU, 0x1U
#define IOMUXC_PIO3_13_HSP__XBAR_1_INOUT13                                                    0x421C00B4U, 0xBU, 0x421C838CU, 0x1U
#define IOMUXC_PIO3_13_HSP__EFLEXPWM_2_PWM_B3                                                 0x421C00B4U, 0xCU, 0x421C8190U, 0x0U

#define IOMUXC_PIO3_14_HSP__GPIO_1_GPIO14                                                     0x421C00B8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_14_COMM__ENET_QOS_RX_DATA2                                                0x421C00B8U, 0x1U, 0x421C8068U, 0x0U
#define IOMUXC_PIO3_14_HSP__FLEXIO_1_FXIO_D14                                                 0x421C00B8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_14_AUDIO__SAI_1_RX_DATA0                                                  0x421C00B8U, 0x3U, 0x421C8014U, 0x1U
#define IOMUXC_PIO3_14_MEDIA__CSI_DATA14                                                      0x421C00B8U, 0x4U, 0x421C844CU, 0x0U
#define IOMUXC_PIO3_14_MAIN__AHB_SRAMC_SRAMC_ADDR14                                           0x421C00B8U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_14_MEDIA__DCIF_DATA14                                                     0x421C00B8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_14_MEDIA__DCIF_DBI_AB_DATA14                                              0x421C00B8U, 0x7U, 0x421C8498U, 0x0U
#define IOMUXC_PIO3_14_HSP__LPSPI_1_SCK                                                       0x421C00B8U, 0x8U, 0x421C8208U, 0x1U
#define IOMUXC_PIO3_14_HSP__LPUART_3_CTS_B                                                    0x421C00B8U, 0x9U, 0x421C8284U, 0x1U
#define IOMUXC_PIO3_14_HSP__XBAR_0_INOUT14                                                    0x421C00B8U, 0xAU, 0x421C8320U, 0x1U
#define IOMUXC_PIO3_14_HSP__XBAR_1_INOUT14                                                    0x421C00B8U, 0xBU, 0x421C8390U, 0x1U

#define IOMUXC_PIO3_15_HSP__GPIO_1_GPIO15                                                     0x421C00BCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_15_COMM__ENET_QOS_RX_DATA3                                                0x421C00BCU, 0x1U, 0x421C806CU, 0x0U
#define IOMUXC_PIO3_15_HSP__FLEXIO_1_FXIO_D15                                                 0x421C00BCU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_15_AUDIO__SAI_1_RX_BCLK                                                   0x421C00BCU, 0x3U, 0x421C8010U, 0x1U
#define IOMUXC_PIO3_15_MEDIA__CSI_DATA15                                                      0x421C00BCU, 0x4U, 0x421C8450U, 0x0U
#define IOMUXC_PIO3_15_MAIN__AHB_SRAMC_SRAMC_ADDR15                                           0x421C00BCU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_15_MEDIA__DCIF_DATA15                                                     0x421C00BCU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_15_MEDIA__DCIF_DBI_AB_DATA15                                              0x421C00BCU, 0x7U, 0x421C849CU, 0x0U
#define IOMUXC_PIO3_15_HSP__LPSPI_1_SOUT                                                      0x421C00BCU, 0x8U, 0x421C8210U, 0x1U
#define IOMUXC_PIO3_15_HSP__LPUART_3_RTS_B                                                    0x421C00BCU, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_15_HSP__XBAR_0_INOUT15                                                    0x421C00BCU, 0xAU, 0x421C8324U, 0x1U
#define IOMUXC_PIO3_15_HSP__XBAR_1_INOUT15                                                    0x421C00BCU, 0xBU, 0x421C8394U, 0x1U

#define IOMUXC_PIO3_16_HSP__GPIO_1_GPIO16                                                     0x421C00C0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_COMM__ENET_QOS_RX_EN                                                   0x421C00C0U, 0x1U, 0x421C8070U, 0x0U
#define IOMUXC_PIO3_16_HSP__FLEXIO_1_FXIO_D16                                                 0x421C00C0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_AUDIO__SAI_1_RX_SYNC                                                   0x421C00C0U, 0x3U, 0x421C801CU, 0x1U
#define IOMUXC_PIO3_16_MEDIA__CSI_MCLK                                                        0x421C00C0U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_MAIN__AHB_SRAMC_SRAMC_ADDR16                                           0x421C00C0U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_MEDIA__DCIF_DATA16                                                     0x421C00C0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_MEDIA__DCIF_DBI_AB_CSX                                                 0x421C00C0U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_16_HSP__LPSPI_1_SIN                                                       0x421C00C0U, 0x8U, 0x421C820CU, 0x1U
#define IOMUXC_PIO3_16_HSP__LPUART_3_TXD                                                      0x421C00C0U, 0x9U, 0x421C828CU, 0x1U
#define IOMUXC_PIO3_16_HSP__XBAR_0_INOUT16                                                    0x421C00C0U, 0xAU, 0x421C8328U, 0x1U
#define IOMUXC_PIO3_16_HSP__XBAR_1_INOUT16                                                    0x421C00C0U, 0xBU, 0x421C8398U, 0x1U

#define IOMUXC_PIO3_17_HSP__GPIO_1_GPIO17                                                     0x421C00C4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_COMM__ENET_QOS_COL                                                     0x421C00C4U, 0x1U, 0x421C8058U, 0x0U
#define IOMUXC_PIO3_17_HSP__FLEXIO_1_FXIO_D17                                                 0x421C00C4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_AUDIO__SAI_1_TX_DATA1                                                  0x421C00C4U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_MEDIA__CSI_HSYNC                                                       0x421C00C4U, 0x4U, 0x421C8454U, 0x0U
#define IOMUXC_PIO3_17_MAIN__AHB_SRAMC_SRAMC_ADVB                                             0x421C00C4U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_MEDIA__DCIF_DATA17                                                     0x421C00C4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_MEDIA__DCIF_DBI_AB_DCS                                                 0x421C00C4U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_17_HSP__LPSPI_0_PCS3                                                      0x421C00C4U, 0x8U, 0x421C81E8U, 0x1U
#define IOMUXC_PIO3_17_HSP__LPUART_3_RXD                                                      0x421C00C4U, 0x9U, 0x421C8288U, 0x1U
#define IOMUXC_PIO3_17_HSP__XBAR_0_INOUT17                                                    0x421C00C4U, 0xAU, 0x421C832CU, 0x1U
#define IOMUXC_PIO3_17_HSP__XBAR_1_INOUT17                                                    0x421C00C4U, 0xBU, 0x421C839CU, 0x1U
#define IOMUXC_PIO3_17_AUDIO__MQS_MQS_LEFT                                                    0x421C00C4U, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO3_18_HSP__GPIO_1_GPIO18                                                     0x421C00C8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_WAKE__EWM_OUT_B                                                        0x421C00C8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_HSP__FLEXIO_1_FXIO_D18                                                 0x421C00C8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_AUDIO__SAI_1_RX_DATA1                                                  0x421C00C8U, 0x3U, 0x421C8018U, 0x1U
#define IOMUXC_PIO3_18_MEDIA__CSI_VSYNC                                                       0x421C00C8U, 0x4U, 0x421C845CU, 0x0U
#define IOMUXC_PIO3_18_MAIN__AHB_SRAMC_SRAMC_CS0                                              0x421C00C8U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_MEDIA__DCIF_DATA18                                                     0x421C00C8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_MEDIA__DCIF_DBI_B_RDX                                                  0x421C00C8U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_HSP__LPSPI_0_PCS2                                                      0x421C00C8U, 0x8U, 0x421C81E4U, 0x1U
#define IOMUXC_PIO3_18_MEDIA__DCIF_DBI_A_E                                                    0x421C00C8U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_18_HSP__XBAR_0_INOUT18                                                    0x421C00C8U, 0xAU, 0x421C8330U, 0x1U
#define IOMUXC_PIO3_18_HSP__XBAR_1_INOUT18                                                    0x421C00C8U, 0xBU, 0x421C83A0U, 0x1U
#define IOMUXC_PIO3_18_AUDIO__MQS_MQS_RIGHT                                                   0x421C00C8U, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO3_19_HSP__GPIO_1_GPIO19                                                     0x421C00CCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_HSP__FLEXIO_1_FXIO_D19                                                 0x421C00CCU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_COMM__CCM_CLKREF_25M                                                   0x421C00CCU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_MEDIA__CSI_PIXCLK                                                      0x421C00CCU, 0x4U, 0x421C8458U, 0x0U
#define IOMUXC_PIO3_19_MAIN__AHB_SRAMC_SRAMC_CS1                                              0x421C00CCU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_MEDIA__DCIF_DATA19                                                     0x421C00CCU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_MEDIA__DCIF_DBI_A_RWX_OR_B_WRX                                         0x421C00CCU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_19_HSP__LPSPI_0_PCS1                                                      0x421C00CCU, 0x8U, 0x421C81E0U, 0x1U
#define IOMUXC_PIO3_19_AUDIO__MICFIL_PDM_DATA45                                               0x421C00CCU, 0x9U, 0x421C8008U, 0x2U
#define IOMUXC_PIO3_19_HSP__XBAR_0_INOUT19                                                    0x421C00CCU, 0xAU, 0x421C8334U, 0x1U
#define IOMUXC_PIO3_19_HSP__XBAR_1_INOUT19                                                    0x421C00CCU, 0xBU, 0x421C83A4U, 0x1U

#define IOMUXC_PIO3_20_HSP__GPIO_1_GPIO20                                                     0x421C00D0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_20_HSP__FLEXIO_1_FXIO_D20                                                 0x421C00D0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_20_SYSCON__FREQME_CLK_OUT                                                 0x421C00D0U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_20_MEDIA__CSI_FIELD                                                       0x421C00D0U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_20_MAIN__AHB_SRAMC_SRAMC_WP0                                              0x421C00D0U, 0x5U, 0x421C8408U, 0x1U
#define IOMUXC_PIO3_20_MEDIA__DCIF_DATA20                                                     0x421C00D0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_20_HSP__LPI2C_0_SCL                                                       0x421C00D0U, 0x7U, 0x421C81CCU, 0x2U
#define IOMUXC_PIO3_20_HSP__LPSPI_0_SCK                                                       0x421C00D0U, 0x8U, 0x421C81ECU, 0x1U
#define IOMUXC_PIO3_20_AUDIO__MICFIL_PDM_DATA23                                               0x421C00D0U, 0x9U, 0x421C8004U, 0x2U
#define IOMUXC_PIO3_20_HSP__XBAR_0_INOUT20                                                    0x421C00D0U, 0xAU, 0x421C8338U, 0x1U
#define IOMUXC_PIO3_20_HSP__XBAR_1_INOUT20                                                    0x421C00D0U, 0xBU, 0x421C83A8U, 0x1U

#define IOMUXC_PIO3_21_HSP__GPIO_1_GPIO21                                                     0x421C00D4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_21_HSP__FLEXIO_1_FXIO_D21                                                 0x421C00D4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_21_MEDIA__FREQME_CLK_OUT                                                  0x421C00D4U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_21_COMM__USBHS_ID                                                         0x421C00D4U, 0x4U, 0x421C80ACU, 0x1U
#define IOMUXC_PIO3_21_MAIN__AHB_SRAMC_SRAMC_WP1                                              0x421C00D4U, 0x5U, 0x421C840CU, 0x1U
#define IOMUXC_PIO3_21_MEDIA__DCIF_DATA21                                                     0x421C00D4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_21_HSP__LPI2C_0_SDA                                                       0x421C00D4U, 0x7U, 0x421C81D0U, 0x2U
#define IOMUXC_PIO3_21_HSP__LPSPI_0_SOUT                                                      0x421C00D4U, 0x8U, 0x421C81F4U, 0x1U
#define IOMUXC_PIO3_21_AUDIO__MICFIL_PDM_DATA01                                               0x421C00D4U, 0x9U, 0x421C8000U, 0x2U
#define IOMUXC_PIO3_21_HSP__XBAR_0_INOUT21                                                    0x421C00D4U, 0xAU, 0x421C833CU, 0x1U
#define IOMUXC_PIO3_21_HSP__XBAR_1_INOUT21                                                    0x421C00D4U, 0xBU, 0x421C83ACU, 0x1U
#define IOMUXC_PIO3_21_HSP__EFLEXPWM_2_PWM_X0                                                 0x421C00D4U, 0xCU, 0x421C8194U, 0x0U

#define IOMUXC_PIO3_22_HSP__GPIO_1_GPIO22                                                     0x421C00D8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_HSP__FLEXIO_1_FXIO_D22                                                 0x421C00D8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_COMM__FREQME_CLK_OUT                                                   0x421C00D8U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_COMM__USDHC_1_CD_B                                                     0x421C00D8U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_MEDIA__DCIF_DATA22                                                     0x421C00D8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_HSP__FLEXCAN_2_CAN_TX                                                  0x421C00D8U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_HSP__LPSPI_0_SIN                                                       0x421C00D8U, 0x8U, 0x421C81F0U, 0x1U
#define IOMUXC_PIO3_22_AUDIO__MICFIL_PDM_CLK                                                  0x421C00D8U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_22_HSP__XBAR_0_INOUT22                                                    0x421C00D8U, 0xAU, 0x421C8340U, 0x1U
#define IOMUXC_PIO3_22_HSP__XBAR_1_INOUT22                                                    0x421C00D8U, 0xBU, 0x421C83B0U, 0x1U
#define IOMUXC_PIO3_22_HSP__EFLEXPWM_2_PWM_X1                                                 0x421C00D8U, 0xCU, 0x421C8198U, 0x0U

#define IOMUXC_PIO3_23_HSP__GPIO_1_GPIO23                                                     0x421C00DCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_HSP__FLEXIO_1_FXIO_D23                                                 0x421C00DCU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_MAIN__TRACE_SWO                                                        0x421C00DCU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_COMM__USBHS_PWR                                                        0x421C00DCU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_COMM__USDHC_1_RESET_B                                                  0x421C00DCU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_MEDIA__DCIF_DATA23                                                     0x421C00DCU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_23_HSP__FLEXCAN_2_CAN_RX                                                  0x421C00DCU, 0x7U, 0x421C8114U, 0x0U
#define IOMUXC_PIO3_23_HSP__LPSPI_0_PCS0                                                      0x421C00DCU, 0x8U, 0x421C81DCU, 0x1U
#define IOMUXC_PIO3_23_HSP__XBAR_0_INOUT23                                                    0x421C00DCU, 0xAU, 0x421C8344U, 0x1U
#define IOMUXC_PIO3_23_HSP__XBAR_1_INOUT23                                                    0x421C00DCU, 0xBU, 0x421C83B4U, 0x1U
#define IOMUXC_PIO3_23_HSP__EFLEXPWM_2_PWM_X2                                                 0x421C00DCU, 0xCU, 0x421C819CU, 0x0U

#define IOMUXC_PIO3_24_HSP__GPIO_1_GPIO24                                                     0x421C00E0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_24_HSP__FLEXIO_1_FXIO_D24                                                 0x421C00E0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_24_MAIN__CCM_CLKOUT                                                       0x421C00E0U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_24_COMM__USBHS_OC                                                         0x421C00E0U, 0x4U, 0x421C80A8U, 0x1U
#define IOMUXC_PIO3_24_COMM__USDHC_1_WP                                                       0x421C00E0U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_24_MEDIA__DCIF_DE                                                         0x421C00E0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_24_HSP__LPI2C_0_SDA                                                       0x421C00E0U, 0x8U, 0x421C81D0U, 0x3U
#define IOMUXC_PIO3_24_HSP__XBAR_0_INOUT24                                                    0x421C00E0U, 0xAU, 0x421C8348U, 0x1U
#define IOMUXC_PIO3_24_HSP__XBAR_1_INOUT24                                                    0x421C00E0U, 0xBU, 0x421C83B8U, 0x1U
#define IOMUXC_PIO3_24_HSP__EFLEXPWM_2_PWM_X3                                                 0x421C00E0U, 0xCU, 0x421C81A0U, 0x0U

#define IOMUXC_PIO3_25_HSP__GPIO_1_GPIO25                                                     0x421C00E4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_25_HSP__FLEXIO_1_FXIO_D25                                                 0x421C00E4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_25_HSP__I3C_SDA                                                           0x421C00E4U, 0x3U, 0x421C81C8U, 0x1U
#define IOMUXC_PIO3_25_COMM__USDHC_1_VSELECT                                                  0x421C00E4U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_25_MEDIA__DCIF_PIXEL_CLK                                                  0x421C00E4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_25_HSP__LPI2C_0_SCL                                                       0x421C00E4U, 0x8U, 0x421C81CCU, 0x3U
#define IOMUXC_PIO3_25_HSP__XBAR_0_INOUT25                                                    0x421C00E4U, 0xAU, 0x421C834CU, 0x1U
#define IOMUXC_PIO3_25_HSP__XBAR_1_INOUT25                                                    0x421C00E4U, 0xBU, 0x421C83BCU, 0x1U

#define IOMUXC_PIO3_26_HSP__GPIO_1_GPIO26                                                     0x421C00E8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_26_HSP__FLEXIO_1_FXIO_D26                                                 0x421C00E8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_26_HSP__I3C_SCL                                                           0x421C00E8U, 0x3U, 0x421C81C4U, 0x1U
#define IOMUXC_PIO3_26_MEDIA__DCIF_HSYNC                                                      0x421C00E8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_26_AUDIO__MQS_MQS_LEFT                                                    0x421C00E8U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_26_HSP__XBAR_0_INOUT26                                                    0x421C00E8U, 0xAU, 0x421C8350U, 0x1U
#define IOMUXC_PIO3_26_HSP__XBAR_1_INOUT26                                                    0x421C00E8U, 0xBU, 0x421C83C0U, 0x1U

#define IOMUXC_PIO3_27_HSP__GPIO_1_GPIO27                                                     0x421C00ECU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_27_HSP__FLEXIO_1_FXIO_D27                                                 0x421C00ECU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_27_HSP__I3C_PUR                                                           0x421C00ECU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_27_MEDIA__DCIF_VSYNC                                                      0x421C00ECU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_27_AUDIO__MQS_MQS_RIGHT                                                   0x421C00ECU, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_27_HSP__XBAR_0_INOUT27                                                    0x421C00ECU, 0xAU, 0x421C8354U, 0x1U
#define IOMUXC_PIO3_27_HSP__XBAR_1_INOUT27                                                    0x421C00ECU, 0xBU, 0x421C83C4U, 0x1U

#define IOMUXC_PIO3_28_HSP__GPIO_1_GPIO28                                                     0x421C00F0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_HSP__LPUART_0_CTS_B                                                    0x421C00F0U, 0x1U, 0x421C8260U, 0x2U
#define IOMUXC_PIO3_28_HSP__FLEXIO_1_FXIO_D28                                                 0x421C00F0U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_MAIN__CCM_CLKOUT                                                       0x421C00F0U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_HSP__EFLEXPWM_1_PWM_X1                                                 0x421C00F0U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_COMM__ENET_TX_ER                                                       0x421C00F0U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_COMM__USDHC_0_RESET_B                                                  0x421C00F0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_HSP__XBAR_0_INOUT28                                                    0x421C00F0U, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO3_28_HSP__XBAR_1_INOUT28                                                    0x421C00F0U, 0xBU, 0x00000000U, 0x0U

#define IOMUXC_PIO3_29_HSP__GPIO_1_GPIO29                                                     0x421C00F4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_HSP__LPUART_0_RTS_B                                                    0x421C00F4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_HSP__FLEXIO_1_FXIO_D29                                                 0x421C00F4U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_CMPT__FREQME_CLK_OUT                                                   0x421C00F4U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_HSP__EFLEXPWM_1_PWM_X2                                                 0x421C00F4U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_COMM__ENET_RX_ER                                                       0x421C00F4U, 0x5U, 0x421C80A0U, 0x0U
#define IOMUXC_PIO3_29_COMM__USDHC_0_CD_B                                                     0x421C00F4U, 0x6U, 0x421C80B4U, 0x0U
#define IOMUXC_PIO3_29_HSP__XBAR_0_INOUT29                                                    0x421C00F4U, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO3_29_HSP__XBAR_1_INOUT29                                                    0x421C00F4U, 0xBU, 0x00000000U, 0x0U

#define IOMUXC_PIO3_30_HSP__GPIO_1_GPIO30                                                     0x421C00F8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_30_HSP__LPUART_0_TXD                                                      0x421C00F8U, 0x1U, 0x421C8268U, 0x2U
#define IOMUXC_PIO3_30_HSP__FLEXIO_1_FXIO_D30                                                 0x421C00F8U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_30_AUDIO__FREQME_CLK_OUT                                                  0x421C00F8U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_30_HSP__EFLEXPWM_1_PWM_X3                                                 0x421C00F8U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_30_COMM__ENET_CRS                                                         0x421C00F8U, 0x5U, 0x421C8080U, 0x0U
#define IOMUXC_PIO3_30_COMM__USDHC_0_WP                                                       0x421C00F8U, 0x6U, 0x421C80B8U, 0x0U
#define IOMUXC_PIO3_30_HSP__XBAR_0_INOUT30                                                    0x421C00F8U, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO3_30_HSP__XBAR_1_INOUT30                                                    0x421C00F8U, 0xBU, 0x00000000U, 0x0U

#define IOMUXC_PIO3_31_HSP__GPIO_1_GPIO31                                                     0x421C00FCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_HSP__LPUART_0_RXD                                                      0x421C00FCU, 0x1U, 0x421C8264U, 0x2U
#define IOMUXC_PIO3_31_HSP__FLEXIO_1_FXIO_D31                                                 0x421C00FCU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_MAIN__FREQME_CLK_OUT                                                   0x421C00FCU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_COMM__CCM_CLKREF_25M                                                   0x421C00FCU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_COMM__ENET_COL                                                         0x421C00FCU, 0x5U, 0x421C807CU, 0x0U
#define IOMUXC_PIO3_31_COMM__USDHC_0_VSELECT                                                  0x421C00FCU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_HSP__XBAR_0_INOUT31                                                    0x421C00FCU, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO3_31_HSP__XBAR_1_INOUT31                                                    0x421C00FCU, 0xBU, 0x00000000U, 0x0U

#define IOMUXC_PIO4_0_HSP__GPIO_2_GPIO0                                                       0x421C0100U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_0_COMM__ENET_TX_CLK_IO                                                    0x421C0100U, 0x1U, 0x421C80A4U, 0x0U
#define IOMUXC_PIO4_0_HSP__FLEXIO_2_FXIO_D00                                                  0x421C0100U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_0_AUDIO__SAI_2_MCLK                                                       0x421C0100U, 0x3U, 0x421C8028U, 0x0U
#define IOMUXC_PIO4_0_MEDIA__CSI_DATA23                                                       0x421C0100U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_0_HSP__SINC_1_MBIT0                                                       0x421C0100U, 0x5U, 0x421C82C8U, 0x0U
#define IOMUXC_PIO4_0_MEDIA__DCIF_DATA00                                                      0x421C0100U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_0_MEDIA__DCIF_DBI_AB_DATA00                                               0x421C0100U, 0x7U, 0x421C8460U, 0x1U
#define IOMUXC_PIO4_0_HSP__EFLEXPWM_2_PWM_A0                                                  0x421C0100U, 0x8U, 0x421C8174U, 0x1U
#define IOMUXC_PIO4_0_COMM__ENET_REF_CLK                                                      0x421C0100U, 0x9U, 0x421C8078U, 0x0U
#define IOMUXC_PIO4_0_HSP__XBAR_0_INOUT00                                                     0x421C0100U, 0xAU, 0x421C82E8U, 0x2U
#define IOMUXC_PIO4_0_HSP__XBAR_1_INOUT00                                                     0x421C0100U, 0xBU, 0x421C8358U, 0x2U
#define IOMUXC_PIO4_0_COMM__TENBASET_PHY1_TX                                                  0x421C0100U, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO4_1_HSP__GPIO_2_GPIO1                                                       0x421C0104U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_COMM__ENET_TXD0                                                         0x421C0104U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_HSP__FLEXIO_2_FXIO_D01                                                  0x421C0104U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_AUDIO__SAI_2_TX_BCLK                                                    0x421C0104U, 0x3U, 0x421C803CU, 0x0U
#define IOMUXC_PIO4_1_MEDIA__CSI_DATA22                                                       0x421C0104U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_HSP__SINC_1_MCLK0                                                       0x421C0104U, 0x5U, 0x421C82D8U, 0x0U
#define IOMUXC_PIO4_1_MEDIA__DCIF_DATA01                                                      0x421C0104U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_MEDIA__DCIF_DBI_AB_DATA01                                               0x421C0104U, 0x7U, 0x421C8464U, 0x1U
#define IOMUXC_PIO4_1_HSP__EFLEXPWM_2_PWM_B0                                                  0x421C0104U, 0x8U, 0x421C8184U, 0x1U
#define IOMUXC_PIO4_1_HSP__SINC_1_MCLK_OUT0                                                   0x421C0104U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_1_HSP__XBAR_0_INOUT01                                                     0x421C0104U, 0xAU, 0x421C82ECU, 0x2U
#define IOMUXC_PIO4_1_HSP__XBAR_1_INOUT01                                                     0x421C0104U, 0xBU, 0x421C835CU, 0x2U
#define IOMUXC_PIO4_1_COMM__TENBASET_PHY1_ED                                                  0x421C0104U, 0xCU, 0x421C80DCU, 0x0U

#define IOMUXC_PIO4_2_HSP__GPIO_2_GPIO2                                                       0x421C0108U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_COMM__ENET_TXD1                                                         0x421C0108U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_HSP__FLEXIO_2_FXIO_D02                                                  0x421C0108U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_AUDIO__SAI_2_TX_SYNC                                                    0x421C0108U, 0x3U, 0x421C8040U, 0x0U
#define IOMUXC_PIO4_2_MEDIA__CSI_DATA21                                                       0x421C0108U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_HSP__SINC_1_MCLK1                                                       0x421C0108U, 0x5U, 0x421C82DCU, 0x0U
#define IOMUXC_PIO4_2_MEDIA__DCIF_DATA02                                                      0x421C0108U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_MEDIA__DCIF_DBI_AB_DATA02                                               0x421C0108U, 0x7U, 0x421C8468U, 0x1U
#define IOMUXC_PIO4_2_HSP__EFLEXPWM_2_PWM_A1                                                  0x421C0108U, 0x8U, 0x421C8178U, 0x1U
#define IOMUXC_PIO4_2_HSP__SINC_1_MCLK_OUT1                                                   0x421C0108U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_2_HSP__XBAR_0_INOUT02                                                     0x421C0108U, 0xAU, 0x421C82F0U, 0x2U
#define IOMUXC_PIO4_2_HSP__XBAR_1_INOUT02                                                     0x421C0108U, 0xBU, 0x421C8360U, 0x2U
#define IOMUXC_PIO4_2_COMM__TENBASET_PHY1_RX                                                  0x421C0108U, 0xCU, 0x421C80E0U, 0x0U

#define IOMUXC_PIO4_3_HSP__GPIO_2_GPIO3                                                       0x421C010CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_3_COMM__ENET_TX_EN                                                        0x421C010CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_3_HSP__FLEXIO_2_FXIO_D03                                                  0x421C010CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_3_AUDIO__SAI_2_RX_DATA0                                                   0x421C010CU, 0x3U, 0x421C8030U, 0x0U
#define IOMUXC_PIO4_3_MEDIA__CSI_DATA20                                                       0x421C010CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_3_HSP__SINC_1_MBIT1                                                       0x421C010CU, 0x5U, 0x421C82CCU, 0x0U
#define IOMUXC_PIO4_3_MEDIA__DCIF_DATA03                                                      0x421C010CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_3_MEDIA__DCIF_DBI_AB_DATA03                                               0x421C010CU, 0x7U, 0x421C846CU, 0x1U
#define IOMUXC_PIO4_3_HSP__EFLEXPWM_2_PWM_B1                                                  0x421C010CU, 0x8U, 0x421C8188U, 0x1U
#define IOMUXC_PIO4_3_HSP__XBAR_0_INOUT03                                                     0x421C010CU, 0xAU, 0x421C82F4U, 0x2U
#define IOMUXC_PIO4_3_HSP__XBAR_1_INOUT03                                                     0x421C010CU, 0xBU, 0x421C8364U, 0x2U
#define IOMUXC_PIO4_3_COMM__TENBASET_PHY1_TX                                                  0x421C010CU, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO4_4_HSP__GPIO_2_GPIO4                                                       0x421C0110U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_COMM__ENET_RXD0                                                         0x421C0110U, 0x1U, 0x421C808CU, 0x0U
#define IOMUXC_PIO4_4_HSP__FLEXIO_2_FXIO_D04                                                  0x421C0110U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_AUDIO__SAI_2_TX_DATA0                                                   0x421C0110U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_MEDIA__CSI_DATA19                                                       0x421C0110U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_HSP__SINC_1_MCLK2                                                       0x421C0110U, 0x5U, 0x421C82E0U, 0x0U
#define IOMUXC_PIO4_4_MEDIA__DCIF_DATA04                                                      0x421C0110U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_MEDIA__DCIF_DBI_AB_DATA04                                               0x421C0110U, 0x7U, 0x421C8470U, 0x1U
#define IOMUXC_PIO4_4_HSP__EFLEXPWM_2_PWM_A2                                                  0x421C0110U, 0x8U, 0x421C817CU, 0x0U
#define IOMUXC_PIO4_4_HSP__SINC_1_MCLK_OUT2                                                   0x421C0110U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_4_HSP__XBAR_0_INOUT04                                                     0x421C0110U, 0xAU, 0x421C82F8U, 0x2U
#define IOMUXC_PIO4_4_HSP__XBAR_1_INOUT04                                                     0x421C0110U, 0xBU, 0x421C8368U, 0x2U
#define IOMUXC_PIO4_4_COMM__TENBASET_PHY1_ED                                                  0x421C0110U, 0xCU, 0x421C80DCU, 0x1U

#define IOMUXC_PIO4_5_HSP__GPIO_2_GPIO5                                                       0x421C0114U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_5_COMM__ENET_RXD1                                                         0x421C0114U, 0x1U, 0x421C8090U, 0x0U
#define IOMUXC_PIO4_5_HSP__FLEXIO_2_FXIO_D05                                                  0x421C0114U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_5_AUDIO__SAI_2_RX_BCLK                                                    0x421C0114U, 0x3U, 0x421C802CU, 0x0U
#define IOMUXC_PIO4_5_MEDIA__CSI_DATA18                                                       0x421C0114U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_5_HSP__SINC_1_MBIT2                                                       0x421C0114U, 0x5U, 0x421C82D0U, 0x0U
#define IOMUXC_PIO4_5_MEDIA__DCIF_DATA05                                                      0x421C0114U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_5_MEDIA__DCIF_DBI_AB_DATA05                                               0x421C0114U, 0x7U, 0x421C8474U, 0x1U
#define IOMUXC_PIO4_5_HSP__EFLEXPWM_2_PWM_B2                                                  0x421C0114U, 0x8U, 0x421C818CU, 0x0U
#define IOMUXC_PIO4_5_HSP__XBAR_0_INOUT05                                                     0x421C0114U, 0xAU, 0x421C82FCU, 0x2U
#define IOMUXC_PIO4_5_HSP__XBAR_1_INOUT05                                                     0x421C0114U, 0xBU, 0x421C836CU, 0x2U
#define IOMUXC_PIO4_5_COMM__TENBASET_PHY1_RX                                                  0x421C0114U, 0xCU, 0x421C80E0U, 0x1U

#define IOMUXC_PIO4_6_HSP__GPIO_2_GPIO6                                                       0x421C0118U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_6_COMM__ENET_MDIO                                                         0x421C0118U, 0x1U, 0x421C8084U, 0x0U
#define IOMUXC_PIO4_6_HSP__FLEXIO_2_FXIO_D06                                                  0x421C0118U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_6_AUDIO__SAI_2_RX_SYNC                                                    0x421C0118U, 0x3U, 0x421C8038U, 0x0U
#define IOMUXC_PIO4_6_MEDIA__CSI_DATA17                                                       0x421C0118U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_6_HSP__SINC_1_MCLK3                                                       0x421C0118U, 0x5U, 0x421C82E4U, 0x0U
#define IOMUXC_PIO4_6_MEDIA__DCIF_DATA06                                                      0x421C0118U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_6_MEDIA__DCIF_DBI_AB_DATA06                                               0x421C0118U, 0x7U, 0x421C8478U, 0x1U
#define IOMUXC_PIO4_6_HSP__EFLEXPWM_2_PWM_A3                                                  0x421C0118U, 0x8U, 0x421C8180U, 0x1U
#define IOMUXC_PIO4_6_HSP__LPUART_4_RTS_B                                                     0x421C0118U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_6_HSP__XBAR_0_INOUT06                                                     0x421C0118U, 0xAU, 0x421C8300U, 0x2U
#define IOMUXC_PIO4_6_HSP__XBAR_1_INOUT06                                                     0x421C0118U, 0xBU, 0x421C8370U, 0x2U

#define IOMUXC_PIO4_7_HSP__GPIO_2_GPIO7                                                       0x421C011CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_COMM__ENET_MDC                                                          0x421C011CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_HSP__FLEXIO_2_FXIO_D07                                                  0x421C011CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_AUDIO__SAI_2_TX_DATA1                                                   0x421C011CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_MEDIA__CSI_DATA16                                                       0x421C011CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_HSP__SINC_1_MBIT3                                                       0x421C011CU, 0x5U, 0x421C82D4U, 0x0U
#define IOMUXC_PIO4_7_MEDIA__DCIF_DATA07                                                      0x421C011CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_7_MEDIA__DCIF_DBI_AB_DATA07                                               0x421C011CU, 0x7U, 0x421C847CU, 0x1U
#define IOMUXC_PIO4_7_HSP__EFLEXPWM_2_PWM_B3                                                  0x421C011CU, 0x8U, 0x421C8190U, 0x1U
#define IOMUXC_PIO4_7_HSP__LPUART_4_CTS_B                                                     0x421C011CU, 0x9U, 0x421C8290U, 0x1U
#define IOMUXC_PIO4_7_HSP__XBAR_0_INOUT07                                                     0x421C011CU, 0xAU, 0x421C8304U, 0x2U
#define IOMUXC_PIO4_7_HSP__XBAR_1_INOUT07                                                     0x421C011CU, 0xBU, 0x421C8374U, 0x2U

#define IOMUXC_PIO4_8_HSP__GPIO_2_GPIO8                                                       0x421C0120U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_COMM__ENET_TXD2                                                         0x421C0120U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_HSP__FLEXIO_2_FXIO_D08                                                  0x421C0120U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_AUDIO__SAI_2_RX_DATA1                                                   0x421C0120U, 0x3U, 0x421C8034U, 0x0U
#define IOMUXC_PIO4_8_MEDIA__CSI_DATA15                                                       0x421C0120U, 0x4U, 0x421C8450U, 0x1U
#define IOMUXC_PIO4_8_HSP__SINC_1_BREAK                                                       0x421C0120U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_MEDIA__DCIF_DATA08                                                      0x421C0120U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_MEDIA__DCIF_DBI_AB_DATA08                                               0x421C0120U, 0x7U, 0x421C8480U, 0x1U
#define IOMUXC_PIO4_8_COMM__TENBASET_PHY1_TX                                                  0x421C0120U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_8_HSP__LPUART_4_TXD                                                       0x421C0120U, 0x9U, 0x421C8298U, 0x1U
#define IOMUXC_PIO4_8_HSP__XBAR_0_INOUT08                                                     0x421C0120U, 0xAU, 0x421C8308U, 0x2U
#define IOMUXC_PIO4_8_HSP__XBAR_1_INOUT08                                                     0x421C0120U, 0xBU, 0x421C8378U, 0x2U
#define IOMUXC_PIO4_8_COMM__ENET_QOS_COL                                                      0x421C0120U, 0xCU, 0x421C8058U, 0x1U

#define IOMUXC_PIO4_9_HSP__GPIO_2_GPIO9                                                       0x421C0124U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_9_COMM__ENET_TXD3                                                         0x421C0124U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_9_HSP__FLEXIO_2_FXIO_D09                                                  0x421C0124U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_9_AUDIO__FREQME_CLK_OUT                                                   0x421C0124U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_9_MEDIA__CSI_DATA14                                                       0x421C0124U, 0x4U, 0x421C844CU, 0x1U
#define IOMUXC_PIO4_9_MEDIA__DCIF_DATA09                                                      0x421C0124U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_9_MEDIA__DCIF_DBI_AB_DATA09                                               0x421C0124U, 0x7U, 0x421C8484U, 0x1U
#define IOMUXC_PIO4_9_HSP__EFLEXPWM_3_PWM_A0                                                  0x421C0124U, 0x8U, 0x421C81A4U, 0x0U
#define IOMUXC_PIO4_9_HSP__LPUART_4_RXD                                                       0x421C0124U, 0x9U, 0x421C8294U, 0x1U
#define IOMUXC_PIO4_9_HSP__XBAR_0_INOUT09                                                     0x421C0124U, 0xAU, 0x421C830CU, 0x2U
#define IOMUXC_PIO4_9_HSP__XBAR_1_INOUT09                                                     0x421C0124U, 0xBU, 0x421C837CU, 0x2U
#define IOMUXC_PIO4_9_COMM__ENET_QOS_CRS                                                      0x421C0124U, 0xCU, 0x421C805CU, 0x1U

#define IOMUXC_PIO4_10_HSP__GPIO_2_GPIO10                                                     0x421C0128U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_10_COMM__ENET_RX_CLK                                                      0x421C0128U, 0x1U, 0x421C8088U, 0x0U
#define IOMUXC_PIO4_10_HSP__FLEXIO_2_FXIO_D10                                                 0x421C0128U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_10_AUDIO__MICFIL_PDM_CLK                                                  0x421C0128U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_10_MEDIA__CSI_DATA13                                                      0x421C0128U, 0x4U, 0x421C8448U, 0x1U
#define IOMUXC_PIO4_10_MEDIA__DCIF_DATA10                                                     0x421C0128U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_10_MEDIA__DCIF_DBI_AB_DATA10                                              0x421C0128U, 0x7U, 0x421C8488U, 0x1U
#define IOMUXC_PIO4_10_HSP__EFLEXPWM_3_PWM_B0                                                 0x421C0128U, 0x8U, 0x421C81B4U, 0x0U
#define IOMUXC_PIO4_10_HSP__LPUART_5_TXD                                                      0x421C0128U, 0x9U, 0x421C82A4U, 0x1U
#define IOMUXC_PIO4_10_HSP__XBAR_1_INOUT10                                                    0x421C0128U, 0xBU, 0x421C8380U, 0x2U

#define IOMUXC_PIO4_11_HSP__GPIO_2_GPIO11                                                     0x421C012CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_11_COMM__ENET_RXD2                                                        0x421C012CU, 0x1U, 0x421C8094U, 0x0U
#define IOMUXC_PIO4_11_HSP__FLEXIO_2_FXIO_D11                                                 0x421C012CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_11_AUDIO__MICFIL_PDM_DATA45                                               0x421C012CU, 0x3U, 0x421C8008U, 0x3U
#define IOMUXC_PIO4_11_MEDIA__CSI_DATA12                                                      0x421C012CU, 0x4U, 0x421C8444U, 0x1U
#define IOMUXC_PIO4_11_MEDIA__DCIF_DATA11                                                     0x421C012CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_11_MEDIA__DCIF_DBI_AB_DATA11                                              0x421C012CU, 0x7U, 0x421C848CU, 0x1U
#define IOMUXC_PIO4_11_HSP__EFLEXPWM_3_PWM_A1                                                 0x421C012CU, 0x8U, 0x421C81A8U, 0x0U
#define IOMUXC_PIO4_11_HSP__LPUART_5_RXD                                                      0x421C012CU, 0x9U, 0x421C82A0U, 0x1U
#define IOMUXC_PIO4_11_HSP__XBAR_1_INOUT11                                                    0x421C012CU, 0xBU, 0x421C8384U, 0x2U
#define IOMUXC_PIO4_11_COMM__ENET_QOS_TX_ER                                                   0x421C012CU, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO4_12_HSP__GPIO_2_GPIO12                                                     0x421C0130U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_12_COMM__ENET_RXD3                                                        0x421C0130U, 0x1U, 0x421C8098U, 0x0U
#define IOMUXC_PIO4_12_HSP__FLEXIO_2_FXIO_D12                                                 0x421C0130U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_12_AUDIO__MICFIL_PDM_DATA23                                               0x421C0130U, 0x3U, 0x421C8004U, 0x3U
#define IOMUXC_PIO4_12_MEDIA__CSI_DATA11                                                      0x421C0130U, 0x4U, 0x421C8440U, 0x1U
#define IOMUXC_PIO4_12_HSP__LPSPI_2_PCS2                                                      0x421C0130U, 0x5U, 0x421C821CU, 0x0U
#define IOMUXC_PIO4_12_MEDIA__DCIF_DATA12                                                     0x421C0130U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_12_MEDIA__DCIF_DBI_AB_DATA12                                              0x421C0130U, 0x7U, 0x421C8490U, 0x1U
#define IOMUXC_PIO4_12_HSP__EFLEXPWM_3_PWM_B1                                                 0x421C0130U, 0x8U, 0x421C81B8U, 0x0U
#define IOMUXC_PIO4_12_HSP__LPUART_5_CTS_B                                                    0x421C0130U, 0x9U, 0x421C829CU, 0x1U
#define IOMUXC_PIO4_12_HSP__XBAR_1_INOUT12                                                    0x421C0130U, 0xBU, 0x421C8388U, 0x2U
#define IOMUXC_PIO4_12_COMM__ENET_QOS_RX_ER                                                   0x421C0130U, 0xCU, 0x421C8074U, 0x1U

#define IOMUXC_PIO4_13_HSP__GPIO_2_GPIO13                                                     0x421C0134U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_13_COMM__ENET_RX_EN                                                       0x421C0134U, 0x1U, 0x421C809CU, 0x0U
#define IOMUXC_PIO4_13_HSP__FLEXIO_2_FXIO_D13                                                 0x421C0134U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_13_AUDIO__MICFIL_PDM_DATA01                                               0x421C0134U, 0x3U, 0x421C8000U, 0x3U
#define IOMUXC_PIO4_13_MEDIA__CSI_DATA10                                                      0x421C0134U, 0x4U, 0x421C843CU, 0x1U
#define IOMUXC_PIO4_13_HSP__LPSPI_2_PCS3                                                      0x421C0134U, 0x5U, 0x421C8220U, 0x0U
#define IOMUXC_PIO4_13_MEDIA__DCIF_DATA13                                                     0x421C0134U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_13_MEDIA__DCIF_DBI_AB_DATA13                                              0x421C0134U, 0x7U, 0x421C8494U, 0x1U
#define IOMUXC_PIO4_13_HSP__EFLEXPWM_3_PWM_A2                                                 0x421C0134U, 0x8U, 0x421C81ACU, 0x0U
#define IOMUXC_PIO4_13_HSP__LPUART_5_RTS_B                                                    0x421C0134U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_13_HSP__XBAR_1_INOUT13                                                    0x421C0134U, 0xBU, 0x421C838CU, 0x2U

#define IOMUXC_PIO4_14_HSP__GPIO_2_GPIO14                                                     0x421C0138U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_14_COMM__ENET_QOS_TX_CLK_IO                                               0x421C0138U, 0x1U, 0x421C8050U, 0x1U
#define IOMUXC_PIO4_14_HSP__FLEXIO_2_FXIO_D14                                                 0x421C0138U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_14_COMM__ENET_QOS_REF_CLK1                                                0x421C0138U, 0x3U, 0x421C8048U, 0x1U
#define IOMUXC_PIO4_14_MEDIA__CSI_DATA09                                                      0x421C0138U, 0x4U, 0x421C8438U, 0x1U
#define IOMUXC_PIO4_14_HSP__LPSPI_2_PCS0                                                      0x421C0138U, 0x5U, 0x421C8214U, 0x0U
#define IOMUXC_PIO4_14_MEDIA__DCIF_DATA14                                                     0x421C0138U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_14_MEDIA__DCIF_DBI_AB_DATA14                                              0x421C0138U, 0x7U, 0x421C8498U, 0x1U
#define IOMUXC_PIO4_14_HSP__EFLEXPWM_3_PWM_B2                                                 0x421C0138U, 0x8U, 0x421C81BCU, 0x0U
#define IOMUXC_PIO4_14_HSP__XBAR_1_INOUT14                                                    0x421C0138U, 0xBU, 0x421C8390U, 0x2U

#define IOMUXC_PIO4_15_HSP__GPIO_2_GPIO15                                                     0x421C013CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_15_COMM__ENET_QOS_TX_DATA0                                                0x421C013CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_15_HSP__FLEXIO_2_FXIO_D15                                                 0x421C013CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_15_MEDIA__CSI_DATA08                                                      0x421C013CU, 0x4U, 0x421C8434U, 0x1U
#define IOMUXC_PIO4_15_HSP__LPSPI_2_SCK                                                       0x421C013CU, 0x5U, 0x421C8224U, 0x0U
#define IOMUXC_PIO4_15_MEDIA__DCIF_DATA15                                                     0x421C013CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_15_MEDIA__DCIF_DBI_AB_DATA15                                              0x421C013CU, 0x7U, 0x421C849CU, 0x1U
#define IOMUXC_PIO4_15_HSP__EFLEXPWM_3_PWM_A3                                                 0x421C013CU, 0x8U, 0x421C81B0U, 0x0U
#define IOMUXC_PIO4_15_HSP__XBAR_1_INOUT15                                                    0x421C013CU, 0xBU, 0x421C8394U, 0x2U

#define IOMUXC_PIO4_16_HSP__GPIO_2_GPIO16                                                     0x421C0140U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_16_COMM__ENET_QOS_TX_DATA1                                                0x421C0140U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_16_HSP__FLEXIO_2_FXIO_D16                                                 0x421C0140U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_16_MEDIA__CSI_DATA07                                                      0x421C0140U, 0x4U, 0x421C8430U, 0x1U
#define IOMUXC_PIO4_16_HSP__LPSPI_2_SOUT                                                      0x421C0140U, 0x5U, 0x421C822CU, 0x0U
#define IOMUXC_PIO4_16_MEDIA__DCIF_DATA16                                                     0x421C0140U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_16_MEDIA__DCIF_DBI_AB_CSX                                                 0x421C0140U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_16_HSP__EFLEXPWM_3_PWM_B3                                                 0x421C0140U, 0x8U, 0x421C81C0U, 0x0U
#define IOMUXC_PIO4_16_HSP__XBAR_1_INOUT16                                                    0x421C0140U, 0xBU, 0x421C8398U, 0x2U

#define IOMUXC_PIO4_17_HSP__GPIO_2_GPIO17                                                     0x421C0144U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_COMM__ENET_QOS_TX_EN                                                   0x421C0144U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_HSP__FLEXIO_2_FXIO_D17                                                 0x421C0144U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_AUDIO__SAI_2_RX_DATA1                                                  0x421C0144U, 0x3U, 0x421C8034U, 0x1U
#define IOMUXC_PIO4_17_MEDIA__CSI_DATA06                                                      0x421C0144U, 0x4U, 0x421C842CU, 0x1U
#define IOMUXC_PIO4_17_HSP__LPSPI_2_SIN                                                       0x421C0144U, 0x5U, 0x421C8228U, 0x0U
#define IOMUXC_PIO4_17_MEDIA__DCIF_DATA17                                                     0x421C0144U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_MEDIA__DCIF_DBI_AB_DCS                                                 0x421C0144U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_HSP__EFLEXPWM_3_PWM_X0                                                 0x421C0144U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_HSP__FLEXCAN_2_CAN_TX                                                  0x421C0144U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_17_HSP__XBAR_1_INOUT17                                                    0x421C0144U, 0xBU, 0x421C839CU, 0x2U

#define IOMUXC_PIO4_18_HSP__GPIO_2_GPIO18                                                     0x421C0148U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_COMM__ENET_QOS_RX_DATA0                                                0x421C0148U, 0x1U, 0x421C8060U, 0x1U
#define IOMUXC_PIO4_18_HSP__FLEXIO_2_FXIO_D18                                                 0x421C0148U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_AUDIO__SAI_2_TX_DATA1                                                  0x421C0148U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_MEDIA__CSI_DATA05                                                      0x421C0148U, 0x4U, 0x421C8428U, 0x1U
#define IOMUXC_PIO4_18_HSP__LPSPI_2_PCS1                                                      0x421C0148U, 0x5U, 0x421C8218U, 0x0U
#define IOMUXC_PIO4_18_MEDIA__DCIF_DATA18                                                     0x421C0148U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_MEDIA__DCIF_DBI_A_RWX_OR_B_WRX                                         0x421C0148U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_HSP__EFLEXPWM_3_PWM_X1                                                 0x421C0148U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_HSP__FLEXCAN_2_CAN_RX                                                  0x421C0148U, 0x9U, 0x421C8114U, 0x1U
#define IOMUXC_PIO4_18_WAKE__EWM_OUT_B                                                        0x421C0148U, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO4_18_HSP__XBAR_1_INOUT18                                                    0x421C0148U, 0xBU, 0x421C83A0U, 0x2U

#define IOMUXC_PIO4_19_HSP__GPIO_2_GPIO19                                                     0x421C014CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_COMM__ENET_QOS_RX_DATA1                                                0x421C014CU, 0x1U, 0x421C8064U, 0x1U
#define IOMUXC_PIO4_19_HSP__FLEXIO_2_FXIO_D19                                                 0x421C014CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_AUDIO__SAI_2_MCLK                                                      0x421C014CU, 0x3U, 0x421C8028U, 0x1U
#define IOMUXC_PIO4_19_MEDIA__CSI_DATA04                                                      0x421C014CU, 0x4U, 0x421C8424U, 0x1U
#define IOMUXC_PIO4_19_MEDIA__DCIF_DATA19                                                     0x421C014CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_MEDIA__DCIF_DBI_B_RDX                                                  0x421C014CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_HSP__EFLEXPWM_3_PWM_X2                                                 0x421C014CU, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_MEDIA__DCIF_DBI_A_E                                                    0x421C014CU, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_19_HSP__SINC_1_MBIT0                                                      0x421C014CU, 0xAU, 0x421C82C8U, 0x1U
#define IOMUXC_PIO4_19_HSP__XBAR_1_INOUT19                                                    0x421C014CU, 0xBU, 0x421C83A4U, 0x2U

#define IOMUXC_PIO4_20_HSP__GPIO_2_GPIO20                                                     0x421C0150U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_COMM__ENET_QOS_MDIO                                                    0x421C0150U, 0x1U, 0x421C8054U, 0x1U
#define IOMUXC_PIO4_20_HSP__FLEXIO_2_FXIO_D20                                                 0x421C0150U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_AUDIO__SAI_2_RX_DATA0                                                  0x421C0150U, 0x3U, 0x421C8030U, 0x1U
#define IOMUXC_PIO4_20_MEDIA__CSI_DATA03                                                      0x421C0150U, 0x4U, 0x421C8420U, 0x1U
#define IOMUXC_PIO4_20_COMM__USBFS_VBUS_GPIO                                                  0x421C0150U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_MEDIA__DCIF_DATA20                                                     0x421C0150U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_HSP__EFLEXPWM_3_PWM_X3                                                 0x421C0150U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_HSP__LPUART_4_RTS_B                                                    0x421C0150U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_20_HSP__SINC_1_MBIT1                                                      0x421C0150U, 0xAU, 0x421C82CCU, 0x1U
#define IOMUXC_PIO4_20_HSP__XBAR_1_INOUT20                                                    0x421C0150U, 0xBU, 0x421C83A8U, 0x2U

#define IOMUXC_PIO4_21_HSP__GPIO_2_GPIO21                                                     0x421C0154U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_COMM__ENET_QOS_MDC                                                     0x421C0154U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_HSP__FLEXIO_2_FXIO_D21                                                 0x421C0154U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_AUDIO__SAI_2_TX_DATA0                                                  0x421C0154U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_MEDIA__CSI_DATA02                                                      0x421C0154U, 0x4U, 0x421C841CU, 0x1U
#define IOMUXC_PIO4_21_AUDIO__SPDIF_IN                                                        0x421C0154U, 0x5U, 0x421C8044U, 0x1U
#define IOMUXC_PIO4_21_MEDIA__DCIF_DATA21                                                     0x421C0154U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_COMM__TENBASET_PHY0_TX                                                 0x421C0154U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_21_HSP__EFLEXPWM_2_PWM_X0                                                 0x421C0154U, 0x8U, 0x421C8194U, 0x1U
#define IOMUXC_PIO4_21_HSP__LPUART_4_CTS_B                                                    0x421C0154U, 0x9U, 0x421C8290U, 0x2U
#define IOMUXC_PIO4_21_HSP__SINC_1_MBIT2                                                      0x421C0154U, 0xAU, 0x421C82D0U, 0x1U
#define IOMUXC_PIO4_21_HSP__XBAR_1_INOUT21                                                    0x421C0154U, 0xBU, 0x421C83ACU, 0x2U

#define IOMUXC_PIO4_22_HSP__GPIO_2_GPIO22                                                     0x421C0158U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_22_COMM__ENET_QOS_TX_DATA2                                                0x421C0158U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_22_HSP__FLEXIO_2_FXIO_D22                                                 0x421C0158U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_22_AUDIO__SAI_2_TX_BCLK                                                   0x421C0158U, 0x3U, 0x421C803CU, 0x1U
#define IOMUXC_PIO4_22_MEDIA__CSI_DATA01                                                      0x421C0158U, 0x4U, 0x421C8418U, 0x1U
#define IOMUXC_PIO4_22_AUDIO__SPDIF_OUT                                                       0x421C0158U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_22_MEDIA__DCIF_DATA22                                                     0x421C0158U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_22_COMM__TENBASET_PHY0_ED                                                 0x421C0158U, 0x7U, 0x421C80D4U, 0x1U
#define IOMUXC_PIO4_22_HSP__EFLEXPWM_2_PWM_X1                                                 0x421C0158U, 0x8U, 0x421C8198U, 0x1U
#define IOMUXC_PIO4_22_HSP__LPUART_4_RXD                                                      0x421C0158U, 0x9U, 0x421C8294U, 0x2U
#define IOMUXC_PIO4_22_HSP__SINC_1_MBIT3                                                      0x421C0158U, 0xAU, 0x421C82D4U, 0x1U
#define IOMUXC_PIO4_22_HSP__XBAR_1_INOUT22                                                    0x421C0158U, 0xBU, 0x421C83B0U, 0x2U
#define IOMUXC_PIO4_22_COMM__ENET_RX_ER                                                       0x421C0158U, 0xCU, 0x421C80A0U, 0x1U

#define IOMUXC_PIO4_23_HSP__GPIO_2_GPIO23                                                     0x421C015CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_23_COMM__ENET_QOS_TX_DATA3                                                0x421C015CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_23_HSP__FLEXIO_2_FXIO_D23                                                 0x421C015CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_23_AUDIO__SAI_2_TX_SYNC                                                   0x421C015CU, 0x3U, 0x421C8040U, 0x1U
#define IOMUXC_PIO4_23_MEDIA__CSI_DATA00                                                      0x421C015CU, 0x4U, 0x421C8414U, 0x1U
#define IOMUXC_PIO4_23_HSP__SINC_1_MCLK_OUT0                                                  0x421C015CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_23_MEDIA__DCIF_DATA23                                                     0x421C015CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_23_COMM__TENBASET_PHY0_RX                                                 0x421C015CU, 0x7U, 0x421C80D8U, 0x1U
#define IOMUXC_PIO4_23_HSP__EFLEXPWM_2_PWM_X2                                                 0x421C015CU, 0x8U, 0x421C819CU, 0x1U
#define IOMUXC_PIO4_23_HSP__LPUART_4_TXD                                                      0x421C015CU, 0x9U, 0x421C8298U, 0x2U
#define IOMUXC_PIO4_23_HSP__SINC_1_MCLK0                                                      0x421C015CU, 0xAU, 0x421C82D8U, 0x1U
#define IOMUXC_PIO4_23_HSP__XBAR_1_INOUT23                                                    0x421C015CU, 0xBU, 0x421C83B4U, 0x2U
#define IOMUXC_PIO4_23_COMM__ENET_TX_ER                                                       0x421C015CU, 0xCU, 0x00000000U, 0x0U

#define IOMUXC_PIO4_24_HSP__GPIO_2_GPIO24                                                     0x421C0160U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_24_COMM__ENET_QOS_RX_CLK                                                  0x421C0160U, 0x1U, 0x421C804CU, 0x1U
#define IOMUXC_PIO4_24_HSP__FLEXIO_2_FXIO_D24                                                 0x421C0160U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_24_AUDIO__SAI_2_RX_SYNC                                                   0x421C0160U, 0x3U, 0x421C8038U, 0x1U
#define IOMUXC_PIO4_24_MEDIA__CSI_MCLK                                                        0x421C0160U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_24_HSP__SINC_1_MCLK_OUT1                                                  0x421C0160U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_24_MEDIA__DCIF_PIXEL_CLK                                                  0x421C0160U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_24_HSP__EFLEXPWM_2_PWM_X3                                                 0x421C0160U, 0x8U, 0x421C81A0U, 0x1U
#define IOMUXC_PIO4_24_HSP__LPUART_5_CTS_B                                                    0x421C0160U, 0x9U, 0x421C829CU, 0x2U
#define IOMUXC_PIO4_24_HSP__SINC_1_MCLK1                                                      0x421C0160U, 0xAU, 0x421C82DCU, 0x1U
#define IOMUXC_PIO4_24_HSP__XBAR_1_INOUT24                                                    0x421C0160U, 0xBU, 0x421C83B8U, 0x2U

#define IOMUXC_PIO4_25_HSP__GPIO_2_GPIO25                                                     0x421C0164U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_COMM__ENET_QOS_RX_DATA2                                                0x421C0164U, 0x1U, 0x421C8068U, 0x1U
#define IOMUXC_PIO4_25_HSP__FLEXIO_2_FXIO_D25                                                 0x421C0164U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_AUDIO__SAI_2_RX_BCLK                                                   0x421C0164U, 0x3U, 0x421C802CU, 0x1U
#define IOMUXC_PIO4_25_MEDIA__CSI_HSYNC                                                       0x421C0164U, 0x4U, 0x421C8454U, 0x1U
#define IOMUXC_PIO4_25_HSP__SINC_1_MCLK_OUT2                                                  0x421C0164U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_MEDIA__DCIF_HSYNC                                                      0x421C0164U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_COMM__TENBASET_PHY0_TX                                                 0x421C0164U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_HSP__LPUART_5_RTS_B                                                    0x421C0164U, 0x9U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_25_HSP__SINC_1_MCLK2                                                      0x421C0164U, 0xAU, 0x421C82E0U, 0x1U
#define IOMUXC_PIO4_25_HSP__XBAR_1_INOUT25                                                    0x421C0164U, 0xBU, 0x421C83BCU, 0x2U
#define IOMUXC_PIO4_25_COMM__ENET_CRS                                                         0x421C0164U, 0xCU, 0x421C8080U, 0x1U

#define IOMUXC_PIO4_26_HSP__GPIO_2_GPIO26                                                     0x421C0168U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_26_COMM__ENET_QOS_RX_DATA3                                                0x421C0168U, 0x1U, 0x421C806CU, 0x1U
#define IOMUXC_PIO4_26_HSP__FLEXIO_2_FXIO_D26                                                 0x421C0168U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_26_MAIN__XSPI_0_INTA                                                      0x421C0168U, 0x3U, 0x421C8410U, 0x2U
#define IOMUXC_PIO4_26_MEDIA__CSI_VSYNC                                                       0x421C0168U, 0x4U, 0x421C845CU, 0x1U
#define IOMUXC_PIO4_26_AUDIO__MQS_MQS_LEFT                                                    0x421C0168U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_26_MEDIA__DCIF_VSYNC                                                      0x421C0168U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_26_COMM__TENBASET_PHY0_ED                                                 0x421C0168U, 0x7U, 0x421C80D4U, 0x2U
#define IOMUXC_PIO4_26_HSP__LPUART_5_TXD                                                      0x421C0168U, 0x9U, 0x421C82A4U, 0x2U
#define IOMUXC_PIO4_26_HSP__SINC_1_MCLK3                                                      0x421C0168U, 0xAU, 0x421C82E4U, 0x1U
#define IOMUXC_PIO4_26_HSP__XBAR_1_INOUT26                                                    0x421C0168U, 0xBU, 0x421C83C0U, 0x2U
#define IOMUXC_PIO4_26_COMM__ENET_COL                                                         0x421C0168U, 0xCU, 0x421C807CU, 0x1U

#define IOMUXC_PIO4_27_HSP__GPIO_2_GPIO27                                                     0x421C016CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_COMM__ENET_QOS_RX_EN                                                   0x421C016CU, 0x1U, 0x421C8070U, 0x1U
#define IOMUXC_PIO4_27_HSP__FLEXIO_2_FXIO_D27                                                 0x421C016CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_MAIN__TRACE_SWO                                                        0x421C016CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_MEDIA__CSI_PIXCLK                                                      0x421C016CU, 0x4U, 0x421C8458U, 0x1U
#define IOMUXC_PIO4_27_AUDIO__MQS_MQS_RIGHT                                                   0x421C016CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_MEDIA__DCIF_DE                                                         0x421C016CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_COMM__TENBASET_PHY0_RX                                                 0x421C016CU, 0x7U, 0x421C80D8U, 0x2U
#define IOMUXC_PIO4_27_HSP__LPUART_5_RXD                                                      0x421C016CU, 0x9U, 0x421C82A0U, 0x2U
#define IOMUXC_PIO4_27_HSP__SINC_1_BREAK                                                      0x421C016CU, 0xAU, 0x00000000U, 0x0U
#define IOMUXC_PIO4_27_HSP__XBAR_1_INOUT27                                                    0x421C016CU, 0xBU, 0x421C83C4U, 0x2U

#define IOMUXC_PIO5_0_HSP__GPIO_3_GPIO0                                                       0x421C0180U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_0_MAIN__XSPI_1_PCSFA1                                                     0x421C0180U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_0_COMM__ENET_REF_CLK                                                      0x421C0180U, 0x3U, 0x421C8078U, 0x1U
#define IOMUXC_PIO5_0_COMM__ENET_TX_CLK_IO                                                    0x421C0180U, 0x4U, 0x421C80A4U, 0x1U
#define IOMUXC_PIO5_0_MAIN__AHB_SRAMC_SRAMC_CS0                                               0x421C0180U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_0_HSP__EFLEXPWM_3_PWM_A0                                                  0x421C0180U, 0x6U, 0x421C81A4U, 0x1U
#define IOMUXC_PIO5_0_HSP__LPSPI_2_PCS0                                                       0x421C0180U, 0x8U, 0x421C8214U, 0x1U

#define IOMUXC_PIO5_1_HSP__GPIO_3_GPIO1                                                       0x421C0184U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_1_MAIN__XSPI_1_IOFA0                                                      0x421C0184U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_1_COMM__ENET_TXD0                                                         0x421C0184U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_1_MAIN__AHB_SRAMC_SRAMC_DA00                                              0x421C0184U, 0x5U, 0x421C83C8U, 0x1U
#define IOMUXC_PIO5_1_HSP__EFLEXPWM_3_PWM_B0                                                  0x421C0184U, 0x6U, 0x421C81B4U, 0x1U
#define IOMUXC_PIO5_1_HSP__LPSPI_2_SOUT                                                       0x421C0184U, 0x8U, 0x421C822CU, 0x1U

#define IOMUXC_PIO5_2_HSP__GPIO_3_GPIO2                                                       0x421C0188U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_2_MAIN__XSPI_1_IOFA1                                                      0x421C0188U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_2_COMM__ENET_TXD1                                                         0x421C0188U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_2_MAIN__AHB_SRAMC_SRAMC_DA01                                              0x421C0188U, 0x5U, 0x421C83CCU, 0x1U
#define IOMUXC_PIO5_2_HSP__EFLEXPWM_3_PWM_A1                                                  0x421C0188U, 0x6U, 0x421C81A8U, 0x1U
#define IOMUXC_PIO5_2_HSP__LPSPI_2_SIN                                                        0x421C0188U, 0x8U, 0x421C8228U, 0x1U

#define IOMUXC_PIO5_3_HSP__GPIO_3_GPIO3                                                       0x421C018CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_3_MAIN__XSPI_1_IOFA2                                                      0x421C018CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_3_COMM__ENET_TX_EN                                                        0x421C018CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_3_MAIN__AHB_SRAMC_SRAMC_DA02                                              0x421C018CU, 0x5U, 0x421C83D0U, 0x1U
#define IOMUXC_PIO5_3_HSP__EFLEXPWM_3_PWM_B1                                                  0x421C018CU, 0x6U, 0x421C81B8U, 0x1U
#define IOMUXC_PIO5_3_HSP__LPSPI_2_PCS2                                                       0x421C018CU, 0x8U, 0x421C821CU, 0x1U

#define IOMUXC_PIO5_4_HSP__GPIO_3_GPIO4                                                       0x421C0190U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_4_MAIN__XSPI_1_IOFA3                                                      0x421C0190U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_4_COMM__ENET_RXD0                                                         0x421C0190U, 0x4U, 0x421C808CU, 0x1U
#define IOMUXC_PIO5_4_MAIN__AHB_SRAMC_SRAMC_DA03                                              0x421C0190U, 0x5U, 0x421C83D4U, 0x1U
#define IOMUXC_PIO5_4_HSP__EFLEXPWM_3_PWM_A2                                                  0x421C0190U, 0x6U, 0x421C81ACU, 0x1U
#define IOMUXC_PIO5_4_HSP__LPSPI_2_PCS3                                                       0x421C0190U, 0x8U, 0x421C8220U, 0x1U

#define IOMUXC_PIO5_5_HSP__GPIO_3_GPIO5                                                       0x421C0194U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_5_MAIN__XSPI_1_SCKFA                                                      0x421C0194U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_5_COMM__ENET_RXD1                                                         0x421C0194U, 0x4U, 0x421C8090U, 0x1U
#define IOMUXC_PIO5_5_MAIN__AHB_SRAMC_SRAMC_DA04                                              0x421C0194U, 0x5U, 0x421C83D8U, 0x1U
#define IOMUXC_PIO5_5_HSP__EFLEXPWM_3_PWM_B2                                                  0x421C0194U, 0x6U, 0x421C81BCU, 0x1U
#define IOMUXC_PIO5_5_HSP__LPSPI_2_SCK                                                        0x421C0194U, 0x8U, 0x421C8224U, 0x1U

#define IOMUXC_PIO5_6_HSP__GPIO_3_GPIO6                                                       0x421C0198U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_6_MAIN__XSPI_1_IOFA4                                                      0x421C0198U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_6_COMM__ENET_CRS                                                          0x421C0198U, 0x4U, 0x421C8080U, 0x2U
#define IOMUXC_PIO5_6_MAIN__AHB_SRAMC_SRAMC_DA05                                              0x421C0198U, 0x5U, 0x421C83DCU, 0x1U
#define IOMUXC_PIO5_6_HSP__EFLEXPWM_3_PWM_A3                                                  0x421C0198U, 0x6U, 0x421C81B0U, 0x1U
#define IOMUXC_PIO5_6_HSP__LPSPI_2_PCS1                                                       0x421C0198U, 0x8U, 0x421C8218U, 0x1U

#define IOMUXC_PIO5_7_HSP__GPIO_3_GPIO7                                                       0x421C019CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_7_MAIN__XSPI_1_IOFA5                                                      0x421C019CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_7_COMM__ENET_RX_ER                                                        0x421C019CU, 0x4U, 0x421C80A0U, 0x2U
#define IOMUXC_PIO5_7_MAIN__AHB_SRAMC_SRAMC_DA06                                              0x421C019CU, 0x5U, 0x421C83E0U, 0x1U
#define IOMUXC_PIO5_7_HSP__EFLEXPWM_3_PWM_B3                                                  0x421C019CU, 0x6U, 0x421C81C0U, 0x1U
#define IOMUXC_PIO5_7_HSP__LPSPI_3_SIN                                                        0x421C019CU, 0x8U, 0x421C8240U, 0x0U

#define IOMUXC_PIO5_8_HSP__GPIO_3_GPIO8                                                       0x421C01A0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_8_MAIN__XSPI_1_IOFA6                                                      0x421C01A0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_8_COMM__ENET_MDIO                                                         0x421C01A0U, 0x4U, 0x421C8084U, 0x1U
#define IOMUXC_PIO5_8_MAIN__AHB_SRAMC_SRAMC_DA07                                              0x421C01A0U, 0x5U, 0x421C83E4U, 0x1U
#define IOMUXC_PIO5_8_HSP__LPSPI_3_SOUT                                                       0x421C01A0U, 0x8U, 0x421C8244U, 0x0U

#define IOMUXC_PIO5_9_HSP__GPIO_3_GPIO9                                                       0x421C01A4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_9_MAIN__XSPI_1_IOFA7                                                      0x421C01A4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_9_COMM__ENET_MDC                                                          0x421C01A4U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_9_MAIN__AHB_SRAMC_SRAMC_DA08                                              0x421C01A4U, 0x5U, 0x421C83E8U, 0x1U
#define IOMUXC_PIO5_9_HSP__LPSPI_3_SCK                                                        0x421C01A4U, 0x8U, 0x421C823CU, 0x0U

#define IOMUXC_PIO5_10_HSP__GPIO_3_GPIO10                                                     0x421C01A8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_10_MAIN__XSPI_1_DQSFA                                                     0x421C01A8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_10_COMM__XSPI_FLR_XSPI_FLR_CS                                             0x421C01A8U, 0x3U, 0x421C80E4U, 0x0U
#define IOMUXC_PIO5_10_MAIN__AHB_SRAMC_SRAMC_DA09                                             0x421C01A8U, 0x5U, 0x421C83ECU, 0x1U
#define IOMUXC_PIO5_10_HSP__LPSPI_3_PCS0                                                      0x421C01A8U, 0x8U, 0x421C8230U, 0x0U

#define IOMUXC_PIO5_11_HSP__GPIO_3_GPIO11                                                     0x421C01ACU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_11_MAIN__XSPI_1_SLCKFA_N                                                  0x421C01ACU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_11_MAIN__XSPI_1_PCSFA2                                                    0x421C01ACU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_11_COMM__XSPI_FLR_XSPI_FLR_CLK                                            0x421C01ACU, 0x3U, 0x421C810CU, 0x0U
#define IOMUXC_PIO5_11_COMM__ENET_TXD2                                                        0x421C01ACU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_11_MAIN__AHB_SRAMC_SRAMC_DA10                                             0x421C01ACU, 0x5U, 0x421C83F0U, 0x1U
#define IOMUXC_PIO5_11_HSP__LPSPI_3_PCS1                                                      0x421C01ACU, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO5_12_HSP__GPIO_3_GPIO12                                                     0x421C01B0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_12_MAIN__XSPI_1_IOFA_X16_0                                                0x421C01B0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_12_COMM__XSPI_FLR_XSPI_FLR_DATA0                                          0x421C01B0U, 0x3U, 0x421C80ECU, 0x0U
#define IOMUXC_PIO5_12_COMM__ENET_TXD3                                                        0x421C01B0U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_12_MAIN__AHB_SRAMC_SRAMC_DA11                                             0x421C01B0U, 0x5U, 0x421C83F4U, 0x1U
#define IOMUXC_PIO5_12_HSP__SINC_0_MCLK_OUT0                                                  0x421C01B0U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_12_HSP__SINC_0_MCLK0                                                      0x421C01B0U, 0x7U, 0x421C82B8U, 0x1U
#define IOMUXC_PIO5_12_HSP__LPSPI_3_PCS2                                                      0x421C01B0U, 0x8U, 0x421C8234U, 0x0U
#define IOMUXC_PIO5_12_HSP__FLEXIO_0_FXIO_D28                                                 0x421C01B0U, 0x9U, 0x421C8118U, 0x0U

#define IOMUXC_PIO5_13_HSP__GPIO_3_GPIO13                                                     0x421C01B4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_13_MAIN__XSPI_1_IOFA_X16_1                                                0x421C01B4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_13_COMM__XSPI_FLR_XSPI_FLR_DATA1                                          0x421C01B4U, 0x3U, 0x421C80F0U, 0x0U
#define IOMUXC_PIO5_13_MAIN__AHB_SRAMC_SRAMC_DA12                                             0x421C01B4U, 0x5U, 0x421C83F8U, 0x1U
#define IOMUXC_PIO5_13_HSP__SINC_0_MCLK_OUT1                                                  0x421C01B4U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_13_HSP__SINC_0_MCLK1                                                      0x421C01B4U, 0x7U, 0x421C82BCU, 0x1U
#define IOMUXC_PIO5_13_HSP__LPSPI_3_PCS3                                                      0x421C01B4U, 0x8U, 0x421C8238U, 0x0U
#define IOMUXC_PIO5_13_HSP__FLEXIO_0_FXIO_D29                                                 0x421C01B4U, 0x9U, 0x421C811CU, 0x0U

#define IOMUXC_PIO5_14_HSP__GPIO_3_GPIO14                                                     0x421C01B8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_14_MAIN__XSPI_1_IOFA_X16_2                                                0x421C01B8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_14_COMM__XSPI_FLR_XSPI_FLR_DATA2                                          0x421C01B8U, 0x3U, 0x421C80F4U, 0x0U
#define IOMUXC_PIO5_14_COMM__ENET_RX_CLK                                                      0x421C01B8U, 0x4U, 0x421C8088U, 0x1U
#define IOMUXC_PIO5_14_MAIN__AHB_SRAMC_SRAMC_DA13                                             0x421C01B8U, 0x5U, 0x421C83FCU, 0x1U
#define IOMUXC_PIO5_14_HSP__SINC_0_MCLK_OUT2                                                  0x421C01B8U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_14_HSP__SINC_0_MCLK2                                                      0x421C01B8U, 0x7U, 0x421C82C0U, 0x1U
#define IOMUXC_PIO5_14_HSP__LPSPI_4_SIN                                                       0x421C01B8U, 0x8U, 0x421C8258U, 0x0U
#define IOMUXC_PIO5_14_HSP__FLEXIO_0_FXIO_D30                                                 0x421C01B8U, 0x9U, 0x421C8120U, 0x0U

#define IOMUXC_PIO5_15_HSP__GPIO_3_GPIO15                                                     0x421C01BCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_15_MAIN__XSPI_1_IOFA_X16_3                                                0x421C01BCU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_15_COMM__USDHC_1_CLK                                                      0x421C01BCU, 0x2U, 0x421C80BCU, 0x0U
#define IOMUXC_PIO5_15_COMM__XSPI_FLR_XSPI_FLR_DATA3                                          0x421C01BCU, 0x3U, 0x421C80F8U, 0x0U
#define IOMUXC_PIO5_15_COMM__ENET_RXD2                                                        0x421C01BCU, 0x4U, 0x421C8094U, 0x1U
#define IOMUXC_PIO5_15_MAIN__AHB_SRAMC_SRAMC_DA14                                             0x421C01BCU, 0x5U, 0x421C8400U, 0x1U
#define IOMUXC_PIO5_15_HSP__SINC_0_MCLK3                                                      0x421C01BCU, 0x7U, 0x421C82C4U, 0x1U
#define IOMUXC_PIO5_15_HSP__LPSPI_4_SOUT                                                      0x421C01BCU, 0x8U, 0x421C825CU, 0x0U
#define IOMUXC_PIO5_15_HSP__FLEXIO_0_FXIO_D31                                                 0x421C01BCU, 0x9U, 0x421C8124U, 0x0U

#define IOMUXC_PIO5_16_HSP__GPIO_3_GPIO16                                                     0x421C01C0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_16_MAIN__XSPI_1_DQS1FA                                                    0x421C01C0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_16_COMM__USDHC_1_CMD                                                      0x421C01C0U, 0x2U, 0x421C80C0U, 0x0U
#define IOMUXC_PIO5_16_COMM__XSPI_FLR_XSPI_FLR_DQS                                            0x421C01C0U, 0x3U, 0x421C80E8U, 0x0U
#define IOMUXC_PIO5_16_COMM__ENET_RXD3                                                        0x421C01C0U, 0x4U, 0x421C8098U, 0x1U
#define IOMUXC_PIO5_16_MAIN__AHB_SRAMC_SRAMC_DA15                                             0x421C01C0U, 0x5U, 0x421C8404U, 0x1U
#define IOMUXC_PIO5_16_HSP__SINC_0_MBIT0                                                      0x421C01C0U, 0x7U, 0x421C82A8U, 0x1U
#define IOMUXC_PIO5_16_HSP__LPSPI_4_SCK                                                       0x421C01C0U, 0x8U, 0x421C8254U, 0x0U

#define IOMUXC_PIO5_17_HSP__GPIO_3_GPIO17                                                     0x421C01C4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_17_MAIN__XSPI_1_IOFA_X16_4                                                0x421C01C4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_17_COMM__USDHC_1_DAT0                                                     0x421C01C4U, 0x2U, 0x421C80C4U, 0x0U
#define IOMUXC_PIO5_17_COMM__XSPI_FLR_XSPI_FLR_DATA4                                          0x421C01C4U, 0x3U, 0x421C80FCU, 0x0U
#define IOMUXC_PIO5_17_COMM__ENET_RX_EN                                                       0x421C01C4U, 0x4U, 0x421C809CU, 0x1U
#define IOMUXC_PIO5_17_MAIN__AHB_SRAMC_SRAMC_WEB                                              0x421C01C4U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_17_HSP__SINC_0_MBIT1                                                      0x421C01C4U, 0x7U, 0x421C82ACU, 0x1U
#define IOMUXC_PIO5_17_HSP__LPSPI_4_PCS0                                                      0x421C01C4U, 0x8U, 0x421C8248U, 0x0U
#define IOMUXC_PIO5_17_HSP__FLEXIO_2_FXIO_D28                                                 0x421C01C4U, 0x9U, 0x421C8128U, 0x0U

#define IOMUXC_PIO5_18_HSP__GPIO_3_GPIO18                                                     0x421C01C8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_18_MAIN__XSPI_1_IOFA_X16_5                                                0x421C01C8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_18_COMM__USDHC_1_DAT1                                                     0x421C01C8U, 0x2U, 0x421C80C8U, 0x0U
#define IOMUXC_PIO5_18_COMM__XSPI_FLR_XSPI_FLR_DATA5                                          0x421C01C8U, 0x3U, 0x421C8100U, 0x0U
#define IOMUXC_PIO5_18_COMM__ENET_TX_ER                                                       0x421C01C8U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_18_MAIN__AHB_SRAMC_SRAMC_OEB                                              0x421C01C8U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_18_HSP__SINC_0_MBIT2                                                      0x421C01C8U, 0x7U, 0x421C82B0U, 0x1U
#define IOMUXC_PIO5_18_HSP__LPSPI_4_PCS1                                                      0x421C01C8U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_18_HSP__FLEXIO_2_FXIO_D29                                                 0x421C01C8U, 0x9U, 0x421C812CU, 0x0U

#define IOMUXC_PIO5_19_HSP__GPIO_3_GPIO19                                                     0x421C01CCU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_19_MAIN__XSPI_1_IOFA_X16_6                                                0x421C01CCU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_19_COMM__USDHC_1_DAT2                                                     0x421C01CCU, 0x2U, 0x421C80CCU, 0x0U
#define IOMUXC_PIO5_19_COMM__XSPI_FLR_XSPI_FLR_DATA6                                          0x421C01CCU, 0x3U, 0x421C8104U, 0x0U
#define IOMUXC_PIO5_19_COMM__ENET_COL                                                         0x421C01CCU, 0x4U, 0x421C807CU, 0x2U
#define IOMUXC_PIO5_19_MAIN__AHB_SRAMC_SRAMC_ADVB                                             0x421C01CCU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_19_HSP__SINC_0_MBIT3                                                      0x421C01CCU, 0x7U, 0x421C82B4U, 0x1U
#define IOMUXC_PIO5_19_HSP__LPSPI_4_PCS2                                                      0x421C01CCU, 0x8U, 0x421C824CU, 0x0U
#define IOMUXC_PIO5_19_HSP__FLEXIO_2_FXIO_D30                                                 0x421C01CCU, 0x9U, 0x421C8130U, 0x0U

#define IOMUXC_PIO5_20_HSP__GPIO_3_GPIO20                                                     0x421C01D0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_20_MAIN__XSPI_1_IOFA_X16_7                                                0x421C01D0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_20_COMM__USDHC_1_DAT3                                                     0x421C01D0U, 0x2U, 0x421C80D0U, 0x0U
#define IOMUXC_PIO5_20_COMM__XSPI_FLR_XSPI_FLR_DATA7                                          0x421C01D0U, 0x3U, 0x421C8108U, 0x0U
#define IOMUXC_PIO5_20_MAIN__AHB_SRAMC_SRAMC_WP0                                              0x421C01D0U, 0x5U, 0x421C8408U, 0x2U
#define IOMUXC_PIO5_20_HSP__SINC_0_BREAK                                                      0x421C01D0U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO5_20_HSP__LPSPI_4_PCS3                                                      0x421C01D0U, 0x8U, 0x421C8250U, 0x0U
#define IOMUXC_PIO5_20_HSP__FLEXIO_2_FXIO_D31                                                 0x421C01D0U, 0x9U, 0x421C8134U, 0x0U

#define IOMUXC_PIO6_0_HSP__GPIO_4_GPIO0                                                       0x421C0200U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_0_MAIN__XSPI_0_SCKFA                                                      0x421C0200U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_0_HSP__LPSPI_3_SCK                                                        0x421C0200U, 0x8U, 0x421C823CU, 0x1U

#define IOMUXC_PIO6_1_HSP__GPIO_4_GPIO1                                                       0x421C0204U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_1_MAIN__XSPI_0_PCSFA1                                                     0x421C0204U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_1_HSP__LPSPI_3_PCS0                                                       0x421C0204U, 0x8U, 0x421C8230U, 0x1U

#define IOMUXC_PIO6_2_HSP__GPIO_4_GPIO2                                                       0x421C0208U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_2_MAIN__XSPI_0_IOFA0                                                      0x421C0208U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_2_HSP__LPSPI_3_SOUT                                                       0x421C0208U, 0x8U, 0x421C8244U, 0x1U

#define IOMUXC_PIO6_3_HSP__GPIO_4_GPIO3                                                       0x421C020CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_3_MAIN__XSPI_0_IOFA1                                                      0x421C020CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_3_HSP__LPSPI_3_SIN                                                        0x421C020CU, 0x8U, 0x421C8240U, 0x1U

#define IOMUXC_PIO6_4_HSP__GPIO_4_GPIO4                                                       0x421C0210U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_4_MAIN__XSPI_0_IOFA2                                                      0x421C0210U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_4_HSP__LPSPI_3_PCS2                                                       0x421C0210U, 0x8U, 0x421C8234U, 0x1U

#define IOMUXC_PIO6_5_HSP__GPIO_4_GPIO5                                                       0x421C0214U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_5_MAIN__XSPI_0_IOFA3                                                      0x421C0214U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_5_HSP__LPSPI_3_PCS3                                                       0x421C0214U, 0x8U, 0x421C8238U, 0x1U

#define IOMUXC_PIO6_6_HSP__GPIO_4_GPIO6                                                       0x421C0218U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_6_MAIN__XSPI_0_DQSFA                                                      0x421C0218U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_6_HSP__LPSPI_4_PCS3                                                       0x421C0218U, 0x8U, 0x421C8250U, 0x1U

#define IOMUXC_PIO6_7_HSP__GPIO_4_GPIO7                                                       0x421C021CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_7_MAIN__XSPI_0_IOFA4                                                      0x421C021CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_7_COMM__USDHC_0_RESET_B                                                   0x421C021CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_7_HSP__EFLEXPWM_2_PWM_A0                                                  0x421C021CU, 0x5U, 0x421C8174U, 0x2U
#define IOMUXC_PIO6_7_HSP__LPSPI_4_SOUT                                                       0x421C021CU, 0x8U, 0x421C825CU, 0x1U
#define IOMUXC_PIO6_7_HSP__LPUART_3_TXD                                                       0x421C021CU, 0x9U, 0x421C828CU, 0x2U

#define IOMUXC_PIO6_8_HSP__GPIO_4_GPIO8                                                       0x421C0220U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_8_MAIN__XSPI_0_IOFA5                                                      0x421C0220U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_8_COMM__USDHC_0_CD_B                                                      0x421C0220U, 0x3U, 0x421C80B4U, 0x1U
#define IOMUXC_PIO6_8_HSP__EFLEXPWM_2_PWM_B0                                                  0x421C0220U, 0x5U, 0x421C8184U, 0x2U
#define IOMUXC_PIO6_8_HSP__LPSPI_4_SIN                                                        0x421C0220U, 0x8U, 0x421C8258U, 0x1U
#define IOMUXC_PIO6_8_HSP__LPUART_3_RXD                                                       0x421C0220U, 0x9U, 0x421C8288U, 0x2U

#define IOMUXC_PIO6_9_HSP__GPIO_4_GPIO9                                                       0x421C0224U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_9_MAIN__XSPI_0_IOFA6                                                      0x421C0224U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_9_COMM__USDHC_0_WP                                                        0x421C0224U, 0x3U, 0x421C80B8U, 0x1U
#define IOMUXC_PIO6_9_HSP__EFLEXPWM_2_PWM_A1                                                  0x421C0224U, 0x5U, 0x421C8178U, 0x2U
#define IOMUXC_PIO6_9_HSP__LPSPI_4_PCS2                                                       0x421C0224U, 0x8U, 0x421C824CU, 0x1U
#define IOMUXC_PIO6_9_HSP__LPUART_4_TXD                                                       0x421C0224U, 0x9U, 0x421C8298U, 0x3U

#define IOMUXC_PIO6_10_HSP__GPIO_4_GPIO10                                                     0x421C0228U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_10_MAIN__XSPI_0_IOFA7                                                     0x421C0228U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_10_HSP__EFLEXPWM_2_PWM_B1                                                 0x421C0228U, 0x5U, 0x421C8188U, 0x2U
#define IOMUXC_PIO6_10_HSP__LPSPI_4_PCS3                                                      0x421C0228U, 0x8U, 0x421C8250U, 0x2U
#define IOMUXC_PIO6_10_HSP__LPUART_4_RXD                                                      0x421C0228U, 0x9U, 0x421C8294U, 0x3U

#define IOMUXC_PIO6_11_HSP__GPIO_4_GPIO11                                                     0x421C022CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_11_MAIN__XSPI_0_PCSFA2                                                    0x421C022CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_11_COMM__USDHC_0_VSELECT                                                  0x421C022CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_11_HSP__EFLEXPWM_2_PWM_A2                                                 0x421C022CU, 0x5U, 0x421C817CU, 0x1U
#define IOMUXC_PIO6_11_HSP__LPSPI_4_PCS0                                                      0x421C022CU, 0x8U, 0x421C8248U, 0x1U
#define IOMUXC_PIO6_11_HSP__LPUART_5_TXD                                                      0x421C022CU, 0x9U, 0x421C82A4U, 0x3U

#define IOMUXC_PIO6_12_HSP__GPIO_4_GPIO12                                                     0x421C0230U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_12_MAIN__XSPI_0_SLCKFA_N                                                  0x421C0230U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO6_12_HSP__EFLEXPWM_2_PWM_B2                                                 0x421C0230U, 0x5U, 0x421C818CU, 0x1U
#define IOMUXC_PIO6_12_HSP__LPSPI_4_SCK                                                       0x421C0230U, 0x8U, 0x421C8254U, 0x1U
#define IOMUXC_PIO6_12_HSP__LPUART_5_RXD                                                      0x421C0230U, 0x9U, 0x421C82A0U, 0x3U

#define IOMUXC_PIO7_0_HSP__GPIO_4_GPIO13                                                      0x421C0280U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_0_COMM__USDHC_0_DAT4                                                      0x421C0280U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_0_COMM__XSPI_FLR_XSPI_FLR_DATA0                                           0x421C0280U, 0x2U, 0x421C80ECU, 0x1U
#define IOMUXC_PIO7_0_COMM__USDHC_1_DAT0                                                      0x421C0280U, 0x3U, 0x421C80C4U, 0x1U
#define IOMUXC_PIO7_0_HSP__FLEXIO_0_FXIO_D28                                                  0x421C0280U, 0x4U, 0x421C8118U, 0x1U
#define IOMUXC_PIO7_0_HSP__EFLEXPWM_3_PWM_A0                                                  0x421C0280U, 0x5U, 0x421C81A4U, 0x2U
#define IOMUXC_PIO7_0_HSP__LPSPI_1_SIN                                                        0x421C0280U, 0x8U, 0x421C820CU, 0x2U

#define IOMUXC_PIO7_1_HSP__GPIO_4_GPIO14                                                      0x421C0284U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_1_COMM__USDHC_0_DAT5                                                      0x421C0284U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_1_COMM__XSPI_FLR_XSPI_FLR_DATA1                                           0x421C0284U, 0x2U, 0x421C80F0U, 0x1U
#define IOMUXC_PIO7_1_COMM__USDHC_1_DAT1                                                      0x421C0284U, 0x3U, 0x421C80C8U, 0x1U
#define IOMUXC_PIO7_1_HSP__FLEXIO_0_FXIO_D29                                                  0x421C0284U, 0x4U, 0x421C811CU, 0x1U
#define IOMUXC_PIO7_1_HSP__EFLEXPWM_3_PWM_B0                                                  0x421C0284U, 0x5U, 0x421C81B4U, 0x2U
#define IOMUXC_PIO7_1_HSP__LPSPI_1_PCS2                                                       0x421C0284U, 0x8U, 0x421C8200U, 0x2U
#define IOMUXC_PIO7_1_HSP__LPUART_3_TXD                                                       0x421C0284U, 0x9U, 0x421C828CU, 0x3U

#define IOMUXC_PIO7_2_HSP__GPIO_4_GPIO15                                                      0x421C0288U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_2_COMM__USDHC_0_DAT6                                                      0x421C0288U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_2_COMM__XSPI_FLR_XSPI_FLR_DATA2                                           0x421C0288U, 0x2U, 0x421C80F4U, 0x1U
#define IOMUXC_PIO7_2_COMM__USDHC_1_DAT2                                                      0x421C0288U, 0x3U, 0x421C80CCU, 0x1U
#define IOMUXC_PIO7_2_HSP__FLEXIO_0_FXIO_D30                                                  0x421C0288U, 0x4U, 0x421C8120U, 0x1U
#define IOMUXC_PIO7_2_HSP__EFLEXPWM_3_PWM_A1                                                  0x421C0288U, 0x5U, 0x421C81A8U, 0x2U
#define IOMUXC_PIO7_2_HSP__LPSPI_1_PCS1                                                       0x421C0288U, 0x8U, 0x421C81FCU, 0x2U
#define IOMUXC_PIO7_2_HSP__LPUART_3_RXD                                                       0x421C0288U, 0x9U, 0x421C8288U, 0x3U

#define IOMUXC_PIO7_3_HSP__GPIO_4_GPIO16                                                      0x421C028CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_3_COMM__USDHC_0_DAT7                                                      0x421C028CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_3_COMM__XSPI_FLR_XSPI_FLR_DATA3                                           0x421C028CU, 0x2U, 0x421C80F8U, 0x1U
#define IOMUXC_PIO7_3_COMM__USDHC_1_DAT3                                                      0x421C028CU, 0x3U, 0x421C80D0U, 0x1U
#define IOMUXC_PIO7_3_HSP__FLEXIO_0_FXIO_D31                                                  0x421C028CU, 0x4U, 0x421C8124U, 0x1U
#define IOMUXC_PIO7_3_HSP__EFLEXPWM_3_PWM_B1                                                  0x421C028CU, 0x5U, 0x421C81B8U, 0x2U
#define IOMUXC_PIO7_3_HSP__LPSPI_1_PCS0                                                       0x421C028CU, 0x8U, 0x421C81F8U, 0x2U
#define IOMUXC_PIO7_3_HSP__LPUART_3_CTS_B                                                     0x421C028CU, 0x9U, 0x421C8284U, 0x2U

#define IOMUXC_PIO7_4_HSP__GPIO_4_GPIO17                                                      0x421C0290U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_4_COMM__USDHC_0_DS                                                        0x421C0290U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_4_COMM__XSPI_FLR_XSPI_FLR_DQS                                             0x421C0290U, 0x2U, 0x421C80E8U, 0x1U
#define IOMUXC_PIO7_4_COMM__USDHC_1_CMD                                                       0x421C0290U, 0x3U, 0x421C80C0U, 0x1U
#define IOMUXC_PIO7_4_HSP__EFLEXPWM_3_PWM_A2                                                  0x421C0290U, 0x5U, 0x421C81ACU, 0x2U
#define IOMUXC_PIO7_4_HSP__LPSPI_1_SOUT                                                       0x421C0290U, 0x8U, 0x421C8210U, 0x2U
#define IOMUXC_PIO7_4_HSP__LPUART_3_RTS_B                                                     0x421C0290U, 0x9U, 0x00000000U, 0x0U

#define IOMUXC_PIO7_5_HSP__GPIO_4_GPIO18                                                      0x421C0294U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_5_COMM__XSPI_FLR_XSPI_FLR_CLK                                             0x421C0294U, 0x2U, 0x421C810CU, 0x1U
#define IOMUXC_PIO7_5_COMM__USDHC_1_CLK                                                       0x421C0294U, 0x3U, 0x421C80BCU, 0x1U
#define IOMUXC_PIO7_5_HSP__EFLEXPWM_3_PWM_B2                                                  0x421C0294U, 0x5U, 0x421C81BCU, 0x2U
#define IOMUXC_PIO7_5_HSP__LPSPI_1_SCK                                                        0x421C0294U, 0x8U, 0x421C8208U, 0x2U

#define IOMUXC_PIO7_6_HSP__GPIO_4_GPIO19                                                      0x421C0298U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_6_COMM__USDHC_0_CMD                                                       0x421C0298U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_6_COMM__XSPI_FLR_XSPI_FLR_CS                                              0x421C0298U, 0x2U, 0x421C80E4U, 0x1U
#define IOMUXC_PIO7_6_HSP__EFLEXPWM_0_PWM_A0                                                  0x421C0298U, 0x5U, 0x421C8138U, 0x1U
#define IOMUXC_PIO7_6_HSP__LPSPI_2_SOUT                                                       0x421C0298U, 0x8U, 0x421C822CU, 0x2U

#define IOMUXC_PIO7_7_HSP__GPIO_4_GPIO20                                                      0x421C029CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_7_COMM__USDHC_0_CLK                                                       0x421C029CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_7_HSP__EFLEXPWM_0_PWM_B0                                                  0x421C029CU, 0x5U, 0x421C8144U, 0x1U
#define IOMUXC_PIO7_7_HSP__LPSPI_2_SCK                                                        0x421C029CU, 0x8U, 0x421C8224U, 0x2U

#define IOMUXC_PIO7_8_HSP__GPIO_4_GPIO21                                                      0x421C02A0U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_8_COMM__USDHC_0_DAT0                                                      0x421C02A0U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_8_COMM__XSPI_FLR_XSPI_FLR_DATA4                                           0x421C02A0U, 0x2U, 0x421C80FCU, 0x1U
#define IOMUXC_PIO7_8_HSP__FLEXIO_2_FXIO_D28                                                  0x421C02A0U, 0x4U, 0x421C8128U, 0x1U
#define IOMUXC_PIO7_8_HSP__EFLEXPWM_0_PWM_A1                                                  0x421C02A0U, 0x5U, 0x421C813CU, 0x1U
#define IOMUXC_PIO7_8_HSP__LPSPI_2_SIN                                                        0x421C02A0U, 0x8U, 0x421C8228U, 0x2U
#define IOMUXC_PIO7_8_HSP__LPUART_4_RTS_B                                                     0x421C02A0U, 0x9U, 0x00000000U, 0x0U

#define IOMUXC_PIO7_9_HSP__GPIO_4_GPIO22                                                      0x421C02A4U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_9_COMM__USDHC_0_DAT1                                                      0x421C02A4U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_9_COMM__XSPI_FLR_XSPI_FLR_DATA5                                           0x421C02A4U, 0x2U, 0x421C8100U, 0x1U
#define IOMUXC_PIO7_9_HSP__FLEXIO_2_FXIO_D29                                                  0x421C02A4U, 0x4U, 0x421C812CU, 0x1U
#define IOMUXC_PIO7_9_HSP__EFLEXPWM_0_PWM_B1                                                  0x421C02A4U, 0x5U, 0x421C8148U, 0x1U
#define IOMUXC_PIO7_9_HSP__LPSPI_2_PCS0                                                       0x421C02A4U, 0x8U, 0x421C8214U, 0x2U
#define IOMUXC_PIO7_9_HSP__LPUART_4_CTS_B                                                     0x421C02A4U, 0x9U, 0x421C8290U, 0x3U

#define IOMUXC_PIO7_10_HSP__GPIO_4_GPIO23                                                     0x421C02A8U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_10_COMM__USDHC_0_DAT2                                                     0x421C02A8U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_10_COMM__XSPI_FLR_XSPI_FLR_DATA6                                          0x421C02A8U, 0x2U, 0x421C8104U, 0x1U
#define IOMUXC_PIO7_10_HSP__FLEXIO_2_FXIO_D30                                                 0x421C02A8U, 0x4U, 0x421C8130U, 0x1U
#define IOMUXC_PIO7_10_HSP__EFLEXPWM_0_PWM_A2                                                 0x421C02A8U, 0x5U, 0x421C8140U, 0x1U
#define IOMUXC_PIO7_10_HSP__LPSPI_2_PCS1                                                      0x421C02A8U, 0x8U, 0x421C8218U, 0x2U
#define IOMUXC_PIO7_10_HSP__LPUART_4_TXD                                                      0x421C02A8U, 0x9U, 0x00000000U, 0x0U

#define IOMUXC_PIO7_11_HSP__GPIO_4_GPIO24                                                     0x421C02ACU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_11_COMM__USDHC_0_DAT3                                                     0x421C02ACU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO7_11_COMM__XSPI_FLR_XSPI_FLR_DATA7                                          0x421C02ACU, 0x2U, 0x421C8108U, 0x1U
#define IOMUXC_PIO7_11_HSP__FLEXIO_2_FXIO_D31                                                 0x421C02ACU, 0x4U, 0x421C8134U, 0x1U
#define IOMUXC_PIO7_11_HSP__EFLEXPWM_0_PWM_B2                                                 0x421C02ACU, 0x5U, 0x421C814CU, 0x1U
#define IOMUXC_PIO7_11_HSP__LPSPI_2_PCS2                                                      0x421C02ACU, 0x8U, 0x421C821CU, 0x2U
#define IOMUXC_PIO7_11_HSP__LPUART_4_RXD                                                      0x421C02ACU, 0x9U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_0_WAKE__GPIO_GPIO0                                                        0x46220000U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__ACMP_3_OUT                                                        0x46220000U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__LPI2C_0_SDA                                                       0x46220000U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__LPSPI_SIN                                                         0x46220000U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__LPUART_1_CTS_B                                                    0x46220000U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__LPTMR_0_ALT0                                                      0x46220000U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_0_WAKE__QTPM_CH0                                                          0x46220000U, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_1_WAKE__GPIO_GPIO1                                                        0x46220004U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__ACMP_2_OUT                                                        0x46220004U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__LPI2C_0_SCL                                                       0x46220004U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__LPSPI_PCS0                                                        0x46220004U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__LPUART_1_RTS_B                                                    0x46220004U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__LPTMR_0_ALT1                                                      0x46220004U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_1_WAKE__QTPM_CH1                                                          0x46220004U, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_2_WAKE__GPIO_GPIO2                                                        0x46220008U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_2_WAKE__ACMP_1_OUT                                                        0x46220008U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_2_WAKE__LPSPI_SCK                                                         0x46220008U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_2_WAKE__LPUART_1_TXD                                                      0x46220008U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_2_WAKE__LPTMR_0_ALT2                                                      0x46220008U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_2_WAKE__QTPM_CH2                                                          0x46220008U, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_3_WAKE__GPIO_GPIO3                                                        0x4622000CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__ACMP_0_OUT                                                        0x4622000CU, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__EWM_OUT_B                                                         0x4622000CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__LPSPI_SOUT                                                        0x4622000CU, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__XBAR_INOUT0                                                       0x4622000CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__LPUART_1_RXD                                                      0x4622000CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__LPTMR_0_ALT3                                                      0x4622000CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_3_WAKE__QTPM_CH3                                                          0x4622000CU, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_4_WAKE__GPIO_GPIO4                                                        0x46220010U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_BOOT_MODE0                                                              0x46220010U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__LPSPI_PCS1                                                        0x46220010U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__XBAR_INOUT1                                                       0x46220010U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__LPUART_0_TXD                                                      0x46220010U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__FREQME_CLK_OUT                                                    0x46220010U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__LPTMR_1_ALT0                                                      0x46220010U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_4_WAKE__QTPM_CH4                                                          0x46220010U, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_5_WAKE__GPIO_GPIO5                                                        0x46220014U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_BOOT_MODE1                                                              0x46220014U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_WAKE__XBAR_INOUT2                                                       0x46220014U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_WAKE__LPUART_0_RXD                                                      0x46220014U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_VBAT__RTC_CLKOUT                                                        0x46220014U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_WAKE__LPTMR_1_ALT1                                                      0x46220014U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_5_WAKE__QTPM_CH5                                                          0x46220014U, 0x8U, 0x00000000U, 0x0U

#define IOMUXC_PIO1_6_WAKE__GPIO_GPIO6                                                        0x46220018U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__LPI2C_0_SDA                                                       0x46220018U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__XBAR_INOUT3                                                       0x46220018U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__LPUART_0_CTS_B                                                    0x46220018U, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__MICFIL_PDM_DATA01                                                 0x46220018U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__LPTMR_1_ALT2                                                      0x46220018U, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_WAKE__QTPM_CH6                                                          0x46220018U, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_6_JTAGC_TCK                                                               0x46220018U, 0xFU, 0x00000000U, 0x0U

#define IOMUXC_PIO1_7_WAKE__GPIO_GPIO7                                                        0x4622001CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__LPI2C_0_SCL                                                       0x4622001CU, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__XBAR_INOUT4                                                       0x4622001CU, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__LPUART_0_RTS_B                                                    0x4622001CU, 0x5U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__MICFIL_PDM_CLK                                                    0x4622001CU, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__LPTMR_1_ALT3                                                      0x4622001CU, 0x7U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_WAKE__QTPM_CH7                                                          0x4622001CU, 0x8U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_7_JTAGC_TMS                                                               0x4622001CU, 0xFU, 0x00000000U, 0x0U

#define IOMUXC_PIO1_8_WAKE__GPIO_GPIO8                                                        0x46220020U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_WAKE__I3C_SDA                                                           0x46220020U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_WAKE__LPI2C_1_SDA                                                       0x46220020U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_WAKE__LPSPI_PCS2                                                        0x46220020U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_WAKE__XBAR_INOUT5                                                       0x46220020U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_WAKE__MICFIL_PDM_DATA01                                                 0x46220020U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_8_JTAGC_TDI                                                               0x46220020U, 0xFU, 0x00000000U, 0x0U

#define IOMUXC_PIO1_9_WAKE__GPIO_GPIO9                                                        0x46220024U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_WAKE__I3C_SCL                                                           0x46220024U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_WAKE__LPI2C_1_SCL                                                       0x46220024U, 0x2U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_WAKE__LPSPI_PCS3                                                        0x46220024U, 0x3U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_WAKE__XBAR_INOUT6                                                       0x46220024U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_WAKE__MICFIL_PDM_CLK                                                    0x46220024U, 0x6U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_9_JTAGC_TDO                                                               0x46220024U, 0xFU, 0x00000000U, 0x0U

#define IOMUXC_PIO1_10_WAKE__GPIO_GPIO10                                                      0x46220028U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_10_WAKE__I3C_PUR                                                          0x46220028U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_10_WAKE__XBAR_INOUT7                                                      0x46220028U, 0x4U, 0x00000000U, 0x0U
#define IOMUXC_PIO1_10_JTAGC_TRSTN                                                            0x46220028U, 0xFU, 0x00000000U, 0x0U

#define IOMUXC_PIO0_0_VBAT__GPIO_GPIO0                                                        0x46360000U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_0_VBAT__PMIC_MODE0                                                        0x46360000U, 0x1U, 0x00000000U, 0x0U

#define IOMUXC_PIO0_1_VBAT__GPIO_GPIO1                                                        0x46360004U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_1_VBAT__PMIC_MODE1                                                        0x46360004U, 0x1U, 0x00000000U, 0x0U

#define IOMUXC_PIO0_2_VBAT__GPIO_GPIO2                                                        0x46360008U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_2_VBAT__TDET_TAMPER0                                                      0x46360008U, 0x1U, 0x00000000U, 0x0U

#define IOMUXC_PIO0_3_VBAT__GPIO_GPIO3                                                        0x4636000CU, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_3_VBAT__TDET_TAMPER1                                                      0x4636000CU, 0x1U, 0x00000000U, 0x0U

#define IOMUXC_PIO0_4_VBAT__GPIO_GPIO4                                                        0x46360010U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_4_ON_OFF                                                                  0x46360010U, 0x1U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_5_VBAT__GPIO_GPIO5                                                        0x46360014U, 0x0U, 0x00000000U, 0x0U
#define IOMUXC_PIO0_5_PMIC_ON_REQ                                                             0x46360014U, 0x1U, 0x00000000U, 0x0U




/*@}*/

#define IOMUXC_GPR_SAIMCLK_LOWBITMASK (0x7U)
#define IOMUXC_GPR_SAIMCLK_HIGHBITMASK (0x3U)

typedef enum _iomuxc_mqs_pwm_oversample_rate
{
    kIOMUXC_MqsPwmOverSampleRate32 = 0, /* MQS PWM over sampling rate 32. */
    kIOMUXC_MqsPwmOverSampleRate64 = 1  /* MQS PWM over sampling rate 64. */
} iomuxc_mqs_pwm_oversample_rate_t;

#if defined(__cplusplus)
extern "C" {
#endif /*_cplusplus */

/*! @name Configuration */
/*@{*/

/*!
 * @brief Sets the IOMUXC pin mux mode.
 * @note The first five parameters can be filled with the pin function ID macros.
 *
 * This is an example to set the PTA6 as the lpuart0_tx:
 * @code
 * IOMUXC_SetPinMux(IOMUXC_PTA6_LPUART0_TX, 0);
 * @endcode
 *
 * This is an example to set the PTA0 as GPIOA0:
 * @code
 * IOMUXC_SetPinMux(IOMUXC_PTA0_GPIOA0, 0);
 * @endcode
 *
 * @param muxRegister  The pin mux register.
 * @param muxMode      The pin mux mode.
 * @param inputRegister The select input register.
 * @param inputDaisy   The input daisy.
 * @param configRegister  The config register.
 * @param inputOnfield   Software input on field.
 */
static inline void IOMUXC_SetPin_Mux_Config(uint32_t muxRegister,
                                    uint32_t muxMode,
                                    uint32_t inputRegister,
                                    uint32_t inputDaisy,
                                    uint32_t configValue)
{
    /*mux and config are now in the same register*/
    if (muxRegister != 0UL)
    {
        *((volatile uint32_t *)muxRegister) = IOMUXC_PIO_MUX_MODE(muxMode) | configValue;
    }

    if (inputRegister != 0UL)
    {
        *((volatile uint32_t *)inputRegister) = inputDaisy;
    }
}

#if defined(__cplusplus)
}
#endif /*_cplusplus */

/*! @}*/

#endif /* _FSL_IOMUXC_H_ */
