/*
 * Copyright 2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#ifndef _FSL_NBOOT_H_
#define _FSL_NBOOT_H_
#include "fsl_common.h"
/*******************************************************************************
 * Definitions
 ******************************************************************************/

/** NBOOT status code (lower 32 bits of the protected return value). */
typedef uint32_t nboot_status_t;

/**
 * Protected return value of ROM functions.
 * Lower 32 bits: nboot_status_t. Upper 32 bits: flow protection token.
 */
typedef uint64_t nboot_status_protected_t;

/** Extract nboot_status_t from a protected return value. */
#define NBOOT_STATUS(protectedStatus) ((nboot_status_t)((uint64_t)(protectedStatus) & 0xFFFFFFFFu))

/** Extract the flow protection token (upper 32 bits) from a protected return value. */
#define NBOOT_FP_TOKEN(protectedStatus) ((uint32_t)((uint64_t)(protectedStatus) >> 32u))

/** Build the full expected 64-bit return value from a token and a status code. */
#define NBOOT_FP_EXPECTED(token, status) ((((uint64_t)(token)) << 32u) | (uint64_t)(uint32_t)(status))

/**
 * Expected flow protection tokens (upper 32 bits of the return value) for
 * each ROM API, when the function completed its regular control flow.
 * Example: ret == NBOOT_FP_EXPECTED(NBOOT_FP_TOKEN_nboot_img_authenticate, kStatus_NBOOT_Success)
 * Note: when a wrapper finds a NULL table entry it returns token 0, which
 * never matches an expected token.
 */
#define NBOOT_FP_TOKEN_nboot_context_init                            (0x5DA1u) /*!< nboot_context_init_romapi */
#define NBOOT_FP_TOKEN_nboot_context_deinit                          (0x30DBu) /*!< nboot_context_deinit */
#define NBOOT_FP_TOKEN_nboot_sb4_load_manifest                       (0x42E7u) /*!< nboot_sb4_load_manifest */
#define NBOOT_FP_TOKEN_nboot_sb4_load_block                          (0x275Au) /*!< nboot_sb4_load_block */
#define NBOOT_FP_TOKEN_nboot_sb4_check_authenticity_and_completeness (0x22E7u) /*!< ..._completeness_romapi */
#define NBOOT_FP_TOKEN_nboot_img_authenticate                        (0x398Bu) /*!< nboot_img_authenticate_romapi */
#define NBOOT_FP_TOKEN_nboot_background_hash_enable                  (0x1CF4u) /*!< nboot_background_hash_enable */

/** Fault-resistant boolean type (32-bit). */
typedef uint32_t nboot_bool_t;
#define kNBOOT_TRUE    (0x3C5AC33Cu) /*!< TRUE */
#define kNBOOT_TRUE256 (0x3C5AC35Au) /*!< TRUE, image signed with P-256 */
#define kNBOOT_TRUE384 (0x3C5AC3A5u) /*!< TRUE, image signed with P-384 */
#define kNBOOT_FALSE   (0x5AA55AA5u) /*!< FALSE */

/** Status codes */
#define kStatus_NBOOT_Success                ((nboot_status_t)0x5A5A5A5Au)
#define kStatus_NBOOT_Fail                   ((nboot_status_t)0x5A5AA5A5u)
#define kStatus_NBOOT_InvalidArgument        ((nboot_status_t)0x5A5AA5F0u)
#define kStatus_NBOOT_RequestTimeout         ((nboot_status_t)0x5A5AA5E1u)
#define kStatus_NBOOT_KeyNotLoaded           ((nboot_status_t)0x5A5AA5E2u)
#define kStatus_NBOOT_AuthFail               ((nboot_status_t)0x5A5AA5E4u)
#define kStatus_NBOOT_OperationNotAvaialable ((nboot_status_t)0x5A5AA5E5u)
#define kStatus_NBOOT_KeyNotAvailable        ((nboot_status_t)0x5A5AA5E6u)
#define kStatus_NBOOT_SelftestFail           ((nboot_status_t)0x5A5AA5E8u)
#define kStatus_NBOOT_InvalidDataFormat      ((nboot_status_t)0x5A5AA5E9u)
#define kStatus_NBOOT_SB4_Hashing            ((nboot_status_t)0x5A2112CEu)
#define kStatus_NBOOT_SB4_Decrypting         ((nboot_status_t)0x5ACC122Eu)

/*******************************************************************************
 * Context
 ******************************************************************************/

/** Size of the NBOOT context in bytes (MCXMW30). */
#define NBOOT_CONTEXT_SIZE (0x000009F4u)

/** Opaque NBOOT context, allocated by the caller (word aligned). */
typedef struct nboot_context_struct
{
    uint32_t opaque[NBOOT_CONTEXT_SIZE / sizeof(uint32_t)];
} nboot_context_t;

/*******************************************************************************
 * Root of trust parameters
 ******************************************************************************/

#define NBOOT_ROOT_CERT_COUNT    (4u)
#define NBOOT_RKTH_SIZE_IN_WORDS (12u)

/** Root key revocation (any other value means revoked) */
#define kNBOOT_RootKey_Enabled (0xAAu)
#define kNBOOT_RootKey_Revoked (0xBBu)
typedef uint32_t nboot_root_key_revocation_t;

/** Root key usage */
#define kNBOOT_RootKeyUsage_DebugCA_ImageCA_FwCA_ImageKey_FwKey (0x0u)
#define kNBOOT_RootKeyUsage_DebugCA                             (0x1u)
#define kNBOOT_RootKeyUsage_ImageCA_FwCA                        (0x2u)
#define kNBOOT_RootKeyUsage_DebugCA_ImageCA_FwCA                (0x3u)
#define kNBOOT_RootKeyUsage_ImageKey_FwKey                      (0x4u)
#define kNBOOT_RootKeyUsage_ImageKey                            (0x5u)
#define kNBOOT_RootKeyUsage_FwKey                               (0x6u)
#define kNBOOT_RootKeyUsage_Unused                              (0x7u)
typedef uint32_t nboot_root_key_usage_t;

/** Root key type */
#define kNBOOT_RootKey_Ecdsa_P256          (0x0000FE01u)
#define kNBOOT_RootKey_Ecdsa_P384          (0x0000FD02u)
#define kNBOOT_RootKey_Ecdsa_P384_MlDsa_87 (0x0000FD04u)
typedef uint32_t nboot_root_key_type_and_length_t;

/** SoC lifecycle */
/* Need align those with names from RM */
#define nboot_lc_oemOpen        (0xFFFC0003u)  /* Develop */
#define nboot_lc_oemSecureWorld (0xFFF80007u)  /* Develop2 */
#define nboot_lc_oemClosed      (0xFFF0000Fu)  /* In-field */
#define nboot_lc_oemLocked      (0xFF3000CFu)  /* In-field locked*/
#define nboot_lc_oemFieldReturn (0xFFE0001Fu)  /* Fa return */
typedef uint32_t nboot_soc_lifecycle_t;

/** Core identifier, this is added in A1 */
#define nboot_soc_core_id_default (0x0ul)
#define nboot_soc_core_id_cpu_0   (0x8CDD6421ul)
#define nboot_soc_core_id_cpu_1   (0x5B7A8CDDul)
typedef uint32_t nboot_soc_core_id_t;

/** Root of trust parameters, read by the caller from CFPA/CMPA/OTP. */
typedef struct nboot_rot_auth_parms
{
    nboot_root_key_revocation_t soc_rootKeyRevocation[NBOOT_ROOT_CERT_COUNT]; /*!< CFPA: ROTKH_REVOKE */
    uint32_t soc_imageKeyRevocation;                                          /*!< CFPA: IMAGE_KEY_REVOKE */
    uint32_t soc_rkh[NBOOT_RKTH_SIZE_IN_WORDS];                               /*!< CMPA: ROTKH */
    uint32_t soc_rkh_1[NBOOT_RKTH_SIZE_IN_WORDS];                             /*!< CMPA: ROTKH (ML-DSA) */
    uint32_t soc_numberOfRootKeys;                                            /*!< must be 4 */
    nboot_root_key_usage_t soc_rootKeyUsage[NBOOT_ROOT_CERT_COUNT];           /*!< CMPA */
    nboot_root_key_type_and_length_t soc_rootKeyTypeAndLength;                /*!< root key type */
    nboot_soc_lifecycle_t soc_lifecycle;                                      /*!< OTP lifecycle */
    #if 0
    /* this was added in A1 */
    nboot_soc_core_id_t soc_coreId;                                           /*!< core identifier */
    #endif
} nboot_rot_auth_parms_t;

/** Image authentication parameters */
typedef struct nboot_img_auth_parms_struct
{
    nboot_rot_auth_parms_t soc_RoTNVM;   /*!< root of trust parameters */
    uint32_t soc_trustedFirmwareVersion; /*!< CFPA: Secure_FW_Version */
} nboot_img_auth_parms_t;

/*******************************************************************************
 * SB4 parameters
 ******************************************************************************/

#define NBOOT_SB4_MANIFEST_MAX_SIZE_IN_BYTES (16UL * 1024UL)
#define NBOOT_SB4_BLOCK_MAX_SIZE_IN_BYTES    (2UL * sizeof(uint32_t) + 48UL + 4UL * 1024UL)

/** SB4 manifest loading parameters */
typedef struct nboot_sb4_load_manifest_parms_struct
{
    nboot_rot_auth_parms_t soc_RoTNVM;   /*!< root of trust parameters */
    uint32_t soc_trustedFirmwareVersion; /*!< CFPA: Secure_FW_Version */
    uint32_t maxBlockSize;               /*!< maximal supported data block size */
    uint8_t pckBlob[48];                 /*!< CUST_MK_SK RFC3394 blob */
} nboot_sb4_load_manifest_parms_t;

/* ROM API structure*/
typedef struct nboot_interface_struct
{
    nboot_status_protected_t (*nboot_context_init)(nboot_context_t *context);
    nboot_status_protected_t (*nboot_context_deinit)(nboot_context_t *context);
    const void *reserved0;
    nboot_status_protected_t (*nboot_sb4_load_manifest)(nboot_context_t *context,
                                                        const uint32_t *manifest,
                                                        nboot_sb4_load_manifest_parms_t *parms);
    nboot_status_protected_t (*nboot_sb4_load_block)(nboot_context_t *context, uint32_t *block);
    nboot_status_protected_t (*nboot_sb4_check_authenticity_and_completeness)(
        nboot_context_t *context, const uint32_t *address, nboot_sb4_load_manifest_parms_t *parms);
    nboot_status_protected_t (*nboot_img_authenticate)(nboot_context_t *context,
                                                       const uint8_t imageStartAddress[],
                                                       nboot_bool_t *isSignatureVerified,
                                                       nboot_img_auth_parms_t *parms);
    const void *reserved1;
    const void *reserved2;
    nboot_status_protected_t (*nboot_background_hash_enable)(nboot_context_t *context, uint32_t hashDmaChannel);
} nboot_interface_t;

/*******************************************************************************
 * API
 ******************************************************************************/

#if defined(__cplusplus)
extern "C" {
#endif

/*!
 * @brief This API is used for initializing the nboot context data structure.
 * It must be called before calling other nboot APIs which performs authentication and SB4 processing.
 */
nboot_status_protected_t NBOOT_ContextInit(nboot_context_t *context);

/*!
 * @brief This API is used to release context used by all nboot functions.
 */
nboot_status_protected_t NBOOT_ContextDeinit(nboot_context_t *context);

/*!
 * @brief This API is used to verify nboot SB4 manifest. It loads keys into the key store so that they
 * can be used for subsequent operations such as nboot_sb4_load_block. NBOOT context must be
 * initialized by the API nboot_context_init before calling this API.
 */
nboot_status_protected_t NBOOT_SB4LoaderManifest(nboot_context_t *context,
                                                 uint32_t *manifest,
                                                 nboot_sb4_load_manifest_parms_t *parms);

/*!
 * @brief This API is used to verify and decrypt NBOOT SB4 block. Decryption is performed in-place.
 * NBOOT context must be initialized by the API nboot_context_init before calling this API.
 */
nboot_status_protected_t NBOOT_SB4LoaderBlock(nboot_context_t *context, uint32_t *block);

/*!
 * @brief This API is used to check whether the downloaded SB4 file is correct, complete and valid.
 */
nboot_status_protected_t NBOOT_SB4CheckAuthenticityAndCompleteness(nboot_context_t *context,
                                                                         const uint32_t *address,
                                                                         nboot_sb4_load_manifest_parms_t *parms);

/*
 * This API is used to authenticate signed image with asymmetric cryptography.
 */
nboot_status_protected_t NBOOT_ImgAuthenticate(nboot_context_t *context,
                                                     uint8_t imageStartAddress[],
                                                     nboot_bool_t *isSignatureVerified,
                                                     nboot_img_auth_parms_t *parms);

/*!
 * @brief This API is used to configure DMA channel and enable using DMA to run hash
 * calculation in background which decreases image authentication time. The DMA peripheral
 * must be configured, nboot will configure the channel descriptor only.
 */
nboot_status_protected_t NBOOT_BackgroundHashEnable(nboot_context_t *context, uint32_t hashDmaChannel);

#if defined(__cplusplus)
}
#endif

#endif /* _FSL_NBOOT_H_ */
