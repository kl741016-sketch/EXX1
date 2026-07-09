// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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
//=============================================================================
//!
//! @file  SyncAck.c
//! @brief  Sync Ack Between CPU
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalCpu.h"
#include "HalIpcc.h"

#if   (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #include "ProtocolProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    #include "DataProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN || _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0 || _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    #include "MediaIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #include "AdminProcessorIpc.h"
#endif

#include "SyncAck.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------
#if   (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #define SYNC_IPCC_SQ_ID ((HalFwQueueMgr64B_t*)gPpIpccSqMgr[cHpEx_SqSyncCmd])
    #define SYNC_IPCC_CQ_ID ((HalFwQueueMgr64B_t*)gPpIpccCqMgr[cExHp_CqSyncCmd])

#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    #define SYNC_IPCC_SQ_ID ((HalFwQueueMgr64B_t*)gDa1IpccSqMgr[cDa1Ex_SqSyncCmd])
    #define SYNC_IPCC_CQ_ID ((HalFwQueueMgr64B_t*)gDa1IpccCqMgr[cExDa1_CqSyncCmd])

#elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN || _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0 || _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    #define SYNC_IPCC_SQ_ID ((HalFwQueueMgr64B_t*)gBeIpccSqMgr[cBeEx_SqSyncCmd])
    #define SYNC_IPCC_CQ_ID ((HalFwQueueMgr64B_t*)gBeIpccCqMgr[cExBe_CqSyncCmd])

#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #define SYNC_IPCC_SQ_ID ((HalFwQueueMgr64B_t*)gAdminIpccSqMgr[cAdEx_SqSyncCmd])
    #define SYNC_IPCC_CQ_ID ((HalFwQueueMgr64B_t*)gAdminIpccCqMgr[cExAd_CqSyncCmd])

#elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    #define SYNC_IPCC_SQ_ID (NULL)
    #define SYNC_IPCC_CQ_ID (NULL)
#else // Forbidden using SyncAck to Update Ack Variable
    #define SYNC_IPCC_SQ_ID (NULL)
    #define SYNC_IPCC_CQ_ID (NULL)
#endif

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
static void       SyncAck_IssueSyncUpdate(uint32_t dataIdx, void* dataAddr, uint32_t dataSize);
static void       SyncAck_IssueSyncReceive(uint32_t dataIdx, void* destAddr);
static MsgSync_t* SyncAck_IpccWaitComplete(void);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported Data Proto-type Without Header Include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported Function Proto-type Without Header Include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Reset Sync Mgr

    @param[in]  SyncEntry_t*

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void SyncAck_InitSyncMgr(SyncMgr_t* pSyncMgr)
{
    MEM_CLR((void*)pSyncMgr, sizeof(SyncMgr_t));
    //MEM_CLR(&(gSyncMgr.entry) , sizeof(SyncEntry_t) * cSyncItemNum);
}

//-----------------------------------------------------------------------------
/**
    @brief SyncAck Issue Ipcc & Update Sync Data Payload

    @param[in]  dataIdx
    @param[in]  dataAddr
    @param[in]  dataSize

    @return     void
**/
//-----------------------------------------------------------------------------
static void SyncAck_IssueSyncUpdate(uint32_t dataIdx, void* dataAddr, uint32_t dataSize)
{
    MsgSync_t           msg;
    void*               pEntry;

    msg.hdr.b.opCode = cSfnSyncDataUpdate;
    msg.dataIdx      = dataIdx;
    msg.dataSize     = dataSize;
    msg.dataAddr     = (uint32_t)dataAddr;

    do
    {
        pEntry = (void*)HalIpcc_RequestProducerQueueEntry(SYNC_IPCC_SQ_ID, sizeof(MsgSync_t));
    } while (pEntry == NULL);

    Mrvl_MemCopyU32(pEntry, (uint32_t*)&msg, sizeof(MsgSync_t) / 4);
    HalIpcc_UpdateProducerQueueWrPtr(SYNC_IPCC_SQ_ID, sizeof(MsgSync_t));
}

//-----------------------------------------------------------------------------
/**
    @brief SyncAck Issue Ipcc & Get Sync Data Payload

    @param[in]  dataIdx
    @param[in]  destAddr

    @return     void
**/
//-----------------------------------------------------------------------------
static void SyncAck_IssueSyncReceive(uint32_t dataIdx, void* destAddr)
{
    MsgSync_t           msg;
    MsgSync_t*          pMsg;
    void*               pEntry;

    msg.hdr.b.opCode = cSfnSyncDataReceive;
    msg.dataIdx      = dataIdx;

    do
    {
        pEntry = (void*)HalIpcc_RequestProducerQueueEntry(SYNC_IPCC_SQ_ID, sizeof(MsgSync_t));
    } while (pEntry == NULL);

    Mrvl_MemCopyU32(pEntry, (uint32_t*)&msg, sizeof(MsgSync_t) / 4);
    HalIpcc_UpdateProducerQueueWrPtr(SYNC_IPCC_SQ_ID, sizeof(MsgSync_t));

    pMsg = SyncAck_IpccWaitComplete();

    MEM_COPY(destAddr, (void*)(pMsg->dataAddr), pMsg->dataSize);
}

//-----------------------------------------------------------------------------
/**
    @brief SyncAck Wait Ipcc Done

    @param[in]  void

    @return     MsgSync_t* pMsg
**/
//-----------------------------------------------------------------------------
static MsgSync_t* SyncAck_IpccWaitComplete(void)
{
    MsgSync_t* pMsg = NULL;

    while (TRUE)
    {
        pMsg = (MsgSync_t*)HalIpcc_PopConsumerQueueEntry(SYNC_IPCC_CQ_ID, sizeof(MsgSync_t));
        if (pMsg != NULL)
        {
            HalIpcc_UpdateConsumerQueueRdPtr(SYNC_IPCC_CQ_ID, sizeof(MsgSync_t));
            break;
        }
    }

    return pMsg;
}

//-----------------------------------------------------------------------------
/**
    SyncAck Update Data Payload
**/
//-----------------------------------------------------------------------------
void SyncAck_Upd_Date(uint32_t dataIdx, void* dataAddr, uint32_t dataSize)
{
    void* addr;

    addr = (void*)DDR_AllocBuffer("SyncAck", dataSize, 8);
    ASSERT(addr != NULL);
    MEM_CLR(addr , ALIGN_CEIL(dataSize , 8));
    MEM_COPY(addr, dataAddr, dataSize);

    D_PRINTF("[SYNC] %02u| A|%X S|%X", dataIdx, addr, dataSize);

    SyncAck_IssueSyncUpdate(dataIdx, addr, dataSize);
}

//-----------------------------------------------------------------------------
/**
    SyncAck Get Data Payload
**/
//-----------------------------------------------------------------------------
void SyncAck_Get_Date(uint32_t dataIdx, void* dataAddr)
{
    SyncAck_IssueSyncReceive(dataIdx, dataAddr);
}

//-----------------------------------------------------------------------------
/**
    Sync Msg Handler for CPU Sync . Ack Feature
**/
//-----------------------------------------------------------------------------
Error_t SyncAck_MsgHandler(SyncMgr_t* syncMgr, MsgSync_t* pMsg)
{
    Error_t  result  = cEcNoError;
    uint32_t dataIdx = pMsg->dataIdx;

    if (pMsg->hdr.b.opCode == cSfnSyncDataUpdate)
    {
        if (dataIdx < cSyncItemNum && syncMgr->entry[dataIdx].dataReady == FALSE)
        {
            syncMgr->entry[dataIdx].dataSize   = pMsg->dataSize;
            syncMgr->entry[dataIdx].dataAddr   = pMsg->dataAddr;
            syncMgr->entry[dataIdx].dataReady  = TRUE;

            D_PRINTF("[SYNC] Upd.Idx|%d Addr|%X.%X\n", dataIdx, syncMgr->entry[dataIdx].dataAddr, syncMgr->entry[dataIdx].dataSize);
        }
        else
        {
            result = cEcError;
            ASSERT(FALSE);
        }
    }
    else
    {
        if (dataIdx < cSyncItemNum)
        {
            if (syncMgr->entry[dataIdx].dataReady == TRUE)
            {
                pMsg->dataSize = syncMgr->entry[dataIdx].dataSize;
                pMsg->dataAddr = syncMgr->entry[dataIdx].dataAddr;

                D_PRINTF("[SYNC] Rev.Idx|%d Addr|%X.%X\n", dataIdx, pMsg->dataAddr, pMsg->dataSize);
            }
            else
            {
                result = cEcError;
            }
        }
        else
        {
            result = cEcError;
            ASSERT(FALSE);
        }
    }

    return result;
}
