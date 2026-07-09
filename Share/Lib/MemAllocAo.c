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
* @file MemAllocAo.c
*
* Alloc only memory allocation codes.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "SysTypes.h"
#include "Mathematics.h"
#include "Debug.h"
#include "LinkList.h"
#include "MemAlloc.h"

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

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
AllocatorAo_t itcmAllocatorAo;                            ///< ITCM alloc only allocator
AllocatorAo_t dtcmAllocatorAo;                            ///< DTCM alloc only allocator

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
//-----------------------------------------------------------------------------
/**
    Intialize alloc only allocator sturcture

    param[in]   pAllocator      Alloc only allocator structure pointer
    param[in]   pFreeBufBase    free buffer base pointer
    param[in]   pFreeBufEnd1    free buffer end pointer + 1
**/
//-----------------------------------------------------------------------------
void InitAllocatorAo(AllocatorAo_t* pAllocator, void* pFreeBufBase, void* pFreeBufEnd1)
{
    pAllocator->count        = 0;
    pAllocator->pFreeBufBase = (uint8_t *)pFreeBufBase;
    pAllocator->pFreeBufEnd1 = (uint8_t *)pFreeBufEnd1;
    pAllocator->pFreeBuf     = (uint8_t *)pFreeBufBase;
    // Debug_Log(cLogShareMemAlloc, cLogInfo, ("[AllocVs] Init = 0x%X..0x%X, size = 0x%X\n",    \
    //                                             pFreeBufBase, pFreeBufEnd1, pFreeBufEnd1-pFreeBufBase));

}

//-----------------------------------------------------------------------------
/**
    Allocate Memory block, Good for one time memory allocation for array or table.

    param[in]   pAllocator  Alloc only allocator structure pointer
    param[in]   size        byte size of memory to allocate
    param[in]   align       address align

    @return  memory pointer (NULL if out of memory)
**/
//-----------------------------------------------------------------------------
void* AllocAo(AllocatorAo_t* pAllocator, uint32_t size, uint32_t align)
{
    uint8_t* pBuffer;

    /// make alignment
    pBuffer = (uint8_t*)RoundUpToNextMultipleBoundary((uint32_t)pAllocator->pFreeBuf, align);
    if (pBuffer + size >= pAllocator->pFreeBufEnd1)
    {
        /// not enough memory
        return NULL;
    }

    /// move to next free pointer
    pAllocator->pFreeBuf = pBuffer + size;
    pAllocator->count++;

    return pBuffer;
}

//-----------------------------------------------------------------------------
/**
    Dump Allocator information.\n

    param[in]   pAllocator      Alloc only allocator structure pointer

**/
//-----------------------------------------------------------------------------
void DumpAllocatorAo(const AllocatorAo_t* pAllocator)
{
    Debug_Log(cLogShareMemAlloc, cLogInfo, ("ADDR:%X..%X USED:%8u FREE:%8u ALLOC:%u\n",
             pAllocator->pFreeBufBase, pAllocator->pFreeBufEnd1-1,
             pAllocator->pFreeBuf - pAllocator->pFreeBufBase,
             pAllocator->pFreeBufEnd1 - pAllocator->pFreeBuf,
             pAllocator->count));
}
