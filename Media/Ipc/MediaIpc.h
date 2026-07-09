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
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

#include "BuildPkg.h"
#include "MessageTypes.h"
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
/// Backend Core Processor base User Ipc Queue ID type definition
typedef enum
{
    cBeDa1_SqReqCmd,                     ///< Map to cIpccQ_Bx2Eg_ReqCmd  , Backend Core all -> Engine Core
    cBeDa0_SqReqCmd,
    cBeLut_SqReqCmd,                    ///< Map to cIpccQ_Bx2Ftl_ReqCmd , Backend Core all -> Ftl    Core
    cBeLut_SqNpdCmd,
    cBeBuffer_SqReqCmd,                 ///< Map to cIpccQ_Bx2Ftl_ReqCmd , Backend Core all -> Ftl    Core
    cBeEx_SqSyncCmd,                    ///< Map to cIpccQ_Bx2Ex_SyncCmd , Backend Core all -> Extra  Core
#if (_CACHE_ != CACHE_RAMDRIVE)
    cB0Ad_SqAdminStatus,                ///< Map to cIpccQ_B02Ad_AdCmd, Backend Core zero -> Admin Core
#endif

    cBwBx_SqSyncCmd,                    ///< Map to cIpccQ_Bw2Bx_ReqCmd  , Backend Core w -> Backend Core x
    cBwBy_SqSyncCmd,                    ///< Map to cIpccQ_Bw2By_ReqCmd  , Backend Core w -> Backend Core y
    // Tracelog
    cBeEx_SqTraceLogCmd,                ///< Map to cIpccQ_Bx2Ex_TraceLogCmd  , Backend Core all -> Extra  Core
    cBeEx_SqTraceLogNandAccess,         ///< Map to cIpccQ_Bx2Ex_TraceLogNandAccess , Backend Core all -> Extra  Core

    // Plp Marker
    cBeHp_SqPlpMrk,                     ///< Map to cIpccQ_Bx2Hp_PlpMrk  , Backend Core all -> Protocol Core
    cBeIpcNumberOfSq                    ///< End of Ipc Index
} BeIpcSq_t;

/// Backend Core0 Processor special User Ipc Queue ID type definition
typedef enum
{
    cDa0Be_CqReqCmd,
    cDa1Be_CqReqCmd,                    ///< Map to cIpccQ_Eg2Bx_ReqCmd, Engine   Core -> Backend Core all
    cLutBe_CqReqCmd,                    ///< Map to cIpccQ_Ftl2Bx_ReqCmd , Ftl      Core -> Backend Core all
    cLutBe_CqNpdCmd,
    cBufferBe_CqReqCmd,                 ///< Map to cIpccQ_Ftl2Bx_ReqCmd , Ftl      Core -> Backend Core all
    cHpBe_CqMonCmd,                     ///< Map to cIpccQ_Hp2Bx_MonCmd, Protocol Core -> Backend Core all
    cExBe_CqSyncCmd,                    ///< Map to cIpccQ_Ex2Bx_SyncCmd , Extra  Core -> Backend Core all
#if (_CACHE_ != CACHE_RAMDRIVE)
    cBeAd_CqAdminStatus,                ///< Map to cIpccQ_B02Ad_AdCmd, Admin     Core -> Backend Core zero
#endif

    cBwBx_CqSyncCmd,                    ///< Map to cIpccQ_Bw2Bx_ReqCmd  , Backend Core w -> Backend Core x
    cBwBy_CqSyncCmd,                    ///< Map to cIpccQ_Bw2By_ReqCmd  , Backend Core w -> Backend Core y
    cHpBe_Misc,                         ///< Map to cIpccQ_Bw2By_ReqCmd  , Backend Core w -> Backend Core y
    // Tracelog
    cExBe_CqTraceLogNandAccess,         ///< Map to cIpccQ_Ex2Bx_TraceLogNandAccess, Extra  Core -> Backend Core all

    cBeIpcNumberOfCq                    ///< End of Ipc Index
} BeIpcCq_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern const IpccQueueId_t      jobSqMapping[];
extern const IpccQueueId_t      jobCqMapping[];
extern const IpccQueueInfo_t    jobQueueConfig[];
extern HalFwQueueMgr64B_t*      gBeIpccSqMgr[cBeIpcNumberOfSq];
extern HalFwQueueMgr64B_t*      gBeIpccCqMgr[cBeIpcNumberOfCq];

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Media side allocate the IPC queue buffer and configure the IPC queues' information,
    including HW and FW information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MediaIpc_InitQueue(void);

//#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
void ShareDeviceCapacity(IpcAdminCmdEntry_t* pAdminCmd);
void ShareNandInfo(IpcAdminCmdEntry_t* pAdminCmd);
void ShareManuInfo(IpcAdminCmdEntry_t* pAdminCmd);
void NandAccess(IpcAdminCmdEntry_t* pAdminCmd);
//#endif

#ifdef __cplusplus
}
#endif
