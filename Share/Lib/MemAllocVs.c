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
* @file MemAllocVs.c
*
* Variable size memory allocation codes.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildCommon.h"
#include "MemorySection.h"
#include "SysTypes.h"
#include "Mathematics.h"
#include "Debug.h"
#include "LinkList.h"
#include "MemIo.h"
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
#define TAG_FREE        0x00        ///< free buffer tag
#define TAG_ALLOCATED   0x88        ///< allocated buffer tag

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
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Initialize variable size memory allocator structure.\n

    @param[in]   pAllocator      Variable size memory allocator structure pointer
    @param[in]   numNode         maximum number of memory block
    @param[in]   pFreeBufBase    free buffer base pointer
    @param[in]   pFreeBufEnd1    free buffer end pointer + 1

    @return      void
**/
//-----------------------------------------------------------------------------
void InitAllocatorVs(AllocatorVs_t* pAllocator, uint32_t freeBufBaseAddr, uint32_t freeBufEndAddr)
{
    AllocNode_t* pNode;

    // Setup Dram Start and End
    pAllocator->addrStart       = freeBufBaseAddr;
    pAllocator->addrEnd         = freeBufEndAddr;

    // Setup Top
    pAllocator->addrTop         = pAllocator->addrStart;
    // pNode                       = (AllocNode_t *)pAllocator->addrStart;
    DlInit(&pAllocator->allocHeapList);
    // DlAddToHead(&pAllocator->allocHeapList, &pNode->dlink);
    // DlAddToTail(&pAllocator->allocHeapList, &pNode->dlink);

    // Setup Bottom
    pAllocator->addrBottom          = pAllocator->addrEnd - sizeof(AllocNode_t);
    // pNode                       = (AllocNode_t *)(pAllocator->addrEnd - sizeof(AllocNode_t));

    DlInit(&pAllocator->allocStackList);
    // DlAddToHead(&pAllocator->allocStackList, &pNode->dlink);
    // DlAddToTail(&pAllocator->allocStackList, &pNode->dlink);
    // Debug_Log(cLogShareMemAlloc, cLogInfo, ("[AllocVs] Init = 0x%X..0x%X, size = 0x%X\n",    \
    //                                             freeBufBaseAddr, freeBufEndAddr, freeBufEndAddr-freeBufBaseAddr));

    // D_PRINTF("Init VS : Start|%X End|%X\n", pAllocator->addrStart, pAllocator->addrEnd);
}

//-----------------------------------------------------------------------------
/**
    Allocate a memory block\n.

    param[in]   pAllocator      Variable size memory allocator structure pointer
    param[in]   size            byte size of memory to allocate
    param[in]   align           address align
    param[in]   debugInfo       debug information

    @return  memory pointer (NULL if out of memory)
**/
//-----------------------------------------------------------------------------
void* AllocVs(AllocatorVs_t* pAllocator, uint32_t size, uint32_t align, uint32_t caller, AllocMode_t mode, uint32_t dbgData)
{
    void*        pAllocBuffer = NULL;
    AllocNode_t* pFreeNode;

    // Align Alloc size
    size  = ALIGN_CEIL(size, 16);

    if (mode == cAllocTop)
    {
        if ((pAllocator->addrTop + sizeof(AllocNode_t) + size) > pAllocator->addrBottom) return NULL;

        pAllocBuffer            = (void*)(pAllocator->addrTop + sizeof(AllocNode_t));
        pAllocBuffer            = (void*)(ALIGN_CEIL((uint32_t)pAllocBuffer, align));

        // Setup Alloc Info
        pFreeNode               = (AllocNode_t*)pAllocator->addrTop;
        pFreeNode->pBufferEnd1  = (uint8_t*)((uint32_t)pAllocBuffer + size);

        pAllocator->addrTop     = (uint32_t)pFreeNode->pBufferEnd1;
        DlAddToTail(&(pAllocator->allocHeapList), &(pFreeNode->dlink));
        pAllocator->allocHeapList.tail = &pFreeNode->dlink;
        pAllocator->allocHeapCount++;
    }
    else
    {
        if ((pAllocator->addrBottom - sizeof(AllocNode_t) - size) < pAllocator->addrTop) return NULL;

        pAllocBuffer            = (void*)(pAllocator->addrBottom - sizeof(AllocNode_t) - size);
        pAllocBuffer            = (void*)(ALIGN_FLOOR((uint32_t)pAllocBuffer, align));

        // Setup Alloc Info
        pFreeNode               = (AllocNode_t*)(pAllocator->addrBottom - sizeof(AllocNode_t));
        pFreeNode->pBufferEnd1  = (uint8_t*)(pAllocBuffer);

        pAllocator->addrBottom  = (uint32_t)pFreeNode->pBufferEnd1;
        DlAddToTail(&(pAllocator->allocStackList), &(pFreeNode->dlink));
        pAllocator->allocStackList.tail = &pFreeNode->dlink;
        pAllocator->allocStackCount++;
    }

    pFreeNode->dbgData    = dbgData;
    pFreeNode->tag        = TAG_ALLOCATED;
    pFreeNode->caller     = caller;
    pFreeNode->CpuID      = ((_CLUSTER_ * 4) +  _CORE_);

    return pAllocBuffer;
}

//-----------------------------------------------------------------------------
/**
    Free a memory block which was previously allocated\n

    param[in]   pAllocator      Variable size memory allocator structure pointer
    param[in]   pBuffer         previously allocated memory block address

    @return  cEcNoError if success, else error
**/
//-----------------------------------------------------------------------------
void FreeVs(const AllocatorVs_t* pAllocator, void* pBuffer)
{
    AllocNode_t* pNode;

    pNode = (AllocNode_t *)((uint32_t)pBuffer - sizeof(AllocNode_t));

    // ASSERT(pNode->tag == TAG_ALLOCATED);

    pNode->tag = TAG_FREE;

    DlRemove(&pNode->dlink);
}

//-----------------------------------------------------------------------------
/**
    Dump variable size allocator information\n

    param[in]   pAllocator      Variable size memory allocator structure pointer

    @return  cEcNoError if success, else error
**/
//-----------------------------------------------------------------------------
void DumpAllocatorVs(const AllocatorVs_t* pAllocator)
{
    uint32_t freeSize = (pAllocator->addrBottom - pAllocator->addrTop);
    uint32_t usedSize = (pAllocator->addrEnd - pAllocator->addrStart) - freeSize;

    D_PRINTF("[DRAM]ADDR:%08X..%08X                             ALLOC: H|%d S|%d\n", pAllocator->addrStart, pAllocator->addrEnd, pAllocator->allocHeapCount, pAllocator->allocStackCount);
    D_PRINTF("[%08X -> %08X -> ... <- %08X <- %08X]\n", pAllocator->addrStart, pAllocator->addrTop, pAllocator->addrBottom, pAllocator->addrEnd);
    DumpAllocatorHeapVsList(pAllocator);
    D_PRINTF("                 --- Free: %5d MB ---\n", BYTE2MBYTE(freeSize));
    DumpAllocatorStackVsList(pAllocator);
    D_PRINTF("----------------------------------------------------------------------------------------\n");
}

//-----------------------------------------------------------------------------
/**
    Dump variable size allocator information\n

    param[in]   pAllocator      Variable size memory allocator structure pointer

    @return  cEcNoError if success, else error
**/
//-----------------------------------------------------------------------------
void DumpAllocatorHeapVsList(const AllocatorVs_t* pAllocator)
{
    DlinkEntry_t* pEntry;
    AllocNode_t* pNode;
    uint32_t index;

    index = 0;

    DL_FOR_EACH(pEntry,  &(pAllocator->allocHeapList))
    {
        pNode = STR_PTR_FROM_MEMBER(pEntry, AllocNode_t, dlink);

        D_PRINTF("    %03u|%08X->%08X = %08X TAG:%2X DBG:%6X CPU:%02d Caller:%X\n", index, (((uint32_t)pNode) + sizeof(AllocNode_t)), (uint32_t)pNode->pBufferEnd1,
                  pNode->pBufferEnd1 - ((uint8_t *)pNode + sizeof(AllocNode_t)), pNode->tag, pNode->dbgData, pNode->CpuID, pNode->caller);
        index++;
    }

}

//-----------------------------------------------------------------------------
/**
    Dump variable size allocator information\n

    param[in]   pAllocator      Variable size memory allocator structure pointer

    @return  cEcNoError if success, else error
**/
//-----------------------------------------------------------------------------
void DumpAllocatorStackVsList(const AllocatorVs_t* pAllocator)
{
    DlinkEntry_t* pEntry;
    AllocNode_t* pNode;
    uint32_t index;

    index = 0;

    DL_FOR_EACH_BACKWARD(pEntry, &(pAllocator->allocStackList))
    {
        pNode = STR_PTR_FROM_MEMBER(pEntry, AllocNode_t, dlink);

        D_PRINTF("    %03u|%08X->%08X = %08X TAG:%2X DBG:%6X CPU:%02d Caller:%X\n", index, (uint32_t)pNode->pBufferEnd1, (((uint32_t)pNode) + sizeof(AllocNode_t)),
                  ((uint8_t *)pNode) - pNode->pBufferEnd1, pNode->tag, pNode->dbgData, pNode->CpuID, pNode->caller);
        index++;
    }

}
