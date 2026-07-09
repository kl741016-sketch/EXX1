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
//! @file  NvmeWrite.c
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HostProtocol.h"
#include "NvmeCmds.h"
#include "HalNvmeDatm.h"
#include "Debug.h"
#include "HalTimer.h"
#include "DeviceDataFormat.h"
#include "MrvlGen.h"

#include "HalIpcc.h"
#include "HostIpc.h"
#include "Host.h"
#include "Mcod.h"
#include "HostCmd.h"
#include "HostMain.h"
#include "NvmeDirective.h"
#include "UncTable.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
static inline void NvmeCmd_WriteAllocateCache(HostCmd_t* pHcmdQ);

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern NvmeIoCmdMgr_t sNvmeIoMgr;
extern uint8_t GetLbafId(uint32_t nsid);
/// @brief NVMe I/O Command structure - Write
typedef struct
{
    uint32_t OPC:8;         ///< Opcode DW0[7:0]
    uint32_t FUSE:2;        ///< Fused Operation (00=normal, 01=fused 1st command, 10=fused last command, 11=reserved) DW0[9:8]
    uint32_t reserved0:4;   ///< Reserved DW0[13:10]
    uint32_t PSDT:2;        ///< PRP or SGL for Data Transfer(PSDT) DW0[15:14]
    uint32_t CID:16;        ///< Command Identifier DW0[31:16]

    uint32_t NSID;          ///< Namespace Identifier (DW1)
    uint32_t reserved2[2];  ///< Reserved DW3..2
    uint64_t MPTR_MSGLP;    ///< Metadata Pointer (DW5..4)
    uint64_t PRP1_SGL1;     ///< PRP Entry 1 (DW7..6)
    uint64_t PRP2_SGL1;     ///< PRP Entry 2 (DW9..8)

    uint64_t SLBA;          ///< Starting LBA (DW11..10)

    uint32_t NLB:16;        ///< Number of Logical Blocks (DW12 bits[15:00])
    uint32_t reserved12:10; ///< Reserved (DW12 bits[25:16])
    uint32_t PRINFO:4;      ///< Protection Information Field (DW12 bits[29:26])
    uint32_t FUA:1;         ///< Force Unit Access (DW12 bits[30])
    uint32_t LR:1;          ///< Limited Retry (DW12 bits[31])

                                   /// Dataset Management (DSM): attributes for the dataset the LBA(s) being read are associated with
    uint32_t accessFrequency:4;    ///< DSM Access Frequency  (DW13 bits[03:00])
    uint32_t accessLatency:2;      ///< DSM Access Latency    (DW13 bits[05:04])
    uint32_t sequentialRequest:1;  ///< indicates this command is part of sequential write (DW13 bits[06])
    uint32_t incompressible:1;     ///< indicates data is not compressible (DW13 bits[07])
    uint32_t reserved13:24;        ///< Reserved (DW13 bits[31:08])

    uint32_t EILBRT;         ///< (Expected) Initial Logical Block Reference Tag (DW14)

    uint32_t ELBAT:16;       ///< (Expected) Logical Block Application Tag (DW15 bits[15:0])
    uint32_t ELBATM:16;      ///< (Expected) Logical Block Application Tag Mask (DW15 bits[31:16])

} NvmeIoWriteCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoWriteCommand_t)==64, "NVMe write command size shall be 64");

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NvmeHostTeleIOLog_t gNvmeTeleIOlog;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function(s)
//-----------------------------------------------------------------------------

/**
 * Write command - I/O 01h
 *
 * @param[in]  pHostCmd   Host command queue pointer
*/
void NvmeCmd_Write(HostCmd_t* pHostCmd)
{
    IpcIoCmdEntry_t* ioEntry = GetHcmdXferEntryPtr(pHostCmd);
    // uint32_t nsId = ioEntry->nsId;

    pHostCmd->attr.b.xferEoC = NvmeCmd_GetWriteCacheInfo(NVME_GET_FUNCTION_INDEX(pHostCmd->cmdId)) ? cXferEocImmediate : cXferEocManual;

    // ioEntry->opCode    = cBufferOpWrite;
    ioEntry->opCode = (ioEntry->rand4k) ? cBufferOpWrite4k : cBufferOpWrite;
    ioEntry->direction = cXferH2d;
    
    NvmeCmd_WriteAllocateCache(pHostCmd);
}

//-----------------------------------------------------------------------------
/**
    Prepare IPC Msg for Allocate Write Cache

    @param[in]  pHcmdQ     : Host command queue pointer

**/
//-----------------------------------------------------------------------------
static inline void NvmeCmd_WriteAllocateCache(HostCmd_t* pHcmdQ)
{
    // IpcIOMsg_t      IoMsg = {0};
    // Error_t         result;
    // Error_t         error;
#if (HOST_LOG_DUMP)
    MsgHostIO_t*    pHcmdMsg;
    uint32_t        cmdIdx = NVME_GET_HOST_COMMAND_INDEX(pHcmdQ->cmdId);
#endif

#if (HOST_LOG_DUMP)
    Debug_Log(cLogHost, cLogAllLevels, ("[Core] Alloc Cache [MsgInfo op|%d SSDIdx|%d Lba|%X NB|%d]\n", pHcmdMsg->hdr.b.opCode, pHcmdMsg->bufDesc.ssdIndex, pHcmdMsg->laa, pHcmdMsg->bufDesc.ssdCnt));
    Debug_Log(cLogHost, cLogAllLevels, ("[C0C0] send H2C Msg %d\n", cmdIdx));
#endif


    pHcmdQ->busy = cMsgAllocated;
    pHcmdQ->xferEntry.totalNlb = pHcmdQ->totalNlb;
    #if CO_SUPPORT_LOGPAGE_SMART
    gNvmeRWlog.hostWriteCommands++;
    gNvmeRWlog.dataUnitsWritten[pHcmdQ->xferEntry.dataFormat] += pHcmdQ->xferEntry.ioWt.lbaNb;
    #endif
    // For WorkLoadLog
    gNvmeTeleIOlog.nlbWrite+= pHcmdQ->xferEntry.nb;

#if (MCOD_WRITE_ENABLE == TRUE)
    // pHcmdQ->state = cHcmdStateAssigned;
    if (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT])
    {
        HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_INSERT, pHcmdQ);
        HCMD_SET_STATE(pHcmdQ, cHcmdStatePoolMcod);
        return;
    }

    // if(gMcodCmdInfo[cmdIdx] != DWORD_MASK) ASSERT(0);
    // if(gMcodCmdMap[cmdIdx] == WORD_MASK)
    // {
        if (MCOD_INSERT(pHcmdQ->xferEntry, cMcodQueueId0, gHostCmdInfo.mcodInsertCnt, gHostCmdInfo.mcodCnt) == cEcNoError)
        {
            // gHostCmdInfo.mcodCnt++;
            // gHostCmdInfo.mcodInsertCnt++;
            HCMD_SET_STATE(pHcmdQ, cHcmdStatePushToMcod);
            return;
        }
    // }
    HCMD_SET_STATE(pHcmdQ, cHcmdStatePoolMcod);
    HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_INSERT, pHcmdQ);

#else


    if (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_IPCC_IO_TO_BUFF])
    {
        HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHcmdQ);
        return;
    }

    IoMsg.xferEntry          = pHcmdQ->xferEntry;
    IoMsg.xferEntry.totalNlb = pHcmdQ->totalNlb;
    // Debug_Log(cLogHost, cLogAllLevels, ("[Host] Nlb|%d RID|%3d Laa|%8X NSID|%2d\n", IoMsg.xferEntry.totalNlb, IoMsg.xferEntry.hostCmdId, IoMsg.xferEntry.laa, IoMsg.xferEntry.nsId));

    result = HostProtocol_SendIpccMsg(cHpBuffer_SqIoCmd, &IoMsg, sizeof(IpcIOMsg_t));

    switch (result)
    {
        case cEcNoError:
            gHostProMgr.hostProcReqCnt[cBuffCommand]++;
            break;
        case cEcOutOfResources:
            D_PRINTF("No IPCC\n");
            HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHcmdQ);
            break;
        case cEcBufferEmpty:
            D_PRINTF("Nullptr for IPCC\n");
            ASSERT(0);
            break;
        default:
            ASSERT(0);
            break;
    }
    #endif

}
