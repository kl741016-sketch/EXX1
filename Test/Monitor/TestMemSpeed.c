//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2018 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file TestMemSpeed.c
//! @brief Source of Memory access speed test
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"

MODULE_SECTION_ITCM
#include "MemIo.h"
#include "Debug.h"
#include "HalDmac.h"
#include <string.h>
#include "MemoryStaticAlloc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
#define MEM_ACCESS_SIZE     (1 * MBYTE)

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef void (*MemAccessFunc_t)(uint32_t , uint32_t, uint32_t);

/// @brief memory test region information
typedef struct TestMemInfo_t
{
    uint32_t addr;       ///< test memory start address
    uint32_t size;       ///< size of memory
    uint32_t tcm:1;      ///< TCM memory (Only CPU can access this memory region)
    Cstr_t   name;       ///< name of memory region
} TestMemInfo_t;

/// @brief memory test function description
typedef struct TestFuncInfo_t
{
    MemAccessFunc_t pFunc;     ///< test function pointer
    uint32_t singleRegion:1;   ///< Single memory region test fuction
    uint32_t dma:1;            ///< memory access function type (0=CPU, 1=DMA)
    Cstr_t   name;             ///< name of test function
} TestFuncInfo_t;

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void dmaset(void* pDest, uint32_t pattern, uint32_t byteSize);
static void dmacpy(void* pDest, void* pSrc, uint32_t byteSize);
static void dmacmp(void* pSrc1, void* pSrc2, uint32_t byteSize);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
TestMemInfo_t testMemInfo[] =
{
    // Memory start address                   size    tcm   name
    { CPU0_ATCM_ADDR+CPU0_ATCM_SIZE-0x2000,   0x2000,   1,  "ATCM" },
    { CPU0_BTCM_ADDR+CPU0_BTCM_SIZE-0x2000,   0x2000,   1,  "B0TCM" },
    { SHARED_BTCM_ADDR+SHARED_BTCM_SIZE-0x2000, 0x2000,   1,  "B1TCM" },
    { SHARED_SPM_ADDR+SHARED_SPM_SIZE-0x2000, 0x2000,   0,  "SPM" },
    { SLOW_MEM_START_ADDR+0x100000,              0x2000,   0,  "SM_D" },
    //{ CACHED_DRAM_ADDR+0x100000,              0x2000,   0,  "DRAM_C" },
};

TestFuncInfo_t testFuncInfo[] =
{
    // Function pointer         param  dma  name
    { (MemAccessFunc_t)MEM_SET_REG, 1,      0,  "memset" },
    { (MemAccessFunc_t)MEM_COPY_REG, 0,      0,  "memcpy" },
    { (MemAccessFunc_t)MEM_CMP_REG, 0,      0,  "memcmp" },
    { (MemAccessFunc_t)dmaset, 1,      1,  "dmaset" },
    { (MemAccessFunc_t)dmacpy, 0,      1,  "dmacpy" },
    { (MemAccessFunc_t)dmacmp, 0,      1,  "dmacmp" },
};

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Set memories to a specified byte data by DMA\n

    DMASET address data count\n

    @param[in]  pCmdStr     command line string
    @param[in]  argc        argument count if auto-decode is enabled
    @param[in]  argv        argument values if auto-decode is enabled
**/
//-----------------------------------------------------------------------------
static void dmaset(void* pDest, uint32_t pattern, uint32_t byteSize)
{
    HalDmac_FillPattern((uint32_t)pDest, pattern, byteSize);
}

//-----------------------------------------------------------------------------
/**
    Copies bytes between memories by DMA\n

    DMACPY address data count\n

    @param[in]  pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  byteSize    byte size of buffer
**/
//-----------------------------------------------------------------------------
static void dmacpy(void* pDest, void* pSrc, uint32_t byteSize)
{
    HalDmac_Copy((uint32_t)pDest, (uint32_t)pSrc, byteSize);
}

//-----------------------------------------------------------------------------
/**
    compares n bytes of two regions of memory by DMA\n

    @param[in]  pSrc1      first buffer pointer to compare
    @param[in]  pSrc2      second buffer pointer to compare
    @param[in]  byteSize   byte size to copy
**/
//-----------------------------------------------------------------------------
static void dmacmp(void* pSrc1, void* pSrc2, uint32_t byteSize)
{
    HalDmac_Compare((uint32_t)pSrc1, (uint32_t)pSrc2, byteSize);
}

//-----------------------------------------------------------------------------
/**
    Measure memory access speed

    @param[in]  pFuncInfo       test function information pointer
    @param[in]  pMemInfoDst     destination memory region information pointer
    @param[in]  pMemInfoSrc     source memory region information pointer
**/
//-----------------------------------------------------------------------------
static void MeasureSpeed(const TestFuncInfo_t* pFuncInfo, const TestMemInfo_t* pMemInfoDst, const TestMemInfo_t* pMemInfoSrc)
{
    uint32_t totalSize;
    uint32_t size;
    uint32_t lastTick;
    uint32_t exeTimeUsec;
    uint32_t loopCount;

    totalSize = MEM_ACCESS_SIZE;
    size      = MIN(pMemInfoDst->size, pMemInfoSrc->size);
    loopCount = totalSize / size;

    lastTick = HalTimer_ReadTick();

    while (loopCount--)
    {
        pFuncInfo->pFunc(pMemInfoDst->addr, pMemInfoSrc->addr, size);
    }

    exeTimeUsec = HalTimer_GetElapsedTimeUsec(lastTick);

    Debug_Log(cLogMonitor, cLogInfo, ("%X %X %8s %8s %8s %8u %6u us %8u KB/s\n",
              pMemInfoDst->addr, pMemInfoSrc->addr,
              pFuncInfo->name, pMemInfoDst->name, pMemInfoSrc->name,
              totalSize, exeTimeUsec, totalSize * 1000 / exeTimeUsec));
}

//-----------------------------------------------------------------------------
/**
    Measure memory access speed for all kind of memory region combination.

    @param[in]  pFuncInfo  test function information pointer
    @param[in]  memList[]  memory region list to test
    @param[in]  numRegion  number of memory region to test
**/
//-----------------------------------------------------------------------------
static void TestMemoryAccessFunction(const TestFuncInfo_t* pFuncInfo, const TestMemInfo_t memList[], uint32_t numRegion)
{
    uint32_t srcIndex;
    uint32_t dstIndex;

    // Test loop for memory region combination
    for (dstIndex = 0; dstIndex < numRegion; dstIndex++)
    {
        for ( srcIndex=0; srcIndex<numRegion; srcIndex++ )
        {
            // Skip duplication test for single memory region function.
            if (pFuncInfo->singleRegion && srcIndex!=dstIndex) continue;

            // Do not test if memory region is TCM and function is for AXI mapped memry.
            if (pFuncInfo->dma && (memList[dstIndex].tcm || memList[srcIndex].tcm)) continue;

            MeasureSpeed(pFuncInfo, &memList[dstIndex], &memList[srcIndex]);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Test memory access speed
**/
//-----------------------------------------------------------------------------
void TestMemoryAccessSpeed(void)
{
    uint32_t index;
    uint32_t numRegion;

    numRegion = sizeof(testMemInfo)/sizeof(testMemInfo[0]);

    // test memory access speed for each functions
    for ( index=0; index<sizeof(testFuncInfo)/sizeof(testFuncInfo[0]); index++ )
    {
        TestMemoryAccessFunction(&testFuncInfo[index], testMemInfo, numRegion);
    }
}
