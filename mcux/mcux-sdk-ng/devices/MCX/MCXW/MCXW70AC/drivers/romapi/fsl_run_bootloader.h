/*
 * Copyright 2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef _FSL_RUN_BOOTLOADER_H_
#define _FSL_RUN_BOOTLOADER_H_

#include "fsl_common.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/
/*!
 * @brief Argument passed to the runBootloader ROM API.
 *
 * The ROM stores the raw 32-bit value into a register that survives a reset and
 * then resets the device, causing the bootloader to run.
 */
typedef struct
{
    uint32_t option; /* Complete 32 bit encoding */
} user_app_boot_invoke_option_t;

#define USER_APP_BOOT_RESERVED_SHIFT 0U
#define USER_APP_BOOT_RESERVED_MASK  (0xFFu << USER_APP_BOOT_RESERVED_SHIFT) /* 8 bits */

#define BOOT_IMAGE_INDEX_MAIN_IMAGE     0x1U
#define BOOT_IMAGE_INDEX_NBU_IMAGE      0x2U
#define BOOT_IMAGE_INDEX_BOTH_IMAGE     0x3U
#define USER_APP_BOOT_IMAGE_INDEX_SHIFT 8U
#define USER_APP_BOOT_IMAGE_INDEX_MASK  (0xFu << USER_APP_BOOT_IMAGE_INDEX_SHIFT) /* 4 bits */
#define USER_APP_BOOT_IMAGE_INDEX(x) \
    (((uint32_t)(((uint32_t)(x)) << USER_APP_BOOT_IMAGE_INDEX_SHIFT)) & USER_APP_BOOT_IMAGE_INDEX_MASK)

#define USER_APP_BOOT_INSTANCE_SHIFT 12U
#define USER_APP_BOOT_INSTANCE_MASK  (0xFu << USER_APP_BOOT_INSTANCE_SHIFT) /* 4 bits */
#define USER_APP_BOOT_INSTANCE(x) \
    (((uint32_t)(((uint32_t)(x)) << USER_APP_BOOT_INSTANCE_SHIFT)) & USER_APP_BOOT_INSTANCE_MASK)

#define BOOT_INTERFACE_UART           0x0U
#define BOOT_INTERFACE_I2C            0x1U
#define BOOT_INTERFACE_SPI            0x2U
#define BOOT_INTERFACE_CAN            0x3U
#define BOOT_INTERFACE_AUTODETECT     0x15U
#define USER_APP_BOOT_INTERFACE_SHIFT 16U
#define USER_APP_BOOT_INTERFACE_MASK  (0xFu << USER_APP_BOOT_INTERFACE_SHIFT) /* 4 bits */
#define USER_APP_BOOT_INTERFACE(x) \
    (((uint32_t)(((uint32_t)(x)) << USER_APP_BOOT_INTERFACE_SHIFT)) & USER_APP_BOOT_INTERFACE_MASK)

#define BOOT_MODE_MASTER_BOOT    0x0U
#define BOOT_MODE_ISP_BOOT       0x1U
#define BOOT_MODE_UPDATE_IMAGE   0x3U
#define USER_APP_BOOT_MODE_SHIFT 20U
#define USER_APP_BOOT_MODE_MASK  (0xFu << USER_APP_BOOT_MODE_SHIFT) /* 4 bits */
#define USER_APP_BOOT_MODE(x)    (((uint32_t)(((uint32_t)(x)) << USER_APP_BOOT_MODE_SHIFT)) & USER_APP_BOOT_MODE_MASK)

#define BOOT_ARG_TAG            0xEBU
#define USER_APP_BOOT_TAG_SHIFT 24U
#define USER_APP_BOOT_TAG_MASK  (0xFFu << USER_APP_BOOT_TAG_SHIFT) /* 8 bits */
#define USER_APP_BOOT_TAG(x)    (((uint32_t)(((uint32_t)(x)) << USER_APP_BOOT_TAG_SHIFT)) & USER_APP_BOOT_TAG_MASK)

#define BOOT_ARG_ENCODE(image_index, instance, interface, mode)                                            \
    (USER_APP_BOOT_TAG(BOOT_ARG_TAG) | (USER_APP_BOOT_MODE(mode)) | (USER_APP_BOOT_INTERFACE(interface)) | \
     (USER_APP_BOOT_INSTANCE(instance)) | (USER_APP_BOOT_IMAGE_INDEX(image_index)))

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif
/*!
 * @brief Enter the ROM bootloader from the application.
 *
 * This API stores the value pointed to by @p arg into a register that survives
 * a reset and then resets the device, causing the ROM bootloader to run. The
 * bootloader examines the stored argument and acts accordingly (see
 * #user_app_boot_invoke_option_t). This function does not return on success.
 *
 * @param arg Pointer to a 32-bit #user_app_boot_invoke_option_t value that
 *            controls how to enter the bootloader.
 */
void ROM_RunBootloader(uint32_t *arg);

#if defined(__cplusplus)
}
#endif

#endif /* _FSL_RUN_BOOTLOADER_H_ */
