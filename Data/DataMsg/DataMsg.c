/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#include "DataMsg.h"
#include "FwConfig.h"
#include "DataMsgProc.h"
#include "Cache.h"
#include "DataProcessorIpc.h"
#include "HalFwQueueMgr.h"

#include "DataMain.h"
#include "Ipc.h"
#include "HalNvmeDatm.h"
#include "NvmeSramData.h"
#include "RegNvmeBsrm.h"
#include "Raid.h"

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
uint32_t  gAvailablePrpEntries = (NORMAL_URGENT_CAM_NUM >> 1); //for 2Data used
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
volatile tDMSG_INFO gDataMsgInfo;
MsgData_t* gDataMsgPool;
uint32_t gTTFlag = 0;
uint32_t gUNCTFlag = 0;

#if (PERFORMANCE_TUNING_ENABLE == TRUE)
uint32_t gHwllFlag = TRUE;
#endif
//-----------------------------------------------------------------------------
/**
    @brief Protocol core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Data_MsgInitQueue(void)
{
    uint32_t idx;

    gDataMsgPool = MEM_AllocDtcm(MAX_DATA_MSG_COUNT * sizeof(MsgData_t), 4);

    MEM_CLR(gDataMsgPool, MAX_DATA_MSG_COUNT * sizeof(MsgData_t));

    MEM_CLR((void *)&gDataMsgInfo, sizeof(tDMSG_INFO));

    for (idx = 0; idx < MAX_DATA_MSG_COUNT; idx++)
    {
        MsgRW_t* pMsg   = (MsgRW_t*)&gDataMsgPool[idx];
        pMsg->rd.msgIdx = idx;
        DataMsg_PushTail(DMSG_POOL_FREE, &gDataMsgPool[idx]);
    }
}

//-----------------------------------------------------------------------------
/**
    Dump Datane Msg Info

    @param[in]  N/A

    @return N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DataMsg_DumpInfo(uint32_t level)
{
    MsgData_t* pMsg;
    uint16_t   idx;
    uint16_t   pool;
    uint16_t   prpCnt, urgPrpCnt, hitCnt = 0;

    if ((level < 0x2) ||(level == 0x10))
    {
        //Monitor Prp count..
        prpCnt    = (uint32_t)HalNvme_DatmGetNormalPrpCount();
        urgPrpCnt = (uint32_t)HalNvme_DatmGetUrgentPrpCount();

        D_PRINTF("L2p update count:%3d TrimC|%d\n", gL2pUpdateCount, gTrimMcodCount);
        D_PRINTF("Host req[%d] PRPC[%d][%d][%d] CmdL[%d.%d]\n", gDataInfo.hostReqCnt,  gAvailablePrpEntries, prpCnt, urgPrpCnt, smCmdLimit[0], smCmdLimit[1]);

        D_PRINTF("\n[DMSG]NM:0x%x Misc:0x%x Xfer:%d Taa:%d.Mcod:%d Raid:%d\n", gDataMsgInfo.nmPerfBmp, gDataMsgInfo.miscReqBmp, gDataInfo.dataXferCnt, gDataInfo.taaReqCnt, gDataInfo.mcodReqCnt, gDataInfo.raidReqCnt);
        D_PRINTF("\n[DMSG]DelMcod:%d Bad:%d Unc:%d \n", gDelMcodcnt, gDBadBlkcnt, gDUNCcnt);

        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            D_PRINTF("P[%d] C[%d]\n", pool, gDataMsgInfo.msgCnt[pool]);
        }

        D_PRINTF("\n[BE request]\n");

        for (pool = 0; pool < 3; pool++)
        {
            D_PRINTF("BE[%d] C[%d]\n", pool, gDataInfo.reqBeCnt[pool]);
        }
        #if (RAID_FEATURE_ENABLE)
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY])
        {
            D_PRINTF("== RAID Recovery  Cnt[%d] FrG[%d]\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY], gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]);
            FioReq_t* pReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
            D_PRINTF("H G[%2d]\n", pReq->sq.raidGroup);
        }
        #endif
    }
#if (PERFORMANCE_TUNING_ENABLE == TRUE)
    else if(level == 2)
    {
        gHwllFlag = FALSE;
        D_PRINTF("=======================\n");
        D_PRINTF("==HWLL Disable [CPU%d]==\n", HalCpu_GetCoreId());
        D_PRINTF("=======================\n");
    }
    else if(level == 3)
    {
        gHwllFlag = TRUE;
        D_PRINTF("=======================\n");
        D_PRINTF("==HWLL Enable  [CPU%d]==\n", HalCpu_GetCoreId());
        D_PRINTF("=======================\n");
    }
#endif
    else if(level == 4)
    {
        D_PRINTF("[CACHE] Dump Read Buff BMP\n");
        Cache_DumpInfo(1); // make sure readBufBMP == 0
    }
    else if(level == 5)
    {
        D_PRINTF("[CACHE] TT\n");
        gTTFlag   = TRUE;
        gUNCTFlag = TRUE;
    }
#if (FRC_ENABLE == TRUE)
    else if (level == 0x6)
    {
        D_PRINTF("[FRC] Dump Counter pool|%d Cur|%d Rel|%d\n", gFrcPool, gFrcCounter[gFrcPool], gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL]);
        for (pool = 0; pool < MAX_FRC_POOL; pool++)
        {
            if (gFrcCounter[pool]) D_PRINTF("Counter[%3d] = %d\n",pool,gFrcCounter[pool]);
        }

        D_PRINTF("[FRC] Dump Counter pool|%d Cur|%d Rel|%d\n", gFrcPool, gFrcCounter[gFrcPool], gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL]);

        if (gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL])
        {
            pMsg = gDataMsgInfo.head[DMSG_POOL_WAIT_BLK_REL];
            for (idx = 0; idx < gDataMsgInfo.msgCnt[DMSG_POOL_WAIT_BLK_REL]; idx++)
            {
                IpcReleaseBlock_t RelMsg = {};
                RelMsg.dw = pMsg->ipccParam[0];
                D_PRINTF("%2d: OP[%d] SRU[%X] PUID[%3d] Check[%3d]\n"
                , idx
                , RelMsg.opCode
                , RelMsg.sru
                , RelMsg.puId
                , pMsg->ipccParam[1]);

                pMsg = pMsg->next;
            }
        }
    }
    else if (level == 0x7)
    {
        D_PRINTF("[FRC] Counter Back to 0\n");
        MEM_CLR((void*)&gFrcCounter[0], (MAX_FRC_POOL) * sizeof(uint16_t));
        gFrcPool = 0;
        D_PRINTF("FRC Counter All Zero !!!!\n");
    }
#endif
    else if (level == 0x8)
    {
    #if (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
        D_PRINTF("[INFLIGHT] R D0 CMD CNT|%d\n", gRD0CmdCnt);
    #else
        D_PRINTF("[INFLIGHT] R D1 CMD CNT|%d\n", gRD1CmdCnt);
    #endif
    }
    else if (level == 0xA)
    {
        #if (RAID_FEATURE_ENABLE)
        D_PRINTF("[DATA %d] Raid Info -FREE[%d]\n", HalCpu_GetCoreId(), gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE]);
        for (uint32_t raididx = 0; raididx < RAID_MAX_REQ_NUM; raididx++)
        {
            RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[raididx];
            D_PRINTF("-Idx[%d] Group[%2d] iss.don[%3d.%3d]--Err[%d]\n", raididx, pRaidReq->raidGroup, pRaidReq->procDie, pRaidReq->reqDoneCnt, pRaidReq->raidErr);
        }
        #endif
    }
    else if (level == 0x9)
    {
        D_PRINTF("\n[DMSG]DUNC:%d H.T|%d.%d\n", gDUNCcnt, gDUNCHead, gDUNCTail);
        for (idx = 0; idx < MAX_DATA_UNC_COUNT; idx++)
        {
            D_PRINTF("[%2d] UNC[%X.%X] PBA[%X]\n", idx, U64_TO_U32_H(gDUNC[idx]), U64_TO_U32_L(gDUNC[idx]), gDUNCpba[idx]);
        }
    }


#if (DATA_SRS_STATISTICS == TRUE)
    else if (level == 0xC)
    {
        D_PRINTF("[STATISTIC]  HostReadCluster|%d UNCErrCount|%d Retry|%d Bad|%d\n",
                (uint32_t) gDataStatistic.HostReadClusterCount,
                (uint32_t) gDataStatistic.UNCErrCount,
                (uint32_t) gDataStatistic.num_Retry,
                (uint32_t) gDataStatistic.num_Bad);

        D_PRINTF("[STATISTIC] Closed Block Read Fail\n");
        for (uint32_t die_idx=0; die_idx<256; die_idx++)
        {
            if (gDataStatistic.Closed_F_R_num[die_idx])
            {
                D_PRINTF("Close_BLK_RErr[%d]|%d\n",die_idx, gDataStatistic.Closed_F_R_num[die_idx]);
            }
        }
        D_PRINTF("[STATISTIC] Open Block Read Fail\n");
        for (uint32_t die_idx=0; die_idx<256; die_idx++)
        {
            if (gDataStatistic.Open_F_R_num[die_idx])
            {
                D_PRINTF("Open_BLK_RErr[%d]|%d\n",die_idx, gDataStatistic.Open_F_R_num[die_idx]);
            }
        }
    }
#endif
    else
    {
        D_PRINTF("Null Level Dump!!!!\n");
    }

    if (level == 0x10)
    {
        for (pool = DMSG_POOL_FREE; pool < DMSG_POOL_COUNT; pool++)
        {
            D_PRINTF("P[%d] C[%d]\n", pool, gDataMsgInfo.msgCnt[pool]);
            if (gDataMsgInfo.msgCnt[pool])
            {
                D_PRINTF("P[%d] C[%d] H[%d]T[%d]\n", pool, gDataMsgInfo.msgCnt[pool], GET_DMSG_INDEX_FROM_PTR(gDataMsgInfo.head[pool]), GET_DMSG_INDEX_FROM_PTR(gDataMsgInfo.tail[pool]));
            }
            else
            {
                D_PRINTF("P[%d] C[%d]\n", pool, gDataMsgInfo.msgCnt[pool]);
                continue;
            }

            pMsg = gDataMsgInfo.head[pool];
            for (idx = 0; idx < gDataMsgInfo.msgCnt[pool]; idx++)
            {
                D_PRINTF("%3d:ID[%3d]->[%3d] OP[%d] CID[%3d]E[%x] ns.fmt[%d.%d] css[%2d] Laa.nonA[%X.%d] tot.ssd[%3d.%3d] buf.frc[%4X.%3d] xf.me.div.srv[%d.%d.%2d.%2d]\n"
                , idx
                , GET_DMSG_INDEX_FROM_PTR(pMsg)
                , (pMsg->next ? GET_DMSG_INDEX_FROM_PTR(pMsg->next) : 0)
                , ((MsgRW_t*)pMsg)->xferEntry.opCode
                , ((MsgRW_t*)pMsg)->xferEntry.hostCmdId
                , ((MsgRW_t*)pMsg)->error
                , ((MsgRW_t*)pMsg)->xferEntry.nsId
                , ((MsgRW_t*)pMsg)->xferEntry.dataFormat
                , ((MsgRW_t*)pMsg)->css
                , ((MsgRW_t*)pMsg)->xferEntry.laa
                , ((MsgRW_t*)pMsg)->xferEntry.ioRd.unaligned
                , ((MsgRW_t*)pMsg)->xferEntry.totalNlb
                , ((MsgRW_t*)pMsg)->ssdCnt
                , ((MsgRW_t*)pMsg)->bufIdx
                , ((MsgRW_t*)pMsg)->frcpool
                , ((MsgRW_t*)pMsg)->rd.xferDone
                , ((MsgRW_t*)pMsg)->rd.mediaDone
                , ((MsgRW_t*)pMsg)->rd.divCnt
                , ((MsgRW_t*)pMsg)->rd.srvCnt);
                if (!(GET_DMSG_INDEX_FROM_PTR(pMsg) < MAX_DATA_MSG_COUNT) || (GET_DMSG_INDEX_FROM_PTR(pMsg) < 0))
                {
                    D_PRINTF("\nError\n");
                    break;
                }
                pMsg = pMsg->next;
            }
        }
        Cache_DumpInfo(1); // make sure readBufBMP == 0
    }
    else if(level == 0xF)
    {
        D_PRINTF("\nMsg OTF\n");
        for (idx = 0; idx < MAX_DATA_MSG_COUNT; idx++)
        {
            MsgRW_t* sMsg;
            MsgRW_t* tmpMsg = (MsgRW_t*)gDataMsgInfo.head[DMSG_POOL_FREE];
            bool     otfMsg = true;
            sMsg   = (MsgRW_t*)&gDataMsgPool[idx];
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
                D_PRINTF("%2d: OP[%d] CID[%3d] E[%x] ns.fmt[%d.%d] css[%3d] Laa[%X] TT.nb.ssdcnt[%2d.%d.%d] buf.frc[%4X.%3d] xf.me.div.srv[%d.%d.%2d.%2d]\n"
                , idx
                , sMsg->xferEntry.opCode
                , sMsg->xferEntry.hostCmdId
                , sMsg->error
                , sMsg->xferEntry.nsId
                , sMsg->xferEntry.dataFormat
                , sMsg->css
                , sMsg->xferEntry.laa
                , sMsg->xferEntry.totalNlb
                , sMsg->xferEntry.nb
                , sMsg->ssdCnt
                , sMsg->bufIdx
                , sMsg->frcpool
                , sMsg->rd.xferDone
                , sMsg->rd.mediaDone
                , sMsg->rd.divCnt
                , sMsg->rd.srvCnt);
            }
        }
    }
    for (idx = 0; idx < NUMBER_OF_HW_IO_CMD; idx++)
    {
        if (gDataXfer2Msg[idx])
        {
            MsgRW_t* pMsgXfer = (MsgRW_t*)gDataXfer2Msg[idx];
            hitCnt++;
            D_PRINTF("No release host idx:%d|%d\n", idx, hitCnt);
            D_PRINTF("Idx[%3d] OP[%d] CID[%d]E[%x] css[%d] Laa[%X] tot.ssd.lft[%3d.%3d.%3d] buf[%X] xf.me[%d.%d] div.srv[%d.%d]\n"
                , idx
                , pMsgXfer->xferEntry.opCode
                , pMsgXfer->xferEntry.hostCmdId
                , pMsgXfer->error
                , pMsgXfer->css
                , pMsgXfer->xferEntry.laa
                , pMsgXfer->xferEntry.totalNlb
                , pMsgXfer->ssdCnt
                #if (MULTI_CHUNK_ENABLE)
                , pMsgXfer->chunkInfo.leftNlb
                #else
                , 0
                #endif
                , pMsgXfer->bufIdx
                , pMsgXfer->rd.xferDone
                , pMsgXfer->rd.mediaDone
                , pMsgXfer->rd.divCnt
                , pMsgXfer->rd.srvCnt);

        }
    }

}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
