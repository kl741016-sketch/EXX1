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
* @file MonCmdHost.h
*
* @brief Header file for Mon Cmd Host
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
void MonCmdHost_Help(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DispInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_PCIeStatus(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_PCIeInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_CpuLock(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_CpuUnlock(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpDdrData(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpEccErrorCnt(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemEcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

void MonCmdHost_ehsm(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_CmdDramTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

void MonCmdHost_AllocMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_ReadMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_WriteMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_WriteBitsMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_FindMem(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemSet(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemCmp(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemCmpOut(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemFill(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemAllocate(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_MemFree(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if 0
void MonCmdHost_XorCopy(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorSearch(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorBitCount(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorCompare(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorPatternFill(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorGeneral(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XorMemSelfChk(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
void MonCmdHost_PaeMapping(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_PaeEnable(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

void MonCmdHost_ReadSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_EraseSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_EraseAllSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_ProgramSflash(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_EraseMainCode(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_PLL(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XmodemReceive(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_XmodemSend(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DownFirmware(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DwFirmware1Bin(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpDDRMap(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_Reboot(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_Reboot2SafeMode(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_SetSn(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_FwInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_WdtInit(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_Ela(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_ElapsedTime(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
// void MonCmdHost_TestIpcc(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpVersion(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpPerfInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpDataReq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
// void MonCmdHost_TestTempSensor(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_TestVolSensor(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_GenSoftIrq(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_McodEnable(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

void MonCmdHost_KillSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_SyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_DumpSyInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (_PLP_ != PLP_NONE)
void MonCmdHost_PLP(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
void MonCmdHost_PowerDown(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_KillDeviceProperty(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_EditThmlParam(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
void MonCmdHost_UartSwitch(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#if (UNC_TABLE_ENABLE)
void MonCmdHost_DumpUncInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
#if (SUPPORT_NVMEQRWT_WORKAROUND)
void MonCmdHost_DumpIenBmpInfo(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
#endif
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
