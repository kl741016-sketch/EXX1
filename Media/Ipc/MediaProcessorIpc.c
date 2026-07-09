// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file MediaProcessorIpc.c
//! @brief Source file for Media IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "MemIo.h"
#include "SysInfo.h"

#include "FclFio.h"
#include "Fio.h"

#include "Media.h"
#include "MediaIpc.h"
#include "MediaProcessorIpc.h"
#include "ReadRetry.h"

#if (PLP_SERVICE_TEST)
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#endif

#if (MEDIA_DRR_ENABLE)
#include "DRR.h"
#endif

#include "HalIrqGic.h"
#include "WorkLoadLogRecord.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
Error_t Do_MetaData_Validation(IpcAdminCmdEntry_t* pAdminCmd);
Error_t Do_Data_Integrity(IpcAdminCmdEntry_t* pAdminCmd);
Error_t Do_Data_Media_Check(IpcAdminCmdEntry_t* pAdminCmd);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static const IpccQueueInfo_t* ipccConfig = &jobQueueConfig[0];
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Media send msg (dep on sq & cq local QID is mapping.)

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t MediaIpc_SendReqMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = (Msg_t*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[localQID], size);
    //ASSERT(pEntry != NULL);

    if (pEntry == NULL) return cEcError;
    else
    {
        //Mrvl_MemCopyU32((uint32_t*)pEntry, (uint32_t*)pMsg, sizeof(Msg_t) / 4);
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[localQID], size);

        return cEcNoError;
    }
}

void MediaIpc_PollingAdminIpcc(void)
{
    IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cBeAd_CqAdminStatus], sizeof(IpcAdminCmdEntry_t));
    uint32_t    result;

    if (pAdminCmd == NULL) return;
    // ASSERT (pAdminCmd->internalOnly != 0);

    if (pAdminCmd->internalOnly == 0)
    {
        MediaIpc_DumpAllQueue();
        ASSERT(FALSE);
    }

    Debug_Log(cLogHost, cLogAllLevels, ("[MEDA] Get Admin IPC request, opc=%X\n", pAdminCmd->internal.opc));

    switch (pAdminCmd->internal.opc)
    {
    case cIpcOpcRequestCapacity:
        ShareDeviceCapacity(pAdminCmd);
        break;

    case cIpcOpcBeNandInfo:
        D_PRINTF("[MEDA] Receive Admin req Nand Info\n");
        ShareNandInfo(pAdminCmd);
        break;
#if (MEDIA_DRR_ENABLE)
    case cIpcOpcMediaScheduleDomainConfig:
        //Debug_Log(cLogHost, cLogAllLevels, ("[MEDA] Receive Admin req Schedule Domain Config : pAdminCmd->internal.msg[0] = 0x%x\n", pAdminCmd->internal.msg[0]));
        Drr_DomainSchedCfgSet(pAdminCmd->internal.msg[0]);
        break;

    case cIpcOpcMediaScheduleDomainAssign:
        //Debug_Log(cLogHost, cLogAllLevels, ("[MEDA] Receive Admin req Schedule Domain Assign : pAdminCmd->internal.msg[0] = 0x%x\n", pAdminCmd->internal.msg[0]));
        Drr_DomainSchedAssign(pAdminCmd->internal.msg[0]);
        break;
#endif
    case cIpcOpcTelemetry:
    case cIpcOpcTelemetryCtrl:
        Debug_Log(cLogHost, cLogError, ("[MEDA] Not support.\n"));
        break;
#if (CO_SUPPORT_SRS_KIOXIA_VUC)
    case cIpcOpcNandAccess:
        NandAccess(pAdminCmd);
        break;
#endif
    case cIpcOpcBeManufacturInfo:
        Debug_Log(cLogHost, cLogAllLevels, ("[MEDA] Receive Admin req Manufacture Info\n"));
        ShareManuInfo(pAdminCmd);
        break;

#if CO_SUPPORT_DEVICE_SELF_TEST
    case cIpcOpcBeMetaDataValidation:
        result = Do_MetaData_Validation(pAdminCmd);
        break;
    case cIpcOpcBeDataIntegrity:
        result = Do_Data_Integrity(pAdminCmd);
        break;
    case cIpcOpcBeMediaCheck:
        result = Do_Data_Media_Check(pAdminCmd);
        break;
#endif
#if (WORKLOADLOG_ENABLE)
    case cIpcOpcMediaWorkLoadLog:
        HalIrqGic_SoftGenerateIrq(cIrqSgiId2, cIrqTargetAll, 0);
        break;
#endif
#if (DEBUGDUMP_ENABLE)
    case cIpcOpMediaDebugDump:
        HalIrqGic_SoftGenerateIrq(cIrqSgiId0, cIrqTargetAll, 0);
        break;
#endif

    default:
        D_PRINTF("[MEDA] Unsupported IPC Request|%X\n", pAdminCmd->internal.opc);
        break;
    }

    HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cBeAd_CqAdminStatus], sizeof(IpcAdminCmdEntry_t));
}

void MediaIpc_DumpAllQueue(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;
    const IpccQueueId_t *tableMapping;

// #if (_CORE_ == 0)
//     Debug_Log(cLogCommon, cLogAllLevels,("[Be0] Ftl list:\n"));
//     DumpFtlCmdPendingList();
// #endif

    Debug_Log(cLogCommon, cLogAllLevels,("[Be0] Dump ipcc info\n"));

    Debug_Log(cLogCommon, cLogAllLevels,("SQ:\n"));
    tableMapping = jobSqMapping;
    for (idx = 0; idx < cBeIpcNumberOfSq; idx++)
    {
        ptrIfEnPtr = gBeIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gBeIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gBeIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);
        Debug_Log(cLogCommon, cLogAllLevels,("%03u : hwID|%03u Base|%X QSize|%X rptr|%X wptr|%X unused|%X\n", idx, tableMapping[idx], gBeIpccSqMgr[idx], gBeIpccSqMgr[idx]->queueMgr.sq.queueSize, ptrIfEnPtr,gBeIpccSqMgr[idx]->queueMgr.sq.fwWrPtr, HalIpcc_GetProducerQueueAvailableSize(gBeIpccSqMgr[idx])));
    }

    Debug_Log(cLogCommon, cLogAllLevels,("CQ:\n"));
    tableMapping = jobCqMapping;
    for (idx = 0; idx < cBeIpcNumberOfCq; idx++)
    {
        ptrIfEnPtr = gBeIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gBeIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gBeIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);
        Debug_Log(cLogCommon, cLogAllLevels,("%03u : hwID|%03u Base|%X QSize|%X rptr|%X wptr|%X used|%X\n", idx, tableMapping[idx], gBeIpccCqMgr[idx], gBeIpccCqMgr[idx]->queueMgr.cq.queueSize, gBeIpccCqMgr[idx]->queueMgr.cq.fwRdPtr, ptrIfEnPtr, HalIpcc_GetConsumerQueueAvailableSize(gBeIpccCqMgr[idx])));
    }
}

#if CO_SUPPORT_DEVICE_SELF_TEST
//-----------------------------------------------------------------------------
/**
    @brief Device self test Meta Data Validation


    @return    Error_t          cEcNoError   : Meta Data Validation successful
                                cEcError     : Meta Data Validation fail
**/
//-----------------------------------------------------------------------------
Error_t Do_MetaData_Validation(IpcAdminCmdEntry_t* pAdminCmd){
    IpcAdminStatusEntry_t *IpcAdminMsg = NULL;
    uint32_t    result = cEcNoError;
    void* pEntry;
    pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    ASSERT(pEntry != NULL);
    memset(pEntry,0,sizeof(IpcAdminStatusEntry_t));
    IpcAdminMsg = pEntry;
    IpcAdminMsg->opcode = cIpcOpcBeMetaDataValidation;
    IpcAdminMsg->param0 = result;
    IpcAdminMsg->pCallBack = pAdminCmd->pCallBack;
    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Device self test Data Integrity


    @return    Error_t          cEcNoError   : Data Integrity successful
                                cEcError     : Data Integrity fail
**/
//-----------------------------------------------------------------------------
Error_t Do_Data_Integrity(IpcAdminCmdEntry_t* pAdminCmd){
    IpcAdminStatusEntry_t *IpcAdminMsg = NULL;
    uint32_t    result = cEcNoError;
    void* pEntry;
    pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    ASSERT(pEntry != NULL);
    memset(pEntry,0,sizeof(IpcAdminStatusEntry_t));
    IpcAdminMsg = pEntry;
    IpcAdminMsg->opcode = cIpcOpcBeDataIntegrity;
    IpcAdminMsg->param0 = result;
    IpcAdminMsg->pCallBack = pAdminCmd->pCallBack;
    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Device self test Media Check


    @return    Error_t          cEcNoError   : Media Check successful
                                cEcError     : Media Check fail
**/
//-----------------------------------------------------------------------------
Error_t Do_Data_Media_Check(IpcAdminCmdEntry_t* pAdminCmd){
    IpcAdminStatusEntry_t *IpcAdminMsg = NULL;
    uint32_t    result = cEcNoError;
    void* pEntry;
    pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    ASSERT(pEntry != NULL);
    memset(pEntry,0,sizeof(IpcAdminStatusEntry_t));
    IpcAdminMsg = pEntry;
    IpcAdminMsg->opcode = cIpcOpcBeMediaCheck;
    IpcAdminMsg->param0 = result;
    IpcAdminMsg->pCallBack = pAdminCmd->pCallBack;
    HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[cB0Ad_SqAdminStatus], sizeof(IpcAdminStatusEntry_t));
    return result;
}
#endif

Error_t MediaIpc_SendReqTracelogMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = (void*)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[localQID], size);

        return cEcNoError;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
