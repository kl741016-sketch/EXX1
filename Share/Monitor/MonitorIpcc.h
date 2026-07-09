// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file MediaIpc.h
*
* <Header files of Media IPC >
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalIpcc.h"
#include "Ipc.h"
#include "MemAlloc.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
// //@Brief BE core0 IPC Submission Queue, DO NOT change the order
typedef enum
{
    /// BE core0 -> admin Core
    cBeC0IpcToAdmin,     ///< Map to cIpcBe0ToAdminCmdQueue, Backend Core0 -> admin Core

     /// BE core0 -> Protocol Core
    cBeC0IpcToPp,        ///< Map to cIpcBe0ToPpCmdQueue, Backend Core0 -> protocol core
    cBeC0IpcToDp0,       ///< Map to cIpcBe0ToPpCmdQueue, Backend Core0 -> Data processor core 0
    cBeC0IpcToDp1,       ///< Map to cIpcBe0ToPpCmdQueue, Backend Core0 -> Data processor core 1

    cNumberOfBe0IpcSqId
} MonitorIpcSqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern HalFwQueueMgr64B_t* gMonitorIpccSqMgr[cNumberOfBe0IpcSqId];

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Monitor module allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Monitor_IpcInitQueue(void);

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdMcod(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdNsMgr(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc from monitor module to protocol core

    @param[in]  pCmdStr                 command string buffer pointer
    @param[in]  pEntry                  argument count
    @param[in]  size                    argument values list pointer
                                        argv[0] : operation
    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
void CmdSriov(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);

/**
 *  @brief Monitor command handler - NVMETEST
 *
 *  @param[in]  pCmdStr     command string buffer pointer
 *  @param[in]  argc        argument count
 *  @param[in]  argv        argument values list pointer
 *                          argv[0] : operation
 *                          argv[1] : parameter
 */
void CmdNvmeTest(Cstr_t pCmdStr, uint32_t argc, uint32_t argv[]);
