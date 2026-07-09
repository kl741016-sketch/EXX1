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
* @file DataMsg.h
*
* <Header files of Host Cmd >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Host.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    HCMD_POOL_FREE = 0,
    HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0,
    HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA1,
    HCMD_POOL_WAIT_IPCC_IO_TO_BUFF,
    HCMD_POOL_WAIT_MCOD_INSERT,
    HCMD_POOL_WAIT_MCOD_CHECK,
    HCMD_POOL_WAIT_MCOD_DELETE,
    HCMD_POOL_WAIT_TRIM_DONE,
    HCMD_POOL_WAIT_REWRITE_SEND_IPCC,
    HCMD_POOL_HOST_COUNT,
    HCMD_POOL_MISC_FREE = HCMD_POOL_HOST_COUNT,
    HCMD_POOL_MISC_WAIT_PROC,
    HCMD_POOL_MISC_WORKLOADLOG,
    HCMD_POOL_COUNT,
} tHCMD_POOL;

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
typedef struct
{
    uint8_t              reset :1;
    uint8_t              rsrv  :7;
    uint8_t              fid[MAX_SUPPORT_FUNCTION];
} HostResetEvent_t;


typedef struct
{
    HostCmd_t*            head[HCMD_POOL_COUNT];
    HostCmd_t*            tail[HCMD_POOL_COUNT];
    volatile uint32_t     cmdCnt[HCMD_POOL_COUNT];
    volatile uint32_t     mcodCnt;
    volatile uint32_t     mcodInsertCnt;
    volatile uint32_t     mcodDeleteCnt;
    volatile uint32_t     miscReqBmp;
    HostResetEvent_t      resetEvent;
} tHCMD_INFO;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern tHCMD_INFO gHostCmdInfo;

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
       void       Host_CmdInitQueue(void);
extern uint32_t   HostCmd_FastPeek(tHCMD_POOL pool);
extern void       HostCmd_PushTail(tHCMD_POOL pool, HostCmd_t* pHcmdQ);
extern void       HostCmd_PushHead(tHCMD_POOL pool, HostCmd_t* pHcmdQ);
extern HostCmd_t* HostCmd_PopHead(tHCMD_POOL pool);
extern void       HostCmd_DumpInfo(uint32_t level);
extern HostCmd_t* HostCmd_PopSpecific(tHCMD_POOL pool, HostCmd_t* pHcmdQ);
extern uint32_t   HostCmd_Exist(tHCMD_POOL pool, HostCmd_t* pHcmdQ);
