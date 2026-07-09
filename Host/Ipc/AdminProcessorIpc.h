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
#include "MemAlloc.h"
#include "ErrorCodes.h"
#include "MessageTypes.h"
#include "HalIpcc.h"
#include "Ipc.h"
#include "NvmeAdminCommands.h"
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
// #define TRIM_BUFFER_SIZE		(8 * KBYTE)

#define EOM_BUFFER_SIZE         (16 * KBYTE)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Admin Processor User Ipc Queue ID type definition
typedef enum
{
    cAdEx_SqAdminStatus,
    cAdHp_SqAdminStatus,                  ///< Map to cIpccQ_Ad2Hp_AdCmd, Admin Core      -> Host protocol Core
    cAdHp_SqIoStatus,                     ///< Map to cIpccQ_Ad2Hp_AdCmd, Admin Core      -> Host protocol Core
    cAdDa0_SqAdminStatus,                 ///< Map to cIpccQ_Ad2D1_AdCmd, Admin Core      -> Data 0 Core
    cAdDa1_SqAdminStatus,                 ///< Map to cIpccQ_Ad2D1_AdCmd, Admin Core      -> Data 1 Core
    cAdLut_SqAdminStatus,                 ///< Map to cIpccQ_Ad2Lut_AdCmd, Admin Core     -> LUT Core
    cAdBuff_SqAdminStatus,
    cAdB0_SqAdminStatus,                  ///< Map to cIpccQ_Ad2B0_AdCmd, Admin Core      -> Backend 0 Core
    cAdB1_SqAdminStatus,                  ///< Map to cIpccQ_Ad2B1_AdCmd, Admin Core      -> Backend 1 Core
    cAdB2_SqAdminStatus,                  ///< Map to cIpccQ_Ad2B2_AdCmd, Admin Core      -> Backend 2 Core
    cAdNumOfAdCmdSqId,
    cAdEx_SqSyncCmd = cAdNumOfAdCmdSqId,  ///< Map to cIpccQ_Ad2Ex_SyncCmd, Admin Core    -> Extra Core
    // Tracelog
    cAdEx_SqTraceLogCmd,                  ///< Map to cIpccQ_Ad2Ex_TraceLogCmd, Admin Core   -> Extra Core
    cAdEx_SqTraceLogFlushShutdown,        ///< Map to cIpccQ_Ad2Ex_TraceLogFlushShutdown, Admin Core -> Extra Core
    cAdEx_SqTraceLogRead,                 ///< Map to cIpccQ_Ad2Ex_TraceLogRead, Admin Core   -> Extra Core
    cAdEx_SqTraceLogActive,               ///< Map to cIpccQ_Ad2Ex_TraceLogActive, Admin Core -> Extra Core
    cAdHp_SqPlpMrk,                       ///< Map to cIpccQ_Ad2Hp_PlpMrk, Admin Core     -> Host protocol Core
    cAdNumOfAllSqId                       ///< End of Ipc Index
} AdIpcSqId_t;

typedef enum
{
    cHp2Ad_CqIoCmd,                        ///< map to cIpccQ_Hp2Ad_IoCmd, Host protocol Core   ->  Admin Core
    cEx2Ad_CqTcgStatus,                    ///< map to cIpccQ_Ex2Ad_TcgCmd, Extra Core          ->  Admin Core
    cEx2Ad_CqAdminStatus,
    cHp2Ad_CqAdminStatus,                  ///< map to cIpccQ_Hp2Ad_AdCmd, Host protocol Core   ->  Admin Core
    cHp2Ad_CqCrDeQueue,                    ///< map to cIpccQ_Hp2Ad_AdCmd, Host protocol Core   ->  Admin Core
    cDa02Ad_CqAdminStatus,                 ///< map to cIpccQ_Hp2Ad_AdCmd, Data 0 Core          ->  Admin Core
    cDa12Ad_CqAdminStatus,                 ///< map to cIpccQ_Hp2Ad_AdCmd, Data 1 Core          ->  Admin Core
    cLut2Ad_CqAdminStatus,                 ///< map to cIpccQ_Lut2Ad_AdCmd, LUT Core            ->  Admin Core
    cBuf2Ad_CqAdminStatus,                 ///< map to cIpccQ_Buffer2Ad_Cpl Buffer core         ->  Admin Core
    cB02Ad_CqAdminStatus,                  ///< map to cIpccQ_B02Ad_AdCmd, Backend 0 Core       ->  Admin Core
    cHpAd_CqLatMonStatus,                 ///< map to cIpccQ_Hp2Ad_LatMonCmd, Host protocol Core ->  Admin Core
    cDa0Ad_CqLatMonStatus,                ///< map to cIpccQ_Da02Ad_LatMonCmd, Host protocol Core ->  Admin Core
    cDa1Ad_CqLatMonStatus,                ///< map to cIpccQ_Da12Ad_LatMonCmd, Host protocol Core ->  Admin Core
    cHpAd_CqMisc,                           ///< map to cIpccQ_B02Ad_AdCmd, Backend 0 Core       ->  Admin Core
    cAdNumOfAdCmdCqId,
    cExAd_CqSyncCmd = cAdNumOfAdCmdCqId,  ///< map to cIpccQ_Ex2Ad_SyncCmd, Extra Core         ->  Admin Core
    cAdNumOfAdReqCqId,

    cHpAd_CqMonCmd = cAdNumOfAdReqCqId,   ///< map to cIpccQ_Hp2Ad_MonCmd, Host protocol Core  ->  Admin Core
    // Tracelog
    cExAd_CqTraceLogFlushShutdown,        ///< Map to cIpccQ_Ex2Ad_TraceLogFlushShutdown, Extra Core -> Admin Core
    cExAd_CqTraceLogRead,                 ///< map to cIpccQ_Ex2Ad_TraceLogRead, Extra Core    ->  Admin Core
    cExAd_CqTraceLogActive,               ///< Map to cIpccQ_Ex2Ad_TraceLogActive, Extra Core -> Admin Core
#if (SUPPORT_READ_ONLY_MODE)
    // Enter read only mode
    cBuf2Ad_CqReadOnlyMode,               ///< Map to cIpccQ_Buffer2Ad_ReadOnly, Buff Core -> Admin Core
#endif
    cAdNumOfAllCqId                       ///< End of Ipc Index
} AdIpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern HalFwQueueMgr64B_t* gAdminIpccSqMgr[cAdNumOfAllSqId];
extern HalFwQueueMgr64B_t* gAdminIpccCqMgr[cAdNumOfAllCqId];


/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void       HostAdmin_InitIpccQueue(void);
Error_t    HostAdmin_SendIpcMessage(AdIpcSqId_t qid, IpcAdminCmdEntry_t* pAdminCmdEntry);
void       HostAdmin_ProcessIpcMessage();
Error_t    HostAdmin_PollingMonMsg(void);
Error_t    HostAdmin_HandleTrimEvent(IPCCHp2Ad_t* pMsg);
//Error_t    HostAdmin_HandleWuncEvent(Msg_t* pMsg);
Error_t    HostAdmin_HandleResetEvent(IPCCHp2Ad_t* pMsg);

void       AdminMon_ProcMonMsg(void);
void       ExtraAdmin_PollingReqMsg(void);
Error_t    AdminExtra_SendBackMiMessage(MsgMi_t* pRespMsg);
DRAM_CODE Error_t HostAdmin_ResendIpccMsg(AdIpcSqId_t qID, HostAdminCmdCtx_t* pCmdCtx);

void HostAdmin_TraceLogMsg(void);
Error_t HostAdmin_SendTraceMsg(uint32_t localQID, void* pMsg, uint32_t size);
