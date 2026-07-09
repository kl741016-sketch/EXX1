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
* @file MonCmd.h
*
* @brief Header file for Monitor Cmd Issue.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

typedef enum
{
    cSelfREF = 0,

    cDQ_NDRV,
    cDQ_PDRV,
    cDQ_PTRM,

    cCK_NDRV,
    cCK_PDRV,

    cADR_NDRV,
    cADR_PDRV
}DramSI_t;

typedef enum
{
    cDramQsDly = 0,
    cDramQscDly,
    cDramDllDly,
    cDramDllVref,
    cDramModeVref,
    cDramDQDly
} DramDelay_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void MonCmdExtra_DumpIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_InjectDdrEcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_CmdI2c(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_CmdSmbus(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_Dram_RefreshRate(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_Dram_SI(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_DramDlyTimingCTRL(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_CmdThmlThrottling(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_Led(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_Fde(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_MI(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

void MonCmdExtra_EditThmlParam(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdExtra_DumpTcg(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
