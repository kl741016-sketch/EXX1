// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
*
* @file DramEccTraining.c
*
* The Dram Ecc training APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalCpu.h"
#include "DramEccTraining.h"
#include "HalDramTrainTest.h"
#include "HalDramWriteLeveling.h"
#include "HalDramDqcSweep.h"
#include "HalDram.h"
#include "MemoryMapR8.h"
#include "HalXor.h"
#include "Debug.h"
#include "MemIo.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define DDR_TEST_ADDR (0x21000000)
#define DDR_TEST_SIZE (0x10000)
#define DDR_SWEEP_PREFILL_SIZE (0x80000000)
#define DDR_WR_PREFILL_SIZE (0x800000)

#define DLL_PHSEL_START (0x00)
#define DLL_PHSEL_END (0x3F)
#define DLL_PHSEL_STEP (0x2)
#define DLL_PHSEL_COUNT (((DLL_PHSEL_END - DLL_PHSEL_START) + 1) / DLL_PHSEL_STEP)
#define VREF_COUNT (0x1)

#define DQC_DELAY_START (0x00)
#define DQC_DELAY_END (0x7F)
#define DQC_DELAY_STEP (0x1)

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
static void SweepDll1D(DllSweepEdge_t edge, uint32_t byte);
static void SaveOriginalPhselVal(void);
static void RestoreOriginalPhselVal(void);
static void SaveDqQs(void);
static void RestoreDqDs(void);
static uint32_t Random64EccWriteRead(uint32_t startAdd, uint32_t endAdd);
static uint32_t WindowLogicHorizontal(uint32_t byte, uint32_t rowNum, uint32_t colNum, uint32_t dq);
static void WindowLogicVerticalEcc(uint32_t byte, uint32_t rowNum);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static uint32_t origPhsel0[MAX_BYTES + 1];
static uint32_t origPhsel1[MAX_BYTES + 1];

//static uint32_t vrefDllArr[81][36]; //4 extra elements to hold row, col_start, col_end, windowSize
static uint32_t vrefDllArr[VREF_COUNT][DLL_PHSEL_COUNT];

static uint32_t dqDqcDllArr[DQC_DELAY_END + 1];
static uint32_t windowDllMid[MAX_BYTES + 1] = {0};
static uint32_t windowVrefVal[MAX_BYTES + 1] = {0};
static uint32_t eccDqDqcCent;

//To save and restore DQ/DQC/QS/QSC
static uint32_t origQs[4];
static uint32_t origDqDqc[MAX_BYTES + 1][4];
static uint32_t origDm[MAX_BYTES + 1];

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
    @brief  DDR Dll-Dq-Dqc training.

    @param[in]  edge        edge of training(positive, negative or both).
    @param[in]  byte        byte lane of selected the DQ bus.

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t Dram_DllDqDqcSweepEcc(DllSweepEdge_t edge, uint32_t byte)
{
    uint32_t dq = 0;
    uint32_t dqc = 0, i;
    uint32_t flag = 0, offset = 0x10, tick = DQC_DELAY_STEP, startDqc;

    #if (_DRAM_SIZE_ == 32768)
    startDqc = 0;
    #else
    startDqc = 10;
    #endif

    //enable ECC but disable interrupt
    HalDram_EnableEcc(cDramEccEnableSecDec, false, false);
    HalDram_EnableEccScrub(true);

    Debug_Log(cLogDram, cLogInfo, ("Dram ECC prefill start...\n"));
    Dram_EccPreFill(DIRECT_DRAM_ADDR, DIRECT_DRAM_ADDR + DDR_SWEEP_PREFILL_SIZE, 0);
    // Dram_EccZeroFill(DIRECT_DRAM_ADDR, DIRECT_DRAM_ADDR + DDR_SWEEP_PREFILL_SIZE, 0);
    Debug_Log(cLogDram, cLogInfo, ("Dram ECC prefill end\n"));

    Debug_Log(cLogDram, cLogInfo, ("Sweeping X Axis DLL, Y Axis Dq_Dqc\n"));

    SaveOriginalPhselVal();
    SaveDqQs();

    for (dqc = 0; dqc <= DQC_DELAY_END; dqc += 1)
    {
        dqDqcDllArr[dqc] = 0;
    }

    for (dqc = startDqc; dqc <= DQC_DELAY_END; dqc += tick)
    {
        dq = dqc;
        //set dq
        HalDram_SetDq(byte, dq);
        //set dqc
        HalDram_SetDqc(byte, dqc);
        //sweep diagonal for byteline 8
        SweepDll1D(edge, byte);

        if (WindowLogicHorizontal(byte, 1u, DLL_PHSEL_END / 2, dq) == 0)
        {
            if (flag == 1) break;
        }
        else
        {
            if (flag == 0)
            {
                for (i = dqc; i <= dqc + offset; i += 1)
                {
                    dqDqcDllArr[i] = 1;
                }
                dqc += offset;

                flag = 1;
            }
        }

        dqDqcDllArr[dqc] = windowDllMid[byte] * 2;
    }

    // for (dqc = 0; dqc <= DQC_DELAY_END; dqc += DQC_DELAY_STEP)
    // {
        //print the content of dqDqcDllArr
    //     Debug_Log(cLogDram, cLogInfo, ("dqDqcDllArr[%d] = %d\n", dqc, dqDqcDllArr[dqc]));
    // }

    WindowLogicVerticalEcc(byte, (DQC_DELAY_END + 1));

    //set dq
    HalDram_SetDq(byte, eccDqDqcCent);
    //set dqc
    HalDram_SetDqc(byte, eccDqDqcCent);
    //set dll, this api has include post set dll
    SweepDll1D(edge, byte);
    WindowLogicHorizontal(byte, 1u, DLL_PHSEL_END / 2, dq);

    dqDqcDllArr[eccDqDqcCent] = windowDllMid[byte] * 2;
    HalDram_SetDll(byte, dqDqcDllArr[eccDqDqcCent], dqDqcDllArr[eccDqDqcCent]);

    HalDram_ResetEcc(true);
    //enable ECC interrupt
    HalDram_EnableEcc(cDramEccEnableSecDec, true, true);

    if ((eccDqDqcCent == 0) | (dqDqcDllArr[eccDqDqcCent] == 0))
    {
        Debug_Log(cLogDram, cLogInfo, ("ECC Tuning Failed, disabling ECC\n"));
        HalDram_EnableEcc(cDramEccDisable, false, false);
        Debug_Log(cLogDram, cLogInfo, ("Restore Dll phase\n"));
        RestoreOriginalPhselVal();
        Debug_Log(cLogDram, cLogInfo, ("Restore Dq Dqc Qs\n"));
        RestoreDqDs();

        return cEcError;//ECC Tuning Failed
    }

    Debug_Log(cLogDram, cLogInfo, ("ECC Tuning Passed, Window Found\n"));

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  DDR Ecc prefill.

    @param[in]  startAddr   start address to fill.
    @param[in]  endAddr     end address.
    @param[in]  pattn       the data pattern to fill.

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t Dram_EccPreFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern)
{
    const uint32_t pattnArraySize = 1024;       /// Pattern buffer size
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
        Debug_Log(cLogDram, cLogInfo, ("\nPrefill memory size should be aligned to %d bytes\n", pattnArraySize));
        return cEcError;
    }

    for (uint32_t i = 0; i < pattnArraySize / sizeof(uint32_t); i++)
    {
        pattnArray[i] = pattern;
    }

    //Debug_Log(cLogDram, cLogInfo, ("Writing pattern 0x%8x ...\n", pattn));

    copyCmd.addrMode = 1;
    copyCmd.address.linear.src = HalCpu_GetAxiAddr((uint64_t) pattnArray);
    copyCmd.byteCount = pattnArraySize;
    copyCmd.blockCount = 1;

    tempAddr = startAddr;
    while (tempAddr < endAddr)
    {
        copyCmd.address.linear.dest = tempAddr;

        HalXor_StartCopy(&copyCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\nXor copy failed @0x%2x%8x with status 0x%8x.\n",
                                           (uint32_t) (tempAddr >> 32), (uint32_t) tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += pattnArraySize;
    }

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Save the original value of phsel0 and phsel1 for future use, to write-back.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void SaveOriginalPhselVal(void)
{
    uint8_t byte;

    for (byte = 0; byte < (MAX_BYTES + 1); byte++)
    {
        HalDram_GetDll(byte, &origPhsel0[byte], &origPhsel1[byte]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore the original value of phsel0 and phsel1.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void RestoreOriginalPhselVal(void)
{
    uint8_t byte;

    for (byte = 0; byte < (MAX_BYTES + 1); byte++)
    {
        HalDram_SetDll(byte, origPhsel0[byte], origPhsel1[byte]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Save the original value of Dq and Qs for future use, to write-back.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void SaveDqQs(void)
{
    uint8_t byte = 0;
    uint32_t dq = 0;
    uint32_t dqc = 0;

    for (byte = 0; byte < (MAX_BYTES + 1); byte++)
    {
        HalDram_SaveDqcDmReg(byte, origDqDqc[byte], &origDm[byte]);
        Debug_Log(cLogDram, cLogInfo, ("origDqDqc[%d][0] = %x\n", byte, origDqDqc[byte][0]));
        Debug_Log(cLogDram, cLogInfo, ("origDqDqc[%d][1] = %x\n", byte, origDqDqc[byte][1]));
        Debug_Log(cLogDram, cLogInfo, ("origDqDqc[%d][2] = %x\n", byte, origDqDqc[byte][2]));
        Debug_Log(cLogDram, cLogInfo, ("origDqDqc[%d][3] = %x\n", byte, origDqDqc[byte][3]));
        Debug_Log(cLogDram, cLogInfo, ("origDm[%d] = %x\n", byte, origDm[byte]));
    }

    HalDram_SaveDqsReg(origQs);
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore the original value of Dq and Qs.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void RestoreDqDs(void)
{
    uint8_t byte;

    for (byte = 0; byte < (MAX_BYTES + 1); byte++)
    {
        HalDram_RestoreDqcDmReg(byte, origDqDqc[byte], origDm[byte]);
    }

    HalDram_RestoreDqsReg(origQs);
}

//-----------------------------------------------------------------------------
/**
    @brief  ECC error count test in random 64 bit write read.

    @param[in]  startAdd  DRAM ecc test start address
    @param[in]  endAdd    DRAM ecc test end address

    @return     uint32_t  return error count
**/
//-----------------------------------------------------------------------------
static uint32_t Random64EccWriteRead(uint32_t startAdd, uint32_t endAdd)
{
    uint64_t* waddr;
    uint64_t wdata = 0;
    //must be volatile to make sure the read action to be done
    volatile uint64_t rdata = 0;
    uint32_t errorCount = 0;
    DramEccInfo_t eccCorErrInfo;
    DramEccInfo_t eccUCorErrInfo;

    //clear error count
    HalDram_ResetEcc(true);
    //only prefill some of the memory
    Dram_EccPreFill((uint64_t) DDR_TEST_ADDR, (uint64_t) (DDR_TEST_ADDR + DDR_WR_PREFILL_SIZE), 0u);

    for (waddr = (uint64_t*) startAdd; waddr < (uint64_t*) endAdd; waddr++)
    {
        wdata =  (((uint64_t) RAND() << 32) | RAND());
        *waddr = wdata;
    }

    for (waddr = (uint64_t*) startAdd; waddr < (uint64_t*) endAdd; waddr++)
    {
        rdata = *waddr;

        HalDram_GetEccErrorInfo(true, &eccCorErrInfo, FALSE);
        HalDram_GetEccErrorInfo(false, &eccUCorErrInfo, FALSE);
        errorCount = ((uint32_t) (eccUCorErrInfo.unCorrect.errCnt << 16) | eccCorErrInfo.correct.errCnt);
        if ((eccCorErrInfo.correct.errCnt) || (eccUCorErrInfo.unCorrect.errCnt))
        {
            // Debug_Log(cLogDram, cLogInfo, ("ecc error found, ecc error cnt = %x, rdata = %x\n", errorCount, rdata));
            return errorCount;
        }
    }

    // Debug_Log(cLogDram, cLogInfo, ("no ecc error, ecc error cnt = %x\n", errorCount));
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief  Sweep Dll phase with ECC test.

    @param[in]  edge  DLL sweeping edge
    @param[in]  byte  byte lane selection to sweep DLL

    @return     void
**/
//-----------------------------------------------------------------------------
static void SweepDll1D(DllSweepEdge_t edge, uint32_t byte)
{
    uint32_t phsel0;
    uint32_t phsel1;
    uint32_t testErr;
    uint32_t row = 0;
    uint32_t col = 0;

    if (edge == cDllSweepPositive)
    {
        for (phsel0 = DLL_PHSEL_START; phsel0 <= DLL_PHSEL_END; phsel0 += DLL_PHSEL_STEP)
        {
            HalDram_SetDll(byte, phsel0, origPhsel1[byte]);

            testErr = Random64EccWriteRead((uint32_t)DDR_TEST_ADDR, (uint32_t)(DDR_TEST_ADDR + DDR_TEST_SIZE));

            if (testErr > 0)
            {
                vrefDllArr[row][col] = 1;
            }
            else
            {
                vrefDllArr[row][col] = 0;
            }
            col++;
        }
    }
    else if (edge == cDllSweepNegative)
    {
        for (phsel1 = DLL_PHSEL_START; phsel1 <= DLL_PHSEL_END; phsel1 += DLL_PHSEL_STEP)
        {
            HalDram_SetDll(byte, origPhsel0[byte], phsel1);

            testErr = Random64EccWriteRead((uint32_t) DDR_TEST_ADDR, (uint32_t) (DDR_TEST_ADDR + DDR_TEST_SIZE));

            if (testErr > 0)
            {
                vrefDllArr[row][col] = 1;
            }
            else
            {
                vrefDllArr[row][col] = 0;
            }
            col++;
        }
    }
    else
    {
        for (phsel0 = DLL_PHSEL_START, phsel1 = DLL_PHSEL_START; phsel0 <= DLL_PHSEL_END; phsel0 += DLL_PHSEL_STEP, phsel1 += DLL_PHSEL_STEP)
        {
            HalDram_SetDll(byte, phsel0, phsel1);

            testErr = Random64EccWriteRead((uint32_t) DDR_TEST_ADDR, (uint32_t) (DDR_TEST_ADDR + DDR_TEST_SIZE));

            if (testErr > 0)
            {
                vrefDllArr[row][col] = 1;
            }
            else
            {
                vrefDllArr[row][col] = 0;
            }
            col++;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Find the largest Dll horizontal window in each VREF row.

    @param[in]  byte     Bytelane to store
    @param[in]  rowNum  Total row number which need to sweep
    @param[in]  colNum  Total column number in horizontal need to sweep

    @return     void
**/
//-----------------------------------------------------------------------------
static uint32_t WindowLogicHorizontal(uint32_t byte, uint32_t rowNum, uint32_t colNum, uint32_t dq)
{
    uint32_t row;
    uint32_t col;
    uint32_t passCellCount = 0;
    uint32_t windowStartCol = 0;
    uint32_t windowSize = 0;
    uint32_t windowInit = 0;
    uint32_t largestWindowRow = 0;
    uint32_t largestWindowStartCol = 0;
    uint32_t largestWindowSize = 0;
    double percent = 0.5;

    for (row = 0; row < rowNum; row++)
    {
        windowStartCol = 0;
        windowSize = 0;
        windowInit = 0;

        for (col = 0; col < colNum; col++)
        {
            if (vrefDllArr[row][col] == 0)  //No Pattern Failures
            {
                if (windowInit == 0)
                {
                    windowStartCol = col;
                    windowInit = 1;
                }
                windowSize++;
                passCellCount++;
            }
        }

        if (windowSize > largestWindowSize)
        {
            largestWindowRow = row;
            largestWindowStartCol = windowStartCol;
            largestWindowSize = windowSize;
        }
    }

    Debug_Log(cLogDram, cLogInfo, ("Row = %d Col_start = %d Col_end = %d H_Size = %d\n", largestWindowRow, largestWindowStartCol, largestWindowStartCol + largestWindowSize - 1, largestWindowSize));
    Debug_Log(cLogDram, cLogInfo, ("Horizontal Pass Cell Count = %d\n", passCellCount));

    windowVrefVal[byte] = largestWindowRow;
    windowDllMid[byte] = largestWindowStartCol + (uint32_t)(largestWindowSize * percent);

    return passCellCount;
}

//-----------------------------------------------------------------------------
/**
    @brief  Find the largest Dq-Dqc vertical window

    @param[in]  byte     Bytelane to store
    @param[in]  rowNum  Total Dq-Dqc number need to sweep

    @return     void
**/
//-----------------------------------------------------------------------------
static void WindowLogicVerticalEcc(uint32_t byte, uint32_t rowNum)
{
    uint32_t row;
    uint32_t windowStartRow = 0;
    uint32_t windowSize = 0;
    uint32_t windowInit = 0;
    uint32_t largestWindow = 0;
    uint32_t largestWindowStartRow = 0;

    for (row = 0; row < rowNum; row ++)
    {
        if (dqDqcDllArr[row] != 0)  //Center DLL Window Found
        {
            if (windowInit == 0)
            {
                windowStartRow = row;
                windowInit = 1;
            }
            windowSize++;
        }
        else
        {
            windowInit = 0;
            windowSize = 0;
        }

        if (windowSize > largestWindow)
        {
            largestWindow = windowSize;
            largestWindowStartRow = windowStartRow;
        }
    }

    eccDqDqcCent = largestWindowStartRow + largestWindow / 2;
    Debug_Log(cLogDram, cLogInfo, ("Largest Window Start Row = 0x%2x\n", largestWindowStartRow));
    Debug_Log(cLogDram, cLogInfo, ("Largest Window = 0x%2x\n", largestWindow));
    Debug_Log(cLogDram, cLogInfo, ("eccDqDqcCent = 0x%2x\n", eccDqDqcCent));
}
