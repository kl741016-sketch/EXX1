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
* @file MonCmdEngine.h
*
* @brief Header file for Mon Cmd Engine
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

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
void MonCmdEngi_DumpFtl(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdEngi_L2PLookUp(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdEngi_DumpFioReq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdEngi_DumpCache(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdData1_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdEngi_TestTaa(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_KillSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_SyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
