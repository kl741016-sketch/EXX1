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
* @file MonCmdFtl.h
*
* @brief Header file for Mon Cmd Ftl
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
void MonCmdLut_DumpFtlInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdLut_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdLut_DumpIPCC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (XOR_SUPPORT_CQ == TRUE)
void MonCmdLut_XorTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdLut_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
void MonCmdLut_DumpRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdLut_DumpMiniRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdLut_DataDbg(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (ENABLE_GC == TRUE)&&(CHK_FW_TYPE(FW_NORMAL))
void MonCmdLut_DumpGC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
#if (PLP_SERVICE_TEST)
void MonCmdLut_QuickSort(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
#if (NPD_FEATURE_ENABLE)
void MonCmdLut_NpdInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
void MonCmdLut_DebugAction(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
