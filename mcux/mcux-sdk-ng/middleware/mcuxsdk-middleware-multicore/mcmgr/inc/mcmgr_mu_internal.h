/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef MCMGR_MU_INTERNAL_H
#define MCMGR_MU_INTERNAL_H

#include <stdbool.h>
#include <stdint.h>
#include "fsl_mu.h"
#include "mcmgr.h"

/*!
 * @addtogroup mcmgr_internal
 * @{
 */

/*!
 * @brief Number of forced events, other than RPMsg-Lite doorbells, that can wait per MU instance.
 *
 * A forced event that finds the MU TX register occupied waits in the queue until the remote core has read the
 * previous message. These events are never merged; when this many are already waiting,
 * MCMGR_TriggerEventForce() returns kStatus_MCMGR_Error. 0 means such events are only sent when the TX
 * register is free.
 *
 * Precedence: a definition passed to the compiler, then the Kconfig value (CONFIG_MCMGR_MU_FORCED_QUEUE_SIZE),
 * then the platform recommendation from mcmgr_platform.h (MCMGR_MU_FORCED_QUEUE_SIZE_DEFAULT), then 2.
 */
#ifndef MCMGR_MU_FORCED_QUEUE_SIZE
#if defined(CONFIG_MCMGR_MU_FORCED_QUEUE_SIZE)
#define MCMGR_MU_FORCED_QUEUE_SIZE CONFIG_MCMGR_MU_FORCED_QUEUE_SIZE
#elif defined(MCMGR_MU_FORCED_QUEUE_SIZE_DEFAULT)
#define MCMGR_MU_FORCED_QUEUE_SIZE MCMGR_MU_FORCED_QUEUE_SIZE_DEFAULT
#else
#define MCMGR_MU_FORCED_QUEUE_SIZE (2U)
#endif
#endif

/*!
 * @brief Number of distinct RPMsg-Lite doorbells (kMCMGR_RemoteRPMsgEvent) that can wait per MU instance.
 *
 * A doorbell only asks the remote core to process a virtqueue, so a doorbell identical to one already waiting
 * is merged into it. This must be at least the number of distinct doorbell values RPMsg-Lite sends over one MU:
 * 2 per RPMsg-Lite link (one per vring) times the number of links using that MU.
 *
 * Precedence: a definition passed to the compiler, then the Kconfig value (CONFIG_MCMGR_MU_RPMSG_DOORBELL_SLOTS),
 * then the platform recommendation from mcmgr_platform.h (MCMGR_MU_RPMSG_DOORBELL_SLOTS_DEFAULT), then 2.
 */
#ifndef MCMGR_MU_RPMSG_DOORBELL_SLOTS
#if defined(CONFIG_MCMGR_MU_RPMSG_DOORBELL_SLOTS)
#define MCMGR_MU_RPMSG_DOORBELL_SLOTS CONFIG_MCMGR_MU_RPMSG_DOORBELL_SLOTS
#elif defined(MCMGR_MU_RPMSG_DOORBELL_SLOTS_DEFAULT)
#define MCMGR_MU_RPMSG_DOORBELL_SLOTS MCMGR_MU_RPMSG_DOORBELL_SLOTS_DEFAULT
#else
#define MCMGR_MU_RPMSG_DOORBELL_SLOTS (2U)
#endif
#endif

#if (MCMGR_MU_FORCED_QUEUE_SIZE < 0)
#error "MCMGR_MU_FORCED_QUEUE_SIZE must not be negative"
#endif
#if (MCMGR_MU_RPMSG_DOORBELL_SLOTS < 1)
#error "MCMGR_MU_RPMSG_DOORBELL_SLOTS must be at least 1"
#endif

/*!
 * @brief Send a message through the MCMGR MU channel.
 *
 * No message is ever overwritten before the remote core has read it.
 *
 * The forced send never waits. If the TX register is occupied, or other messages are already waiting, the message
 * is queued and written from the MU TX empty interrupt. Forced messages are written in the order they were sent;
 * an RPMsg-Lite doorbell identical to one already waiting is merged into it.
 *
 * The blocking send waits until every forced message queued before it has been written and the remote core has
 * read the previous message, then writes. It writes the queued messages itself when needed, so it also works
 * when the MU interrupt cannot run, for example when it is called from an interrupt of higher priority.
 *
 * @param[in] base MU instance connected to the target core.
 * @param[in] msg Packed MCMGR message (event type in bits 31..16, event data in bits 15..0).
 * @param[in] forcedWrite false for the blocking send, true for the forced send.
 *
 * @return kStatus_MCMGR_Success on success, kStatus_MCMGR_Error when the blocking send times out
 *         (MCMGR_BUSY_POLL_COUNT) or the forced message cannot be queued because its queue is full.
 */
mcmgr_status_t mcmgr_mu_send(MU_Type *base, uint32_t msg, bool forcedWrite);

/*!
 * @brief Drop the messages waiting for one MU instance and stop its TX empty interrupt.
 *
 * Called when the MU is initialized and when the remote core connected to it is reset.
 *
 * @param[in] base MU instance.
 */
void mcmgr_mu_tx_queue_reset(MU_Type *base);

/*!
 * @brief Drop the messages waiting for all MU instances of this core and stop their TX empty interrupts.
 *
 * Called from MCMGR initialization, so a repeated MCMGR_Init() starts with empty queues.
 */
void mcmgr_mu_tx_queue_reset_all(void);

/*! @} */

#endif /* MCMGR_MU_INTERNAL_H */
