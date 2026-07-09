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
#include "NvmeAdminDataTransfer.h"
#include "FirmwareConfig.h"
#include "NvmeSecurity.h"
#include "NvmeGetLogPage.h"
#include "HostAdminVar.h"
#include "MemIo.h"
#include "AdminProcessorIpc.h"
#include "SharedVarsSoc.h"
#include "NvmeMrq.h"
#include "TcgCommon.h"
#include "SysInfo.h"
#include "SysInfoCommon.h"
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
DRAM_CODE void NvmeSecSend2TcgBuf (HostAdminCmdCtx_t* pHcmdQ, uint32_t length, uint8_t* buf);
DRAM_CODE void TCGSend2Extra(uint32_t nsid, uint8_t secp, uint16_t spsp, uint32_t len, uint32_t opCode);
tADMIN_CMD_STATUS NvmeCmd_ProcessSecurity(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry, uint32_t opCode);
DRAM_CODE void NvmeCmd_SecuritySendCallback(void* pHostCmd);


//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data prototype
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//    Prepare Supported Security Protocol list (PID = 0x00)
//    @param[in]  buf ptr
//    @param[out] none
//
//    ref SPC-4 page 467
//-----------------------------------------------------------------------------
DRAM_CODE void Prepare_PID_00_List(U8 *pbuf)
{
    uint8_t i = 0;
    uint16_t length = 0;
    Debug_Log(cLogTcg, cLogInfo,("[TCG] Prepare_PID_00_List\n"));

    ((P00List_t*)pbuf)->protocolID[i++] = cSECURITY_INFO;
    length++;

#if (_TCG_ != TCG_NONE)
    ((P00List_t*)pbuf)->protocolID[i++] = cTCG_PID_01;
    length++;

    ((P00List_t*)pbuf)->protocolID[i++] = cTCG_PID_02;
    length++;

#if (_TCG_ == TCG_EDRV)
    ((P00List_t*)pbuf)->protocolID[i++] = cIEEE1667_PID;
    length++;
#endif

    ((P00List_t*)pbuf)->lengthHigh = (uint8_t)(length >> 8);
    ((P00List_t*)pbuf)->lengthLow  = (uint8_t)(length & 0xFF);
#endif
}

//-----------------------------------------------------------------------------
/**
    Security Send command handler (81h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeCmd_SecuritySend(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminSecuritySendCommand_t* pNvmeAdminCmd;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminSecuritySendCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSecuritySendCommand_t*, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogTcg, cLogInfo,("[TCG] %s cmdId|%X NSSF|%4X SPSP|%4X SECP|%2X TL|%X\n", __FUNCTION__, pHostCmd->ctx.cmdId, pNvmeAdminCmd->NSSF, ((uint16_t)(0x100 * (uint16_t)pNvmeAdminCmd->SPSP1) + (uint16_t)pNvmeAdminCmd->SPSP0), pNvmeAdminCmd->SECP, pNvmeAdminCmd->TL));

    if((pNvmeAdminCmd->DW9_0.FUSE != 0x0) || (pNvmeAdminCmd->DW9_0.PSDT != 0x0))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    switch (pNvmeAdminCmd->SECP)
    {
    #if (_TCG_ != TCG_NONE && TCG_ENABLE)
        case cIEEE1667_PID:
            // TcgNvme_AdminJobIssue(tcgHostSubOp_CHKIEEESILO, DWORD_MASK, DWORD_MASK, DWORD_MASK, NULL);
            break;
        case cTCG_PID_01:
        case cTCG_PID_02:
        case cHAVUC_PID:
        case cCCFC_PID:
            if (pNvmeAdminCmd->TL <= TCG_HST_TCRX_BUF_LEN)
            {
                NvmeSecSend2TcgBuf(pHostCmd, pNvmeAdminCmd->TL, (uint8_t*)SYSINFO->d.Security.d.Misc.d.TcgMisc.d.shareVar.pHstTxRxBuf);
                // TCGSend2Extra(pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->SECP, ((uint16_t)(0x100 * (uint16_t)pNvmeAdminCmd->SPSP1) + (uint16_t)pNvmeAdminCmd->SPSP0), pNvmeAdminCmd->TL, cExtraOpTcgSend);

                //pHostCmd->nextStep = SECURITY_CMD_TO_EXTRA;
                //NvmeCmd_ProcessSecurity(pHostCmd, NULL, cExtraOpTcgSend);
            }
            else
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

    #endif
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
}

//-----------------------------------------------------------------------------
/**
    Securite Receive command handler (82h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeCmd_SecurityReceive(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminSecurityReceiveCommand_t* pNvmeAdminCmd;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminSecurityReceiveCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSecurityReceiveCommand_t*, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogTcg, cLogInfo,("[TCG] %s cmdId|%X NSSF|%4X SPSP|%4X SECP|%2X TL|%X overlapped|%x\n", __FUNCTION__, pHostCmd->ctx.cmdId, pNvmeAdminCmd->NSSF, ((uint16_t)(0x100 * (uint16_t)pNvmeAdminCmd->SPSP1) + (uint16_t)pNvmeAdminCmd->SPSP0), pNvmeAdminCmd->SECP, pNvmeAdminCmd->AL, pHostCmd->ctx.attr.b.overlapped));
    #if (TCG_ENABLE)
    void* pBuff  = (void*)SYSINFO->d.Security.d.Misc.d.TcgMisc.d.shareVar.pHstTxRxBuf;
    #else
    void* pBuff  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    #endif
    MEM_CLR(pBuff, pNvmeAdminCmd->AL);

    switch (pNvmeAdminCmd->SECP)
    {
        case cSECURITY_INFO:

            if (( (pNvmeAdminCmd->DW9_0.NSID >= 1) && (pNvmeAdminCmd->DW9_0.NSID <= 0xFFFFFFFE) )
            ||  ( pNvmeAdminCmd->AL > TCG_HST_TCRX_BUF_LEN))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
            }
            if(pNvmeAdminCmd->SPSP0 == 0) Prepare_PID_00_List(pBuff);
            break;
        #if (_TCG_ != TCG_NONE && TCG_ENABLE)
        case cIEEE1667_PID:
            //TcgNvme_AdminJobIssue(tcgHostSubOp_CHKIEEESILO, DWORD_MASK, DWORD_MASK, DWORD_MASK, NULL);
            break;
        case cTCG_PID_01:
        case cTCG_PID_02:
        case cHAVUC_PID:
        case cCCFC_PID:
            pHostCmd->nextStep = SECURITY_CMD_TO_EXTRA;
            NvmeCmd_ProcessSecurity(pHostCmd, NULL, cExtraOpTcgReceive);
            break;
            #endif
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }

    if ((pNvmeAdminCmd->SECP != cTCG_PID_01) && (pNvmeAdminCmd->SECP != cTCG_PID_02)
     && (pNvmeAdminCmd->SECP != cIEEE1667_PID) && (pNvmeAdminCmd->SECP != cCCFC_PID)
     && (pNvmeAdminCmd->AL))
    {
        if (pHostCmd->ctx.error == cEcNoError)
        {
            pHostCmd->ctx.attr.b.xferDir = cXferD2h;
            pHostCmd->ctx.attr.all       |= ATTR_OVERLAPPED;

            HostProtocol_TransferAdminData(pHostCmd, pBuff, (uint32_t)pNvmeAdminCmd->AL, cNoAutoFreeBuffer, NULL);
        }
    }
}

#if (_TCG_ != TCG_NONE)
DRAM_CODE void NvmeSecSend2TcgBuf(HostAdminCmdCtx_t* pHcmdQ, uint32_t length, uint8_t* buf)
{
    Debug_Log(cLogTcg, cLogInfo,("[TCG] %s len|%x\n", __FUNCTION__, length));

    if (!length) return;
    length = ALIGN_CEIL(length, 4);

    pHcmdQ->ctx.attr.all        |= ATTR_OVERLAPPED;
    pHcmdQ->ctx.attr.b.xferDir   = cXferH2d;
    pHcmdQ->ctx.attr.b.xferEoC   = cXferEocManual;

    MEM_CLR(buf, TCG_HST_TCRX_BUF_LEN);

    if (pHcmdQ->ctx.error == cEcNoError)
    {
        HostProtocol_TransferAdminData(pHcmdQ, buf, (uint32_t)length, cNoAutoFreeBuffer, &NvmeCmd_SecuritySendCallback);
    }
}

DRAM_CODE void NvmeSecRecFromTcgBuf(HostAdminCmdCtx_t* pHcmdQ, uint32_t length, uint8_t* buf)
{
    Debug_Log(cLogTcg, cLogDebug,("[TCG] %s len|%x\n", __FUNCTION__,length));

    if (!length) return;
    length = ALIGN_CEIL(length, 4);

    pHcmdQ->ctx.attr.all        |= ATTR_OVERLAPPED;
    pHcmdQ->ctx.attr.b.xferDir   = cXferD2h;
    pHcmdQ->ctx.attr.b.xferEoC   = cXferEocAfterNotification;

    if (pHcmdQ->ctx.error == cEcNoError)
    {
        HostProtocol_TransferAdminData(pHcmdQ, buf, length, cNoAutoFreeBuffer, NULL);
    }
    else
    {
        NvmeCmd_AdminComplete(pHcmdQ, pHcmdQ->ctx.cmdId, &pHcmdQ->sdb, pHcmdQ->ctx.error);
    }
}

DRAM_CODE void TCGSend2Extra(uint32_t nsid, uint8_t secp, uint16_t spsp, uint32_t len, uint32_t opCode)
{
    IpcAdminCmdEntry_t  ipcAdminCmdEntry;
    void*               pEntry;

    MEM_CLR((void*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .tcg.opCode     = opCode,
        .tcg.protocolID = secp,
        .tcg.comID      = spsp,
        .tcg.nsid       = nsid,
        .tcg.length     = len,
        .pCallBackState = (IpcCallbackState_t)(NvmeCmd_ProcessSecurity),
    };

    if((pEntry = HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqAdminStatus], sizeof(IpcAdminCmdEntry_t))) != NULL)
    {
        MEM_COPY((uint8_t*)pEntry, (uint8_t*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
        HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqAdminStatus], sizeof(IpcAdminCmdEntry_t));
    }
}

//-----------------------------------------------------------------------------
/**
    Process Security command state machine
**/
//-----------------------------------------------------------------------------
tADMIN_CMD_STATUS NvmeCmd_ProcessSecurity(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry, uint32_t opCode)
{
    NvmeAdminSecurityReceiveCommand_t* pNvmeAdminCmd;
    IpcAdminCmdEntry_t  ipcAdminCmdEntry;
    void*               pEntry;

    if (pHostCmd->miFlag)
    {
        pNvmeAdminCmd = (NvmeAdminSecurityReceiveCommand_t *)&smMiAdmin64Byte[0];
    }
    else
    {
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSecurityReceiveCommand_t*, NvmeCmd_GetAdminCmdPointer());
    }

    switch(pHostCmd->nextStep)
    {
        case SECURITY_CMD_TO_EXTRA:
            Debug_Log(cLogTcg, cLogDebug,("[TCG] SECURITY_CMD_TO_EXTRA op|%2x\n", opCode));
            TCGSend2Extra(pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->SECP, ((uint16_t)(0x100 * (uint16_t)pNvmeAdminCmd->SPSP1) + (uint16_t)pNvmeAdminCmd->SPSP0), pNvmeAdminCmd->AL, opCode);
            if (opCode == cExtraOpTcgSend)
            {
                pHostCmd->nextStep = SECURITY_DONE;
            }
            else
            {
                pHostCmd->nextStep = SECURITY_TRANSFER_DATA;
            }
            pHostCmd->ctx.attr.all |= ATTR_OVERLAPPED;
            ADMIN_OVERLAP_REQ();
            break;

        case SECURITY_TRANSFER_DATA:
            pHostCmd->ctx.error = pIpcStsEntry->error;
            NvmeSecRecFromTcgBuf(pHostCmd, pNvmeAdminCmd->AL, (uint8_t*)SYSINFO->d.Security.d.Misc.d.TcgMisc.d.shareVar.pHstTxRxBuf);
            // if (!pNvmeAdminCmd->AL) NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
            Debug_Log(cLogTcg, cLogDebug,("[TCG] SECURITY_TRANSFER_DATA err|%x cmdId|%x\n", pIpcStsEntry->error, pHostCmd->ctx.cmdId));
            ADMIN_OVERLAP_DONE();

            return ADMIN_CMD_COMPLETE;
            break;

        case SECURITY_DONE:
            pHostCmd->ctx.error = pIpcStsEntry->error;
            Debug_Log(cLogTcg, cLogDebug,("[TCG] SECURITY_DONE err|%x cmdId|%x\n", pIpcStsEntry->error, pHostCmd->ctx.cmdId));
            NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
            ADMIN_OVERLAP_DONE();

            return ADMIN_CMD_COMPLETE;
            break;
        default:
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            break;
    }
    return ADMIN_CMD_POSTPONE;
}

DRAM_CODE void NvmeCmd_SecuritySendCallback(void* pHCmd)
{
    HostAdminCmdCtx_t* pHostCmd = (HostAdminCmdCtx_t*)pHCmd;
    pHostCmd->nextStep = SECURITY_CMD_TO_EXTRA;
    NvmeCmd_ProcessSecurity(pHostCmd, NULL, cExtraOpTcgSend);
}


#if 0//(_TCG_ != TCG_NONE)
DRAM_CODE Error_t NvmeCmd_AdminJobIssue(TcgHostMsgSubOpTbl_t subOpCode, uint32_t opCode, uint32_t nsId, uint32_t param0, const PVOID buf)
{
    IpcAdminCmdEntry_t      ipcAdminCmdEntry;
    IpcAdminStatusEntry_t   *pStatusEntry = NULL;
    void*                   pEntry;
    Error_t                 error = cEcNoError;
    bool                    cmplt = FALSE;

    Debug_Log(cLogTcg, cLogInfo,("[TCG] %s| op|%d subOp|%d\n",__FUNCTION__, opCode, subOpCode));

    ipcAdminCmdEntry.opCode        = cExtraOpProcAdminCmd;
    ipcAdminCmdEntry.tcg.subOpCode = subOpCode;
    ipcAdminCmdEntry.tcg.param[0]  = opCode;
    ipcAdminCmdEntry.tcg.param[1]  = nsId;
    ipcAdminCmdEntry.tcg.param[2]  = param0;
    ipcAdminCmdEntry.tcg.pBuffer   = buf;

    if((pEntry = HalIpcc_RequestProducerQueueEntry(gAdminIpccSqMgr[cAdEx_SqAdminStatus], sizeof(IpcAdminCmdEntry_t))) != NULL)
    {
        MEM_COPY((uint8_t*)pEntry, (uint8_t*)&ipcAdminCmdEntry, sizeof(IpcAdminCmdEntry_t));
        HalIpcc_UpdateProducerQueueWrPtr(gAdminIpccSqMgr[cAdEx_SqAdminStatus], sizeof(IpcAdminCmdEntry_t));
    }
    else
    {
        Debug_Log(cLogTcg, cLogInfo,("[TCG] No IPCC\n"));

        ASSERT(0);
    }

    // waiting for JPCM check admin command
    while (!cmplt)
    {
        if ((pStatusEntry = (IpcAdminStatusEntry_t*)HalIpcc_PopConsumerQueueEntry(gAdminIpccCqMgr[cEx2Ad_CqTcgStatus], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            Debug_Log(cLogTcg, cLogInfo,("[TCG] Rcv err|%x op|%x\n", pStatusEntry->error, pStatusEntry->opcode));

            error = pStatusEntry->error;
            cmplt = TRUE;

            HalIpcc_UpdateConsumerQueueRdPtr(gAdminIpccCqMgr[cEx2Ad_CqTcgStatus], sizeof(IpcAdminStatusEntry_t));
        }
        else
        {
            HalTimer_DelayUsec(1);
        }
    }

    return error;
}
#endif

DRAM_CODE Error_t NvmeCmd_TcgChkAdminCmd(const NvmeAdminCmd_t *pCmd)
{
    if (tcgSiShVar.mTcgStatus & TCG_ACTIVATED)
    {
        switch (pCmd->OPC)
        {
            case cFirmwareCommit:
            case cFirmwareImageDownload:
                if (tcgSiShVar.mWriteLockedStatus || tcgSiShVar.mReadLockedStatus || tcgSiShVar.mTcgStatus & MBR_SHADOW_MODE)
                {
                    Debug_Log(cLogTcg, cLogInfo,("[TCG] R/W Locked or in MBR mode!\n"));
                    
                    return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
                }
            case cFormatNvm:
                if ((tcgSiShVar.mWriteLockedStatus) || (tcgSiShVar.isLockingSPOwned) || (tcgSiShVar.mTcgStatus & MBR_SHADOW_MODE))
                {
                    Debug_Log(cLogTcg, cLogInfo,("[TCG] WriteLocked!\n"));

                    return Nvme_MakeCommandSpecificErrorCode(cInvalidFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
                }
            case cSanitize:
                if (tcgSiShVar.isLockingSPOwned)
                {
                    Debug_Log(cLogTcg, cLogInfo,("[TCG] LockingSP is owned!\n"));

                    return Nvme_MakeGenericCommandErrorCode(cSanitizeFailed, NO_MORE_STATUS_INFO, DO_NOT_RETRY);;
                }
            case cVendorUniqueCmd:
                // if (TcgNvme_isShipmentMode())
                //     return cEcInvalidCommand;
            default:
                break;
        }
    }

    return cEcNoError;
}

#endif