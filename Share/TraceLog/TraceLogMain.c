/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogMain.c
//! @brief TraceLogMain module feature code
//!
//=============================================================================

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Fio.h"
#include "ExtraProcessorIpc.h"
#include "TraceLog.h"
#include "TraceLogRecord.h"
#include "SysInfo.h"
#include "TraceLogBlock.h"
#include "DebugDump.h"

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#ifdef D_PRINTF
#undef D_PRINTF
#define D_PRINTF(F, args...)
#endif
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
uint32_t gCmdQRRPtr;
uint32_t gKeepQid;
uint8_t  gTraceLogMedia[40] = {0};
/***********************************************************************************
 *                                                                                  *
 * Private Function Declarations                                                    *
 *                                                                                  *
 ***********************************************************************************/
static ATTR_ALWAYS_INLINE void PopRspMsg(TraceLogRet_t ret, uint32_t qid);
static ATTR_ALWAYS_INLINE void PopReqMsg(TraceLogRet_t ret, uint32_t qid);

/***********************************************************************************
 *                                                                                  *
 * Public Function Definitions                                                      *
 *                                                                                  *
 ***********************************************************************************/
DRAM_CODE
void TraceLogMain_RspFlushShutHandler(const uint32_t qid, const MsgReqCq_t* cqMsg, const uint32_t state)
{
    TraceLogRet_t ret;
    MsgTraceLog_t *pMsg = NULL;
    uint32_t    cpuId;

    ASSERT(cqMsg->reqHdr.op == cReqMediaWriteSlc);

    cpuId = cqMsg->reqHdr.cpuId;

    D_PRINTF("[TR]RspF cpuId 0x%x state 0x%x \n",cpuId,state);
    switch (state)
    {
        case TRACELOG_ST_FLUSHING:
        {
            ret = TraceLog_DoFlush(cqMsg);
            break;
        }
        case TRACELOG_ST_SHUTTING:
        {
            ret = TraceLog_DoShutDown(cqMsg);
            break;
        }
        case TRACELOG_ST_RESTORING:
        {
            ret = TraceLog_DoActive(cqMsg);
            break;
        }
        default:
        {
            ASSERT(0);
            break;
        }
    }

    D_PRINTF("[TR]Action.(req, rsp) = (0x%x 0x%x)\n",ret.reqMsgAct, ret.rspMsgAct);
    PopRspMsg(ret, qid);

    // pop req msg
    pMsg = (MsgTraceLog_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[gKeepQid], sizeof(MsgTraceLog_t));

    ASSERT(pMsg != NULL);

    PopReqMsg(ret, gKeepQid);

    D_PRINTF("[TR]Program cpuId 0x%x slot 0x%x\n",pMsg->wr.cpuId, pMsg->wr.slot);
}

DRAM_CODE
void TraceLogMain_RspEraseHandler(const uint32_t qid, const MsgReqCq_t* cqMsg)
{
    uint32_t    cpuId;
    TraceLogRet_t ret;

    ASSERT(cqMsg->reqHdr.op == cReqMediaEraseSlc);

    cpuId = cqMsg->reqHdr.cpuId;

//    D_PRINTF("[TR]Erase cpuId 0x%x opcode 0x%x error 0x%x \n",cpuId,(cqMsg->reqHdr.op),cqMsg->error);
    ret = TraceLog_ExitErase(cqMsg);
    PopRspMsg(ret, qid);
}

DRAM_CODE
void TraceLogMain_RspProgramHandler(const uint32_t qid, const MsgReqCq_t* cqMsg)
{
    TraceLogRet_t ret;
    MsgTraceLog_t *pMsg = NULL;
    uint32_t    cpuId;

    ASSERT(cqMsg->reqHdr.op == cReqMediaWriteSlc);

    cpuId = cqMsg->reqHdr.cpuId;

    ret = TraceLog_DoProgramWindow(cqMsg);

    D_PRINTF("[TR]Action.(req, rsp) = (0x%x 0x%x)\n",ret.reqMsgAct, ret.rspMsgAct);
    PopRspMsg(ret, qid);

    // pop req msg
    pMsg = (MsgTraceLog_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[gKeepQid], sizeof(MsgTraceLog_t));

    ASSERT(pMsg != NULL);

    PopReqMsg(ret, gKeepQid);
    D_PRINTF("[TR]Program cpuId 0x%x slot 0x%x\n",pMsg->wr.cpuId, pMsg->wr.slot);
}

DRAM_CODE
void TraceLogMain_RspReadHandler(const uint32_t qid, const MsgReqCq_t* cqMsg)
{
    TraceLogRet_t ret;
    MsgTraceLog_t *pMsg = NULL;
    uint32_t    cpuId;

    ASSERT(cqMsg->reqHdr.op == cReqMediaReadSlc);

    cpuId = cqMsg->reqHdr.cpuId;

//    D_PRINTF("[TR]Read cpuId 0x%x opcode 0x%x error 0x%x\n",cpuId,(cqMsg->reqHdr.op),cqMsg->error);
    ret = TraceLog_DoRead(cqMsg);

    D_PRINTF("[TR]Action.(req, rsp) = (0x%x 0x%x)\n",ret.reqMsgAct, ret.rspMsgAct);

    PopRspMsg(ret, qid);

    // pop req msg
    pMsg = (MsgTraceLog_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[gKeepQid], sizeof(MsgTraceLog_t));

    ASSERT(pMsg != NULL);
    D_PRINTF("[TR]RspR cpuId 0x%x \n",cpuId);
    PopReqMsg(ret, gKeepQid);

}

DRAM_CODE
void TraceLogMain_CmdHandler(const uint32_t qid, const MsgTraceLog_t* pMsg)
{
    TraceLogRet_t ret;
    uint32_t    cpuId;          /** cpu Id (0..9) */
    uint32_t    slot;           /** slot Id (0/1) */

    switch (pMsg->hdr.b.opCode)
    {
        case cTraceLogProgarmWindow:
        {
            ASSERT((qid >= cHpEx_CqTraceLogCmd) && (qid <= cExEx_CqTraceLogCmd));
            cpuId = pMsg->wr.cpuId;
            slot = pMsg->wr.slot;
//            D_PRINTF("[TR]TraceLogHandler cTraceLogProgarmWindow cpuId %d slot %d \n",cpuId,slot);
            ret = TraceLog_EntryProgramWindow(pMsg);
            break;
        }
        case cTraceLogRead:
        {
            ASSERT(qid == cAdEx_CqTraceLogRead);
//            D_PRINTF("[TR]TraceLogHandler cTraceLogRead \n");
            ret = TraceLog_EntryRead(pMsg);
            break;
        }
        case cTraceLogFlush:
        {
            ASSERT(qid == cAdEx_CqTraceLogFlushShutdown);
//            D_PRINTF("[TR]cTraceLogFlush \n");
            ret = TraceLog_EntryFlush(pMsg);
            break;
        }
        case cTraceLogShutdown:
        {
            ASSERT(qid == cAdEx_CqTraceLogFlushShutdown);
//            D_PRINTF("[TR]cTraceLogShutdown \n");
            ret = TraceLog_EntryShutDown(pMsg);
            break;
        }
        case cTraceLogActive:
        {
            ASSERT(qid == cAdEx_CqTraceLogActive);
//            D_PRINTF("[TR]cTraceLogActive \n");
            ret = TraceLog_EntryActive(pMsg);
            break;
        }
        #if (TRACELOG_SPOR_ENABLE)
        case cTraceLogSpor:
        {
            // ASSERT(qid == cBufferEx_CqTraceLogCmd);
            ret = TraceLog_EntryShutDown(pMsg);
            break;
        }
        #endif
        default:
        {
            ASSERT(0);
            break;
        }
    }

    PopReqMsg(ret, qid);
    if( ret.reqMsgAct != TRACELOG_RET_MSGACT_POP )
    {
        gKeepQid = qid;
    }
    D_PRINTF("[TR]Action.(req, rsp) = (0x%x 0x%x)\n",ret.reqMsgAct, ret.rspMsgAct);
}

DRAM_CODE
void TraceLogMain_Initialize(void)
{
    gCmdQRRPtr = cHpEx_CqTraceLogCmd;
    gKeepQid = gCmdQRRPtr;
}

DRAM_CODE
void TraceLogMain_RspCheckHandler(void)
{
    MsgReqCq_t* cqMsg = NULL;
    uint32_t   qid;
    uint32_t   state;

    for (qid = cB0Ex_CqTraceLogNandAccess; qid <= cB2Ex_CqTraceLogNandAccess; qid++)
    {
        cqMsg = (MsgReqCq_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[qid], sizeof(MsgReqCq_t));

        if (cqMsg != NULL)
        {
            state = TraceLog_GetState();

            #if (MEDIA_BYPASS_ASSERT == TRUE)
            if (cqMsg->reqHdr.status & FIO_S_ASSERT_ERR)
            {
                // Record TraceLog
                MEM_COPY((void *)gTraceLogMedia, (void *)cqMsg, sizeof(MsgReqCq_t));
                TraceLogRecord_MediaUnexpectedError((void*)gTraceLogMedia, 40);

                // Enter admin mode
                DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
            }
            #endif

            if (cqMsg->reqHdr.op == cReqMediaEraseSlc)
            {
                TraceLogMain_RspEraseHandler(qid, cqMsg);
                D_PRINTF("[TR]EWR Queue Qid 0x%x EWR opcode 0x%x\n",qid,((MsgReqCq_t*)cqMsg->reqHdr.op));
                continue;
            }
            switch (state)
            {
                case TRACELOG_ST_WINDOWPROGRAMMING:
                {
                    TraceLogMain_RspProgramHandler(qid, cqMsg);
                    break;
                }
                case TRACELOG_ST_READING_NAND:
                {
                    TraceLogMain_RspReadHandler(qid, cqMsg);
                    break;
                }
                case TRACELOG_ST_FLUSHING:
                case TRACELOG_ST_SHUTTING:
                case TRACELOG_ST_RESTORING:
                {
                    TraceLogMain_RspFlushShutHandler(qid, cqMsg, state);
                    break;
                }
                default:
                {
                    TraceLogRet_t ret = {0};
                    uint32_t opCode   = cqMsg->reqHdr.op;
                    ret.rspMsgAct = TRACELOG_RET_MSGACT_POP;
                    D_PRINTF("RspChkHandler ASSERT !! state:%x Op:%d\n", state, opCode);
                    PopRspMsg(ret, qid);
                    ASSERT(0);
                    break;
                }
            }
        }
    }
}

// TraceLog For Preformat
DRAM_CODE
void TraceLogMain_ProcErase (void)
{
    MsgReqCq_t* cqMsg = NULL;
    uint32_t    qid;
    extern TracelogInfo_t* pTracelogInfo;

    while (true)
    {
        for (qid = cB0Ex_CqTraceLogNandAccess; qid <= cB2Ex_CqTraceLogNandAccess; qid++)
        {
            cqMsg = (MsgReqCq_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[qid], sizeof(MsgReqCq_t));

            if (cqMsg != NULL)
            {
                if (cqMsg->reqHdr.op == cReqMediaEraseSlc)
                {
                    TraceLogMain_RspEraseHandler(qid, cqMsg);
                    D_PRINTF("[TR]EWR Queue Qid 0x%x EWR opcode 0x%x\n", qid, cReqMediaEraseSlc);
                }
            }
        }

        if (pTracelogInfo->eraseDoneBlkId >= (TRACELOG_MAX_BLOCK_COUNT - 1))
        {
            D_PRINTF("[TR] Erase All Finish %d\n", (uint32_t)pTracelogInfo->eraseDoneBlkId);
            break;
        }
    }
}

// TraceLog Main
DRAM_CODE
void TraceLogMain_Service(void)
{
    MsgTraceLog_t* pMsg = NULL;
    MsgReqCq_t* cqMsg = NULL;
    uint32_t   qid;
    uint32_t   state;

    /* completion message handling. */
    TraceLogMain_RspCheckHandler();

    state = TraceLog_GetState();

    // stateCheck
    switch (state)
    {
        case TRACELOG_ST_PROGRAMMABLE:
        {
            /* Command Queue Round Robin Search. */
            for (qid = gCmdQRRPtr; ; )
            {
                uint32_t    nextQid;
                pMsg = (MsgTraceLog_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[qid], sizeof(MsgTraceLog_t));

                nextQid = qid + 1;
                if (nextQid > cAdEx_CqTraceLogRead)
                {
                    nextQid = cHpEx_CqTraceLogCmd;
                }
                if (pMsg != NULL)
                {
                    TraceLogMain_CmdHandler(qid, pMsg);
                    gCmdQRRPtr = nextQid;
                    D_PRINTF("[TR]state 0x%x Qid 0x%x keepQid 0x%x opcode 0x%x gCmdQRRPtr 0x%x\n",TraceLog_GetState(),qid,gKeepQid,((MsgTraceLog_t*)pMsg->hdr.b.opCode),gCmdQRRPtr);
                    break;
                }

                if (nextQid == gCmdQRRPtr)
                {
                    /* One round is done and will be completed. */
                    break;
                }
                qid = nextQid;
            }
            break;
        }
        case TRACELOG_ST_INACTIVE:
        {
            for (qid = cAdEx_CqTraceLogRead; qid <= cAdEx_CqTraceLogActive; qid++)
            {
                pMsg = (MsgTraceLog_t*)HALIPCC_POP_CQ_ENTRY(gExIpccCqMgr[qid], sizeof(MsgTraceLog_t));

                if (pMsg != NULL)
                {
                    ASSERT(((qid == cAdEx_CqTraceLogActive) && (pMsg->hdr.b.opCode == cTraceLogActive)) ||
                            ((qid == cAdEx_CqTraceLogRead) && (pMsg->hdr.b.opCode == cTraceLogRead)));
                    TraceLogMain_CmdHandler(qid, pMsg);
                    D_PRINTF("[TR]state 0x%x Qid 0x%x keepQid 0x%x opcode 0x%x qidPointer 0x%x \n",TraceLog_GetState(),qid,gKeepQid,((MsgTraceLog_t*)pMsg->hdr.b.opCode),gCmdQRRPtr);
                    break;
                }
            }
            break;
        }
        case TRACELOG_ST_WINDOWPROGRAMMING:
        case TRACELOG_ST_READING_NAND:
        case TRACELOG_ST_FLUSHING:
        case TRACELOG_ST_SHUTTING:
        case TRACELOG_ST_RESTORING:
        {
            TraceLogMain_RspCheckHandler();
            break;
        }
        case TRACELOG_ST_READING_DDR:
        {
            D_PRINTF("[EXTRA]READING_DDR state|0x%x\n", state);
            break;
        }
        default:
        {
            ASSERT(0);
            break;
        }
    }
}

static ATTR_ALWAYS_INLINE void PopRspMsg(TraceLogRet_t ret, uint32_t qid)
{
    if( ret.rspMsgAct == TRACELOG_RET_MSGACT_POP )
    {
        // pop rsp msg
        HALIPCC_UPDT_CQ_RDPTR(gExIpccCqMgr[qid], sizeof(MsgReqCq_t));
        D_PRINTF("[TR]pop RspMsg 0x%x \n",qid);
    }
    else
    {
        // keep rsp msg
        HalIpcc_RecallConsumerQueueFwRdPtr(gExIpccCqMgr[qid], sizeof(MsgReqCq_t));
    }
}

static ATTR_ALWAYS_INLINE void PopReqMsg(TraceLogRet_t ret, uint32_t qid)
{
    if( ret.reqMsgAct == TRACELOG_RET_MSGACT_POP )
    {
        // pop req msg
        HALIPCC_UPDT_CQ_RDPTR(gExIpccCqMgr[qid], sizeof(MsgTraceLog_t));
        D_PRINTF("[TR]pop ReqMsg 0x%x \n",qid);
    }
    else
    {
        // keep req msg
        HalIpcc_RecallConsumerQueueFwRdPtr(gExIpccCqMgr[qid], sizeof(MsgTraceLog_t));
    }
}
