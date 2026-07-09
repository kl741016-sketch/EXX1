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

#include "AdminProcessorIpc.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeMrq.h"
#include "NvmeStatusCodes.h"
#include "HalNvmeController.h"
#include "NvmeSramData.h"
#include "NvmeQueues.h"
#include "NvmeDirective.h"
#include "DeviceDataFormat.h"
#include "Debug.h"
#include "HostAdminVar.h"
#include "FwConfig.h"
#include "FirmwareConfig.h"
#include "MemIo.h"
#if (_MEDIA_ == MEDIA_NONE)
#include "CacheInc.h"
#endif
#include "SharedVarsSoc.h"
#include "SysInfoCommon.h"
#include "SysInfo.h"
#include "WarmBootStatistics.h"
#include "DebugDump.h"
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
// Directive send - Identify
static Error_t Identify_OP_Enable_Directive(NvmeAdminDirectiveSendCommand_t* pCdb);

// Directive send - Streams
static Error_t Stream_OP_RelIdentifier(NvmeAdminDirectiveSendCommand_t* pCdb);
static Error_t Stream_OP_RelResource(NvmeAdminDirectiveSendCommand_t* pCdb);

// Directive Receive - Identify
static Error_t Identify_OP_ReturnParameter(uint32_t nsid, DirecIdentifyReturnPara_t* pReturnPara);

// Directive Receive - Streams
static Error_t Stream_OP_ReturnParameter(StreamReturnPara_t* pReturnPara, uint32_t nsid);
static Error_t Stream_OP_GetStatus(uint16_t* pReturnSta, uint32_t nsid);
static Error_t Stream_OP_AllocResource(NvmeAdminDirectiveRecieveCommand_t* pCdb, HostAdminCmdCtx_t* pHostCmd);


//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if CO_SUPPORT_DIRECTIVES
DRAM_DATA NvmeDirectiveMgr_t  gDirectiveMgr;
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Directive Initial
**/
//-----------------------------------------------------------------------------
void DirectiveMgr_Init(void)
{
    //Need to consider Normal mode or host direct mode
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);
    #if CO_SUPPORT_DIRECTIVES
    MEM_CLR(&gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    MEM_COPY(&gDirectiveMgr, &SYSINFO->d.Directive, sizeof(NvmeDirectiveMgr_t));
    #endif
}

//-----------------------------------------------------------------------------
/**
    Directive Completion
**/
//-----------------------------------------------------------------------------
void DirectiveCompletion(IpcAdminStatusEntry_t* pEntry)
{
    HostAdminCmdCtx_t* pCmd = &gHostAdminCmd[pEntry->hostCmdId];

    #if (ADMIN_RECOVERY_ENABLE)
    if (pEntry->param0 != cInitBootRecovery)
    #endif
    {
        Debug_Log(cLogNvme, cLogInfo,("[CMD ] Directive Cpl. cmdid|%x\n", pCmd->ctx.cmdId));
        NvmeCmd_AdminComplete(pCmd, pCmd->ctx.cmdId, &pCmd->sdb, pCmd->ctx.error);
    }
}

//-----------------------------------------------------------------------------
/**
    Send Directive 2 Hp
**/
//-----------------------------------------------------------------------------
Error_t SendDirective2Hp(HostAdminCmdCtx_t* pHostCmd, bool isRecovery)
{
    Error_t result = cEcNoError;

    #if CO_SUPPORT_DIRECTIVES
    MEM_COPY(&smDirectiveMgr,      &gDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};
    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .hostCmdId    = pHostCmd->intCmdId,
        .pCallBack    = (IpcCallback_t)(&DirectiveCompletion),
        .internalOnly = 1,
        .internal.opc = cIpcOpcDirectiveRequest
    };

    // For Admin mode recovery
    #if (ADMIN_RECOVERY_ENABLE)
    if (isRecovery) 
    {
        ipcAdminCmdEntry.internal.msg[0]        = cInitBootRecovery;
        rNvmeController.controller[0].CSTS.b.PP = 1;
    }
    #endif

    HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    pHostCmd->ctx.attr.b.overlapped = TRUE;
    return result;
}

//-----------------------------------------------------------------------------
/**
    Stream - Check Stream Enable or Disable
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static uint32_t Stream_CheckStreamEnable(uint32_t nsid)
{
    uint32_t idx;
    uint32_t streamEn = DISABLE;

    if (nsid && (nsid <= SUP_NUM_OF_NAMESPACES) && (gNvmeIfMgr.NsMgr.ns[nsid - 1].Attach))
    {
        if (gDirectiveMgr.dirEn[(nsid - 1)].Stream) streamEn = ENABLE;
    }
    else if (nsid == 0xFFFFFFFF)
    {
        if (gDirectiveMgr.directiveMode == DIRE_TYPE_STREAMS) streamEn = ENABLE;
    }

    return streamEn;
}
#endif

//-----------------------------------------------------------------------------
/**
    Directive send - Admin 19h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_DirectiveSend(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminDirectiveSendCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminDirectiveSendCommand_t *, NvmeCmd_GetAdminCmdPointer());
    #if CO_SUPPORT_DIRECTIVES
    Debug_Log(cLogNvme, cLogDebug,("[CMD ] %s DTYPE=%2X DOPER=%1X, DW12=%X, numd:%x Mode:%x, nsid:%x\n", "DirectiveSend",
        pCdb->DTYPE, pCdb->DOPER, pCdb->dw12, pCdb->NUMD, gDirectiveMgr.directiveMode, pCdb->DW9_0.NSID));
    MEM_COPY(&gDirectiveMgr, &smDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    switch (pCdb->DTYPE)
    {
        case DIRE_TYPE_IDENTIFY:
            switch(pCdb->DOPER)
            {
                case IDENTIFY_OP_ENABLEDIRE:
                    pHostCmd->ctx.error = Identify_OP_Enable_Directive(pCdb);
                    if (pHostCmd->ctx.error == cEcNoError)
                    SendDirective2Hp(pHostCmd, false);
                    break;
                default:
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    break;
            }
            break;

        #if CO_SUPPORT_STREAM_DIRECTIVE
        case DIRE_TYPE_STREAMS:
            if (Stream_CheckStreamEnable(pCdb->DW9_0.NSID))
            {
                switch (pCdb->DOPER)
                {
                    case STREAM_OP_RELIDENT:
                        pHostCmd->ctx.error = Stream_OP_RelIdentifier(pCdb);
                        if (pHostCmd->ctx.error == cEcNoError)
                        SendDirective2Hp(pHostCmd, false);
                        break;
                    case STREAM_OP_RELRES:
                        pHostCmd->ctx.error = Stream_OP_RelResource(pCdb);
                        if (pHostCmd->ctx.error == cEcNoError)
                        {
                            SendDirective2Hp(pHostCmd, false);
                        }
                        break;
                    default:
                        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        break;
                }
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        #endif

        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    Directive send - Identify - Enable Directive

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
static Error_t Identify_OP_Enable_Directive(NvmeAdminDirectiveSendCommand_t* pCdb)
{
    Error_t  error = cEcNoError;
    uint32_t nsId;
    uint8_t  nextDtype = 0xFF;  // Do nothing

    switch (pCdb->enable_DTYPE)
    {
        #if CO_SUPPORT_STREAM_DIRECTIVE
        case DIRE_TYPE_STREAMS:
            break;
        #endif
        default:
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    #if CO_SUPPORT_STREAM_DIRECTIVE
    uint8_t  currDtype = gDirectiveMgr.directiveMode;
    if (currDtype == DIRE_TYPE_NORMAL)
    {
        if (pCdb->enable_DTYPE == DIRE_TYPE_STREAMS)
        {
            nextDtype = (!pCdb->enable_ENDIR)? 0xFF : DIRE_TYPE_STREAMS;
        }

    }
    else if (currDtype == DIRE_TYPE_STREAMS)
    {
        if (pCdb->enable_DTYPE == DIRE_TYPE_STREAMS)
        {
            //directiveSwitchMode = (!pCdb->enable_ENDIR)? DIRE_TYPE_NORMAL : 0xFF;
            nextDtype = DIRE_TYPE_STREAMS;
        }
    }

    if (pCdb->DW9_0.NSID != 0xFFFFFFFF)  //SRS_NVMeCommandResponse 0.14.0
    {
        if ((pCdb->DW9_0.NSID > SUP_NUM_OF_NAMESPACES) || (pCdb->DW9_0.NSID == 0))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }

    if (nextDtype == 0xFF) // Do nothing

    {
        return cEcNoError;
    }

    if (!IS_SAME_MODE(currDtype, nextDtype))
    {
        if (smDebugFeature.bootFinishBitMap != ALL_CPU_BOOT_FINISH)
        {
            Debug_Log(cLogNvme, cLogInfo,("[DRTV] Switch Mode Abort | bootFinishBitMap %x\n", smDebugFeature.bootFinishBitMap));
            return Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        if (gNvmeIfMgr.NsMgr.allocatedNsCnt)
        {
            Debug_Log(cLogNvme, cLogInfo,("[DRTV] Switch Mode Abort | allocatedNsCnt %d\n", gNvmeIfMgr.NsMgr.allocatedNsCnt));
            return Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else
        {
            #if 0
            for (uint32_t idx = 0 ; idx < NVME_BITMAP_ENTRY_COUNT; idx++)
            {
                if (rNvmeBitmap.CIABM[idx])
                {
                    return Nvme_MakeGenericCommandErrorCode(cCommandAbortRequested, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
            }
            #endif
        }
    }

    if (nextDtype == DIRE_TYPE_NORMAL)
    {
        // if (pCdb->DW9_0.NSID != 0xFFFFFFFF)
        // {
        //     return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        // }
        MEM_CLR(&gDirectiveMgr.All, sizeof(NvmeDirectiveMgr_t));
        //gDirectiveMgr.directiveMode = DIRE_TYPE_NORMAL;
    }
    else if (nextDtype == DIRE_TYPE_STREAMS)
    {
        if (pCdb->DW9_0.NSID && (pCdb->DW9_0.NSID <= SUP_NUM_OF_NAMESPACES)) //&& gNvmeIfMgr.ns[(pCdb->DW9_0.NSID - 1)].table.Attach)
        {
            gDirectiveMgr.dirEn[(pCdb->DW9_0.NSID - 1)].Stream = pCdb->enable_ENDIR;
            if (pCdb->enable_ENDIR == DISABLE)
            {
                MEM_CLR(&gDirectiveMgr.streamInfo[(pCdb->DW9_0.NSID - 1)], sizeof(StreamInfo_t));
            }
        }
        else if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
        {
            for (nsId = 1; nsId <= SUP_NUM_OF_NAMESPACES; nsId++)
            {
                if (pCdb->enable_ENDIR == DISABLE)
                {
                    MEM_CLR(&gDirectiveMgr.streamInfo[(nsId - 1)], sizeof(StreamInfo_t));
                }
                //if (gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach)
                {
                    gDirectiveMgr.dirEn[(nsId - 1)].Stream = pCdb->enable_ENDIR;
                }
            }
        }
        else
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        for (nsId = 1; nsId <= SUP_NUM_OF_NAMESPACES; nsId++)
        {
            if (gDirectiveMgr.dirEn[(nsId - 1)].Stream)
            {
                gDirectiveMgr.directiveMode = DIRE_TYPE_STREAMS;
                break;
            }
            if (nsId == SUP_NUM_OF_NAMESPACES)
            {
                gDirectiveMgr.directiveMode = DIRE_TYPE_NORMAL;
            }
        }

    }
    #endif
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Directive send - Stream - Release Identifier
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static Error_t Stream_OP_RelIdentifier(NvmeAdminDirectiveSendCommand_t* pCdb)
{
    uint32_t openIdx;
    uint32_t remainCnt;
    uint8_t  streamx;

    if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ((pCdb->DW9_0.NSID > SUP_NUM_OF_NAMESPACES) || (pCdb->DW9_0.NSID == 0) || (!gNvmeIfMgr.NsMgr.ns[pCdb->DW9_0.NSID - 1].Attach))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    {
        if (pCdb->DSPEC)
        {
            for (openIdx = 0; openIdx < gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt; openIdx++)
            {
                if (gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].idTable[openIdx] == pCdb->DSPEC)
                {
                    remainCnt = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt - (openIdx + 1);

                    streamx = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].stream[openIdx];
                    MEM_CLR(&gDirectiveMgr.streamManage[streamx], sizeof(StreamManagement_t));
                    BIT_CLR(gDirectiveMgr.streamBmap, BIT(streamx));

                    while (remainCnt)
                    {
                        gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].idTable[openIdx] = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].idTable[openIdx + 1];
                        gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].stream[openIdx] = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].stream[openIdx + 1];

                        remainCnt--;
                        openIdx++;
                    }
                    gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].idTable[(gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt - 1)] = 0;
                    gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].stream[(gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt - 1)] = 0;

                    gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt--;

                    return cEcNoError;
                }
            }
        }
    }

    return cEcNoError;
}
#endif

//-----------------------------------------------------------------------------
/**
    Directive send - Stream - Release Resources
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static Error_t Stream_OP_RelResource(NvmeAdminDirectiveSendCommand_t* pCdb)
{
    uint32_t eNsid;
    uint32_t sNsid = pCdb->DW9_0.NSID;
    uint8_t  streamx;
    uint32_t openIdx;

    if (((sNsid > SUP_NUM_OF_NAMESPACES) && (sNsid != 0xFFFFFFFF)) || (sNsid == 0) ||
        (!gNvmeIfMgr.NsMgr.ns[pCdb->DW9_0.NSID - 1].Attach))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (sNsid == 0xFFFFFFFF)
    {
        sNsid = 1;
        eNsid = SUP_NUM_OF_NAMESPACES;
    }
    else
    {
        eNsid = sNsid;
    }

    do
    {
        for (openIdx = 0; openIdx < gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].openCnt; openIdx++)
        {
            streamx = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].stream[openIdx];
            MEM_CLR(&gDirectiveMgr.streamManage[streamx], sizeof(StreamManagement_t));
            BIT_CLR(gDirectiveMgr.streamBmap, BIT(streamx));
        }
        MEM_CLR(&gDirectiveMgr.streamInfo[sNsid - 1], sizeof(StreamInfo_t));
    } while (++sNsid <= eNsid);

    return cEcNoError;
}
#endif
//-----------------------------------------------------------------------------
/**
    Directive Receive command handler (1Ah)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_DirectiveReceive(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminDirectiveRecieveCommand_t* pCdb = REINTERPRET_CAST(NvmeAdminDirectiveRecieveCommand_t *, NvmeCmd_GetAdminCmdPointer());
    void*       pDirectiveData   = (void*)gAdminCmdResMgr.pAdminXferBuff;
    Error_t     error            = cEcNoError;
    NvmeCmdId_t cmdId            = pHostCmd->ctx.cmdId;
    uint32_t    transferSize     = sizeof(uint32_t) * (pCdb->NUMD + 1);
    uint32_t    nsId             = pCdb->DW9_0.NSID;

    Debug_Log(cLogNvme, cLogDebug,("[CMD ] %s DTYPE=%2X DOPER=%1X, numd:%x nsId:%x Mode:%x\n", "DirectiveReceive", pCdb->DTYPE, pCdb->DOPER, pCdb->NUMD, nsId, gDirectiveMgr.directiveMode));

    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    #if CO_SUPPORT_DIRECTIVES
    MEM_CLR(pDirectiveData , (4 * KBYTE));
    MEM_COPY(&gDirectiveMgr, &smDirectiveMgr, sizeof(NvmeDirectiveMgr_t));
    #endif

    switch(pCdb->DTYPE)
    {
        case DIRE_TYPE_IDENTIFY:
            switch (pCdb->DOPER)
            {
                case IDENTIFY_OP_RETURNPARA:
                    pHostCmd->ctx.error = Identify_OP_ReturnParameter(nsId, pDirectiveData);
                    break;
                default:
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                    break;
            }
            break;

        #if CO_SUPPORT_STREAM_DIRECTIVE
        case DIRE_TYPE_STREAMS:
            if (Stream_CheckStreamEnable(pCdb->DW9_0.NSID))
            {
                switch (pCdb->DOPER)
                {
                    case STREAM_OP_RETURNPARA:
                        pHostCmd->ctx.error = Stream_OP_ReturnParameter(pDirectiveData, pCdb->DW9_0.NSID);
                        break;
                    case STREAM_OP_GETSTA:
                        pHostCmd->ctx.error = Stream_OP_GetStatus(pDirectiveData, pCdb->DW9_0.NSID);
                        break;
                    case STREAM_OP_ALLOCRES:
                        pHostCmd->ctx.error = Stream_OP_AllocResource(pCdb, pHostCmd);
                        if (pHostCmd->ctx.error == cEcNoError)
                        {
                            SendDirective2Hp(pHostCmd, false);
                        }
                        transferSize = 0;
                        break;
                    default:
                        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                        break;
                }
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        #endif

        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

    if(error == cEcInvalidParameter)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }


    if (pHostCmd->ctx.error == cEcNoError && (transferSize))
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pDirectiveData, transferSize, cNoAutoFreeBuffer, NULL);
    }
}

//-----------------------------------------------------------------------------
/**
    Directive Receive - Identify - ReturnParameter
**/
//-----------------------------------------------------------------------------
static Error_t Identify_OP_ReturnParameter(uint32_t nsid, DirecIdentifyReturnPara_t* pReturnPara)
{
    if (nsid == 0xFFFFFFFF)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else if ((nsid == 0) || (nsid > SUP_NUM_OF_NAMESPACES))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    // --- Directives Support
    pReturnPara->supp_Identify      = ENABLE;
    pReturnPara->supp_Streams       = CO_SUPPORT_STREAM_DIRECTIVE;

    // --- Directives Enable
    pReturnPara->enab_Identify      = ENABLE;
    #if CO_SUPPORT_DIRECTIVES
    pReturnPara->enab_Streams       = (gDirectiveMgr.directiveMode == DIRE_TYPE_STREAMS)? 1:0;
    #endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
     Directive Receive - Stream - Retrun Parameters
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static Error_t Stream_OP_ReturnParameter(StreamReturnPara_t* pReturnPara, uint32_t nsid)
{
    uint32_t nsidIdx;
    uint32_t tolAllocCnt = 0;
    uint32_t tolOpenCnt  = 0;

    if (nsid != 0xFFFFFFFF)
    {
        if ((nsid > SUP_NUM_OF_NAMESPACES) || (nsid == 0))// SRS_NVMeCommandResponse 0.14.0 || (!gNvmeIfMgr.NsMgr.ns[nsid - 1].Attach))
        {
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }

    pReturnPara->msl  = SUP_NUM_OF_stream;

    for (nsidIdx = 0; nsidIdx < SUP_NUM_OF_NAMESPACES; nsidIdx++)
    {
        tolAllocCnt += gDirectiveMgr.streamInfo[nsidIdx].allocCnt;
    }
    pReturnPara->nssa = SUP_NUM_OF_stream - tolAllocCnt;

    for (nsidIdx = 0; nsidIdx < SUP_NUM_OF_NAMESPACES; nsidIdx++)
    {
        tolOpenCnt += gDirectiveMgr.streamInfo[nsidIdx].openCnt;
    }
    pReturnPara->nsso = tolOpenCnt;

    pReturnPara->nssc = 1;

    if (nsid && (nsid <= SUP_NUM_OF_NAMESPACES) && gNvmeIfMgr.NsMgr.ns[nsid - 1].Attach)
    {
        //pReturnPara->sws = (STREAM_SWS / DeviceDataFormat_GetLbaDataSize((DeviceDataFormatId_t)gNvmeIfMgr.NsMgr.ns[nsid - 1].LBAF));
        //pReturnPara->sgs = STREAM_SGS / STREAM_SWS;
        pReturnPara->sws = STREAM_SWS << gNvmeIfMgr.NsMgr.ns[nsid - 1].cau_shift;
        pReturnPara->sgs = STREAM_SGS / STREAM_SWS;  // TBD
        pReturnPara->nsa = gDirectiveMgr.streamInfo[nsid - 1].allocCnt;
        pReturnPara->nso = gDirectiveMgr.streamInfo[nsid - 1].openCnt;
    }

    return cEcNoError;
}
#endif

//-----------------------------------------------------------------------------
/**
     Directive Receive - Stream - Get Status
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static Error_t Stream_OP_GetStatus(uint16_t* pReturnSta, uint32_t nsid)
{
    uint32_t idx, nsIdx;

    if (nsid && (nsid <= SUP_NUM_OF_NAMESPACES))
    {
        if (gNvmeIfMgr.NsMgr.ns[(nsid - 1)].Attach)
        {
            pReturnSta[0] = gDirectiveMgr.streamInfo[(nsid - 1)].openCnt;
            for (idx = 0; idx < gDirectiveMgr.streamInfo[(nsid - 1)].openCnt; idx++)
            {
                pReturnSta[(idx + 1)] = gDirectiveMgr.streamInfo[(nsid - 1)].idTable[idx];
            }
        }
    }
    else if (nsid == 0xFFFFFFFF)
    {
        uint32_t dataIdx = 1;

        pReturnSta[0] = 0;
        for (idx = 0; idx < 16; idx++)
        {
            if ((!gDirectiveMgr.streamManage[idx].attribute) && (gDirectiveMgr.streamManage[idx].nsid))
            {
                pReturnSta[dataIdx] = gDirectiveMgr.streamManage[idx].pstream;
                pReturnSta[0]++;
            }
        }
    }
    else
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    return cEcNoError;
}
#endif

//-----------------------------------------------------------------------------
/**
     Directive Receive - Stream  - AllocResource
**/
//-----------------------------------------------------------------------------
#if CO_SUPPORT_STREAM_DIRECTIVE
static Error_t Stream_OP_AllocResource(NvmeAdminDirectiveRecieveCommand_t* pCdb, HostAdminCmdCtx_t* pHostCmd)
{
    //NvmeSdb_t* pSdb;
    NvmeSdb_t* pSdb = &pHostCmd->sdb;
    uint32_t   nsidIdx;
    uint32_t   tolAllocCnt = 0;

    if (pCdb->DW9_0.NSID == 0xFFFFFFFF)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ((pCdb->DW9_0.NSID > SUP_NUM_OF_NAMESPACES) || (pCdb->DW9_0.NSID == 0) || (!gNvmeIfMgr.NsMgr.ns[pCdb->DW9_0.NSID - 1].Attach))
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if (gDirectiveMgr.streamInfo[(pCdb->DW9_0.NSID - 1)].allocCnt)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    for (nsidIdx = 0; nsidIdx < SUP_NUM_OF_NAMESPACES; nsidIdx++)
    {
        tolAllocCnt += gDirectiveMgr.streamInfo[nsidIdx].allocCnt;
    }

    if (tolAllocCnt < SUP_NUM_OF_stream)
    {
        if (pCdb->NSR > (SUP_NUM_OF_stream - tolAllocCnt))
        {
            gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].allocCnt = SUP_NUM_OF_stream - tolAllocCnt;
        }
        else
        {
            gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].allocCnt = pCdb->NSR;
        }
    }
    else
    {
        return Nvme_MakeCommandSpecificErrorCode(cStreamResourceAllocationFailed, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    pSdb->DW0 = gDirectiveMgr.streamInfo[pCdb->DW9_0.NSID - 1].allocCnt;
    return cEcNoError;
}
#endif






