/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef FSL_NSS_EVENT_H_
#define FSL_NSS_EVENT_H_

#include "fsl_common.h"

/*!
 * @addtogroup nss_event
 * @{
 *
 * Driver of the NSS event bus, the NSS counterpart of fsl_event_ctrl. It covers the NSS
 * EVENT_BUS block and the blocks around it that every function finds by itself:
 * - EVENT_BUS: 57 lines, their latches, the programmable lines 40-55, the CM55 interrupts
 *   35-42 and the U85 modulo event;
 * - CSSEVENT_GEN and DSSEVENT_GEN: sync and eDMA events from the NSS to the CSS and the ADSS;
 * - DMA_HWREQ: NSS lines as eDMA hardware requests.
 * The blocks are reachable from the NSS core and from the CSS.
 */

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @name Driver version */
/*! @{ */
/*! @brief NSS event driver version 1.0.0. */
#define FSL_NSS_EVENT_DRIVER_VERSION (MAKE_VERSION(1, 0, 0))
/*! @} */

/*!
 * @brief NSS event status, in the event controller status group after the codes of fsl_event_ctrl.
 */
enum _nss_event_status
{
    kStatus_NssEvent_InvalidParam = MAKE_STATUS(kStatusGroup_EVENT_CTRL, 10U), /*!< Argument out of range */
    kStatus_NssEvent_InUse        = MAKE_STATUS(kStatusGroup_EVENT_CTRL, 11U), /*!< eDMA request already in use */
};

/*!
 * @brief NSS event bus lines.
 */
typedef enum _nss_event_line
{
    kNSS_EVENT_LINE_TIMER0      = 0U,  /*!< NSS timer 0 compare */
    kNSS_EVENT_LINE_TIMER1      = 1U,  /*!< NSS timer 1 compare */
    kNSS_EVENT_LINE_TIMER2      = 2U,  /*!< NSS timer 2 compare */
    kNSS_EVENT_LINE_TIMER3      = 3U,  /*!< NSS timer 3 compare */
    kNSS_EVENT_LINE_TIMER4      = 4U,  /*!< NSS timer 4 compare */
    kNSS_EVENT_LINE_TIMER5      = 5U,  /*!< NSS timer 5 compare */
    kNSS_EVENT_LINE_U85_IRQ     = 6U,  /*!< Ethos-U85 IRQ */
    kNSS_EVENT_LINE_U85_MODULO  = 7U,  /*!< Every N-th Ethos-U85 IRQ, see NSS_EVENT_SetU85Modulo() */
    kNSS_EVENT_LINE_RAM0        = 8U,  /*!< DNN RAM event 0, see NSS_EVENT_SetRamEvent() */
    kNSS_EVENT_LINE_RAM1        = 9U,  /*!< DNN RAM event 1 */
    kNSS_EVENT_LINE_RAM2        = 10U, /*!< DNN RAM event 2 */
    kNSS_EVENT_LINE_RAM3        = 11U, /*!< DNN RAM event 3 */
    kNSS_EVENT_LINE_RAM4        = 12U, /*!< DNN RAM event 4 */
    kNSS_EVENT_LINE_RAM5        = 13U, /*!< DNN RAM event 5 */
    kNSS_EVENT_LINE_RAM6        = 14U, /*!< DNN RAM event 6 */
    kNSS_EVENT_LINE_RAM7        = 15U, /*!< DNN RAM event 7 */
    kNSS_EVENT_LINE_ADSS0       = 16U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[0] */
    kNSS_EVENT_LINE_ADSS1       = 17U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[1] */
    kNSS_EVENT_LINE_ADSS2       = 18U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[2] */
    kNSS_EVENT_LINE_ADSS3       = 19U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[3] */
    kNSS_EVENT_LINE_ADSS4       = 20U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[4] */
    kNSS_EVENT_LINE_ADSS5       = 21U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[5] */
    kNSS_EVENT_LINE_ADSS6       = 22U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[6] */
    kNSS_EVENT_LINE_ADSS7       = 23U, /*!< ADSS line forwarded by ADSS NSSEVENT_SEL[7] */
    kNSS_EVENT_LINE_CSS_SYNC0   = 24U, /*!< CSS sync 0 (CSS EVENT_OUT_GEN bit 0) */
    kNSS_EVENT_LINE_CSS_SYNC1   = 25U, /*!< CSS sync 1 */
    kNSS_EVENT_LINE_CSS_SYNC2   = 26U, /*!< CSS sync 2 */
    kNSS_EVENT_LINE_CSS_SYNC3   = 27U, /*!< CSS sync 3 */
    kNSS_EVENT_LINE_CSS_SYNC4   = 28U, /*!< CSS sync 4 */
    kNSS_EVENT_LINE_CSS_SYNC5   = 29U, /*!< CSS sync 5 */
    kNSS_EVENT_LINE_CSS_SYNC6   = 30U, /*!< CSS sync 6 */
    kNSS_EVENT_LINE_CSS_SYNC7   = 31U, /*!< CSS sync 7 */
    kNSS_EVENT_LINE_CSS_DMA0    = 32U, /*!< CSS DMA done, output mux 0 */
    kNSS_EVENT_LINE_CSS_DMA1    = 33U, /*!< CSS DMA done, output mux 1 */
    kNSS_EVENT_LINE_CSS_DMA2    = 34U, /*!< CSS DMA done, output mux 2 */
    kNSS_EVENT_LINE_CSS_DMA3    = 35U, /*!< CSS DMA done, output mux 3 */
    kNSS_EVENT_LINE_CSS_CTIMER0 = 36U, /*!< CSS CTIMER match, output mux 0 */
    kNSS_EVENT_LINE_CSS_CTIMER1 = 37U, /*!< CSS CTIMER match, output mux 1 */
    kNSS_EVENT_LINE_CSS_CTIMER2 = 38U, /*!< CSS CTIMER match, output mux 2 */
    kNSS_EVENT_LINE_CSS_CTIMER3 = 39U, /*!< CSS CTIMER match, output mux 3 */
    kNSS_EVENT_LINE_PROG0       = 40U, /*!< Programmable event 0, see NSS_EVENT_SetProgEventSource() */
    kNSS_EVENT_LINE_PROG1       = 41U, /*!< Programmable event 1 */
    kNSS_EVENT_LINE_PROG2       = 42U, /*!< Programmable event 2 */
    kNSS_EVENT_LINE_PROG3       = 43U, /*!< Programmable event 3 */
    kNSS_EVENT_LINE_PROG4       = 44U, /*!< Programmable event 4 */
    kNSS_EVENT_LINE_PROG5       = 45U, /*!< Programmable event 5 */
    kNSS_EVENT_LINE_PROG6       = 46U, /*!< Programmable event 6 */
    kNSS_EVENT_LINE_PROG7       = 47U, /*!< Programmable event 7 */
    kNSS_EVENT_LINE_PROG8       = 48U, /*!< Programmable event 8 */
    kNSS_EVENT_LINE_PROG9       = 49U, /*!< Programmable event 9 */
    kNSS_EVENT_LINE_PROG10      = 50U, /*!< Programmable event 10 */
    kNSS_EVENT_LINE_PROG11      = 51U, /*!< Programmable event 11 */
    kNSS_EVENT_LINE_PROG12      = 52U, /*!< Programmable event 12 */
    kNSS_EVENT_LINE_PROG13      = 53U, /*!< Programmable event 13 */
    kNSS_EVENT_LINE_PROG14      = 54U, /*!< Programmable event 14 */
    kNSS_EVENT_LINE_PROG15      = 55U, /*!< Programmable event 15 */
    kNSS_EVENT_LINE_ERROR       = 56U, /*!< NSS error unit (EDU) */
    kNSS_EVENT_LINE_COUNT       = 57U, /*!< Number of NSS event lines */
} nss_event_line_t;

/*!
 * @brief Sync events from the NSS Cortex-M55 to the CSS and the ADSS, for NSS_EVENT_GenerateOutputEvent().
 */
enum _nss_event_output_event
{
    kNSS_EVENT_OUT_CSS_SYNC0  = (1U << 0U),  /*!< To CSS event_in 0 (CSS IRQ NSS_CM_EVENT0) */
    kNSS_EVENT_OUT_CSS_SYNC1  = (1U << 1U),  /*!< To CSS event_in 1 */
    kNSS_EVENT_OUT_CSS_SYNC2  = (1U << 2U),  /*!< To CSS event_in 2 */
    kNSS_EVENT_OUT_CSS_SYNC3  = (1U << 3U),  /*!< To CSS event_in 3 */
    kNSS_EVENT_OUT_CSS_SYNC4  = (1U << 4U),  /*!< To CSS event_in 4 */
    kNSS_EVENT_OUT_CSS_SYNC5  = (1U << 5U),  /*!< To CSS event_in 5 */
    kNSS_EVENT_OUT_CSS_SYNC6  = (1U << 6U),  /*!< To CSS event_in 6 */
    kNSS_EVENT_OUT_CSS_SYNC7  = (1U << 7U),  /*!< To CSS event_in 7 */
    kNSS_EVENT_OUT_ADSS_SYNC0 = (1U << 8U),  /*!< To ADSS line 48 when EVENT48_SEL selects the NSS (4) */
    kNSS_EVENT_OUT_ADSS_SYNC1 = (1U << 9U),  /*!< To ADSS line 49 */
    kNSS_EVENT_OUT_ADSS_SYNC2 = (1U << 10U), /*!< To ADSS line 50 */
    kNSS_EVENT_OUT_ADSS_SYNC3 = (1U << 11U), /*!< To ADSS line 51 */
    kNSS_EVENT_OUT_ADSS_SYNC4 = (1U << 12U), /*!< To ADSS line 52 */
    kNSS_EVENT_OUT_ADSS_SYNC5 = (1U << 13U), /*!< To ADSS line 53 */
    kNSS_EVENT_OUT_ADSS_SYNC6 = (1U << 14U), /*!< To ADSS line 54 */
    kNSS_EVENT_OUT_ADSS_SYNC7 = (1U << 15U), /*!< To ADSS line 55 */
};

/*!
 * @brief Mask of @ref _nss_event_output_event bits.
 */
typedef uint32_t nss_event_output_event_t;

/*!
 * @brief NSS CM55 interrupts of the event bus, for the interrupt functions.
 */
enum _nss_event_interrupt
{
    kNSS_EVENT_INT_PROG_IRQ0 = (1U << 0U), /*!< Programmable IRQ 0, NSS CM55 IRQ 35 */
    kNSS_EVENT_INT_PROG_IRQ1 = (1U << 1U), /*!< Programmable IRQ 1, NSS CM55 IRQ 36 */
    kNSS_EVENT_INT_PROG_IRQ2 = (1U << 2U), /*!< Programmable IRQ 2, NSS CM55 IRQ 37 */
    kNSS_EVENT_INT_PROG_IRQ3 = (1U << 3U), /*!< Programmable IRQ 3, NSS CM55 IRQ 38 */
    kNSS_EVENT_INT_PROG_IRQ4 = (1U << 4U), /*!< Programmable IRQ 4, NSS CM55 IRQ 39 */
    kNSS_EVENT_INT_PROG_IRQ5 = (1U << 5U), /*!< Programmable IRQ 5, NSS CM55 IRQ 40 */
    kNSS_EVENT_INT_PROG_IRQ6 = (1U << 6U), /*!< Programmable IRQ 6, NSS CM55 IRQ 41 */
    kNSS_EVENT_INT_PROG_IRQ7 = (1U << 7U), /*!< Programmable IRQ 7, NSS CM55 IRQ 42 */
    kNSS_EVENT_INT_ERROR     = (1U << 8U), /*!< NSS error event IRQ */
};

/*!
 * @brief Mask of @ref _nss_event_interrupt bits.
 */
typedef uint32_t nss_event_interrupt_t;

/*!
 * @brief Mask of NSS event lines: bit n is line n (0-56).
 */
typedef uint64_t nss_event_status_t;

/*!
 * @brief Source of a programmable event line (40 + index).
 */
typedef enum _nss_event_prog_source
{
    kNSS_EVENT_ProgSourceCm55 = 0U, /*!< NSS Cortex-M55 sync, NSS_EVENT_GenerateProgEvent() (reset value) */
    kNSS_EVENT_ProgSourceXsp  = 1U, /*!< XSP sync */
    kNSS_EVENT_ProgSourceEdma = 2U, /*!< eDMA event, see NSS_EVENT_EnableEdmaEventOnProgEvent() */
    kNSS_EVENT_ProgSourceNone = 3U, /*!< No source */
} nss_event_prog_source_t;

/*!
 * @brief eDMA event of a channel that an eDMA event selector passes on.
 */
typedef enum _nss_event_edma_event
{
    kNSS_EVENT_EdmaAck      = 0U, /*!< Hardware request granted (hardware requests only) */
    kNSS_EVENT_EdmaDone     = 1U, /*!< Last read of the minor loop (hardware requests only) */
    kNSS_EVENT_EdmaDoneLw   = 2U, /*!< Last write of the minor loop (hardware requests only) */
    kNSS_EVENT_EdmaComplete = 3U, /*!< Last write of the major loop (hardware requests only) */
    kNSS_EVENT_EdmaIrq      = 4U, /*!< Channel done interrupt asserted; clear it for the next event */
} nss_event_edma_event_t;

/*! @brief Number of programmable event lines (40-55). */
#define NSS_EVENT_PROG_EVENT_COUNT (16U)
/*! @brief Number of eDMA event selectors towards the CSS and towards the ADSS. */
#define NSS_EVENT_EDMA_OUTPUT_COUNT (8U)
/*! @brief Number of programmable CM55 interrupts (IRQ 35-42). */
#define NSS_EVENT_PROG_IRQ_COUNT (8U)
/*! @brief NSS CM55 IRQ number of programmable interrupt 0. */
#define NSS_EVENT_PROG_IRQ0_NUMBER (35U)

/*******************************************************************************
 * API
 ******************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

/*!
 * @name Event status
 * @{
 */

/*!
 * @brief Get the latched status of all NSS event lines.
 * @param base NSS EVENT_BUS base
 * @return Bit n set: line n (@ref nss_event_line_t) had an event since it was last cleared.
 */
nss_event_status_t NSS_EVENT_GetEventStatus(const NSS_EVENT_BUS_Type *base);

/*!
 * @brief Clear latched event line status.
 * @param base NSS EVENT_BUS base
 * @param mask Lines to clear, bit n is line n.
 */
void NSS_EVENT_ClearEventStatus(NSS_EVENT_BUS_Type *base, nss_event_status_t mask);

/*!
 * @brief Get the XSP overflow status: lines whose pulses were lost on the way into the XSP.
 *
 * How the hardware clears this status is not described in the register header and was not seen on
 * the FPGA (no overflow could be provoked), so the driver only reads it.
 *
 * @param base NSS EVENT_BUS base
 * @return Bit n set: line n lost one or more pulses.
 */
nss_event_status_t NSS_EVENT_GetXspOverflowStatus(const NSS_EVENT_BUS_Type *base);

/*! @} */

/*!
 * @name CM55 interrupts
 * @{
 */

/*!
 * @brief Select the line that drives a programmable CM55 interrupt.
 * @param base NSS EVENT_BUS base
 * @param progIrq Programmable interrupt [0:7], NSS CM55 IRQ NSS_EVENT_PROG_IRQ0_NUMBER + progIrq
 * @param line NSS event line
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_SetIrqSource(NSS_EVENT_BUS_Type *base, uint32_t progIrq, nss_event_line_t line);

/*!
 * @brief Get interrupt status.
 * @param base NSS EVENT_BUS base
 * @return Mask of @ref _nss_event_interrupt bits. The status is set even while an interrupt is disabled.
 */
nss_event_interrupt_t NSS_EVENT_GetInterruptStatus(const NSS_EVENT_BUS_Type *base);

/*!
 * @brief Enable interrupts.
 * @param base NSS EVENT_BUS base
 * @param mask Mask of @ref _nss_event_interrupt bits.
 */
void NSS_EVENT_EnableInterrupts(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask);

/*!
 * @brief Disable interrupts.
 * @param base NSS EVENT_BUS base
 * @param mask Mask of @ref _nss_event_interrupt bits.
 */
void NSS_EVENT_DisableInterrupts(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask);

/*!
 * @brief Clear interrupt status.
 * @param base NSS EVENT_BUS base
 * @param mask Mask of @ref _nss_event_interrupt bits.
 */
void NSS_EVENT_ClearInterruptStatus(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask);

/*! @} */

/*!
 * @name Sync events
 * @{
 */

/*!
 * @brief Generate sync events to the CSS and the ADSS.
 *
 * Use the @ref _nss_event_output_event values to build the mask. Like EVENT_CTRL_GenerateOutputEvent(),
 * the function completes all earlier memory writes of the calling CPU (data synchronization barrier)
 * before it generates the events. Events closer together than the bridge handshake are dropped; see
 * NSS_EVENT_GetOutputOverflowStatus().
 *
 * @param base NSS EVENT_BUS base
 * @param mask Bitwise OR of @ref _nss_event_output_event.
 */
void NSS_EVENT_GenerateOutputEvent(NSS_EVENT_BUS_Type *base, nss_event_output_event_t mask);

/*!
 * @brief Get the sync events dropped by the bridges since the last call.
 * @param base NSS EVENT_BUS base
 * @return Mask of @ref _nss_event_output_event bits. Reading clears the status in the hardware.
 */
nss_event_output_event_t NSS_EVENT_GetOutputOverflowStatus(NSS_EVENT_BUS_Type *base);

/*!
 * @brief Select the source of a programmable event line (line 40 + progEvent).
 * @param base NSS EVENT_BUS base
 * @param progEvent Programmable event [0:15]
 * @param source Source, @ref nss_event_prog_source_t
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_SetProgEventSource(NSS_EVENT_BUS_Type *base, uint32_t progEvent, nss_event_prog_source_t source);

/*!
 * @brief Generate NSS Cortex-M55 sync events on the programmable lines.
 *
 * Bit i makes a pulse on line 40 + i when that programmable event selects kNSS_EVENT_ProgSourceCm55.
 *
 * @param base NSS EVENT_BUS base
 * @param mask Programmable events [15:0].
 */
void NSS_EVENT_GenerateProgEvent(NSS_EVENT_BUS_Type *base, uint32_t mask);

/*! @} */

/*!
 * @name eDMA events and requests
 * @{
 */

/*!
 * @brief Send an eDMA channel event to the CSS.
 *
 * Selector output [0:7] arrives on CSS event_in 16 + output (CSS IRQ NSS_DMA_EVENTn). A selector always
 * watches one channel: point it at a channel that does not run to stop its events.
 *
 * @param base NSS EVENT_BUS base
 * @param output Selector [0:7]
 * @param channel eDMA channel [0:31]
 * @param event Event of that channel, @ref nss_event_edma_event_t
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_EnableEdmaEventToCSS(NSS_EVENT_BUS_Type *base,
                                        uint32_t output,
                                        uint32_t channel,
                                        nss_event_edma_event_t event);

/*!
 * @brief Send an eDMA channel event to the ADSS.
 *
 * Selector output [0:7] arrives on ADSS line 56 + output when EVENT(56+output)_SEL selects the NSS eDMA (5).
 *
 * @param base NSS EVENT_BUS base
 * @param output Selector [0:7]
 * @param channel eDMA channel [0:31]
 * @param event Event of that channel, @ref nss_event_edma_event_t
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_EnableEdmaEventToADSS(NSS_EVENT_BUS_Type *base,
                                         uint32_t output,
                                         uint32_t channel,
                                         nss_event_edma_event_t event);

/*!
 * @brief Put an eDMA channel event on a programmable NSS line (40 + progEvent).
 *
 * Selects kNSS_EVENT_ProgSourceEdma for that programmable event.
 *
 * @param base NSS EVENT_BUS base
 * @param progEvent Programmable event [0:15]
 * @param channel eDMA channel [0:31]
 * @param event Event of that channel, @ref nss_event_edma_event_t
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_EnableEdmaEventOnProgEvent(NSS_EVENT_BUS_Type *base,
                                              uint32_t progEvent,
                                              uint32_t channel,
                                              nss_event_edma_event_t event);

/*!
 * @brief Start an eDMA channel on events of an NSS line (eDMA hardware request).
 *
 * The channel still needs its hardware requests enabled in the eDMA (EDMA_EnableChannelRequest()).
 *
 * @param base NSS EVENT_BUS base
 * @param channel eDMA channel [0:31]
 * @param line NSS event line
 * @return kStatus_Success, kStatus_NssEvent_InvalidParam, or kStatus_NssEvent_InUse if the channel's
 *         request already follows another line.
 */
status_t NSS_EVENT_EnableEdmaRequestOnEvent(NSS_EVENT_BUS_Type *base, uint32_t channel, nss_event_line_t line);

/*!
 * @brief Stop starting an eDMA channel on NSS line events.
 * @param base NSS EVENT_BUS base
 * @param channel eDMA channel [0:31]
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_DisableEdmaRequestOnEvent(NSS_EVENT_BUS_Type *base, uint32_t channel);

/*! @} */

/*!
 * @name Other sources
 * @{
 */

/*!
 * @brief Select the DNN RAM segment of a DNN RAM event line (8 + index).
 * @param base NSS EVENT_BUS base
 * @param index RAM event [0:7]
 * @param segment DNN RAM segment [0:4]
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_SetRamEvent(NSS_EVENT_BUS_Type *base, uint32_t index, uint32_t segment);

/*!
 * @brief Make line 7 pulse on every modulus-th Ethos-U85 IRQ.
 *
 * Also restarts the modulo counter.
 *
 * @param base NSS EVENT_BUS base
 * @param modulus Modulus [1:16], 1 = every U85 IRQ
 * @param enable Enable the modulo event
 * @return kStatus_Success or kStatus_NssEvent_InvalidParam.
 */
status_t NSS_EVENT_SetU85Modulo(NSS_EVENT_BUS_Type *base, uint32_t modulus, bool enable);

/*!
 * @brief Get the Ethos-U85 modulo counter.
 * @param base NSS EVENT_BUS base
 * @return U85 IRQs counted since the last modulo event.
 */
static inline uint32_t NSS_EVENT_GetU85ModuloCount(const NSS_EVENT_BUS_Type *base)
{
    return base->U85_MODULO_CNTR & NSS_EVENT_BUS_U85_MODULO_CNTR_VALUE_MASK;
}

/*! @} */

#ifdef __cplusplus
}
#endif

/*! @} */

#endif /* FSL_NSS_EVENT_H_ */
