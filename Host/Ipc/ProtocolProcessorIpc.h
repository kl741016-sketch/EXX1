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
#include "MessageTypes.h"
#include "HalIpcc.h"
#include "Ipc.h"
#include "MemAlloc.h"
#include "Host.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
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
    cHpAd_SqAdminStatus,                ///< Map to cIpccQ_Hp2Ad_AdCmd , Protocol Core -> Admin Core
    cHpAd_SqIoCmd,                           ///< Map to cIpccQ_Hp2Ad_IoCmd , Protocol Core -> Admin Core
    cHpAd_SqLatMonStatus,               ///< Map to cIpccQ_Hp2Ad_LatMonCmd , Protocol Core -> Admin Core
    cHpAd_SqCrDeQueue,                  ///< Map to cIpccQ_Hp2Ad_LatMonCmd , Protocol Core -> Admin Core
    // Sync
    cHpEx_SqSyncCmd,                    ///< Map to cIpccQ_Ex2Hp_SyncCmd, Protocol Core -> Extra Core
    // Monitor
    cHp_SqMonStart,
    cHpAd_SqMonCmd = cHp_SqMonStart,    ///< Map to cIpccQ_Hp2Ad_MonCmd, Protocol Core -> Admin Core
    cHpDa1_SqMonCmd,                    ///< Map to cIpccQ_Hp2Eg_MonCmd, Protocol Core -> Engine Core
    cHpLut_SqMonCmd,                    ///< Map to cIpccQ_Hp2Eg_MonCmd, Protocol Core -> Lut Core
    cHpDa0_SqMonCmd,                    ///< Map to cIpccQ_Hp2Da_MonCmd, Protocol Core -> Data Core
    cHpEx_SqMonCmd,                     ///< Map to cIpccQ_Hp2Ex_MonCmd, Protocol Core -> Extra Core
    cHpB0_SqMonCmd,                     ///< Map to cIpccQ_Hp2B0_MonCmd, Protocol Core -> Backend Core zero
    cHpB1_SqMonCmd,                     ///< Map to cIpccQ_Hp2B1_MonCmd, Protocol Core -> Backend Core one
    cHpB2_SqMonCmd,                     ///< Map to cIpccQ_Hp2B2_MonCmd, Protocol Core -> Backend Core two
    cHpBuffer_SqMonCmd,                 ///< Map to cIpccQ_Hp2B2_MonCmd, Protocol Core -> Backend Core two
    cHp_SqMonEnd = cHpBuffer_SqMonCmd,
    // I/O
    cHpDa0_SqIoCmd,
    cHpDa1_SqIoCmd,                     ///< Host Protocol -> Engine Core
    cHpBuffer_SqIoCmd,                  ///< Host Protocol -> Buffer Core
    // GC
    cHpBuffer_SqGc,                     ///< Host Protocol -> Buffer Core (GC Sync)
    // Misc
    cHp2Buffer_Misc,                    ///< Host Protocol -> Buffer Core (Misc)
    cHp2Lut_Misc,                       ///< Host Protocol -> Lut Core (Misc)
    cHp2Da0_Misc,                       ///< Host Protocol -> Data0 Core (Misc)
    cHp2Da1_Misc,                       ///< Host Protocol -> Data1 Core (Misc)
    cHp2B0_Misc,                        ///< Host Protocol -> Backend Core (Misc)
    cHp2B1_Misc,                        ///< Host Protocol -> Backend Core (Misc)
    cHp2B2_Misc,                        ///< Host Protocol -> Backend Core (Misc)
    cHp2Extra_Misc,                     ///< Host Protocol -> Extra Core (Misc)
    cHp2Ad_Misc,                        ///< Host Protocol -> Misc Core (Misc)

    // Tracelog
    cHpEx_SqTraceLogCmd,                ///< Map to cIpccQ_Ex2Hp_TraceLogCmd, Protocol Core -> Extra Core
    cHpNumberOfSqId                     ///< End of Ipc Index
} HpIpcSqId_t;

typedef enum
{
    // Admin
    cAdHp_CqAdminStatus,                ///< Map to cIpccQ_Ad2Eg_AdCmd , Admin  Core -> Protocol Core
    cAdHp_CqIoStatus,                   ///< Map to cIpccQ_Ad2Eg_AdCmd , Admin  Core -> Protocol Core
    // Tcg
    cExHp_CqTcgCmd,                     ///< Map to cIpccQ_Ex2Hp_TcgCmd, Extra Core -> Protocol Core
    // Sync
    cExHp_CqSyncCmd,                    ///< Map to cIpccQ_Hp2Ex_SyncCmd, Extra Core -> Protocol Core
    // I/O
    cDa0Hp_CqIoCmd,                     ///< Map to cIpccQ_Da2Hp_XferDone, Data Core -> Protocol Core
    cDa1Hp_CqIoCmd,                     ///< Engine Core -> Host Protocol
    cLutHp_CqIoCmd,                     ///< Map to cIpccQ_Lut2Hp_IoCmd, Lut Core -> Protocol Core
    cBufHp_CqIoCmd,                     ///< Map to cIpccQ_Buffer2Hp_IoCmd
    // Reset
    cDa0Hp_CqRstCpl,                     ///< Map to cIpccQ_Da02Hp_RstCpl, Data 0 Core -> Protocol Core
    cDa1Hp_CqRstCpl,                     ///< Map to cIpccQ_Da12Hp_RstCpl, Data 1 Core -> Protocol Core
    cBufferHp_CpReqCpl,
    // Plp Marker
    cBufferHp_CqPlpMrk,                 ///< Map to cIpccQ_Buffer2Hp_PlpMrk, Buffer Core -> Protocol Core
    cLutHp_CqPlpMrk,                    ///< Map to cIpccQ_Lut2Hp_PlpMrk, Lut Core -> Protocol Core
    cDa0Hp_CqPlpMrk,                    ///< Map to cIpccQ_Da02Hp_PlpMrk, Data 0 Core -> Protocol Core
    cDa1Hp_CqPlpMrk,                    ///< Map to cIpccQ_Da12Hp_PlpMrk, Data 1 Core -> Protocol Core
    cB0Hp_CqPlpMrk,                     ///< Map to cIpccQ_B02Hp_PlpMrk, Backend 0 Core -> Protocol Core
    cB1Hp_CqPlpMrk,                     ///< Map to cIpccQ_B12Hp_PlpMrk, Backend 1 Core -> Protocol Core
    cB2Hp_CqPlpMrk,                     ///< Map to cIpccQ_B22Hp_PlpMrk, Backend 2 Core -> Protocol Core
    cAdHp_CqPlpMrk,                     ///< Map to cIpccQ_Ad2Hp_PlpMrk, Admin Core -> Protocol Core
    cExHp_CqPlpMrk,                     ///< Map to cIpccQ_Ex2Hp_PlpMrk, Extra Core -> Protocol Core
    // UNC Table Update                 
    cLutHp_CqUncTable,                  ///< Map to cIpccQ_Lut2Hp_Unc,  Lut Core -> Protocol Core
    cBufferHp_CqIoError,
    cHpNumberOfCqId                     ///< End of Ipc Index
} HpIpcCqId_t;

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern HalFwQueueMgr64B_t* gPpIpccSqMgr[cHpNumberOfSqId];
extern HalFwQueueMgr64B_t* gPpIpccCqMgr[cHpNumberOfCqId];

extern IpccQueueMgr_t gLocalQueueMgr;

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Protocol core allocate the IPC queue buffer and configure the IPC queues' information,
    including HW and FW information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HostProtocol_HostIpcInitQueue(void);

//-----------------------------------------------------------------------------
/**
    @brief Send/Get message thru Ipc

    @param[in]  qid                     Ipc User queue ID
    @param[in]  pEntry                  pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Execute Error code
                cEcNoError: execute success
                cEcError:   execute failed
**/
//-----------------------------------------------------------------------------
Error_t                         HostProtocol_SendIpccMsg(uint32_t qid, void* pEntry, uint32_t size);


//-----------------------------------------------------------------------------
/**
    @brief Dump Ipcc Info

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
Error_t    HostProtocol_SendIpcMonMsg(uint8_t cpuId, void* pData, uint32_t size);
void       HostProtocol_SetFwCommitMsg(uint8_t cpuId, MsgMisc_t* pMsg);
Error_t    HostProtocol_SendMiscEventMsg(uint8_t cpuId, void* pData, uint32_t size);
void       HostProtocol_DumpIpccInfo(void);
void       HostProtocol_DumpIpccLocalInfo(void);