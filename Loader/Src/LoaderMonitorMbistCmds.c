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
* @file Commands.c
*
* The Serial monitor commands handler.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "MemoryMapR8.h"
#include "LoaderMonitor.h"
#include "Debug.h"
#include "MemIo.h"
#include "Mbist.h"
#include "HalMbist.h"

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
static Error_t CmdMbist(uint32_t argc, const uint32_t argv[]);
static void CmdMbistHelp(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// For release, only available command
const tMON_CMD_TBL monCoreCmdList[] =
{
    { 0x00, "MBIST test",   CmdMbist,             1, CmdMbistHelp },                          // 01
    /// EOT
    { 0xFF, "",                               NULL,                           0, NULL }                              // EOT
};

/// MbistLoader command numbers.
const uint32_t cNumberOfCommands = (sizeof(monCoreCmdList) / sizeof(monCoreCmdList[0])) - 1;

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
    @brief  Monitor command handler - MBIST.

    @param[in]  argc        argument count
    @param[in]  argv        argument values

    @return     Error_t     error code
**/
//-----------------------------------------------------------------------------
static Error_t CmdMbist(uint32_t argc, const uint32_t argv[])
{
    MbistIndex_t testId;
    uint32_t* pTestCase;
    Debug_Log(cLogMonitor, cLogInfo,("\n Run MBIST now\n"));
    testId = (MbistIndex_t)argv[0];
    pTestCase = GetTestFunctionBase(testId);
    if (pTestCase == NULL)
    {
        return cEcInvalidParameter;
    }
    HalMbist_Run((MbistTable_t*) pTestCase);
    Debug_Log(cLogMonitor, cLogInfo,("\n MBIST  Test End\n"));
    return cEcNoError;

}

/**
 *  Monitor command handler help - MBIST
 *
 *  @return   nothing
**/
static void CmdMbistHelp(void)
{
    Debug_Log(cLogMonitor, cLogInfo,("MBIST: param[0] = run test pattern\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Cluster0 test param[0] = 0\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Cluster1 test param[0] = 1\n"));
    Debug_Log(cLogMonitor, cLogInfo,("FCT test param[0] = 2\n"));
    Debug_Log(cLogMonitor, cLogInfo,("ECU test param[0] = 3\n"));
    Debug_Log(cLogMonitor, cLogInfo,("NFID_0_7 test param[0] = 4\n"));
    Debug_Log(cLogMonitor, cLogInfo,("NFID_8_15 test param[0] = 5\n"));
    Debug_Log(cLogMonitor, cLogInfo,("PCIeX2 test param[0] = 6\n"));
    Debug_Log(cLogMonitor, cLogInfo,("PCIeX4  test param[0] = 7\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Unit op 1 test param[0] = 8\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Unit op2 ddr test param[0] = 9\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Nvme test param[0] = B\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Maes test param[0] = C\n"));
    Debug_Log(cLogMonitor, cLogInfo,("Due to MbistLoader code run at IDS memory, so we not perform relate IDS MBIST test\n"));
}
