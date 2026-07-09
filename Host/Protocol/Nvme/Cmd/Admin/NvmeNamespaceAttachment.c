// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This file contains information that is confidential and proprietary to Marvell
//  International Ltd. Commercial use of this code is subject to licensing terms
//  and is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates. Distribution subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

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

#include "MemIo.h"
#include "NvmeNamespaceAttachment.h"
#include "NvmeNamespaceManagement.h"
#include "NvmeAsynchronousEventRequest.h"
#include "HalNvmeController.h"
#include "HostAdminVar.h"
#include "Host.h"
#include "DeviceDataFormat.h"
#include "AdminProcessorIpc.h"
#include "HostAdminVar.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "NvmeMiReceive.h"
#include "FirmwareConfig.h"
#include "RegPcie.h"
#include "NvmeDeviceSelfTest.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define ATTACH_DATA_SIZE    (4096)
#define GET_NMIC(index)     (gNvmeIfMgr.NsMgr.ns[index].Nmic)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static void OnDataTransferDone(void* pCmd);
static uint8_t AttachController(uint32_t nsId, const NvmeControllerList_t* pControllerList);
static uint8_t DetachController(uint32_t nsId, const NvmeControllerList_t* pControllerList);
static Error_t SendAbortChangedNsIoCmd(uint32_t nsId, uint32_t fid);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if CO_SUPPORT_NVME_MI
extern void NvmeMi_OutBandSetCHDS(uint32_t funId, CHSCF_Type_t flag);
#endif
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Namespace Attachment - Admin 15h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO void NvmeCmd_NamespaceAttachment(HostAdminCmdCtx_t* pHostCmd)
{
    void* pDataBuffer;
    NvmeAdminNamespaceAttachmentCommand_t * pFwCmd;
    uint32_t nsId;
    uint32_t nsIndex;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pFwCmd = (NvmeAdminNamespaceAttachmentCommand_t *)&smMiAdmin64Byte[bufIndex];
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
        pFwCmd = REINTERPRET_CAST(NvmeAdminNamespaceAttachmentCommand_t *, NvmeCmd_GetAdminCmdPointer());

    nsId = pFwCmd->DW9_0.NSID;
    nsIndex = nsId - 1;

    Debug_Log(cLogHostNonRw, cLogInfo,("%s SEL=%X, nsId=%X\n", __FUNCTION__, pFwCmd->SEL, nsId));

    if (!(pHostCmd->miFlag))
    {//DW0 of MI packet is different from DW0 of Nvme packet
        if((pFwCmd->DW9_0.FUSE != 0) ||(pFwCmd->DW9_0.PSDT!= 0) || (nsId == 0xFFFFFFFF))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES) )
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM, invalid nsid(0x%X).\n", nsId));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    else if (!(gNvmeIfMgr.NsMgr.ns[nsIndex].Create))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    else
    {
        pDataBuffer  = (void*)gAdminCmdResMgr.pAdminXferBuff;

        // if (pDataBuffer != NULL)
        // {
        //     pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        //     MEM_CLR(pDataBuffer, ATTACH_DATA_SIZE);
        //     NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, (void*)((uint32_t)pDataBuffer), ATTACH_DATA_SIZE, cAutoFreeBuffer, &OnDataTransferDone);
        // }
        // else
        // {
        //     Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM, alloc buffer failed.\n"));
        //     pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        // }
        if (pDataBuffer == NULL)
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM, alloc buffer failed.\n"));
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        if (pHostCmd->miFlag)
        {
            // MI admin command flow
            OnDataTransferDone(pHostCmd);
            if (pHostCmd->ctx.error == cEcNoError)
            {
                TransferMiResp(pHostCmd, NULL, 0x0);
            }
            return;
        }
        pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        MEM_CLR(pDataBuffer, ATTACH_DATA_SIZE);
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, (void*)((uint32_t)pDataBuffer), ATTACH_DATA_SIZE, cAutoFreeBuffer, &OnDataTransferDone);
    }
}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Called when the data transfer completed.

    @param[in ] pHostCmd  the command
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO static void OnDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeAdminNamespaceAttachmentCommand_t * pFwCmd;
    NvmeControllerList_t* pControllerList;
    uint32_t nsId  = 0x00;
    uint8_t status = 0;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pFwCmd = (NvmeAdminNamespaceAttachmentCommand_t *)&smMiAdmin64Byte[bufIndex];
        pControllerList = (NvmeControllerList_t *)&smMiAdminXferBuf;
    }
    else
    {
        pFwCmd = REINTERPRET_CAST(NvmeAdminNamespaceAttachmentCommand_t *, NvmeCmd_GetAdminCmdPointer());
        pControllerList = (NvmeControllerList_t *)pHostCmd->ctx.bufferStartAddr;
    }

    nsId = pFwCmd->DW9_0.NSID;

    if (pHostCmd->ctx.error == cEcNoError)
    {
        switch (pFwCmd->SEL)
        {
            case cAttach:
                status = AttachController(nsId, pControllerList);
                if (status != 0)
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(status, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                //else: TODO:ASYNC notice NS attribute changed
                break;

            case cDetach:
                status = DetachController(nsId, pControllerList);
                if (status != 0)
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(status, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
               //else: TODO:ASYNC notice NS attribute changed
               break;

            default:
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }
    }
    else
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM command data transfer error(0x%X), nsid(0x%X), SEL(0x%X).\n", pHostCmd->ctx.error, nsId, pFwCmd->SEL));
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cDataTransferError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if(pHostCmd->ctx.error == cEcNoError)
    {
        //TODO : Upadate Sysinfo Namespace Table and send to host
        MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId - 1], &gNvmeIfMgr.NsMgr.ns[nsId - 1], sizeof(NvmeNsMgrNamespace_t));
        //SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
        SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_NsAttachmentCallBack, FALSE);
        NsManagement_SendNsInfo(cNsMgrOpcSetNsInfo, 0xFF, nsId - 1);
        NvmeCmd_AsynchronousEventPeek(0, cNotice, cNamespaceAttributeChanged);
        #if CO_SUPPORT_NVME_MI
        NvmeMiReceive_SetCHDS(0, cCHSCF_NAC);
        NvmeMi_OutBandSetCHDS(0, cCHSCF_NAC);
        #endif
    }

}

//-----------------------------------------------------------------------------
/**
    Set the specified namespace attach to the controllers which is in the controller list.
    If failure, return failure status

    @param[in ] nsId                       namespace ID
    @param[in ] pControllerList            controller list

    @return the failure status
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO static uint8_t AttachController(uint32_t nsId, const NvmeControllerList_t* pControllerList)
{
    uint16_t listIndex;
    uint32_t nsIndex;

    Debug_Log(cLogHostNonRw, cLogInfo,("%s  nsid(0x%x), NUM_CNTID(0x%x).\n", __FUNCTION__, nsId, pControllerList->NUM_CNTID));
    if (pControllerList->NUM_CNTID != 1)
    {
        return ((uint8_t)cControllerListInvalid);
    }

    nsIndex = nsId - 1;
    uint64_t owner = 0;
    uint32_t fid;

    for (listIndex = 0; listIndex < pControllerList->NUM_CNTID; listIndex++)
    {
        if (PF_CNTID && (pControllerList->CNTID[listIndex] < PF_CNTID))
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM CNTID == 0\n"));
            return ((uint8_t)cControllerListInvalid);
        }
#if CO_SUPPORT_VIRTUALIZATION
        if ((pControllerList->CNTID[listIndex] > PF_CNTID) && (rPciePfX4.statusControl.b.SRIOV_VF_ENABLE == 0))
        {
            return ((uint8_t)cControllerListInvalid);
        }
#endif

        owner = HalNvme_ControllerGetNamespaceOwner(nsIndex);
        fid = pControllerList->CNTID[listIndex] - PF_CNTID;

        if ((fid >= NUMBER_OF_HW_FUNC)
#if CO_SUPPORT_VIRTUALIZATION
          || (!BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, fid))
#endif
        )
        {
            return ((uint8_t)cControllerListInvalid);
        }
        
        if (Nvme_IsAttached(owner, fid))
        {
            return ((uint8_t)cNamespaceAlreadyAttached);
        }
        else
        {
            //update the ns info to protocal core
            //SendNsInfo(nsId, gNsMgr.nsLbaf.lbaf[(nsId - 1) / 2]);

            if ((owner != 0) && (gNvmeIfMgr.NsMgr.ns[nsIndex].Nmic == 0))
            {
                return ((uint8_t)cNamespaceIsPrivate);
            }

            //Attach the controller in the controller list to the namespace indicated by NSID in command
            if (gNvmeIfMgr.NsMgr.ns[nsIndex].Owner == 0)
            {
                gNvmeIfMgr.NsMgr.ns[nsIndex].Attach = TRUE;
                gNvmeIfMgr.NsMgr.ns[nsIndex].change = TRUE;
                gNvmeIfMgr.NsMgr.attachedNsCnt++;
                //smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesAttached++;
            }
            
            HalNvme_ControllerSetNamespaceOwner(nsIndex, fid, true);
            BIT_SET(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner, (((uint64_t)1) << (fid)));
            Debug_Log(cLogHostNonRw, cLogInfo,("%s nsid(0x%x), fid(0x%x), owner(0x%x)(0x%x).\n", __FUNCTION__, nsId, fid, (uint32_t)(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner>>32), (uint32_t)(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner)));
        }
    }

    return 0;
}

//-----------------------------------------------------------------------------
/**
    Detach the specified namespace from the controller which is in list.
    If failure, reture failure status

    @param[in ] nsId                       namespace ID
    @param[in ] pControllerList            controller list

    @return the failure status
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO static uint8_t DetachController(uint32_t nsId, const NvmeControllerList_t* pControllerList)
{
    uint16_t listIndex;
    uint32_t nsIndex = nsId - 1;
    
    Debug_Log(cLogHostNonRw, cLogInfo,("%s  nsid(0x%x), NUM_CNTID(0x%x).\n", __FUNCTION__, nsId, pControllerList->NUM_CNTID));
    if (pControllerList->NUM_CNTID == 0)
    {
        return ((uint8_t)cControllerListInvalid);
    }

    if (!gNvmeIfMgr.NsMgr.ns[nsIndex].Create)
    {
        return ((uint8_t)cInvalidFieldIncommand);
    }

    uint64_t owner = HalNvme_ControllerGetNamespaceOwner(nsIndex);
    uint32_t fid;

    for (listIndex = 0; listIndex < pControllerList->NUM_CNTID; listIndex++)
    {
        if (PF_CNTID && (pControllerList->CNTID[listIndex] < PF_CNTID))
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS DETACH CNTID == 0\n"));
            return ((uint8_t)cControllerListInvalid);
        }

        fid = pControllerList->CNTID[listIndex] - PF_CNTID;

        if ((fid >= NUMBER_OF_HW_FUNC) || (!BA_TESTB_U32_L2M(gNvmeIfMgr.ctrlReady, fid)))
        {
            return ((uint8_t)(cControllerListInvalid));
        }

        if (!(Nvme_IsAttached(owner, fid)))
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM command  not attached.\n"));
            return ((uint8_t)(cNamespaceNotAttached));
        }
        else
        {
            Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM command  detach nsid(0x%X),cntId(0x%X),fid(0x%X).\n", nsId, pControllerList->CNTID[listIndex], fid));

            HalNvme_ControllerSetNamespaceOwner(nsIndex, fid, false);
            BIT_CLR(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner, (((uint64_t)1) << (fid)));
            Debug_Log(cLogHostNonRw, cLogInfo,("%s nsid(0x%x), fid(0x%x), owner(0x%x)(0x%x).\n", __FUNCTION__, nsId, fid, (uint32_t)(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner>>32), (uint32_t)(gNvmeIfMgr.NsMgr.ns[nsIndex].Owner)));
            
            if (gNvmeIfMgr.NsMgr.ns[nsIndex].Owner == 0)
            {
                gNvmeIfMgr.NsMgr.ns[nsIndex].Attach = FALSE;
                gNvmeIfMgr.NsMgr.ns[nsIndex].change = TRUE;
                gNvmeIfMgr.NsMgr.attachedNsCnt--;
                //smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesAttached--;
            }

            SendAbortChangedNsIoCmd(nsId, pControllerList->CNTID[listIndex]);

            #if CO_SUPPORT_DEVICE_SELF_TEST
            DST_Completion(cDSTAbortNamespace);
            #endif
        }
    }

    return 0;
}

//-----------------------------------------------------------------------------
/**
    Check whether the specified controller is attached.

    @param[in ] owner           the owner of the ns
    @param[in ] cntId           controller ID

    @return true : the specified controller is attached;
            false: the specified controller is not attached
**/
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO bool Nvme_IsAttached(uint64_t owner, uint32_t cntId)
{
    Debug_Log(cLogHostNonRw, cLogDebug,("NS ATHM command  not attached owner(0x%X)(0x%X),cntId(0x%X).\n", (uint32_t)(owner>>32), (uint32_t)(owner), cntId));

    if (cntId < 32)
    {
        if (owner & BIT(cntId))
        {
            return true;
        }
    }
    else
    {
        if ((owner >> 32) & BIT(cntId - 32))
        {
            return true;
        }
    }

    return false;
}

//-----------------------------------------------------------------------------
/**
   @Brief Send abort IO Cmd to protocal core to abort IO Cmds according to the changed NS and the Function ID

   @param[in ]  nsId        NS ID
   @param[in ]  fid         Function ID

   @return      error info
 */
//-----------------------------------------------------------------------------
SECTION_NSMGR_INFO static Error_t SendAbortChangedNsIoCmd(uint32_t nsId, uint32_t fid)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    uint32_t param1;

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly      = 1,
        .internal.opc      = cIpcOpcNsManagement,
        .internal.reqOpc   = cNsMgrOpcNsDchAbortIo
    };

    ipcAdminCmdEntry.internal.msg[0] = fid;
    ipcAdminCmdEntry.internal.msg[1] = nsId;
    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS ATHM command send abort IO cmd Msg, nsid(0x%X), fid(0x%X).\n", nsId, fid));


    return result;
}


DRAM_CODE void NvmeCmd_NsAttachmentCallBack(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    Debug_Log(cLogNvme, cLogInfo,("NvmeCmd_NsAttachmentCallBack P0:%x P1:%x\n", pIpcStsEntry->param0, pIpcStsEntry->param1));
    // NvmeCmd_AdminComplete(pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);


    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);

}

