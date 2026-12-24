/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FSL_EDMA_SOC_H_
#define FSL_EDMA_SOC_H_

#include "fsl_common.h"

/*!
 * @addtogroup edma_soc
 * @{
 */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @name Driver version */
/*! @{ */
/*! @brief Driver version 2.0.0. */
#define FSL_EDMA_SOC_DRIVER_VERSION (MAKE_VERSION(2, 0, 0))
/*! @} */

/*! @brief DMA IP version: the NSS eDMA (DMA5), 32 channels, used from the NSS core. */
#define FSL_EDMA_SOC_IP_DMA5 (1)

/*! @brief DMA base table */
#define EDMA_BASE_PTRS \
    {                  \
        NSS__EDMA5     \
    }

/*! @brief DMA channel done interrupts */
#define EDMA_CHN_IRQS                                                                                                \
    {                                                                                                                \
        {                                                                                                            \
            EDMA_CH0_IRQn, EDMA_CH1_IRQn, EDMA_CH2_IRQn, EDMA_CH3_IRQn, EDMA_CH4_IRQn, EDMA_CH5_IRQn, EDMA_CH6_IRQn, \
                EDMA_CH7_IRQn, EDMA_CH8_IRQn, EDMA_CH9_IRQn, EDMA_CH10_IRQn, EDMA_CH11_IRQn, EDMA_CH12_IRQn,         \
                EDMA_CH13_IRQn, EDMA_CH14_IRQn, EDMA_CH15_IRQn, EDMA_CH16_IRQn, EDMA_CH17_IRQn, EDMA_CH18_IRQn,      \
                EDMA_CH19_IRQn, EDMA_CH20_IRQn, EDMA_CH21_IRQn, EDMA_CH22_IRQn, EDMA_CH23_IRQn, EDMA_CH24_IRQn,      \
                EDMA_CH25_IRQn, EDMA_CH26_IRQn, EDMA_CH27_IRQn, EDMA_CH28_IRQn, EDMA_CH29_IRQn, EDMA_CH30_IRQn,      \
                EDMA_CH31_IRQn                                                                                       \
        }                                                                                                            \
    }

/*! @brief Channel register blocks: the first at offset 0x1000, then one every 0x80. */
#define EDMA_CHANNEL_OFFSET           0x1000U
#define EDMA_CHANNEL_ARRAY_STEP(base) 0x80U

/*!
 * @brief Register field names the eDMA driver uses.
 *
 * The register header names this eDMA module DMA5 (PERI_DMA5.h); the driver uses the DMA_ names of the
 * other eDMA register headers.
 */
#define DMA_CH_CSR_ACTIVE_MASK DMA5_CH_CSR_ACTIVE_MASK
#define DMA_CH_CSR_DONE_MASK   DMA5_CH_CSR_DONE_MASK
#define DMA_CH_CSR_DONE_SHIFT  DMA5_CH_CSR_DONE_SHIFT
#define DMA_CH_CSR_EARQ_MASK   DMA5_CH_CSR_EARQ_MASK
#define DMA_CH_CSR_EEI_MASK    DMA5_CH_CSR_EEI_MASK
#define DMA_CH_CSR_ERQ_MASK    DMA5_CH_CSR_ERQ_MASK
#define DMA_CH_ES_ERR_MASK     DMA5_CH_ES_ERR_MASK
#define DMA_CH_ES_ERR_SHIFT    DMA5_CH_ES_ERR_SHIFT
#define DMA_CH_INT_INT_MASK    DMA5_CH_INT_INT_MASK
#define DMA_CH_PRI_APL         DMA5_CH_PRI_APL
#define DMA_CH_PRI_DPA         DMA5_CH_PRI_DPA
#define DMA_CH_PRI_ECP         DMA5_CH_PRI_ECP

/*! @} */

#endif /* FSL_EDMA_SOC_H_ */
