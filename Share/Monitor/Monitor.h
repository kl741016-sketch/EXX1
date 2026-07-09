// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
*
* @file Monitor.h
*
* @brief Header file for Serial montior.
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
/// @brief  Monitor command handler function proto-type
typedef void  (*MonCmdFunc_t)(Cstr_t , uint32_t, uint32_t*);

/// @brief  Monitor command decoding table
typedef struct
{
    char* cmdStr;           ///< command string
    char* helpStr;          ///< command help string
    char* usageStr;         ///< command usage string
    uint8_t minArgc;        ///< minimum argument count
    uint8_t autoDec;        ///< automatic decode argument (number only)
    uint8_t exeTimePrint;   ///< print command execution time
    MonCmdFunc_t pFunc;     ///< function pointer to service command
} MonCmdTbl_t;

/// @brief  Monitor command Op code definition
typedef enum
{
    cMonCmdOpcNvmeCmb = 0,                       ///< NVMe CMB
    cMonCmdOpcNvmePmr,                           ///< NVMe PMR
    cMonCmdOpcMcod,                              ///< MCOD
    cMonCmdOpcFctActNvme,                        ///< FCT Activate Nvme
    cMonCmdOpcMultiChunk,                        ///< Multi-Chunk
    cMonCmdOpcNsMgr,                             ///< NS MGR
    cMonCmdOpcSriov,                             ///< SRIOV
    cMonCmdOpcSqPause,                           ///<SubmissionQueue Pause
    cMonCmdOpcMultiPf,                           ///< Multi-Pf
    cMonCmdOpcCmdAbort,                          ///< Command Abort
    cMonCmdOpcDumpFwInfo,                        ///< Dump FW Debug Information
    cMonCmdOpcDumpFidTbl,                        ///< Dump FUNCTION ID Table content
    cMonCmdOpcConsistentCmpl,                    ///< consistent completion latency threshold
    cMonCmdOpcAcpDma,                            ///< ACP-DMA
    cMonCmdOpcNvmeDstrd,                         ///< NVMe Doorbell Stride
    cMonCmdOpcTaa,                               ///< Taa
    cMonCmdOpcWamc,                              ///< SOC_WORKAROUND_MC_SINGLE_AU_ISSUE_SSDD21548
    cMonCmdOpcLc,                                ///< Large command
    cMonCmdOpcFwiaAccessBsrm,                    ///< Fwia Access Bsrm
    cMonCmdOpcXor,                               ///< Multi-Core Access XOR
    cMonCmdOpcTimer,                             ///< Timer
    cMonCmdOpNum
} MonCmdOpcode;

typedef enum
{
  cHostDumpBasicInfo = 1,
  cHostDumpTotalInfo,
  cHostDumpKernal,
  cHostDumpHalNvme,
  cHostDumpCoreTcm,
  cHostDumpHalNvmeQst,
  cHostDumpInitBitMap,
  cHostDumpPCIeDbgInfo,
  cHostMaxDumpCount,
} HostDumpInfo_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-timie initialization of monitor component.
             - bind monitor command table.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Monitor command serivce loop.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_Task(void);

//-----------------------------------------------------------------------------
/**
    @brief  Register monitor commands.

    @param[in]  pCmdTable   command table pointer to register

    @return     Error_t     error code  (cEcError if command registration failed)
**/
//-----------------------------------------------------------------------------
Error_t Monitor_RegisterCmdList(const MonCmdTbl_t* pCmdTable);

//-----------------------------------------------------------------------------
/**
    @brief  Print list of commands and usage.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_PrintCmdList(void);

//-----------------------------------------------------------------------------
/**
    @brief  Print a monitor prompt "MON>".

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_PrintPrompt(void);

//-----------------------------------------------------------------------------
/**
    @brief  Execute a monitor command.

    @param[in]  pCmdStr     command string buffer pointer

    @return     Error_t     error code
**/
//-----------------------------------------------------------------------------
Error_t Monitor_ExecuteCmd(Cstr_t pCmdStr);

//-----------------------------------------------------------------------------
/**
    @brief  UART data receive interrupt service routine.\n
            Put user input character to command line buffer and echo back.\n
            Don't get character from Rx FIFO if command is pending.\n

    @param[in]  irqId   Irq ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_UartRxIsr(uint32_t irqId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
