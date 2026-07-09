// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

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
#include "LutMsg.h"
#include "Fio.h"
#include "LutProcessorIpc.h"
#include "Multichunk.h"
#include "LutMsgProc.h"
#include "Ftl.h"
#include "LutMain.h"
#include "Gc.h"
#include "WorkLoadLogFlush.h"
#include "Trim.h"
#include "Acr.h"
#include "reclainUnitManager.h"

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
const IpccQueueId_t lutSqMapping[] =
{
    cIpccQ_Lut2Ad_AdCmd,                   /// cLutAd_SqAdCmd
    cIpccQ_Lut2Ex_SyncCmd,
    cIpccQ_Lut2Hp_IoCmd,                    /// cLutHp_SqIoCmd
    cIpccQ_Lut2Buffer_IoCmd,
    cIpccQ_Lut2Da0_IoCmd,
    cIpccQ_Lut2Da1_IoCmd,
    #if (ENABLE_GC == TRUE)
    cIpccQ_Lut2Buffer_GcReq,                /// cLutBuf_SqGcReq
    #endif
    cIpccQ_Lut2B0_IoCmd,                    /// cLutB0_SqIoCmd
    cIpccQ_Lut2B1_IoCmd,                    /// cLutB1_SqIoCmd
    cIpccQ_Lut2B2_IoCmd,                    /// cLutB2_SqIoCmd
    cIpccQ_Lut2B0_NpdCmd,                   /// cLutB0_SqNpdCmd
    cIpccQ_Lut2B1_NpdCmd,                   /// cLutB1_SqNpdCmd
    cIpccQ_Lut2B2_NpdCmd,                   /// cLutB2_SqNpdCmd
    // Tracelog
    cIpccQ_Lut2Ex_TraceLogCmd,              /// cLutEx_SqTraceLogCmd
    cIpccQ_Lut2Hp_PlpMrk,                   /// cLutHp_SqPlpMrk
};

const IpccQueueId_t lutCqMapping[] =
{
    cIpccQ_Ad2Lut_AdCmd,                     /// cAd2Lut_CqAdCmd
    cIpccQ_Ex2Lut_SyncCmd,
    cIpccQ_Hp2Lut_MonCmd,                   /// cHgFtl_CqMonCmd
    cIpccQ_Buffer2Lut_IoCmd,
    cIpccQ_Hp2Lut_IoCmd,                    /// cEgLut_CqIoCmd
    cIpccQ_Da02Lut_IoCmd,                   /// cDa0Lut_CqIoCmd
    cIpccQ_Da12Lut_IoCmd,                   /// cDa1Lut_CqIoCmd
    #if (ENABLE_GC == TRUE)
    cIpccQ_Buffer2Lut_GcReq,                /// cBufLut_CqGcReq
    #endif
    cIpccQ_B02Lut_ReqCmd,                   /// cB02Lut_CqReqDone
    cIpccQ_B12Lut_ReqCmd,                   /// cB12Lut_CqReqDone
    cIpccQ_B22Lut_ReqCmd,                   /// cB22Lut_CqReqDone
    cIpccQ_B02Lut_NpdCmd,                   /// cB0Lut_CqNpdCmd
    cIpccQ_B12Lut_NpdCmd,                   /// cB1Lut_CqNpdCmd
    cIpccQ_B22Lut_NpdCmd,                   /// cB2Lut_CqNpdCmd
};

const IpccQueueInfo_t lutQueueConfig[] =
{
    // === SQ
    // Admin
    {.qId = cIpccQ_Lut2Ad_AdCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcAdminStatusEntry_t),   .qSize =  128},
    // Extra
    {.qId = cIpccQ_Lut2Ex_SyncCmd,      .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =   32},
    // I/O
    {.qId = cIpccQ_Lut2Hp_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},
    {.qId = cIpccQ_Lut2Buffer_IoCmd,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =  128},
    {.qId = cIpccQ_Lut2Da0_IoCmd,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCLut2Da_t),                .qSize =  256},
    {.qId = cIpccQ_Lut2Da1_IoCmd,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IPCCLut2Da_t),                .qSize =  256},
    // GC
    {.qId = cIpccQ_Lut2Buffer_GcReq,    .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize = 1024},
    {.qId = cIpccQ_Lut2B0_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    {.qId = cIpccQ_Lut2B1_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    {.qId = cIpccQ_Lut2B2_IoCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    {.qId = cIpccQ_Lut2B0_NpdCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    {.qId = cIpccQ_Lut2B1_NpdCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    {.qId = cIpccQ_Lut2B2_NpdCmd,        .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqSq_t),              .qSize =  256},
    // Tracelog
    {.qId = cIpccQ_Lut2Ex_TraceLogCmd,  .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgTraceLog_t),           .qSize =  32},
    // Plp Marker
    {.qId = cIpccQ_Lut2Hp_PlpMrk,       .qType = cIpccProducerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(PlpMarkerInfo_t),         .qSize =  32},

    // === CQ
    // Admin
    {.qId = cIpccQ_Ad2Lut_AdCmd,        .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(LutAdminCmdMsg_t),        .qSize =  128},
    // Extra
    {.qId = cIpccQ_Ex2Lut_SyncCmd,      .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcIOMsg_t),              .qSize = 128},
    // Monitor
    {.qId = cIpccQ_Hp2Lut_MonCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMon_t),                .qSize =  128, .qIrqEnable = 1},
    // I/O
    {.qId = cIpccQ_Buffer2Lut_IoCmd,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtL2P_t),            .qSize = 1024},
    {.qId = cIpccQ_Da02Lut_IoCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcReadUncInfo_t),        .qSize = 1024},
    {.qId = cIpccQ_Da12Lut_IoCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcReadUncInfo_t),        .qSize = 1024},
    {.qId = cIpccQ_Da02Lut_L2pCmd,      .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtFrag_t),          .qSize = 1024},
    {.qId = cIpccQ_Da12Lut_L2pCmd,      .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(IpcUpdtFrag_t),          .qSize = 1024},

    // GC
    {.qId = cIpccQ_Buffer2Lut_GcReq,    .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(GcIpccMsg_t),             .qSize = 1024},
    {.qId = cIpccQ_B02Lut_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    {.qId = cIpccQ_B12Lut_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    {.qId = cIpccQ_B22Lut_ReqCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    {.qId = cIpccQ_B02Lut_NpdCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    {.qId = cIpccQ_B12Lut_NpdCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    {.qId = cIpccQ_B22Lut_NpdCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgReqCq_t),              .qSize =  256},
    //WLL
    {.qId = cIpccQ_Ex2Lut_WllCmd,       .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(uint32_t),                .qSize =  128},

    // Misc
    {.qId = cIpccQ_Hp2Lut_Misc ,        .qType = cIpccConsumerQueue, .qLoc = (_CPU_FUNC_), .ptrPostEn = 1, .entrySize = sizeof(MsgMisc_t),               .qSize =  128},
};
COMPILE_ASSERT(sizeof(lutQueueConfig) == (sizeof(IpccQueueInfo_t) * (cLutNumberOfSqId + cLutNumberOfCqId)), "lutQueueConfig size ERROR");

HalFwQueueMgr64B_t* gLutIpccSqMgr[cLutNumberOfSqId];
HalFwQueueMgr64B_t* gLutIpccCqMgr[cLutNumberOfCqId];
IpccQueueMgr_t gLocalQueueMgr;

//-----------------------------------------------------------------------------
/**
    @brief Ftl core allocate the IPC queue buffer and configure the IPC queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void LutCore_IpcInitQueue(void)
{
    // void* pQueueBuf;
    // IpccQueueInfo_t qInfo;
    uint32_t qIdx;
    uint32_t totalQNum   = cLutNumberOfSqId + cLutNumberOfCqId;

    gLocalQueueMgr.sqNum = cLutNumberOfSqId;
    gLocalQueueMgr.cqNum = cLutNumberOfCqId;

    gLocalQueueMgr.sqCnt = 0;
    gLocalQueueMgr.cqCnt = 0;

    gLocalQueueMgr.sqMgr = gLutIpccSqMgr;
    gLocalQueueMgr.cqMgr = gLutIpccCqMgr;

    for (qIdx = 0 ; qIdx < totalQNum; qIdx++)
    {
        // Debug_Log(cLogHost, cLogAllLevels, ("[IPCC] init idx|%u config|%X\n", qIdx, &engineQueueConfig[qIdx]));
        SetupIpccQueue(&lutQueueConfig[qIdx], &gLocalQueueMgr);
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
Error_t LutCore_SendReqMsg(uint32_t localQID, void* pMsg, uint32_t size)
{
    void* pEntry = NULL;

    ASSERT(pMsg != NULL);

    pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return cEcError;
    }
    else
    {
        MEM_COPY(pEntry, pMsg, size);
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[localQID], size);
        return cEcNoError;
    }
}
Error_t LutCore_SendIpccSqMsg(uint32_t localQID, void* pData, uint32_t size)
{
    //TODO Hang up when out of resource, need to furthur design
    return LutCore_SendReqMsg(localQID, pData, size);
}
ATTR_ALWAYS_INLINE void LutCore_HandleFEIpcMsg(void)
{
    BEGIN_LUT_PERF_COUNTER();
    if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] > LUT_INTER_RSVD_MSG_CNT)
    {
        HalFwAvailBufAddr_t ipcLutInfo = {0};
        uint32_t msgCount = gLutMsgInfo.msgCnt[FMSG_POOL_FREE] - LUT_INTER_RSVD_MSG_CNT;
        // Proc New Cmd from Host
        uint32_t ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gLutIpccCqMgr[cBuffer2Lut_CqIoCmd], &ipcLutInfo, sizeof(IpcUpdtL2P_t), sizeof(IpcUpdtL2P_t) * msgCount);
        if (ipcByteCnt)
        {
            uint32_t buffCmdCnt, loopCount;
            IpcUpdtL2P_t *pIpcEntry = (IpcUpdtL2P_t *)ipcLutInfo.pBufAddr0;
            buffCmdCnt = loopCount = (ipcByteCnt / sizeof(IpcUpdtL2P_t));

            while (loopCount--)
            {
                IpcWriteEntry_t data;

                data.dw0 = pIpcEntry->data.dw0;

                if (data.opCode != cLutOpUpdateVac)
                {
                    LutMsg_t* pMsg = LutMsg_PopHead(FMSG_POOL_FREE);

                    ASSERT(pMsg != NULL);
                    // IPCC content should be 8 DW or less than 8 DW
                    // D_PRINTF("[LUT] IPCC opCode|%d\n", data.opCode);

                    if (data.opCode == cLutOpWrite)
                    {
                        Pba_t *pba = FTL_PBABUF(data.hostCmdId, 0, data.wdrCnt);

                        MEM_COPY((uint32_t *)pMsg, (uint32_t *)pIpcEntry, sizeof(uint32_t) * 2);
                        MEM_COPY((void *)pba, &pIpcEntry->PbaBuff[0], sizeof(Pba_t) * data.wdrCnt);
                        SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_PROC);
                    }
                    #if (TRIM_UNALIGN_ENABLE == TRUE)
                    else if (data.opCode == cLutOpTrimUnalign)
                    {
                        if (data.trimupdate)//L2P Update
                        {
                            if (data.wdrCnt > 1)
                            {
                                D_PRINTF("[Trim_L] CID|%3d Lut update wdr|%d trimdone|%d XXXX\n", data.hostCmdId, data.wdrCnt, pIpcEntry->dw[7] & 0x1);
                                ASSERT(0);
                            }
                            Pba_t *pba = FTL_PBABUF(data.hostCmdId, data.wdrCnt, 2);
                            MEM_COPY((uint32_t *)pMsg, (uint32_t *)pIpcEntry, sizeof(uint32_t) * 2);
                            MEM_COPY((void *)pba, &pIpcEntry->PbaBuff[0], sizeof(Pba_t));//4K
                            ((MsgUpdtL2P_t*)pMsg)->trimdone   = (pIpcEntry->dw[7] & 0x1);//trimdone
                            ((MsgUpdtL2P_t*)pMsg)->trimmsgidx = (pIpcEntry->dw[7] >> 1);//buffer msgidx
                            ((MsgUpdtL2P_t*)pMsg)->xferEntry.data.opCode = cLutOpWrite;//L2P Update
                            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d M.T|%3d Lut update trimdone|%d Laa|%X Pba[%d]=%X blk|0x%X\n", data.hostCmdId, ((MsgUpdtL2P_t*)pMsg)->trimmsgidx, (pIpcEntry->dw[7] & 0x1), ((MsgUpdtL2P_t*)pMsg)->xferEntry.laa, data.wdrCnt, pIpcEntry->PbaBuff[0], pba->paaL.ru));
                        }
                        else
                        {
                            MEM_COPY((uint32_t *)pMsg, (uint32_t *)pIpcEntry, sizeof(IpcUpdtL2P_t));
                        }
                    }
                    #endif
                    else
                    {
                        if (data.opCode == cLutOpTrim)
                        {
                            LUT_INC_MSG_COUNT(cLcMsgCountTrim);
                            //  D_PRINTF("[Trim] CID|%d\n", data.hostCmdId);
                        }
                        MEM_COPY((uint32_t *)pMsg, (uint32_t *)pIpcEntry, sizeof(IpcUpdtL2P_t));
                    }
                    LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t *)pMsg);
                }
                else
                {
                    LutMsg_t pUpdMsg;

                    MEM_COPY((uint32_t *)&pUpdMsg, (uint32_t *)pIpcEntry, sizeof(IpcUpdtL2P_t));

                    gLutProcMsgFuncTable[pUpdMsg.hdr.b.opCode].fptr((LutMsg_t *)&pUpdMsg);
                }
                HALLIPCC_NEXT_ENTRY(ipcLutInfo, IpcUpdtL2P_t, pIpcEntry);
            }
            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cBuffer2Lut_CqIoCmd], sizeof(IpcUpdtL2P_t) * buffCmdCnt);
            msgCount -= buffCmdCnt;
        }

        if (gFtlMsbEnable)
        {
            if (msgCount >= 2)
            {
                msgCount = msgCount >> 1;
                for (uint8_t index = 0; index < 2; index++)
                {
                    uint32_t queueID = cDa0Lut_CqL2pCmd + index;
                    uint32_t ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gLutIpccCqMgr[queueID], &ipcLutInfo, sizeof(IpcRwUpdtMSB_t), sizeof(IpcRwUpdtMSB_t) * msgCount);
                    if (ipcByteCnt)
                    {
                        IpcRwUpdtMSB_t *pEntry = (IpcRwUpdtMSB_t *)ipcLutInfo.pBufAddr0;
                        uint32_t totalCount, loopCount;
                        totalCount = loopCount = (ipcByteCnt / sizeof(IpcRwUpdtMSB_t));

                        while (loopCount--)
                        {
                            if (pEntry->opCode != cLutOpWrite)
                            {
                                MsgUpdtMSB_t *pMsg = (MsgUpdtMSB_t *)LutMsg_PopHead(FMSG_POOL_FREE);
                                MEM_COPY(&pMsg->xferEntry, pEntry, sizeof(IpcMsbCmdEntry_t));
                                LutMsg_PushTail(FMSG_POOL_WAIT_MSB_UPDATE, (LutMsg_t *)pMsg);
                            }
                            else
                            {
                                IpcUpdtFrag_t *pIpcEntry = (IpcUpdtFrag_t *)pEntry;
                                MsgUpdtL2P_t *pMsg = (MsgUpdtL2P_t *)LutMsg_PopHead(FMSG_POOL_FREE);
                                Pba_t *pba = FTL_PBABUF(pIpcEntry->hostCmdId, 0, 1);

                                MEM_COPY((uint32_t *)pMsg, (uint32_t *)pEntry, sizeof(uint32_t) * 2);
                                MEM_COPY((void *)pba, &pIpcEntry->PbaBuff[0], sizeof(Pba_t));
                                SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_PROC);
                                LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t *)pMsg);
                            }
                            HALLIPCC_NEXT_ENTRY(ipcLutInfo, IpcRwUpdtMSB_t, pEntry);
                        }
                        HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[queueID], ipcByteCnt);
                    }
                }
            }
        }
    }


#if (!CHK_FW_TYPE(FW_AGING))
    if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE])
    {
        for (uint8_t ipcidx = 0; ipcidx < 2; ipcidx++)
        {
            uint32_t queueID = cDa0Lut_CqIoCmd + ipcidx, ru;
            IpcReadUncInfo_t *pEntry = NULL;
            if ((pEntry = (IpcReadUncInfo_t*) HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[queueID], sizeof(IpcReadUncInfo_t))) != NULL)
            {
                ru = pEntry->ru;
                Debug_Log(cLogFtl, cLogAllLevels, ("[UNC ] SRU|0x%4X cnt|%d dec VAC\n", ru, pEntry->len));
                pEntry->pu = gNfInfo.numDie;

                FTL_DecreaseVac(ru, pEntry->len, FTL_VAC_TYPE_IPC_RUNC);

                gUncInfo.read += pEntry->len;
                HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[queueID], sizeof(IpcReadUncInfo_t));
            }
        }
    }
#endif
    //Proc New Cmd from Admin
    if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE])
    {
        void* pEntry = NULL;
        if((pEntry = HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[cAd2Lut_CqAdCmd], sizeof(IpcAdmMsg_t))) != NULL)
        {
            LutMsg_t* pAdmMsg = LutMsg_PopHead(FMSG_POOL_FREE);
            ASSERT(pAdmMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW
            Mrvl_MemCopy8U32((uint32_t*) pAdmMsg, (uint32_t*) pEntry);

            LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*) pAdmMsg);
            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cAd2Lut_CqAdCmd], sizeof(IpcAdmMsg_t));
        }
        else if((pEntry = HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[cHp2Lut_CqMiscDone], sizeof(MsgMisc_t))) != NULL)
        {
            MsgMisc_t* pMisc = (MsgMisc_t*)LutMsg_PopHead(FMSG_POOL_FREE);
            ASSERT(pMisc != NULL);
            // IPCC content should be 8 DW or less than 8 DW
            MEM_COPY((void*)pMisc, pEntry, sizeof(MsgMisc_t));
            LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*) pMisc);
            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cHp2Lut_CqMiscDone], sizeof(MsgMisc_t));
        }
        else if ((pEntry = HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[cExLut_CqSyncCmd], sizeof(MsgMisc_t))) != NULL)
        {
            LutMsg_t* pExtMsg = LutMsg_PopHead(FMSG_POOL_FREE);
            ASSERT(pExtMsg != NULL);
            // IPCC content should be 8 DW or less than 8 DW
            Mrvl_MemCopy8U32((uint32_t*) pExtMsg, (uint32_t*) pEntry);

            LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*) pExtMsg);
            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cExLut_CqSyncCmd], sizeof(IpcAdmMsg_t));
        }
    }

    #if (WORKLOADLOG_ENABLE == TRUE)
    uint32_t* pEntry = NULL;
    if((pEntry = HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[cEx2Lut_CqReqDone], sizeof(uint32_t))) != NULL)
    {
        WorkLoadLogFlush_ProcNand(WLL_WRITE_START, (uint32_t)gWLLInfo.wrBuf + ((*pEntry) * WLL_FLUSH_SIZE), WLL_NM_WRITE, NULL);
        HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cEx2Lut_CqReqDone], sizeof(uint32_t));
    }
    #endif

    STAGE_LUT_PERF_COUNTER(cLc_HandleFEIpcMsg);
}
#if (PLP_SERVICE_TEST)
IDS_CODE void LutCore_SporHandleFEIpcMsg(void)
{
    LutMsg_t* pMsg;
    // Only deal with cmd from Buffer and Data L2P when SPOR
    while((gLutMsgInfo.msgCnt[FMSG_POOL_FREE] > LUT_INTER_RSVD_MSG_CNT))
    {
        IpcUpdtL2P_t* pEntry = NULL;

        if((pEntry = HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[cBuffer2Lut_CqIoCmd], sizeof(IpcUpdtL2P_t)))!= NULL)
        {
            // IPCC content should be 8 DW or less than 8 DW
            IpcWriteEntry_t data;

            data.dw0 = pEntry->data.dw0;

            if (data.opCode != cLutOpUpdateVac)
            {
                pMsg = LutMsg_PopHead(FMSG_POOL_FREE);

                ASSERT(pMsg != NULL);
                // IPCC content should be 8 DW or less than 8 DW
                if (data.opCode == cLutOpWrite)
                {
                    Pba_t* pba = FTL_PBABUF(data.hostCmdId, 0, data.wdrCnt);
                    MEM_COPY((uint32_t*) pMsg, (uint32_t*) pEntry, sizeof(uint32_t) * 2);
                    MEM_COPY((void*)pba, &pEntry->PbaBuff[0], sizeof(Pba_t) * data.wdrCnt);
                    SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_PROC);

                }
                #if (TRIM_UNALIGN_ENABLE == TRUE)
                else if (data.opCode == cLutOpTrimUnalign)
                {
                    if (data.trimupdate)//L2P Update
                    {
                        if (data.wdrCnt > 1)
                        {
                            D_PRINTF("[Trim_L] CID|%3d Lut update wdr|%d trimdone|%d XXXX\n", data.hostCmdId, data.wdrCnt, pEntry->dw[7] & 0x1);
                            ASSERT(0);
                        }
                        Pba_t *pba = FTL_PBABUF(data.hostCmdId, data.wdrCnt, 2);
                        MEM_COPY((uint32_t *)pMsg, (uint32_t *)pEntry, sizeof(uint32_t) * 2);
                        MEM_COPY((void *)pba, &pEntry->PbaBuff[0], sizeof(Pba_t));//4K
                        ((MsgUpdtL2P_t*)pMsg)->trimdone   = (pEntry->dw[7] & 0x1);//trimdone
                        ((MsgUpdtL2P_t*)pMsg)->trimmsgidx = (pEntry->dw[7] >> 1);//buffer msgidx
                        ((MsgUpdtL2P_t*)pMsg)->xferEntry.data.opCode = cLutOpWrite;//L2P Update
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d Lut update trimdone|%d Laa|%X Pba[%d]=%X blk|0x%X\n", data.hostCmdId, (pEntry->dw[7] & 0x1), ((MsgUpdtL2P_t*)pMsg)->xferEntry.laa, data.wdrCnt, pEntry->PbaBuff[0], pba->paaL.ru));
                    }
                    else
                    {
                        MEM_COPY((uint32_t *)pMsg, (uint32_t *)pEntry, sizeof(IpcUpdtL2P_t));
                    }
                }
                #endif
                else
                {
                    if (data.opCode == cLutOpTrim)
                    {
                        LUT_INC_MSG_COUNT(cLcMsgCountTrim);
                        //  D_PRINTF("[Trim] CID|%d\n", data.hostCmdId);
                    }
                    MEM_COPY((uint32_t*) pMsg, (uint32_t*) pEntry, sizeof(IpcUpdtL2P_t));
                }
                LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*)pMsg);
            }
            else
            {
                LutMsg_t pUpdMsg;

                MEM_COPY((uint32_t*) &pUpdMsg, (uint32_t*) pEntry, sizeof(IpcUpdtL2P_t));

                gLutProcMsgFuncTable[pUpdMsg.hdr.b.opCode].fptr((LutMsg_t*)&pUpdMsg);
            }
            HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cBuffer2Lut_CqIoCmd], sizeof(IpcUpdtL2P_t));
        }
        if(pEntry == NULL) break;
    }
    if (gFtlMsbEnable)
    {
        uint8_t  ipcidx;
        uint8_t  noDataIpc    = 0;
        uint32_t cnt = 0;
        uint32_t daCmdCnt[2] = {0};
        // cnt = MIN(pServiceCnt, gLutMsgInfo.msgCnt[FMSG_POOL_FREE]);
        // cnt = gLutMsgInfo.msgCnt[FMSG_POOL_FREE];
        if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] > LUT_INTER_RSVD_MSG_CNT)
        {
            cnt = gLutMsgInfo.msgCnt[FMSG_POOL_FREE] - LUT_INTER_RSVD_MSG_CNT;
        }
        while (cnt)
        {
            IpcRwUpdtMSB_t *pEntry;
            for (ipcidx = 0; ipcidx < 2; ipcidx++)
            {
                uint32_t queueID = cDa0Lut_CqL2pCmd + ipcidx;
                if ((pEntry = (IpcRwUpdtMSB_t *)HALIPCC_POP_CQ_ENTRY(gLutIpccCqMgr[queueID], sizeof(IpcRwUpdtMSB_t))) != NULL)
                {
                    if (pEntry->opCode != cLutOpWrite)
                    {
                        MsgUpdtMSB_t *pMsg = (MsgUpdtMSB_t *)LutMsg_PopHead(FMSG_POOL_FREE);
                        uint32_t fragId, msb;
                        FtlFragPba4B_t oldPba, newPba;

                        MEM_COPY(&pMsg->xferEntry, pEntry, sizeof(IpcMsbCmdEntry_t));
                        LutMsg_PushTail(FMSG_POOL_WAIT_MSB_UPDATE, (LutMsg_t *)pMsg);
                    }
                    else
                    {
                        IpcUpdtFrag_t *pIpcEntry = (IpcUpdtFrag_t *)pEntry;
                        MsgUpdtL2P_t *pMsg = (MsgUpdtL2P_t *)LutMsg_PopHead(FMSG_POOL_FREE);
                        Pba_t *pba = FTL_PBABUF(pIpcEntry->hostCmdId, 0, 1);

                        MEM_COPY((uint32_t *)pMsg, (uint32_t *)pEntry, sizeof(uint32_t) * 2);
                        MEM_COPY((void *)pba, &pIpcEntry->PbaBuff[0], sizeof(Pba_t));
                        SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_PROC);
                        LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t *)pMsg);
                    }
                    daCmdCnt[ipcidx]++;
                    cnt--;
                    // HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[queueID], sizeof(IpcRwUpdtMSB_t));
                }
                else if (cnt == 0) break;
                else noDataIpc++;
            }
            if (noDataIpc > 2) break;
        }
        for (ipcidx = 0; ipcidx < 2; ipcidx++)
        {
            if (daCmdCnt[ipcidx])
            {
                uint32_t queueID = cDa0Lut_CqL2pCmd + ipcidx;
                HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[queueID], sizeof(IpcRwUpdtMSB_t) * daCmdCnt[ipcidx]);
            }
        }
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Ftl Core Receive IPCC Msg Function

    @param[in]  localQID                Ipc User queue ID
    @param[in]  pMsg                    pointer to the entry structure
    @param[in]  size                    entry size in Byte

    @return     Error_t
**/
//-----------------------------------------------------------------------------

LutMsg_t* LutCore_ReceiveMsg(uint32_t localQID, uint32_t size)
{
    void*     pEntry = NULL;
    LutMsg_t* pMsg;
    uint32_t* pBuffer;
    uint32_t* pIpccBuffer;

    pEntry = HalIpcc_PopConsumerQueueEntry(gLutIpccCqMgr[localQID], size);

    if (pEntry == NULL)
    {
        return NULL;
    }
    else
    {
        if (gLutMsgInfo.msgCnt[FMSG_POOL_FREE])
        {
            uint32_t dWordIdx = 0;
            pMsg = LutMsg_PopHead(FMSG_POOL_FREE);
            pBuffer = (uint32_t*) pMsg;
            pIpccBuffer = (uint32_t*) pEntry;
            while (dWordIdx < (size / 4))
            {
                Mrvl_MemCopy4U32((uint32_t*) &pBuffer[dWordIdx], (uint32_t*) &pIpccBuffer[dWordIdx]);
                dWordIdx += 4;
            }
            HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[localQID], size);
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
DRAM_CODE void LutCore_DumpAllQueue(void)
{
    uint32_t idx;
    uint32_t ptrIfEnPtr;

    D_PRINTF("\n[FTL ] Dump IPCC Info\n");

    D_PRINTF("==SQ\n");
    for (idx = 0; idx < cLutNumberOfSqId; idx++)
    {
        ptrIfEnPtr = gLutIpccSqMgr[idx]->queueMgr.sq.enPtrPost == 1? gLutIpccSqMgr[idx]->queueMgr.sq.ptrPost1.rdPtr : *(gLutIpccSqMgr[idx]->queueMgr.sq.noPtrPost.pHwRdPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Unused|%X\n"
            , idx
            , lutSqMapping[idx]
            , gLutIpccSqMgr[idx]
            , gLutIpccSqMgr[idx]->queueMgr.sq.queueSize
            , ptrIfEnPtr,gLutIpccSqMgr[idx]->queueMgr.sq.fwWrPtr
            , HalIpcc_GetProducerQueueAvailableSize(gLutIpccSqMgr[idx]));
    }

    D_PRINTF("==CQ\n");
    for (idx = 0; idx < cLutNumberOfCqId; idx++)
    {
        ptrIfEnPtr = gLutIpccCqMgr[idx]->queueMgr.cq.enPtrPost == 1? gLutIpccCqMgr[idx]->queueMgr.cq.ptrPost1.wrPtr : *(gLutIpccCqMgr[idx]->queueMgr.cq.noPtrPost.pHwWrPtr);

        D_PRINTF("%03d HWID|%03d Base|%X QSize|%X RPtr|%X WPtr|%X Used|%X\n"
            , idx
            , lutCqMapping[idx]
            , gLutIpccCqMgr[idx]
            , gLutIpccCqMgr[idx]->queueMgr.cq.queueSize
            , gLutIpccCqMgr[idx]->queueMgr.cq.fwRdPtr
            , ptrIfEnPtr
            , HalIpcc_GetConsumerQueueAvailableSize(gLutIpccCqMgr[idx]));
    }
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
