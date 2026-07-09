//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "HalNvmeController.h"
#include "HostAdminVar.h"
#include "AdminProcessorIpc.h"
#include "MemIo.h"
#include "NvmeNamespaceManagement.h"
#include "NvmeIdentify.h"
#include "NvmeAsynchronousEventRequest.h"
#include "DeviceDataFormat.h"
#include "HostAdminVar.h"
#include "MemoryMapM7.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "Purge.h"
#include "NvmeMiReceive.h"
#include "FirmwareConfig.h"
#include "TraceLogRecord.h"
#include "NvmeDeviceSelfTest.h"
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define INIT_NUM_OF_NAMESPACES      1
#define NS_MGR_DATA_SIZE                        (4096)
#define CONVERT_TO_BYTE_SIZE(block, flba)       ((block) * (DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)flba)))

#if (METADATA_FUNC_SUPPORT)
typedef enum
{
    cMsSep = 0,
    cMsExt
} NsMetadataSetting;

typedef enum
{
    cPilLast8  = 0,
    cPilFirst8
} NsPiLocation;
#endif

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
const NvmeNsMgrNamespace_t cNamespaceTable[INIT_NUM_OF_NAMESPACES] =
{
    //    NSZE,    NCAP, laa_start, laa_end,  Owner,   stream,                      LBAF, Attach, Create, NsAttr, NMIC,     MS, PI,        PIL, change, Rsvd, cau_shift,               cau_mask, hau_shift, cache_bmp
    {  U64_MAX, U64_MAX,         0,       0, BIT(0),        0, DEFAULT_DEVICEDATA_FORMAT,   TRUE,   TRUE,      0,    0,      0,  0,      FALSE,      0,    0,         0, (CAU_SIZE/HAU_SIZE- 1),         0,         0  }
};
uint8_t gUpdateNsInfoDone = 0xFF;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void OnDataTransferDone(void* pCmd);
Error_t SendDeleteNsAbortIoCmds(uint32_t nsId, uint64_t owner);
Error_t SendDeleteAllNsAbortIoCmds(void);
static Error_t SendClrAllNsLbafs(void);
uint8_t Nvme_getLbafId(uint32_t nsid);
Error_t SendLutNsManageMsg(HostAdminCmdCtx_t* pHostCmd, uint64_t laaStart, uint64_t laaEnd, uint32_t nsId0, uint32_t lbaf, uint32_t auFmt, uint32_t secType, uint32_t type);
Error_t SendBufNsManageMsg(uint32_t nsId0, uint32_t lbaf, uint32_t pi, uint32_t pil);

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
extern bool IslAttached(uint64_t owner, uint32_t cntId);
#if CO_SUPPORT_NVME_MI
extern void NvmeMi_OutBandSetCHDS(uint32_t funId, CHSCF_Type_t flag);
extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
#endif
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
extern void UpdatePersistentNamespaceEvent(void* pCmd, uint32_t cdw10,uint32_t nsId0);
#endif

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    NamespaceManage - Init
**/
//--------------------------------------------------------------------------
SECTION_NSMGR_INFO void NvmeCmd_NvmespaceInit(uint64_t deviceCapacityInByte)
{
    uint32_t nsId0;
    uint8_t  lbaf = DEFAULT_DEVICEDATA_FORMAT;

    MEM_CLR(&gNvmeIfMgr.NsMgr, (sizeof(NsMgrInfo_t)));

    gNvmeIfMgr.NsMgr.tNVMCap = deviceCapacityInByte;
    gNvmeIfMgr.NsMgr.uNVMCap = deviceCapacityInByte;

    Debug_Log(cLogHostNonRw, cLogInfo,("Namespace init tag:%x\n", smSysInfoM7->d.NVMeData.d.Namespace.TAG));

    if (smSysInfoM7->d.NVMeData.d.Namespace.TAG == SI_TAG_NAMESPACE)
    {
        for (nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            MEM_COPY(&gNvmeIfMgr.NsMgr.ns[nsId0], &smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));

            if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
            {
                gNvmeIfMgr.NsMgr.allocatedNsCnt++;
                lbaf = gNvmeIfMgr.NsMgr.ns[nsId0].LBAF;
                gNvmeIfMgr.NsMgr.uNVMCap  -= (uint64_t)gNvmeIfMgr.NsMgr.ns[nsId0].NSZE << LOG2(_deviceDataFormatList[lbaf].lbaDataSize);

                if (gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
                {
                    gNvmeIfMgr.NsMgr.attachedNsCnt++;
                }

                Debug_Log(cLogCommon, cLogAllLevels, ("nsid0:%1x, Attach:%1x, LBAF:%2x, NSZE:%2x_%x, Owner:%x NsAttr:%1x\n",
                      nsId0, gNvmeIfMgr.NsMgr.ns[nsId0].Attach, gNvmeIfMgr.NsMgr.ns[nsId0].LBAF,
                      ((uint32_t)(gNvmeIfMgr.NsMgr.ns[nsId0].NSZE >> 32)), ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsId0].NSZE),
                      ((uint32_t)gNvmeIfMgr.NsMgr.ns[nsId0].Owner), gNvmeIfMgr.NsMgr.ns[nsId0].NsAttr.all));
                TRACELOG_RECORD_INFO(cTrNsManaInfo, &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
            }

        }
    }
    else
    {
        MEM_CLR((U8*)&smSysInfoM7->d.NVMeData.d.Namespace, sizeof(tNAMESPACE));

        for (nsId0 = 0; nsId0 < INIT_NUM_OF_NAMESPACES; nsId0++)
        {
            MEM_COPY(&gNvmeIfMgr.NsMgr.ns[nsId0], &cNamespaceTable[0], sizeof(NvmeNsMgrNamespace_t));
        }

        for (nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            lbaf = gNvmeIfMgr.NsMgr.ns[nsId0].LBAF;
            gNvmeIfMgr.NsMgr.ns[nsId0].hau_shift = _deviceDataFormatList[lbaf].hau_shift;
            gNvmeIfMgr.NsMgr.ns[nsId0].cau_shift = _deviceDataFormatList[lbaf].cau_shift;
            gNvmeIfMgr.NsMgr.ns[nsId0].cau_mask  = _deviceDataFormatList[lbaf].cau_mask ;

            if ((nsId0 <= INIT_NUM_OF_NAMESPACES -1) && gNvmeIfMgr.NsMgr.ns[nsId0].NSZE == U64_MAX)
            {
                 //TODO: Need to consider ramdrive case
                #if (_MEDIA_==MEDIA_DRAM)
                //gNvmeIfMgr.NsMgr.ns[nsId0].NSZE = RAM_DRIVE_LBA_SIZE                    >> _deviceDataFormatList[lbaf].hau_shift;
                gNvmeIfMgr.NsMgr.ns[nsId0].NSZE = (uint64_t)(deviceCapacityInByte / _deviceDataFormatList[lbaf].lbaDataSize);
                #else
                //gNvmeIfMgr.NsMgr.ns[nsId0].NSZE = JEDEC_GB_TO_LBA(gNfInfo.userCapacity) >>  _deviceDataFormatList[lbaf].hau_shift;
                gNvmeIfMgr.NsMgr.ns[nsId0].NSZE = (uint64_t)((deviceCapacityInByte /1)  / _deviceDataFormatList[lbaf].lbaDataSize);
                #endif

                gNvmeIfMgr.NsMgr.ns[nsId0].NCAP = gNvmeIfMgr.NsMgr.ns[nsId0].NSZE;
            }

            gNvmeIfMgr.NsMgr.ns[nsId0].laa_end  = ((gNvmeIfMgr.NsMgr.ns[nsId0].NCAP + _deviceDataFormatList[lbaf].cau_mask) >> _deviceDataFormatList[lbaf].cau_shift) - 1;

            if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
            {
                gNvmeIfMgr.NsMgr.allocatedNsCnt++;
                gNvmeIfMgr.NsMgr.uNVMCap  -= (uint64_t)gNvmeIfMgr.NsMgr.ns[nsId0].NSZE << LOG2(_deviceDataFormatList[lbaf].lbaDataSize);

                gNvmeIfMgr.NsMgr.attachedNsCnt++;
            }
            MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
        }

        smSysInfoM7->d.NVMeData.d.Namespace.TAG                     = SI_TAG_NAMESPACE;

        SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_NsManagementCallBack, FALSE);
    }

    for (nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
    {
        if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
        {
            NsMgrInitNs(nsId0, gNvmeIfMgr.NsMgr.ns[nsId0].NSZE);
            //gNvmeIfMgr.NsMgr.tNVMCap += (uint64_t)gNvmeIfMgr.NsMgr.ns[nsId0].NSZE << LOG2(_deviceDataFormatList[lbaf].lbaDataSize);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    NamespaceManage - Create
**/
//--------------------------------------------------------------------------
DRAM_CODE static void NamespaceManageCreate(HostAdminCmdCtx_t* pHostCmd, uint32_t nsId)
{
    void*    pDataBuffer;
    if (nsId != 0 && nsId != 0xFFFFFFFF) //host shall set this field to 0
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Create, NSID(0x%X) error.\n", nsId));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    pDataBuffer  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(gAdminCmdResMgr.pAdminXferBuff, NS_MGR_DATA_SIZE);

    if (pDataBuffer != NULL)
    {
        if (pHostCmd->miFlag)
        {
            // MI admin command flow
            OnDataTransferDone(pHostCmd);
            return;
        }
        pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        //MEM_CLR(pDataBuffer, NS_MGR_DATA_SIZE);

        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, (void*)((uint32_t)pDataBuffer), NS_MGR_DATA_SIZE, cNoAutoFreeBuffer, &OnDataTransferDone);
    }
    else
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Create, alloc buffer failed.\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    Update NsManagement Info
**/
//--------------------------------------------------------------------------
static void UpdateNsManageInfo(IpcAdminStatusEntry_t* pEntry)
{
    NvmeAdminNamespaceManagementCommand_t* pCdb;
    Error_t  error  = cEcNoError;
    //uint32_t nsId   = pCdb->DW9_0.NSID;
    uint32_t nsId0  = pEntry->param0;
    uint32_t cmdId  = pEntry->hostCmdId;
    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[cmdId];

    if (pEntry->isMiCmd)
    {
        gUpdateNsInfoDone = FALSE;
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
        pCdb = (NvmeAdminNamespaceManagementCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }
    else
        pCdb = (NvmeAdminNamespaceManagementCommand_t*)pHostCmd->adminCmd.ADW;


    Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] UpdateNsInfo: nsid:%X nextStep:%X \n", pCdb->DW9_0.NSID, pHostCmd->nextStep));

    if (pCdb->SEL == cNamespaceDelete)
    {
        if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
        {
            for (nsId0=pHostCmd->nextStep ;nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
            {
                if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
                {
                    pHostCmd->nextStep = nsId0 + 1;

                    gNvmeIfMgr.NsMgr.uNVMCap += CONVERT_TO_BYTE_SIZE(HalNvme_ControllerGetNamespaceSize(nsId0), Nvme_getLbafId(nsId0+1));
                    gNvmeIfMgr.NsMgr.allocatedNsCnt--;
                    if (gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
                    {
                        gNvmeIfMgr.NsMgr.attachedNsCnt--;
                    }
                    MEM_CLR(&gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));

                    // Update lbaf
                    gNvmeIfMgr.NsMgr.ns[nsId0].LBAF = 0xFF;
                    gNvmeIfMgr.NsMgr.ns[nsId0].change = TRUE;
                    gNvmeIfMgr.NsMgr.ns[nsId0].Nmic   = 0;
                    Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Delete: nsid0:%2X FLBA(0x%X) \n", nsId0,
                    gNvmeIfMgr.NsMgr.ns[nsId0].Create, LOW32(HalNvme_ControllerGetNamespaceSize(nsId0)), Nvme_getLbafId(nsId0+1)));

                    //3.Clr ns info table IN Hw Register
                    HalNvme_ControllerEnableNamespace(nsId0, false);
                    HalNvme_ControllerClearNamespaceOwner(nsId0);
                    MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
                    SendLutNsManageMsg(pHostCmd, gNvmeIfMgr.NsMgr.ns[nsId0].laa_start, gNvmeIfMgr.NsMgr.ns[nsId0].laa_end, nsId0, 0, 0, 0, PURGE_FORMAT_DELNAMESPACE);
                    return;
                }
            }
            gUpdateNsInfoDone = TRUE;

        }

        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
        {
            UpdatePersistentNamespaceEvent(pHostCmd, pHostCmd->adminCmd.ADW[10], 0xFFFFFFFF);
        }
        else
        {
            UpdatePersistentNamespaceEvent(pHostCmd, pHostCmd->adminCmd.ADW[10], nsId0);
        }
        #endif

        NvmeCmd_AsynchronousEventPeek(0, cNotice, cNamespaceAttributeChanged);

        #if CO_SUPPORT_NVME_MI
        NvmeMiReceive_SetCHDS(0, cCHSCF_NAC);
        NvmeMi_OutBandSetCHDS(0, cCHSCF_NAC);
        #endif
    }

    if (pEntry->isMiCmd)
    {
        if ((pCdb->SEL == cNamespaceDelete) && gUpdateNsInfoDone)
        {
            TransferMiResp(pHostCmd, NULL, 0x0);
        }
        else
        {
            TransferMiResp(pHostCmd, NULL, 0x0);
        }
    }
    else
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);

}

//-----------------------------------------------------------------------------
/**
    @brief Send Lut Format Msg to other core
**/
//-----------------------------------------------------------------------------
Error_t SendLutNsManageMsg(HostAdminCmdCtx_t* pHostCmd, uint64_t laaStart, uint64_t laaEnd, uint32_t nsId0, uint32_t lbaf, uint32_t auFmt, uint32_t secType, uint32_t type)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly  = 1,
        .hostCmdId     = pHostCmd->intCmdId,
        .pCallBack     = (IpcCallback_t)(&UpdateNsManageInfo),
        .opCode        = cLutOpFormat,
        .isMiCmd       = pHostCmd->miFlag
    };


    ipcAdminCmdEntry.internal.formatMsg.toLut.lbaf     = lbaf;
    ipcAdminCmdEntry.internal.formatMsg.toLut.nsId0    = nsId0;
    ipcAdminCmdEntry.internal.formatMsg.toLut.secType  = secType;
    ipcAdminCmdEntry.internal.formatMsg.toLut.type     = type;
    ipcAdminCmdEntry.internal.formatMsg.toLut.entryCnt = (type == PURGE_FORMAT_CRENAMESPACE)? 0 : 1;
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaS_L   = U64_TO_U32_L(laaStart);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaS_U   = U64_TO_U32_H(laaStart);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaE_L   = U64_TO_U32_L(laaEnd);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaE_U   = U64_TO_U32_H(laaEnd);
    ipcAdminCmdEntry.internal.reqCnt                   = 0;
    ipcAdminCmdEntry.internal.opc                      = cLutOpFormat;



    result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Send Lut Format Msg to other core
**/
//-----------------------------------------------------------------------------
Error_t SendBufNsManageMsg(uint32_t nsId0, uint32_t lbaf, uint32_t pi, uint32_t pil)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.opCode        = cBufferOpFormat;
    ipcAdminCmdEntry.nscreate.nsid = nsId0;
    ipcAdminCmdEntry.nscreate.dw10 = (lbaf | (pi << 5) | (pil << 8));

    result = HostAdmin_SendIpcMessage(cAdBuff_SqAdminStatus,  (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    return result;
}

//-----------------------------------------------------------------------------
/**
    NamespaceManage - Delete
**/
//--------------------------------------------------------------------------
DRAM_CODE static void NamespaceManageDelete(HostAdminCmdCtx_t* pHostCmd, uint32_t nsid)
{
    uint64_t laaS, laaE;
    uint32_t owner = 0;
    uint32_t nsId0 = nsid - 1;
    uint32_t nsCreate = 0;

    if ((nsid == 0) || ((nsid != 0xFFFFFFFF) && (nsid > SUP_NUM_OF_NAMESPACES)))
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Delete, Invalid nsid(0x%X).\n", nsid));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    pHostCmd->nextStep = 0;

    if (nsid == 0xFFFFFFFF) // delete all namespaces
    {
        //check if all the ns are detached, if not do not delete the ns
        for (nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
            {
                nsCreate = true;
                if(NvmeCmd_IsNsWriteProtected(nsId0))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
        }

        if (!nsCreate)
        {
            if (pHostCmd->miFlag)
            {
                TransferMiResp(pHostCmd, NULL, 0x0);
            }
            return;
        }

        for (nsId0 = 0 ;nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            if (gNvmeIfMgr.NsMgr.ns[nsId0].Create)
            {
                pHostCmd->nextStep = nsId0 + 1;
                break;
            }
        }
    }
    else
    {
        if (!gNvmeIfMgr.NsMgr.ns[nsId0].Create)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    gNvmeIfMgr.NsMgr.uNVMCap += CONVERT_TO_BYTE_SIZE(HalNvme_ControllerGetNamespaceSize(nsId0), Nvme_getLbafId(nsId0+1));
    gNvmeIfMgr.NsMgr.allocatedNsCnt--;

    if (gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
    {
        gNvmeIfMgr.NsMgr.attachedNsCnt--;
    }

    laaS = gNvmeIfMgr.NsMgr.ns[nsid - 1].laa_start;
    laaE = gNvmeIfMgr.NsMgr.ns[nsid - 1].laa_end;
    MEM_CLR(&gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));

    // Update lbaf
    gNvmeIfMgr.NsMgr.ns[nsId0].LBAF   = 0xFF;
    gNvmeIfMgr.NsMgr.ns[nsId0].change = TRUE;
    gNvmeIfMgr.NsMgr.ns[nsId0].Nmic   = 0;

    Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Delete: nsid0:%2X FLBA(0x%X) \n", nsId0,
            gNvmeIfMgr.NsMgr.ns[nsId0].Create, LOW32(HalNvme_ControllerGetNamespaceSize(nsId0)), Nvme_getLbafId(nsId0+1)));

    //3.Clr ns info table IN Hw Register
    HalNvme_ControllerEnableNamespace(nsId0, false);
    HalNvme_ControllerClearNamespaceOwner(nsId0);

    MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
    //smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesCreated  = gNvmeIfMgr.NsMgr.allocatedNsCnt;
    //smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesAttached = gNvmeIfMgr.NsMgr.attachedNsCnt;
    //smSysInfoM7->d.NVMeData.d.Namespace.uNVMCAP                 = gNvmeIfMgr.NsMgr.uNVMCap;
    NsManagement_SendNsInfo(cNsMgrOpcSetNsInfo, 0xFF, nsId0);

    SendLutNsManageMsg(pHostCmd, laaS, laaE, nsId0, 0, 0, 0, PURGE_FORMAT_DELNAMESPACE);

    #if CO_SUPPORT_DEVICE_SELF_TEST
    DST_Completion(cDSTAbortNamespace);
    #endif

    pHostCmd->ctx.attr.all |= ATTR_OVERLAPPED;
}

//-----------------------------------------------------------------------------
/**
    Namespace Management - Admin 0Dh

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO void NvmeCmd_NamespaceManagement(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminNamespaceManagementCommand_t * pFwCmd;
    uint32_t nsid;

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType    = pHostCmd->miXferType;
        gMiAdminInfo[gMiAdminXferType].miBufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pFwCmd = (NvmeAdminNamespaceManagementCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
        pFwCmd = REINTERPRET_CAST(NvmeAdminNamespaceManagementCommand_t *, NvmeCmd_GetAdminCmdPointer());

    nsid = pFwCmd->DW9_0.NSID;

    Debug_Log(cLogHostNonRw, cLogInfo,("%s SEL=%X, nsid=%X, csi:%x\n", __FUNCTION__, pFwCmd->SEL, nsid, pFwCmd->csi));


    switch(pFwCmd->SEL)
    {
        case cNamespaceCreate:
            if (pFwCmd->csi == 0)
            {
                NamespaceManageCreate(pHostCmd, nsid);
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

         case cNamespaceDelete:
            NamespaceManageDelete(pHostCmd, nsid);
            break;

         default:
            Debug_Log(cLogHostNonRw, cLogInfo,("Invalid NS MGR command, nsid(0x%X), SEL(0x%X).\n", nsid, pFwCmd->SEL));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO void NsMgrInitNs(uint32_t nsId0, uint64_t nsze)
{
    NvmeNamespacePreset_t nsPrstInfo;
    uint64_t blba                 = 0;
    NvmeNamespaceBaseLba_t* pBlba = (NvmeNamespaceBaseLba_t *)(&blba);
    uint8_t ControllerIdx         = 0;

    pBlba->b.lba   = 0;

    if (DeviceDataFormat_GetAesEnableStatus(gNvmeIfMgr.NsMgr.ns[nsId0].LBAF) == 1)
    {
        pBlba->b.nsId1 = nsId0 + 1;
    }
    else
    {
        pBlba->b.nsId1 = 0;
    }

    // Set NS Preset
    nsPrstInfo.all           = 0;
    nsPrstInfo.b.LBAF        = gNvmeIfMgr.NsMgr.ns[nsId0].LBAF;
    nsPrstInfo.b.PI          = gNvmeIfMgr.NsMgr.ns[nsId0].PI;
    nsPrstInfo.b.PIL         = gNvmeIfMgr.NsMgr.ns[nsId0].PIL;
    nsPrstInfo.b.RM          = READ_MODE;
    nsPrstInfo.b.MS          = gNvmeIfMgr.NsMgr.ns[nsId0].MS;

    if (nsPrstInfo.b.MS == cNvmeMetaDataDix)
    {
        HalNvme_ControllerSetNsInfo(nsId0, blba, nsze, CONVERT_TO_BLOCK_CNT_DIX(HOST_MDTS, gNvmeIfMgr.NsMgr.ns[nsId0].LBAF), 0, 1);
    }
    else
    {
        HalNvme_ControllerSetNsInfo(nsId0, blba, nsze, CONVERT_TO_BLOCK_CNT_DIF(HOST_MDTS, gNvmeIfMgr.NsMgr.ns[nsId0].LBAF), 0, 1);
    }
    HalNvme_ControllerSetNsPreset(nsId0, nsPrstInfo);
    // TODO:if need support DPS,save related info.

    //Set Namespace Owner (Physical or virtual Function)
    if(gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
    {
        #if SUPPORT_SRIOV
        for(uint32_t fid = 0; fid < NUMBER_OF_HW_FUNC; fid++)
        {
            if((gNvmeIfMgr.NsMgr.ns[nsId0].Owner) & (((uint64_t)1) << (fid)))
            {
                ControllerIdx = fid;
                break;
            }
        }
        #else
        ControllerIdx = FFS(gNvmeIfMgr.NsMgr.ns[nsId0].Owner);
        #endif
        HalNvme_ControllerSetNamespaceOwner(nsId0, ControllerIdx, true);
    }
    // Send update NS INFO
    NsManagement_SendNsInfo(cNsMgrOpcSetNsInfo, 0xFF, nsId0);
}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO Error_t NsMgrCreateNs(NvmeIdentifyNamespace_t *pIdentifyNamespace, uint32_t nsId0, uint64_t nsze)
{
    Error_t result = cEcNoError;

    gNvmeIfMgr.NsMgr.uNVMCap -= ((uint64_t)CONVERT_TO_BYTE_SIZE(nsze, pIdentifyNamespace->FLBAS));
    //gNvmeIfMgr.NsMgr.tNVMCap += ((uint64_t)CONVERT_TO_BYTE_SIZE(nsze, pIdentifyNamespace->FLBAS));
    gNvmeIfMgr.NsMgr.allocatedNsCnt++;

    //Setup f/w Namspace Table
    gNvmeIfMgr.NsMgr.ns[nsId0].NSZE       = pIdentifyNamespace->NSZE;
    gNvmeIfMgr.NsMgr.ns[nsId0].NCAP       = pIdentifyNamespace->NCAP;
    gNvmeIfMgr.NsMgr.ns[nsId0].LBAF       = pIdentifyNamespace->FLBAS & 0xF;
    gNvmeIfMgr.NsMgr.ns[nsId0].Nmic       = pIdentifyNamespace->NMIC;
    gNvmeIfMgr.NsMgr.ns[nsId0].MS         = pIdentifyNamespace->FLBAS_METADATA_LBA_END;
    gNvmeIfMgr.NsMgr.ns[nsId0].PI         = pIdentifyNamespace->PI;
    gNvmeIfMgr.NsMgr.ns[nsId0].PIL        = pIdentifyNamespace->PIL;
    gNvmeIfMgr.NsMgr.ns[nsId0].Create     = 1;
    gNvmeIfMgr.NsMgr.ns[nsId0].Attach     = 0;
    gNvmeIfMgr.NsMgr.ns[nsId0].hau_shift  = _deviceDataFormatList[pIdentifyNamespace->FLBAS & 0xF].hau_shift;
    gNvmeIfMgr.NsMgr.ns[nsId0].cau_shift  = _deviceDataFormatList[pIdentifyNamespace->FLBAS & 0xF].cau_shift;
    gNvmeIfMgr.NsMgr.ns[nsId0].cau_mask   = _deviceDataFormatList[pIdentifyNamespace->FLBAS & 0xF].cau_mask;

    // Calculate Laa start and Laa End to send trim Msg
    gNvmeIfMgr.NsMgr.ns[nsId0].laa_start = 0;
    gNvmeIfMgr.NsMgr.ns[nsId0].laa_end   = ((gNvmeIfMgr.NsMgr.ns[nsId0].NCAP + _deviceDataFormatList[pIdentifyNamespace->FLBAS & 0xF].cau_mask) >> _deviceDataFormatList[pIdentifyNamespace->FLBAS & 0xF].cau_shift) -1;

	// Set NS info

    uint64_t blba;
    NvmeNamespaceBaseLba_t* pBlba = (NvmeNamespaceBaseLba_t *)&blba;
    pBlba->b.lba = 0;
    if (DeviceDataFormat_GetAesEnableStatus(pIdentifyNamespace->FLBAS) == 1)
    {
        pBlba->b.nsId1 = nsId0 + 1;
    }
    else
    {
        pBlba->b.nsId1 = 0;
    }

    // Set NS Preset
    NvmeNamespacePreset_t nsPrstInfo;
    nsPrstInfo.all    = 0;
    nsPrstInfo.b.LBAF = pIdentifyNamespace->FLBAS;
    nsPrstInfo.b.PI   = pIdentifyNamespace->PI;
    nsPrstInfo.b.PIL  = pIdentifyNamespace->PIL;
    nsPrstInfo.b.RM   = READ_MODE;
    nsPrstInfo.b.MS   = pIdentifyNamespace->FLBAS_METADATA_LBA_END;

    if (nsPrstInfo.b.MS == cNvmeMetaDataDix)
    {
        HalNvme_ControllerSetNsInfo(nsId0, blba, nsze, CONVERT_TO_BLOCK_CNT_DIX(HOST_MDTS, pIdentifyNamespace->FLBAS), 0, 1);
    }
    else
    {
        HalNvme_ControllerSetNsInfo(nsId0, blba, nsze, CONVERT_TO_BLOCK_CNT_DIF(HOST_MDTS, pIdentifyNamespace->FLBAS), 0, 1);
    }
    HalNvme_ControllerSetNsPreset(nsId0, nsPrstInfo);
    /*TODO: 1.if need support DPS,save related info.

        3. Send LUT to Update L2P Table (Opcode == Trim?)

        //Trim_All(pHcmdQ, nsId0);
        //TODO: UNCT need modfiy
        // UNCT_CHECK_DO_DELETE(gNvmeIfMgr.ns[nsId0].table.laa_start << HAU_PER_CAU_SFT, (gNvmeIfMgr.ns[nsId0].table.laa_end - gNvmeIfMgr.ns[nsId0].table.laa_start) << HAU_PER_CAU_SFT, ENABLE);

	    Update namespace transfer done need to further design.*/

    //Update sysinfo namespace Table
    //smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesCreated  = gNvmeIfMgr.NsMgr.allocatedNsCnt;
	//smSysInfoM7->d.NVMeData.d.Namespace.uNVMCAP = gNvmeIfMgr.NsMgr.uNVMCap;

     MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));

    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_NsManagementCallBack, FALSE);

    //Send update NS INFO
    NsManagement_SendNsInfo(cNsMgrOpcSetNsInfo, 0xFF, nsId0);

    return result;
}

/**
 *  Called when the data transfer completed.
 *
 *  @param[in ] pHostCmd  the command
 */
SECTION_NSMGR_INFO static void OnDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeIdentifyNamespace_t * pIdentifyNamespace;
    NvmeSdb_t*  pSdb = &pHostCmd->sdb;
    Error_t    result;
    uint32_t nsid = 0x00;
    uint64_t blba = 0;

    if (pHostCmd->miFlag)
        pIdentifyNamespace = (NvmeIdentifyNamespace_t *)&smMiAdminXferBuf;
    else
        pIdentifyNamespace = (NvmeIdentifyNamespace_t *)pHostCmd->ctx.bufferStartAddr;

    Debug_Log(cLogHostNonRw, cLogInfo,("[NS ] Create NSZE:%2X_%X, flbas:%2X, nmic:%1x, pi:%1x, tNVMCap:%4X_%X, uNVMCap:%4X_%X\n",
        //pHostCmd->ctx.bufferStartAddr,
        HIGH32(pIdentifyNamespace->NSZE), LOW32(pIdentifyNamespace->NSZE),
        pIdentifyNamespace->FLBAS,pIdentifyNamespace->NMIC, pIdentifyNamespace->PI,
        HIGH32(gNvmeIfMgr.NsMgr.tNVMCap), LOW32(gNvmeIfMgr.NsMgr.tNVMCap),
        HIGH32(gNvmeIfMgr.NsMgr.uNVMCap), LOW32(gNvmeIfMgr.NsMgr.uNVMCap)));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        if ((pIdentifyNamespace->FLBAS) >= cMaxNumberOfDeviceDataFormats)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create FLBAS(0x%X) invalid.\n", pIdentifyNamespace->FLBAS));
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (pIdentifyNamespace->NMIC)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create NMIC(0x%X) invalid.\n", pIdentifyNamespace->NMIC));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
	    }

        if (!DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)pIdentifyNamespace->FLBAS))
        {
            if (pIdentifyNamespace->PI != 0)
            {
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            pIdentifyNamespace->PIL    = 0;
            pIdentifyNamespace->MC.all = 0;
        }
        else
        {
            if (pIdentifyNamespace->PI > 3)
            {
                Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create PI(0x%X).\n", pIdentifyNamespace->PI));
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            if((pIdentifyNamespace->PI) && !(NVME_DATA_PROT_CAPS & (1<<(pIdentifyNamespace->PI-1))))
            {
                Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create PI(0x%X) not support.\n", pIdentifyNamespace->PI));
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }

            // Protection Information Location PIL=1:first bytes, PIL=0:last bytes
            if (pIdentifyNamespace->PI)
            {
                if ((pIdentifyNamespace->PIL && (CO_SUPPORT_META_FIRST_BYTES == false)) ||
                    (!pIdentifyNamespace->PIL && (CO_SUPPORT_META_LAST8_BYTES == false)))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
        }

        if (pIdentifyNamespace->NCAP < pIdentifyNamespace->NSZE)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create Request NCAP(0x%X)(%X) out of range(0x%X)(%X).\n", HIGH32(pIdentifyNamespace->NCAP), LOW32(pIdentifyNamespace->NCAP), HIGH32(pIdentifyNamespace->NSZE), LOW32(pIdentifyNamespace->NSZE)));
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cThinProvisioningNotSupported, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (pIdentifyNamespace->NCAP > pIdentifyNamespace->NSZE)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create Request NCAP(0x%X)(%X) out of range(0x%X)(%X).\n", HIGH32(pIdentifyNamespace->NCAP), LOW32(pIdentifyNamespace->NCAP), HIGH32(pIdentifyNamespace->NSZE), LOW32(pIdentifyNamespace->NSZE)));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (pIdentifyNamespace->NSZE == 0)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create Request NSZE == 0).\n"));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (DeviceDataFormat_GetLbaDataSize(pIdentifyNamespace->FLBAS) == 512)
        {
            uint64_t align4kMask = 0xFFF;
            if ((pIdentifyNamespace->NSZE << 9) & align4kMask)
            {
                Debug_Log(cLogHostNonRw, cLogInfo,("[NS ] Create not align 4k\n"));
                pIdentifyNamespace->NCAP = pIdentifyNamespace->NSZE = (((pIdentifyNamespace->NSZE << 9) + align4kMask) & ~(align4kMask)) >> 9;
            }
        }

        if (CONVERT_TO_BYTE_SIZE(pIdentifyNamespace->NSZE, pIdentifyNamespace->FLBAS) > (gNvmeIfMgr.NsMgr.uNVMCap))
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create Request NSZE(0x%X) exceeds capacity (%X_%X).\n", pIdentifyNamespace->NSZE, U64_TO_U32_H(gNvmeIfMgr.NsMgr.uNVMCap), U64_TO_U32_L(gNvmeIfMgr.NsMgr.uNVMCap)));
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cNamespaceInsufficientCapacity, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (gNvmeIfMgr.NsMgr.allocatedNsCnt >= SUP_NUM_OF_NAMESPACES)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR Create Request NSZE(0x%X) NS count out of range(allocated 0x%X NS, support 0x%X).\n", pIdentifyNamespace->NSZE, gNvmeIfMgr.NsMgr.allocatedNsCnt, NUMBER_OF_SUPPORTED_NS));
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cNamespaceIdentifierUnavailable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        for (nsid = 0; nsid < SUP_NUM_OF_NAMESPACES; nsid++)
        {
            if (!gNvmeIfMgr.NsMgr.ns[nsid].Create)
            {
                Debug_Log(cLogHostNonRw, cLogInfo,("[NS  ] Create alloc nsid(0x%X) for the new ns.\n", nsid+1));

                //Calc BLBA
                #if(1)
                blba = 0;
                #else
                blba = NsManagement_CalcNsBlba(index, pIdentifyNamespace->NSZE, pIdentifyNamespace->FLBAS);
                #endif

               /* Debug_Log(cLogHostNonRw, cLogInfo,("the new ns(0x%X) slba(0x%X), lbaf(0x%X) NSZE(%08X_%08X)\n Unallocated Capacity(%08X_%08X).\n", nsid, blba, pIdentifyNamespace->FLBAS,
                U64_TO_U32_H(pIdentifyNamespace->NSZE),
                U64_TO_U32_L(pIdentifyNamespace->NSZE),
                //CONVERT_TO_BYTE_SIZE(pIdentifyNamespace->NSZE, pIdentifyNamespace->FLBAS),
                U64_TO_U32_H(gNvmeIfMgr.NsMgr.uNVMCap),
                U64_TO_U32_L(gNvmeIfMgr.NsMgr.uNVMCap)));*/

                result = NsMgrCreateNs(pIdentifyNamespace, nsid, pIdentifyNamespace->NSZE);
                TRACELOG_RECORD_INFO(cTrNsManaInfo, &gNvmeIfMgr.NsMgr.ns[nsid], sizeof(NvmeNsMgrNamespace_t));

                pHostCmd->ctx.attr.b.xferEoC      = cXferEocManual;
                SendLutNsManageMsg(pHostCmd, gNvmeIfMgr.NsMgr.ns[nsid].laa_start, gNvmeIfMgr.NsMgr.ns[nsid].laa_end, nsid, pIdentifyNamespace->FLBAS, 0, 0, PURGE_FORMAT_CRENAMESPACE);
                SendBufNsManageMsg(nsid, pIdentifyNamespace->FLBAS, pIdentifyNamespace->PI, pIdentifyNamespace->PIL);
                //return Namesapce id which be created in Completion queue entry DW0
                pSdb->DW0 = nsid + 1;

                #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
                    UpdatePersistentNamespaceEvent(pHostCmd, pHostCmd->adminCmd.ADW[10], nsid);
                #endif

                return;
            }
        }

        Debug_Log(cLogHostNonRw, cLogInfo,("All nsid out of use(0x%X).\n", nsid));
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cNamespaceIdentifierUnavailable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR create, get data from host failed.\n"));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
   @Brief Get the specified NS LBA Format ID

   @param[in ]  nsId        NS ID

   @return      LBA Format ID
 */
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO uint8_t Nvme_getLbafId(uint32_t nsid)
{
    return gNvmeIfMgr.NsMgr.ns[nsid - 1].LBAF & 0xF;
}

//-----------------------------------------------------------------------------
/**
   @Brief Send abort IO Cmd to protocal core to abort IO Cmds on the deleted NS and its refered Functions

   @param[in ]  nsId        NS ID
   @param[in ]  owner       NS owner ID

   @return      error info
 */
//-----------------------------------------------------------------------------
/*SECTION_NSMGR_INFO Error_t SendDeleteNsAbortIoCmds(uint32_t nsId, uint64_t owner)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    uint32_t param1;

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcNsManagement
    };
    ipcAdminCmdEntry.internal.msg[0] = cNsMgrOpcNsDelAbortIo;
    ipcAdminCmdEntry.internal.msg[1] = nsId;
    ipcAdminCmdEntry.internal.msg[2] = (uint32_t)owner;
    ipcAdminCmdEntry.internal.msg[3] = owner >> 32;
    result = HostAdmin_SendIpcMessage(cAdminC0IpcToPp, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR command send abort IO cmd Msg, nsid(0x%X), owner(0x%X).\n", nsId, owner));

    return result;
}*/

//-----------------------------------------------------------------------------
/**
   @Brief Send abort IO Cmd to protocal core to abort all IO Cmds before delete all Cmds

   @param[in ]  none

   @return      error info
 */
//-----------------------------------------------------------------------------
/*SECTION_NSMGR_INFO Error_t SendDeleteAllNsAbortIoCmds(void)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcNsManagement
    };
    ipcAdminCmdEntry.internal.msg[0] = cNsMgrOpcAllNsDelAbortIo;
    result = HostAdmin_SendIpcMessage(cAdminC0IpcToPp, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR command send abort IO cmd Msg.\n"));

    return result;
}*/

//-----------------------------------------------------------------------------
/**
   @Brief Send NS info to protocal core

   @param[in ]  nsId        NS ID
   @param[in ]  lbaf        LBA Format

   @return      error info
 */
//-----------------------------------------------------------------------------
/*SECTION_NSMGR_INFO static Error_t SendClrAllNsLbafs(void)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    uint32_t param1;

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcNsManagement
        .internal.reqSubOpc = cNsMgrOpcClrAllNsLbaf;
    };
    //ipcAdminCmdEntry.internal.msg[0] = cNsMgrOpcClrAllNsLbaf;

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR command send Clr all NS LBAFs.\n"));

    return result;
}*/

//-----------------------------------------------------------------------------
/**
   @Brief Send NS info to protocal core

   @param[in ]  nsId        NS ID
   @param[in ]  lbaf        LBA Format

   @return      error info
 */
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO Error_t NsManagement_SendNsInfo(uint8_t ReqOpc, uint8_t ReqSubOpc, uint32_t nsId0)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly          = 1,
        .internal.opc          = cIpcOpcNsManagement,
        .internal.reqOpc       = ReqOpc,
        .internal.reqSubOpc    = ReqSubOpc
    };


    switch(ReqOpc)
    {
        case cNsMgrOpcSetNsInfo:
            ipcAdminCmdEntry.internal.msg[0] = nsId0;
            //Covert Namespace Table Address from M7 to R8
            ipcAdminCmdEntry.internal.msg[1] = ((uint32_t)NvmeCmd_GetNsTableAddr(nsId0) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR);//CONVERT_DTCM_ADDR_M7C0_TO_R8((uint32_t)NvmeCmd_GetNsTableAddr(nsId));
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            //Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR command send NS INFO to PP, nsid(0x%X), lbaf(0x%X) Addr(%x_%x).\n", nsId, gNvmeIfMgr.NsMgr.ns[nsId].LBAF, ipcAdminCmdEntry.internal.msg[1], gNvmeIfMgr.NsMgr.ns));
            break;

        case cNsMgrOpcSetNsWriteProtect:
            ipcAdminCmdEntry.internal.msg[0] = nsId0;
            ipcAdminCmdEntry.internal.msg[1] = gNvmeIfMgr.NsMgr.ns[nsId0].NsAttr.all;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
            break;

        case cLutUpdateNspc:
            // TODO Send what info to LUT

        default:
            break;
    }
    return result;
}

DRAM_CODE void NvmeCmd_NsManagementCallBack(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    Debug_Log(cLogNvme, cLogInfo,("NvmeCmd_NsManagementCallBack P0:%x P1:%x\n", pIpcStsEntry->param0, pIpcStsEntry->param1));
    // NvmeCmd_AdminComplete(pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);


    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);

}

/*SECTION_NSMGR_INFO void NsManagement_SaveNsInfo(uint32_t nsId, uint32_t lbaf)
{
    uint8_t org = gNvmeIfMgr.NsMgr.ns[nsId - 1].LBAF;
    if ((nsId - 1) % 2 == 0)
    {
        org &= 0xF0;
        org |= lbaf;
        gNvmeIfMgr.NsMgr.nsLbaf.lbaf[(nsId - 1) / 2] = org;
    }
    else
    {
        org &= 0x0F;
        org |= (lbaf << 4);
        gNvmeIfMgr.NsMgr.nsLbaf.lbaf[(nsId - 1) / 2] = org;
    }
}
*/

/*SECTION_NSMGR_INFO uint32_t NsManagement_CalcNsBlba(uint32_t nsIndex, uint32_t nsze, uint32_t flba)
{
    if (nsIndex == 0)
    {
        return 0;
    }

    uint32_t preNsze = HalNvme_ControllerGetNamespaceSize(nsIndex - 1);
    uint32_t preSlba = HalNvme_ControllerGetNamespaceBaseLba(nsIndex - 1);
    NvmeNamespacePreset_t nsPrstInfo;
    nsPrstInfo.all = HalNvme_ControllerGetNamespacePreset(nsIndex - 1);
    uint32_t prelbasize = GET_LBA_SIZE(nsPrstInfo.b.LBAF);
    uint32_t curlbasize = GET_LBA_SIZE(flba);
    uint64_t total = (preNsze + preSlba) * prelbasize;
    uint32_t slba = (total / curlbasize);

    Debug_Log(cLogHostNonRw, cLogInfo,("NsManagement_CalcNsBlba input nsIndex(0x%X), flba(0x%X), prelbasize(0x%X), curlbasize(0x%X).\n", nsIndex, flba, prelbasize, curlbasize));
    Debug_Log(cLogHostNonRw, cLogInfo,("AFTER NsManagement_CalcNsBlba preNsze(0x%X), preSlba(0x%X), prelbasize(0x%X), total(%X), slba(%X).\n", preNsze, preSlba, prelbasize, total, slba));

    return slba;
}*/
