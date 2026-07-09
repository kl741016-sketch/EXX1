// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
* @file CirBuf.h
*
* Header file for Circular buffer management.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "ErrorCodes.h"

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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Circular buffer structure
typedef struct
{
    uint8_t* pBegin;         ///< buffer begin
    uint8_t* pEnd;           ///< buffer end
    uint32_t numEntries;     ///< number of entries
    uint32_t entrySize;      ///< size per entry
    uint8_t* pRead;          ///< read pointer
    uint8_t* pWrite;         ///< write pointer
    uint32_t readCount;      ///< read count
    uint32_t writeCount;     ///< write count
} CirBuf_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void CbInit(CirBuf_t* pCb, void* pBuffer, uint32_t numEntries, uint32_t entrySize);
void CbReset(CirBuf_t* pCb);

Error_t CbWrite(CirBuf_t* pCb, const void* pData);
Error_t CbRead (CirBuf_t* pCb, void* pData, bool remove);

Error_t CbWriteU64(CirBuf_t* pCb, const void* pData);
Error_t CbReadU64 (CirBuf_t* pCb, void* pData, bool remove);

Error_t CbWriteU32(CirBuf_t* pCb, uint32_t data);
Error_t CbReadU32 (CirBuf_t* pCb, void* pData, bool remove);

Error_t CbWriteU16(CirBuf_t* pCb, uint16_t data);
Error_t CbReadU16 (CirBuf_t* pCb, void* pData, bool remove);

Error_t CbIncReadPointer(CirBuf_t* pCb);
Error_t CbIncWritePointer(CirBuf_t* pCb);

void* CbGetPointer(const CirBuf_t* pCb, int32_t offset, uint8_t* pBase);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
/// USE MACRO instead of inline because ARM compiler doesn't generate real-inline function.
#if TRUE
#define CbGetCount(pCb)                     ((pCb)->writeCount - (pCb)->readCount)
#define CbIsEmpty(pCb)                      ((pCb)->writeCount == (pCb)->readCount)
#define CbIsFull(pCb)                       (((pCb)->writeCount - (pCb)->readCount)==(pCb)->numEntries)

#define CbGetCurrentWritePointer(pCb)       ((pCb)->pWrite)
#define CbGetCurrentReadPointer(pCb)        ((pCb)->pRead)
#define CbGetWritePointer(pCb, offset)      (CbGetPointer((pCb), (offset), (pCb)->pWrite))
#define CbGetReadPointer(pCb, offset)       (CbGetPointer((pCb), (offset), (pCb)->pRead))
#else
//-----------------------------------------------------------------------------
/**
    return number of data element count in circular buffer

    param[in]   pCb         circular buffer pointer

    @return  data entry count in circular buffer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t CbGetCount(CirBuf_t* pCb)
{
    return (pCb->writeCount - pCb->readCount);
}

//-----------------------------------------------------------------------------
/**
    return TRUE if circular buffer is empty

    param[in]   pCb         circular buffer pointer

    @return  TRUE buffer empty, else not
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool CbIsEmpty(CirBuf_t* pCb)
{
    return (pCb->writeCount == pCb->readCount);
}

//-----------------------------------------------------------------------------
/**
    return TRUE if circular buffer is full

    param[in]   pCb         circular buffer pointer

    @return  TRUE buffer full, else not
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static bool CbIsFull(CirBuf_t* pCb)
{
    return (pCb->writeCount - pCb->readCount)==pCb->numEntries;
}

//-----------------------------------------------------------------------------
/**
    Get write pointer.

    @param[in]   pCb        circular buffer pointer
    @param[in]   offset     offset

    @return write pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void* CbGetWritePointer(CirBuf_t* pCb, int32_t offset)
{
    return (CbGetPointer(pCb, offset, pCb->pWrite));
}

//-----------------------------------------------------------------------------
/**
    Get read pointer.

    @param[in]   pCb        circular buffer pointer
    @param[in]   offset     offset

    @return always cEcNoError
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static void* CbGetReadPointer(CirBuf_t* pCb, int32_t offset)
{
    return (CbGetPointer(pCb, offset, pCb->pRead));
}
#endif
