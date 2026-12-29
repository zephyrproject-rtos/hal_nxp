/*
 * Copyright 2025-2026 NXP
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef __FWK_DEBUG_STRUCT_H__
#define __FWK_DEBUG_STRUCT_H__

/* -------------------------------------------------------------------------- */
/*                                  Includes                                  */
/* -------------------------------------------------------------------------- */
#include <stdint.h>
#include <string.h>
#include <stdbool.h>

#if defined(WIN32)
#define STRNCPY(dest, src, n) strncpy_s((dest), sizeof(dest), (src), (n))
#else  /*defined(WIN32)*/
#define STRNCPY(dest, src, n) strncpy((dest), (src), (n))
#endif /*defined(WIN32)*/

/* -------------------------------------------------------------------------- */
/*                                Public macros                               */
/* -------------------------------------------------------------------------- */
#define NBUDBG_VERSION 2U
/* Logging not yet supported. Setting the size to 0 */
#define NBUDBG_LOGGING_SIZE   0U
#define NBUDBG_LOGGING_OFFSET 0xFFFFFFFFU

#define NBUDBG_COMMON_STRUCT_SIZE    sizeof(nbu_dbg_info_t)
#define NBUDBG_BLE_STRUCT_SIZE       0x100U
#define NBUDBG_15_4_STRUCT_SIZE      0x0U
#define NBUDBG_SET_REG(reg, val)     ((debug_struct)->nbu_dbg_info.u.reg_info.reg = (val))
#define NBUDBG_SET_EXCEPTION_ID(val) ((debug_struct)->nbu_dbg_info.exception_id = (val))
#define NBUDBG_SET_XFAR(reg, val)    ((debug_struct)->nbu_dbg_info.u.reg_info.xfar.reg = (val))
#define NBUDBG_SET_SHA(val)          ((debug_struct)->nbu_dbg_info.nbu_sha1 = (val))
#define NBUDBG_BLE_STRUCT            debug_struct->dbg_ble
#define NBUDBG_15_4_STRUCT           debug_struct->dbg_15_4
#define NBUDBG_MAX_NB_WARNINGS       7U

/* Magic pattern to identify handler mode faults */
#define NBUDBG_EXCEPTION_ID_FOR_ASSERT_MAGIC 0x00A55E27U
/* Size of the assert file name container */
#define NBUDBG_ASSERT_FILE_NAME_SIZE 74U
/* Check whether NBU asserted or not */
#define NBUDBG_IS_NBU_ASSERT() ((debug_struct)->nbu_dbg_info.exception_id == NBUDBG_EXCEPTION_ID_FOR_ASSERT_MAGIC)
/* Whether a fault/assert record has already been claimed this boot.
 * exception_id is 0 after startup (.debugbuf is zero-initialized) and becomes
 * non-zero once the FIRST fault (IPSR id) or assert (assert magic) is recorded.
 * Used to keep first-record-wins regardless of fault/assert nesting order. */
#define NBUDBG_RECORD_CLAIMED() ((debug_struct)->nbu_dbg_info.exception_id != 0U)
/* Magic pattern to identify handler mode faults */
#define NBUDBG_HANDLER_MODE_MAGIC 0xCAFE0000U
/* Mask to extract magic pattern from handler_irq */
#define NBUDBG_MODE_MAGIC_MASK 0xFFFF0000U
/* Mask to extract actual IRQ number (will not exceed 16 bits)*/
#define NBUDBG_IRQ_NUMBER_MASK 0x0000FFFFU
/* Helper macro to set IRQ number when in handler mode */
#define NBUDBG_SET_HANDLER_MODE_IRQ(irq_nbr) \
    ((debug_struct)->nbu_dbg_info.execution_context.u.handler_irq = ((irq_nbr) | NBUDBG_HANDLER_MODE_MAGIC))
/* Helper macro to extract actual IRQ number when in handler mode */
#define NBUDBG_GET_IRQ_NUMBER(handler_irq) ((handler_irq)&NBUDBG_IRQ_NUMBER_MASK)
/* Execution context detection macro */
#define NBUDBG_IS_HANDLER_MODE(handler_irq) (((handler_irq)&NBUDBG_MODE_MAGIC_MASK) == NBUDBG_HANDLER_MODE_MAGIC)

/* -------------------------------------------------------------------------- */
/*                            Public type definitions                         */
/* -------------------------------------------------------------------------- */

typedef struct
{
    uint32_t cfsr;
    union
    {
        uint32_t mmfar;
        uint32_t bfar;
    } xfar;
    uint32_t pc;
    uint32_t lr;
    uint32_t sp;
    uint32_t psr;
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    uint32_t r6;
    uint32_t r7;
    uint32_t r8;
    uint32_t r9;
    uint32_t r10;
    uint32_t r11;
    uint32_t r12;
} reg_info_t;

typedef struct
{
    uint16_t line;
    char     file_name[NBUDBG_ASSERT_FILE_NAME_SIZE]; /* Fiel name (null-terminated) */
} assert_info_t;

typedef struct
{
    union
    {
        /* Encoded execution context:
         * - Handler mode: Upper bits contain magic number + IRQ number in lower bits
         * - Thread mode : Thread info in separate fields (no magic pattern)
         */
        /* Fault from handler mode */
        uint32_t handler_irq; /* IRQ number with handler mode magic in upper 16 bits */
        /* Fault from thread mode */
        struct
        {
            uint32_t thread_addr;     /* Thread address */
            char     thread_name[8U]; /* Thread name (null-terminated) */
        } thread_info;
    } u;                              /* Add a member name for MISRA compliance */
} execution_context_t;

typedef struct
{
    uint32_t exception_id;
    uint32_t nbu_sha1;
    union
    {
        /* reg_info are used by the fault handler to capture fault context*/
        reg_info_t reg_info;
        /* assert_info is used in case of assert to capture useful context (line, file) */
        assert_info_t assert_info;
    } u;
    execution_context_t execution_context;
    uint8_t             warnings[NBUDBG_MAX_NB_WARNINGS]; /* Circular buffer to track warning IDs */
    uint8_t             warning_index;
} nbu_dbg_info_t;

typedef struct
{
    uint16_t       version;
    uint16_t       logging_buf_size;
    uint32_t       logging_buf_offset; /* Offset of the shared RAM */
    nbu_dbg_info_t nbu_dbg_info;
    uint8_t        dbg_ble[NBUDBG_BLE_STRUCT_SIZE];
#if 0
    /* 15.4 nbu debug not supported yet */
    uint8_t        dbg_15_4[NBUDBG_15_4_STRUCT_SIZE];
#endif
} nbu_debug_struct_t;

extern nbu_debug_struct_t *debug_struct;

/**
 * \brief Set thread context information in debug structure
 *
 * \param[in] thread_entry_addr Thread entry function address
 * \param[in] thread_name_ptr Pointer to thread name string (can be NULL)
 */
static inline void NBUDBG_SetThreadContext(uint32_t thread_entry_addr, const char *thread_name_ptr)
{
    /* Set thread function address */
    debug_struct->nbu_dbg_info.execution_context.u.thread_info.thread_addr = thread_entry_addr;

    /* Set thread name - copy first 7 bytes and ensure null termination */
    if (thread_name_ptr != NULL)
    {
        /* Copy up to 7 characters and ensure null termination */
        (void)STRNCPY(debug_struct->nbu_dbg_info.execution_context.u.thread_info.thread_name, thread_name_ptr, 7);
    }
    else
    {
        /* No thread name available, set default */
        (void)STRNCPY(debug_struct->nbu_dbg_info.execution_context.u.thread_info.thread_name, "UNKNOWN", 7);
    }
    debug_struct->nbu_dbg_info.execution_context.u.thread_info.thread_name[7] = '\0';
}

static inline void NBUDBG_SetAssertContext(const char *failedExpr, const char *file, int line)
{
    uint32_t file_len;
    uint32_t start_pos;
    int      status = 0;

    (void)failedExpr;

    do
    {
        /* Check for null pointer */
        if (file == NULL)
        {
            status = -1;
            break;
        }

        file_len = (uint32_t)strlen(file);
        if (file_len == 0U)
        {
            status = -1;
            break;
        }

        start_pos = file_len - 1U;
        /* Find the start of the filename by going backwards */
        while ((start_pos > 0U) && (file[start_pos] != '/') && (file[start_pos] != '\\'))
        {
            start_pos--;
        }

        /* Move past the separator if we found one */
        if ((file[start_pos] == '/') || (file[start_pos] == '\\'))
        {
            start_pos++;
        }

        /* Copy from start_pos to end of file */
        (void)STRNCPY(debug_struct->nbu_dbg_info.u.assert_info.file_name, &file[start_pos],
                      NBUDBG_ASSERT_FILE_NAME_SIZE - 1U);
        debug_struct->nbu_dbg_info.u.assert_info.file_name[NBUDBG_ASSERT_FILE_NAME_SIZE - 1U] =
            '\0'; // Ensure null-termination
        /* Validate line number before casting */
        if ((line < 0) || (line > (int)UINT16_MAX))
        {
            /* Invalid line number - set to 0 */
            debug_struct->nbu_dbg_info.u.assert_info.line = 0U;
        }
        else
        {
            debug_struct->nbu_dbg_info.u.assert_info.line = (uint16_t)line;
        }
    } while (false);

    if (status != 0)
    {
        debug_struct->nbu_dbg_info.u.assert_info.file_name[0U] = '\0';
        debug_struct->nbu_dbg_info.u.assert_info.line          = 0U;
    }

    NBUDBG_SET_EXCEPTION_ID(NBUDBG_EXCEPTION_ID_FOR_ASSERT_MAGIC);
}

#endif /*  __FWK_DEBUG_STRUCT_H__ */