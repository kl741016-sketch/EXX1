// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file MrvlGen.c
*
* The Marvell generic library APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "MemoryMapAXI.h"
MODULE_SECTION_IDS

#include "ErrorCodes.h"
#include "MrvlGen.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define MEM_CPY_OP_THRES    (0x20)
#define MEM_CPY_OP_SIZE     (sizeof(uint32_t))

#define BYTE_COPY_FWD(dstbp, srcbp, nbytes)     \
do                                              \
{                                               \
    uint32_t __nbytes = (nbytes);               \
    while (__nbytes > 0)                        \
    {                                           \
        uint8_t __x = ((uint8_t*)(srcbp))[0];     \
        (srcbp) += 1;                             \
        __nbytes -= 1;                          \
        ((uint8_t *) (dstbp))[0] = __x;           \
        (dstbp) += 1;                             \
    }                                           \
} while(0)

#define DWORD4_COPY_FWD(dstp, srcp, len)                        \
do                                                              \
{                                                               \
    __asm volatile(                                             \
        "LDMIA   %[srcp]!, {r3-r10}     \n"                     \
        "STMIA   %[dstp]!, {r3-r10}     \n"                     \
        "SUBS    %[len], 0x20           \n"                     \
                                                                \
        : [srcp]"=&r"(srcp), [dstp]"=&r"(dstp), [len]"=&r"(len) \
        :                                                       \
        : "r3", "r4", "r5", "r6", "r7", "r8", "r9", "r10"       \
    );                                                          \
} while(0)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static Error_t WaitEvent(bool (*pFuncBool)(uint32_t, uint32_t, uint32_t), uint32_t param1, uint32_t param2, uint32_t param3, uint32_t timeOutUsec);
static bool TestValueU32(uint32_t address, uint32_t testValue, uint32_t bitMask);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
const uint32_t CPU_DTCM_AXI_MASK[10] =
{
    DTCM_C0C0_AXI_MASK,
    DTCM_C0C1_AXI_MASK,
    DTCM_C0C2_AXI_MASK,
    DTCM_C0C3_AXI_MASK,
    DTCM_C1C0_AXI_MASK,
    DTCM_C1C1_AXI_MASK,
    DTCM_C1C2_AXI_MASK,
    DTCM_C1C3_AXI_MASK,
    DTCM_M7C0_AXI_MASK,
    DTCM_M7C1_AXI_MASK
};
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Copies data between memories.

    @param[out] pDst    Destination data buffer pointer
    @param[in]  pSrc    Source data buffer pointer
    @param[in]  len     Length of buffer to copy

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy(void const *pDst, const void* pSrc, uint32_t len)
{
    uint32_t dstp = (uint32_t)pDst;
    uint32_t srcp = (uint32_t)pSrc;

    /// If there is not too few bytes to copy, use DWORD copy.
    if (len >= MEM_CPY_OP_THRES)
    {
        if (((-dstp) % MEM_CPY_OP_SIZE) == ((-srcp) % MEM_CPY_OP_SIZE))
        {
            /// Copy just a few bytes to make DSTP MEM_CPY_OP_SIZE bytes aligned.
            len -= (-dstp) % MEM_CPY_OP_SIZE;
            BYTE_COPY_FWD(dstp, srcp, (-dstp) % MEM_CPY_OP_SIZE);

            while (len >= MEM_CPY_OP_THRES)
            {
                /// Copy from SRCP to DSTP taking advantage of the known alignment
                DWORD4_COPY_FWD(dstp, srcp, len);
            }
        }
    }

    /// There are just a few bytes to copy. Use byte memory operations.
    BYTE_COPY_FWD(dstp, srcp, len);
}

//-----------------------------------------------------------------------------
/**
    @brief Copies bytes between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  size        byte size of buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU8(uint8_t* pDest, const uint8_t* pSrc, uint32_t byteSize)
{
    while (byteSize-- > 0)
    {
        *pDest++ = *pSrc++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Copies words between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  wordCnt     size of the data to be copied, Word(2 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU16(uint16_t* pDest, const uint16_t* pSrc, uint32_t wordCnt)
{
    while (wordCnt-- > 0)
    {
        *pDest++ = *pSrc++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Copies dwords between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  dwCnt       size of the data to be copied, DW(4 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
ITCM_CODE
void Mrvl_MemCopyU32(uint32_t* pDest, const uint32_t* pSrc, uint32_t dwCnt)
{
    while (dwCnt-- > 0)
    {
        *pDest++ = *pSrc++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Copies ddwords between memories.

    @param[out] pDest        destination buffer pointer
    @param[in]  pSrc         source buffer pointer
    @param[in]  ddwordCnt    size of the data to be copied, DDW(8 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU64(uint64_t* pDest, const uint64_t* pSrc, uint32_t ddwCnt)
{
    while (ddwCnt-- > 0)
    {
        *pDest++ = *pSrc++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 3 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy3U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4}           \n"

    "LDMIA   r1!, {r2-r4}   \n"
    "STMIA   r0!, {r2-r4}   \n"

    "POP     {r4}           \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 4 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy4U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r5}        \n"

    "LDMIA   r1!, {r2-r5}   \n"
    "STMIA   r0!, {r2-r5}   \n"

    "POP     {r4-r5}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 5 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy5U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r6}        \n"

    "LDMIA   r1!, {r2-r6}   \n"
    "STMIA   r0!, {r2-r6}   \n"

    "POP     {r4-r6}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 6 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy6U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r7}        \n"

    "LDMIA   r1!, {r2-r7}   \n"
    "STMIA   r0!, {r2-r7}   \n"

    "POP     {r4-r7}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 7 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy7U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r8}        \n"

    "LDMIA   r1!, {r2-r8}   \n"
    "STMIA   r0!, {r2-r8}   \n"

    "POP     {r4-r8}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 8 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy8U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r9}        \n"

    "LDMIA   r1!, {r2-r9}   \n"
    "STMIA   r0!, {r2-r9}   \n"

    "POP     {r4-r9}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 9 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy9U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r10}       \n"

    "LDMIA   r1!, {r2-r10}  \n"
    "STMIA   r0!, {r2-r10}  \n"

    "POP     {r4-r10}       \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 10 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy10U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r11}       \n"

    "LDMIA   r1!, {r2-r11}  \n"
    "STMIA   r0!, {r2-r11}  \n"

    "POP     {r4-r11}       \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 11 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy11U32(uint32_t* pDest, uint32_t* pSrc)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "PUSH    {r4-r12}        \n"

    "LDMIA   r1!, {r2-r12}   \n"
    "STMIA   r0!, {r2-r12}   \n"

    "POP     {r4-r12}        \n"

    "BX      LR             \n"
    );
}

//-----------------------------------------------------------------------------
/**
    @brief Compare dwords between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  dwCnt       size of the data to be Compare, DW(4 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
ITCM_CODE
uint32_t Mrvl_MemCmpU32(uint32_t* pDest, const uint32_t* pSrc, uint32_t dwCnt)
{
    while (dwCnt-- > 0)
    {
        if(*pDest++ != *pSrc++)
        {
            return (uint32_t)pDest;
        }
    }
    return 0;
}

ITCM_CODE
uint32_t Mrvl_MemCmpU16(uint16_t* pDest, const uint16_t* pSrc, uint32_t wCnt)
{
    while (wCnt-- > 0)
    {
        if(*pDest++ != *pSrc++)
        {
            return (uint32_t)pDest;
        }
    }
    return 0;
}

ITCM_CODE
uint32_t Mrvl_MemCmpU8(uint8_t* pDest, const uint8_t* pSrc, uint32_t bCnt)
{
    while (bCnt-- > 0)
    {
        if(*pDest++ != *pSrc++)
        {
            return (uint32_t)pDest;
        }
    }
    return 0;
}
//-----------------------------------------------------------------------------
/**
    @brief  Calculate a 8bits checksum.

    @param[in]  *pData     Pointer of data buffer
    @param[in]  len        Length of data buffer

    @return     uint8_t   Checksum
**/
//-----------------------------------------------------------------------------
uint8_t Mrvl_CalcChecksum8(const uint8_t* pData, uint32_t len)
{
    uint32_t i;
    uint8_t checksum = 0;

    if(pData == NULL)
    {
        return 0;
    }

    for(i = 0; i < len; i++)
    {
        checksum += *pData++;
    }

    return checksum;
}

//-----------------------------------------------------------------------------
/**
    @brief Compares register with bit mask and wait for desired value set.

    @param[in]  address         register address
    @param[in]  testValue       test value
    @param[in]  bitMask         bit mask value
    @param[in]  timeOutUsec     timeout in Usec unit and the minmum value is 10us (no timeout if '0')

    @return     Error_t         cEcNoError for no error, else timed out
**/
//-----------------------------------------------------------------------------
Error_t Mrvl_WaitValueU32(uint32_t address, uint32_t testValue, uint32_t bitMask, uint32_t timeOutUsec)
{
    return WaitEvent(TestValueU32, address, testValue, bitMask, timeOutUsec);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Check whether the event is done by a true-return and wait for desired status.

    @param[in]  pFuncBool       pointer to function which returns true or false
    @param[in]  param1          parameter 1 for the given function
    @param[in]  param2          parameter 2 for the given function
    @param[in]  param3          parameter 3 for the given function
    @param[in]  timeOutUsec     timeout in Usec unit (no timeout if '0')

    @return     Error_t         cEcNoError for no error, else timed out
**/
//-----------------------------------------------------------------------------
static Error_t WaitEvent(bool (*pFuncBool)(uint32_t, uint32_t, uint32_t), uint32_t param1, uint32_t param2, uint32_t param3, uint32_t timeOutUsec)
{
    uint32_t elapsedTime = timeOutUsec / 10;    /// 10us

    /// Test first and return if true.
    if (pFuncBool(param1, param2, param3))
    {
        return cEcNoError;
    }

    /// Wait until timeout.
    while (!pFuncBool(param1, param2, param3))
    {
        if (timeOutUsec != 0)
        {
            HalCpu_DelayUsec(10);
            if (elapsedTime-- <= 0)
            {
                return cEcError;
            }
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Compares 32-bits register with bit mask.

    @param[in] address      register address
    @param[in] testValue    test value
    @param[in] bitMask      bit mask value

    @return    bool         return true or false
**/
//-----------------------------------------------------------------------------
static bool TestValueU32(uint32_t address, uint32_t testValue, uint32_t bitMask)
{
    return ((REG_U32(address) & bitMask) == testValue);
}
