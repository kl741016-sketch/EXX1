/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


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
#include "MemIo.h"
MODULE_SECTION_IDS

#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"
#include "HostCmd.h"
#include "ProtocolProcessorIpc.h"
#include "HostProtocol.h"
#include "HostMain.h"
#include "UncTable.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe I/O Command structure - Write Uncorrectable
/*typedef struct
{
    IoCommandCommon_t DW9_0;    ///< DW9..0

    uint64_t SLBA;          ///< Starting LBA (DW11..10)

    uint32_t NLB:16;        ///< Number of Logical Blocks (DW12 bits[15:00)
    uint32_t reserved12:16; ///< Reserved (DW12 bits[31:16])

    uint32_t reserved13[3]; ///< DW15..13

} NvmeIoWriteUncorrectableCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoWriteUncorrectableCommand_t)==64, "NVMe command size shall be 64");
*/
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NvmeIoCmdMgr_t sNvmeIoMgr;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Write uncorrectable command - I/O 04h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_WriteUncorrectable(HostCmd_t* pHostCmd)
{
    //IpcIOMsg_t wuncMsg = {0};
    MsgTrim_t wuncMsg = {0};
    Error_t result = cEcNoError;

    uint32_t nsid0 = pHostCmd->xferEntry.nsId;
    uint16_t lbaf = sNvmeIoMgr.nsInfo.ns[nsid0].LBAF;
    void* pTrimBuffer      = NvmeCmd_GetTrimBufferPointer(pHostCmd->xferEntry.hostCmdId);
    FioTrimFmt_t*   pData;
    pData = (FioTrimFmt_t*)pTrimBuffer;

    uint8_t laaMask = _deviceDataFormatList[lbaf].cau_mask;
    uint8_t laaShift = _deviceDataFormatList[lbaf].cau_shift;

    //pHostCmd->attr.b.xferEoC  = cXferEocManual;           // manual EoC
    uint64_t SLBA = MAKE_U64(pHostCmd->miscInfo.dw[1], pHostCmd->miscInfo.dw[0]);
    pData->laaStart = ((SLBA + laaMask) >> laaShift) + sNvmeIoMgr.nsInfo.ns[nsid0].laa_start;
    pData->laaEnd = ((SLBA + pHostCmd->totalNlb) >> laaShift) + sNvmeIoMgr.nsInfo.ns[nsid0].laa_start;

    Debug_Log(cLogFtl, cLogInfo, ("[WUNC ] laaShift:%x SLBA:%x. laaMask:%x laa_start%x. \n",
        laaShift,
        SLBA,
        laaMask,
        sNvmeIoMgr.nsInfo.ns[nsid0].laa_start));

    Debug_Log(cLogFtl, cLogInfo, ("[WUNC ] totalNlb:%x  \n",pHostCmd->totalNlb));

    Debug_Log(cLogFtl, cLogInfo, ("[WUNC ] laaS:%x %x. laaE:%x %x. \n",
        U64_TO_U32_H(pData->laaStart),
        U64_TO_U32_L(pData->laaStart),
        U64_TO_U32_H(pData->laaEnd),
        U64_TO_U32_L(pData->laaEnd)));

    #if (UNC_TABLE_ENABLE)
    if(UNCT_CHECK_DO_INSERT(SLBA, 0, pHostCmd->totalNlb, sNvmeIoMgr.nsInfo.ns[nsid0].laa_start, nsid0, lbaf, UNCT_NDTP_WUNC) == UNCT_NO_ERROR);
    else
    {
        //TODO : WUNC error handle 1.no free entry case 2.align 4k case ....etc
    }
    #endif

    // To Buffer
    pHostCmd->busy             = cMsgAllocated;
    pHostCmd->xferEntry.opCode = cBufferOpWunc;
    void *pEntry;
    if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
    {
        IpcIOMsg_t IoMsg = {0};

        if (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF])
        {
            HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHostCmd);
            pHostCmd = HostCmd_PopHead(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF);
        }

        // D_PRINTF("[Host] Wunc|%d\n", pHostCmd->xferEntry.hostCmdId);
        IoMsg.xferEntry = pHostCmd->xferEntry;
        gHostProMgr.hostProcReqCnt[cBuffCommand]++; // TODO: Modify to cTrimCommand sync with writeUncorrectable command flow
        HCMD_SET_STATE(pHostCmd, cHcmdStateIpccToBuffer);
        MEM_COPY((uint8_t *)pEntry, (uint8_t *)&IoMsg, sizeof(IpcIOMsg_t));
        HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t));
    }
    else
    {
        HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHostCmd);
    }
}
