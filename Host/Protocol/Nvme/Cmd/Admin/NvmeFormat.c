/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file
//! @brief NVMe Format command handler
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
//MODULE_SECTION_CODE_DRAM
MODULE_SECTION_DRAM

#include "HostAdminVar.h"
#include "NvmeCmds.h"
#include "NvmeAdminInc.h"
#include "NvmeAdminCommands.h"
#include "NvmeMrq.h"
#include "NvmeStatusCodes.h"
#include "NvmeIdentify.h"
#include "HalNvmeController.h"
#include "NvmeSramData.h"
#include "NvmeQueues.h"
#include "NvmeNamespaceManagement.h"
#include "DeviceDataFormat.h"
#include "Debug.h"
#include "Purge.h"
#include "AdminProcessorIpc.h"
#include "SysInfo.h"
#if (_MEDIA_ == MEDIA_NONE)
#include "CacheInc.h"
#endif
#include "SharedVarsApi.h"
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "NvmeDeviceSelfTest.h"
#include "NvmeDirective.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeSanitize.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief NVMe Admin Command structure - NVM Command Specific - Format NVM
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    union
    {
        uint32_t DW10;
        struct
        {
            uint32_t LBAF:4;          ///< LBA Format (DW10 bits[03:00])
            uint32_t MS:1;            ///< Meta data Settings (DW10 bits[04])
            uint32_t PI:3;            ///< Protection Information (DW10 bits[07:05])
            uint32_t PIL:1;           ///< Protection Information Location (DW10 bits[08])
            uint32_t SES:3;           ///< Secure Erase Settings (DW10 bits[11:09])
            uint32_t reserved10:20;
        };
    };

    uint32_t reserved11[5]; ///< DW15..11
} NvmeAdminFormatCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminFormatCommand_t) == 64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static Error_t UpdateNsLbaf(uint32_t nsId, uint32_t lbafId, uint32_t ms, uint32_t pi, uint32_t pil);
static uint64_t CalcNsze(uint32_t nsId, uint32_t lbafId);
static void UpdateFormatInfo(IpcAdminStatusEntry_t* pEntry);
static void AdminModeRecovery(HostAdminCmdCtx_t* pHostCmd);
static void FormatCallback(IpcAdminStatusEntry_t* pEntry);
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint32_t gFormatBitMap     = 0;
uint8_t  gFormatCnt        = 0;
uint8_t  gFormatNsAll      = 0;
uint8_t  gFormatProhibited = 0;
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
extern void UpdatePersistentFormatStart(void* pCmd);
extern void UpdatePersistentFormatCompletion(void* pCmd);
#endif

extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void SendHostFormatMsg(HostAdminCmdCtx_t* pHostCmd, uint32_t nsId0, uint32_t lbafId, uint32_t ms, uint32_t pi, uint32_t pil, uint32_t type)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly    = 1,
        .internal.opc    = cIpcOpcFormat,
        //.internal.reqOpc = (type != HOST_FROMAT_CLRBITMAP)?(uint8_t)cFormatUpdateInfo:(uint8_t) cFormatClrFmtInProgress,
        .internal.reqOpc = type,
        .hostCmdId       = pHostCmd->intCmdId,
        .isMiCmd         = pHostCmd->miFlag,
        .pCallBack       = (type == cFormatProgress)? (IpcCallback_t)(&FormatCallback):NULL,
    };

    ipcAdminCmdEntry.internal.formatMsg.toHost.lbaf  = lbafId;
    ipcAdminCmdEntry.internal.formatMsg.toHost.nsId0 = nsId0;
    ipcAdminCmdEntry.internal.formatMsg.toHost.ms    = ms;
    ipcAdminCmdEntry.internal.formatMsg.toHost.pi    = pi;
    ipcAdminCmdEntry.internal.formatMsg.toHost.pil   = pil;

    result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
    @brief Send Lut Format Msg to other core

    @param[in] pHostCmd
    @param[in] laaStart
    @param[in] laaEnd
    @param[in] nsId0
    @param[in] lbaf
    @param[in] auFmt
    @param[in] secType
    @param[in] type

    @return    N/A
**/
//-----------------------------------------------------------------------------
Error_t SendLutFormatMsg(HostAdminCmdCtx_t* pHostCmd, uint64_t laaStart, uint64_t laaEnd, uint32_t nsId0, uint32_t lbaf, uint32_t auFmt, uint32_t secType, uint32_t type)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly  = 1,
        .hostCmdId     = pHostCmd->intCmdId,
        .pCallBack     = (IpcCallback_t)(&UpdateFormatInfo),
        .opCode        = cLutOpFormat,
        .isMiCmd       = pHostCmd->miFlag
    };

    ipcAdminCmdEntry.internal.formatMsg.toLut.lbaf     = lbaf;
    ipcAdminCmdEntry.internal.formatMsg.toLut.nsId0    = nsId0;
    ipcAdminCmdEntry.internal.formatMsg.toLut.secType  = secType;
    ipcAdminCmdEntry.internal.formatMsg.toLut.type     = type;
    ipcAdminCmdEntry.internal.formatMsg.toLut.entryCnt = (type == PURGE_FORMAT_CRENAMESPACE)? 0 : 1;
    ipcAdminCmdEntry.internal.formatMsg.toLut.delType  = 0;
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaS_L   = U64_TO_U32_L(laaStart);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaS_U   = U64_TO_U32_H(laaStart);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaE_L   = U64_TO_U32_L(laaEnd);
    ipcAdminCmdEntry.internal.formatMsg.toLut.laaE_U   = U64_TO_U32_H(laaEnd);
    ipcAdminCmdEntry.internal.reqCnt                   = 0;
    ipcAdminCmdEntry.internal.opc                      = cLutOpFormat;

    result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    if((type != PURGE_FORMAT_DELNAMESPACE) && (type != PURGE_FORMAT_CRENAMESPACE))
    {
        if(result != cEcNoError)
        {
            MEM_COPY(&gAdminMiscInfo.reSendIpccInfo[pHostCmd->intCmdId], &ipcAdminCmdEntry,sizeof(IpcAdminCmdEntry_t));

            if (nsId0 == SUP_NUM_OF_NAMESPACES)
            {
                gFormatBitMap = NVME_GLOBAL_NAMESPACE_ID;
            }
            else
            {
                //pHostCmd->ctx.error = cEcError;
                BIT_SET(gFormatBitMap, BIT(nsId0));
            }

            //Resend Format msg   Ns send to lut
        }

        gFormatCnt++;
    }

    return result;
}

Error_t SendExtraFormatMsg(uint32_t nsId0, uint32_t DW10, uint32_t fdeFlag)
{
    Error_t result = cEcNoError;

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .fde.nsid  = nsId0,
        .fde.dw10  = DW10,
        .fde.flag  = fdeFlag,
        .opCode    = cExtraOpFormat
    };
    result = HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);

    return result;
}
//-----------------------------------------------------------------------------
/**
    Trim All (could use by format and security send)

    @param[in]  pHostCmd   Host command queue pointer
    @param[in]  nsid     namespace id (zero base)
**/
//-----------------------------------------------------------------------------
void Trim_All(HostAdminCmdCtx_t* pHostCmd, uint32_t nsId0, FormatNVMCmdDword10SecureEraseSettings_t SES)
{
    NvmeAdminFormatCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminFormatCommand_t *, NvmeCmd_GetAdminCmdPointer());
    Error_t  result = cEcNoError;
    uint32_t type, auFmt, secType;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    auFmt = cDeviceDataFormatHost4K;

    // ADMIN_OVERLAP_REQ();
    
    //TODO: Handle MSG follow NSID format range
    type                       = PURGE_FORMAT_TABLECLEAR;
    secType                    = 0;

   //TODO: Need to check data protection settings
    #if (CO_SUPPORT_HLBA)
        auFmt = (pCdb->LBAF == cDeviceDataFormatHost4K) ? cDeviceDataFormatHost4KHlba8B : cDeviceDataFormatHost512BHlba8B;
    #else
        //auFmt = (pCdb->LBAF == cDeviceDataFormatHost4K) ? cDeviceDataFormatHost4K : cDeviceDataFormatHost512B;
    #endif

    if (pCdb->DW9_0.OPC == cFormatNvm)
    {
        switch (SES)
        {
            case cCryptographicErase:
                secType    =  PURGE_SEC_CHANGEKEY;
                break;
            case cUserDataErase:
                type       =  PURGE_FORMAT_ERASEUSED;
                break;
            default:
                break;
        }
    }

    if(nsId0 == SUP_NUM_OF_NAMESPACES)
    {
        //TODO Format all namespaces
        for(nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            if (gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
            {
                //result |= SendLutFormatMsg(pHostCmd, gNvmeIfMgr.NsMgr.ns[nsId0].laa_start, gNvmeIfMgr.NsMgr.ns[nsId0].laa_end, nsId0, pCdb->LBAF, auFmt, secType, type);
                if (SES == cCryptographicErase) SendExtraFormatMsg(nsId0, pCdb->DW10, TRUE);
                else                            SendExtraFormatMsg(nsId0, pCdb->DW10, FALSE);
            }
        }
        result |= SendLutFormatMsg(pHostCmd, 0, 0, nsId0, pCdb->LBAF, auFmt, secType, type);
    }
    else
    {
        result = SendLutFormatMsg(pHostCmd, gNvmeIfMgr.NsMgr.ns[nsId0].laa_start, gNvmeIfMgr.NsMgr.ns[nsId0].laa_end, nsId0, pCdb->LBAF, auFmt, secType, type);
        if (SES == cCryptographicErase) SendExtraFormatMsg(nsId0, pCdb->DW10, TRUE);
        else                            SendExtraFormatMsg(nsId0, pCdb->DW10, FALSE);
    }

    if(result != cEcNoError)
    {
        NvmeCmd_PushCompletePendingList(&pHostCmd->ctx.entry);
    }
}

//-----------------------------------------------------------------------------
/**
    Format - Admin 80h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_Format(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminFormatCommand_t* pCdb;
    uint32_t nsId0 = 0;
    uint32_t nsAttach = 0;
    uint32_t nsId;
    MsgMi_t  pMsg;
    NvmeSdb_t* miSdb;
    Error_t  result = cEcNoError;

    // SharedVarApi_SetLedPattern(c1000ms);

    //****************************************************************************************
    // Reference SRS_NVMeSpec.xlsx (Host Error Injection)
    // In the case of Admin mode, FW ignores the specified parameters for Format NVM command.
    // - FW shall try to return back to "RW mode" regardless of the specified parameter.
    //****************************************************************************************
    #if (ADMIN_RECOVERY_ENABLE)
    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        AdminModeRecovery(pHostCmd);
        return;
    }
    #endif

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType    = pHostCmd->miXferType;
        gMiAdminInfo[gMiAdminXferType].miBufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pCdb = (NvmeAdminFormatCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
        if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
            return;
        }
    }
    else
    {
        pCdb = REINTERPRET_CAST(NvmeAdminFormatCommand_t *, NvmeCmd_GetAdminCmdPointer());
    }
    nsId = pCdb->DW9_0.NSID;

    Debug_Log(cLogHostNonRw, cLogInfo, ("NvmeCmd_Format: nsid=%X, LBAF=%d, MS=%d, PI=%d, PIL=%d, SES=%d\n",
              pCdb->DW9_0.NSID, pCdb->LBAF, pCdb->MS, pCdb->PI, pCdb->PIL, pCdb->SES));

    // TODO : Check I/O Commands processing

    // TODO : Check Sanitize Processing

    // TODO : Check in FA Mode

    // Cryptographic erase and NVMe end-to-end data protection are not supported.


    if (pCdb->LBAF >= cMaxNumberOfDeviceDataFormats)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pCdb->PI > cPiType3))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if (!DeviceDataFormat_GetLbaMetaDataSize((DeviceDataFormatId_t)pCdb->LBAF))
    {
        if (pCdb->PI != 0)
        {
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        pCdb->PIL = 0;
        pCdb->MS = 0;
    }
    else
    {
        // Meta data Settings MS=1:extended, MS=0:separate
        if (((pCdb->MS == 1) && (CO_SUPPORT_META_EXTENDED_MODE == false)) ||
            ((pCdb->MS == 0) && (CO_SUPPORT_META_SEPERATE_MODE == false)) )
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if ((pCdb->PI > cPiType3) ||
            ((pCdb->PI == cPiType1) && (CO_SUPPORT_META_P1_MODE == false)) ||
            ((pCdb->PI == cPiType2) && (CO_SUPPORT_META_P2_MODE == false)) ||
            ((pCdb->PI == cPiType3) && (CO_SUPPORT_META_P3_MODE == false)) )
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
        // Protection Information Location PIL=1:first bytes, PIL=0:last bytes
        if (pCdb->PI)
        {
            if ((pCdb->PIL && (CO_SUPPORT_META_FIRST_BYTES == false)) ||
                (!pCdb->PIL && (CO_SUPPORT_META_LAST8_BYTES == false)))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
        }

    }

    switch (pCdb->SES)
    {
        case cNoSecureEraseOperationRequested:
            break;
        case cUserDataErase:
            break;
        case cCryptographicErase:
            break;
        default:
            pHostCmd->ctx.error  = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY); // DW10, SES
            break;
    }

    if (nsId != 0xFFFFFFFF)
    {
        if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach)
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }

        if (NvmeCmd_IsNsWriteProtected(nsId))
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }
    else
    {
        for (nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            if (gNvmeIfMgr.NsMgr.ns[nsId0].Attach)
            {
                if (NvmeCmd_IsNsWriteProtected(nsId0 + 1))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cNamespaceIsWriteProtected, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    return;
                }
                nsAttach = TRUE;
            }
        }
        if (!nsAttach) return;
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {

    #if CO_SUPPORT_DEVICE_SELF_TEST
        DST_Completion(cDSTAbortFormat);
    #endif
        // Clear UNCT Node
        if (nsId == 0xFFFFFFFF)
        {
            nsId0 = SUP_NUM_OF_NAMESPACES;
            Purge_Center(PURGE_HOST_UNCT);
            gFormatNsAll = 1;
        }
        else
        {
            nsId0 = nsId - 1;
            //TODO: UNCT need modfiy
            //UNCT_CHECK_DO_DELETE((U64)(gNvmeIfMgr.ns[nsId0].table.laa_start) << HAU_PER_CAU_SFT, (U64)((gNvmeIfMgr.ns[nsId0].table.laa_end - gNvmeIfMgr.ns[nsId0].table.laa_start)) << HAU_PER_CAU_SFT, ENABLE);
        }

       //TODO: Update Persistent event smart log

        // Purge data by NSID
        //Trim_All(pHostCmd, nsId0, (FormatNVMCmdDword10SecureEraseSettings_t)pCdb->SES);

        SendHostFormatMsg(pHostCmd, nsId0, 0, 0, 0, 0, cFormatProgress);
        pHostCmd->ctx.attr.all |= ATTR_OVERLAPPED;

    }
    else
    {
        Debug_Log(cLogHostNonRw, cLogInfo, ("Format command failed\n"));
        return;
    }

    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentFormatStart(pHostCmd);
    #endif
    // SharedVarApi_SetLedPattern(c50ms);

}

static void FormatCallback(IpcAdminStatusEntry_t* pEntry)
{
    NvmeAdminFormatCommand_t* pCdb;
    Error_t  error  = cEcNoError;
    uint32_t nsId0;
    uint32_t cmdId  = pEntry->param0;
    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[cmdId];

    if (pEntry->param1)
    {
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
        pCdb = (NvmeAdminFormatCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }
    else
    {
        pCdb = (NvmeAdminFormatCommand_t*)pHostCmd->adminCmd.ADW;
    }

    if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
    {
        nsId0 = SUP_NUM_OF_NAMESPACES;
    }
    else
    {
        nsId0 = pCdb->DW9_0.NSID - 1;
    }
    Trim_All(pHostCmd, nsId0, (FormatNVMCmdDword10SecureEraseSettings_t)pCdb->SES);

}

DRAM_CODE bool NvmeCmd_CheckFormatComplete(HostAdminCmdCtx_t* pHostCmd)
{
    uint8_t nsId0 = gAdminMiscInfo.reSendIpccInfo[pHostCmd->intCmdId].internal.formatMsg.toLut.nsId0;

    if(gFormatBitMap)
    {
        if((HostAdmin_ResendIpccMsg(cAdLut_SqAdminStatus, pHostCmd)));
        else
        {
            if(nsId0 == SUP_NUM_OF_NAMESPACES)
            {
                gFormatBitMap = 0;
            }
            else
            {
                BIT_CLR(gFormatBitMap, BIT(FFS(gFormatBitMap)));
            }

        }
    }

    if(gFormatBitMap != 0)
    {
        NvmeCmd_PushCompletePendingList(&pHostCmd->ctx.entry);
    }

    return FALSE;

}

static Error_t UpdateNsLbaf(uint32_t nsId0, uint32_t lbafId, uint32_t ms, uint32_t pi, uint32_t pil)
{
    Error_t error = cEcNoError;
    //NsManagement_SaveNsInfo(nsId, lbafId);
    NvmeNamespacePreset_t nsPrstInfo = (NvmeNamespacePreset_t)(HalNvme_ControllerGetNamespacePreset(nsId0));
    NvmeNamespaceBaseLba_t* pBlba;
    uint64_t preNsze;
    uint64_t preBlba;
    uint64_t curNsze;
    uint64_t blba;

    pBlba = (NvmeNamespaceBaseLba_t *)&blba;
    pBlba->b.lba = 0;
    pBlba->b.nsId1 = nsId0 + 1;

    preNsze = HalNvme_ControllerGetNamespaceSize(nsId0);
    preBlba = HalNvme_ControllerGetNamespaceBaseLba(nsId0);
    //blba = NsManagement_CalcNsBlba(nsId0, 0, lbafId);
    curNsze = CalcNsze(nsId0, lbafId);
    gNvmeIfMgr.NsMgr.ns[nsId0].NSZE = curNsze;
    gNvmeIfMgr.NsMgr.ns[nsId0].NCAP = gNvmeIfMgr.NsMgr.ns[nsId0].NSZE;

    //1. Update H/W NS Info Table
    Debug_Log(cLogHostNonRw, cLogInfo, ("UpdateNsLbaf: nsId0=%X preBlba=%X, preNsze=%X, curblba=%X, curNsze=%X lbafId=%X\n",
        nsId0, U64_TO_U32_L(preBlba), U64_TO_U32_L(preNsze), U64_TO_U32_L(blba), U64_TO_U32_L(curNsze), lbafId));
    nsPrstInfo.b.LBAF = lbafId;
    nsPrstInfo.b.PI   = pi;
    nsPrstInfo.b.PIL  = pil;
    nsPrstInfo.b.MS   = ms;
    error = HalNvme_ControllerSetNsPreset(nsId0, nsPrstInfo);

    if (error != cEcNoError)
    {
        return error;
    }
    if (nsPrstInfo.b.MS == cNvmeMetaDataDix)
    {
        error = HalNvme_ControllerSetNsInfo(nsId0, blba, curNsze, CONVERT_TO_BLOCK_CNT_DIX(HOST_MDTS, lbafId),
                    HalNvme_ControllerIsNsWpEnabled(nsId0), HalNvme_ControllerIsNsEnabled(nsId0));

    }
    else
    {
        error = HalNvme_ControllerSetNsInfo(nsId0, blba, curNsze, CONVERT_TO_BLOCK_CNT_DIF(HOST_MDTS, lbafId),
                    HalNvme_ControllerIsNsWpEnabled(nsId0), HalNvme_ControllerIsNsEnabled(nsId0));
    }
    if(error == cEcNoError)
    {
        gNvmeIfMgr.NsMgr.ns[nsId0].PI         = pi;
        gNvmeIfMgr.NsMgr.ns[nsId0].PIL        = pil;
        gNvmeIfMgr.NsMgr.ns[nsId0].MS         = ms;
        gNvmeIfMgr.NsMgr.ns[nsId0].LBAF       = lbafId;
        gNvmeIfMgr.NsMgr.ns[nsId0].cau_mask   = _deviceDataFormatList[lbafId].cau_mask;
        gNvmeIfMgr.NsMgr.ns[nsId0].cau_shift  = _deviceDataFormatList[lbafId].cau_shift;
        gNvmeIfMgr.NsMgr.ns[nsId0].change     = true;
        NvmeCmd_AsynchronousEventPeek(0, cNotice, cNamespaceAttributeChanged);
        //512 bytes lba
        /*if(lbafId > cDeviceDataFormatHost4KMeta64B)
        {
            gNvmeIfMgr.NsMgr.ns[nsId0].laa_end  = ((gNvmeIfMgr.NsMgr.ns[nsId0].NSZE + _deviceDataFormatList[lbafId].cau_mask) >> _deviceDataFormatList[lbafId].cau_shift);
        }*/

        //2. Write Namespace info to Nand
        MEM_COPY(&SYSINFO->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
    }

    return error;
}

static uint64_t CalcNsze(uint32_t nsId0, uint32_t lbafId)
{
    uint64_t preNsze = HalNvme_ControllerGetNamespaceSize(nsId0);
    NvmeNamespacePreset_t nsPrstInfo;
    nsPrstInfo.all = HalNvme_ControllerGetNamespacePreset(nsId0);
    uint32_t prelbasize = GET_LBA_SIZE(nsPrstInfo.b.LBAF);
    uint32_t curlbasize = GET_LBA_SIZE(lbafId);
    uint64_t temp = preNsze * ((uint64_t)prelbasize);
    uint64_t curNsze = temp / ((uint64_t)curlbasize);

    Debug_Log(cLogHostNonRw, cLogInfo,("AFTER CalcNsze: preNsze(0x%X), pre lbas(0x%X), cur_lbas(%X), curNsze(0x%X).\n", preNsze, prelbasize, curlbasize, curNsze));
    return curNsze;
}

void NvmeCmd_UpdateFmtInfo_CallBack(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;

    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);

}

static void UpdateFormatInfo(IpcAdminStatusEntry_t* pEntry)
{
    NvmeAdminFormatCommand_t* pCdb;
    Error_t  error  = cEcNoError;
    uint8_t  nsIdx  = 0;
    uint32_t nsId0  = pEntry->param0;
    uint32_t cmdId  = pEntry->hostCmdId;
    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[cmdId];

    if (pEntry->isMiCmd)
    {
        pHostCmd = &gMiAdminCmd[gMiAdminXferType];
        pCdb = (NvmeAdminFormatCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
    }
    else
    {
        pCdb = (NvmeAdminFormatCommand_t*)pHostCmd->adminCmd.ADW;
    }
    //TODO : Check crypto module return error

    if (nsId0 == SUP_NUM_OF_NAMESPACES)
    {
        for (nsIdx = 0; nsIdx < SUP_NUM_OF_NAMESPACES; nsIdx++)
        {
            error = UpdateNsLbaf(nsIdx, pCdb->LBAF, pCdb->MS, pCdb->PI, pCdb->PIL);
            //Send update NS INFO to Pp Core
            SendHostFormatMsg(pHostCmd, nsIdx, pCdb->LBAF, pCdb->MS, pCdb->PI, pCdb->PIL, cFormatUpdateInfo);
        }
    }
    else
    {
        error = UpdateNsLbaf(nsId0, pCdb->LBAF, pCdb->MS, pCdb->PI, pCdb->PIL);
        //Send update NS INFO to Pp Core
        SendHostFormatMsg(pHostCmd, nsId0, pCdb->LBAF, pCdb->MS, pCdb->PI, pCdb->PIL, cFormatUpdateInfo);
    }

    if(error)
    {
        Debug_Log(cLogHostNonRw, cLogInfo,("Format NSID Out of range error\n"));
    }

    gFormatCnt--;

    if((gFormatBitMap == 0) && (gFormatCnt == 0))
    {
        SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_UpdateFmtInfo_CallBack, FALSE);
        if (pEntry->isMiCmd)
            TransferMiResp(pHostCmd, NULL, 0x0);
        else
            NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);

        /*if (nsId0 == SUP_NUM_OF_NAMESPACES)
        {
            for (nsIdx = 0; nsIdx < SUP_NUM_OF_NAMESPACES; nsIdx++)
            {
                SendHostFormatMsg(pHostCmd, nsIdx, 0, 0, 0, 0, cFormatClrFmtInProgress);
            }
        }
        else*/
        {
            SendHostFormatMsg(pHostCmd, nsId0, 0, 0, 0, 0, cFormatClrFmtInProgress);
        }

        // ADMIN_OVERLAP_DONE();
        gFormatNsAll = 0;
    }
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentFormatCompletion(pHostCmd);
    #endif
}

DRAM_CODE static void AdminModeRecovery (HostAdminCmdCtx_t* pHostCmd)
{
    uint32_t nsId0;
    NvmeNamespacePreset_t nsPrstInfo;
    nsPrstInfo.all = 0;

    // Delete all NameSpaces
    while(gNvmeIfMgr.NsMgr.allocatedNsCnt)
    {
        for(nsId0 = 0; nsId0 < SUP_NUM_OF_NAMESPACES; nsId0++)
        {
            if(gNvmeIfMgr.NsMgr.ns[nsId0].Create)
            {
                MEM_CLR(&gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
                gNvmeIfMgr.NsMgr.ns[nsId0].LBAF   = 0xFF;
                gNvmeIfMgr.NsMgr.ns[nsId0].change = TRUE;
                gNvmeIfMgr.NsMgr.ns[nsId0].Nmic   = 0;
                nsPrstInfo.all                    = 0;
                HalNvme_ControllerEnableNamespace(nsId0, false);
                HalNvme_ControllerClearNamespaceOwner(nsId0);
                HalNvme_ControllerSetNsPreset(nsId0, nsPrstInfo);
                gNvmeIfMgr.NsMgr.allocatedNsCnt--;

                MEM_COPY(&smSysInfoM7->d.NVMeData.d.Namespace.ns[nsId0], &gNvmeIfMgr.NsMgr.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));
            }
        }
    }

    gNvmeIfMgr.NsMgr.uNVMCap        = gNvmeIfMgr.NsMgr.tNVMCap;
    gNvmeIfMgr.NsMgr.attachedNsCnt  = 0;

    #if CO_SUPPORT_NVME_MI
        #include "NvmeMiReceive.h"
        extern void NvmeMi_OutBandSetCHDS(uint32_t funId, CHSCF_Type_t flag);
        NvmeMiReceive_SetCHDS(0, cCHSCF_NAC);
        NvmeMi_OutBandSetCHDS(0, cCHSCF_NAC);
    #endif

    smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesCreated  = gNvmeIfMgr.NsMgr.allocatedNsCnt;
    smSysInfoM7->d.NVMeData.d.Namespace.numOfNamespacesAttached = gNvmeIfMgr.NsMgr.attachedNsCnt;
    smSysInfoM7->d.NVMeData.d.Namespace.uNVMCAP                 = gNvmeIfMgr.NsMgr.uNVMCap;
    smSysInfoM7->d.NVMeData.d.Namespace.TAG                     = 0;
    #if (SMALL_SIZE_TEST == DISABLE)
    smSysInfoM7->d.NVMeData.d.testCapSize                       = 0;
    #endif
    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_NsManagementCallBack, FALSE);
    Debug_Log(cLogHostNonRw, cLogInfo,("Mode Recovery, all NS delete done.\n"));

    smAdminRecoveryFlag = 1;
    SendDirective2Hp(pHostCmd, true);

}
