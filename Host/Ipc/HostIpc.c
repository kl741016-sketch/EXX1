//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "HalIpcc.h"
#include "SharedVarsSoc.h"
#include "HalTimer.h"

#include "Host.h"
#include "HostProtocol.h"
#include "ProtocolProcessorIpc.h"
#include "HostCmd.h"
#include "HalNvmeHwll.h"
#include "NvmeFwia.h"
#include "MemIo.h"
#include "HostMain.h"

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
uint8_t gNumAuPerChunk     = 0x20;   // 0x20 (unit: 4KB) => 128 KB, FW should make sure each chunk is equal or smaller than 64 AU (256 KB)

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

void Host_IpcSendCoreAlocFlushCacheMsg(HostCmd_t* pHcmdQ)
{
    IpcIOMsg_t      IoMsg = {0};
    Error_t         result;
    Error_t         error;
#if (HOST_LOG_DUMP)
    MsgHostIO_t*    pHcmdMsg;
    uint32_t        cmdIdx = NVME_GET_HOST_COMMAND_INDEX(pHcmdQ->cmdId);
#endif


#if (HOST_LOG_DUMP)
    //Debug_Log(cLogHost, cLogAllLevels, ("[Core] Alloc Cache [MsgInfo op|%d SSDIdx|%d Lba|%X NB|%d]\n", pHcmdMsg->hdr.b.opCode, pHcmdMsg->bufDesc.ssdIndex, pHcmdMsg->laa, pHcmdMsg->bufDesc.ssdCnt));
    Debug_Log(cLogHost, cLogAllLevels, ("[C0C0] send H2C Msg %d\n", cmdIdx));
#endif

    pHcmdQ->busy = cMsgAllocated;
    //pHcmdQ->xferEntry.totalNlb = pHcmdQ->totalNlb;


    if (HostCmd_FastPeek(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF))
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
}

uint32_t Host_IpcSendDataResetMsg(HostResetMode_t resetMode, HostMisc_t* pMiscCMD)
{
    MsgReset2Da_t     Rst2DaMsg = {0};
    Error_t  result = cEcNoError;
    uint32_t qID    = cHpDa0_SqIoCmd + pMiscCMD->state - cHcReset2Data0;
    Rst2DaMsg.hdr.b.opCode = cMcHostReset;
    Rst2DaMsg.pHcmdMsg     = (uint32_t)pMiscCMD;
    Rst2DaMsg.fid          = pMiscCMD->fid;
    Rst2DaMsg.qid          = pMiscCMD->qid;
    result = HostProtocol_SendIpccMsg(qID, &Rst2DaMsg, sizeof(MsgReset2Da_t));
    return result;
}

uint32_t Host_IpcSendBufferResetMsg(HostResetMode_t resetMode, HostMisc_t* pMiscCMD)
{
    MsgReset2Buffer_t     Rst2BuffMsg = {0};
    Error_t result = cEcNoError;

    Rst2BuffMsg.hdr.b.opCode = cBufferOpReset;
    Rst2BuffMsg.pHcmdMsg     = (uint32_t)pMiscCMD;
    Rst2BuffMsg.fid          = pMiscCMD->fid;
    Rst2BuffMsg.qid          = pMiscCMD->qid;
    result = HostProtocol_SendIpccMsg(cHpBuffer_SqIoCmd, &Rst2BuffMsg, sizeof(MsgReset2Buffer_t));

    // result = HostProtocol_SendMiscEventMsg(CPU_FUNC_BUFF_MAIN, (void *)&Rst2BuffMsg, sizeof(MsgReset2Buffer_t));

    return result;
}

Error_t Host_IpcWaitDone(uint32_t timeout, HalFwQueueMgr64B_t* pQueueMgr)
{
    Error_t     error   = cEcNoError;
    uint32_t    timeUs  = 0;

    while (HalIpcc_PopConsumerQueueEntry(pQueueMgr, sizeof(MsgReset2Hp_t)) == NULL)
    {
        if (timeUs > timeout)
        {
            error = cEcTimeOut;
            break;
        }

        timeUs ++;
        HalTimer_DelayUsec(1);
    }

    if(error == cEcNoError)
    {
         HalIpcc_UpdateConsumerQueueRdPtr(pQueueMgr, sizeof(MsgReset2Hp_t));
    }

    return error;
}
