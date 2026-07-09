/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/


//=============================================================================
//
//! @file LutMsg.c
//! @brief Source file for Ftl core IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#include "LutMsg.h"
#include "LutMain.h"
#include "Ftl.h"
#include "miniReclainUnitManager.h"
#include "SsLog.h"


//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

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
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
tFMSG_INFO gLutMsgInfo;
LutMsg_t*  gLutMsgPool;

//-----------------------------------------------------------------------------
/**
    @brief Ftl core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void LutMsg_InitQueue(void)
{
    uint32_t idx;
    //
    gLutMsgPool = (LutMsg_t*)MEM_AllocDtcm(NUMBER_OF_HW_IO_CMD * sizeof(LutMsg_t), 32);
    // if (gLutMsgPool == NULL) ASSERT(FALSE);
    //
    MEM_CLR(gLutMsgPool, NUMBER_OF_HW_IO_CMD * sizeof(LutMsg_t));
    MEM_CLR(&gLutMsgInfo, sizeof(tFMSG_INFO));

    for (idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
    {
         LutMsg_PushTail(FMSG_POOL_FREE, &gLutMsgPool[idx]);
    }
}

//-----------------------------------------------------------------------------
/**
    Get Ftl core pool msg cnt

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline uint32_t LutMsg_FastPeek(tFMSG_POOL pool)
{
    return gLutMsgInfo.msgCnt[pool];
}

//-----------------------------------------------------------------------------
/**
    Push Ftl core msg into tail

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline void LutMsg_PushTail(tFMSG_POOL pool, LutMsg_t* pMsg)
{
    if (pMsg == NULL)
    {
        D_PRINTF("[LUT ] P|%d NULL MSG T\n", pool);
        ASSERT(0);
    }

    if (gLutMsgInfo.tail[pool] == NULL)
    {
        gLutMsgInfo.head[pool] = gLutMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        gLutMsgInfo.tail[pool]->next = pMsg;
        gLutMsgInfo.tail[pool]       = pMsg;
    }

    gLutMsgInfo.msgCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    push Ftl core msg into head

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline void LutMsg_PushHead(tFMSG_POOL pool, LutMsg_t* pMsg)
{
    if (pMsg == NULL)
    {
        D_PRINTF("[LUT ] P|%d NULL MSG H\n", pool);
        ASSERT(0);
    }

    if (gLutMsgInfo.head[pool] == NULL)
    {
        gLutMsgInfo.head[pool] = gLutMsgInfo.tail[pool] = pMsg;
    }
    else
    {
        pMsg->next              = gLutMsgInfo.head[pool];
        gLutMsgInfo.head[pool] = pMsg;
    }

    gLutMsgInfo.msgCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    pop Ftl core msg from head

    @param[in]  msg pool

    @return pointer of msg
**/
//-----------------------------------------------------------------------------
inline LutMsg_t* LutMsg_PopHead(tFMSG_POOL pool)
{
    LutMsg_t* pMsg = NULL;

    if (gLutMsgInfo.msgCnt[pool])
    {
        pMsg = gLutMsgInfo.head[pool];

        if (pMsg == gLutMsgInfo.tail[pool])
        {
            gLutMsgInfo.head[pool] = gLutMsgInfo.tail[pool] = NULL;
        }
        else
        {
            gLutMsgInfo.head[pool] = pMsg->next;
        }

        pMsg->next = NULL;

        gLutMsgInfo.msgCnt[pool]--;

        if(pool == FMSG_POOL_FREE) MEM_CLR(pMsg->localParam, (sizeof(LutMsg_t)- offsetof(LutMsg_t, localParam)));
    }

    return pMsg;
}

ATTR_ALWAYS_INLINE void FMSG_PushPool(tFMSG_CMD_STATUS cmdStatus, LutMsg_t* pMsg)
{
    if      (cmdStatus == FMSG_CMD_POSTPONE) LutMsg_PushTail(FMSG_POOL_WAIT_PROC, pMsg);
    else if (cmdStatus == FMSG_CMD_HALT)     LutMsg_PushHead(FMSG_POOL_WAIT_PROC, pMsg);
}

//-----------------------------------------------------------------------------
/**
    Dump Ftl Msg Info

    @param[in]  N/A

    @return N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void LutMsg_DumpInfo(uint8_t level)
{
    MsgRW_t*   pMsg;
    uint16_t   idx;
    uint16_t   pool;
    uint16_t   stepCount[FMSG_STEP_COUNT];

    D_PRINTF("\n[LUTMSG]\n");

    for (pool = FMSG_POOL_FREE; pool < FMSG_POOL_COUNT; pool++)
    {
        D_PRINTF("P[%d] C[%d]\n", pool, gLutMsgInfo.msgCnt[pool]);
    }
    D_PRINTF("Service|%d\n", pServiceCnt);
    if (level == 1)
    {
        for (pool = FMSG_POOL_FREE; pool < FMSG_POOL_COUNT; pool++)
        {
            D_PRINTF("P[%d] C[%d]\n", pool, gLutMsgInfo.msgCnt[pool]);

            pMsg = (MsgRW_t*)gLutMsgInfo.head[pool];
            for (idx = 0; idx < gLutMsgInfo.msgCnt[pool]; idx++)
            {
                D_PRINTF("%2d: OP[%d] pMsg[%X]\n"
                , idx
                , pMsg->xferEntry.opCode
                , pMsg);
                pMsg = pMsg->next;
            }
        }
        for (uint32_t idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
        {
            pMsg = (MsgRW_t*)&gLutMsgPool[idx];
            D_PRINTF("%2d: OP[%d] FW[%d] SSID:%d Addr:%x Cmdid:%d LAA|%x NB|%d\n"
                , idx
                , pMsg->xferEntry.opCode
                , pMsg->flowCtrl
                , pMsg->ssdIndex
                , smSSDTable.pHostSsd[pMsg->ssdIndex].startAddress
                , pMsg->xferEntry.hostCmdId
                , pMsg->xferEntry.laa
                , pMsg->xferEntry.totalNlb
                );
        }
    }
    else if (level > 1) // dlinfo 1 2
    {
        D_PRINTF("\n===\n[LUTMSG_Step]\n");

        for (idx = 0; idx < FMSG_STEP_COUNT; idx++)
        {
            stepCount[idx] = 0;
        }

        D_PRINTF("===\n");

        D_PRINTF("gTaaCnt|%d FreeCnt|%d TrimCnt|%d xorFree:%d. xorWait:%d trimC:%d Log:%d ED:%d\n", gTaaCnt,
            gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt,
            gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt,
            xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE],
            xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT],
            LUT_GET_MSG_COUNT(cLcMsgCountTrim),
            gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt,
            MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE));

        for (idx = cLcqTaaIndex; idx < cLcqTypeCount; idx++)
        {
            D_PRINTF(" gLutCount idx[%d] Cnt[%d]\n", idx, gLutCount[idx]);
        }
        D_PRINTF("===\n");

        for (idx = 0; idx < 4; idx++)
        {
            D_PRINTF(" gMediaReqCnt idx[%d] Cnt[%d]\n", idx, gMediaReqCnt[idx]);
        }
        D_PRINTF("===\n");

        for (idx = 0; idx < FTL_NS_COUNT; idx++)
        {
            if(gNuse[idx])
            {
                D_PRINTF(" Ns:%d gNuse [%x] gFtlFragCnt [%x]\n", idx, gNuse[idx]);
            }
        }
        D_PRINTF("===\n");
        // Trim related log
        D_PRINTF("TrimTablePoolCnt|%x LutRelCnt|%x StopBgTrim|%02x LogFreeCnt|%x\n",
            gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt,
            gLutRelCnt,
            gStopBgTrim,
            gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt);
        uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);
        D_PRINTF("hwDmaCnt|%x XORCQ|%x\n", hwDmaCnt, XOR_CQ_FREE_FASTPEEK());

        D_PRINTF("===\n");
    }

#if (SUPPORT_READ_ONLY_MODE)
    Debug_Log(cLogCommon, cLogInfo, ("[LUT ] RO|%d.%d.%d\n", smReadOnly, *pBuffReadOnlyMode, *pHostReadOnlyMode));
#endif
}
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
