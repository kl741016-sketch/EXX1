//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "HostProtocol.h"
#include "HalNvmeDatm.h"
#include "Debug.h"
#include "NvmeCmds.h"
#include "NvmeIoCommands.h"
#include "DeviceDataFormat.h"
#include "MrvlGen.h"
#include "SharedVarsSoc.h"
#include "HostIpc.h"
#include "ProtocolProcessorIpc.h"
#include "MemIo.h"
#include "HalNvmeCsrm.h"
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
uint32_t  gIssueCore = 0;
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NvmeHostTeleIOLog_t gNvmeTeleIOlog;
//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
extern uint8_t GetLbafId(uint32_t nsid);
//-----------------------------------------------------------------------------
//  Public function(s)
//-----------------------------------------------------------------------------

/**
 * Read command - I/O 02h
 *
 * @param[in]  pHostCmd   Host command queue pointer
 */
ATTR_ALWAYS_INLINE void NvmeCmd_Read(HostCmd_t* pHostCmd)
{
    pHostCmd->xferEntry.opCode = cMcRead;
    Host_IpcSendReadAllocCacheMsg(pHostCmd);
}

ATTR_ALWAYS_INLINE void Host_IpcSendReadAllocCacheMsg(HostCmd_t* pHcmdQ)
{
    IPCCHp2Da_t *pEntry  = NULL;
    uint32_t  reqDataNum = (pHcmdQ->xferEntry.hostCmdId & 1);
    uint32_t  pool       = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;
    uint32_t  qid        = cHpDa0_SqIoCmd + reqDataNum;

    pHcmdQ->busy = cMsgAllocated;
    pHcmdQ->xferEntry.ioRd.sqId = NVME_GET_FUNCTION_INDEX(pHcmdQ->cmdId); // HalNvme_CsrmGetCurrentCommandFqid(pHp2DaMsg.xferEntry.hostCmdId);
    pHcmdQ->xferEntry.direction = cXferD2h;

#if (TCG_ENABLE)
    if (pHcmdQ->tcgMbrRead)
    {
        pHcmdQ->xferEntry.opCode = cMcTcgReadLaa;
        pHcmdQ->xferEntry.nsId   = FTL_TCG_NSID;

        if (pHcmdQ->tcgZeroRead)
            pHcmdQ->xferEntry.nsId = FTL_TCG_ZERO_NSID;

        pHcmdQ->tcgMbrRead = 0;
    }
#endif

#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
    if (gHostCmdInfo.mcodCnt)
    {
        if (gHostCmdInfo.cmdCnt[HCMD_POOL_WAIT_MCOD_INSERT])
        {
            HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_INSERT, pHcmdQ);
            HCMD_SET_STATE(pHcmdQ, cHcmdStatePoolMcod);
        }
        else
        {
            if (MCOD_INSERT(pHcmdQ->xferEntry, cMcodQueueId0, gHostCmdInfo.mcodInsertCnt, gHostCmdInfo.mcodCnt) == cEcNoError)
            {
                HCMD_SET_STATE(pHcmdQ, cHcmdStatePushToMcod);
            }
            else
            {
                HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_INSERT, pHcmdQ);
                HCMD_SET_STATE(pHcmdQ, cHcmdStatePoolMcod);
            }
        }
    }
    else
#endif
    {
        if ((pEntry = (IPCCHp2Da_t *)HALIPCC_REQ_PQ_ENTRY(gPpIpccSqMgr[qid], sizeof(IPCCHp2Da_t))) != NULL)
        {
            if (gHostCmdInfo.cmdCnt[pool])
            {
                HostCmd_PushTail(pool, pHcmdQ);
                pHcmdQ = HostCmd_PopHead(pool);
            }
            pEntry->xferEntry = pHcmdQ->xferEntry;
            pHcmdQ->busy = cMsgReleased;

            #if 0 //(CO_SUPPORT_VERIFY)
            if(pHcmdQ->xferEntry.opCode == cMcVerify)
            {
                // Debug_Log(cLogHost, cLogAllLevels, ("[Verify] LaaS|%X] totalNlb|%d\n", pHp2DaMsg.xferEntry.laa, pHp2DaMsg.xferEntry.totalNlb));
            }
            #endif

            HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[qid], sizeof(IPCCHp2Da_t));

            #if (HOST_LOG_DUMP)
            Debug_Log(cLogHost, cLogAllLevels, ("[Host] Alloc Cache [MsgInfo op|%d totalNlb|%d Laa|%X]\n", pHp2DaMsg.xferEntry.opCode, pHp2DaMsg.xferEntry.totalNlb, pHp2DaMsg.xferEntry.laa));
            #endif
        }
        else
        {
            gHostProMgr.hostProcReqCnt[cData0Command + reqDataNum]++;
            HostCmd_PushTail(pool, pHcmdQ);
        }
    }
        
    #if CO_SUPPORT_LOGPAGE_SMART
    gNvmeRWlog.hostReadCommands++;
    gNvmeRWlog.dataUnitsRead[pHcmdQ->xferEntry.dataFormat] += pHcmdQ->xferEntry.ioRd.lbaNb;
    #endif
}

//-----------------------------------------------------------------------------
//  Private function(s)
//-----------------------------------------------------------------------------
