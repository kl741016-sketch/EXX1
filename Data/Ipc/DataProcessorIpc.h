/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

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
    // Admin
    cDa1Ad_SqAdCmd,                      ///< Map to cIpccQ_Eg2Ad_AdCmd    , Engine Core    -> Admin Core
    cDa1Ad_SqLatMonCmd,                  ///< Map to cIpccQ_Da12Ad_LatMonCmd    , Engine Core    -> Admin Core
    // Sync
    cDa1Ex_SqSyncCmd,                    ///< Map to cIpccQ_Eg2Ex_SyncCmd  , Engine Core    -> Extra Core
    // I/O
    cDa1Hp_SqIoCmd,                      ///< Map to cIpccQ_Eg2Hp_IoCmd    , Engine Core    -> Protocol Core
    cDa1Buffer_SqIoCmd,                  ///< Map to cIpccQ_Eg2Hp_IoCmd    , Engine Core    -> Protocol Core
    cIpccQ_Da12Buffer_OpenWlCmd,
    cDa1Lut_SqIoCmd,                     ///< Map to cIpccQ_Eg2Hp_IoCmd    , Engine Core    -> Protocol Core
    cDa1Lut_SqL2pCmd,                    ///< Map to cIpccQ_Eg2Hp_IoCmd    , Engine Core    -> Protocol Core
    cDa1B0_SqReqCmd,                     ///< Map to cIpccQ_Eg2B0_ReqCmd   , Engine Core    -> Backend 0 Core
    cDa1B1_SqReqCmd,                     ///< Map to cIpccQ_Eg2B1_ReqCmd   , Engine Core    -> Backend 1 Core
    cDa1B2_SqReqCmd,                     ///< Map to cIpccQ_Eg2B2_ReqCmd   , Engine Core    -> Backend 2 Core
    //Reset
    cDa1Hp_SqRstCpl,
    // Tracelog
    cDa1Ex_SqTraceLogCmd,                ///< Map to cIpccQ_Eg2Ex_TraceLogCmd  , Engine Core    -> Extra Core
    // Plp Marker
    cDa1Hp_SqPlpMrk,                     ///< Map to cIpccQ_Da12Hp_PlpMrk   , Engine Core    -> Protocol Core
    cDa1NumberOfSqId                     ///< End of Ipc Index
} Da1IpcSqId_t;

typedef enum
{
    // Admin
    cAdDa1_CqAdCmd,                      ///< Map to cIpccQ_Ad2Eg_AdCmd    , Protocol Core  -> Data1 Core
    // Sync
    cExDa1_CqSyncCmd,                    ///< Map to cIpccQ_Ex2Eg_SyncCmd  , Extra Core     -> Data1 Core
    // Monitor
    cHpDa1_CqMonCmd,                     ///< Map to cIpccQ_Hp2Eg_MonCmd   , Protocol Core  -> Data1 Core

    // I/O
    cHpDa1_CqIoCmd,                      ///< Map to cIpccQ_Hp2Eg_IoCmd    , Protocol Core  -> Engine Core
    cLutDa1_CqIoCmd,                     ///< Map to cIpccQ_Lut2Da1_IoCmd  , Lut Core       -> Data1 Core
    cBuffDa1_CqIoCmd,

    cB0Da1_CqReqCmd,                     ///< Map to cIpccQ_B02Eg_ReqCmd   , Backend 0 Core -> Engine Core
    cB1Da1_CqReqCmd,                     ///< Map to cIpccQ_B12Eg_ReqCmd   , Backend 1 Core -> Engine Core
    cB2Da1_CqReqCmd,                     ///< Map to cIpccQ_B22Eg_ReqCmd   , Backend 2 Core -> Engine Core

    //Misc
    cHpDa1_Misc,
    cDa1NumberOfCqId                     ///< End of Ipc Index
} Da1IpcCqId_t;

/// XferCmd Processor User Ipc Queue ID type definition
typedef enum
{
    // Admin
    cDa0Ad_SqAdCmd,                      ///< Map to cIpccQ_Eg2Ad_AdCmd    , Data0 Core    -> Admin Core
    cDa0Ad_SqLatMonCmd,                  ///< Map to cIpccQ_Da02Ad_LatMonCmd    , Data0 Core    -> Admin Core
    // Sync
    cDa0Ex_SqSyncCmd,                    ///< Map to cIpccQ_Eg2Ex_SyncCmd  , Data0 Core    -> Extra Core
    // I/O
    cDa0Hp_SqIoCmd,                      ///< Map to cIpccQ_Eg2Hp_IoCmd    , Data0 Core    -> Protocol Core
    cDa0Buffer_SqIoCmd,                  ///< Map to cIpccQ_Eg2Hp_IoCmd    , Data0 Core    -> Protocol Core
    cIpccQ_Da02Buffer_OpenWlCmd,
    cDa0Lut_SqIoCmd,                     ///< Map to cIpccQ_Eg2Hp_IoCmd    , Data0 Core    -> Protocol Core
    cDa0Lut_SqL2pCmd,
    cDa0B0_SqReqCmd,
    cDa0B1_SqReqCmd,
    cDa0B2_SqReqCmd,

    //Reset
    cDa0Hp_SqRstCpl,
    // Tracelog
    cDa0Ex_SqTraceLogCmd,                ///< Map to cIpccQ_Eg2Ex_TraceLogCmd  , Data0 Core    -> Extra Core
    //Plp Marker
    cDa0Hp_SqPlpMrk,                    ///< Map to cIpccQ_Da02Hp_PlpMrk   , Engine Core    -> Protocol Core
    cDa0NumberOfSqId                     ///< End of Ipc Index
} Da0IpcSqId_t;

typedef enum
{
    // Admin
    cAdDa0_CqAdCmd,                      ///< Map to cIpccQ_Ad2Eg_AdCmd    , Protocol Core  -> Data1 Core
    // Sync
    cExDa0_CqSyncCmd,                    ///< Map to cIpccQ_Ex2Eg_SyncCmd  , Extra Core     -> Data1 Core
    //Monitor
    cHpDa0_CqMonCmd,
    // I/O
    cHpDa0_CqIoCmd,
    cLutDa0_CqIoCmd,                     ///< Map to cIpccQ_Lut2Da0_IoCmd  , Lut Core       -> Data1 Core
    cBuffDa0_CqIoCmd,

    cB0Da0_CqReqCmd,
    cB1Da0_CqReqCmd,
    cB2Da0_CqReqCmd,
    //Misc
    cHpDa0_Misc,
    cDa0NumberOfCqId                     ///< End of Ipc Index
} Da0IpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
extern HalFwQueueMgr64B_t* gDa1IpccSqMgr[];
extern HalFwQueueMgr64B_t* gDa1IpccCqMgr[];
extern IpccQueueMgr_t      gData1QueueMgr;
#elif _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
extern HalFwQueueMgr64B_t* gDa0IpccSqMgr[];
extern HalFwQueueMgr64B_t* gDa0IpccCqMgr[];
extern IpccQueueMgr_t      gData0QueueMgr;
#endif
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
#if _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN
void    Data1_IpcInitQueue(void);
void    Data1_DumpAllQueue(void);
#elif _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN
void    Data0_IpcInitQueue(void);
#endif
