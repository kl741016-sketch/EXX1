/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file Engine PorcessorIpc.c
//! @brief Source file for Engine Core IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"
#include "BufferMsg.h"
#include "Fio.h"
#include "BufferProcessorIpc.h"
#include "Multichunk.h"
#include "BufferMsgProc.h"

#include "BufferMain.h"
#include "PlacementCtrl.h"
#include "P2L.h"
#include "Timer.h"
#include "IdlePowerDown.h"
#include "Ftl.h"

#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern NfInfo_t    gNfInfo;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const IpccQueueId_t BufferSqMapping[] =
{
    cIpccQ_Buffer2Lut_IoCmd,                    /// cBufferAd_SqAdCmd

    // GC
    cIpccQ_Buffer2Lut_GcReq,                    /// cBufferLut_SqGcReq
    cIpccQ_Buffer2Hp_IoCmd,                     /// cBufferHp_SqIoCmd
    cIpccQ_Buffer2B0_IoCmd,                     /// cBufferHp_SqIoCmd
    cIpccQ_Buffer2B1_IoCmd,                     /// cBufferDa0_SqIoCmd
    cIpccQ_Buffer2B2_IoCmd,                     /// cBufferDa1_SqIoCmd

    // Reset
    cIpccQ_Buffer2Hp_ReqCpl,
    cIpccQ_Buffer2Ad_Cpl,
    // Tracelog
    cIpccQ_Buffer2Ex_TraceLogCmd,               /// cBufferEx_SqTraceCmd
    // Plp Marker
    cIpccQ_Buffer2Hp_PlpMrk,                    /// cBufferHp_SqPlpMrk
};

const IpccQueueId_t BufferCqMapping[] =
{
    cIpccQ_Hp2Buffer_MonCmd,                    /// cAdBuffer_CqAdCmd
    cIpccQ_Hp2Buffer_IoCmd,                     /// cHgFtl_CqMonCmd
    cIpccQ_Lut2Buffer_IoCmd,

    // GC
    cIpccQ_Lut2Buffer_GcReq,                    ///  cLutBuffer_CqGcReq
    cIpccQ_Hp2Buffer_GcReq,                     ///  cLutBuffer_CqGcReq

    cIpccQ_Da02Buffer_IoCmd,
    cIpccQ_Da12Buffer_IoCmd,
    cIpccQ_Da02Buffer_OpenWl,
    cIpccQ_Da12Buffer_OpenWl,
    cIpccQ_Ad2Buffer_AdCmd,
    cIpccQ_B02Buffer_ReqCmd,                    /// cDa0Buffer_CqIoCmd
    cIpccQ_B12Buffer_ReqCmd,                    /// cDa1Buffer_CqIoCmd
    cIpccQ_B22Buffer_ReqCmd,                    /// cEgBuffer_CqIoCmd
    cIpccQ_Ex2Buffer_SyncCmd,                   /// cExBuffer_CqSyncCmd
};

const IpccQueueInfo_t BufferQueueConfig[] =
{
    // === SQ
    // I/O
    {.qId = cIpccQ_Buffer2Lut_IoCmd,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t),            .qSize = 1024},
    {.qId = cIpccQ_Buffer2Data0_IoCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t),            .qSize = 1024},
    {.qId = cIpccQ_Buffer2Data1_IoCmd,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t),            .qSize = 1024},

    // GC
    {.qId = cIpccQ_Buffer2Lut_GcReq,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(GcIpccMsg_t),             .qSize = 1024},
    {.qId = cIpccQ_Buffer2Hp_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =   32},
    {.qId = cIpccQ_Buffer2B0_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize = 1024},
    {.qId = cIpccQ_Buffer2B1_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize = 1024},
    {.qId = cIpccQ_Buffer2B2_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize = 1024},
    // Reset
    {.qId = cIpccQ_Buffer2Hp_ReqCpl,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReset2Hp_t),           .qSize =  128},
    // Sanitize
    {.qId = cIpccQ_Buffer2Ad_Cpl,          .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t),   .qSize =  128},
    // Tracelog
    {.qId = cIpccQ_Buffer2Ex_TraceLogCmd,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t),           .qSize =  32},
    // Plp Marker
    {.qId = cIpccQ_Buffer2Hp_PlpMrk,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t),         .qSize =  32},

#if (SUPPORT_READ_ONLY_MODE)
    // Enter read only mode
    {.qId = cIpccQ_Buffer2Ad_ReadOnly,     .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =  32},
#endif

    // Io Error
    {.qId = cIpccQ_Buffer2Hp_IoError,      .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint64_t),                .qSize =  256},

    // === CQ
    // Monitor
    {.qId = cIpccQ_Hp2Buffer_MonCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t),                .qSize = 128, .qIrqEnable = 1},
    // I/O
    {.qId = cIpccQ_Hp2Buffer_IoCmd,        .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcIOMsg_t),              .qSize = 1024},
    {.qId = cIpccQ_Lut2Buffer_IoCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =  128},
    // GC
    {.qId = cIpccQ_Lut2Buffer_GcReq,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},
    {.qId = cIpccQ_Hp2Buffer_GcReq,        .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(GcIpccMsg_t),             .qSize =  64 },

    {.qId = cIpccQ_Da02Buffer_IoCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},
    {.qId = cIpccQ_Da12Buffer_IoCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},

    {.qId = cIpccQ_Da02Buffer_OpenWl,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},
    {.qId = cIpccQ_Da12Buffer_OpenWl,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},

    {.qId = cIpccQ_Ad2Buffer_AdCmd,        .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminCmdEntry_t),      .qSize =  128},
    {.qId = cIpccQ_B02Buffer_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize = 1024},
    {.qId = cIpccQ_B12Buffer_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize = 1024},
    {.qId = cIpccQ_B22Buffer_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize = 1024},
    {.qId = cIpccQ_Ex2Buffer_SyncCmd,      .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCEx2Buffer_t),         .qSize =  128},
    // Misc
    {.qId = cIpccQ_Hp2Buffer_Misc,         .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t),              .qSize =  128},
};
COMPILE_ASSERT(sizeof(BufferQueueConfig) == (sizeof(IpccQueueInfo_t) * (cBufferNumberOfSqId + cBufferNumberOfCqId)), "BufferQueueConfig size ERROR");

HalFwQueueMgr64B_t* gBufferIpccSqMgr[cBufferNumberOfSqId];
HalFwQueueMgr64B_t* gBufferIpccCqMgr[cBufferNumberOfCqId];
IpccQueueMgr_t gLocalQueueMgr;

//-----------------------------------------------------------------------------
/**
    @brief Ftl core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferCore_IpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum   = cBufferNumberOfSqId + cBufferNumberOfCqId;

    gLocalQueueMgr.sqNum = cBufferNumberOfSqId;
    gLocalQueueMgr.cqNum = cBufferNumberOfCqId;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gBufferIpccSqMgr;
    gLocalQueueMgr.cqMgr = gBufferIpccCqMgr;

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &engineQueueConfig[qIdx]));
        SetupIpccQueue(&BufferQueueConfig[qIdx], &gLocalQueueMgr);
    }

    Ipc_SetQueueInitDoneBmp();
}
//-----------------------------------------------------------------------------
/**
    @brief Ftl Core Send IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID
    @param[in]  pMsg                    pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t BufferCore_SendReqMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[localQID], size);

        return cEcNoError;
    }
}
Error_t BufferCore_SendIpccSqMsg(uint32_t localQID, void* pData, uint32_t size)
{
    //TODO Hang up when out of resource, need to furthur design
    return BufferCore_SendReqMsg(localQID, pData, size);
}
ATTR_ALWAYS_INLINE void BufferCore_HandleSporLutIpc(void)
{
    void* pEntry = NULL;

    while ((pEntry = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[cLutBuffer_CqIoCmd], sizeof(uint32_t))) != NULL)
    {
        BufferMsg_t* pRelMsg;
        uint8_t opCode;

        pRelMsg = (BufferMsg_t *)pEntry;
        opCode = pRelMsg->hdr.b.opCode;

        #if (TCG_ENABLE)
        if (opCode == cBufferOpPushBlock || opCode == cBufferOpPushError || opCode == cBufferOpBlkDirectPush || opCode == cBufferOpBlkToFree || opCode == cBufferOpSanitizeToFree)
        #else
        if (opCode == cBufferOpPushBlock || opCode == cBufferOpPushError || opCode == cBufferOpBlkDirectPush || opCode == cBufferOpBlkToFree)
        #endif
        {
            if (gIdleFlag) gIdleFlag = FALSE;
            gBufferProcMsgFuncTable[opCode].fptr(pRelMsg);
        }
        else if (opCode == cBufferOpSanitize)
        {
            if (((IpcSanitize_t*)pEntry)->subopCode == cLutOpSanitizePattern)
            {
                gBufSanitizeMgr.patternDone = SANITIZE_FILLED;
            }
            else if (((IpcSanitize_t*)pEntry)->subopCode == cLutOpSanitizeDealloc)
            {
                gBufSanitizeMgr.deallocDone = SANITIZE_DEALLOC;
            }
        }
        else if (opCode == cBufferOpNsidCreate)
        {
            smNvmeCreateCPU[cCoreBuffer] = cCoreService;
            Debug_Log(cLogCommon, cLogInfo, ("[BUFF] NSID create Ignore at PLP\n"));
        }
        else
        {
            D_PRINTF("invalid OP|%d!\n",opCode);
            ASSERT(0);
        }
        HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cLutBuffer_CqIoCmd], sizeof(uint32_t));
    }

}
ATTR_ALWAYS_INLINE void BufferCore_HandleFEIpcMsg(void)
{
    void*     pEntry = NULL;
    uint32_t  count, cmdCnt = 0;
    uint32_t  idx;
    HalFwAvailBufAddr_t ipcBufferInfo = {0};
    uint32_t ipcByteCnt, loopCount, hostCmdCnt;

    BEGIN_BUFF_PERF_COUNTER();

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] >= 2)
    {
        for (idx = 0; idx < 2; idx++)
        {
            uint32_t queueID = cDa0Buffer_CqOpenWlCmd + idx;
            if ((pEntry = (uint32_t*)HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[queueID], sizeof(uint32_t))) != NULL)
            {
                if (gIdleFlag) gIdleFlag = FALSE;
                BufferMsg_t* pRelMsg;
                pRelMsg = (BufferMsg_t*)pEntry;

                if (pRelMsg->hdr.b.opCode == cBufferOpCloseWL)
                {
                    tBMSG_CMD_STATUS cmdStatus;
                    cmdStatus = gBufferProcMsgFuncTable[pRelMsg->hdr.b.opCode].fptr(pRelMsg);
                    if (cmdStatus != BMSG_CMD_FREE)
                    {
                        BufferMsg_t* pMsg = BufferMsg_PopHead(BMSG_POOL_FREE);
                        MEM_COPY((uint32_t*) pMsg, (uint32_t*) pEntry, sizeof(IpcCloseWL_t));
                        BMSG_PushPool(cmdStatus, pMsg);
                    }
                }
                else
                {
                    D_PRINTF("invalid OP|%d!\n",pRelMsg->hdr.b.opCode);
                    ASSERT(0);
                }

                HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[queueID], sizeof(uint32_t));
            }
        }
    }
    for (idx = 0; idx < 2; idx++)
    {
        uint32_t queueID = cDa0Buffer_CqIoCmd + idx;
        if ((pEntry = (uint32_t*)HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[queueID], sizeof(uint32_t))) != NULL)
        {
            if (gIdleFlag) gIdleFlag = FALSE;
            BufferMsg_t* pRelMsg;
            pRelMsg = (BufferMsg_t*)pEntry;

            if (pRelMsg->hdr.b.opCode == cBufferOpReleaseBlock ||
                pRelMsg->hdr.b.opCode == cBufferOpReleaseBuff ||
                pRelMsg->hdr.b.opCode == cBufferOpSetBadBlock)
            {
                gBufferProcMsgFuncTable[pRelMsg->hdr.b.opCode].fptr(pRelMsg);
            }
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            else if (pRelMsg->hdr.b.opCode == cBufferOpTrimMcod)
            {
                uint32_t mcodmode = (pRelMsg->hdr.all >> 8) & 0x3;
                uint32_t msgIdx = pRelMsg->hdr.all >> 10;
                MsgRW_t* pWriteMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(msgIdx);
                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA M.T|%3d Get from Data div.srv|%d.%d mcod|%d\n", msgIdx, pWriteMsg->xferEntry.ioWt.trimdiv, pWriteMsg->xferEntry.ioWt.trimsrv + 1, mcodmode));
                if ((++ pWriteMsg->xferEntry.ioWt.trimsrv == pWriteMsg->xferEntry.ioWt.trimdiv) && (pWriteMsg->xferEntry.ioWt.trimchk == TRUE))
                {
                    if (mcodmode == cMcodCmdTrimInsert)
                    {
                        pWriteMsg->xferEntry.opCode = cBufferOpTrimUnalign;
                        if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC])
                        {
                            MsgRW_t* pMsg = (MsgRW_t*)gBufferMsgInfo.head[BMSG_POOL_WAIT_PROC];
                            if ((pMsg->xferEntry.opCode == cBufferOpWrite) || (pMsg->xferEntry.opCode == cBufferOpWrite4k)
                             || (pMsg->xferEntry.opCode == cBufferOpCloseWL) || (pMsg->xferEntry.opCode == cBufferOpTrimMcod)
                             || (pMsg->xferEntry.opCode == cBufferOpTrimUnalign))
                            {
                                pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                                BufferMsg_PushHead(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pWriteMsg);
                                BufferMsg_PushHead(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pMsg);
                            }
                            else
                            {
                                BufferMsg_PushHead(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pWriteMsg);
                            }
                        }
                        else
                        {
                            BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pWriteMsg);
                        }
                    }
                    else
                    {
                        ASSERT(0);
                    }
                }
            }
            #endif
            else
            {
                D_PRINTF("invalid OP|%d!\n",pRelMsg->hdr.b.opCode);
                ASSERT(0);
            }

            HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[queueID], sizeof(uint32_t));
        }
    }

    //Proc New Cmd from Host
    // count = MIN(gBufferMsgInfo.msgCnt[BMSG_POOL_FREE], pServiceCnt);
    count = gBufferMsgInfo.msgCnt[BMSG_POOL_FREE];

    ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gBufferIpccCqMgr[cHpBuffer_CqIoCmd], &ipcBufferInfo, sizeof(IpcIOMsg_t), sizeof(IpcIOMsg_t) * count);
    if (ipcByteCnt)
    {
        IpcIOMsg_t *pIpcEntry  = (IpcIOMsg_t *)ipcBufferInfo.pBufAddr0;
        uint32_t ioWrCnt = hostCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcIOMsg_t));
        #if (SUPPORT_READ_ONLY_MODE)
        if (gReadOnlyMode)
        {
            if (smReadOnly == FALSE)
            {
                gReadOnlyMode = FALSE;
                Debug_Log(cLogCommon, cLogInfo, ("[BUFF] Disable Read only mode\n"));
            }
        }
        #endif

        // tBMSG_LIST msgList = BufferMsg_PopList(BMSG_POOL_FREE, hostCmdCnt);
        // MsgRW_t *pMsg = (MsgRW_t*)msgList.head;

        while (loopCount--)
        {
            MsgRW_t* pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_FREE);
            ASSERT(pMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW

            MEM_CLR(((BufferMsg_t *)pMsg)->localParam, (sizeof(BufferMsg_t) - offsetof(BufferMsg_t, localParam)));

            MEM_COPY((uint32_t *)pMsg, (uint32_t *)pIpcEntry, sizeof(IpcIOMsg_t));


            // modify condition improve write performance.
            gCmdID2MsgID[pMsg->xferEntry.hostCmdId] = GET_MSG_IDX_FROM_PTR(pMsg);

            if (pMsg->xferEntry.opCode <= cBufferOpWrite4k)
            {
                #if (MULTI_CHUNK_ENABLE == TRUE)
                pMsg->chunkInfo.all32     = 0;
                pMsg->error               = cEcNoError;

                if (pMsg->xferEntry.totalNlb > ONE_CHUNK_WRITE_UNIT)
                    MultiChunk_IssueCheck((MsgRW_t*)pMsg);
                #endif

                if (gBufSanitizeMgr.gDataErase == TRUE)
                {
                    gBufSanitizeMgr.gDataErase = FALSE;
                }
            }
            else if (pMsg->xferEntry.opCode == cBufferOpTrim)
            {
                ioWrCnt--;
                #if (MULTI_CHUNK_ENABLE == TRUE)
                    pMsg->chunkInfo.all32 = 0;
                #endif
                pMsg->error = cEcNoError;
            }
            else if (pMsg->xferEntry.opCode == cBufferOpReset)
            {
                // pop current msg and push head
                ioWrCnt--;
                SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_PROC);
                D_PRINTF("[C0C2] Reset Rece H.T.C|%x.%x.%x\n",
                         gBufferMsgInfo.head[BMSG_POOL_WAIT_PROC], 
                         gBufferMsgInfo.tail[BMSG_POOL_WAIT_PROC], 
                         gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC]);
                BufferMsg_PushTail(BMSG_POOL_RESET_HANDLE, (BufferMsg_t *)pMsg);
                HALLIPCC_NEXT_ENTRY(ipcBufferInfo, IpcIOMsg_t, pIpcEntry);
                continue;
            }
            else
            {
                ioWrCnt--;
            }

            SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_PROC);
            BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*) pMsg);
            // pMsg = (MsgRW_t*)pMsg->next;
            HALLIPCC_NEXT_ENTRY(ipcBufferInfo, IpcIOMsg_t, pIpcEntry);
        }
        gWCmdCnt += ioWrCnt;
        // BufferMsg_PushList(BMSG_POOL_WAIT_PROC, msgList);
        HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cHpBuffer_CqIoCmd], ipcByteCnt);
    }

    if ((pEntry = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[cLutBuffer_CqIoCmd], sizeof(uint32_t))) != NULL)
    {
        MsgRW_t* pMsg = NULL;
    #if (MULTI_CHUNK_ENABLE == TRUE)
        uint32_t msg = *(uint32_t*)pEntry;
        if ((msg & BYTE_MASK) == cBufferOpWrite)//OP = cBufferOpWrite, process next chunk
        {
            // ASSERT(gCmdID2MsgID[(msg >> 8)] != BMSG_INVALID_INDEX);
            // ASSERT(gCmdID2MsgID[(msg >> 8)] < NUMBER_OF_HW_IO_CMD);
            pMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(gCmdID2MsgID[(msg >> 8)]);
            ASSERT(pMsg->xferEntry.hostCmdId == (msg >> 8));
            ASSERT(pMsg != NULL);
            if (pMsg->wr.flushBmp)//flush not ready
            {
                pMsg->xferEntry.ioWt.updateDone = TRUE;
            }
            else
            {
                if(pMsg->xferEntry.ioWt.abortCMD)
                {
                     BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t*) pMsg);
                }
                else
                {
                    pMsg->wr.wdrCnt = 0;
                    pMsg->wr.srvdLaaCnt = 0;
                    pMsg->xferEntry.ioWt.updateDone = 0;
                    MultiChunk_IssueCheck(pMsg);
                    BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*) pMsg);
                }
            }
        }
        else
    #endif
        {
            BufferMsg_t* pRelMsg;
            uint8_t opCode;

            pRelMsg = (BufferMsg_t *)pEntry;
            opCode = pRelMsg->hdr.b.opCode;

            #if (TCG_ENABLE)
            if (opCode == cBufferOpPushBlock || opCode == cBufferOpPushError || opCode == cBufferOpBlkDirectPush || opCode == cBufferOpBlkToFree || opCode == cBufferOpSanitizeToFree)
            #else
            if (opCode == cBufferOpPushBlock || opCode == cBufferOpPushError || opCode == cBufferOpBlkDirectPush || opCode == cBufferOpBlkToFree)
            #endif
            {
                if (gIdleFlag) gIdleFlag = FALSE;
                gBufferProcMsgFuncTable[opCode].fptr(pRelMsg);
            }
            else if (opCode == cBufferOpSanitize)
            {
                if (((IpcSanitize_t*)pEntry)->subopCode == cLutOpSanitizePattern)
                {
                    gBufSanitizeMgr.patternDone = SANITIZE_FILLED;
                }
                else if (((IpcSanitize_t*)pEntry)->subopCode == cLutOpSanitizeDealloc)
                {
                    gBufSanitizeMgr.deallocDone = SANITIZE_DEALLOC;
                }
            }
            else if (opCode == cBufferOpNsidCreate)
            {
                TimerTick_t nsidtimer = HalTimer_ReadGlobalTimerTick();

                if (smNvmeCreateCPU[cCoreBuffer] == cCoreWaitStop) smNvmeCreateCPU[cCoreBuffer] = cCoreStop;

                while(smNvmeCreateCPU[cCoreBuffer] != cCoreService);

                MEM_COPY(&gNsidStartIdx[0], (uint32_t*)smDramC0FtlRootIdxAddr, sizeof(uint32_t) * FTL_NS_COUNT);
                Debug_Log(cLogCommon, cLogInfo, ("[BUFF] NSID Complete T|%d uSec\n", (uint32_t)HalTimer_GetElapsedTimeUsec(nsidtimer)));
            }
            else if (opCode == cBufferOpTrimMcod)
            {
                //search uatrim pool then start unalign trim flow!!
                uint32_t cmdid   = ((pRelMsg->hdr.all) >> 8) & 0x1FF;
                uint32_t poolcnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_UATRIM];
                uint32_t getmsg  = FALSE;
                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d poolcnt|%d check start...\n", cmdid, poolcnt));
                while (poolcnt)
                {
                    MsgRW_t * pTrimMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_UATRIM);
                    if (pTrimMsg->xferEntry.hostCmdId == cmdid)
                    {
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d get then start!!!\n", cmdid));
                        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pTrimMsg);
                        getmsg = TRUE;
                    }
                    else
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_UATRIM, (BufferMsg_t*)pTrimMsg);
                    }
                    poolcnt--;
                }
                if (getmsg == FALSE)
                {
                    ASSERT(0);
                }
            }
            else
            {
                D_PRINTF("invalid OP|%d!\n",opCode);
                ASSERT(0);
            }
        }
        HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cLutBuffer_CqIoCmd], sizeof(uint32_t));
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE])
    {
        if ((pEntry = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[cHpBuffer_Misc], sizeof(MsgMisc_t))) != NULL)
        {
            BufferMsg_t *pMsg = (BufferMsg_t *)BufferMsg_PopHead(BMSG_POOL_FREE);
            SET_MSG_STEP(pMsg, BMSG_STEP_POP);
            ASSERT(pMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW

            MEM_COPY((uint32_t *)pMsg, (uint32_t *)pEntry, sizeof(MsgMisc_t));
            HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cHpBuffer_Misc], sizeof(MsgMisc_t));
            // if (pMsg->hdr.b.opCode == cBufferOpReset)
            // {
            //     BufferMsg_PushHead(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pMsg);
            // }
            // else
            {
                BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pMsg);
            }
        }
        else if ((pEntry = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[cAdBuffer_CqIoCmd], sizeof(IpcAdminCmdEntry_t))) != NULL)
        {
            BufferMsg_t* pMsg = (BufferMsg_t*)BufferMsg_PopHead(BMSG_POOL_FREE);
            SET_MSG_STEP(pMsg, BMSG_STEP_POP);
            ASSERT(pMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW

            if (((IpcAdminCmdEntry_t*)pEntry)->opCode == cBufferOpFormat)
            {
                IPCCEx2Buffer_t temp = {0};
                temp.opCode = ((IpcAdminCmdEntry_t*)pEntry)->opCode;
                temp.nsId   = ((IpcAdminCmdEntry_t*)pEntry)->nscreate.nsid;
                temp.dw10   = ((IpcAdminCmdEntry_t*)pEntry)->nscreate.dw10;

                MEM_COPY((uint32_t*) pMsg, &temp, sizeof(IPCCEx2Buffer_t));
            }
            else
            {
                MEM_COPY((uint32_t*) pMsg, (uint32_t*) pEntry, sizeof(IpcAdminCmdEntry_t));
            }
            HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cAdBuffer_CqIoCmd], sizeof(IpcAdminCmdEntry_t));
            BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*) pMsg);
        }
        else if ((pEntry = HALIPCC_POP_CQ_ENTRY(gBufferIpccCqMgr[cExBuffer_CqSyncCmd], sizeof(IPCCEx2Buffer_t))) != NULL)
        {
            BufferMsg_t* pMsg = (BufferMsg_t*)BufferMsg_PopHead(BMSG_POOL_FREE);
            SET_MSG_STEP(pMsg, BMSG_STEP_POP);
            ASSERT(pMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW

            MEM_COPY((uint32_t*) pMsg, (uint32_t*) pEntry, sizeof(IPCCEx2Buffer_t));
            D_PRINTF("[BUF] IPCC nsId|%d opCode|%d\n", ((IPCCEx2Buffer_t*)pMsg)->nsId, ((IPCCEx2Buffer_t*)pMsg)->opCode);
            HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cExBuffer_CqSyncCmd], sizeof(IPCCEx2Buffer_t));
            BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*) pMsg);
        }
    }

    STAGE_BUFF_PERF_COUNTER(cBc_HandleFEIpcMsg);
}
//-----------------------------------------------------------------------------
/**
    @brief Ftl Core Receive IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID
    @param[in]  pMsg                    pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Error_t
**/
//-----------------------------------------------------------------------------

BufferMsg_t* BufferCore_ReceiveMsg(uint32_t localQID, uint32_t size)
{
    void*     pEntry = NULL;
    BufferMsg_t* pMsg;
    uint32_t* pBuffer;
    uint32_t* pIpccBuffer;

    pEntry = HalIpcc_PopConsumerQueueEntry(gBufferIpccCqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return NULL;
    }
    else
    {
        if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE])
        {
            uint32_t dWordIdx = 0;
            pMsg = BufferMsg_PopHead(BMSG_POOL_FREE);
            pBuffer = (uint32_t*) pMsg;
            pIpccBuffer = (uint32_t*) pEntry;
            while (dWordIdx < (size / 4))
            {
                Mrvl_MemCopy4U32((uint32_t*) &pBuffer[dWordIdx], (uint32_t*) &pIpccBuffer[dWordIdx]);
                dWordIdx += 4;
            }
            HalIpcc_UpdateConsumerQueueRdPtr(gBufferIpccCqMgr[localQID], size);
            return pMsg;
        }
        else
        {
            return NULL;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Ftl Core Dump IPCC Queue Info

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferCore_DumpAllQueue(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    D_PRINTF("\n[BUFF] Dump IPCC Info\n");

    D_PRINTF("==SQ\n");
    for (idx = 0; idx < cBufferNumberOfSqId; idx++)
    {
        ptrIfEnPtr = gBufferIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gBufferIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gBufferIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Unused|%X\n"
            , idx
            , BufferSqMapping[idx]
            , gBufferIpccSqMgr[idx]
            , gBufferIpccSqMgr[idx]->queueMgr.sq.queueSize
            , ptrIfEnPtr,gBufferIpccSqMgr[idx]->queueMgr.sq.fwWrPtr
            , HalIpcc_GetProducerQueueAvailableSize(gBufferIpccSqMgr[idx]));
    }

    D_PRINTF("==CQ\n");
    for (idx = 0; idx < cBufferNumberOfCqId; idx++)
    {
        ptrIfEnPtr = gBufferIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gBufferIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gBufferIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Used|%X\n"
            , idx
            , BufferCqMapping[idx]
            , gBufferIpccCqMgr[idx]
            , gBufferIpccCqMgr[idx]->queueMgr.cq.queueSize
            , gBufferIpccCqMgr[idx]->queueMgr.cq.fwRdPtr
            , ptrIfEnPtr
            , HalIpcc_GetConsumerQueueAvailableSize(gBufferIpccCqMgr[idx]));
    }
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
