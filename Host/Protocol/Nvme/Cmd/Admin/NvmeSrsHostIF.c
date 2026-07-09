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

#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeGetLogPage.h"
#include "NvmeStatusCodes.h"
#include <string.h>
#include <stddef.h>

#include "AdminProcessorIpc.h"
#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "SharedVarsSoc.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeSrsHostIF.h"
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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
static Error_t GetLogPageLUT(LogPageLutEntry_t* pLogPage, HostAdminCmdCtx_t* pCdb,NvmeAdminGetLogPageSRSHostIF_t* pNvmeAdminCmd, uint64_t transferSize);
static Error_t GetLogPagePU(LogPagePU_t* pLogPage, HostAdminCmdCtx_t* pCdb,NvmeAdminGetLogPageSRSHostIF_t* pNvmeAdminCmd, uint64_t transferSize);
void NvmeCmd_LutDoneMsg(IpcAdminStatusEntry_t* pMsg);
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
/**
    GetLogPage SRS Vendor Cmd

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void GetLogPageSrsHostIF(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminGetLogPageSRSHostIF_t* pNvmeAdminCmd;
    uint64_t transferSize;
    uint64_t logPageOffset;
    uint8_t  Transfer = FALSE;
    uint32_t nsId;

    if (pHostCmd->miFlag)
    {
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminGetLogPageSRSHostIF_t *)&smMiAdmin64Byte[bufIndex];
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageSRSHostIF_t*, NvmeCmd_GetAdminCmdPointer());

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s LID=%2X \n", "SRS Log", pNvmeAdminCmd->LID));

    nsId = pNvmeAdminCmd->DW9_0.NSID;
    transferSize = (((uint64_t)pNvmeAdminCmd->NUMDU << 32) + (uint64_t)pNvmeAdminCmd->NUMDL + 1) * sizeof(uint32_t); // convert to 1 based byte size

    if (transferSize > gAdminCmdResMgr.cAdminXferBuffSize)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
    if (logPageOffset & 0x03)
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    void* pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pLogPage, transferSize);
    smAdminLogPageStartAddr = ((uint32_t)pLogPage) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;

    if (pHostCmd->ctx.error == cEcNoError)
    {
        switch (pNvmeAdminCmd->LID)
        {
            case cLidLUT:
                if (nsId == 0xFFFFFFFF)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else if (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach)
                {
                    pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                }
                else
                {
                    GetLogPageLUT((LogPageLutEntry_t*) pLogPage, pHostCmd, pNvmeAdminCmd, transferSize);
                }
                break;

            case cLidPuGeometry:
                GetLogPagePU((LogPagePU_t*) pLogPage, pHostCmd, pNvmeAdminCmd, transferSize);
                Transfer = TRUE;
                break;

            default:
                pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cInvalidLogPage, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }
    }

    if (pHostCmd->ctx.error == cEcNoError && Transfer)
    {
        NvmeCmd_TransferDwordAlignedWholeData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);    // TODO:Need to support 64bit transfer size.
    }
}

//-----------------------------------------------------------------------------
/**
    GetLogPage LUT

**/
//-----------------------------------------------------------------------------
static Error_t GetLogPageLUT(LogPageLutEntry_t* pLogPage, HostAdminCmdCtx_t* pCdb,NvmeAdminGetLogPageSRSHostIF_t* pNvmeAdminCmd, uint64_t transferSize)
{
    Debug_Log(cLogNvme, cLogAllLevels, ("NVMe GetLogPage LUT, NSID:%d XferSize:%d byte\n", pNvmeAdminCmd->DW9_0.NSID, transferSize));
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminLutEntry;
    MsgLUT_t pMsg;

    void* pLogPagebuff  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    smAdminLogPageStartAddr = ((uint32_t)pLogPagebuff) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR;

    gNvmeLutInform.xferSize = transferSize;
    gNvmeLutInform.Ctx_address = pCdb;

    {
        ADMIN_OVERLAP_REQ();
        pCdb->ctx.attr.b.overlapped |= TRUE;

        pMsg.NSID         = pNvmeAdminCmd->DW9_0.NSID - 1;
        pMsg.Offest_U     = pNvmeAdminCmd->LPOU;
        pMsg.Offest_L     = pNvmeAdminCmd->LPOL;
        pMsg.XferSize     = transferSize;
        pMsg.hdr.b.opCode = cLutOpLogPage;
        pMsg.debug        = 0;
        pMsg.hostCmdId = pCdb->intCmdId;
        pMsg.pCallBack = (IpcCallback_t)(&NvmeCmd_LutDoneMsg);
        MEM_COPY(&ipcAdminLutEntry, &pMsg, sizeof(MsgLUT_t));
        result = HostAdmin_SendIpcMessage(cAdLut_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminLutEntry);
        if(result != cEcNoError)
            Debug_Log(cLogHost, cLogAllLevels, ("Error result:%d\n", result));
    }
    return result;
}

void NvmeCmd_LutDoneMsg(IpcAdminStatusEntry_t* pMsg)
{

    uint32_t* DramAdress;
    uint64_t transferSize = gNvmeLutInform.xferSize;
    HostAdminCmdCtx_t* pHostCmd;
    MsgLut2Admin MsgLut;


    pHostCmd = (HostAdminCmdCtx_t*) gNvmeLutInform.Ctx_address;

    MEM_COPY(&MsgLut, pMsg, sizeof(MsgLut2Admin));
    void* pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;


    #if 0 //LutBufferTest
        LutEntry_t *testLut;
        testLut = (LutEntry_t*)pLogPage;
        for(int i = 0 ; i < MsgLut.cnt ;i++)
        {
            Debug_Log(cLogFtl ,cLogAllLevels,("[Admin][DoneMsg]LogPage idx |%d ru.pu|%d.%d status|%d value|0x%8X\n", i,
            testLut[i].RUID ,testLut[i].PUID , testLut[i].Status , testLut[i]));
        }
    #endif

    pHostCmd->ctx.attr.b.xferDir = cXferD2h;
    #if (SRS_NANDVUC_BLKMGRINFO == TRUE)
    if(pMsg->opcode == cLutOpNandBlockMgr)
    {
        HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
    }
    else
    #endif
    {
        HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cAutoFreeBuffer, NULL);
    }

    if (pHostCmd->ctx.error)
    {
        NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);
        return;
    }
    
    ADMIN_OVERLAP_DONE();
    Debug_Log(cLogNvme, cLogAllLevels, ("NVME LUT CMD Done\n"));
}

//-----------------------------------------------------------------------------
/**
    GetLogPage PU Geometry
**/
//-----------------------------------------------------------------------------
static Error_t GetLogPagePU(LogPagePU_t* pLogPage, HostAdminCmdCtx_t* pCdb,NvmeAdminGetLogPageSRSHostIF_t* pNvmeAdminCmd, uint64_t transferSize)
{
    Error_t result = cEcNoError;
    int i;
    uint16_t nPu;
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);

    nPu = pFwCfg->gNfInfo.numCh * pFwCfg->gNfInfo.numCe * pFwCfg->gNfInfo.numLun;

    Debug_Log(cLogNvme, cLogAllLevels, ("    NPU:0x%2x\n", nPu));

    pLogPage->NPU           = nPu;
    pLogPage->CCHANS        = 16;
    pLogPage->SPUSD         = 18;

    for(i = 0; i < nPu; i++)
    {
        pLogPage->PUSD[i].PUI           = i;
        pLogPage->PUSD[i].PUCS          = 1;
        pLogPage->PUSD[i].CIO           = 16;
        pLogPage->PUSD[i].CI            = (i%16);
    }

    return result;
}
