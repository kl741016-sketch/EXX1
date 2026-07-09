/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file BufferMsg.c
//! @brief Source file for Buffer core IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#include "BufferMsg.h"
#include "BufferMain.h"
#include "reclainUnitManager.h"
#include "PlacementCtrl.h"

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
tBMSG_INFO          gBufferMsgInfo;
BufferMsg_t*        gBufferMsgPool;

//-----------------------------------------------------------------------------
/**
    @brief Buffer core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferMsg_InitQueue(void)
{
    uint32_t idx;

    gBufferMsgPool = (BufferMsg_t*)MEM_AllocDtcm(BUFMSG_CNT * sizeof(BufferMsg_t), 32);
    MEM_CLR(gBufferMsgPool, BUFMSG_CNT * sizeof(BufferMsg_t));
    MEM_CLR(&gBufferMsgInfo, sizeof(tBMSG_INFO));

    for (idx = 0; idx < BUFMSG_CNT; idx++)
    {
         BufferMsg_PushTail(BMSG_POOL_FREE, &gBufferMsgPool[idx]);
    }
}

//-----------------------------------------------------------------------------
/**
    Get Buffer core pool msg cnt

    @param[in]  msg pool
    @param[in]  pointer of msg
**/
//-----------------------------------------------------------------------------
inline uint32_t BufferMsg_FastPeek(tBMSG_POOL pool)
{
    return gBufferMsgInfo.msgCnt[pool];
}

//-----------------------------------------------------------------------------
/**
    Dump Buffer Msg Info

    @param[in]  Dump level

    @return N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void BufferMsg_DumpInfo(uint8_t level)
{
    MsgRW_t*   pMsg;
    uint16_t   idx = 0;
    uint16_t   pool;
    // uint16_t   stepCount[BMSG_STEP_COUNT];

    Debug_Log(cLogCommon, cLogInfo, ("\n"));
    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] Dump Msg Start\n"));

    if (level == 0)
    {
        Debug_Log(cLogCommon, cLogInfo, ("\n===\n[BufferMSG_Step]\n"));
        D_PRINTF("[INFLIGHT] W CMD CNT|%d\n", gWCmdCnt);

        for (pool = BMSG_POOL_FREE; pool < BMSG_POOL_COUNT; pool++)
        {
            Debug_Log(cLogCommon, cLogInfo, ("P[%d] C[%d]\n", pool, gBufferMsgInfo.msgCnt[pool]));
        }
    }
    else if (level == 1)
    {
        for (pool = BMSG_POOL_FREE; pool < BMSG_POOL_COUNT; pool++)
        {
            uint16_t msgCnt = gBufferMsgInfo.msgCnt[pool];

            Debug_Log(cLogCommon, cLogInfo, ("P[%d] C[%d]\n", pool, msgCnt));

            if (msgCnt)
            {
                pMsg = (MsgRW_t*)gBufferMsgInfo.head[pool];

                while (msgCnt--)
                {
                    Debug_Log(cLogCommon, cLogInfo, ("%3d: [%3d]->[%3d] OP[%d] E[%x] FW[%d] SSID:%4d Addr:%x Cmdid:%3d NB|%d\n"
                        , idx
                        , GET_MSG_IDX_FROM_PTR(pMsg)
                        , ((pMsg->next != NULL) ? GET_MSG_IDX_FROM_PTR(pMsg->next) : 0)
                        , pMsg->xferEntry.opCode
                        , pMsg->error
                        , pMsg->flowCtrl
                        , pMsg->ssdIndex
                        , (((pMsg->xferEntry.opCode == cBufferOpWrite) || (pMsg->xferEntry.opCode == cBufferOpWrite4k)) ? smSSDTable.pHostSsd[pMsg->ssdIndex].startAddress : 0)
                        , pMsg->xferEntry.hostCmdId
                        , pMsg->xferEntry.nb
                        ));
                    idx++;
                    pMsg = pMsg->next;
                }
            }
        }
    }
    else if (level == 2)
    {
        // Debug_Log(cLogCommon, cLogInfo, ("\n===\n[BufferMSG_Step]\n"));

        // for (pool = BMSG_POOL_FREE; pool < BMSG_POOL_COUNT; pool++)
        // {
        //     Debug_Log(cLogCommon, cLogInfo, ("\nP[%d] C[%d]\n", pool, gBufferMsgInfo.msgCnt[pool]));

        // }
        #if (WRITE_PERFORMANCE_MONITOR)
        Debug_Log(cLogCommon, cLogInfo, ("\n"));
        Debug_Log(cLogCommon, cLogInfo, (" WPC 1:[%d] 2:[%d] 3:[%d] 4:[%d] 5:[%d] 6:[%d] 7:[%d] 8:[%d] 12:[%d]\n", gWP1cnt, gWP2cnt, gWP3cnt, gWP4cnt, gWP5cnt, gWP6cnt, gWP7cnt, gWP8cnt, gWP12cnt));
        Debug_Log(cLogCommon, cLogInfo, ("\n"));
        #endif

        return;
    }
    else if (level == 3)
    {
        Debug_Log(cLogCommon, cLogInfo, ("             H.GCW.GCR.  E\n"));

        for (uint32_t pu = 0; pu < MAX_DIE_NUM; pu++)
        {
            Debug_Log(cLogCommon, cLogInfo, ("PU|%3x Cnt|%3d.%3d.%3d.%3d\n", pu, gDieProgCnt[pu + MAX_DIE_NUM * HOST_FLUSH_STREAM_ID], gDieProgCnt[pu + MAX_DIE_NUM * GC_FLUSH_STREAM_ID], gDieReadCnt[pu], gDieEraseCnt[pu]));
        }

        return;
    }
    #if (TCG_ENABLE)
    else if (level == 4)
    {
        Debug_Log(cLogCommon, cLogInfo, (" Check Tcg Block\n"));

        for (uint32_t sru = 0; sru < gNfInfo.numBlockLogical; sru++)
        {
            if (SRU_NODE_TCG(sru))
            {
                Debug_Log(cLogCommon, cLogInfo, (" Tcg sru:[%d] \n", sru));
            }
        }
    }
    #endif
    else if (level == 0xA)
    {
        Debug_Log(cLogCommon, cLogInfo, ("\nAll Msg:\n"));

        for (uint32_t idx = 0; idx < BUFMSG_CNT; idx++)
        {
            pMsg = (MsgRW_t*)&gBufferMsgPool[idx];

            Debug_Log(cLogCommon, cLogInfo, ("%3d: [%3d]->[%3d] OP[%d] wdrCnt|%d BufIdx:%4d %4d %4d NB|%2d LAA|%x SO|%d EO|%d Cmdid:%3d WX|%d\n"
                , idx
                , GET_MSG_IDX_FROM_PTR(pMsg)
                , (pMsg->next ? GET_MSG_IDX_FROM_PTR(pMsg->next) : 0)
                , pMsg->xferEntry.opCode
                , pMsg->wr.wdrCnt
                , pMsg->wr.bufIdx[0]
                , pMsg->wr.bufIdx[1]
                , pMsg->wr.bufIdx[2]
                , pMsg->xferEntry.nb
                , pMsg->xferEntry.laa
                , pMsg->xferEntry.ioWt.sLaaofst
                , pMsg->xferEntry.ioWt.eLaaofst
                , pMsg->xferEntry.hostCmdId
                , pMsg->xferEntry.ioWt.wXferWait
                ));
        }
    }
    else if (level == 0xF)
    {
        Debug_Log(cLogCommon, cLogInfo, ("\nMsg OTF\n"));
        for (idx = 0; idx < BUFMSG_CNT; idx++)
        {
            BufferMsg_t* tmpMsg = (BufferMsg_t*)gBufferMsgInfo.head[BMSG_POOL_FREE];
            BufferMsg_t* sMsg   = (BufferMsg_t*)&gBufferMsgPool[idx];
            bool     otfMsg = true;
            // pMsg = (MsgRW_t*)&gBufferMsgPool[idx];
            while(tmpMsg != NULL)
            {
                if(tmpMsg == sMsg)
                {
                    otfMsg = false;
                    break;
                }
                tmpMsg = tmpMsg->next;
            }
            if(otfMsg)
            {
                Debug_Log(cLogCommon, cLogInfo, ("%2d: OP|%d Cmdid:%d Step|%d Msg|%08X, P|%X.%X.%X.%X\n"
                    , idx, ((MsgRW_t*)sMsg)->xferEntry.opCode, ((MsgRW_t*)sMsg)->xferEntry.hostCmdId,
                    ((MsgRW_t*)sMsg)->step, sMsg,
                    sMsg->localParam[0], sMsg->localParam[1], sMsg->localParam[2], sMsg->localParam[3]));
            }
        }

        Debug_Log(cLogCommon, cLogInfo, ("\nMsg Xfer\n"));
        for (idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
        {
            if(gXferID2MsgID[idx] != BMSG_INVALID_INDEX)
            {
                MsgRW_t* pMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(gXferID2MsgID[idx]);

                Debug_Log(cLogCommon, cLogInfo, ("%3d: [%3d]->[%3d] CID|%3d E|%x SRVCNT|%2d LAA|%x NB|%2d WDR|%d FBMP|%2x\n"
                , idx
                , GET_MSG_IDX_FROM_PTR(pMsg)
                , (pMsg->next ? GET_MSG_IDX_FROM_PTR(pMsg->next) : 0)
                , pMsg->xferEntry.hostCmdId
                , pMsg->error
                , pMsg->wr.srvdLaaCnt
                , pMsg->xferEntry.laa
                , pMsg->xferEntry.nb
                , pMsg->wr.wdrCnt
                , pMsg->wr.flushBmp));
                pMsg = pMsg->next;
            }
        }
    }

#if (SUPPORT_READ_ONLY_MODE)
    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] RO|%d.%d\n", gReadOnlyMode, *pReadOnlyMode));
#endif
#if (TRIM_UNALIGN_ENABLE == TRUE)
    Debug_Log(cLogCommon, cLogInfo, ("\ngBufferXferCnt:%d shutdown:%d gUATrimCnt:%d\n", gBufferXferCnt, gShutDownEvent, gUATrimCnt));
#else
    Debug_Log(cLogCommon, cLogInfo, ("\ngBufferXferCnt:%d shutdown:%d\n", gBufferXferCnt, gShutDownEvent));
#endif
}
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
