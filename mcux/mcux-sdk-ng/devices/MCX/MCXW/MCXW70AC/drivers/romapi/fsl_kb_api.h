/*
 * Copyright 2025-2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef _API_KB_API_H_
#define _API_KB_API_H_

#include "fsl_common.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/*! @brief Details of the operation to be performed by the ROM.
 *
 * The #kRomAuthenticateImage operation requires the entire signed image to be
 * available to the application.
 */
typedef enum kb_operation_tag
{
    kRomAuthenticateImage = 1,  /*!< Authenticate the SB file. */
    kRomLoadImage = 2,          /*!< Load and process the SB file. */
    kRomOperationCount,
} kb_operation_t;

/*! @brief Security profile flags.*/
enum kb_security_profile_tag
{
    kKbootMinRSA4096 = (1 << 16),
};

typedef struct kb_region_tag kb_region_t;

/*! @brief User-provided options passed into kb_init().
 *
 * The @a buffer field is a pointer to memory provided by the caller for use by
 * Kboot during execution of the operation. Minimum size is the size of each
 * certificate in the chain plus 432 bytes additional per certificate.
 *
 * The @a profile field is a mask that specifies which features are required in
 * the SB file or image being processed. This includes the minimum AES and RSA
 * key sizes. See the kb_security_profile_tag enum for profile mask constants.
 * The image being loaded or authenticated must match the profile or an error will
 * be returned.
 *
 * @a minBuildNumber is an optional field that can be used to prevent version
 * rollback. The API will check the build number of the image, and if it is less
 * than @a minBuildNumber will fail with an error.
 *
 * @a maxImageLength is used to verify the @a offsetToCertificateBlockHeaderInBytes
 * value at the beginning of a signed image. It should be set to the length of
 * the SB file. If verifying an image in flash, it can be set to the internal
 * flash size or a large number like 0x10000000.
 *
 * @a userRHK can optionally be used by the user to override the RHK in IFR. If
 * @a userRHK is not NULL, it points to a 32-byte array containing the SHA-256 of
 * the root certificate's RSA public key.
 *
 * The @a regions field and @a regionCount are reserved for future.
 *
 * @a overrideSBBootSectionID is reserved for future
 *
 * The @a userSBKEK field lets a user provide their own AES-256 key for unwrapping
 * keys in an SB file during the #kKbootLoadSB operation. @a userSBKEK should point
 * to a 32-byte AES-256 key. If @a userSBKEK is NULL then the IFR SBKEK will be used.
 * After kb_init() returns, the caller should zero out the data pointed to by @a
 * userSBKEK, as the API will have installed the key in the CAU3.
 */
typedef struct kb_load_sb_tag
{
    uint32_t profile;
    uint32_t minBuildNumber;
    uint32_t overrideSBBootSectionID;
    uint32_t *userSBKEK;
    uint32_t regionCount;
    const kb_region_t *regions;
} kb_load_sb_t;

typedef struct kb_authenticate_tag
{
    uint32_t profile;
    uint32_t minBuildNumber;
    uint32_t maxImageLength;
    uint32_t *userRHK;
} kb_authenticate_t;

typedef struct kb_options_tag
{
    uint32_t version; /*!< Should be set to #kRomApiVersion = 1. */
    uint8_t *buffer;  /*!< Caller-provided buffer used by Kboot. */
    uint32_t bufferLength; /*!< Length of the provided buffer */
    kb_operation_t op;  /*!< Operation to be done - use kRomLoadImage */
    union
    {
        /*!< Settings for #kKbootAuthenticate operation. */
        kb_authenticate_t authenticate;
        /*!< Settings for #kKbootLoadSB operation. */
        kb_load_sb_t loadSB;
    };
} kb_options_t;

typedef struct kb_opaque_session_ref_tag
{
    uint32_t internal_data[7];
} kb_session_ref_t;

typedef struct _kb_interface
{
    /*!< Initialize the API. */
    status_t (*kb_init)(kb_session_ref_t **session_out, const kb_options_t *options);
    status_t (*kb_deinit)(kb_session_ref_t *session);
    status_t (*kb_execute)(kb_session_ref_t *session, const uint8_t *data, uint32_t dataLength);
} kb_interface_t;

/*******************************************************************************
 * API
 ******************************************************************************/
#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * @brief This API is used to initialize bootloader and nboot context necessary to process SB4 file format.
 *
 * @param session_out Pointer to a session to be passed into subsequent API calls.
 * @param options Options passed to the function call.
 *
 * @retval #kStatus_Success API was executed successfully.
 * @retval #kStatus_Fail API execution failed.
 */
status_t KB_Init(kb_session_ref_t **session_out, const kb_options_t *options);

/*!
 * @brief This API is used to decrypt SB4 file and store signed image contents specified by loader
 * command supported while generating SB4 image through JSON configuration.
 *
 * @param session Pointer to a session to be passed into subsequent API calls.
 * @param data A Pointer to start of sb file data in memory.
 * @param dataLength sb file data length in bytes.
 *
 * @retval #kStatus_Success API was executed successfully.
 * @retval #kStatus_Fail API execution failed.
 * @retval #kStatus_InvalidArgument An invalid argument is provided.
 * @retval #kStatus_ROM_LPSPI_Busy LPSPI transfer is busy.
 * @retval #kStatus_RomLdr_DataUnderrun
 */
status_t KB_Execute(kb_session_ref_t *session, const uint8_t *data, uint32_t dataLength);

/*!
 * @brief This API is used to release nboot context and finalize SB4 file processing.
 *
 * @param session Pointer to a session to be passed into subsequent API calls.
 *
 * @retval #kStatus_Success API was executed successfully.
 * @retval #kStatus_Fail API execution failed.
 */
status_t KB_Deinit(kb_session_ref_t *session);

#if defined(__cplusplus)
}
#endif


/*!
 *@}
 */

#endif /* _API_KB_API_H_ */
