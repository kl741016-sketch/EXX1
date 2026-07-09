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
* @file MemAlloc.c
*
* Memory allocation codes.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Cpu.h"
#include "Debug.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include <stdio.h>
#include "MemoryMapShared.h"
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

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern          AllocatorAo_t           smM7DdrAllocatorAo;                 ///< Shared DDR memory allocator
extern          AllocatorAo_t           smR8DdrAllocatorAo;                 ///< Shared DDR memory allocator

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
    @brief  Variable size memory allocation.\n

    @param[in]  pAllocator      variable size allocator structure pointer
    @param[in]  size            byte size of memory to allocate
    @param[in]  align           address align (minimum 4)

    @return     void*           memory pointer (HALT if out of memory)
**/
//-----------------------------------------------------------------------------
void* Mem_AllocVs(AllocatorVs_t* pAllocator, uint32_t size, uint32_t align, AllocMode_t mode)
{
    uint32_t caller = (uint32_t)__builtin_return_address(0);
    void *pBuffer;

    BEGIN_MULTI_CS(cSpinLockMemAlloc);
    pBuffer = AllocVs(pAllocator, size, align, caller, mode, 0); /// Debug information is Core ID
    END_MULTI_CS(cSpinLockMemAlloc);

    if (pBuffer == NULL)
    {
        Debug_Log(cLogShareMemAlloc, cLogInfo, ("[AllocVs] CALLER = %d.0x%X, 0x%X..0x%X, size = 0x%X\n",    \
                                                    HalCpu_GetCoreId(), caller,                             \
                                                    pBuffer, (uint32_t)pBuffer + size, size));

        if (mode == cAllocTop)  DumpAllocatorHeapVsList(pAllocator);
        else                    DumpAllocatorStackVsList(pAllocator);

        ASSERT(FALSE);
    }
    return pBuffer;
}

void Mem_AllocInit(void)
{
    uint32_t addrStart = (HalCpu_GetClusterId() != 2) ? HW_DDR_R8DRAMMAP_ADDR : HW_DDR_M7DRAMMAP_ADDR;
    AllocRecHdr_t* pRecHdr = (AllocRecHdr_t*)addrStart;

    MEM_CLR((void*)pRecHdr, sizeof(AllocRecHdr_t));
    pRecHdr->tag      = DRAM_RECORD_TAG;
    pRecHdr->rStart   = addrStart + sizeof(AllocRecHdr_t);
    pRecHdr->rCurr    = addrStart + sizeof(AllocRecHdr_t);
    pRecHdr->rEnd     = addrStart + HW_DDR_DRAMMAP_SIZE;
    pRecHdr->allocCnt = 0;

    Debug_Log(cLogCommon, cLogInfo, ("Mem Alloc Record %08x...%08x\n", pRecHdr->rStart, pRecHdr->rEnd));
}

void* MEM_AllocDram(AllocatorAo_t* pAllocator, uint64_t size, uint32_t align, Cstr_t pName, AllocMode_t mode)
{
    uint32_t caller = (uint32_t)__builtin_return_address(0);
    AllocRecHdr_t* pRecHdr = (AllocRecHdr_t*)DDR_MAP_ADDR;
    void* pBuffer = NULL;
    AllocRecInfo_t recInfo;

    // Debug_Log(cLogShareMemAlloc, cLogInfo, ("[Ao] CALLER = %d.0x%X, size = 0x%X\n",        \
    //                                             HalCpu_GetCoreId(), caller, size));
    BEGIN_MULTI_CS(cSpinLockMemAlloc);
    // pBuffer = AllocVs(pAllocator, size, align, caller, mode); /// Debug information is Core ID
    // size    = ALIGN_CEIL(size, 16);
    pBuffer = AllocAo(pAllocator, size, align);

    #if LOADER == DISABLE
    extern volatile uint32_t            smDebugInfo;
    smDebugInfo = _CPU_FUNC_;
    #endif
    sprintf((char *)recInfo.name, "%1.32s", pName);
    recInfo.sAddr   = (uint64_t)pBuffer;
    recInfo.size    = size;
    recInfo.caller  = caller;
    recInfo.cluster = HalCpu_GetClusterId();
    recInfo.core    = HalCpu_GetCoreId();
    if ((pRecHdr->tag == DRAM_RECORD_TAG) && (pRecHdr->rCurr < pRecHdr->rEnd))
    {
        #if (_CLUSTER_ != 2)
        MEM_COPY((void*)pRecHdr->rCurr, (void*)&recInfo, sizeof(AllocRecInfo_t));
        #else
        MEM_COPY((void*)(pRecHdr->rCurr - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR), (void*)&recInfo, sizeof(AllocRecInfo_t));
        #endif
        pRecHdr->rCurr += sizeof(AllocRecInfo_t);
        pRecHdr->allocCnt++;
    }
    else
    {
        pRecHdr->allocCnt++;
        Debug_Log(cLogShareMemAlloc, cLogWarning, ("[AllocRec] %d.%s, 0x%X..0x%X, size = 0x%X RecCnt = %d\n",    \
                                                    HalCpu_GetCoreId(), recInfo.name,                             \
                                                    (uint32_t)recInfo.sAddr, (uint32_t)(recInfo.sAddr + recInfo.size), \
                                                    (uint32_t)recInfo.size, pRecHdr->allocCnt));
    }
    END_MULTI_CS(cSpinLockMemAlloc);

    // Debug_Log(cLogShareMemAlloc, cLogInfo, ("[Ao] CALLER = %d.0x%X, size = 0x%X\n",        \
    //                                          HalCpu_GetCoreId(), caller, size));

    if (pBuffer == NULL)
    {
        Debug_Log(cLogShareMemAlloc, cLogInfo, ("[MEM_AllocDram] %d.%s CALLER = %d size = 0x%X\n", HalCpu_GetCoreId(), recInfo.name, caller, size));
        ASSERT(0);
    }

    return pBuffer;
}

// //-----------------------------------------------------------------------------
// /**
//     @brief  Free a memory block which was previously allocated\n

//     @param[in]  pAllocator      variable size allocator structure pointer
//     @param[in]  size            byte size of memory to allocate
//     @param[in]  align           address align

//     @return     void*           number of printed out characters
// **/
// //-----------------------------------------------------------------------------
void Mem_FreeVs(const AllocatorVs_t* pAllocator, void* pBuffer)
{
    BEGIN_MULTI_CS(cSpinLockMemAlloc);
    FreeVs(pAllocator, pBuffer);
    END_MULTI_CS(cSpinLockMemAlloc);
}

//-----------------------------------------------------------------------------
/**
    @brief  Allocate Memory block

    @param[in]   pAllocator  Alloc only allocator structure pointer
    @param[in]   size        byte size of memory to allocate
    @param[in]   align       address align

    @return  memory pointer (NULL if out of memory)
**/
//-----------------------------------------------------------------------------
void* Mem_AllocAo(AllocatorAo_t* pAllocator, uint32_t size, uint32_t align)
{
    void* pBuffer;

    BEGIN_MULTI_CS(cSpinLockMemAlloc);
    pBuffer = AllocAo(pAllocator, size, align);
    END_MULTI_CS(cSpinLockMemAlloc);

    if (pBuffer == NULL)
    {
        Debug_Log(cLogShareMemAlloc, cLogInfo, ("[AllocAo] CALLER = %d.0x%X, 0x%X..0x%X, size = 0x%X , FreeBuf 0x%x...0x%x\n",        \
                                                    HalCpu_GetCoreId(), (uint32_t)__builtin_return_address(0),  \
                                                    pBuffer, (uint32_t)pBuffer + size, size, \
                                                    pAllocator->pFreeBuf, pAllocator->pFreeBufEnd1));
        ASSERT(0);
    }
    return pBuffer;
}
