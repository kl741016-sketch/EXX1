/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "CacheInc.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeAdminCommands.h"
#include "NvmeFirmware.h"
#include "HostAdminVar.h"
//#include "SysInfoCommon.h"
#include "AdminProcessorIpc.h"
#include "MemIo.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "NvmeGetLogPage.h"
#include "NvmeAsynchronousEventRequest.h"
#include "SharedVarsApi.h"
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "NvmeMi.h"
#include "FirmwareVersion.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------
extern HostAdminCmdCtx_t       *gHostAdminCmd;
extern HostAdminCmdCtx_t        gMiAdminCmd[cMaxPortType];

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
extern void UpdatePersistentFirmwareEvent(uint8_t fs, uint8_t commitAct, uint32_t errCode);
#endif

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void NvmeCmd_FW_Download_Init(void)
{
    if (gNvmeIfMgr.fwImageSize)
    {
        BEGIN_MULTI_CS(cSpinLockFwDramMemory);
        MEM_CLR((void*)(HW_DDR_M7DWFW_ADDR), SI_FW_SIZE);
        END_MULTI_CS(cSpinLockFwDramMemory);
    }
    gNvmeIfMgr.fwImageSize = 0;
    gNvmeIfMgr.commitAction = 0;
}

void DownloadCompletion(void* pIpcEntry)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pIpcEntry);
    NvmeAdminFwDownload_t* pAdminCmdCdb = (NvmeAdminFwDownload_t*)pHostCmd->adminCmd.ADW;

    uint32_t offset       = pAdminCmdCdb->OFST * sizeof(uint32_t);
    uint32_t receivedSize = (pAdminCmdCdb->NUMD + 1) * sizeof(uint32_t); // convert to 1 based byte size
    MEM_COPY((void*)(HW_DDR_M7OTFDATA_ADDR + offset), (void*)gAdminCmdResMgr.pAdminXferBuff, receivedSize);
    ADMIN_OVERLAP_DONE();

}

uint8_t Send_FW_Boot_Req(void)
{
    uint8_t result = BOOT_FW_STATE_NONE;

    if (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_AFT_RST)
    {
        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .internalOnly        = 1,
            .internal.opc        = cIpcOpcReboot,
            .internal.rebootMode = REBOOT_MODE_NORMAL,
            .internal.bootState  = BOOT_FW_STATE_AFT_RST
        };
        HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_READY_RBT;
        result                    = BOOT_FW_STATE_READY_RBT;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    Firmware Image Download  command handler (11h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_FW_Download(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminFwDownload_t* pCdb;

    uint64_t receivedSize;
    uint32_t offset;
    uint8_t* pBuffer;

    if (gNvmeIfMgr.isCommitProc == TRUE)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cOperationDenied, NO_MORE_STATUS_INFO, MAY_RETRY);
        return;
    }

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pCdb = (NvmeAdminFwDownload_t *)&smMiAdmin64Byte[bufIndex];
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
        pCdb = REINTERPRET_CAST(NvmeAdminFwDownload_t *, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s numd:%x, ofst:%x, nsid:%x, psdt:%2x\n", "FW_DownLoad", pCdb->NUMD, pCdb->OFST,
                                   pCdb->DW9_0.NSID, pCdb->DW9_0.PSDT));

    if (!(pHostCmd->miFlag))
    {//DW0 of MI packet is different from DW0 of Nvme packet
        if ((pCdb->DW9_0.FUSE != 0) || (pCdb->DW9_0.PSDT != 0))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
    if ((pCdb->DW9_0.NSID != 0)) //NVMe-PTC 6.0  // && (pCdb->DW9_0.NSID != 0xFFFFFFFF))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    receivedSize  = ((uint64_t)pCdb->NUMD + 1) * sizeof(uint32_t); // convert to 1 based byte size
    offset        =  pCdb->OFST      * sizeof(uint32_t); // convert to byte size

    /*if (offset < gNvmeIfMgr.fwImageSize)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cOverlappingRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }*/

    // Firmware Update Granularity
    if ((receivedSize % 4096) || (offset % 4096))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (receivedSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    // if ((offset + receivedSize) > SI_FW_SIZE)
    if ((offset + receivedSize) > SI_FW_SIZE_ONEBIN)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pHostCmd->miFlag)
    {
        if (pHostCmd->ctx.error == cEcNoError)
        {
            gNvmeIfMgr.fwImageSize += receivedSize;
            TransferMiResp(pHostCmd, NULL, 0x0);
        }
        return;
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        gNvmeIfMgr.fwImageSize += receivedSize;
        pBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;
        MEM_CLR((U8*)gAdminCmdResMgr.pAdminXferBuff, receivedSize);
        pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        HostProtocol_TransferAdminData(pHostCmd, pBuffer, (uint32_t)receivedSize, cNoAutoFreeBuffer, &DownloadCompletion);
        ADMIN_OVERLAP_REQ();
    }
}

//-----------------------------------------------------------------------------
/**
   @brief Activated immediately

   @param[in]   N/A
   @return      N/A
 **/
//-----------------------------------------------------------------------------
void ActivatedImmed(void)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcReboot,
        .internal.rebootMode = REBOOT_MODE_NORMAL,
        .internal.bootState = BOOT_FW_STATE_NOW
    };
    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_READY_RBT;
    NvmeCmd_AsynchronousEventPeek(0, cNotice, cFirmwareActivationStarting);
}

//-----------------------------------------------------------------------------
/**
   @brief Commit Completion

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
void CommitCompletion(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;

    HostAdminCmdCtx_t *pHostCmd = (HostAdminCmdCtx_t*)pIpcStsEntry->param1;
    NvmeAdminFwCommit_t* pAdminCmdCdb = (NvmeAdminFwCommit_t*)pHostCmd->adminCmd.ADW;

    if (pIpcStsEntry->isMiCmd)
    {
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
        pAdminCmdCdb = (NvmeAdminFwCommit_t*)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }

    if (pIpcStsEntry->param0)
    {
        rNvmeController.controller[0].CSTS.b.PP = 0;
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        gNvmeIfMgr.isCommitProc = FALSE;
    }
    else
    {
        if (((pAdminCmdCdb->CA != FW_CA0_REPLACE_NOT_ACT) && (smSrsVucInfo.rootPointer)) ||
            ((pAdminCmdCdb->CA == FW_CA3_REPLACE_IMMED_ACT) && (smSrsVucInfo.operationMode == ADMIN_MODE)))
        {
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cFirmwareApplicationRequiresNvmSubsystemReset, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            gNvmeIfMgr.isCommitProc = FALSE;
        }
        else
        if ((pAdminCmdCdb->CA == FW_CA1_REPLACE_RESET_ACT) || (pAdminCmdCdb->CA == FW_CA2_NOT_REP_RESET_ACT))
        {
            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_AFT_RST;
        }
        else if (pAdminCmdCdb->CA == FW_CA3_REPLACE_IMMED_ACT)
        {
            gNvmeIfMgr.bootNewFwCmdId = pHostCmd->intCmdId;
            gNvmeIfMgr.bootNewFwState = BOOT_FW_STATE_NOW;
            gNvmeIfMgr.commitAction = pAdminCmdCdb->CA;

            if (pHostCmd->miFlag)
            {
                gNvmeIfMgr.isMiFwCommit = TRUE;
            }

            ActivatedImmed();
            return;
        }
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        gNvmeIfMgr.commitAction = pAdminCmdCdb->CA;
    }
    gNvmeIfMgr.fwImageSize = 0;

    gNvmeIfMgr.isCommitProc = FALSE;

    if (pHostCmd->miFlag)
        TransferMiResp(pHostCmd, NULL, 0x0);
    else
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);

}

//-----------------------------------------------------------------------------
/**
    Firmware Commit  command handler (10h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_FW_Commit(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminFwCommit_t* pCdb;
    // SharedVarApi_SetLedPattern(c50ms);
    tFW_CTRL_VER slotCtrlVer;

    if (gNvmeIfMgr.isCommitProc == TRUE) // block other commit command during commit processing
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cOperationDenied, NO_MORE_STATUS_INFO, MAY_RETRY);
        return;
    }

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType = pHostCmd->miXferType;
        gMiAdminInfo[gMiAdminXferType].miBufIndex   = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pCdb = (NvmeAdminFwCommit_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];

        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
    {
        pCdb = REINTERPRET_CAST(NvmeAdminFwCommit_t *, NvmeCmd_GetAdminCmdPointer());
    }

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s FS:%x,CA:%x\n", "FW_Commit", pCdb->FS, pCdb->CA));


    if (pCdb->DW9_0.NSID != 0)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (pCdb->CA > FW_CA3_REPLACE_IMMED_ACT)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    if (pCdb->FS > NVME_NUM_OF_FW_SLOTS)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareSlot, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    //if (pHostCmd->ctx.error == cEcNoError)
    {
        if (pCdb->CA == FW_CA3_REPLACE_IMMED_ACT)
        {
            if ((smSysInfoM7->d.MiscData.d.FwSlot.bootFwSlot == pCdb->FS) && (!gNvmeIfMgr.fwImageSize) 
                 && (gNvmeIfMgr.bootNewFwState == BOOT_FW_STATE_NONE))
            {
                if (pHostCmd->miFlag)
                {
                    TransferMiResp(pHostCmd, NULL, 0x0);
                }

                return;
            }

            /* Check FW Ctrl Ver */
            if ((smSysInfoM7->d.MiscData.d.FwSlot.bootFwSlot != pCdb->FS) && (!gNvmeIfMgr.fwImageSize)) // only change fw boot slot, no download
            {
                slotCtrlVer = smSysInfoM7->d.MiscData.d.FwSlot.slotCfg[(pCdb->FS - 1)].fwCtrlVer;
                if ((slotCtrlVer.verMajor >= FW_CTRL_VER_MAJOR) && (slotCtrlVer.verMajor - FW_CTRL_VER_MAJOR <= 1))
                {
                    if ((slotCtrlVer.verMajor == FW_CTRL_VER_MAJOR) && (slotCtrlVer.verMinor == FW_CTRL_VER_MINOR) && (slotCtrlVer.verSub < FW_CTRL_VER_SUB))
                    {
                        return; // return success but not reboot actually
                    }
                }
                else
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }

            rNvmeController.controller[0].CSTS.b.PP = 1;
        }
        else if (pCdb->CA == FW_CA2_NOT_REP_RESET_ACT)
        {
            //if (smSysInfoM7->d.MiscData.d.FwSlot.activeFwSlot == pCdb->FS) return;  //JIRA 382

            /* Check FW Ctrl Ver */
            if ((smSysInfoM7->d.MiscData.d.FwSlot.bootFwSlot != pCdb->FS))
            {
                slotCtrlVer = smSysInfoM7->d.MiscData.d.FwSlot.slotCfg[(pCdb->FS - 1)].fwCtrlVer;
                if ((slotCtrlVer.verMajor >= FW_CTRL_VER_MAJOR) && (slotCtrlVer.verMajor - FW_CTRL_VER_MAJOR <= 1))
                {
                    if ((slotCtrlVer.verMajor == FW_CTRL_VER_MAJOR) && (slotCtrlVer.verMinor == FW_CTRL_VER_MINOR) && (slotCtrlVer.verSub < FW_CTRL_VER_SUB))
                    {
                        return; // return success but not reboot actually
                    }
                }
                else
                {
                    pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
            }
        }
        else
        {
            if (!gNvmeIfMgr.fwImageSize)
            {
                D_PRINTF("There is no FW! %x\n", pHostCmd->ctx.error);
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                D_PRINTF("%x\n", pHostCmd->ctx.error);
            }
        }
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        gNvmeIfMgr.isCommitProc = TRUE;
        D_PRINTF("[COMMIT] commit processing : %d\n", gNvmeIfMgr.isCommitProc);
        Error_t result = cEcNoError;

        IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

        ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
        {
            .internalOnly       = 1,
            .isMiCmd            = pHostCmd->miFlag,
            .pCallBack          = (IpcCallback_t)(&CommitCompletion),
            .hostCmdId          = pHostCmd->intCmdId,
            .internal.opc       = cIpcOpcFwCommit,
            .internal.CA        = pCdb->CA,
            .internal.FS        = pCdb->FS,
            .internal.skipFwChk = smSrsVucInfo.skipFwVerChk,
            .internal.imageSize = gNvmeIfMgr.fwImageSize,
            .internal.pentry    = (void*)&pHostCmd->ctx.entry
        };

        result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
        pHostCmd->ctx.attr.b.overlapped = true;
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        UpdatePersistentFirmwareEvent(pCdb->FS,pCdb->CA,pHostCmd->ctx.error);
        #endif
    }
}
