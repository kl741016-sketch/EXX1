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

#include "MessageTypes.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

#define ENABLE_LUT_MSG_DEBUG_STEP            (FALSE)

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
    // Admin
    cLutAd_SqAdCmd,                     ///< Map to cIpccQ_Lut2Ad_AdCmd    , Lut Core    -> Admin Core
    cLutEx_SqSyncCmd,                   ///< Map to cIpccQ_Lut2Ex_SyncCmd  , Lut Core    -> Extra Core
    // I/O
    cLutHp_SqIoCmd,                     ///< Map to cIpccQ_Lut2Hp_IoCmd    , Lut Core    -> Protocol Core
    cLutBuffer_SqIoCmd,                 ///< Map to cIpccQ_Lut2Buffer_IoCmd  , Lut Core    -> Buff Core
    cLutDa0_SqIoCmd,                    ///< Map to cIpccQ_Lut2Da0_IoCmd   , Lut Core    -> Data0 Core
    cLutDa1_SqIoCmd,                    ///< Map to cIpccQ_Lut2Da1_IoCmd   , Lut Core    -> Data1 Core

    // GC
    cLutBuffer_SqGcReq,                 ///< Map to cIpccQ_Lut2Buffer_GcReq,  ProtocolCore    -> Lut Core
    cLutB0_SqIoCmd,                     ///< Map to cIpccQ_Lut2B0_IoCmd    , Lut Core    -> Backend Core Zero
    cLutB1_SqIoCmd,                     ///< Map to cIpccQ_Lut2B1_IoCmd    , Lut Core    -> Backend Core One
    cLutB2_SqIoCmd,                     ///< Map to cIpccQ_Lut2B2_IoCmd    , Lut Core    -> Backend Core Two
    cLutB0_SqNpdCmd,                   ///< Map to cIpccQ_Lut2B0_NpdCmd    ,  Lut Core    -> Backend Core Zero
    cLutB1_SqNpdCmd,                   ///< Map to cIpccQ_Lut2B1_NpdCmd    ,  Lut Core    -> Backend Core One
    cLutB2_SqNpdCmd,                   ///< Map to cIpccQ_Lut2B2_NpdCmd    ,  Lut Core    -> Backend Core Two
    // Tracelog
    cLutEx_SqTraceLogCmd,               ///< Map to cIpccQ_Lut2Ex_TraceLogCmd , Lut Core    -> Extra Core

    cLutHp_SqPlpMrk,                    ///< Map to cIpccQ_Lut2Hp_PlpMrk, Lut Core    -> Protocol Core
    cLutNumberOfSqId                    ///< End of Ipc Index
} LutIpcSqId_t;

typedef enum
{
    // Admin
    cAd2Lut_CqAdCmd,                     ///< Map to cIpccQ_Ad2Lut_AdCmd    ,  Lut Core       -> Admin Core
    // Extra
    cExLut_CqSyncCmd,                     ///< Map to cIpccQ_Ex2Lut_SyncCmd   , Extra Core     -> Lut Core
    // Monitor
    cHp2Lut_CqMonCmd,                    ///< Map to cIpccQ_Hp2Lut_MonCmd    , Protocol Core  -> Lut Core
    // I/O
    cBuffer2Lut_CqIoCmd,                 ///< Map to cIpccQ_Buffer2Lut_IoCmd    ,  Buff Core    -> Lut Core
    cDa0Lut_CqIoCmd,                     ///< Map to cIpccQ_Da02Lut_IoCmd    ,  ProtocolCore    -> Lut Core
    cDa1Lut_CqIoCmd,                     ///< Map to cIpccQ_Da12Lut_IoCmd    ,  ProtocolCore    -> Lut Core

    cDa0Lut_CqL2pCmd,
    cDa1Lut_CqL2pCmd,

    // GC
    cBuffer2Lut_CqGcReq,                 ///< Map to cIpccQ_Hp2Lut_IoCmd    ,  ProtocolCore    -> Lut Core
    cB02Lut_CqReqDone,                   ///< Map to cIpccQ_B02Lut_ReqCmd   , B0 Core        -> Lut Core
    cB12Lut_CqReqDone,                   ///< Map to cIpccQ_B12Lut_ReqCmd   , B1 Core        -> Lut Core
    cB22Lut_CqReqDone,                   ///< Map to cIpccQ_B22Lut_ReqCmd   , B2 Core        -> Lut Core
    cB02Lut_CqNpdCmd,                    ///< Map to cIpccQ_B02Lut_NpdCmd   ,  Backend Core    -> Lut Core
    cB12Lut_CqNpdCmd,                    ///< Map to cIpccQ_B12Lut_NpdCmd   ,  Backend Core    -> Lut Core
    cB22Lut_CqNpdCmd,                    ///< Map to cIpccQ_B22Lut_NpdCmd   ,  Backend Core    -> Lut Core
    //WLL
    cEx2Lut_CqReqDone,                  ///< Map to cIpccQ_Ex2Lut_ReqCmd   , Extra Core     -> Lut Core
    cHp2Lut_CqMiscDone,                       ///< Map to cIpccQ_B22Lut_ReqCmd   , B2 Core        -> Lut Core
    cLutNumberOfCqId,                   ///< End of Ipc Index
} LutIpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern     IpccQueueMgr_t gLocalQueueMgr;

extern     HalFwQueueMgr64B_t* gLutIpccSqMgr[];
extern     HalFwQueueMgr64B_t* gLutIpccCqMgr[];

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void       LutCore_IpcInitQueue(void);

Error_t    LutCore_SendReqMsg(uint32_t localQID, void* pMsg, uint32_t size);
Error_t    LutCore_SendIpccSqMsg(uint32_t localQID, void* pData, uint32_t size);
LutMsg_t*  LutCore_ReceiveMsg(uint32_t localQID, uint32_t size);
void       LutCore_DumpAllQueue(void);
ATTR_ALWAYS_INLINE void LutCore_HandleFEIpcMsg(void);
#if (PLP_SERVICE_TEST)
ATTR_ALWAYS_INLINE void LutCore_SporHandleFEIpcMsg(void);
#endif
#if (ENABLE_LUT_MSG_DEBUG_STEP == TRUE)
#define SET_MSG_STEP(P_MSG, STEPN)        (((MsgUpdtL2P_t*)P_MSG)->step = STEPN)
#else
#define SET_MSG_STEP(P_MSG, STEPN)
#endif
