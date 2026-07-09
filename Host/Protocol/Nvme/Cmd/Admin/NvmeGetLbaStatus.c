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

#include "Ipc.h"
//#include "CacheInc.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
//#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeAdminCommands.h"
#include "HostAdminVar.h"
#include "AdminProcessorIpc.h"
#include "NvmeGetLbaStatus.h"
#include "MemIo.h"
#include "NvmeGetLogPage.h"
#include "HalNvmeController.h"
#include "SharedVarsSoc.h"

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

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
   @brief GetLbaStatus Completion

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE void GetLbaStatusCompletion(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    HostAdminCmdCtx_t *pHostCmd = (HostAdminCmdCtx_t*)pIpcStsEntry->param1;
    NvmeAdminGetLbaStatus_t* pAdminCmdCdb = (NvmeAdminGetLbaStatus_t*)pHostCmd->adminCmd.ADW;

    uint32_t receivedSize;
    uint32_t offset;
    uint8_t* pBuffer;

    pBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;
    receivedSize = (*((U32 *)pBuffer) * 16) + 8;

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] GetLbaStatusCompletion receivedSize:%x\n", receivedSize));
    if ((receivedSize>>2) > (pAdminCmdCdb->maxNum+1))
    {
        receivedSize = (pAdminCmdCdb->maxNum + 1)<<2; // 0's based
    }

    if (pIpcStsEntry->param0)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        HostProtocol_TransferAdminData(pHostCmd, pBuffer, receivedSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.
    }
    if (pHostCmd->ctx.error)
    {
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    Get Lba Status command handler (86h)

    @param[in]  pHcmdQ   Host command queue pointer
**/
//-----------------------------------------------------------------------------
DRAM_CODE void NvmeCmd_GetLbaStatus(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminGetLbaStatus_t* pAdminCmdCdb = (NvmeAdminGetLbaStatus_t*)pHostCmd->adminCmd.ADW;
    uint32_t nsId = pAdminCmdCdb->DW9_0.NSID;

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s lba:%x %x, mndw:%x, atype:%2x, rl:%4x nsid:%x\n", "GetLbaStatus",
        HIGH32(pAdminCmdCdb->sLba), LOW32(pAdminCmdCdb->sLba), pAdminCmdCdb->maxNum , pAdminCmdCdb->actionType, pAdminCmdCdb->rangeLength, nsId));

    Error_t                result = cEcNoError;
    MsgGetLba_t            getLbaCmd;
    IpcAdminStatusEntry_t* pEntry;
    void*                  pBuffer;
    uint64_t               transferSize;
    uint64_t               nsze;

    if ((!nsId) || ((nsId > SUP_NUM_OF_NAMESPACES) && (nsId != 0xffffffff)))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }
    else if ((nsId == 0xffffffff) || (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach))  // need to check
    // else if (nsId == 0xffffffff)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pAdminCmdCdb->actionType != 0x11) && (pAdminCmdCdb->actionType != 0x10))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    nsze = HalNvme_ControllerGetNamespaceSize(nsId - 1);
    // ((slba+length > NSZE) && (length != 0)) || ((slba >= NSZE) && (LENGTH == 0))
    if ((((pAdminCmdCdb->sLba + pAdminCmdCdb->rangeLength) > nsze) && (pAdminCmdCdb->rangeLength != 0)) ||
         ((pAdminCmdCdb->sLba >= nsze) && (pAdminCmdCdb->rangeLength == 0)))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }


    transferSize  = ((uint64_t)pAdminCmdCdb->maxNum + 1) * sizeof(uint32_t); // convert to 1 based byte size

    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    MEM_CLR((void*)gAdminCmdResMgr.pAdminXferBuff, transferSize);
    pBuffer = (uint32_t*)((uint32_t)HalCpu_GetAxiAddr((uint32_t)gAdminCmdResMgr.pAdminXferBuff));

    if (result == cEcNoError)
    {
        MEM_CLR(&getLbaCmd, sizeof(MsgGetLba_t));
        #if (PLP_SERVICE_TEST)
        getLbaCmd.hdr.b.opCode = cLutOpGetLbaStatus;
        #else
        getLbaCmd.hdr.b.opCode = cMcGetLbaStatus;
        #endif
        getLbaCmd.pBuffer      = pBuffer;
        getLbaCmd.pCallBack    = GetLbaStatusCompletion;
        getLbaCmd.ctxEntry     = (void*)&pHostCmd->ctx.entry;

        getLbaCmd.sLbaL        = LOW32(pAdminCmdCdb->sLba);
        if(HIGH32(pAdminCmdCdb->sLba)!=0)
        {
            ASSERT(0);
        }
        // getLbaCmd.sLbaH        = HIGH32(pAdminCmdCdb->sLba);
        getLbaCmd.maxNum       = pAdminCmdCdb->maxNum;
        getLbaCmd.rangeLength  = pAdminCmdCdb->rangeLength;
        getLbaCmd.actionType   = 0x11; //pAdminCmdCdb->actionType;
        // ToDo: need to confirmed
        getLbaCmd.nsid         = nsId - 1; // in FW nsId = in host nsId - 1

        #if (PLP_SERVICE_TEST)
        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t*) &getLbaCmd.hdr);
        #else
        result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus, (IpcAdminCmdEntry_t*) &getLbaCmd.hdr);
        #endif
        pHostCmd->ctx.attr.b.overlapped = 1;
    }
}


//-----------------------------------------------------------------------------
/**
   @brief Lba Status Info Completion

   @param[in]   pIpcEntry    pointer to Ipc entry

   @return      N/A
 **/
//-----------------------------------------------------------------------------
DRAM_CODE void LbaStatusInfoCompletion(void* pIpcEntry)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;

    HostAdminCmdCtx_t *pHostCmd = (HostAdminCmdCtx_t*)pIpcStsEntry->param1;
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    uint64_t                      transferSize;

    uint32_t offset;
    uint8_t* pBuffer;

    if (pIpcStsEntry->isMiCmd)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t*)pHostCmd->adminCmd.ADW;

    transferSize = (((uint64_t)pNvmeAdminCmd->NUMDU << 16) + (uint64_t)pNvmeAdminCmd->NUMDL + 1) * sizeof(uint32_t); // convert to 1 based byte size


    pBuffer  = (U8*)gAdminCmdResMgr.pAdminXferBuff;

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] LbaStatusInfoCompletion transferSize:%x.%x\n", U64_TO_U32_H(transferSize), U64_TO_U32_L(transferSize)));

    if (pIpcStsEntry->param0)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidFirmwareImage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        HostProtocol_TransferAdminData(pHostCmd, pBuffer, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
    }
    if (pHostCmd->ctx.error)
    {
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
        return;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get log page - Lba Status Information

    @param[in]  pLogPage   log page buffer pointer

    @return Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetLogPageLbaStatusInfo(HostAdminCmdCtx_t* pHostCmd, LogPageLbaStatusInfo_t* pLogPage, uint64_t transferSize)
{
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    Error_t result = cEcNoError;
    MsgLbaStatusInfo_t LbaStatusInfo;
    IpcAdminStatusEntry_t* pEntry;
    void* pBuffer;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageCommand_t*, NvmeCmd_GetAdminCmdPointer());

    uint32_t nsId = pNvmeAdminCmd->DW9_0.NSID;

    Debug_Log(cLogNvme, cLogAllLevels,("[CMD ] %s NSID=%X LID=%2X NUMD=%X%X\n", "GetLogPage", pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->LID, pNvmeAdminCmd->NUMDU, pNvmeAdminCmd->NUMDL));

    // Check invalid NSID
    /*if ((!nsId) || ((nsId > 32) && (nsId != 0xffffffff)))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return pHostCmd->ctx.error;
    }
    else if ((nsId != 0xffffffff) && (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach))  // need to check
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return pHostCmd->ctx.error;
    }*/

    MEM_CLR((void*)gAdminCmdResMgr.pAdminXferBuff, transferSize);
    pBuffer = (uint32_t*)((uint32_t)HalCpu_GetAxiAddr((uint32_t)gAdminCmdResMgr.pAdminXferBuff));

    if (result == cEcNoError)
    {
        MEM_CLR(&LbaStatusInfo, sizeof(MsgLbaStatusInfo_t));
        #if (PLP_SERVICE_TEST)
        LbaStatusInfo.hdr.b.opCode = cLutOpGetLogLbaStatus;
        LbaStatusInfo.LID          = pNvmeAdminCmd->LID;
        LbaStatusInfo.LSP          = pNvmeAdminCmd->LSP;
        LbaStatusInfo.RAE          = pNvmeAdminCmd->RAE;
        LbaStatusInfo.NUMDL        = pNvmeAdminCmd->NUMDL;
        LbaStatusInfo.NUMDU        = pNvmeAdminCmd->NUMDU;
        #else
        LbaStatusInfo.hdr.b.opCode = cMcLbaStatusInfo;
        #endif
        LbaStatusInfo.pBuffer      = pBuffer;
        LbaStatusInfo.isMiCmd      = pHostCmd->miFlag;
        LbaStatusInfo.pCallBack    = LbaStatusInfoCompletion;
        LbaStatusInfo.ctxEntry     = (void*)&pHostCmd->ctx.entry;
        LbaStatusInfo.nsid         = pNvmeAdminCmd->DW9_0.NSID;

        #if (PLP_SERVICE_TEST)
        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t*) &LbaStatusInfo.hdr);
        #else
        result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus, (IpcAdminCmdEntry_t*) &LbaStatusInfo.hdr);
        #endif
        pHostCmd->ctx.attr.b.overlapped = 1;
    }
    return result;
}
