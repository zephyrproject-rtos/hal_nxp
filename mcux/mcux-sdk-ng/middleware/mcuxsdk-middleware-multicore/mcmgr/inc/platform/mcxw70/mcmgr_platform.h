/*
 * Copyright 2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef MCMGR_PLATFORM_H_
#define MCMGR_PLATFORM_H_

#include <stdint.h>

/* Count of cores in the system */
#define MCMGR_CORECOUNT 2

/* Count of memory regions in the system */
#define MCMGR_MEMREGCOUNT 2

/* MCMGR MU channel index - used for passing startupData */
#define MCMGR_MU_CHANNEL 3

/* Recommended number of forced events, RPMsg-Lite doorbells excluded, that can wait per MU: 2 for the
   application plus 1 for the wireless framework NBU fault trigger. Overridden by Kconfig
   MCMGR_MU_FORCED_QUEUE_SIZE. */
#define MCMGR_MU_FORCED_QUEUE_SIZE_DEFAULT (3U)

#endif /* MCMGR_PLATFORM_H_ */
