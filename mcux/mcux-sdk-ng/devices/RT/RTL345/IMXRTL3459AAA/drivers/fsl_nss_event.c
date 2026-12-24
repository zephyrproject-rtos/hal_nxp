/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_nss_event.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Component ID definition, used by tools. */
#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "platform.drivers.nss_event"
#endif

#define NSS_EVENT_EDMA_CHANNEL_COUNT (NSS_DMA_HWREQ_EVENTREQ_COUNT)
#define NSS_EVENT_RAM_SEGMENT_COUNT  (5U)
#define NSS_EVENT_U85_MODULUS_MAX    (NSS_EVENT_BUS_U85_MODULO_SEL_MODULO_CFG_MASK + 1U)
#define NSS_EVENT_INTERRUPT_MASK     (0xFFU | NSS_EVENT_BUS_IRQ_ENABLE_ERROR_IRQ_MASK)

/*******************************************************************************
 * Code
 ******************************************************************************/

/* DMAEVENT_SEL value of one eDMA channel event; the same layout in the three generators. */
static uint32_t NSS_EVENT_EdmaEventSel(uint32_t channel, nss_event_edma_event_t event)
{
    return NSS_EVENT_BUS_DMAEVENT_SEL_CHANNEL(channel) | NSS_EVENT_BUS_DMAEVENT_SEL_EVENT_TYPE((uint32_t)event);
}

static bool NSS_EVENT_IsValidEdmaEvent(uint32_t channel, nss_event_edma_event_t event)
{
    return (channel < NSS_EVENT_EDMA_CHANNEL_COUNT) && ((uint32_t)event <= (uint32_t)kNSS_EVENT_EdmaIrq);
}

nss_event_status_t NSS_EVENT_GetEventStatus(const NSS_EVENT_BUS_Type *base)
{
    return ((nss_event_status_t)base->EVENT_STATUS1 << 32U) | (nss_event_status_t)base->EVENT_STATUS0;
}

void NSS_EVENT_ClearEventStatus(NSS_EVENT_BUS_Type *base, nss_event_status_t mask)
{
    base->EVENT_STATUS0 = (uint32_t)mask;
    base->EVENT_STATUS1 = (uint32_t)(mask >> 32U);
}

nss_event_status_t NSS_EVENT_GetXspOverflowStatus(const NSS_EVENT_BUS_Type *base)
{
    return ((nss_event_status_t)base->XSP_EVENT_OVERFLOW_STATUS1 << 32U) |
           (nss_event_status_t)base->XSP_EVENT_OVERFLOW_STATUS0;
}

status_t NSS_EVENT_SetIrqSource(NSS_EVENT_BUS_Type *base, uint32_t progIrq, nss_event_line_t line)
{
    if ((progIrq >= NSS_EVENT_PROG_IRQ_COUNT) || ((uint32_t)line >= (uint32_t)kNSS_EVENT_LINE_COUNT))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    base->PROGIRQ_SEL[progIrq] = NSS_EVENT_BUS_PROGIRQ_SEL_PROGIRQ_SEL((uint32_t)line);
    return kStatus_Success;
}

nss_event_interrupt_t NSS_EVENT_GetInterruptStatus(const NSS_EVENT_BUS_Type *base)
{
    return base->IRQ_STATUS & NSS_EVENT_INTERRUPT_MASK;
}

void NSS_EVENT_EnableInterrupts(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask)
{
    base->IRQ_ENABLE |= mask & NSS_EVENT_INTERRUPT_MASK;
}

void NSS_EVENT_DisableInterrupts(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask)
{
    base->IRQ_ENABLE &= ~(mask & NSS_EVENT_INTERRUPT_MASK);
}

void NSS_EVENT_ClearInterruptStatus(NSS_EVENT_BUS_Type *base, nss_event_interrupt_t mask)
{
    base->IRQ_CLEAR = mask & NSS_EVENT_INTERRUPT_MASK;
}

void NSS_EVENT_GenerateOutputEvent(NSS_EVENT_BUS_Type *base, nss_event_output_event_t mask)
{
    uint32_t css  = mask & 0xFFU;
    uint32_t adss = (mask >> 8U) & 0xFFU;

    (void)base;
    /* Data written before the event must be visible to the receiving core when it arrives. */
    __DSB();
    if (css != 0U)
    {
        NSS__CSSEVENT_GEN->CM_SYNC = css;
    }
    if (adss != 0U)
    {
        NSS__DSSEVENT_GEN->CM_SYNC = adss;
    }
}

nss_event_output_event_t NSS_EVENT_GetOutputOverflowStatus(NSS_EVENT_BUS_Type *base)
{
    (void)base;
    return (NSS__CSSEVENT_GEN->CM_SYNC_OVF & NSS_CSSEVENT_GEN_CM_SYNC_OVF_CM_SYNC_OVF_MASK) |
           ((NSS__DSSEVENT_GEN->CM_SYNC_OVF & NSS_DSSEVENT_GEN_CM_SYNC_OVF_CM_SYNC_OVF_MASK) << 8U);
}

status_t NSS_EVENT_SetProgEventSource(NSS_EVENT_BUS_Type *base, uint32_t progEvent, nss_event_prog_source_t source)
{
    if ((progEvent >= NSS_EVENT_PROG_EVENT_COUNT) || ((uint32_t)source > (uint32_t)kNSS_EVENT_ProgSourceNone))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    base->PROGEVENT_SEL[progEvent] = NSS_EVENT_BUS_PROGEVENT_SEL_PROGEVENT_SEL((uint32_t)source);
    return kStatus_Success;
}

void NSS_EVENT_GenerateProgEvent(NSS_EVENT_BUS_Type *base, uint32_t mask)
{
    __DSB();
    base->CM_SYNC = NSS_EVENT_BUS_CM_SYNC_CM_SYNC(mask);
}

status_t NSS_EVENT_EnableEdmaEventToCSS(NSS_EVENT_BUS_Type *base,
                                        uint32_t output,
                                        uint32_t channel,
                                        nss_event_edma_event_t event)
{
    (void)base;
    if ((output >= NSS_EVENT_EDMA_OUTPUT_COUNT) || !NSS_EVENT_IsValidEdmaEvent(channel, event))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    NSS__CSSEVENT_GEN->DMAEVENT_SEL[output] = NSS_EVENT_EdmaEventSel(channel, event);
    return kStatus_Success;
}

status_t NSS_EVENT_EnableEdmaEventToADSS(NSS_EVENT_BUS_Type *base,
                                         uint32_t output,
                                         uint32_t channel,
                                         nss_event_edma_event_t event)
{
    (void)base;
    if ((output >= NSS_EVENT_EDMA_OUTPUT_COUNT) || !NSS_EVENT_IsValidEdmaEvent(channel, event))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    NSS__DSSEVENT_GEN->DMAEVENT_SEL[output] = NSS_EVENT_EdmaEventSel(channel, event);
    return kStatus_Success;
}

status_t NSS_EVENT_EnableEdmaEventOnProgEvent(NSS_EVENT_BUS_Type *base,
                                              uint32_t progEvent,
                                              uint32_t channel,
                                              nss_event_edma_event_t event)
{
    if ((progEvent >= NSS_EVENT_PROG_EVENT_COUNT) || !NSS_EVENT_IsValidEdmaEvent(channel, event))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    base->DMAEVENT_SEL[progEvent]  = NSS_EVENT_EdmaEventSel(channel, event);
    base->PROGEVENT_SEL[progEvent] = NSS_EVENT_BUS_PROGEVENT_SEL_PROGEVENT_SEL((uint32_t)kNSS_EVENT_ProgSourceEdma);
    return kStatus_Success;
}

status_t NSS_EVENT_EnableEdmaRequestOnEvent(NSS_EVENT_BUS_Type *base, uint32_t channel, nss_event_line_t line)
{
    (void)base;
    if ((channel >= NSS_EVENT_EDMA_CHANNEL_COUNT) || ((uint32_t)line >= (uint32_t)kNSS_EVENT_LINE_COUNT))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    uint32_t sel = NSS_DMA_HWREQ_EVENTREQ_SEL((uint32_t)line) | NSS_DMA_HWREQ_EVENTREQ_EN_MASK;
    uint32_t now = NSS__DMA_HWREQ->EVENTREQ[channel];
    if (((now & NSS_DMA_HWREQ_EVENTREQ_EN_MASK) != 0U) && (now != sel))
    {
        return kStatus_NssEvent_InUse;
    }
    NSS__DMA_HWREQ->EVENTREQ[channel] = sel;
    return kStatus_Success;
}

status_t NSS_EVENT_DisableEdmaRequestOnEvent(NSS_EVENT_BUS_Type *base, uint32_t channel)
{
    (void)base;
    if (channel >= NSS_EVENT_EDMA_CHANNEL_COUNT)
    {
        return kStatus_NssEvent_InvalidParam;
    }
    NSS__DMA_HWREQ->EVENTREQ[channel] = 0U;
    return kStatus_Success;
}

status_t NSS_EVENT_SetRamEvent(NSS_EVENT_BUS_Type *base, uint32_t index, uint32_t segment)
{
    if ((index >= NSS_EVENT_BUS_RAMEVENT_SEL_COUNT) || (segment >= NSS_EVENT_RAM_SEGMENT_COUNT))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    base->RAMEVENT_SEL[index] = NSS_EVENT_BUS_RAMEVENT_SEL_RAMEVENT_SEL(segment);
    return kStatus_Success;
}

status_t NSS_EVENT_SetU85Modulo(NSS_EVENT_BUS_Type *base, uint32_t modulus, bool enable)
{
    if ((modulus == 0U) || (modulus > NSS_EVENT_U85_MODULUS_MAX))
    {
        return kStatus_NssEvent_InvalidParam;
    }
    base->U85_MODULO_SEL =
        NSS_EVENT_BUS_U85_MODULO_SEL_MODULO_CFG(modulus - 1U) | NSS_EVENT_BUS_U85_MODULO_SEL_EN(enable ? 1U : 0U);
    return kStatus_Success;
}
