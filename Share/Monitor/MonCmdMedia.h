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
* @file MonCmdMedia.h
*
* @brief Header file for Mon Cmd Media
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
#if (XOR_SUPPORT_CQ == TRUE)
#include "Xor.h"
#include "TestXor.h"
#endif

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

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
void MonCmdMedia_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_DirectAccess(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_DumpFctInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_DumpFioJob(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_DumpFioFcl(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_EccScan(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (XOR_SUPPORT_CQ == TRUE)
void MonCmdMedia_XorTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_XorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_MdaDecryptXorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
void MonCmdMedia_SoftIpcTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_Suspend(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_DrrDumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdMedia_FctPowerCredit(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (NPD_FEATURE_ENABLE)
void MonCmdMedia_NpdInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
void MonCmdMedia_SchDumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
