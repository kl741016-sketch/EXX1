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
* @file DramTest.c
*
* The DRAM test APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalXor.h"
#include "HalCpu.h"
#include "Debug.h"
#include "MemIo.h"
#include "HalPae.h"
#include "Dram.h"
#include "DramTest.h"
#include "MemAlloc.h"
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
/// Test pattern
const uint32_t gMemTestPattn[] =
{
    0x00000000, 0x11111111, 0x22222222, 0x33333333,
    0x44444444, 0x55555555, 0x66666666, 0x77777777,
    0x88888888, 0x99999999, 0xaaaaaaaa, 0xbbbbbbbb,
    0xcccccccc, 0xdddddddd, 0xeeeeeeee, 0xffffffff,
    0x55aa55aa, 0xaa55aa55, 0x11223344, 0x0894eeee,
    0xff97ffff, 0xc8763999, 0x999c8763, 0x98765432,
    0x56789321, 0x12345678, 0xff00ff00, 0x00ff00ff,
    0xc0ffee00
};

uint32_t gFX1TestPattn[] =
{
    0x00000000, 0xffffffff, 0x55aa55aa, 0xaa55aa55
};

uint32_t gFX1SelfRefreshTestPattn[] =
{
    0x00ff00ff, 0xff00ff00, 0x55aa55aa, 0xaa55aa55
};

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
//----------------------------------------------------------------------------------------
/**
    MemTest_AxiAccessTest - Axi access memory test.
                            Memory size for test should be aligned to 1024 bytes

    @param[in]  startAddr   start address of memory
    @param[in]  endAddr     end address of memory
    @param[in]  pattn       test pattern

    @return     Error_t     return cEcNoError if the test passed, otherwise return cEcError.
**/
//---------------------------------------------------------------------------------------
Error_t MemTest_AxiAccessTest(uint64_t startAddr, uint64_t endAddr, uint32_t pattn)
{
    const uint32_t pattnArraySize = 1024;       /// Pattern buffer size
    uint32_t pattnArray[pattnArraySize / 4];    /// Pattern buffer

    uint64_t testMemorySize = 0;                /// Memory size to be test
    uint64_t tempAddr;

    XorCopyCommand_t copyCmd = {0};
    XorCompareCommand_t compareCmd = {0};
    //Error_t error;
    bool bTimeout = false;

    testMemorySize = endAddr - startAddr;

    if (testMemorySize % pattnArraySize)
    {
        Debug_Log(cLogDram, cLogInfo, ("\nMemory size for testing should be aligned to %d bytes\n", pattnArraySize));
        return cEcError;
    }
    for (uint32_t i = 0; i < pattnArraySize / sizeof(uint32_t); i++)
    {
        pattnArray[i] = pattn;
    }

    Debug_Log(cLogDram, cLogInfo, ("Writing pattern 0x%8x ...", pattn));

    /// 1. Write data.
    copyCmd.addrMode = cXorLinearAddressMode;
    copyCmd.address.linear.src = HalCpu_GetAxiAddr((uint64_t)pattnArray);
    copyCmd.byteCount = pattnArraySize;
    copyCmd.blockCount = 1;

    tempAddr = startAddr;

    while (tempAddr < endAddr)
    {
        copyCmd.address.linear.dest = tempAddr;

        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%2x%8x with status 0x%8x.\n",
                                            (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }

        tempAddr += pattnArraySize;
    }

    Debug_Log(cLogDram, cLogInfo, ("comparing..."));

    /// 2. Compare data
    compareCmd.addrMode = 1;
    compareCmd.address.linear.src1 = HalCpu_GetAxiAddr((uint64_t)pattnArray);
    compareCmd.byteCount = pattnArraySize;
    compareCmd.blockCount = 1;

    tempAddr = startAddr;

    while (tempAddr < endAddr)
    {
        compareCmd.address.linear.src2 = tempAddr;

        HalXor_StartCompare(&compareCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout == true)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor compare failed @0x%2x%8x with status 0x%8x\n", \
                                            (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }

        tempAddr += pattnArraySize;
    }

    Debug_Log(cLogDram, cLogInfo, ("done.\n"));

    return cEcNoError;
}

//----------------------------------------------------------------------------------------
/**
    MemTest_CpuAccessTest - CPU access memory test.

    @param[in]  startAddr   start address of memory
    @param[in]  endAddr     end address of memory
    @param[in]  pattn       test pattern

    @return     Error_t     return cEcNoError if the test passed, otherwise return cEcError.
**/
//---------------------------------------------------------------------------------------
Error_t MemTest_CpuAccessTest(uint32_t startAddr, uint32_t endAddr, MemTestPattn_t pattn)
{
    uint32_t testMemorySize = 0;                /// Memory size to be test
    volatile uint32_t *tempAddr = NULL;

    testMemorySize = endAddr - startAddr;

    if (pattn == cMemPattn_AddrPattn)
    {
        Debug_Log(cLogDram, cLogInfo, ("Writing pattern Address..."));
    }
    else
    {
        Debug_Log(cLogDram, cLogInfo, ("Writing pattern 0x%8x ...", gMemTestPattn[pattn]));
    }

    /// 1. Fill pattern
    tempAddr = (volatile uint32_t *)startAddr;
    for (uint32_t i = 0; i < testMemorySize / sizeof(uint32_t); i++)
    {
        *tempAddr = cMemPattn_AddrPattn ? (uint32_t)tempAddr : gMemTestPattn[pattn];
        tempAddr++;
    }

    Debug_Log(cLogDram, cLogInfo, ("comparing..."));

    /// 2. Compare
    uint32_t readValue;
    uint32_t expectValue;

    tempAddr = (volatile uint32_t *)startAddr;
    for (uint32_t i = 0; i < testMemorySize / sizeof(uint32_t); i++)
    {
        readValue = *tempAddr;
        expectValue = cMemPattn_AddrPattn ? (uint32_t)tempAddr : gMemTestPattn[pattn];

        if (readValue != expectValue)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nERROR: Memory address: 0x%8x, expected pattern:0x%8x, read pattern: 0x%8x\n",
                                                tempAddr, expectValue, readValue));
            Debug_DumpMemU32((uint32_t)tempAddr, 0x100);

            return cEcError;
        }

        tempAddr++;
    }

    Debug_Log(cLogDram, cLogInfo, ("done\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    MemTest_CpuRandTest - Test memories with random pattern (32bit)

    @param[in]  memory      start address of memory
    @param[in]  size        size of memory in byte count
    @param[in]  seed        random seed
    @param[in]  maxErr      maximum number of error

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t MemTest_CpuRandTest(uint32_t memory, uint32_t size, uint32_t seed, uint32_t maxErr)
{
    uint32_t count;
    uint32_t expectValue;
    uint32_t readValue;
    uint32_t errorCount = 0;
    volatile uint32_t *pCurAddr;

    Debug_Log(cLogDram, cLogInfo, ("Memory random testing:0x%8x range[0x%8x..0x%8x)", seed, memory, memory + size));

    pCurAddr = (volatile uint32_t *)memory;
    count = size / sizeof(uint32_t);

    /// 1. Write random data to memory
    SRAND(seed);
    while (count-- > 0)
    {
        *pCurAddr++ = RAND();
    }

    /// 2. Read and compare
    count = size / sizeof(uint32_t);
    pCurAddr = (volatile uint32_t *)memory;
    SRAND(seed);
    while (count-- > 0)
    {
        expectValue = RAND();
        readValue = *pCurAddr;

        if (readValue != expectValue)
        {
            if (errorCount++ < maxErr)
            {
                Debug_Log(cLogDram, cLogInfo, ("\nMiscompare 0x@%8x, write = 0x%8X read = 0x%8x re-read = 0x%8x", \
                                                                pCurAddr, expectValue, readValue, *pCurAddr));
            }
        }

        pCurAddr++;
    }

    if (errorCount == 0)
    {
        Debug_Log(cLogDram, cLogInfo, (" - pass.\n"));
        return cEcNoError;
    }
    else
    {
        Debug_Log(cLogDram, cLogError, ("\nError:0x%X memory test failed - total %u error(s).\n", cEcMisCompare, errorCount));
        return cEcMisCompare;
    }
}

Error_t Dram_AgingTest(uint32_t ddrSize, AgingDramTestStep_t step, uint32_t patternSet, uint8_t *pBurstPattern,tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo,AgingDramActionStepAction_t selfRefreshAction,int32_t temperature)
{
    return cEcNoError;
}

Error_t Dram_MemoryDataCompare(uint32_t addr,uint32_t size,uint32_t pattern)
{
    Error_t error=cEcNoError;
    uint32_t readData,address;

    for(address=addr;address<(addr+size);address+=4)
    {
        readData = MemReadU32(addr);
        if(readData != pattern)
        {
            Debug_Log(cLogDram, cLogError, ("Dram Pattern compared error , addr:%x , expected data:%x , read pattern:%x\n",addr,pattern,readData));
            error = cEcError;
            break;
        }
    }
    return error;
}

Error_t Dram_FullTest(uint32_t dramStartAddr, uint64_t testAddr, uint32_t loop)
{
    #if 0
    Error_t result = cEcNoError;
    PaePageId_t pageId,endPae;
    PaePageCore_t paeCore;
    uint32_t startAddr, endAddr, oneGBSize, addr, readPattern, writePattern, count, showSize, pattern, totalPatternCnt, errCount = 0;
    uint64_t remapAddr;

    oneGBSize = (1 * GBYTE);
    showSize =  (256 * MBYTE);
    paeCore = (PaePageCore_t) HalCpu_GetCoreId();
    startAddr = (0xa0000000);
    endAddr = startAddr + oneGBSize;
    endPae = cPaePage8;
    totalPatternCnt = (sizeof(gMemTestPattn) / 4);

    D_PRINTF("[DRAM] DRAM Full Test Start , total pattern count = %x\n", totalPatternCnt);
    D_PRINTF("[DRAM] Setting PaePage Address\n");
    for (pageId = cPaePage0; pageId < endPae; pageId++)
    {
        remapAddr = testAddr + ((uint64_t)(oneGBSize) * (uint64_t)(pageId));
        D_PRINTF("[DRAM] PageId %d ,address:%x%x\n", pageId, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr));
        HalPae_SetupPage(paeCore, pageId, startAddr, endAddr, remapAddr);
    }

    for (uint32_t currentLoop = 0; currentLoop < loop; currentLoop++)
    {
        D_PRINTF("[DRAM] Test Loop %x start\n", currentLoop);

        pattern = currentLoop;
        for (pageId = cPaePage0; pageId < endPae; pageId++)
        {
            HalPae_PageEnable(paeCore, pageId, TRUE);
            // remapAddr = testAddr + (uint64_t)(oneGBSize * pageId);

            D_PRINTF("[DRAM] Enable PAE page %d , Writing Pattern:%x\n", pageId, writePattern);
            for (addr = startAddr; addr < endAddr; addr += 4)
            {
                writePattern = gMemTestPattn[pattern];//showSize + (showSize * pageId);
                MemWriteU32(addr, writePattern);
                if ((addr % showSize) == 0) D_PRINTF("[DRAM] Write address %x complete\n", addr);

                pattern++;
                if (pattern == totalPatternCnt) pattern = 0;
            }
            HalPae_PageEnable(paeCore, pageId, FALSE);

        }

        pattern = currentLoop;
        for (pageId = cPaePage0; pageId < endPae; pageId++)
        {
            HalPae_PageEnable(paeCore, pageId, TRUE);
            writePattern = gMemTestPattn[pattern];//showSize + (showSize * pageId);
            D_PRINTF("[DRAM] Enable PAE page %d ,Start Reading\n", pageId);
            for (addr = startAddr; addr < endAddr; addr += 4)
            {
                writePattern = gMemTestPattn[pattern];//showSize + (showSize * pageId);
                readPattern = MemReadU32(addr);
                if (readPattern != writePattern)
                {
                    errCount++;
                    D_PRINTF("[DRAM] PAE page %d ,address:%x read:%x ,expect pattern:%x\n", pageId, addr, readPattern, writePattern);
                    result = cEcError;
                }
                if ((addr % showSize) == 0) D_PRINTF("[DRAM] Read address %x complete\n", addr);

                pattern++;
                if (pattern == totalPatternCnt) pattern = 0;
            }
            HalPae_PageEnable(paeCore, pageId, FALSE);
        }
        D_PRINTF("[DRAM] Test Loop %x end , error count:%x\n", currentLoop, errCount);
    }

    D_PRINTF("[DRAM] DRAM Full Test end , error:%x\n", result);
    return result;
    #endif
    return 0;
}

Error_t Dram_DmacRead(uint64_t startAddr, uint64_t endAddr, uint64_t dest)
{
    Error_t error = cEcNoError;
    const uint32_t pattnArraySize = 65536;       /// Pattern buffer size
    uint32_t pattnArray[pattnArraySize / 4];    /// Pattern buffer

    uint64_t testMemorySize = 0;
    uint64_t testMemoryRest = 0;
    uint64_t tempAddr;

    XorCopyCommand_t copyCmd = {0};
    //Error_t error;
    bool bTimeout = false;

    testMemorySize = endAddr - startAddr;
    testMemoryRest = testMemorySize % pattnArraySize;

    if (testMemoryRest != 0)
    {
        D_PRINTF("\nPrefill memory size should be aligned to %d bytes\n", pattnArraySize);
        return cEcError;
    }

    copyCmd.addrMode = 1;
    copyCmd.address.linear.src = (uint64_t) startAddr;
    copyCmd.byteCount = pattnArraySize;
    copyCmd.blockCount = 1;

    tempAddr = dest;
    while (tempAddr < endAddr)
    {
        copyCmd.address.linear.dest = tempAddr;

        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            D_PRINTF("\nXor copy failed @0x%2x%8x with status 0x%8x.\n",
                                           (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus());
            return cEcError;
        }
        tempAddr += pattnArraySize;
    }
    return error;
}

Error_t Dram_Diagnose(tMF_Dram_Diagnose_Hdr *DramMfg, uint32_t ddrSize)
{
    Error_t error = cEcNoError;
    PaePageCore_t paeCore;
    PaePageId_t pageId, endPae;
    uint32_t testSize = (sizeof(gFX1TestPattn) / 4);
    uint32_t pattrn, readPattern, testAddr;
    uint64_t remapAddr, endAddr, targetAddress, offsetAddr=0, onePageSize;
    paeCore = (PaePageCore_t) HalCpu_GetCoreId();

    if(ddrSize == DRAM_32GB_TO_MB_SIZE)
        endPae = cPaePage15;
    else if(ddrSize == DRAM_16GB_TO_MB_SIZE)
        endPae = cPaePage13;
    else if(ddrSize == DRAM_8GB_TO_MB_SIZE)
        endPae = cPaePage5;
    else
        endPae = cPaePage1;

    onePageSize = (ddrSize == DRAM_32GB_TO_MB_SIZE) ? (2 * GBYTE) : (1 * GBYTE);
    
    targetAddress = FX1_DRAM_TEST_START_ADDRESS;
    endAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + (MBYTE * (uint64_t) (ddrSize - 3 * KBYTE));

    for (pageId = cPaePage0; pageId < endPae; pageId++)
    {
        if (pageId == cPaePage14)
        {
            remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t) 13 * onePageSize + (GBYTE));
            HalPae_SetupPage(paeCore, pageId, FX1_DRAM_TEST_START_ADDRESS, (FX1_DRAM_TEST_START_ADDRESS + GBYTE), remapAddr);
            Debug_Log(cLogDram, cLogError, ("pae=%d, remapAddress:%x_%x\n", pageId, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr)));
        }
        else
        {
            remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t) (onePageSize) * (uint64_t) (pageId));
            HalPae_SetupPage(paeCore, pageId, FX1_DRAM_TEST_START_ADDRESS, (FX1_DRAM_TEST_START_ADDRESS + onePageSize), remapAddr);
            Debug_Log(cLogDram, cLogError, ("pae=%d, remapAddress:%x_%x\n", pageId, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr)));
        }
    }

    Debug_Log(cLogDram, cLogError, ("endAddress:%x_%x\n", U64_TO_U32_H(endAddr), U64_TO_U32_L(endAddr)));
    
    for (pattrn = 0; pattrn < testSize; pattrn++)
    {
        offsetAddr = 0;
        targetAddress = DRAM_PHYSICAL_PAE_START_ADDRESS;
        while (targetAddress < endAddr)
        {
            targetAddress = DRAM_PHYSICAL_PAE_START_ADDRESS + (uint64_t)offsetAddr;
            pageId = (uint32_t) ((targetAddress - DRAM_PHYSICAL_PAE_START_ADDRESS) / (onePageSize));
            if (((uint32_t) ((targetAddress - DRAM_PHYSICAL_PAE_START_ADDRESS) / (onePageSize)) > 13)&&(targetAddress < endAddr)) pageId = 14;
            testAddr = FX1_DRAM_TEST_START_ADDRESS + (offsetAddr % (GBYTE));

            if (pageId < endPae)
            {
                HalPae_PageEnable(paeCore, pageId, TRUE);

                MemWriteU32((uint32_t) testAddr, gFX1TestPattn[pattrn]);
                readPattern = MemReadU32(testAddr);

                Debug_Log(cLogDram, cLogError, ("pae:%x, targetAddress:%x_%x, testaddr:%x, write:%x, read:%x\n",
                            pageId, U64_TO_U32_H(targetAddress), U64_TO_U32_L(targetAddress), testAddr, gFX1TestPattn[pattrn], readPattern));
                if (readPattern != gFX1TestPattn[pattrn])
                {
                    Debug_Log(cLogDram, cLogError, ("FX1 MST DRAM TEST , address:%x compare error!!! , expected pattern:%x , read pattern:%x\n", targetAddress, gFX1TestPattn[pattrn], readPattern));
                    if (DramMfg != NULL)
                    {
                        DramMfg->WiringInspectionErrorInformation.comparedDataErrorCount++;
                        DramMfg->WiringInspectionErrorInformation.dramErrorAddress = testAddr;
                        DramMfg->WiringInspectionErrorInformation.expectedData = gFX1TestPattn[pattrn];
                        DramMfg->dramErrorAddress[0] = U64_TO_U32_H(targetAddress);
                        DramMfg->dramErrorAddress[1] = U64_TO_U32_L(targetAddress);
                    }
                    error = cEcError;
                }
                offsetAddr = (offsetAddr << 1);
                if (offsetAddr == 0) offsetAddr = 4;
                HalPae_PageEnable(paeCore, pageId, FALSE);
            }
        }
    }

    return error;
}

Error_t Dram_Refresh_Diagnose(tMF_Dram_SelfRefresh_Hdr *dramRefrMfg, uint32_t ddrSize, uint32_t item, RefreshMode_t mode)
{
    Error_t error = cEcNoError;
    PaePageCore_t paeCore;
    PaePageId_t pageId, endPae;
    uint32_t pattern, expectPattern, oneGBSize, addr, count, byteCount;
    uint64_t startAddr, endAddr, remapAddr;

    paeCore = (PaePageCore_t) HalCpu_GetCoreId();
    endPae = (ddrSize == 16384) ? cPaePageEnd : cPaePage8;
    endPae = endPae - 3;
    oneGBSize = 1*GBYTE;
    byteCount = 65536;
    count = 0;

    for (pageId = cPaePage0; pageId < endPae; pageId++)
    {
        remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t)(oneGBSize) * (uint64_t)(pageId));
        HalPae_SetupPage(paeCore, pageId, FX1_DRAM_TEST_START_ADDRESS, (FX1_DRAM_TEST_START_ADDRESS + oneGBSize), remapAddr);
    }

    switch (mode)
    {
        case cRefreshMode_write:
        {
            startAddr = DRAM_PHYSICAL_PAE_START_ADDRESS;
            endAddr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t)(ddrSize - 3072) * MBYTE);

            pattern = (dramRefrMfg->testPattern == 0) ? gFX1SelfRefreshTestPattn[item] : ~gFX1SelfRefreshTestPattn[item];
            Debug_Log(cLogDram, cLogError, ("endAddress:%x_%x\n", U64_TO_U32_H(endAddr), U64_TO_U32_L(endAddr)));
            dramRefrMfg->expectedData = expectPattern;

            Dram_PatternFill(startAddr, endAddr, pattern, byteCount);
            break;
        }
        case cRefreshMode_read:
        {
            remapAddr = DRAM_PHYSICAL_PAE_START_ADDRESS;
            expectPattern = (dramRefrMfg->testPattern == 0) ? gFX1SelfRefreshTestPattn[item] : ~gFX1SelfRefreshTestPattn[item];

            for (pageId = cPaePage0; pageId < endPae; pageId++)
            {
                // Debug_Log(cLogDram, cLogError, ("Start Read PaeId:%x\n",pageId));
                HalPae_PageEnable(paeCore, pageId, TRUE);
                for (addr = FX1_DRAM_TEST_START_ADDRESS; addr < (FX1_DRAM_TEST_START_ADDRESS + oneGBSize); addr+=4)
                {
                    pattern = MemReadU32(addr);
                    if ((addr % (128 * MBYTE)) == 0) Debug_Log(cLogDram, cLogError, ("Physical address:%x_%x complete , pattern:%x , expected pattern:%x\n"
                    , U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr), pattern, expectPattern));
                    if (pattern != expectPattern)
                    {
                        Debug_Log(cLogDram, cLogError, ("CPU address:%x , Physical address:%x_%x compare error!!! , expected pattern:%x , read pattern:%x\n"
                        , addr, U64_TO_U32_H(remapAddr), U64_TO_U32_L(remapAddr), dramRefrMfg->testPattern,pattern));

                        dramRefrMfg->AddressError.dramErrorAddress = addr;
                        dramRefrMfg->AddressError.dramErrorPhysicalUpperAddress = U64_TO_U32_H(remapAddr);
                        dramRefrMfg->AddressError.dramErrorPhysicalLowerAddress = U64_TO_U32_L(remapAddr);
                        if (count < 128)
                        {
                            dramRefrMfg->errorData = pattern;
                            dramRefrMfg->errorDataArea[count].dramErrorPhysicalUpperAddress = U64_TO_U32_H(remapAddr);
                            dramRefrMfg->errorDataArea[count].dramErrorPhysicalLowerAddress = U64_TO_U32_L(remapAddr);
                            count++;
                        }

                        error = cEcError;
                        HalPae_PageEnable(paeCore, pageId, FALSE);
                        return error;
                    }

                    remapAddr = remapAddr + 4;
                }
                HalPae_PageEnable(paeCore, pageId, FALSE);
                Debug_Log(cLogDram, cLogError, ("Read PaeId:%x complete\n", pageId));
            }
        }

        default:
            break;
    }
    return error;
}

// Error_t Dram_PatternFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern,uint32_t byteCount)
// {
//     XorPatternFillCommand_t patternFillCmd;
    
//     uint32_t count=0;
//     uint64_t tempAddr;
//     bool bTimeout = false;

//     MEM_CLR((void *)&patternFillCmd,sizeof(patternFillCmd));

//     patternFillCmd.pattern = pattern;

//     patternFillCmd.addrMode = 1;
//     patternFillCmd.byteCount = byteCount;
//     patternFillCmd.blockCount = 1;

//     tempAddr = startAddr;
//     while (tempAddr < endAddr)
//     {
//         patternFillCmd.address.dest = tempAddr;
//         HalXor_StartPatternFill(&patternFillCmd);
//         Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
//         if (bTimeout)
//         {
//             Debug_Log(cLogDram, cLogInfo, ("\ncount:%x Xor fill failed @0x%2x%8x with status 0x%8x.\n",
//                                         count, (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
//             return cEcError;
//         }
//         tempAddr += (uint64_t)byteCount;

//         count++;
//     }  

//     return cEcNoError;
// }

Error_t Dram_PatternCompare(uint64_t sourceStartAddr, uint64_t sourceEndAddr, uint64_t destAddr, uint32_t byteCount)
{
    XorCompareCommand_t patternCmpCmd;

    uint32_t count = 0;
    uint64_t tempAddr;
    bool bTimeout = false;

    MEM_CLR((void *)&patternCmpCmd,sizeof(XorCompareCommand_t));

    patternCmpCmd.addrMode   = cXorLinearAddressMode;
    patternCmpCmd.byteCount  = byteCount;//align byte 4
    patternCmpCmd.blockCount = 1;
    tempAddr = sourceStartAddr;
    patternCmpCmd.address.linear.src1 = destAddr;

    while (tempAddr < sourceEndAddr)
    {
        patternCmpCmd.address.linear.src2 = tempAddr;
        HalXor_StartCompare(&patternCmpCmd);

        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\ncount:%x Xor compared failed @0x%2x%8x with status 0x%8x.\n",
                                        count, (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += (uint64_t)byteCount;

        count++;
    }

    return cEcNoError;
}

Error_t Dram_MemSelfCheck(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount)
{
    #if 0
    XorMemSelfCheckCommand_t memSelfCheck;
    XorBlockFormat_t rdBlkFormat = {0};
    uint32_t count = 0;
    uint64_t tempAddr;
    bool bTimeout = false;

    MEM_CLR((void *) &memSelfCheck, sizeof(XorMemSelfCheckCommand_t));

    memSelfCheck.addrMode = 1;
    memSelfCheck.address.src = startAddr;
    memSelfCheck.isDescramble = 0;
    memSelfCheck.pattern = pattern;
    memSelfCheck.byteCount = byteCount;
    memSelfCheck.scrambleSeed = 0;
    memSelfCheck.blockCount = 1;
    memSelfCheck.rdBlkFormat = rdBlkFormat;

    tempAddr = startAddr;
    while (tempAddr < endAddr)
    {
        memSelfCheck.address.src = tempAddr;
        HalXor_StartMemSelfCheck(&memSelfCheck);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 10000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\ncount:%x Xor self check failed @0x%2x%8x with status 0x%8x.\n",
                                        count, (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += (uint64_t)byteCount;

        count++;
    }
    #endif
    return cEcNoError;
}

Error_t Dram_MemCopy(uint64_t sourceAddr, uint64_t destAddr_start, uint64_t destAddr_end, uint32_t byteCount)
{
    XorCopyCommand_t copyCmd = {0};
    XorBlockFormat_t rdBlkFormat = {0};
    uint64_t tempAddr;
    bool bTimeout = false;

    MEM_CLR((void *)&copyCmd,sizeof(XorCopyCommand_t));

    copyCmd.addrMode = 1;
    copyCmd.address.linear.src = sourceAddr;
    copyCmd.byteCount = byteCount;
    copyCmd.blockCount = 1;

    tempAddr = destAddr_start;
    while (tempAddr < destAddr_end)
    {
        copyCmd.address.linear.dest = tempAddr;

        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%2x%8x with status 0x%8x.\n",
                                           (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += byteCount;
    }
    
    return cEcNoError;
}

Error_t Dram_DynamicGetSize(uint32_t checkCase)
{
    uint32_t address, pattern, byteCount, i, result, count;
    uint64_t addr, endAddr, destSAddr, destEAddr;
    byteCount = (1 * KBYTE);

    Debug_Log(cLogDram, cLogInfo, ("Checking Size:%d MB\n", checkCase));
    
    switch (checkCase)
    {
        case DRAM_32GB_TO_MB_SIZE:
        case DRAM_16GB_TO_MB_SIZE:
        case DRAM_8GB_TO_MB_SIZE:
        {
            count = (checkCase / byteCount) - 3;
            // if(Dram_PatternFill(DRAM_PHYSICAL_PAE_START_ADDRESS, DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t)count * GBYTE), 0, byteCount) != cEcNoError) return 0;
            for (address = FX1_DRAM_TEST_START_ADDRESS; address < FX1_DRAM_TEST_START_ADDRESS + (count * byteCount); address += 4)
            {
                MemWriteU32(address, address);
            }
            
            for ( i = 0; i < count; i++)
            {
                addr = DRAM_PHYSICAL_PAE_START_ADDRESS + ((uint64_t) i * GBYTE);
                endAddr = addr + (uint64_t) byteCount;
                destSAddr = FX1_DRAM_TEST_START_ADDRESS + (uint64_t) (i * byteCount);
                destEAddr = destSAddr + (uint64_t) byteCount;
                if (Dram_MemCopy(destSAddr, addr, endAddr, byteCount) != cEcNoError)    return cEcError;
                if (Dram_PatternFill(destSAddr, destEAddr, 0, byteCount) != cEcNoError) return cEcError;
                if (Dram_MemCopy(addr, destSAddr, destEAddr, byteCount) != cEcNoError)  return cEcError;
            }

            for (address = FX1_DRAM_TEST_START_ADDRESS; address < FX1_DRAM_TEST_START_ADDRESS + (count * byteCount); address += 4)
            {
                result = MemReadU32(address);
                if (address != result) return cEcError;
            }

            return cEcNoError;
            break;
        }
        case DRAM_4GB_TO_MB_SIZE:
        {
            return cEcNoError;
            break;
        }
        default:
            break;
    }
    return cEcNoError;
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

