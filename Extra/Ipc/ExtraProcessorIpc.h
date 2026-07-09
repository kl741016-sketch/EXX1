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
* @file ExtraProcessorIpc.h
*
* <Header files of Extra Processor IPC >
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

#include "MessageTypes.h"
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
/// Protocol Processor User Ipc Queue ID type definition
typedef enum
{
    cExAd_SqAdCmd,                      ///< Map to cIpccQ_ExAd_SqAdCmd   , Extra Core    -> Admin Core
    cExHp_SqTcgCmd,                     ///< Map to cIpccQ_Ex2Hp_SqTcgCmd , Extra Core    -> Host Protocol Core
    // TCG
    cExAd_SqTcgCmd,                     ///< Map to cExAd_SqTcgCmd        , Extra Core    -> Admin Core
    // Sync
    cExHp_SqSyncCmd,                    ///< Map to cIpccQ_Ex2Hp_SyncCmd  , Extra Core    -> Host Protocol Core
    cExDa0_SqSyncCmd,                   ///< Map to cIpccQ_Ex2Eg_SyncCmd  , Extra Core    -> Data0 Core
    cExDa1_SqSyncCmd,                   ///< Map to cIpccQ_Ex2Eg_SyncCmd  , Extra Core    -> Data1 Core
    cExB0_SqSyncCmd,                    ///< Map to cIpccQ_Ex2B0_SyncCmd  , Extra Core    -> Backend Core Zero
    cExB1_SqSyncCmd,                    ///< Map to cIpccQ_Ex2B1_SyncCmd  , Extra Core    -> Backend Core One
    cExB2_SqSyncCmd,                    ///< Map to cIpccQ_Ex2B2_SyncCmd  , Extra Core    -> Backend Core Two
    cExAd_SqSyncCmd,                    ///< Map to cIpccQ_Ex2Ad_SyncCmd  , Extra Core    -> Admin Core
    cExLut_SqSyncCmd,                   ///< Map to cIpccQ_Ex2Lut_SqAdCmd , Extra Core    -> Lut Core
    cEx2Buffer_SqSyncCmd,               ///< Map to cIpccQ_Ex2Buffer_SyncCmd, Extra Core  -> Buffer Core

    // Work load log
    cExLut_SqWllCmd,                    ///< Map to cIpccQ_Ex2Lut_WllCmd  , Extra Core    -> Lut Core

    // Tracelog
    cExEx_SqTraceLogCmd,                ///< Map to cIpccQ_Ex2Ex_TraceLogCmd  , Extra Core    -> Extra Core
    cExAd_SqTraceLogFlushShutdown,      ///< Map to cIpccQ_Ex2Ad_TraceLogFlushShutdown  , Extra Core    -> Admin Protocol Core
    cExAd_SqTraceLogRead,               ///< Map to cIpccQ_Ex2Ad_TraceLogRead  , Extra Core    -> Admin Core
    cExAd_SqTraceLogActive,             ///< Map to cIpccQ_Ex2Ad_TraceLogActive  , Extra Core    -> Admin Protocol Core
    cExB0_SqTraceLogNandAccess,         ///< Map to cIpccQ_Ex2B0_TraceLogNandAccess , Extra Core    -> Backend Core Zero
    cExB1_SqTraceLogNandAccess,         ///< Map to cIpccQ_Ex2B1_TraceLogNandAccess  , Extra Core    -> Backend Core One
    cExB2_SqTraceLogNandAccess,         ///< Map to cIpccQ_Ex2B2_TraceLogNandAccess  , Extra Core    -> Backend Core Two

    cExHp_SqPlpMrk,                     ///< Map to cIpccQ_Ex2Hp_PlpMrk   , Extra Core    -> Host Protocol Core
    cExNumberOfSqId                     ///< End of Ipc Index
} EgIpcSqId_t;

typedef enum
{
    cAdEx_CqAdCmd,                      ///< Map to cIpccQ_AdEx_CqAdCmd   , Admin Core           -> Extra Core,
    cHpEx_CqSyncCmd,                    ///< Map to cIpccQ_Hp2Ex_SyncCmd  , Host Protocol Core   -> Extra Core
    cDa0Ex_CqSyncCmd,                   ///< Map to cIpccQ_Da02Ex_SyncCmd , Data0 Core           -> Extra Core
    cDa1Ex_CqSyncCmd,                   ///< Map to cIpccQ_Da12Ex_SyncCmd , Data1 Core           -> Extra Core
    cB0Ex_CqSyncCmd,                    ///< Map to cIpccQ_B02Ex_SyncCmd  , Backend Core Zero    -> Extra Core
    cB1Ex_CqSyncCmd,                    ///< Map to cIpccQ_B12Ex_SyncCmd  , Backend Core One     -> Extra Core
    cB2Ex_CqSyncCmd,                    ///< Map to cIpccQ_B22Ex_SyncCmd  , Backend Core Two     -> Extra Core
    cAdEx_CqSyncCmd,                    ///< Map to cIpccQ_Ad2Ex_SyncCmd  , Admin Core           -> Extra Core
    cLutEx_CqSyncCmd,                   ///< Map to cIpccQ_LutEx_SyncCmd  , Lut Core             -> Extra Core
    cHpEx_Misc,                         ///< Map to cIpccQ_Ad2Ex_SyncCmd  , Admin Core           -> Extra Core
    // Monitor
    cHpEx_CqMonCmd,                     ///< Map to cIpccQ_Hp2Ex_MonCmd   , Host Protocol Core   -> Extra Core

    // Tracelog
    // Changing the order of the following will affect processing
    cHpEx_CqTraceLogCmd,                ///< Map to cIpccQ_HpEx_TraceLogCmd  , Host Protocol Core   -> Extra Core
    cDa0Ex_CqTraceLogCmd,               ///< Map to cIpccQ_Da0Ex_TraceLogCmd , Data0 Core           -> Extra Core
    cBufferEx_CqTraceLogCmd,            ///< Map to cIpccQ_BufferEx_TraceLogCmd , Buffer Core       -> Extra Core
    cDa1Ex_CqTraceLogCmd,               ///< Map to cIpccQ_Da1Ex_TraceLogCmd , Data1 Core           -> Extra Core
    cB0Ex_CqTraceLogCmd,                ///< Map to cIpccQ_B0Ex_TraceLogCmd  , Backend Core Zero    -> Extra Core
    cB1Ex_CqTraceLogCmd,                ///< Map to cIpccQ_B1Ex_TraceLogCmd  , Backend Core One     -> Extra Core
    cLutEx_CqTraceLogCmd,               ///< Map to cIpccQ_LutEx_TraceLogCmd  , Lut Core            -> Extra Core
    cB2Ex_CqTraceLogCmd,                ///< Map to cIpccQ_B2Ex_TraceLogCmd  , Backend Core Two     -> Extra Core
    cAdEx_CqTraceLogCmd,                ///< Map to cIpccQ_AdEx_TraceLogCmd  , Admin Core           -> Extra Core
    cExEx_CqTraceLogCmd,                ///< Map to cIpccQ_ExEx_TraceLogCmd  , Extra Core           -> Extra Core
    cAdEx_CqTraceLogFlushShutdown,      ///< Map to cIpccQ_AdEx_TraceLogFlushShutdown  , Admin Core   -> Extra Core
    cAdEx_CqTraceLogRead,               ///< Map to cIpccQ_AdEx_TraceLogRead  , Admin Core           -> Extra Core
    cAdEx_CqTraceLogActive,             ///< Map to cIpccQ_Ad2Ex_TraceLogActive  , Admin Core   -> Extra Core
    cB0Ex_CqTraceLogNandAccess,         ///< Map to cIpccQ_B0Ex_TraceLogNandAccess  , Backend Core Zero    -> Extra Core
    cB1Ex_CqTraceLogNandAccess,         ///< Map to cIpccQ_B0Ex_TraceLogNandAccess  , Backend Core Zero    -> Extra Core
    cB2Ex_CqTraceLogNandAccess,         ///< Map to cIpccQ_B0Ex_TraceLogNandAccess  , Backend Core Zero    -> Extra Core

    cExNumberOfCqId                     ///< End of Ipc Index
} EgIpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern IpccQueueMgr_t gLocalQueueMgr;

extern HalFwQueueMgr64B_t* gExIpccSqMgr[];
extern HalFwQueueMgr64B_t* gExIpccCqMgr[];
extern bool                gWllRetry;
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void    Extra_IpcInitQueue(void);
Error_t Extra_SendSyncMsg(uint32_t localQID, void* pMsg, uint32_t size);
void    Extra_ProcMonMsg(void);
DRAM_CODE void    Extra_SendWllMsg(void);
DRAM_CODE void    Extra_SendTcgMsg(void* pMsg);
DRAM_CODE void    Extra_ReceiveTcgMsg(void* pMsg);
