/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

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
void MonCmdBuffer_DumpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdBuffer_DumpIPCC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdBuffer_DumpRuMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdBuffer_DumpGC(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdBuffer_XorDump(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (PLP_SERVICE_TEST)
void MonCmdBuffer_PlpTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
