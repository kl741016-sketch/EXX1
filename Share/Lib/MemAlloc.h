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
* @file MemAlloc.h
*
* Memory allocation APIs.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "LinkList.h"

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

#if (_CLUSTER_ != 2)
#define IDS_ALLOCATOR                       smR8SidsAllocatorAo
#define DDR_ALLOCATOR                       smR8DdrAllocatorAo
#define DDR_MAP_ADDR                        HW_DDR_R8DRAMMAP_ADDR
#define OTF_ALLOCATOR                       smR8OtfAllocatorAo
#else
#define IDS_ALLOCATOR                       smM7SidsAllocatorAo
#define DDR_ALLOCATOR                       smM7DdrAllocatorAo
#define DDR_MAP_ADDR                        HW_DDR_M7DRAMMAP_ADDR
#define OTF_ALLOCATOR                       smM7OtfAllocatorAo
#endif

#if LOADER == ENABLE
#define DRAM_RECORD_TAG                     (0x5245444C) // LDER
#else
#define DRAM_RECORD_TAG                     (0x4E49414D) // MAIN
#endif
/// @brief Array allocator that cannot be freed.
#define MEM_AllocItcm(size, align)          (Mem_AllocAo(&itcmAllocatorAo, (size), (align)))
#define MEM_AllocDtcm(size, align)          (Mem_AllocAo(&dtcmAllocatorAo, (size), (align)))
#define MEM_AllocStcm(size, align)          Mem_AllocAo(&STCM_ALLOCATOR , (size), (align))
#define MEM_AllocSids(size, align)          Mem_AllocAo(&IDS_ALLOCATOR, (size), (align))

#define OTF_AllocBuffer(size, align)        Mem_AllocAo(&OTF_ALLOCATOR, (size), (align))
/// @brief DDR memory allocator that cannot be freed
#define DDR_AllocBuffer(name, size, align)  MEM_AllocDram(&DDR_ALLOCATOR, (size), (align), (name), (cAllocTop))
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    cAllocTop = 0,
    cAllocBottom
} AllocMode_t;

/// @brief Allocation information to debug memory issues
typedef struct
{
    uint8_t tag;                ///< allocation tag
} AllocInfo_t;

/// @brief Allocation record header
typedef struct
{
    uint32_t tag;
    uint32_t rStart;
    uint32_t rCurr;
    uint32_t rEnd;
    uint32_t allocCnt;
    uint32_t rsvd[11];
} AllocRecHdr_t;
COMPILE_ASSERT(sizeof(AllocRecHdr_t) == 64, "64 BYTE Only");
/// @brief Allocation record information
typedef struct
{
    uint64_t name[4];
    uint64_t sAddr;
    uint64_t size;
    uint32_t caller;
    uint32_t cluster : 8;
    uint32_t core    : 8;
    uint32_t rsvd0   :16;
    uint32_t rsvd[2];
} AllocRecInfo_t;
COMPILE_ASSERT(sizeof(AllocRecInfo_t) == 64, "64 BYTE Only");

/// @brief Alloc Only memory Allocator - good for one time allocation in initialization code
typedef struct
{
    uint32_t count;             ///< allocated count
    uint8_t* pFreeBufBase;      ///< free buffer base pointer
    uint8_t* pFreeBufEnd1;      ///< free buffer end pointer + 1
    uint8_t* pFreeBuf;          ///< current free buffer pointer
} AllocatorAo_t;

/// @brief Fixed size memory allocator
typedef struct
{
    uint32_t tos;               ///< Top of stack (free count)
    uint32_t numOfBlocks;       ///< toal number of memory blocks
    uint16_t* pStackBase;       ///< free buffer index stack
    AllocInfo_t* pInfo;         ///< Allocation debug information pointer
    uint32_t sizeOfBlock;       ///< size of memory block
    void* pFreeBufBase;         ///< free buffer base address
} AllocatorFs_t;

/// @brief memory allocator node
typedef struct
{
    DlinkEntry_t    dlink;         ///< doubly linked list

    uint8_t        *pBufferEnd1;       ///< allocated buffer end pointer + 1
    struct
    {
        uint32_t        dbgData    :20;    ///< debug information
        uint32_t        tag        :8;     ///< allocation tag
        uint32_t        CpuID      :4;     ///< allocation tag
    };

    uint32_t        caller;            ///< caller
} AllocNode_t;
COMPILE_ASSERT(sizeof(AllocNode_t) == 20,"size shall be 20 bytes");

/// @brief Variable size memory allocator
typedef struct
{
    LinkHeadTail_t  allocHeapList;      ///< allocated entry list
    LinkHeadTail_t  allocStackList;      ///< allocated entry list
    uint16_t        allocHeapCount;             ///< allocated count
    uint16_t        allocStackCount;             ///< allocated count

    uint32_t        addrStart;   ///< DRAM allocator start address
    uint32_t        addrTop;     ///< DRAM allocator current top address
    uint32_t        addrBottom;  ///< DRAM allocator current bottom address
    uint32_t        addrEnd;     ///< DRAM allocator end address
} AllocatorVs_t;

extern AllocatorAo_t itcmAllocatorAo;       ///< ITCM alloc only allocator
extern AllocatorAo_t dtcmAllocatorAo;       ///< DTCM alloc only allocator

extern AllocatorAo_t  IDS_ALLOCATOR;   ///< Shared IDS memory allocator
extern AllocatorAo_t  DDR_ALLOCATOR;   ///< Shared DDR memory allocator

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void InitAllocatorAo(AllocatorAo_t* pAllocator, void* pFreeBufBase, void* pFreeBufEnd1);
void* AllocAo(AllocatorAo_t* pAllocator, uint32_t size, uint32_t align);
void DumpAllocatorAo(const AllocatorAo_t* pAllocator);

void InitAllocatorVs(AllocatorVs_t* pAllocator, uint32_t freeBufBaseAddr, uint32_t freeBufEndAddr);
void* AllocVs(AllocatorVs_t* pAllocator, uint32_t size, uint32_t align, uint32_t caller, AllocMode_t mode, uint32_t debugInfo);
void FreeVs(const AllocatorVs_t* pAllocator, void* pBuffer);
void DumpAllocatorVs(const AllocatorVs_t* pAllocator);
void DumpAllocatorHeapVsList(const AllocatorVs_t* pAllocator);
void DumpAllocatorStackVsList(const AllocatorVs_t* pAllocator);

void* Mem_AllocAo(AllocatorAo_t* pAllocAo, uint32_t size, uint32_t align);
void* Mem_AllocVs(AllocatorVs_t* pAllocator, uint32_t size, uint32_t align, AllocMode_t mode);

void  Mem_AllocInit(void);
void* MEM_AllocDram(AllocatorAo_t* pAllocator, uint64_t size, uint32_t align, Cstr_t pName, AllocMode_t mode);
