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
* @file MrvlGen.h
*
* The Marvell generic library APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "ArmIntrinsics.h"
#include "HalTimer.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    Waits until the given expression is TRUE or until the timeout period has expired.

    @param[in]  expression    expression
    @param[in]  timeOutUsec   time out period in microseconds
    @param[in]  debugOutput   true if debug output needs to be done; false otherwise
    @param[out] pTimedOut     (bool*) true when the timeout period has expired.
                              This parameter is optional and may be NULL.
    @return     void
**/
//-----------------------------------------------------------------------------
#define Mrvl_WaitUntil(expression, timeOutUsec, pTimedOut)        do\
{                                                                   \
    TimerTick_t tick = HalTimer_ReadGlobalTimerTick();              \
                                                                    \
    if ((pTimedOut) != NULL)                                        \
    {                                                               \
        *((bool*)(pTimedOut)) = false;                              \
    }                                                               \
                                                                    \
    while (!(expression))                                           \
    {                                                               \
        if (HalTimer_GetElapsedTimeUsec(tick) > (timeOutUsec))      \
        {                                                           \
            if ((pTimedOut) != NULL)                                \
            {                                                       \
                *((bool*)(pTimedOut)) = true;                       \
            }                                                       \
            break;                                                  \
        }                                                           \
    }                                                               \
}while(0)


//-----------------------------------------------------------------------------
/**
    Waits until the given expression is TRUE or until the timeout period has expired.

    @param[in]  expression    expression
    @param[in]  timeOutUsec   time out period in microseconds
    @param[in]  debugOutput   true if debug output needs to be done; false otherwise
    @param[out] pTimedOut     (bool*) true when the timeout period has expired.
                              This parameter is optional and may be NULL.
    @return     void
**/
//-----------------------------------------------------------------------------
#define Mrvl_WaitUntilPerf(expression, timeOutNsec, pTimedOut)        do\
{                                                                       \
    uint32_t tick = HalCpu_ReadPerformanceCounter();                    \
                                                                        \
    if ((pTimedOut) != NULL)                                            \
    {                                                                   \
        *((bool*)(pTimedOut)) = false;                                  \
    }                                                                   \
                                                                        \
    while (!(expression))                                               \
    {                                                                   \
        if ((HalCpu_ReadPerformanceCounter() - tick) > (timeOutNsec))   \
        {                                                               \
            if ((pTimedOut) != NULL)                                    \
            {                                                           \
                *((bool*)(pTimedOut)) = true;                           \
            }                                                           \
            break;                                                      \
        }                                                               \
    }                                                                   \
}while(0)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Copies data between memories.

    @param[out] pDst        Destination data buffer pointer
    @param[in]  pSrc        Source data buffer pointer
    @param[in]  len         length of buffer to copy

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy(void const * pDst, const void* pSrc, uint32_t len);

//-----------------------------------------------------------------------------
/**
    @brief Copies bytes between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  size        byte size of buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU8(uint8_t *pDest, const uint8_t *pSrc, uint32_t byteSize);

//-----------------------------------------------------------------------------
/**
    @brief Copies words between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  wordCnt     size of the data to be copied, Word(2 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU16(uint16_t* pDest, const uint16_t* pSrc, uint32_t wordCnt);

//-----------------------------------------------------------------------------
/**
    @brief Copies dwords between memories.

    @param[out] pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  dwCnt       size of the data to be copied, DW(4 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU32(uint32_t* pDest, const uint32_t* pSrc, uint32_t dwCnt);

//-----------------------------------------------------------------------------
/**
    @brief Copies ddwords between memories.

    @param[out] pDest        destination buffer pointer
    @param[in]  pSrc         source buffer pointer
    @param[in]  ddwordCnt    size of the data to be copied, DDW(8 bytes) unit

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopyU64(uint64_t* pDest, const uint64_t* pSrc, uint32_t ddwCnt);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 3 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy3U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 4 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy4U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 5 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy5U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 6 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy6U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 7 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy7U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 8 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy8U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 9 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy9U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 10 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy10U32(uint32_t *pDest, uint32_t *pSrc);

//-----------------------------------------------------------------------------
/**
    @brief Fast copy alinged 11 uint32_t data.
           Both source and target memory should support burst mode unless will fail.

    @param[out] pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer

    @return     void
**/
//-----------------------------------------------------------------------------
void Mrvl_MemCopy11U32(uint32_t *pDest, uint32_t *pSrc);


uint32_t Mrvl_MemCmpU32(uint32_t* pDest, const uint32_t* pSrc, uint32_t dwCnt);
uint32_t Mrvl_MemCmpU16(uint16_t* pDest, const uint16_t* pSrc, uint32_t wCnt);
uint32_t Mrvl_MemCmpU8(uint8_t* pDest, const uint8_t* pSrc, uint32_t bCnt);

//-----------------------------------------------------------------------------
/**
    @brief  Calculate a 8bits checksum.

    @param[in]  *pData     Pointer of data buffer
    @param[in]  len        Length of data buffer

    @return     uint8_t   Checksum
**/
//-----------------------------------------------------------------------------
uint8_t Mrvl_CalcChecksum8(const uint8_t* pData, uint32_t len);

//-----------------------------------------------------------------------------
/**
    @brief Compares register with bit mask and wait for desired value set.

    @param[in]  address         register address
    @param[in]  testValue       test value
    @param[in]  bitMask         bit mask value
    @param[in]  timeOutUsec     timeout in Usec unit and the minmum value is 10us (no timeout if 0)

    @return     Error_t         cEcNoError for no error, else timed out
**/
//-----------------------------------------------------------------------------
Error_t Mrvl_WaitValueU32(uint32_t address, uint32_t testValue, uint32_t bitMask, uint32_t timeOutUsec);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Count the number of one bit in a unsigned interger.

    @param[in]  value       Input data

    @return     uint32_t    Number of one bit
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t Mrvl_CountOneBit(uint32_t value)
{
    value = value - ((value >> 1) & 0x55555555);
    value = (value & 0x33333333) + ((value >> 2) & 0x33333333);
    return (((value + (value >> 4)) & 0x0F0F0F0F) * 0x01010101) >> 24;
}

//-----------------------------------------------------------------------------
/**
    @brief  Count leading zeros in a unsigned interger.

    @param[in]  value       Input data

    @return     uint8_t     Number of leading zeros in a unsigned interger
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint8_t Mrvl_CountLeadingZeros(uint32_t value)
{
    return __clz(value);
}

//-----------------------------------------------------------------------------
/**
    @brief returns a 16 bit value with endianess swapped

    @param[in] value        Value

    @returns  swapped endianness
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint16_t Mrvl_SwapEndianness16Bit(uint16_t value)
{
    return ((uint16_t)((value) << 8) | ((value) >> 8));
}
#ifdef __cplusplus
}
#endif
