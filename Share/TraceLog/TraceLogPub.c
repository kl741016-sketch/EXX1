/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogPub.c
//! @brief Public definition for TraceLog module
//!
//=============================================================================

/***********************************************************************************
 *                                                                                  *
 * Dependencies                                                                     *
 *                                                                                  *
 ***********************************************************************************/
#include "TraceLogPub.h"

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
DRAM_SOC_SHARED_DATA TraceLogWinState_t smTraceLogWinState;
DRAM_SOC_SHARED_DATA TraceLogMngInfo_t  smTraceLogMngInfo;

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
// DRAM_CODE
void TraceLogPub_OneTimeInit (void)
{
    smTraceLogMngInfo.state           = TRACELOG_ST_PROGRAMMABLE;
    smTraceLogMngInfo.serialNumber    = 0; /** @note: This value will be over written the latest value in NOR during initialization */
    smTraceLogWinState.recording[0]   = 0;
    smTraceLogWinState.recording[1]   = 0;
    smTraceLogWinState.programming[0] = 0;
    smTraceLogWinState.programming[1] = 0;
}

DRAM_CODE
uint32_t GetWinRecordingState(uint32_t slotId)
{
    return smTraceLogWinState.recording[slotId];
}

DRAM_CODE
uint32_t GetWinProgrammingState(uint32_t slotId)
{
    return smTraceLogWinState.programming[slotId];
}

