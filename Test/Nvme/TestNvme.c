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
* @file TestNvme.c
*
* The Nvme module test routines.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "TestNvme.h"
#include "NvmeCmds.h"
#include "NvmeAbort.h"
#include "HalNvmeBsrm.h"
#include "HalTimer.h"
#include "NvmeSramData.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "Debug.h"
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
static void AbortAliveCmd(uint32_t* pTestCmdAbortBitmap);
static void CheckCmdAbortComplete(uint32_t* pTestCmdAbortBitmap);
static bool IsAllCmdComplete(uint32_t* pTestCmdAbortBitmap);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
extern void NvmeCmd_AdminCmdProcess(void);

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
    @brief  Test Nvme command abort

    @param[in]  testTimeInMs    test duration in millisecond

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void TestNvmeCmdAbort(uint32_t testTimeInMs)
{
    uint32_t delayTimeStep = 0;
    uint32_t* pTestCmdAbortBitmap = NULL;

    // pTestCmdAbortBitmap = (uint32_t*)MEM_AllocBuffer(sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT, 4);
    // MEM_CLR((void*)pTestCmdAbortBitmap, sizeof(uint32_t) * NVME_BITMAP_ENTRY_COUNT);
    return;

    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();

    do
    {
        if (HalTimer_GetElapsedTimeMsec(lastTick) > testTimeInMs)
        {
            while (!IsAllCmdComplete(pTestCmdAbortBitmap))
            {
                CheckCmdAbortComplete(pTestCmdAbortBitmap);
            }
            break;
        }

        AbortAliveCmd(pTestCmdAbortBitmap);
        CheckCmdAbortComplete(pTestCmdAbortBitmap);
        NvmeCmd_AdminCmdProcess();
        //NvmeErrorHandling();
    }
    while (1);

    //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    Debug_Log(cLogHost, cLogInfo, ("Command Abort Test End, test time = %d ms\n",testTimeInMs));
}

//-----------------------------------------------------------------------------
/**
    @brief  Abort a command which is not complete yet

    @param[in]  pTestCmdAbortBitmap     pointer to test command abort bitmap value
    @param[in]  delayTimeStep           The delay time step after a alive(CIABM set) command is
                                        going to abort,each step is 10ms. The delay purpose is to
                                        allow command execute in different phase,such as cmd fetch,
                                        cmd activation and cmd complete

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void AbortAliveCmd(uint32_t* pTestCmdAbortBitmap)
{
    uint32_t aliveCiabm = 0;
    uint32_t abortBitmap = 0;
    uint32_t cmdIndex = 0xFFFFFFFF;
    uint32_t cmdGrpIndex;
    uint32_t index;

    cmdGrpIndex = RANDOM(NVME_BITMAP_ENTRY_COUNT);
    aliveCiabm = HalNvme_BsrmGetCiabm(cmdGrpIndex);

    if (aliveCiabm == 0)
    {
        return;
    }

    abortBitmap = aliveCiabm & (~pTestCmdAbortBitmap[cmdGrpIndex]) ;

    for (index = 0; index < 32; index++)
    {
        if (abortBitmap & BIT(index))
        {
            cmdIndex = index + cmdGrpIndex *32;
            if (HalNvme_BsrmIsCiabmSet(cmdIndex))
            {
                Host_UpdateCmdAbortBitmap(cmdIndex, true);
            }
            else
            {
                abortBitmap &=~BIT(index);
            }
        }
    }

    pTestCmdAbortBitmap[cmdGrpIndex] |= abortBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief  Check Command Abort complete

    @param[in]  pTestCmdAbortBitmap     pointer to test command abort bitmap value

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void CheckCmdAbortComplete(uint32_t* pTestCmdAbortBitmap)
{
    uint32_t cmdIndex;

    for (cmdIndex = 0; cmdIndex < NUMBER_OF_HW_IO_CMD; cmdIndex++)
    {
        if ((BA_TESTB_U32_L2M(pTestCmdAbortBitmap,cmdIndex)) && (!HalNvme_BsrmIsCiabmSet(cmdIndex)))
        {
            Host_UpdateCmdAbortBitmap(cmdIndex, false);
            BA_CLR_U32_L2M(pTestCmdAbortBitmap, cmdIndex);
        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief  Check Command Abort complete

    @param[in]  pTestCmdAbortBitmap     pointer to test command abort bitmap value

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static bool IsAllCmdComplete(uint32_t* pTestCmdAbortBitmap)
{
    bool ret = false;
    uint32_t cmdGrpIndex;

    for (cmdGrpIndex = 0; cmdGrpIndex < NVME_BITMAP_ENTRY_COUNT; cmdGrpIndex++)
    {
        if (pTestCmdAbortBitmap[cmdGrpIndex] != 0)
        {
            break;
        }
    }

    if (cmdGrpIndex == NVME_BITMAP_ENTRY_COUNT)
    {
        ret = true;
    }

    return ret;
}
