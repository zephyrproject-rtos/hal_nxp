/*
 * Copyright 2026 NXP
 *
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include "fsl_run_bootloader.h"
#include "fsl_flash_api.h"
#include "fsl_lpspi_flash.h"
#include "fsl_kb_api.h"
#include "fsl_nboot.h"

/*******************************************************************************
 * Definitions
 ******************************************************************************/

/* Component ID definition, used by tools. */
#ifndef FSL_COMPONENT_ID
#define FSL_COMPONENT_ID "driver.romapi"
#endif

/*
 * FMU flash alias bit (bit 28). The FMU exposes the flash at two aliases that
 * differ only by this bit; clearing it normalizes an address to the primary
 * alias that the flash descriptors (blockBase/pflashIfr0Start) are expressed in,
 * so range checks compare like-for-like. Replaces the former 0xEFFFFFFF magic.
 */
#define FLASH_FMU_ALIAS_MASK (0x10000000U)

/*
 *!@brief Structure of version property.
 *
 *!@ingroup bl_core
 */
typedef union StandardVersion
{
    struct
    {
        uint32_t bugfix : 8; /*!< bugfix version [7:0] */
        uint32_t minor : 8;  /*!< minor version [15:8] */
        uint32_t major : 8;  /*!< major version [23:16] */
        uint32_t name : 8;   /*!< name [31:24] */
    } bitfield;
    uint32_t version;        /*!< combined version numbers. */
} standard_version_t;

/*!
 * @brief Root of the bootloader API tree.
 *
 * An instance of this struct resides in read-only memory in the bootloader. It
 * provides a user application access to APIs exported by the bootloader.
 *
 * @note The order of existing fields must not be changed.
 */
typedef struct BootloaderTree
{
    void (*runBootloader)(uint32_t *arg);                   /*!< Function to start the bootloader executing.*/
    const flash_driver_interface_t *flashDriver;            /*!< Internal Flash driver API.*/
    const kb_interface_t *kbApi;                            /*!< Bootloader API.*/
    const nboot_interface_t *nbootAuthenticate;             /*!< Image authentication API.*/
    const lpspi_flash_driver_interface_t *lpspiFlashDriver; /*!< Internal Flash driver API.*/
    standard_version_t version;                             /*!< Bootloader version number.*/
    const char *copyright;                                  /*!< Copyright string.*/
} bootloader_tree_t;

/*******************************************************************************
 * Prototypes
 ******************************************************************************/
static status_t flash_check_param(
    flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes, uint32_t alignmentBaseline);

static void flash_copy_tail(uint32_t *dstWords, const uint32_t *srcWords, uint32_t extraBytes);

/*******************************************************************************
 * Variables
 ******************************************************************************/
/*
 * Fixed address of the ROM API tree. The ROM places the bootloader_tree_t instance at
 * this read-only address.
 */
#define BOOTLOADER_API_TREE_POINTER ((bootloader_tree_t *)0x14847000u)

/*******************************************************************************
 * Code
 ******************************************************************************/
static void flash_copy_tail(uint32_t *dstWords, const uint32_t *srcWords, uint32_t extraBytes)
{
    /*
     * memcpy expects void* arguments. The union aliasing below converts the
     * uint32_t* buffers to void* without triggering MISRA pointer-conversion
     * diagnostics, keeping this logic in one place for both program paths.
     */
    union
    {
        const uint32_t *words;
        const void *raw;
    } srcPtr;
    union
    {
        uint32_t *words;
        void *raw;
    } dstPtr;

    srcPtr.words = srcWords;
    dstPtr.words = dstWords;

    (void)memcpy(dstPtr.raw, srcPtr.raw, extraBytes);
}

/******************************************************
 * Flash driver
 ******************************************************/
/*!
 * @brief Initializes the global flash properties structure members.
 *
 * This function checks and initializes the Flash module for the other Flash APIs.
 */
status_t FLASH_Init(flash_config_t *config)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_init(config);

    return status;
}

/*!
 * @brief Erases the Dflash sectors encompassed by parameters passed into function.
 */
status_t FLASH_Erase(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes, uint32_t key)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status = kStatus_Fail;

    /* Validate address range/alignment the same way the program paths do. */
    status = flash_check_param(config, base, start, lengthInBytes, FSL_FEATURE_FLASH_PFLASH_SECTOR_SIZE);
    if (status == kStatus_FLASH_Success)
    {
        /* Clear flash cache before every erase to prevent the possibility of returning stale data */
        MCM->CPCR2 |= MCM_CPCR2_CCBC_MASK;

        status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_erase_sector(config, base, start, lengthInBytes, key);
    }
    else
    {
        ; /* Do nothing */
    }

    return status;
}

/*!
 * @brief Programs flash phrases with data at locations passed in through parameters.
 */
status_t FLASH_Program(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t *src, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);
    assert(NULL != src);

    status_t status = kStatus_Fail;

    status = flash_check_param(config, base, start, lengthInBytes, FSL_FEATURE_FLASH_PFLASH_PHRASE_SIZE);
    if (status == kStatus_FLASH_Success)
    {
        /* Clear flash cache before every program to prevent the possibility of returning stale data */
        MCM->CPCR2 |= MCM_CPCR2_CCBC_MASK;
        /* Align length to whole phrase */
        uint32_t alignedLength = ALIGN_DOWN(lengthInBytes, sizeof(uint8_t) * FSL_FEATURE_FLASH_PFLASH_PHRASE_SIZE);
        uint32_t extraBytes    = lengthInBytes - alignedLength;
        uint32_t *srcWord      = (uint32_t *)(uintptr_t)src;

        if (alignedLength > 0U)
        {
            uint32_t endAddress = start + alignedLength - 1U;
            while (start <= endAddress)
            {
                status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_program_phrase(
                    config, base, start, srcWord, FSL_FEATURE_FLASH_PFLASH_PHRASE_SIZE);
                if (kStatus_FLASH_Success != status)
                {
                    break;
                }
                else
                {
                    /* Increment to the next phrase */
                    start += FSL_FEATURE_FLASH_PFLASH_PHRASE_SIZE;
                    srcWord += 4U;
                }
            }
        }
        else
        {
            ; /* Do nothing */
        }

        if ((kStatus_FLASH_Success == status) && (extraBytes > 0U))
        {
            uint32_t extraData[4] = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};

            /* Copy extra bytes to phrase buffer */
            flash_copy_tail(&extraData[0], srcWord, extraBytes);

            status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_program_phrase(
                config, base, start, extraData, FSL_FEATURE_FLASH_PFLASH_PHRASE_SIZE);
        }
    }
    else
    {
        ; /* Do nothing */
    }

    return status;
}

/*!
 * @brief Programs flash pages with data at locations passed in through parameters.
 */
status_t FLASH_ProgramPage(
    flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t *src, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);
    assert(NULL != src);

    status_t status = kStatus_Fail;

    status = flash_check_param(config, base, start, lengthInBytes, FSL_FEATURE_FLASH_PFLASH_PAGE_SIZE);
    if (status == kStatus_FLASH_Success)
    {
        /* Clear flash cache before every program to prevent the possibility of returning stale data */
        MCM->CPCR2 |= MCM_CPCR2_CCBC_MASK;
        /* Align length to whole page. */
        uint32_t alignedLength = ALIGN_DOWN(lengthInBytes, sizeof(uint8_t) * FSL_FEATURE_FLASH_PFLASH_PAGE_SIZE);
        uint32_t extraBytes    = lengthInBytes - alignedLength;
        uint32_t *srcWord      = (uint32_t *)(uintptr_t)src;

        if (alignedLength > 0U)
        {
            uint32_t endAddress = start + alignedLength - 1U;
            while (start <= endAddress)
            {
                status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_program_page(
                    config, base, start, srcWord, FSL_FEATURE_FLASH_PFLASH_PAGE_SIZE);
                if (kStatus_FLASH_Success != status)
                {
                    break;
                }
                else
                {
                    /* Increment to the next page */
                    start += FSL_FEATURE_FLASH_PFLASH_PAGE_SIZE;
                    srcWord += 32U;
                }
            }
        }
        else
        {
            ; /* Do nothing */
        }

        if ((kStatus_FLASH_Success == status) && (extraBytes > 0U))
        {
            uint32_t extraData[32] = {
                0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu,
                0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu};

            /* Copy extra bytes to page buffer. */
            flash_copy_tail(&extraData[0], srcWord, extraBytes);

            status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_program_page(config, base, start, extraData,
                                                                                  FSL_FEATURE_FLASH_PFLASH_PAGE_SIZE);
        }
    }
    else
    {
        ; /* Do nothing */
    }

    return status;
}

/*!
 * @brief Verify that the flash phrases are erased
 */
status_t FLASH_VerifyErasePhrase(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_verify_erase_phrase(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Verify that all flash and IFR space is erased
 */
status_t FLASH_VerifyEraseAll(FMU_Type *base)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_verify_erase_all(base);

    return status;
}

/*!
 * @brief Verify that the flash pages are erased
 */
status_t FLASH_VerifyErasePage(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_verify_erase_page(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Verify that the flash sector are erased
 */
status_t FLASH_VerifyEraseSector(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_verify_erase_sector(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Checking if a flash block is in the erased state.
 */
status_t FLASH_VerifyEraseBlock(flash_config_t *config, FMU_Type *base, uint32_t blockaddr)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_verify_erase_block(config, base, blockaddr);

    return status;
}

/*!
 * @brief Read into MISR
 *
 * The Read into MISR operation generates a signature based on the contents of the selected
 * flash memory using an embedded MISR.
 */
status_t FLASH_ReadIntoMisr(
    flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t endAddr, uint32_t *seed, uint32_t *signature)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);
    assert(NULL != seed);
    assert(NULL != signature);

    status_t status;
    status =
        BOOTLOADER_API_TREE_POINTER->flashDriver->flash_read_into_misr(config, base, start, endAddr, seed, signature);

    return status;
}

/*!
 * @brief Returns the desired flash property.
 */
status_t FLASH_GetProperty(flash_config_t *config, flash_property_tag_t whichProperty, uint32_t *value)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != value);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->flash_get_property(config, whichProperty, value);

    return status;
}

/*!
 * @brief Returns the flash driver API version number reported by the ROM.
 */
uint32_t FLASH_GetVersion(void)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);

    return BOOTLOADER_API_TREE_POINTER->flashDriver->version;
}

#if defined(__IAR_SYSTEMS_ICC__)
__ramfunc
#elif defined(__GNUC__)
__attribute__ ((section (".ramfunc")))
#endif
    void
    FLASH_CACHE_Disable(void)
{
    /* Unlock SYSCON write access */
    SYSCON->AUTHENTICATE = 0xaaaaaaaa;
    /* Clear the flash cache */
    SYSCON->FMC0_CTRL |= SYSCON_FMC0_CTRL_ECFC(0x1);
    /* Disable flash cache, flash instruction caching and flash data caching */
    SYSCON->FMC0_CTRL |= SYSCON_FMC0_CTRL_DFC(0x1) | SYSCON_FMC0_CTRL_DFIC(0x1) | SYSCON_FMC0_CTRL_DFDC(0x1);
    /* Disable flash speculate and data prefetch */
    SYSCON->FMC0_CTRL |= SYSCON_FMC0_CTRL_DFS(0x1) | SYSCON_FMC0_CTRL_DDP(0x1);

    __ISB();
    __DSB();
}

#if defined(__IAR_SYSTEMS_ICC__)
__ramfunc
#elif defined(__GNUC__)
__attribute__ ((section (".ramfunc")))
#endif
    void
    FLASH_CACHE_Clear(bool isPreProcess)
{
    /* Unlock SYSCON write access */
    SYSCON->AUTHENTICATE = 0xaaaaaaaa;

    if (isPreProcess == false)
    {
        /* Clear the flash cache */
        SYSCON->FMC0_CTRL |= SYSCON_FMC0_CTRL_ECFC(0x1);
        /* Enable flash speculate and data prefetch */
        SYSCON->FMC0_CTRL &= ~(SYSCON_FMC0_CTRL_DFS_MASK | SYSCON_FMC0_CTRL_DDP_MASK);
    }
    else
    {
        /* Disable flash speculate and data prefetch */
        SYSCON->FMC0_CTRL |= SYSCON_FMC0_CTRL_DFS(0x1) | SYSCON_FMC0_CTRL_DDP(0x1);
    }

    /* Memory barriers for good measure.
     * All Cache, Branch predictor and TLB maintenance operations before this instruction complete */
    __ISB();
    __DSB();
}

static status_t flash_check_param(
    flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes, uint32_t alignmentBaseline)
{
    assert(NULL != config);
    assert(NULL != base);

    status_t status = kStatus_FLASH_InvalidArgument;

    if (lengthInBytes == 0U)
    {
        status = kStatus_FLASH_Success;
    }
#if defined(RF_FMU)
    else if (((base != FMU0) && (base != RF_FMU)) || (0u == alignmentBaseline))
    {
        status = kStatus_FLASH_InvalidArgument;
    }
#else
    else if ((base != FMU0) || (0u == alignmentBaseline))
    {
        status = kStatus_FLASH_InvalidArgument;
    }
#endif
    /* Verify the start is alignmentBaseline aligned. */
    else if ((start & (alignmentBaseline - 1U)) != 0u)
    {
        status = kStatus_FLASH_AlignmentError;
    }
    else
    {
        /*
         * Mask off bit 28, the FMU alias bit that selects the non-cacheable
         * flash alias. The range checks below are performed against the
         * descriptor base addresses, which use the primary (bit-28 clear)
         * address space.
         */
        start = start & ~FLASH_FMU_ALIAS_MASK;

        if (base == FMU0)
        {
            /* Validates the range of the given address */
            if ((start >= config->msf1Config[0].flashDesc.blockBase) &&
                ((start + lengthInBytes) <=
                 (config->msf1Config[0].flashDesc.blockBase + config->msf1Config[0].flashDesc.totalSize)))
            {
                status = kStatus_FLASH_Success;
            }
            else if ((start >= config->msf1Config[0].ifrDesc.pflashIfr0Start) &&
                     ((start + lengthInBytes) <= (config->msf1Config[0].ifrDesc.pflashIfr0Start +
                                                  config->msf1Config[0].ifrDesc.pflashIfr0MemSize)))
            {
                status = kStatus_FLASH_Success;
            }
            else
            {
                status = kStatus_FLASH_AddressError;
            }
        }
        else /* if (base == RF_FMU) */
        {
            /* Validates the range of the given address */
            if ((start >= config->msf1Config[1].flashDesc.blockBase) &&
                ((start + lengthInBytes) <=
                 (config->msf1Config[1].flashDesc.blockBase + config->msf1Config[1].flashDesc.totalSize)))
            {
                status = kStatus_FLASH_Success;
            }
            else if ((start >= config->msf1Config[1].ifrDesc.pflashIfr0Start) &&
                     ((start + lengthInBytes) <= (config->msf1Config[1].ifrDesc.pflashIfr0Start +
                                                  config->msf1Config[1].ifrDesc.pflashIfr0MemSize)))
            {
                status = kStatus_FLASH_Success;
            }
            else
            {
                status = kStatus_FLASH_AddressError;
            }
        }
    }

    return status;
}

/******************************************************
 * IFR driver
 ******************************************************/
/*!
 * @brief Verify that the ifr phrases are erased
 */
status_t FLASH_VerifyEraseIFRPhrase(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->ifr_verify_erase_phrase(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Verify that the ifr pages are erased
 */
status_t FLASH_VerifyEraseIFRPage(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->ifr_verify_erase_page(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Verify that the ifr sectors are erased
 */
status_t FLASH_VerifyEraseIFRSector(flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t lengthInBytes)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);

    status_t status;
    status = BOOTLOADER_API_TREE_POINTER->flashDriver->ifr_verify_erase_sector(config, base, start, lengthInBytes);

    return status;
}

/*!
 * @brief Read IFR into MISR
 *
 * The Read IFR into MISR operation generates a signature based on the contents of the
 * selected IFR space using an embedded MISR.
 */
status_t FLASH_ReadIFRIntoMisr(
    flash_config_t *config, FMU_Type *base, uint32_t start, uint32_t endAddr, uint32_t *seed, uint32_t *signature)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != config);
    assert(NULL != base);
    assert(NULL != seed);
    assert(NULL != signature);

    status_t status;
    status =
        BOOTLOADER_API_TREE_POINTER->flashDriver->ifr_read_into_misr(config, base, start, endAddr, seed, signature);

    return status;
}

/********************************************************************************
 *  Lpspi EEPROM API
 *******************************************************************************/
/*!
 * @brief Initialize SPI NOR/EEPROM
 *
 * @param baudRate Config baudrate for SPI.
 */
status_t SPI_EepromInit(uint32_t baudRate)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    return BOOTLOADER_API_TREE_POINTER->lpspiFlashDriver->spi_eeprom_init(baudRate);
}

/*!
 * @brief Read data via SPI NOR/EEPROM
 */
status_t SPI_EepromRead(uint8_t *dest, uint32_t length, uint32_t address, bool requestFastRead)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != dest);

    return BOOTLOADER_API_TREE_POINTER->lpspiFlashDriver->spi_eeprom_read(dest, length, address, requestFastRead);
}

/*!
 * @brief Write data via SPI NOR/EEPROM
 */
status_t SPI_EepromWrite(uint8_t *data, uint32_t length, uint32_t address)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != data);

    return BOOTLOADER_API_TREE_POINTER->lpspiFlashDriver->spi_eeprom_write(data, length, address);
}

/*!
 * @brief Erase data via SPI NOR/EEPROM
 */
status_t SPI_EepromErase(uint32_t address, eraseOptions_t option)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    return BOOTLOADER_API_TREE_POINTER->lpspiFlashDriver->spi_eeprom_erase(address, option);
}

/*! @brief De-initialize LPSPI
 */
void SPI_EepromFinalize(void)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    BOOTLOADER_API_TREE_POINTER->lpspiFlashDriver->spi_eeprom_finalize();
}

/********************************************************************************
 * Bootloader API
 *******************************************************************************/
/*!
 * @brief Enter the ROM bootloader from the application.
 *
 * Forwards to the ROM runBootloader entry. The ROM stores the argument
 * into a reset-safe register and resets the device, so this call does
 * not return on success.
 */
void ROM_RunBootloader(uint32_t *arg)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != arg);

    BOOTLOADER_API_TREE_POINTER->runBootloader(arg);
}

/*!
 * @brief This API is used to initialize bootloader and nboot context necessary to process SB4 file format.
 */
status_t KB_Init(kb_session_ref_t **session_out, const kb_options_t *options)

{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != session_out);
    assert(NULL != options);
    return BOOTLOADER_API_TREE_POINTER->kbApi->kb_init(session_out, options);
}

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
status_t KB_Execute(kb_session_ref_t *session, const uint8_t *data, uint32_t dataLength)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != session);
    assert(NULL != data);

    return BOOTLOADER_API_TREE_POINTER->kbApi->kb_execute(session, data, dataLength);
}

/*!
 * @brief This API is used to release nboot context and finalize SB4 file processing.
 *
 * @param session Pointer to a session to be passed into subsequent API calls.
 *
 * @retval #kStatus_Success API was executed successfully.
 * @retval #kStatus_Fail API execution failed.
 */
status_t KB_Deinit(kb_session_ref_t *session)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != session);
    return BOOTLOADER_API_TREE_POINTER->kbApi->kb_deinit(session);
}

/********************************************************************************
 * Interface for image authentication API
 *******************************************************************************/
/*!
 * @brief This API is used for initializing the nboot context data structure.
 * It must be called before calling other nboot APIs which performs authentication and SB4 processing.
 */
nboot_status_protected_t NBOOT_ContextInit(nboot_context_t *context)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_context_init(context);
}

/*!
 * @brief This API is used to release context used by all nboot functions.
 */
nboot_status_protected_t NBOOT_ContextDeinit(nboot_context_t *context)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_context_deinit(context);
}

/*!
 * @brief This API is used to verify nboot SB4 manifest. It loads keys into the key store so that they
 * can be used for subsequent operations such as nboot_sb4_load_block. NBOOT context must be
 * initialized by the API nboot_context_init before calling this API.
 */
nboot_status_protected_t NBOOT_SB4LoaderManifest(nboot_context_t *context,
                                                 uint32_t *manifest,
                                                 nboot_sb4_load_manifest_parms_t *parms)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);
    assert(NULL != manifest);
    assert(NULL != parms);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_sb4_load_manifest(context, manifest, parms);
}

/*!
 * @brief This API is used to verify and decrypt NBOOT SB4 block. Decryption is performed in-place.
 * NBOOT context must be initialized by the API nboot_context_init before calling this API.
 */
nboot_status_protected_t NBOOT_SB4LoaderBlock(nboot_context_t *context, uint32_t *block)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);
    assert(NULL != block);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_sb4_load_block(context, block);
}

/*!
 * @brief This API is used to check whether the downloaded SB4 file is correct, complete and valid.
 */
nboot_status_protected_t NBOOT_SB4CheckAuthenticityAndCompleteness(nboot_context_t *context,
                                                                         const uint32_t *address,
                                                                         nboot_sb4_load_manifest_parms_t *parms)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);
    assert(NULL != address);
    assert(NULL != parms);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_sb4_check_authenticity_and_completeness(
        context, address, parms);
}

/*!
 * @brief This API is used to authenticate signed image with asymmetric cryptography.
 */
nboot_status_protected_t NBOOT_ImgAuthenticate(nboot_context_t *context,
                                                     uint8_t imageStartAddress[],
                                                     nboot_bool_t *isSignatureVerified,
                                                     nboot_img_auth_parms_t *parms)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);
    assert(NULL != imageStartAddress);
    assert(NULL != isSignatureVerified);
    assert(NULL != parms);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_img_authenticate(context, imageStartAddress,
                                                                                         isSignatureVerified, parms);
}

/*!
 * @brief This API is used to configure DMA channel and enable using DMA to run hash
 * calculation in background which decreases image authentication time. The DMA peripheral
 * must be configured, nboot will configure the channel descriptor only.
 */
nboot_status_protected_t NBOOT_BackgroundHashEnable(nboot_context_t *context, uint32_t hashDmaChannel)
{
    assert(NULL != BOOTLOADER_API_TREE_POINTER);
    assert(NULL != context);

    return BOOTLOADER_API_TREE_POINTER->nbootAuthenticate->nboot_background_hash_enable(context, hashDmaChannel);
}
