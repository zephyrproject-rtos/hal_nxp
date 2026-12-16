/*
 * Copyright 2017-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_device_registers.h"
#include "fsl_mu.h"
#include "mcmgr.h"
#include "mcmgr_internal_core_api.h"
#include "mcmgr_mu_internal.h"

#define MU_ISR_FLAG_BASE (20U)
#define MU_ISR_COUNT     (12U)

#define MU_TX_EMPTY_FLAG_Mask(x) MU_TX_EMPTY_FLAG(x)
#define MU_TX_EMPTY_FLAG(number) kMU_Tx##number##EmptyFlag
#define mcmgr_mu_tx_empty_flag   MU_TX_EMPTY_FLAG_Mask(MCMGR_MU_CHANNEL)
#define MU_TX_EMPTY_INT_Mask(x)  MU_TX_EMPTY_INT(x)
#define MU_TX_EMPTY_INT(number)  kMU_Tx##number##EmptyInterruptEnable
#define mcmgr_mu_tx_empty_int    MU_TX_EMPTY_INT_Mask(MCMGR_MU_CHANNEL)

#define MCMGR_MU_TX_QUEUE_LENGTH ((uint32_t)MCMGR_MU_FORCED_QUEUE_SIZE + (uint32_t)MCMGR_MU_RPMSG_DOORBELL_SLOTS)

/* Messages waiting for the MU TX register, kept per MU instance. Forced events and RPMsg-Lite doorbells share
   one FIFO so they are written in the order they were sent; each kind has its own limit so doorbells always
   find room. Only accessed with interrupts disabled. */
typedef struct
{
    MU_Type *base;
    uint32_t msgs[MCMGR_MU_TX_QUEUE_LENGTH];
    uint32_t head;
    uint32_t count;           /* all waiting messages */
    uint32_t eventCount;      /* waiting forced events, at most MCMGR_MU_FORCED_QUEUE_SIZE */
    uint32_t doorbellCount;   /* waiting RPMsg-Lite doorbells, at most MCMGR_MU_RPMSG_DOORBELL_SLOTS */
    uint32_t queuedSeq;       /* number of messages ever queued */
    uint32_t sentSeq;         /* number of queued messages written or dropped */
    uint32_t lastSent;        /* last message written to the TX register */
    bool lastSentValid;       /* lastSent is known (false after a reset) */
} mcmgr_mu_tx_queue_t;

static mcmgr_mu_tx_queue_t s_mcmgrMuTxQueues[MCMGR_CORECOUNT];

static bool mcmgr_mu_tx_empty(MU_Type *base)
{
    return (0U != (MU_GetStatusFlags(base) & (uint32_t)mcmgr_mu_tx_empty_flag));
}

static bool mcmgr_mu_is_doorbell(uint32_t msg)
{
    return ((msg >> 16U) == (uint32_t)kMCMGR_RemoteRPMsgEvent);
}

static mcmgr_mu_tx_queue_t *mcmgr_mu_get_tx_queue(MU_Type *base, bool allocate)
{
    for (uint32_t i = 0U; i < (uint32_t)MCMGR_CORECOUNT; i++)
    {
        if (s_mcmgrMuTxQueues[i].base == base)
        {
            return &s_mcmgrMuTxQueues[i];
        }
    }
    if (allocate)
    {
        for (uint32_t i = 0U; i < (uint32_t)MCMGR_CORECOUNT; i++)
        {
            if (s_mcmgrMuTxQueues[i].base == ((void *)0))
            {
                s_mcmgrMuTxQueues[i].base = base;
                return &s_mcmgrMuTxQueues[i];
            }
        }
    }
    return ((void *)0);
}

static bool mcmgr_mu_tx_queue_contains(const mcmgr_mu_tx_queue_t *txQueue, uint32_t msg)
{
    for (uint32_t i = 0U; i < txQueue->count; i++)
    {
        if (txQueue->msgs[(txQueue->head + i) % MCMGR_MU_TX_QUEUE_LENGTH] == msg)
        {
            return true;
        }
    }
    return false;
}

/* The TX empty interrupt is enabled only while messages are waiting, otherwise it would fire continuously. */
static void mcmgr_mu_update_tx_int(const mcmgr_mu_tx_queue_t *txQueue)
{
    if (txQueue->count > 0U)
    {
        MU_EnableInterrupts(txQueue->base, (uint32_t)mcmgr_mu_tx_empty_int);
    }
    else
    {
        MU_DisableInterrupts(txQueue->base, (uint32_t)mcmgr_mu_tx_empty_int);
    }
}

/* Write a message to the TX register, which must be empty, and remember it. */
static void mcmgr_mu_tx_write(mcmgr_mu_tx_queue_t *txQueue, uint32_t msg)
{
    MU_SendMsgNonBlocking(txQueue->base, MCMGR_MU_CHANNEL, msg);
    txQueue->lastSent      = msg;
    txQueue->lastSentValid = true;
}

/* Write the oldest waiting message. The TX register must be empty and the queue must not be empty. */
static void mcmgr_mu_write_queued(mcmgr_mu_tx_queue_t *txQueue)
{
    uint32_t msg = txQueue->msgs[txQueue->head];

    mcmgr_mu_tx_write(txQueue, msg);
    txQueue->head = (txQueue->head + 1U) % MCMGR_MU_TX_QUEUE_LENGTH;
    txQueue->count--;
    if (mcmgr_mu_is_doorbell(msg))
    {
        txQueue->doorbellCount--;
    }
    else
    {
        txQueue->eventCount--;
    }
    txQueue->sentSeq++;
}

static void mcmgr_mu_tx_queue_clear(mcmgr_mu_tx_queue_t *txQueue)
{
    txQueue->head          = 0U;
    txQueue->count         = 0U;
    txQueue->eventCount    = 0U;
    txQueue->doorbellCount = 0U;
    txQueue->lastSentValid = false;
    /* Dropped messages count as written, so a blocking send waiting for them does not wait forever. */
    txQueue->sentSeq = txQueue->queuedSeq;
    mcmgr_mu_update_tx_int(txQueue);
}

static mcmgr_status_t mcmgr_mu_send_blocking(MU_Type *base, uint32_t msg)
{
    mcmgr_status_t status = kStatus_MCMGR_Success;
#if defined(MCMGR_BUSY_POLL_COUNT) && (MCMGR_BUSY_POLL_COUNT > 0)
    uint32_t poll_count = MCMGR_BUSY_POLL_COUNT;
#endif
    uint32_t primask             = DisableGlobalIRQ();
    mcmgr_mu_tx_queue_t *txQueue = mcmgr_mu_get_tx_queue(base, true);

    if (txQueue == ((void *)0))
    {
        EnableGlobalIRQ(primask);
        return kStatus_MCMGR_Error;
    }

    /* Forced messages queued before this call are written first, so this message cannot overtake them.
       They are normally written by the TX empty interrupt; this loop writes them itself when that interrupt
       cannot run, for example when called from an interrupt of the same or higher priority. */
    uint32_t sentTarget = txQueue->queuedSeq;
    EnableGlobalIRQ(primask);

    for (;;)
    {
        /* Check and write atomically, otherwise a forced send from an interrupt could write between the check
           and the write, and this write would overwrite it. */
        primask = DisableGlobalIRQ();
        if (mcmgr_mu_tx_empty(base))
        {
            if ((int32_t)(txQueue->sentSeq - sentTarget) < 0)
            {
                mcmgr_mu_write_queued(txQueue);
            }
            else
            {
                mcmgr_mu_tx_write(txQueue, msg);
                break;
            }
        }
        EnableGlobalIRQ(primask);

#if defined(MCMGR_BUSY_POLL_COUNT) && (MCMGR_BUSY_POLL_COUNT > 0)
        if ((--poll_count) == 0U)
        {
            primask = DisableGlobalIRQ();
            status  = kStatus_MCMGR_Error;
            break;
        }
#endif
    }

    mcmgr_mu_update_tx_int(txQueue);
    EnableGlobalIRQ(primask);
    return status;
}

/* Must not wait: it is used from interrupts and while the remote core may not be reading the MU yet. */
static mcmgr_status_t mcmgr_mu_send_forced(MU_Type *base, uint32_t msg)
{
    mcmgr_status_t status        = kStatus_MCMGR_Success;
    uint32_t primask             = DisableGlobalIRQ();
    mcmgr_mu_tx_queue_t *txQueue = mcmgr_mu_get_tx_queue(base, true);

    if ((txQueue != ((void *)0)) && (txQueue->count > 0U) && mcmgr_mu_tx_empty(base))
    {
        /* The remote core has read the previous message but the TX empty interrupt has not run yet (for example
           because interrupts are masked here): send the oldest waiting message now instead of waiting for it. */
        mcmgr_mu_write_queued(txQueue);
    }

    if (txQueue == ((void *)0))
    {
        status = kStatus_MCMGR_Error;
    }
    else if ((0U == txQueue->count) && mcmgr_mu_tx_empty(base))
    {
        mcmgr_mu_tx_write(txQueue, msg);
    }
    else if (mcmgr_mu_is_doorbell(msg))
    {
        /* A doorbell identical to one the remote core has not read yet, either still in the TX register or
           waiting in the queue, is merged into it: the remote core processes the whole virtqueue after reading
           that doorbell, so it also sees the data behind this one. Merging with the doorbell in the TX register
           keeps doorbell streams from queuing at all, so they never depend on the TX empty interrupt, which may
           not wake a core in low power. */
        bool inTxRegister = txQueue->lastSentValid && (txQueue->lastSent == msg) && !mcmgr_mu_tx_empty(base);

        if (!inTxRegister && !mcmgr_mu_tx_queue_contains(txQueue, msg))
        {
            if (txQueue->doorbellCount < (uint32_t)MCMGR_MU_RPMSG_DOORBELL_SLOTS)
            {
                txQueue->msgs[(txQueue->head + txQueue->count) % MCMGR_MU_TX_QUEUE_LENGTH] = msg;
                txQueue->count++;
                txQueue->doorbellCount++;
                txQueue->queuedSeq++;
            }
            else
            {
                /* More distinct doorbells than MCMGR_MU_RPMSG_DOORBELL_SLOTS: configuration error. */
                status = kStatus_MCMGR_Error;
            }
        }
    }
#if (MCMGR_MU_FORCED_QUEUE_SIZE > 0)
    else if (txQueue->eventCount < (uint32_t)MCMGR_MU_FORCED_QUEUE_SIZE)
    {
        /* Events are never merged: each one is delivered. */
        txQueue->msgs[(txQueue->head + txQueue->count) % MCMGR_MU_TX_QUEUE_LENGTH] = msg;
        txQueue->count++;
        txQueue->eventCount++;
        txQueue->queuedSeq++;
    }
#endif
    else
    {
        status = kStatus_MCMGR_Error;
    }

    if (txQueue != ((void *)0))
    {
        mcmgr_mu_update_tx_int(txQueue);
    }

    EnableGlobalIRQ(primask);
    return status;
}

mcmgr_status_t mcmgr_mu_send(MU_Type *base, uint32_t msg, bool forcedWrite)
{
    if (false == forcedWrite)
    {
        return mcmgr_mu_send_blocking(base, msg);
    }
    return mcmgr_mu_send_forced(base, msg);
}

void mcmgr_mu_tx_queue_reset(MU_Type *base)
{
    uint32_t primask             = DisableGlobalIRQ();
    mcmgr_mu_tx_queue_t *txQueue = mcmgr_mu_get_tx_queue(base, false);

    if (txQueue != ((void *)0))
    {
        mcmgr_mu_tx_queue_clear(txQueue);
    }
    else
    {
        MU_DisableInterrupts(base, (uint32_t)mcmgr_mu_tx_empty_int);
    }

    EnableGlobalIRQ(primask);
}

void mcmgr_mu_tx_queue_reset_all(void)
{
    uint32_t primask = DisableGlobalIRQ();

    for (uint32_t i = 0U; i < (uint32_t)MCMGR_CORECOUNT; i++)
    {
        if (s_mcmgrMuTxQueues[i].base != ((void *)0))
        {
            mcmgr_mu_tx_queue_clear(&s_mcmgrMuTxQueues[i]);
        }
    }

    EnableGlobalIRQ(primask);
}

/* Called from the MU ISR: write the oldest waiting message once the remote core has read the previous one. */
static void mcmgr_mu_send_queued(MU_Type *base)
{
    uint32_t primask             = DisableGlobalIRQ();
    mcmgr_mu_tx_queue_t *txQueue = mcmgr_mu_get_tx_queue(base, false);

    if (txQueue != ((void *)0))
    {
        if ((txQueue->count > 0U) && mcmgr_mu_tx_empty(base))
        {
            mcmgr_mu_write_queued(txQueue);
        }
        mcmgr_mu_update_tx_int(txQueue);
    }

    EnableGlobalIRQ(primask);
}

/* Weak MU ISR stubs */
/* implement these in your application to override */

void MU_Tx3EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Tx2EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Tx1EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Tx0EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Rx3FullFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Rx2FullFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Rx1FullFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_Rx0FullFlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_GenInt3FlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_GenInt2FlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_GenInt1FlagISR(MU_Type *base, mcmgr_core_t coreNum);
void MU_GenInt0FlagISR(MU_Type *base, mcmgr_core_t coreNum);

__attribute__((weak)) void MU_Tx3EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Tx2EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Tx1EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Tx0EmptyFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Rx3FullFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Rx2FullFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Rx1FullFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_Rx0FullFlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_GenInt3FlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_GenInt2FlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_GenInt1FlagISR(MU_Type *base, mcmgr_core_t coreNum){};
__attribute__((weak)) void MU_GenInt0FlagISR(MU_Type *base, mcmgr_core_t coreNum){};

#if (defined(MIMXRT1186_cm7_SERIES) || defined(MIMXRT1186_cm33_SERIES) ||                                   \
     defined(MIMXRT1187_cm7_SERIES) || defined(MIMXRT1187_cm33_SERIES) || defined(MIMXRT1189_cm7_SERIES) || \
     defined(MIMXRT1189_cm33_SERIES) || defined(MIMXRT735S_cm33_core0_SERIES) ||                            \
     defined(MIMXRT735S_cm33_core1_SERIES) || defined(MIMXRT758S_cm33_core0_SERIES) ||                      \
     defined(MIMXRT758S_cm33_core1_SERIES) || defined(MIMXRT798S_cm33_core0_SERIES) ||                      \
     defined(MIMXRT798S_cm33_core1_SERIES) ||                                                               \
     defined(MIMXRT735S_hifi4_SERIES) || defined(MIMXRT758S_hifi4_SERIES) ||                                \
     defined(MIMXRT798S_hifi4_SERIES) ||                                                                    \
     defined(MIMXRT735S_hifi1_SERIES) || defined(MIMXRT758S_hifi1_SERIES) ||                                \
     defined(MIMXRT798S_hifi1_SERIES) ||                                                                    \
     defined(KW43B43ZC7_SERIES) || defined(KW43B43ZC7_NBU_SERIES) ||                                        \
     defined(MCXL255_cm0plus_SERIES) || defined(MCXL255_cm33_SERIES) ||                                     \
     defined(MCXL254_cm0plus_SERIES) || defined(MCXL254_cm33_SERIES) ||                                     \
     defined(MCXL253_cm0plus_SERIES) || defined(MCXL253_cm33_SERIES) ||                                     \
     defined(MCXL144_cm0plus_SERIES) || defined(MCXL144_cm33_SERIES) ||                                     \
     defined(MCXL143_cm0plus_SERIES) || defined(MCXL143_cm33_SERIES) ||                                     \
     defined(MCXL142_cm0plus_SERIES) || defined(MCXL142_cm33_SERIES) ||                                     \
     defined(MCXW70AC_SERIES) ||                                                                    \
     defined(MCXE32B_cm7_core0_SERIES) || defined(MCXE32B_cm7_core1_SERIES))

/* MU ISR table */
static void (*const MU_interrupts[MU_ISR_COUNT])(MU_Type *base, mcmgr_core_t coreNum) = {
    MU_Tx0EmptyFlagISR, MU_Tx1EmptyFlagISR, MU_Tx2EmptyFlagISR, MU_Tx3EmptyFlagISR,
    MU_Rx0FullFlagISR,  MU_Rx1FullFlagISR,  MU_Rx2FullFlagISR,  MU_Rx3FullFlagISR,
    MU_GenInt0FlagISR,  MU_GenInt1FlagISR,  MU_GenInt2FlagISR,  MU_GenInt3FlagISR,
};
#else
/* MU ISR table */
static void (*const MU_interrupts[MU_ISR_COUNT])(MU_Type *base, mcmgr_core_t coreNum) = {
    MU_Tx3EmptyFlagISR, MU_Tx2EmptyFlagISR, MU_Tx1EmptyFlagISR, MU_Tx0EmptyFlagISR,
    MU_Rx3FullFlagISR,  MU_Rx2FullFlagISR,  MU_Rx1FullFlagISR,  MU_Rx0FullFlagISR,
    MU_GenInt3FlagISR,  MU_GenInt2FlagISR,  MU_GenInt1FlagISR,  MU_GenInt0FlagISR,
};
#endif

/* MU ISR router */
static void mu_isr(MU_Type *base, mcmgr_core_t coreNum)
{
    uint32_t flags;
    uint32_t i;
    flags = MU_GetStatusFlags(base);

#if (defined(FSL_FEATURE_MU_HAS_RESET_ASSERT_INT) && FSL_FEATURE_MU_HAS_RESET_ASSERT_INT)
    /* The other core reset assert interrupt pending */
    if (0UL != (flags & (uint32_t)kMU_ResetAssertInterruptFlag))
    {
        MU_ClearStatusFlags(base, (uint32_t)kMU_ResetAssertInterruptFlag);
        /* Messages waiting for the reset core are meant for its previous run. */
        mcmgr_mu_tx_queue_reset(base);
        if (MCMGR_eventTable[kMCMGR_RemoteCoreDownEvent].callback != ((void *)0))
        {
            MCMGR_eventTable[kMCMGR_RemoteCoreDownEvent].callback(
                coreNum, 0, MCMGR_eventTable[kMCMGR_RemoteCoreDownEvent].callbackData);
        }
        return;
    }
#endif

    mcmgr_mu_send_queued(base);

    /* Traverse all TE/RF/GIP status flags and call respective callbacks for pending flags */

    /* Start with Transmit Empty status flags, these are all set after the reset so do not call callback unless
       the respective Transmit Interrupt Enable flag in the CR/TCR register is set. */
#if (defined(MIMXRT1186_cm7_SERIES) || defined(MIMXRT1186_cm33_SERIES) ||                                   \
     defined(MIMXRT1187_cm7_SERIES) || defined(MIMXRT1187_cm33_SERIES) || defined(MIMXRT1189_cm7_SERIES) || \
     defined(MIMXRT1189_cm33_SERIES) || defined(MIMXRT735S_cm33_core0_SERIES) ||                            \
     defined(MIMXRT735S_cm33_core1_SERIES) || defined(MIMXRT758S_cm33_core0_SERIES) ||                      \
     defined(MIMXRT758S_cm33_core1_SERIES) || defined(MIMXRT798S_cm33_core0_SERIES) ||                      \
     defined(MIMXRT798S_cm33_core1_SERIES) ||                                                               \
     defined(MIMXRT735S_hifi4_SERIES) || defined(MIMXRT758S_hifi4_SERIES) ||                                \
     defined(MIMXRT798S_hifi4_SERIES) ||                                                                    \
     defined(MIMXRT735S_hifi1_SERIES) || defined(MIMXRT758S_hifi1_SERIES) ||                                \
     defined(MIMXRT798S_hifi1_SERIES) ||                                                                    \
     defined(KW43B43ZC7_SERIES) || defined(KW43B43ZC7_NBU_SERIES) ||                                        \
     defined(MCXL255_cm0plus_SERIES) || defined(MCXL255_cm33_SERIES) ||                                     \
     defined(MCXL254_cm0plus_SERIES) || defined(MCXL254_cm33_SERIES) ||                                     \
     defined(MCXL253_cm0plus_SERIES) || defined(MCXL253_cm33_SERIES) ||                                     \
     defined(MCXL144_cm0plus_SERIES) || defined(MCXL144_cm33_SERIES) ||                                     \
     defined(MCXL143_cm0plus_SERIES) || defined(MCXL143_cm33_SERIES) ||                                     \
     defined(MCXL142_cm0plus_SERIES) || defined(MCXL142_cm33_SERIES) ||                                     \
     defined(MCXW70AC_SERIES) ||                                                                    \
     defined(MCXE32B_cm7_core0_SERIES) || defined(MCXE32B_cm7_core1_SERIES))

    uint32_t tcr_tie_idx = 0;
    for (i = MU_ISR_FLAG_BASE; i < (MU_ISR_FLAG_BASE + MU_TR_COUNT); i++)
    {
        if ((0UL != (flags & (1UL << i))) && (0UL != (base->TCR & (1UL << tcr_tie_idx))))
        {
            MU_interrupts[i - MU_ISR_FLAG_BASE](base, coreNum);
        }
        tcr_tie_idx++;
    }
#else
    for (i = MU_ISR_FLAG_BASE; i < (MU_ISR_FLAG_BASE + MU_TR_COUNT); i++)
    {
        if ((0UL != (flags & (1UL << i))) && (0UL != (base->CR & (1UL << i))))
        {
            MU_interrupts[i - MU_ISR_FLAG_BASE](base, coreNum);
        }
    }
#endif

    /* Continue with RF and GIP status flags. */
    for (i = MU_ISR_FLAG_BASE + MU_TR_COUNT; i < (MU_ISR_FLAG_BASE + MU_ISR_COUNT); i++)
    {
        if (0UL != (flags & (1UL << i)))
        {
            MU_ClearStatusFlags(base, (1UL << i));
            MU_interrupts[i - MU_ISR_FLAG_BASE](base, coreNum);
        }
    }
}

#if (defined(MIMXRT1186_cm33_SERIES) || defined(MIMXRT1187_cm33_SERIES) || defined(MIMXRT1189_cm33_SERIES))
int MU1_IRQHandler(void)
{
    mu_isr(MU1_MUA, kMCMGR_Core1);
    return 0;
}
#elif (defined(MIMXRT1186_cm7_SERIES) || defined(MIMXRT1187_cm7_SERIES) || defined(MIMXRT1189_cm7_SERIES))
int MU1_IRQHandler(void)
{
    mu_isr(MU1_MUB, kMCMGR_Core0);
    /* ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
     * exception return operation might vector to incorrect interrupt.
     * For Cortex-M7, if core speed much faster than peripheral register write speed,
     * the peripheral interrupt flags may be still set after exiting ISR, this results to
     * the same error similar with errata 83869 */
    __DSB();
    return 0;
}
#elif (defined(MIMXRT735S_cm33_core0_SERIES) || defined(MIMXRT758S_cm33_core0_SERIES) || \
       defined(MIMXRT798S_cm33_core0_SERIES))
int MU1_A_IRQHandler(void)
{
    mu_isr(MU1_MUA, kMCMGR_Core1);
    return 0;
}

int MU4_A_IRQHandler(void)
{
    mu_isr(MU4_MUA, kMCMGR_Core2);
    return 0;
}

int MU0_A_IRQHandler(void)
{
    mu_isr(MU0_MUA, kMCMGR_Core3);
    return 0;
}
#elif (defined(MIMXRT735S_cm33_core1_SERIES) || defined(MIMXRT758S_cm33_core1_SERIES) || \
       defined(MIMXRT798S_cm33_core1_SERIES))
int MU1_B_IRQHandler(void)
{
    mu_isr(MU1_MUB, kMCMGR_Core0);
    return 0;
}

int MU3_A_IRQHandler(void)
{
    mu_isr(MU3_MUA, kMCMGR_Core3);
    return 0;
}

int MU2_B_IRQHandler(void)
{
    mu_isr(MU2_MUB, kMCMGR_Core2);
    return 0;
}
#elif (defined(MIMXRT735S_hifi4_SERIES) || defined(MIMXRT758S_hifi4_SERIES) || \
       defined(MIMXRT798S_hifi4_SERIES))
// int MU4_B_IRQHandler(void)
void MU4_B_IRQHandler(void *arg)
{
    (void)arg;

    mu_isr(MU4_MUB, kMCMGR_Core0);
}

// int MU2_A_IRQHandler(void)
void MU2_A_IRQHandler(void *arg)
{
    (void)arg;

    mu_isr(MU2_MUA, kMCMGR_Core1);

}
#elif (defined(MIMXRT735S_hifi1_SERIES) || defined(MIMXRT758S_hifi1_SERIES) || \
       defined(MIMXRT798S_hifi1_SERIES))
// int MU3_B_IRQHandler(void)
void MU3_B_IRQHandler(void *arg)
{
    mu_isr(MU3_MUB, kMCMGR_Core1);
}

// int MU0_B_IRQHandler(void)
void MU0_B_IRQHandler(void *arg)
{
    mu_isr(MU0_MUB, kMCMGR_Core0);
}
#elif (defined(KW43B43ZC7_SERIES) || defined(MCXW70AC_SERIES))
int MU0_IRQHandler(void)
{
    mu_isr(MU0_MUA, kMCMGR_Core1);
    return 0;
}
#elif (defined(KW43B43ZC7_NBU_SERIES))
int MU0_IRQHandler(void)
{
    mu_isr(MU0_MUB, kMCMGR_Core0);
    return 0;
}
#elif (defined(MCXL255_cm33_SERIES) || defined(MCXL254_cm33_SERIES) || \
       defined(MCXL253_cm33_SERIES) || defined(MCXL144_cm33_SERIES) || \
       defined(MCXL143_cm33_SERIES) || defined(MCXL142_cm33_SERIES))
int MU_A_TX_IRQHandler(void)
{
    mu_isr(MUA, kMCMGR_Core1);
    return 0;
}
int MU_A_RX_IRQHandler(void)
{
    mu_isr(MUA, kMCMGR_Core1);
    return 0;
}
int MU_A_INT_IRQHandler(void)
{
    mu_isr(MUA, kMCMGR_Core1);
    return 0;
}
#elif (defined(MCXL255_cm0plus_SERIES) || defined(MCXL254_cm0plus_SERIES) || \
       defined(MCXL253_cm0plus_SERIES) || defined(MCXL144_cm0plus_SERIES) || \
       defined(MCXL143_cm0plus_SERIES) || defined(MCXL142_cm0plus_SERIES))
int MU_B_TX_IRQHandler(void)
{
    mu_isr(MUB, kMCMGR_Core0);
    return 0;
}
int MU_B_RX_IRQHandler(void)
{
    mu_isr(MUB, kMCMGR_Core0);
    return 0;
}
int MU_B_INT_IRQHandler(void)
{
    mu_isr(MUB, kMCMGR_Core0);
    return 0;
}
#elif (defined(MCXE32B_cm7_core0_SERIES))
/* Primary core (M7_0, kMCMGR_Core0), MU2_A side; receives from the secondary
 * core (kMCMGR_Core1). MU2_A has dedicated NVIC lines on MCXE32B (TX, RX and
 * general purpose); all three vectors dispatch into the shared MU ISR router. */
int MU2_A_TX_IRQHandler(void)
{
    mu_isr(MU2_A, kMCMGR_Core1);
    /* Cortex-M7: DSB prevents stale interrupt flag re-entry after ISR exit */
    __DSB();
    return 0;
}
int MU2_A_RX_IRQHandler(void)
{
    mu_isr(MU2_A, kMCMGR_Core1);
    __DSB();
    return 0;
}
int MU2_A_IRQHandler(void)
{
    mu_isr(MU2_A, kMCMGR_Core1);
    __DSB();
    return 0;
}
#elif (defined(MCXE32B_cm7_core1_SERIES))
/* Secondary core (M7_1, kMCMGR_Core1), MU2_B side; receives from the primary
 * core (kMCMGR_Core0). MU2_B has dedicated NVIC lines on MCXE32B (TX, RX and
 * general purpose); all three vectors dispatch into the shared MU ISR router. */
int MU2_B_TX_IRQHandler(void)
{
    mu_isr(MU2_B, kMCMGR_Core0);
    __DSB();
    return 0;
}
int MU2_B_RX_IRQHandler(void)
{
    mu_isr(MU2_B, kMCMGR_Core0);
    __DSB();
    return 0;
}
int MU2_B_IRQHandler(void)
{
    mu_isr(MU2_B, kMCMGR_Core0);
    __DSB();
    return 0;
}
#elif defined(FSL_FEATURE_MU_SIDE_A)

int MUA_IRQHandler(void)
{
    mu_isr(MUA, kMCMGR_Core1);
    /* ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
     * exception return operation might vector to incorrect interrupt.
     * For Cortex-M7, if core speed much faster than peripheral register write speed,
     * the peripheral interrupt flags may be still set after exiting ISR, this results to
     * the same error similar with errata 83869 */
#if (defined __CORTEX_M) && ((__CORTEX_M == 4U) || (__CORTEX_M == 7U))
    __DSB();
#endif
    return 0;
}
#elif defined(FSL_FEATURE_MU_SIDE_B)
int MUB_IRQHandler(void)
{
    mu_isr(MUB, kMCMGR_Core0);
    /* ARM errata 838869, affects Cortex-M4, Cortex-M4F Store immediate overlapping
     * exception return operation might vector to incorrect interrupt.
     * For Cortex-M7, if core speed much faster than peripheral register write speed,
     * the peripheral interrupt flags may be still set after exiting ISR, this results to
     * the same error similar with errata 83869 */
#if (defined __CORTEX_M) && ((__CORTEX_M == 4U) || (__CORTEX_M == 7U))
    __DSB();
#endif
    return 0;
}
#endif
