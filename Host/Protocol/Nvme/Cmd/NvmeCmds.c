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
//! @brief NVMe Command handler implementation
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemIo.h"
#include "NvmeCmds.h"
#include "HostProtocol.h"
#include "NvmeStatusCodes.h"
#include "Ipc.h"
#include "Mathematics.h"
#include "NvmeIoCmds.h"
#include "MemAlloc.h"
#include "NvmeMrq.h"
#include "LoaderFirmwareImage.h"
#include "HalNvmeController.h"
#include "SharedVarsSoc.h"
#include "HostMain.h"
#include "FirmwareConfig.h"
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
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
uint8_t gHostEomActive;
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern SrsVucInfo_t* gSrsVucInfo;
extern NvmeIoCmdMgr_t sNvmeIoMgr;
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
void NvmeCmd_Default(void* pHostCmd)
{
   // Debug_Log(cLogHostNonRw, cLogInfo,("%s\n", __FUNCTION__));
    //Debug_DumpMemU32((uint32_t)pHostCmd, sizeof(HostCmd_t));
    HostCmd_t* pCmd = pHostCmd;
    pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
}

//-----------------------------------------------------------------------------
/**
    Get command handler function pointer from command code (direct mode)

    @param[in]  pHcmdTbl    host command decoding table
    @param[in]  pHostCmd   host command queue pointer
    @param[in]  cmdCode  host command code

    @return host command handler function pointer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void NvmeCmd_GetCommandHandlerDirect(const NvmeCmdTbl_t* pHcmdTbl, HostCmd_t* pHostCmd, uint32_t cmdCode, uint32_t tableSize)
{
    if (cmdCode < tableSize)
    {
        pHostCmd->fptr = pHcmdTbl[cmdCode].fptr;
        pHostCmd->attr.all = pHcmdTbl[cmdCode].attr;

        if (pHostCmd->fptr == NULL)
        {
            pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            pHostCmd->attr.all = 0;
        }
    }
    else // invalid command
    {
        pHostCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        pHostCmd->attr.all = 0;
    }
}

void NvmeCmd_EnableWriteCache(uint32_t fid, bool enable)
{
    ASSERT(fid < NUMBER_OF_HW_FUNC);

    uint32_t *pBitmap = NvmeCmd_GetWriteCacheBitmap();
    if (enable)
    {
        if (fid < 32)
        {
            pBitmap[0] |= BIT(fid);
        }
        else
        {
            pBitmap[1] |= BIT(fid -32);
        }
    }
    else
    {
        if (fid < 32)
        {
            pBitmap[0] &= ~ BIT(fid);
        }
        else
        {
            pBitmap[1] &= ~ BIT(fid - 32);
        }
    }
}

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
ATTR_ALWAYS_INLINE void NvmeCmd_CmdStructChk(NvmeFwIoCmdFmtExt_t* pCmdInfo, HostCmd_t* pCmd)
{
    #if CO_SUPPORT_PCIE_EYE_SCAN
    if(gHostEomActive == TRUE)
    {
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    #endif

    if (gSrsVucInfo->operationMode == ADMIN_MODE)
    {
        pCmd->error = Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if((sNvmeIoMgr.fmtNsBmp) & BIT(pCmdInfo->NSID-1))
    {
        //Format In progress
        Debug_Log(cLogHost, cLogDebug, ("NS%X Format In progress\n", pCmdInfo->NSID-1));
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cFormatInProgress, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if (sNvmeIoMgr.sstatus == SAN_STATUS_OPERATION)
    {
        Debug_Log(cLogHost, cLogDebug, ("Sanitize In progress\n"));
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
        smSaniFlag = TRUE;
    }
    else if (pCmdInfo->DW1.EC)
    {
        uint32_t owner = HalNvme_ControllerGetNamespaceOwner(pCmdInfo->NSID - 1);
        uint32_t nlb   = pCmdInfo->DW4.NLB + 1;
        uint32_t slbah = pCmdInfo->SLBA_HI_CDW11 - rNvmeController.namespaceInfo[pCmdInfo->NSID - 1].BLBAH;
        uint64_t lba   = MAKE_U64(slbah, pCmdInfo->SLBA_LO_CDW10);
        //uint64_t lba   = MAKE_U64(pCmdInfo->SLBA_HI_CDW11, pCmdInfo->SLBA_LO_CDW10);
        uint64_t nsze  = HalNvme_ControllerGetNamespaceSize(pCmdInfo->NSID - 1);
        uint32_t pi    = sNvmeIoMgr.nsInfo.ns[pCmdInfo->NSID - 1].PI;
        //lba -= rNvmeController.namespaceInfo[pCmdInfo->NSID - 1].BLBA;
        uint32_t msize = DeviceDataFormat_GetLbaMetaDataSize(rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF);
        uint32_t MS    = sNvmeIoMgr.nsInfo.ns[pCmdInfo->NSID - 1].MS;

        uint32_t expectPRP1XferSize = HalNvme_DatmGetDataSizeFromLbaf(rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF);
        uint32_t hostPageSize       = (1 << (12 + HalNvme_ControllerGetMemoryPageSize(pCmdInfo->DW1.FID)));
        uint32_t PRP1XferSize       = hostPageSize - (pCmdInfo->PRP1_LOW & (hostPageSize - 1));

        if ((!pCmdInfo->NSID) || (pCmdInfo->NSID > SUP_NUM_OF_NAMESPACES))
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else if (!(owner & BIT(pCmdInfo->DW1.FID)))
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else if ((pCmdInfo->PRP1_LOW & PRP_ALIGN_MASK))// || (pCmdInfo->PRP2_LOW & PRP_OFFSET_MASK))
        {
            D_PRINTF("[PRP_INVALID] PRP1 LOW:%X  HIGH:%X PRP2 LOW:%X  HIGH:%X\n", pCmdInfo->PRP1_LOW, pCmdInfo->PRP1_HIGH, pCmdInfo->PRP2_LOW,  pCmdInfo->PRP2_HIGH);
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else if (((lba + nlb) > nsze) || (lba >= nsze))
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else if ((pi == cPiType1) && (pCmdInfo->DW12.PRINFO & PRINFO_PRCHK_REF_TAG) && (pCmdInfo->ILBRT != pCmdInfo->SLBA_LO_CDW10))
        {
            #if (PI_TRACELOG_ENABLE == TRUE)
            TraceLog_PI_Info_t PITraceLogInfo = {0};

            PITraceLogInfo.pi = pi;
            PITraceLogInfo.PRINFO = pCmdInfo->DW12.PRINFO;
            PITraceLogInfo.ILBRT  = pCmdInfo->ILBRT;
            PITraceLogInfo.PRACT  = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
            PITraceLogInfo.MS = MS;
            PITraceLogInfo.metadatasize = msize;
            PITraceLogInfo.nlb = nlb;
            PITraceLogInfo.LBAF = rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF;
            PITraceLogInfo.errorStatus  = cInvalidProtectionInformation;
            TRACELOG_RECORD_ERROR(cTrHostPIErrInfo, &PITraceLogInfo, sizeof(TraceLog_PI_Info_t));
            #endif
            pCmd->error = Nvme_MakeCommandSpecificErrorCode(cInvalidProtectionInformation, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else if ((pi == cPiType3) && (pCmdInfo->DW12.PRINFO & PRINFO_PRCHK_REF_TAG))
        {
            #if (PI_TRACELOG_ENABLE == TRUE)
            TraceLog_PI_Info_t PITraceLogInfo = {0};

            PITraceLogInfo.pi = pi;
            PITraceLogInfo.PRINFO = pCmdInfo->DW12.PRINFO;
            PITraceLogInfo.PRACT  = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
            PITraceLogInfo.MS = MS;
            PITraceLogInfo.metadatasize = msize;
            PITraceLogInfo.nlb = nlb;
            PITraceLogInfo.LBAF = rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF;
            PITraceLogInfo.errorStatus  = cInvalidProtectionInformation;
            TRACELOG_RECORD_ERROR(cTrHostPIErrInfo, &PITraceLogInfo, sizeof(TraceLog_PI_Info_t));
            #endif
            pCmd->error = Nvme_MakeCommandSpecificErrorCode(cInvalidProtectionInformation, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    #if METADATA_FUNC_SUPPORT
        else if ((pi) && (MS) && (msize == META_SIZE_8B))
        {
            if ((pCmdInfo->DW12.PRINFO & PRINFO_PRACT) && (nlb > (HOST_MDTS >> (sNvmeIoMgr.nsInfo.ns[pCmd->xferEntry.nsId].cau_shift? 9:12))))
            {
                #if (PI_TRACELOG_ENABLE == TRUE)
                TraceLog_PI_Info_t PITraceLogInfo = {0};

                PITraceLogInfo.pi = pi;
                PITraceLogInfo.PRINFO = pCmdInfo->DW12.PRINFO;
                PITraceLogInfo.PRACT  = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
                PITraceLogInfo.MS = MS;
                PITraceLogInfo.metadatasize = msize;
                PITraceLogInfo.nlb = nlb;
                PITraceLogInfo.LBAF = rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF;
                PITraceLogInfo.errorStatus  = cInvalidFieldIncommand;
                TRACELOG_RECORD_ERROR(cTrHostPIErrInfo, &PITraceLogInfo, sizeof(TraceLog_PI_Info_t));
                #endif
                D_PRINTF("[NLB] PRACT=1    NLB over MDTS  Invalid Feild\n");
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else if (((pCmdInfo->DW12.PRINFO & PRINFO_PRACT) == 0) && ((nlb * DeviceDataFormat_GetHlbuTotalSize(rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF)) > HOST_MDTS))
            {
                #if (PI_TRACELOG_ENABLE == TRUE)
                TraceLog_PI_Info_t PITraceLogInfo = {0};

                PITraceLogInfo.pi = pi;
                PITraceLogInfo.PRINFO = pCmdInfo->DW12.PRINFO;
                PITraceLogInfo.PRACT  = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
                PITraceLogInfo.MS = MS;
                PITraceLogInfo.metadatasize = msize;
                PITraceLogInfo.nlb = nlb;
                PITraceLogInfo.LBAF = rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF;
                PITraceLogInfo.errorStatus  = cInvalidFieldIncommand;
                TRACELOG_RECORD_ERROR(cTrHostPIErrInfo, &PITraceLogInfo, sizeof(TraceLog_PI_Info_t));
                #endif
                D_PRINTF("[NLB] PRACT=0    NLB over MDTS  Invalid Feild\n");
                pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else if (rNvmeHwIoCmd[pCmd->xferEntry.hostCmdId].dw0.b.LBAF == cDeviceDataFormatHost4KMeta8B)
            {
                if ((pCmdInfo->DW12.PRINFO & PRINFO_PRACT) == 0)
                {
                    expectPRP1XferSize += msize;
                }
                // D_PRINTF("[PRP2] expectPRP1XferSize:%X  PRP1XferSize:%X\n", expectPRP1XferSize, PRP1XferSize);

                if (expectPRP1XferSize < PRP1XferSize)
                {
                    #if (PI_TRACELOG_ENABLE == TRUE)
                    TraceLog_PI_Info_t PITraceLogInfo = {0};

                    PITraceLogInfo.pi = pi;
                    PITraceLogInfo.PRINFO = pCmdInfo->DW12.PRINFO;
                    PITraceLogInfo.PRACT  = pCmdInfo->DW12.PRINFO & PRINFO_PRACT;
                    PITraceLogInfo.MS = MS;
                    PITraceLogInfo.metadatasize = msize;
                    PITraceLogInfo.expectPRP1XferSize = expectPRP1XferSize;
                    PITraceLogInfo.PRP1XferSize = PRP1XferSize;
                    PITraceLogInfo.errorStatus  = cPrpOffsetInvalid;
                    TRACELOG_RECORD_ERROR(cTrHostPIErrInfo, &PITraceLogInfo, sizeof(TraceLog_PI_Info_t));
                    #endif
                    D_PRINTF("[PRP2] PRP offset invalid   expectPRP1XferSize:%X  PRP1XferSize:%X\n", expectPRP1XferSize, PRP1XferSize);
                    pCmd->error = Nvme_MakeGenericCommandErrorCode(cPrpOffsetInvalid, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else
                {
                    D_PRINTF("[PRP2] Complete the cmd without error code.\n");
                    pCmd->error = cEcNoError;
                }
            }
            else
            {
                pCmd->error = cEcNoError;
            }
        }
    #endif
        else
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        //TODO: if WP, the error code should be 20h, NS is write protected.
        Debug_Log(cLogHost, cLogDebug, ("Commands EC SET %X (%X %X %X %X %X %X)\n", pCmdInfo->DW0.CID, pCmdInfo->DW0.all, pCmdInfo->DW1.all, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->DW4.all, pCmdInfo->NSID));
        //pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        //D_PRINTF("Commands EC SET %X (%X %X %X %X %X %X %X)\n", pCmdInfo->DW0.CID, pCmdInfo->DW0.all, pCmdInfo->DW1.all, pCmdInfo->SLBA_LO_CDW10, pCmdInfo->SLBA_HI_CDW11, pCmdInfo->DW4.all, pCmdInfo->DW12.all, pCmdInfo->NSID);
    }
    // else
    // {
    //     pCmd->error = cEcNoError;
    // }

    HCMD_SET_STATE(pCmd, cHcmdStateAssigned);
}
#endif

inline void NvmeCmd_ValidateNamespaceId(HostCmd_t* pCmd, NvmeFwIoCmdFmtExt_t* pCmdInfo, NsInfo_t* NsTable)
{
#if (CO_SUPPORT_NAMESPACE_MANAGEMENT == FEATURE_SUPPORTED)
    uint32_t  funId = NVME_GET_FUNCTION_INDEX(pCmd->cmdId);

    if ((pCmdInfo->NSID == 0 || pCmdInfo->NSID > SUP_NUM_OF_NAMESPACES))
    {
        if (pCmdInfo->NSID != NVME_GLOBAL_NAMESPACE_ID)
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    //else if (!(NvmeCmd_ActiveNamespace( pCmdInfo->NSID, funId)))
    //{
    //    pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    //}
#else
    // * HW Commnad SRAM NSID only 8bit, the global NSID 4 Byte -> 1Byte
    if ((pCmdInfo->NSID == 0 || pCmdInfo->NSID > NVME_NUM_OF_NAMESPACES))
    {
        if (pCmdInfo->NSID != NVME_GLOBAL_NAMESPACE_ID)
        {
            pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    else if (!NsTable->ns[pCmdInfo->NSID - 1].Create)
    {
        M_PRINTF("[HCMD:%4X] NSID=%X - NAMESPACE INVALID\n", pCmd->cmdId, pCmdInfo->NSID);

        // Invalid namespace.
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if (!NsTable->ns[pCmdInfo->NSID - 1].Attach) //(pCdb->NSID != cNvmeGlobalNamespaceId)
    {
        pCmd->error = Nvme_MakeGenericCommandErrorCode(cNamespaceNotReady, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
#endif
}
