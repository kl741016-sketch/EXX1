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
//! @file FclMgr.c
//! @brief Source file for FCL Manager.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_ITCM
#include "FclMgr.h"
#include "Media.h"
#include "HalTimer.h"
#include "FclLibEcu.h"
#include "FclLibDsm.h"
#include "HalFct.h"
#include "HalIrqGic.h"
#include "Debug.h"
#include "FclFio.h"
#include "Cpu.h"
#if (LOADER  == DISABLE)
#include "MediaIpc.h"
#endif
#include "Fio.h"
#include "MediaSsdMgr.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#if ((MEDIA_READRETRY == TRUE))
#include "ReadRetry.h"
#endif

#if ((LOADER == DISABLE) && (MEDIA_DRR_ENABLE == TRUE))
#include "DRR.h"
#endif

#if (MEDIA_TRACELOG == TRUE)
#include "Media.h"
#include "TraceLogRecord.h"
#endif

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
/// @brief IRQ ID definition
#define ECU_IRQ_ID                              (cFctEcuIntN)
#define CQP_IRQ_ID                              (cIrqFctCq0 + _CORE_)
#define ACQP_IRQ_ID                             (cIrqFCTArq0 + _CORE_)
#define CQP_IRQ_TARGET_CORE                     (_CORE_)
#define CQP_IRQ_PACK_ID                         (CQP_IRQ_TARGET_CORE)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

static void HandleReadTrackFailure(FclCmd_t* pFclCmd);
static void HandleWriteTrackFailure(FclCmd_t* pFclCmd);
static void HandleEraseTrackFailure(FclCmd_t* pFclCmd);
static void EraseCompletionHandler(FclCmd_t* pFclCmd, uint32_t status);
static void WriteCompletionHandler(FclCmd_t* pFclCmd, uint32_t status);
static void ReadCompletionHandler(FclCmd_t* pFclCmd, uint32_t status);
static void ParseNfidJobStatusMessageOfSyncErr(uint32_t erc, DsmErrorEntry_t* pError);
static void FclErrorQueueIntrHandler(void);
static void FclCqPackIntrHandler(void);
static void FclAcqPackIntrHandler(void);
static void FclEcuIntrHandler(void);
static void FclAcqIntrHandler(void);
static void FclAuxQueueHandler(FclCmd_t* pFclCmd);
static bool ActiveHostCmdNeedAborted(uint32_t *pAbortHostCmdBitmap);
static void FclHandleTrkStatus(void* pData, FclCmd_t* pFclCmd);
static inline void CheckRaidBctCpuAccessDone(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
static FclCmdMgr_t gFclCmdMgr;

extern MediaAbortMgr_t gMediaAbortMgr;
#if (LOADER  == DISABLE)
extern HalFwQueueMgr64B_t* gBeIpccSqMgr[cBeIpcNumberOfSq];
#endif
#if (MEDIA_DRR_ENABLE == FALSE)
extern JobScheduler_t* gJobScheduler;
#endif
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Initialize FCL command and Media contex

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Fcl_Init(void)
{
    DsmErrorEntry_t* pNode;
    uint16_t         idx = 0;

    #if (LOADER == DISABLE)
    pNode = (DsmErrorEntry_t*)DDR_AllocBuffer("Init Error Queue", (MAX_FCT_ERROR_NUM * MAX_NUM_OF_FCL_CMD * sizeof(DsmErrorEntry_t)), 8);
    #else
    pNode = (DsmErrorEntry_t*)MEM_AllocSids((MAX_FCT_ERROR_NUM * MAX_NUM_OF_FCL_CMD * sizeof(DsmErrorEntry_t)), 8);
    #endif
    MEM_CLR(pNode, ALIGN_CEIL((MAX_FCT_ERROR_NUM * MAX_NUM_OF_FCL_CMD * sizeof(DsmErrorEntry_t)), 8));

    Debug_Log(cLogMediaState, cLogInfo, ("[FCL ] Error Queue Size %x @ %x\n", (MAX_FCT_ERROR_NUM * MAX_NUM_OF_FCL_CMD * sizeof(DsmErrorEntry_t)), pNode));

    do
    {
        MEM_CLR(&gFcl.fclCmd[idx], sizeof(FclCmd_t));
        gFcl.fclCmd[idx].index = idx;

        MEM_CLR(&gFcl.mediaCtx[idx], sizeof(MediaCtx_t));
        gFcl.mediaCtx[idx].status = cIoStateInvalid;
        gFcl.mediaCtx[idx].abortStatus = cDsmAbortSttEnd;

        gFcl.fclCmd[idx].pMediaCtx = &gFcl.mediaCtx[idx];
        gFcl.fclCmd[idx].attributes.bits.trackId = idx + (_CORE_ * MAX_NUM_OF_FCL_CMD);

        gFcl.fclCmd[idx].hwErrorContent = pNode;
        gFcl.fclCmd[idx].hwErrorCount   = 0;

        MEM_SET((void *)&gFcl.fclCmd[idx].genericData[0],0xFF, sizeof(gFcl.fclCmd[idx].genericData));
        idx++;
        pNode += MAX_FCT_ERROR_NUM;
    }
    while (idx < MAX_NUM_OF_FCL_CMD);

    // Init global variables
    gFclCmdMgr.fclCmdInUsedGroup = U32_ALL_BIT_SET; // 0 - valid, 1 - group full
    BIT_CLR(gFclCmdMgr.fclCmdInUsedGroup, BIT(MAX_NUM_OF_FCL_CMD >> 5) - 1);
    MEM_CLR(&gFclCmdMgr.fclCmdInUsedBitmap[0], (MAX_NUM_OF_FCL_CMD >> 5) * sizeof(uint32_t)); // 0 - valid, 1 - in used
    MEM_CLR((void *)&gFcl.adminPendingInfo, sizeof(MediaAdminPendInfo_t));
}

//-----------------------------------------------------------------------------
/**
    @brief Get FCL command

    @param[in]  void

    @return     pFclCmd                  Pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE FclCmd_t* Fcl_GetFclCmd(void)
{
    uint32_t index = 0;
    uint32_t gpIndex = 0;
    FclCmd_t* pFclCmd = NULL;

    if (gFclCmdMgr.fclCmdInUsedGroup != U32_ALL_BIT_SET)
    {
        gpIndex = 31 - __clz(~gFclCmdMgr.fclCmdInUsedGroup);
        index   = 31 - __clz(~gFclCmdMgr.fclCmdInUsedBitmap[gpIndex]);

        pFclCmd = (FclCmd_t*)&gFcl.fclCmd[gpIndex * 32 + index];
        BIT_SET(gFclCmdMgr.fclCmdInUsedBitmap[gpIndex], BIT(index));

        if (gFclCmdMgr.fclCmdInUsedBitmap[gpIndex] == U32_ALL_BIT_SET)
        {
            BIT_SET(gFclCmdMgr.fclCmdInUsedGroup, BIT(gpIndex));
        }

        gFclCmdUsedCnt++;
        pFclCmd->pMediaCtx->status = cIoStateProcess;
    }
    else
    {
        Debug_Log(cLogMedia, cLogDebug, ("Get FCL Command Fail!\n"));
    }

    return pFclCmd;
}

//-----------------------------------------------------------------------------
/**
    @brief Release FCL command

    @param[in]  void

    @return     pFclCmd                  Pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Fcl_ReleaseFclCmd(FclCmd_t* pFclCmd)
{
    uint32_t bitmapBaseAddr = (uint32_t)&gFclCmdMgr.fclCmdInUsedBitmap[0];

    BA_CLR_U32_L2M((uint32_t*)bitmapBaseAddr, pFclCmd->index);
    BIT_CLR(gFclCmdMgr.fclCmdInUsedGroup, BIT(pFclCmd->index >> 5));

    MEM_CLR(pFclCmd->pMediaCtx, sizeof(MediaCtx_t));

    pFclCmd->pMediaCtx->abortStatus = cDsmAbortSttEnd;
    pFclCmd->pMediaCtx->status = cIoStateInvalid;
    pFclCmd->hwErrorCount = 0;

    gFclCmdUsedCnt--;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief fill the pending buffer list
    @param[in] buffer    buffer address
    @param[in] auCount   transfer au count
    @param[in] pFclCmd   Pointer to the availabe FCL command

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Fcl_FillBufferPendingList(uint64_t buffer, uint32_t auCount, FclCmd_t const* pFclCmd)
{
    // ASSERT(pFclCmd->pMediaCtx->ioOpCode < cErase);

    uint32_t dataSizePerAu = gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize;

    if (pFclCmd->pMediaCtx->MMH == cMMHLinkList)
    {
        dataSizePerAu += gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize;
        // Debug_Log(cLogSpor, cLogDebug, ("dataSizePerAu|%d buffer|%x.%x\n", dataSizePerAu, U64_TO_U32_H(buffer), U64_TO_U32_L(buffer)));
        // Debug_Log(cLogSpor, cLogDebug, ("ecu|%x mea|%x\n", gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize, gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize));
        // Debug_Log(cLogSpor, cLogDebug, ("dataFormat|%x ecuFmtHlbuSize|%x mediaMetadataSize|%x\n",
        //     pFclCmd->pMediaCtx->dataFormat,
        //     gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].ecuFmtHlbuSize,
        //     gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize ));
        // Debug_Log(cLogSpor, cLogDebug, ("Op|%x CpuId|%x CmdIdx|%x\n", \
        // ((FioJob_t*)(pFclCmd->jobIdx))->reqHdr.op, ((FioJob_t*)(pFclCmd->jobIdx))->reqHdr.cpuId, ((FioJob_t*)(pFclCmd->jobIdx))->sq.cmdIdx));
    }

    gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList = buffer;
    gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].endAddrBufferList   = buffer + auCount * dataSizePerAu;

    // D_PRINTF("Ftl: fill pending buffer list OP|%d AuSize|%d sAddr:0x%X%X, eAddr:0x%X%X, count:%X\n",pFclCmd->pMediaCtx->ioOpCode, dataSizePerAu, U64_TO_U32_H(buffer), U64_TO_U32_L(buffer),
    // U64_TO_U32_H(gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].endAddrBufferList), U64_TO_U32_L(gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].endAddrBufferList), auCount);
    // Debug_DumpMemU32((uint32_t)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList, sizeof(SparseBufferList_t)*auCount);
}

//-----------------------------------------------------------------------------
/**
    @brief FCL will check if there is new entry in the Track Completion Queue which
    is posted by HW, if yes, then call the registered callback function to handle it,
    otherwise, return NULL.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
#if (LOADER  != DISABLE)
ATTR_ALWAYS_INLINE uint8_t Fcl_HandleIoCmdCompletion(void)
{
    FclErrorQueueIntrHandler();

    uint32_t fclCmdIdx;
    FclCmd_t* pFclCmd = NULL;
    DsmTrackCompletionEntry_t* pCompletion = (DsmTrackCompletionEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);

    if (pCompletion == NULL)
    {
        // D_PRINTF("NULL\n");
        return false;
    }

    fclCmdIdx = pCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
    pFclCmd   = &gFcl.fclCmd[fclCmdIdx];

    FclHandleTrkStatus(pCompletion, pFclCmd);

    if (pFclCmd->pCmpHandler != NULL)
    {
        FioJob_t* pJob = NULL;
        pJob = (FioJob_t*)pFclCmd->jobIdx;
        gActiveDie[pJob->reqHdr.die]--;
        gFioJobInfo->jobDoneCnt++;

        pFclCmd->pCmpHandler(pFclCmd);
    }

    HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);
    return true;
}
#else
ATTR_ALWAYS_INLINE uint8_t Fcl_HandleIoCmdCompletion(void)
{
    uint32_t fclCmdIdx;
    FclCmd_t* pFclCmd = NULL;
    DsmTrackCompletionEntry_t *pCompletion;
    uint32_t doneCmdCnt = 0;

    // while ((pCompletion = (DsmTrackCompletionEntry_t *)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4)) != NULL)
    while ((pCompletion = (DsmTrackCompletionEntry_t *)HALDSM_POP_CQ_ENTRY(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4)) != NULL)
    {
        fclCmdIdx = pCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
        pFclCmd = &gFcl.fclCmd[fclCmdIdx];

        FclHandleTrkStatus(pCompletion, pFclCmd);

        doneCmdCnt++;
        if (NULL != pFclCmd->pCmpHandler)
        {
            FioJob_t *pJob = NULL;
            uint32_t opCode, die;
            pJob = (FioJob_t *)pFclCmd->jobIdx;
            opCode = pJob->reqHdr.op;
            die = pJob->reqHdr.die;

            gActiveDie[die]--;
            gFioJobInfo->jobDoneCnt++;

            #if ((LOADER == DISABLE) && (MEDIA_TRACK_JOB_TIME))
            gMediaTime[pJob->fid].time  = HalCpu_ReadPerformanceCounter() - gMediaTime[pJob->fid].tick;
            #endif

            #if (MEDIA_ERROR_INJECTION_EW_ENABLE == TRUE)
            if (opCode == cReqMediaWrite)
            {
                SRAND(HalTimer_ReadGlobalTimerTick());
                if (((uint32_t)RAND() % smEJFreq) == 0)
                {
                    pFclCmd->pMediaCtx->status = cIoStateFail;
                    do
                    {
                        SRAND(HalTimer_ReadGlobalTimerTick());
                        pFclCmd->pMediaCtx->planeStatus = ((uint32_t)RAND()) & NAND_PLANE_STATUS_MASK;
                        #if (VPINFO_ENABLE)
                        pFclCmd->pMediaCtx->planeStatus &= pFclCmd->pMediaCtx->u.l2p.fields.plBmp;
                        #endif
                    } while (pFclCmd->pMediaCtx->planeStatus == 0);

                    D_PRINTF("[W] \033[7;31mFail\033[m ErrInJ FID%1d[%3d] Tid|%4X xlcM|%2X flowCtrl|%2X [%2d.%d.%d.%d.%4X.%3X] RAID[%2x.%2x.%4x] Sts.plSts|%2x.%2x\n",
                            HalCpu_GetCoreId(), pJob->fid,
                            pFclCmd->attributes.bits.trackId,
                            pFclCmd->pMediaCtx->xlcMode,
                            pFclCmd->pMediaCtx->flowCtrl,
                            pFclCmd->pMediaCtx->u.l2p.fields.channel,
                            pFclCmd->pMediaCtx->u.l2p.fields.ce,
                            pFclCmd->pMediaCtx->u.l2p.fields.lun,
                            pFclCmd->pMediaCtx->u.l2p.fields.plane,
                            pFclCmd->pMediaCtx->u.l2p.fields.block,
                            pFclCmd->pMediaCtx->u.l2p.fields.page,
                            pFclCmd->pMediaCtx->raidInfo.rim,
                            pFclCmd->pMediaCtx->raidInfo.raidCmd,
                            pFclCmd->pMediaCtx->raidInfo.startRaidId,
                            pFclCmd->pMediaCtx->status,
                            pFclCmd->pMediaCtx->planeStatus);
                }
            }

            if (opCode == cReqMediaErase)
            {
                SRAND(HalTimer_ReadGlobalTimerTick());
                if (((uint32_t)RAND() % (smEJFreq & 0xFF)) == 0)
                {
                    pFclCmd->pMediaCtx->status = cIoStateFail;
                    do
                    {
                        SRAND(HalTimer_ReadGlobalTimerTick());
                        pFclCmd->pMediaCtx->planeStatus = ((uint32_t)RAND()) & NAND_PLANE_STATUS_MASK;
                        #if (VPINFO_ENABLE)
                        pFclCmd->pMediaCtx->planeStatus &= pFclCmd->pMediaCtx->u.l2p.fields.plBmp;
                        #endif
                    } while (pFclCmd->pMediaCtx->planeStatus == 0);

                    D_PRINTF("[E] \033[7;31mFail\033[m ErrInJ Tid|%4X xlcM|%2X [%2d.%d.%d.%d.%4X.%3X]  Sts.plSts|%2x.%2x\n",
                             pFclCmd->attributes.bits.trackId,
                             pFclCmd->pMediaCtx->xlcMode,
                             pFclCmd->pMediaCtx->u.l2p.fields.channel,
                             pFclCmd->pMediaCtx->u.l2p.fields.ce,
                             pFclCmd->pMediaCtx->u.l2p.fields.lun,
                             pFclCmd->pMediaCtx->u.l2p.fields.plane,
                             pFclCmd->pMediaCtx->u.l2p.fields.block,
                             pFclCmd->pMediaCtx->u.l2p.fields.page,
                             pFclCmd->pMediaCtx->status,
                             pFclCmd->pMediaCtx->planeStatus);
                }
            }
            #endif

            pFclCmd->pCmpHandler(pFclCmd);

            die = die / (BE_CPU_NUM);
            #if (LOADER == DISABLE)
            #if (MEDIA_DRR_ENABLE == TRUE)
            //uint32_t die = pJob->reqHdr.die / (SCHED_BE_CPU_NUM);
            uint32_t lowerDmnIdx = gLowerDomainIdx[die];

            extern uint8_t *gProgErasePushed;
            extern uint8_t* gInternalReadPushed;

            if (opCode > cReqMediaCmdTypeReadEnd)
            {
                gProgErasePushed[die]--;
            }
            else if (opCode >= cReqMediaReadLowPriority)
            {
                gInternalReadPushed[die]--;
            }

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT] && (pJob->reqHdr.die == gFioJobInfo->head[FIO_JOB_POOL_URGENT]->reqHdr.die))
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);
                if ((gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD) || (Media_IssueJob(pJob)))
                {
                    FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                }
            }
            else if (lowerDmnIdx != DRR_DOMAIN_COUNT)
            {
                //if (gProgErasePushed[die] && lowerDmnIdx == DRR_DOMAIN_0)
                if ((gProgErasePushed[die] || gInternalReadPushed[die]) && lowerDmnIdx == DRR_DOMAIN_0)
                {
                    /* One Program/Erase in FCT, pick Read job from domain0/1/2/3 */
                    //if ((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op <= cReqMediaCmdTypeReadEnd)
                    if ((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op < cReqMediaReadLowPriority)
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else if (((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op <= cReqMediaCmdTypeReadEnd) && (gInternalReadPushed[die] < MAX_FCT_INTERNAL_READ_CNT))
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else if (((gpDrrDieDomainInfo[die].head[lowerDmnIdx])->reqHdr.op > cReqMediaCmdTypeReadEnd) && (gProgErasePushed[die] < MAX_FCT_PROGRAM_ERASE_CNT))
                    {
                        Drr_IssueDomainJob(die);
                    }
                    else
                    {
                        uint32_t lowestVT = DWORD_MASK;
                        lowerDmnIdx = DRR_DOMAIN_COUNT;

                        for (uint32_t dmnIdx = DRR_DOMAIN_1; dmnIdx <= DRR_DOMAIN_3; dmnIdx++)
                        {
                            if (gpDrrDieDomainInfo[die].jobCnt[dmnIdx])
                            {
                                if (gpDrrDieDomainInfo[die].vt[dmnIdx] < lowestVT)
                                {
                                    lowestVT = gpDrrDieDomainInfo[die].vt[dmnIdx];
                                    lowerDmnIdx = dmnIdx;
                                }
                            }
                        }

                        if (lowerDmnIdx != DRR_DOMAIN_COUNT)
                        {
                            gLowerDomainIdx[die] = lowerDmnIdx;
                            Drr_IssueDomainJob(die);
                        }
                    }
                }
                else
                {
                    if (gpDrrDieDomainInfo[die].jobCnt[lowerDmnIdx])
                    {
                        Drr_IssueDomainJob(die);
                    }
                }
            }
            #else
            uint32_t queue = cSchedulerQueueCnt;
            gJobScheduler[die].fctTotalCnt--;

            if (opCode > cReqMediaCmdTypeReadEnd)
            {
                gJobScheduler[die].fctWriteEraseCnt--;
            }
            else if (opCode >= cReqMediaReadLowPriority)
            {
                gJobScheduler[die].fctLowPriCnt--;
            }
            else
            {
                gJobScheduler[die].fctHighCompleteCnt++;
            }

            if ((gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT]) && (gFclCmdUsedCnt < MAX_NUM_OF_FCL_CMD))
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);
                if (Media_IssueJob(pJob))
                {
                    FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                }
            }

            if (gFclCmdUsedCnt < MAX_NUM_OF_FCL_CMD)
            {
                if ((gJobScheduler[die].fctHighCompleteCnt < FCT_READ_HIGH_PRIORITY_CNT) && (gJobScheduler[die].queueInfo.queueCnt[cReadHigh]))
                {
                    queue = cReadHigh;
                }
                else
                {
                    if ((gJobScheduler[die].fctWriteEraseCnt < MAX_FCT_PROGRAM_ERASE_CNT) && (gJobScheduler[die].queueInfo.queueCnt[cWriteErase]))
                    {
                        queue = cWriteErase;
                    }
                    else if ((gJobScheduler[die].fctLowPriCnt < MAX_FCT_INTERNAL_READ_CNT) && (gJobScheduler[die].queueInfo.queueCnt[cReadLow]))
                    {
                        queue = cReadLow;
                    }
                    else if (gJobScheduler[die].queueInfo.queueCnt[cReadHigh])
                    {
                        queue = cReadHigh;
                    }
                    gJobScheduler[die].fctHighCompleteCnt = 0;
                }

                if (queue != cSchedulerQueueCnt)
                {
                    pJob = Scheduler_PopJob(die, queue);

                    if (Media_IssueJob(pJob))
                    {
                        if (gJobScheduler[die].fctTotalCnt == 0)
                        {
                            Fio_PushJob(FIO_JOB_POOL_URGENT, pJob);
                        }
                        else
                        {
                            Scheduler_PushJobHead(die, queue, pJob);
                        }
                    }
                }
            }
            #endif
            #endif
        }
    }

    if (doneCmdCnt) HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, (sizeof(DsmTrackCompletionEntry_t) / 4) * doneCmdCnt);
    return FALSE;
}
#endif
//-----------------------------------------------------------------------------
/**
    @brief Check completion for Application

    @param[in]  void

    @return     Pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
FclCmd_t* Fcl_CheckCompletion(void)
{
    uint32_t fclCmdIdx;
    uint32_t trackStatus;
    FclCmd_t* pFclCmd = NULL;
    DsmTrackCompletionEntry_t* pCompletion = (DsmTrackCompletionEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);

    if (pCompletion == NULL)
    {
        return NULL;
    }

    trackStatus = pCompletion->field.TRK_STATUS;
    fclCmdIdx = pCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
    pFclCmd = &gFcl.fclCmd[fclCmdIdx];
    HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pTrkCmplQueue, sizeof(DsmTrackCompletionEntry_t) / 4);

    if ((trackStatus & BIT(0)) == cDsmTrackSuccess)
    {
        Debug_Log(cLogMedia, cLogDebug, ("Track Success! FclCmdId=0x%X nandOp =%xh\n", fclCmdIdx,pFclCmd->nandOp));
        if (pFclCmd->pMediaCtx->ioOpCode == cIoRead)
        {
            pFclCmd->pMediaCtx->status = cIoStatePass;
        }
        else if (pFclCmd->pMediaCtx->ioOpCode == cIoWrite)
        {
            pFclCmd->pMediaCtx->status = cIoStatePass;
        }
        else if (pFclCmd->pMediaCtx->ioOpCode == cErase)
        {
            pFclCmd->pMediaCtx->status = cIoStatePass;
        }
        else
        {
            Debug_Log(cLogMedia, cLogInfo, ("Invalid IO OpCode=0x%X\n", pFclCmd->pMediaCtx->ioOpCode));
        }
    }
    else
    {
        Debug_Log(cLogMedia, cLogDebug, ("Track Error! FclCmdId=0x%X\n", fclCmdIdx));
        #if (LOADER == ENABLE)
        FclErrorQueueIntrHandler();
        #endif
        if (pFclCmd->pMediaCtx->ioOpCode == cErase)
        {
            HandleEraseTrackFailure(pFclCmd);
        }
        else if (pFclCmd->pMediaCtx->ioOpCode == cIoWrite)
        {
            HandleWriteTrackFailure(pFclCmd);
        }
        else if (pFclCmd->pMediaCtx->ioOpCode == cIoRead)
        {
            HandleReadTrackFailure(pFclCmd);
        }
        else
        {
            ASSERT(FALSE);
        }
    }

    if (pFclCmd->pMediaCtx->notiQueueEnable)
    {
        Fcl_NotiQueueIntrHandler();
    }

    if (pFclCmd->pMediaCtx->MMH == cMMHAuxQueue)
    {
        FclAuxQueueHandler(pFclCmd);
    }

    //D_PRINTF("Fcl_CheckCompletion st:0x%4x ioOpCode:%d ssdCnt:%d\n",trackStatus,pFclCmd->pMediaCtx->ioOpCode,pFclCmd->pMediaCtx->ssdCnt);
    return pFclCmd;
}

//-----------------------------------------------------------------------------
/**
    @brief FCL - Wait until any completion happens for Application.\n

    @param[in] none

    @return Pointer to the availabe FCL command
**/
//-----------------------------------------------------------------------------
FclCmd_t* Fcl_WaitCompletion(void)
{
    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    FclCmd_t *pFclCmd = NULL;

    do
    {
        if (HalTimer_GetElapsedTimeUsec(lastTick) > FCL_CMD_TIMEOUT_IN_US)
        {
            Debug_Log(cLogMedia, cLogInfo, ("FCL_CMD_TIMEOUT_IN_US\n"));
            return NULL;
        }
        //Fcl_NotiQueueIntrHandler();
        pFclCmd = Fcl_CheckCompletion();
        if (pFclCmd != NULL)
        {
            break;
        }
    }
    while (TRUE);
    return pFclCmd;
}

//-----------------------------------------------------------------------------
/**
 * @brief Detect all notification information that returned from FCT. This is mainly used for
 * erase page detection. The SOC bug that requires that we need to check all aus that reported
 * the erased page.
 *
 * @param[in] void
 *
 * @return void
 */
//-----------------------------------------------------------------------------
void Fcl_FetchAllNotification(void)
{
    DsmNotiEntry_t* pNoti = NULL;

    do
    {
        pNoti = (DsmNotiEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pNotiQueue, sizeof(DsmNotiEntry_t)/4);
        if (pNoti != NULL)
        {
            Debug_Log(cLogMedia, cLogDebug, ("The Notification Queue Interrupt is triggered!\n"));
            uint32_t trkId;
            uint32_t descId;
            uint32_t fclCmdIdx;
            FclCmd_t* pFclCmd = NULL;

            HalDsm_GetTrkIdAndDescId(pNoti->dw0.DCMD_ID, &trkId, &descId);
            fclCmdIdx = trkId - (_CORE_ * MAX_NUM_OF_FCL_CMD);
            pFclCmd = &gFcl.fclCmd[fclCmdIdx];

            //ECU  Data Transfer Done NOTI_CODE
            //Debug_Log(cLogMedia, cLogInfo, ("DW0= %x, DW1= %x, DW2= %x NOTI_CODE= %x \n",pNoti->dw0, pNoti->dw1,pNoti->dw1.common.NOTI_CODE));
            if(pNoti->dw1.common.NOTI_CODE == FCT_NOTI_CODE_ECU_DATA_XFER_DONE)
            {
                if (pFclCmd->pMediaCtx->programDone == TRUE)
                {
                    Fcl_ReleaseFclCmd(pFclCmd);
                }
                else
                {
                    pFclCmd->pMediaCtx->programDone = TRUE;
                }
            }
            if(pNoti->dw1.common.NOTI_CODE == FCT_NOTI_CODE_ECU_AU_DEC_STT)
            {
                if(!pNoti->dw1.auDecStt.EOL)
                {
                    pFclCmd->pMediaCtx->errBitCorCount = (pNoti->dw2to3.auDecStt.ASSERT_ERR_CNT + pNoti->dw2to3.auDecStt.DE_ASSERT_ERR_CNT);
                }
                /*if(pNoti->dw1.auDecStt.EP == 1)
                {
                    if (pFclCmd && ((EpdAttributes_t*)(&pFclCmd->l2pLutIndex))->epdCmd)
                    {
                        pFclCmd->l2pLutIndex |= (1 << pNoti->dw1.auDecStt.AU_ID);
                        Debug_Log(cLogMedia, cLogInfo, ("Erase page detect in notification queue ch:0x%x ce:0x%x lun:0x%x,auid:0x%x ,DCMID:0x%x, epdbitmap:0x%x\n",pNoti->dw0.CH_ID,pNoti->dw0.DEV_ID,pNoti->dw0.LUN_ID,pNoti->dw1.auDecStt.AU_ID,pNoti->dw0.DCMD_ID,pFclCmd->l2pLutIndex));
                    }
                }*/
            }
            //The interrupt is automatically cleared when the firmware updates the read pointer of the queue.
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pNotiQueue, sizeof(DsmNotiEntry_t)/4);
        }
    }
    while (pNoti != NULL);
}

//-----------------------------------------------------------------------------
/**
    @brief Detect the Notification information that returned from FCT, co-work
    with the Interrupt of the Notification Queue.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Fcl_NotiQueueIntrHandler(void)
{
    uint32_t threshold = 8;  // For 2 Planes
    DsmNotiEntry_t* pNoti = NULL;

    uint16_t AUID = 0, plane = 0, page = 0,die;
    uint32_t eccTblIdx = 0;

    do
    {
        pNoti = (DsmNotiEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pNotiQueue, sizeof(DsmNotiEntry_t) / 4);
        if (pNoti != NULL)
        {
            Debug_Log(cLogMedia, cLogDebug, ("The Notification Queue Interrupt is triggered!\n"));
            uint32_t trkId;
            uint32_t descId;
            uint32_t fclCmdIdx;
            FclCmd_t* pFclCmd = NULL;

            HalDsm_GetTrkIdAndDescId(pNoti->dw0.DCMD_ID, &trkId, &descId);
            fclCmdIdx = trkId - (_CORE_ * MAX_NUM_OF_FCL_CMD);
            pFclCmd = &gFcl.fclCmd[fclCmdIdx];

            //ECU  Data Transfer Done NOTI_CODE
            // Debug_Log(cLogMedia, cLogInfo, ("DW0= 0x%X, DW1= 0x%X, NOTI_CODE= 0x%X\n", pNoti->dw0, pNoti->dw1, pNoti->dw1.common.NOTI_CODE));
            // Debug_Log(cLogMedia, cLogInfo, ("DW2= 0x%X, DW3= 0x%X\n", pNoti->dw2to3.auDecStt, pNoti->dw2to3.auDecStt.ROW_ADDR));
            // Debug_Log(cLogMedia, cLogInfo, ("DE_ASSERT_ERR_CNT = 0x%X, ASSERT_ERR_CNT = 0x%X\n", pNoti->dw2to3.auDecStt.DE_ASSERT_ERR_CNT, pNoti->dw2to3.auDecStt.ASSERT_ERR_CNT));

            if (pNoti->dw1.common.NOTI_CODE == FCT_NOTI_CODE_ECU_DATA_XFER_DONE)
            {
                if (pFclCmd->pMediaCtx->programDone == TRUE)
                {
                    Fcl_ReleaseFclCmd(pFclCmd);
                }
                else
                {
                    pFclCmd->pMediaCtx->programDone = TRUE;
                }
            }
            if(pNoti->dw1.common.NOTI_CODE == FCT_NOTI_CODE_ECU_AU_DEC_STT)
            {
                if(!pNoti->dw1.auDecStt.EOL)
                {
                    pFclCmd->pMediaCtx->errBitCorCount = (pNoti->dw2to3.auDecStt.ASSERT_ERR_CNT + pNoti->dw2to3.auDecStt.DE_ASSERT_ERR_CNT);
                }
                if(pNoti->dw1.auDecStt.EP == 1)
                {
                    Debug_Log(cLogMedia, cLogInfo, ("Erase page detect in notification queue ch:0x%X ce:0x%X lun:0x%X\n",pNoti->dw0.CH_ID,pNoti->dw0.DEV_ID,pNoti->dw0.LUN_ID));
                }

                // Record the error Count for AU
                if ((pFclCmd->pMediaCtx->dbugMode & DBG_MODE_ECC_SCAN))
                {
                    AUID = pNoti->dw1.auDecStt.AU_ID;

                    page = ((pFclCmd->pMediaCtx->xlcMode == cNonSlcMode) ? (pFclCmd->pMediaCtx->u.l2p.fields.page) : (pFclCmd->pMediaCtx->u.l2p.fields.page* cTlcPage));

                    eccTblIdx = (page) * NAND_AUS_PER_PAGE + (AUID % NAND_AUS_PER_PAGE);
                    #if (CHK_FW_TYPE(FW_MAF))
                    smMstBuf.eccScanTbl[eccTblIdx] = pNoti->dw2to3.auDecStt.DE_ASSERT_ERR_CNT + pNoti->dw2to3.auDecStt.ASSERT_ERR_CNT;
                    #else
                    smDbgBuf.eccScanTbl[eccTblIdx] = pNoti->dw2to3.auDecStt.DE_ASSERT_ERR_CNT + pNoti->dw2to3.auDecStt.ASSERT_ERR_CNT;
                    // D_PRINTF("[ECC ] AUID[%d] TblIdx[%d] ScanTbl = 0x%X\n", AUID, eccTblIdx, smDbgBuf.eccScanTbl[eccTblIdx]);
                    #endif
                }
            }
            if (pNoti->dw1.common.NOTI_CODE == FCT_NOTI_CODE_NFID_JOB_EXE_STT)
            {
                #if (MEDIA_SUSPEND_DBG == ENABLE)
                if ((pFclCmd->pMediaCtx->ioOpCode == cIoWrite) ||(pFclCmd->pMediaCtx->ioOpCode == cErase))
                    pFclCmd->pMediaCtx->errBitCorCount  = pNoti->dw2to3.jobExeStt.SUSPENDED_CNT;
                if (pFclCmd->pMediaCtx->ioOpCode == cIoRead)
                    pFclCmd->pMediaCtx->errBitCorCount = (pNoti->dw2to3.jobExeStt.EXCEPT_EVENT_HISTORY >> 7) & 0x1;
                #endif
            }
            //The interrupt is automatically cleared when the firmware updates the read pointer of the queue.
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pNotiQueue, sizeof(DsmNotiEntry_t) / 4);

            threshold--;
        }
    }
    while ((pNoti != NULL) && (threshold > 0));
}

//-----------------------------------------------------------------------------
/**
    @brief Detect the AUX information that returned from FCT, co-work
    with the AUX Queue.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void FclAuxQueueHandler(FclCmd_t* pFclCmd)
{
    DsmCqAuxDataEntryBase_t* pAUX = NULL;
    uint32_t *pAuxBuff;
    uint32_t trkId, descId;
    uint32_t threshold = 16;
    FioJob_t *pJob = (FioJob_t*)pFclCmd->jobIdx;
    uint32_t opCode = pJob->reqHdr.op;
    uint32_t auIdx = 0;

    pAuxBuff = (uint32_t*)pJob->sq.auxAddr;
    do
    {
        pAUX = (DsmCqAuxDataEntryBase_t*)HalDsm_PeekCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pCqAuxDataQueue, sizeof(DsmCqAuxDataEntryBase_t) / 4);
        if (pAUX != NULL)
        {
            HalDsm_GetTrkIdAndDescId(pAUX->field.DCMD_ID, &trkId, &descId);
            // Debug_Log(cLogMedia, cLogInfo, ("The AUX Queue Handler is triggered TID|%d !\n", trkId));
            if(pFclCmd->attributes.bits.trackId != trkId) return;

            pAUX = (DsmCqAuxDataEntryBase_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pCqAuxDataQueue, sizeof(DsmCqAuxDataEntryBase_t) / 4);

            // Debug_Log(cLogMedia, cLogInfo, ("TID|%d. AUID|%d.AUX[0]|%x.AUX[1]|%x\n",
            //     trkId, pAUX->field.AU_ID, pAUX->field.AUX_DATA[0], pAUX->field.AUX_DATA[1]));

            #if ((MEDIA_READRETRY == ENABLE))
            if ((opCode == cReqMediaReadRetry) || (opCode == cReqMediaReadRetryVthTrack))  /// Other ReadRetry OPCodes set MMH = 0
            {
                auIdx = pRRInfo->scanPaaSIdx[pJob->fid] + descId;

                while (auIdx < pRRInfo->scanPaaEIdx[pJob->fid])
                {
                    if ((pJob->pRRData->vth[auIdx].rr.skip & RR_PMA_CTL_SKIP) == FALSE)
                    {
                        break;
                    }
                    auIdx++;
                }

                pAuxBuff += (2 * (auIdx - pFclCmd->pMediaCtx->u.l2p.fields.offset));
            }
            #endif

            pAuxBuff[0] = pAUX->field.AUX_DATA[0];
            pAuxBuff[1] = pAUX->field.AUX_DATA[1];

            #if ((MEDIA_READRETRY == ENABLE))
            if ((opCode == cReqMediaReadRetry) || (opCode == cReqMediaReadRetryVthTrack))
                pAuxBuff = (uint32_t*)pJob->sq.auxAddr;
            else
            #endif
                pAuxBuff += 2;

            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pCqAuxDataQueue, sizeof(DsmCqAuxDataEntryBase_t) / 4);
        }
        threshold--;
    } while ((pAUX != NULL) && (threshold > 0));
}

//-----------------------------------------------------------------------------
/**
    FCL - Entrance of handling the track status

    @param[in]  pData             data pointer

    @return  none
**/
//-----------------------------------------------------------------------------
static inline void FclHandleTrkStatus(void* pData, FclCmd_t* pFclCmd)
{
    uint32_t trkStatus;
    DsmTrackCompletionEntry_t* pCompletion = (DsmTrackCompletionEntry_t*)pData;

    trkStatus = pCompletion->field.TRK_STATUS;

    Debug_Log(cLogMedia, cLogDebug, ("TID=0x%04X!\n", pFclCmd->attributes.bits.trackId));
    switch (pFclCmd->pMediaCtx->ioOpCode)
    {
        case cErase:
            EraseCompletionHandler(pFclCmd, trkStatus);
            break;
        case cIoWrite:
            WriteCompletionHandler(pFclCmd, trkStatus);
            break;
        case cIoRead:
            ReadCompletionHandler(pFclCmd, trkStatus);
            break;
        default:
            break;
    }

    if (pFclCmd->pMediaCtx->notiQueueEnable)
    {
        Fcl_NotiQueueIntrHandler();
    }

    Debug_Log(cLogMedia, cLogDebug, ("FCL: OP %02X HID %04X LBA %08X NB %04X L2P %08X ST %02X TRKID %04X\n",
            pFclCmd->pMediaCtx->ioOpCode, pFclCmd->pMediaCtx->hostCmdIndex,
            pFclCmd->pMediaCtx->lba, pFclCmd->pMediaCtx->auCount, pFclCmd->pMediaCtx->u.l2p_all, pFclCmd->pMediaCtx->status,
            pCompletion->field.TRACK_ID));
}

//-----------------------------------------------------------------------------
/**
    Media - erase track error.\n

    @param[in]  pMediaCmd          Media IO context Pointer

    @return void
**/
//-----------------------------------------------------------------------------
static void HandleEraseTrackFailure(FclCmd_t* pFclCmd)
{
    DsmErrorEntry_t pNode;
    uint16_t        nandSts;
    uint8_t         stsHistory;

    pFclCmd->pMediaCtx->status = cIoStateFail;

    for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
    {
        pNode      = pFclCmd->hwErrorContent[errCnt];
        nandSts    = pNode.field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT;
        stsHistory = pNode.field.dw2to5.nfidSttMsg.nandSttFail.STT_CHK_HIST;

        if (pNode.field.dw1.common.MID == cDsmErrorMidNfid && pNode.field.dw1.common.ERC == FCT_ERC_NAND_STT_FAIL)
        {
            // RS 71h, 72h, 73h, 74h, Check Nand Status
            // if (nandSts & BIT(NAND_STATUS_CMD0_FAIL_BIT))
            // {
            //     if (pFclCmd->nandOp == cMpErase)
            //         pFclCmd->pMediaCtx->planeStatus |= ((nandSts >> NAND_STATUS_CMD0_PL0_FAIL_BIT) & (NAND_STATUS_PLANE_MASK));
            //     else
            //         pFclCmd->pMediaCtx->planeStatus |= NAND_STATUS_CMD0_PL0_FAIL_BIT;
            // }

            // RS 78h, Fnh, Check Status Check History
            if (pFclCmd->pMediaCtx->planeCount != 1)
                pFclCmd->pMediaCtx->planeStatus |= GET_BITS(ReverseBits(stsHistory), 31, (31 - NAND_PLANES + 1));
            else
                pFclCmd->pMediaCtx->planeStatus |= NAND_STATUS_CMD0_PL0_FAIL_BIT;
        }
        else // Unexpected Error
        {
            #if (VPINFO_ENABLE)
            pFclCmd->pMediaCtx->planeStatus = pFclCmd->pMediaCtx->u.l2p.fields.plBmp;
            #else
            pFclCmd->pMediaCtx->planeStatus = NAND_PLANE_STATUS_MASK; // 1111b or 11b
            #endif

            if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                Debug_Log(cLogMedia, cLogInfo, ("[E] \033[7;31mFail\033[m DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
        }

        if (!(pFclCmd->pMediaCtx->debugPrintDisable))
        {
            D_PRINTF("[E] \033[7;31mFail\033[m Tid|%4X xlcM|%2X [%2d.%d.%d.%d.%4X.%3X] nandSts|%2x plSts|%2X\n",
                     pFclCmd->attributes.bits.trackId,
                     pFclCmd->pMediaCtx->xlcMode,
                     pFclCmd->pMediaCtx->u.l2p.fields.channel,
                     pFclCmd->pMediaCtx->u.l2p.fields.ce,
                     pFclCmd->pMediaCtx->u.l2p.fields.lun,
                     pFclCmd->pMediaCtx->u.l2p.fields.plane,
                     pFclCmd->pMediaCtx->u.l2p.fields.block,
                     pFclCmd->pMediaCtx->u.l2p.fields.page,
                     nandSts,
                     pFclCmd->pMediaCtx->planeStatus);
        }
    }
}


//-----------------------------------------------------------------------------
/**
    FCL - Handle write track error.\n

    @param[in]  pFclCmd          Pointer to the availabe FCL command

    @return void
**/
//-----------------------------------------------------------------------------
static void HandleWriteTrackFailure(FclCmd_t* pFclCmd)
{
    DsmErrorEntry_t pNode;
    uint16_t        nandSts;
    uint8_t         stsHistory;
    FioJob_t*       pJob = (FioJob_t*)pFclCmd->jobIdx;


    pFclCmd->pMediaCtx->status = cIoStateFail;

    for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
    {
        pNode      = pFclCmd->hwErrorContent[errCnt];
        nandSts    = pNode.field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT;
        stsHistory = pNode.field.dw2to5.nfidSttMsg.nandSttFail.STT_CHK_HIST;

        if (pNode.field.dw1.common.MID == cDsmErrorMidNfid && pNode.field.dw1.common.ERC == FCT_ERC_NAND_STT_FAIL)
        {
            /// RS 71h, 72h, 73h, 74h, Check Nand Status
            // if (nandSts & BIT(NAND_STATUS_CMD0_FAIL_BIT))
            // {
            //     if (pFclCmd->nandOp == cMpWrite)
            //         pFclCmd->pMediaCtx->planeStatus |= ((nandSts >> NAND_STATUS_CMD0_PL0_FAIL_BIT) & (NAND_STATUS_PLANE_MASK));
            //     else
            //         pFclCmd->pMediaCtx->planeStatus |= NAND_STATUS_CMD0_PL0_FAIL_BIT;
            // }

            // RS 78h, Fnh, Check Status Check History
            if (pFclCmd->pMediaCtx->planeCount != 1)
                pFclCmd->pMediaCtx->planeStatus |= GET_BITS(ReverseBits(stsHistory), 31, (31 - NAND_PLANES + 1));
            else
                pFclCmd->pMediaCtx->planeStatus |= NAND_STATUS_CMD0_PL0_FAIL_BIT;
        }
        else // Unexpected Error
        {
            #if (VPINFO_ENABLE)
            pFclCmd->pMediaCtx->planeStatus = pFclCmd->pMediaCtx->u.l2p.fields.plBmp;
            #else
            pFclCmd->pMediaCtx->planeStatus = NAND_PLANE_STATUS_MASK; // 1111b or 11b
            #endif

            if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                Debug_Log(cLogMedia, cLogInfo, ("[W] \033[7;31mFail\033[m FID%1d[%3d] DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", HalCpu_GetCoreId(), pJob->fid, pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
        }

        if (!(pFclCmd->pMediaCtx->debugPrintDisable))
        {
            D_PRINTF("[W] \033[7;31mFail\033[m FID%1d[%3d] Tid|%4X xlcM|%2X flowCtrl|%2X [%2d.%d.%d.%d.%4X.%3X] RAID[%2x.%2x.%4x] nandSts|%2x plSts|%2X errCnt.HwCnt|%d.%d\n",
                     HalCpu_GetCoreId(), pJob->fid,
                     pFclCmd->attributes.bits.trackId,
                     pFclCmd->pMediaCtx->xlcMode,
                     pFclCmd->pMediaCtx->flowCtrl,
                     pFclCmd->pMediaCtx->u.l2p.fields.channel,
                     pFclCmd->pMediaCtx->u.l2p.fields.ce,
                     pFclCmd->pMediaCtx->u.l2p.fields.lun,
                     pFclCmd->pMediaCtx->u.l2p.fields.plane,
                     pFclCmd->pMediaCtx->u.l2p.fields.block,
                     pFclCmd->pMediaCtx->u.l2p.fields.page,
                     pFclCmd->pMediaCtx->raidInfo.rim,
                     pFclCmd->pMediaCtx->raidInfo.raidCmd,
                     pFclCmd->pMediaCtx->raidInfo.startRaidId,
                     nandSts,
                     pFclCmd->pMediaCtx->planeStatus,
                     errCnt,
                     pFclCmd->hwErrorCount);
        }
    }
}


//-----------------------------------------------------------------------------
/**
    FCL - Read track error handler

    @param[in]  pFclCmd          Pointer to the availabe FCL command

    @return  void
**/
//-----------------------------------------------------------------------------
static void HandleReadTrackFailure(FclCmd_t* pFclCmd)
{
    DsmErrorEntry_t  pNode;
    bool             bAuNeedRetry = TRUE;
    uint32_t         preFailDcmdId = U32_MAX;
    uint16_t         eccTblIdx    = 0, AUID = 0, plane = 0, page = 0;
    uint8_t          statusCnt    = 0;
    FioJob_t*        pJob         = (FioJob_t*)pFclCmd->jobIdx;

    pFclCmd->pMediaCtx->status = cIoStateFail;

    for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
    {
        bAuNeedRetry   = TRUE;
        pNode          = pFclCmd->hwErrorContent[errCnt];

        if ((pNode.field.dw1.common.ERCA == 0x0) && (pNode.field.dw1.common.ERC == FCT_ERC_ABORT_ERROR) && (statusCnt - NAND_AUS_PER_PAGE))
        {
            pFclCmd->pMediaCtx->status = cIoStateAbort;
        }

        if (pNode.field.dw1.common.MID == cDsmErrorMidDecoder) // Ch
        {
            statusCnt++;
            if (pNode.field.dw1.ecu.ERC == FCT_ERC_DATA_PATH_ERROR) // 6h
            {
                if (pNode.field.dw1.ecu.ERCA == DATA_PATH_ERCA_MEDIA_CRC_ERR) // 4h
                {
                    if (pNode.field.dw2to5.DecSttMsg.dataPathErr.mediaCrc.EP) // (pNode.dw[2] >> 7 & 0x1) // C46, EP1
                    {
                        pFclCmd->pMediaCtx->status = cIoStateReadEmpty;
                        if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                        {
                            D_PRINTF("[R] MCRC Empty FID%1d[%3d] Tid|%4X CH.CE.LN|%2d.%d.%d\n", HalCpu_GetCoreId(), pJob->fid, pFclCmd->attributes.bits.trackId, pNode.field.dw0.syncErr.CH_ID, pNode.field.dw0.syncErr.DEV_ID, pNode.field.dw0.syncErr.LUN_ID);
                            // D_PRINTF("Erase page detect in error queue ch.ce.lun|%2d.%d.%d\n", pNode->content.field.dw0.syncErr.CH_ID, pNode->content.field.dw0.syncErr.DEV_ID, pNode->content.field.dw0.syncErr.LUN_ID));
                        }
                    }
                    else // C46, EP0
                    {
                        pFclCmd->pMediaCtx->status = cIoStateReadMediaCRCFail;
                        if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                        {
                            D_PRINTF("[R] MCRC Fail FID%1d[%3d] Tid|%4X CH.CE.LN|%2d.%d.%d\n", HalCpu_GetCoreId(), pJob->fid, pFclCmd->attributes.bits.trackId, pNode.field.dw0.syncErr.CH_ID, pNode.field.dw0.syncErr.DEV_ID, pNode.field.dw0.syncErr.LUN_ID);
                        }
                    }
                }
                else if (pNode.field.dw1.ecu.ERCA == DATA_PATH_ERCA_ADMIN_DATA_QUEUE_ERR)
                {
                    Debug_Log(cLogMedia, cLogInfo,("SSDD-20539 WA, ecu hang need to reset fct\n"));
                }
                else
                {
                    if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                    {
                        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", HalCpu_GetCoreId(), pJob->fid, pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
                        #if (MEDIA_READRETRY == TRUE)
                        D_PRINTF("[R] DataPathError FID%1d[%3d] CID:%3d Tid|%4x OP|%d EM0x%2x.ST%d.JST%x.RC%d. PAA[%2d.%d.%d.%d.%4X.%3X.%d]AU[%d.%d] Raid[%d.%d.%d]\n",
                                 HalCpu_GetCoreId(), pJob->fid,
                                 pJob->sq.cmdIdx, pFclCmd->attributes.bits.trackId,
                                 pJob->reqHdr.op, pJob->pRRData->errMap[0],
                                 pFclCmd->pMediaCtx->status, pJob->reqHdr.status,
                                 pRRInfo->rrCount[pJob->fid],
                                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                                 pFclCmd->pMediaCtx->u.l2p.fields.offset,
                                 pFclCmd->pMediaCtx->auIdx, pFclCmd->pMediaCtx->auCount,
                                 pFclCmd->pMediaCtx->raidInfo.rim,
                                 pFclCmd->pMediaCtx->raidInfo.raidCmd,
                                 pFclCmd->pMediaCtx->raidInfo.startRaidId);
                        #endif
                    }
                }
            }//FCT_ERC_DATA_PATH_ERROR
            else if (pNode.field.dw1.ecu.ERC == FCT_ERC_DECODE_FAIL) // 4h
            {
                if (pNode.field.dw2to5.DecSttMsg.decFail.EP) // (pNode.dw[2] >> 7 & 0x1) // C04, EP1
                {
                    pFclCmd->pMediaCtx->status = cIoStateReadEmpty;

                    if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                    {
                        // D_PRINTF("Erase page detect in error queue ch.ce.lun|%2d.%d.%d\n", pNode->content.field.dw0.syncErr.CH_ID, pNode->content.field.dw0.syncErr.DEV_ID, pNode->content.field.dw0.syncErr.LUN_ID));
                        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] Empty Tid|%4X I|%X FclAddr|%X OP[%d] [%2d.%d.%d.%d.%4X.%3X.%d]\n",
                                 HalCpu_GetCoreId(),
                                 pJob->fid,
                                 pFclCmd->attributes.bits.trackId,
                                 pFclCmd->jobIdx,
                                 (uint32_t)pFclCmd,
                                 pFclCmd->nandOp,
                                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                                 pFclCmd->pMediaCtx->u.l2p.fields.offset));
                    }
                }
                //else if ((pNode.field.dw2to5.DecSttMsg.decFail.CW0_STT_FLAG & DECODE_FAIL_ERC_RDEC_ERROR) || (pNode.field.dw2to5.DecSttMsg.decFail.CW0_STT_FLAG & DECODE_FAIL_ERC_IDEC_ERROR)) // (pNode.dw[2] >> 6 & 0x1) // C04, OLI1
                else if (pNode.field.dw2to5.DecSttMsg.decFail.CW0_STT_FLAG & DECODE_FAIL_ERC_RDEC_ERROR) // (pNode.dw[2] >> 6 & 0x1) // C04, OLI1
                {
                    pFclCmd->pMediaCtx->status = cIoStatReadDecodeFail;

                    if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                    {
                        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] Decode Fail Tid|%4X I|%X FclAddr|%X OP[%d] [%2d.%d.%d.%d.%4X.%3X.%d] Node[0x%x]\n",
                                 HalCpu_GetCoreId(),
                                 pJob->fid,
                                 pFclCmd->attributes.bits.trackId,
                                 pFclCmd->jobIdx,
                                 (uint32_t)pFclCmd,
                                 pFclCmd->nandOp,
                                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                                 pFclCmd->pMediaCtx->u.l2p.fields.offset,
                                 pNode.dw[2]));
                    }
                }
                else if (pNode.field.dw2to5.DecSttMsg.decFail.OLI) // (pNode.dw[2] >> 6 & 0x1) // C04, OLI1
                {
                    pFclCmd->pMediaCtx->status = cIoStateReadOverLimit;

                    if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                    {
                        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] Over limit Tid|%4X I|%X FclAddr|%X OP[%d] [%2d.%d.%d.%d.%4X.%3X.%d]\n",
                                 HalCpu_GetCoreId(),
                                 pJob->fid,
                                 pFclCmd->attributes.bits.trackId,
                                 pFclCmd->jobIdx,
                                 (uint32_t)pFclCmd,
                                 pFclCmd->nandOp,
                                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                                 pFclCmd->pMediaCtx->u.l2p.fields.offset));
                    }
                }
                else
                {
                    Debug_Log(cLogMedia, cLogInfo, ("[R] DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
                }
            }//FCT_ERC_DECODE_FAIL
            else
            {
                // if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                    Debug_Log(cLogMedia, cLogInfo, ("[R] DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
            }

            #if ((MEDIA_READRETRY == TRUE))
            if ( (pFclCmd->pMediaCtx->status==cIoStatReadDecodeFail)||
                 (pFclCmd->pMediaCtx->status==cIoStateReadOverLimit)||
                 #if (MEDIA_EMPTY_IN_BAD_DIE == TRUE)
                 (pFclCmd->pMediaCtx->status==cIoStateReadEmpty)||
                 #endif
                 (pFclCmd->pMediaCtx->status==cIoStateReadMediaCRCFail) )
            {
                AUID = pNode.field.dw2to5.DecSttMsg.decFail.AU_ID + pFclCmd->pMediaCtx->u.l2p.fields.offset - pFclCmd->pMediaCtx->auIdx;
                if (AUID > (NAND_AUS_PER_PAGE - 1))
                {
                    Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] CID:%3d AUID%d.Qa%d.Ca%d.Co%d OP[%d.%d] paa[%x.%x][%2d.%d.%d.%d.%4X.%3X.%d] au[%d.%d.%d] css%d fc%d ErrMap|%d\n",
                            HalCpu_GetCoreId(), pJob->fid, pJob->sq.cmdIdx, AUID,
                            pNode.field.dw2to5.DecSttMsg.decFail.AU_ID,
                            pFclCmd->pMediaCtx->auIdx,
                            pFclCmd->pMediaCtx->u.l2p.fields.offset,
                            pJob->reqHdr.op, pFclCmd->nandOp,
                            pJob->reqHdr.die, pJob->sq.paaAddr,
                            pFclCmd->pMediaCtx->u.l2p.fields.channel,
                            pFclCmd->pMediaCtx->u.l2p.fields.ce,
                            pFclCmd->pMediaCtx->u.l2p.fields.lun,
                            pFclCmd->pMediaCtx->u.l2p.fields.plane,
                            pFclCmd->pMediaCtx->u.l2p.fields.block,
                            pFclCmd->pMediaCtx->u.l2p.fields.page,
                            pFclCmd->pMediaCtx->u.l2p.fields.offset,
                            pFclCmd->pMediaCtx->auIdx, pFclCmd->pMediaCtx->auCount,
                            pJob->sq.sAu, pJob->sq.css, pJob->reqHdr.readFlowCtrl,
                            pJob->pRRData->errMap[0]));

                    #if (MEDIA_BYPASS_ASSERT == TRUE)
                    pFclCmd->pMediaCtx->abortStatus = cDsmAbortSttAcqErr;
                    #else
                    ASSERT(0);
                    #endif
                }
                FIO_SET_ERR_BMP(pJob->pRRData, AUID);
            }
            #endif

            if (pNode.field.dw1.ecu.RAID_OP != 0) // TODO : RAID operation fail, clear RBCT
            {
                CleanRaidBuffCtrlTableInfo(pNode.field.dw1.ecu.RAID_ID);
            }

        } // cDsmErrorMidDecoder
        else
        {
            // if (!(pFclCmd->pMediaCtx->debugPrintDisable))
                Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] CID:%3d DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", HalCpu_GetCoreId(), pJob->fid, pJob->sq.cmdIdx, pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
        }

        // 1. Error recovery

        // 2. Release Error node, doesn't decrease the pFclCmd->hwErrorCount here to keep it for debug purpose,
        //    if each error is well handled in step 1, the count could be decreased here

        // Record the error Count for AU
        if ((pFclCmd->pMediaCtx->dbugMode & DBG_MODE_ECC_SCAN))
        {
            AUID  = pNode.field.dw2to5.DecSttMsg.decFail.AU_ID;
            page = ((pFclCmd->pMediaCtx->xlcMode == cNonSlcMode) ? (pFclCmd->pMediaCtx->u.l2p.fields.page) : (pFclCmd->pMediaCtx->u.l2p.fields.page * cTlcPage));
            // D_PRINTF("page: 0x%X\n", page);
            eccTblIdx = (page) * NAND_AUS_PER_PAGE + (AUID % NAND_AUS_PER_PAGE);
            #if (CHK_FW_TYPE(FW_MAF))
            if (pNode.field.dw2to5.DecSttMsg.decFail.EP & BIT(0))                   smMstBuf.eccScanTbl[eccTblIdx] = 0xE00;
            else if ((pNode.field.dw2to5.DecSttMsg.decFail.CW0_STT_FLAG) & BIT(1))  smMstBuf.eccScanTbl[eccTblIdx] = 0xF00;
            #else
            if (pNode.field.dw2to5.DecSttMsg.decFail.EP & BIT(0))                   smDbgBuf.eccScanTbl[eccTblIdx] = 0xE00;
            else if ((pNode.field.dw2to5.DecSttMsg.decFail.CW0_STT_FLAG) & BIT(1))  smDbgBuf.eccScanTbl[eccTblIdx] = 0xF00;
            #endif

            // D_PRINTF("[ECC ] AUID[%d] TblIdx[%d]:0x%x\n", AUID, eccTblIdx, smDbgBuf.eccScanTbl[eccTblIdx]);
        }

        if (FCT_ERC_DATA_PATH_ERROR == pNode.field.dw1.ecu.ERC && DATA_PATH_ERCA_ADMIN_DATA_QUEUE_ERR == pNode.field.dw1.ecu.ERCA)
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] FCT_ERC_DATA_PATH_ERROR && DATA_PATH_ERCA_ADMIN_DATA_QUEUE_ERR\n", HalCpu_GetCoreId(), pJob->fid, pJob->sq.cmdIdx));
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] CID:%3d DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", HalCpu_GetCoreId(), pJob->fid, pJob->sq.cmdIdx, pNode.dw[0], pNode.dw[1], pNode.dw[2], pNode.dw[3], pNode.dw[4], pNode.dw[5]));
        }

        // if (pNode.content.field.dw1.nfid.syncErr.RF == 1)
        if (pNode.field.dw0.syncErr.DCMD_ID != preFailDcmdId) // Deallocate once for each DCMD
        {
            HalDsm_SetAimDeallcData(pNode.field.dw0.syncErr.DCMD_ID, (_CORE_ * USER_CQ_PACKS_CNT), DISABLE);
            preFailDcmdId = pNode.field.dw0.syncErr.DCMD_ID;
            // Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] Send AIM Deallocate Request DCMID|%x RF|%x\n", HalCpu_GetCoreId(), pJob->fid, pNode.field.dw0.syncErr.DCMD_ID, pNode.field.dw1.common.RF));
        }
    }

    #if 0 //(MEDIA_READRETRY == TRUE)
    if (!(pFclCmd->pMediaCtx->debugPrintDisable))
    {
        Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] FAIL CID:%3d Tid:%4x OP:%2d EM0x%2x.CSt0x%4x.JSt0x%4x.RC%2d RAID[%2x.%2x.%4x] PAA[%2d.%d.%d.%d.%4X.%3X.%d] AU[%d.%d]\n",
                    HalCpu_GetCoreId(), pJob->fid, pJob->sq.cmdIdx, pFclCmd->attributes.bits.trackId,
                    pJob->reqHdr.op, pJob->pRRData->errMap[0],
                    pFclCmd->pMediaCtx->status, pJob->reqHdr.status,
                    pRRInfo->rrCount[pJob->fid],
                    pFclCmd->pMediaCtx->raidInfo.rim,
                    pFclCmd->pMediaCtx->raidInfo.raidCmd,
                    pFclCmd->pMediaCtx->raidInfo.startRaidId,
                    pFclCmd->pMediaCtx->u.l2p.fields.channel,
                    pFclCmd->pMediaCtx->u.l2p.fields.ce,
                    pFclCmd->pMediaCtx->u.l2p.fields.lun,
                    pFclCmd->pMediaCtx->u.l2p.fields.plane,
                    pFclCmd->pMediaCtx->u.l2p.fields.block,
                    pFclCmd->pMediaCtx->u.l2p.fields.page,
                    pFclCmd->pMediaCtx->u.l2p.fields.offset,
                    pFclCmd->pMediaCtx->auIdx, pFclCmd->pMediaCtx->auCount));
    }
    #endif

}

//-----------------------------------------------------------------------------
/**
    FCL - Fcl erase completion handler

    @param[in]  pFclCmd        Pointer to the availabe FCL command
    @param[in]  status         Track completion status

    @return  void
**/
//-----------------------------------------------------------------------------
static void EraseCompletionHandler(FclCmd_t* pFclCmd, uint32_t status)
{
    Debug_Log(cLogMedia, cLogDebug, ("Track ID=%04X!\n", pFclCmd->attributes.bits.trackId));
    if (status == cDsmTrackSuccess)
    {
        pFclCmd->pMediaCtx->status = cIoStatePass;
        // HandleEraseTrackSuccess(pFclCmd);
    }
    else if (status== cDsmTrackFailure)
    {
        HandleEraseTrackFailure(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("[FCL] The status of erase is neither done nor error....\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    FCL - Fcl Write completion handler

    @param[in]  pFclCmd        Pointer to the availabe FCL command
    @param[in]  status         Track completion status

    @return  void
**/
//-----------------------------------------------------------------------------
static void WriteCompletionHandler(FclCmd_t* pFclCmd, uint32_t status)
{
    if (status == cDsmTrackSuccess)
    {
        pFclCmd->pMediaCtx->status = cIoStatePass;
        // HandleWriteTrackSuccess(pFclCmd);
    }
    else if (status == cDsmTrackFailure)
    {
        HandleWriteTrackFailure(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("[FCL] The status of write is neither done nor error....\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    FCL - Fcl Write completion handler

    @param[in]  pFclCmd        Pointer to the availabe FCL command
    @param[in]  status         Track completion status

    @return  void
**/
//-----------------------------------------------------------------------------
static void ReadCompletionHandler(FclCmd_t* pFclCmd, uint32_t status)
{
    if (status == cDsmTrackSuccess)
    {
        pFclCmd->pMediaCtx->status = cIoStatePass;
        // HandleReadTrackSuccess(pFclCmd);
    }
    else if (status == cDsmTrackFailure)
    {
        HandleReadTrackFailure(pFclCmd);
    }
    else
    {
        Debug_Log(cLogMedia, cLogError, ("[FCL] The track status = 0x%X is invalid....\n", status));
    }

    // Check AUX Queue
    if (pFclCmd->pMediaCtx->MMH == cMMHAuxQueue)
    {
        FclAuxQueueHandler(pFclCmd);
    }
}

//-----------------------------------------------------------------------------
/**
    Check RAID buffer control table CPU access done

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
static inline void CheckRaidBctCpuAccessDone(void)
{
    while (false == HalDsm_IsRaidDoneCpuAccessMode());
}

//-----------------------------------------------------------------------------
/**
    @brief Clear RAID buffer control table information

    @param[in]  raidId  RAID id
    @return     none
**/
//-----------------------------------------------------------------------------
void CleanRaidBuffCtrlTableInfo(uint32_t raidId)
{
    // (*(volatile uint32_t*)0x17101A1C) = (raidId << 20);
    HalDsm_RaidBufferCtrlTableCpuAccess(0, true, false, raidId); // accessDirection: 0 (Read)

    // D_PRINTF("CheckRaidBctCpuAccessDone\n");

    // while (((*(volatile uint32_t*)0x17101A20) & 0x1) == 0);
    CheckRaidBctCpuAccessDone();

    // uint32_t data = (*(volatile uint32_t*)0x17101A18);
    uint32_t data = HalDsm_GetRaidBufferMemoryData();

    Debug_Log(cLogMedia, cLogDebug, ("CleanRaidBuffCtrlTableInfo, raidId = %d, XOR count = %d\n", raidId, data & 0x7FF));

    // if R17101A18[10:0] is > 0, there are some outstanding XOR operations that need to be cleared
    // if ((data & MASK(10)) > 0)
    if ((data & (0x7FF)) > 0)
    {
        /* Clear the Outstanding Raid ID */
        (*(volatile uint32_t*)0x17101A14) = (data & 0xFFFF800);

        // (*(volatile uint32_t*)0x17101A1C) = ((raidId << 20) | 0x1);
        HalDsm_RaidBufferCtrlTableCpuAccess(1, true, false, raidId); // accessDirection: 1 (Write)

        // while (((*(volatile uint32_t*)0x17101A20) & 0x1) == 0);
        CheckRaidBctCpuAccessDone();
    }

    // Dummy access to release the lock
    HalDsm_RaidBufferCtrlTableCpuAccess(0, false, false, raidId); // accessDirection: 0 (Read)
    CheckRaidBctCpuAccessDone();
}

//-----------------------------------------------------------------------------
/**
    FCL - Parse the Job Status Message when the Error Code is Non-Async Error.

    @param[in]  pFclCmd        Pointer to the availabe FCL command
    @param[in]  status         Track completion status

    @return  The status of the completion command
**/
//-----------------------------------------------------------------------------
static void ParseNfidJobStatusMessageOfSyncErr(uint32_t erc, DsmErrorEntry_t* pError)
{
    switch (erc)
    {
        case FCT_ERC_NAND_STT_FAIL:
            Debug_Log(cLogMedia, cLogError, ("JOB Status MSG for NAND Status Failure: NAND Status=0x%X, Status Check History(0h:Succeed,1h:Fail)=0x%X, Suspended Count=0x%X,\
                        Status Polling History=0x%X, Exceptional Event History=0x%X\n",\
                        pError->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT, pError->field.dw2to5.nfidSttMsg.nandSttFail.STT_CHK_HIST, pError->field.dw2to5.nfidSttMsg.nandSttFail.SUSPEND_CNT,\
                        pError->field.dw2to5.nfidSttMsg.nandSttFail.SPH, pError->field.dw2to5.nfidSttMsg.nandSttFail.EXCEPT_EVENT_HIST));
            break;

        case FCT_ERC_MEMORY_ERROR:
            Debug_Log(cLogMedia, cLogError, ("JOB Status MSG for Memory Error: LJP ID=0x%X, Current Phase Pointer=0x%X, Phase Processor Lock=0x%X, EXE=0x%X,\
                        EXE State=0x%X, Manual Mode=0x%X, NAND Reset=0x%X, Access Addr=0x%X, Access Data=0x%X\n",\
                        pError->field.dw2to5.nfidSttMsg.memErr.LJP_ID, pError->field.dw2to5.nfidSttMsg.memErr.CUR_PHASE_PTR, pError->field.dw2to5.nfidSttMsg.memErr.PPL, pError->field.dw2to5.nfidSttMsg.memErr.EXE,\
                        pError->field.dw2to5.nfidSttMsg.memErr.EXE_STATE, pError->field.dw2to5.nfidSttMsg.memErr.MM, pError->field.dw2to5.nfidSttMsg.memErr.NRST, pError->field.dw2to5.nfidSttMsg.memErr.ACCESS_ADDR,\
                        pError->field.dw2to5.nfidSttMsg.memErr.ACCESS_DATA));
            break;

        case FCT_ERC_DATA_PATH_ERROR:
            Debug_Log(cLogMedia, cLogError, ("JOB Status MSG for Data Path Error: LJP ID=0x%X, Current Phase Pointer=0x%X, Phase Processor Lock=0x%X, EXE=0x%X,\
                        EXE State=0x%X, Manual Mode=0x%X, NAND Reset=0x%X\n",\
                        pError->field.dw2to5.nfidSttMsg.dataPathErr.LJP_ID, pError->field.dw2to5.nfidSttMsg.dataPathErr.CUR_PHASE_PTR, pError->field.dw2to5.nfidSttMsg.dataPathErr.PPL, pError->field.dw2to5.nfidSttMsg.dataPathErr.EXE,\
                        pError->field.dw2to5.nfidSttMsg.dataPathErr.EXE_STATE, pError->field.dw2to5.nfidSttMsg.dataPathErr.MM, pError->field.dw2to5.nfidSttMsg.dataPathErr.NRST));
            break;

        case FCT_ERC_ABORT_ERROR:
            Debug_Log(cLogMedia, cLogError, ("JOB Status MSG for Aborted Error: LJP ID=0x%X, Current Phase Pointer=0x%X, Phase Processor Lock=0x%X, EXE=0x%X,\
                        EXE State=0x%X, Manual Mode=0x%X, NAND Reset=0x%X\n",\
                        pError->field.dw2to5.nfidSttMsg.aborted.LJP_ID, pError->field.dw2to5.nfidSttMsg.aborted.CUR_PHASE_PTR, pError->field.dw2to5.nfidSttMsg.aborted.PPL, pError->field.dw2to5.nfidSttMsg.aborted.EXE,\
                        pError->field.dw2to5.nfidSttMsg.aborted.EXE_STATE, pError->field.dw2to5.nfidSttMsg.aborted.MM, pError->field.dw2to5.nfidSttMsg.aborted.NRST));
            break;

        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Parse the Asynchronous error.

    @param[in]  pError          point to a DSM Error queue entry data

    @return     void
**/
//-----------------------------------------------------------------------------
static void ParseAsynError(DsmErrorEntry_t* pError)
{
    //FCT_ERC_ASYN_ERROR == pError->field.dw1.common.ERC
    Debug_Log(cLogMedia, cLogError, ("Common Async Error: MID=0x%X, ERC=0x%X, ERCA=0x%X,RAID Flow Corruption(RFC)=0x%X, Descriptor Command ID Flag(DF)=0x%X,Resource Release Flag(RF)=0x%X, RAID Flow Corruption(RFC)=0x%X\n",\
                pError->field.dw1.dsm.MID, pError->field.dw1.dsm.ERC, pError->field.dw1.dsm.ERCA, pError->field.dw1.dsm.RFC, pError->field.dw1.dsm.DF, pError->field.dw1.dsm.RF, pError->field.dw1.dsm.RFC));

    switch (pError->field.dw1.common.MID)
    {
        case cDsmErrorMidSdm: //FCT Descriptor Manager (DSM) – Stimulate Descriptor Manager
        case cDsmErrorMidCsm: //FCT Descriptor Manager (DSM) – Completion Status Manager
            if (DSM_ASYNC_ERCA_SKIP_DESC_MEM_ERR == pError->field.dw1.dsm.ERCA)
            {
                Debug_Log(cLogMedia, cLogError, ("DSM Async Error: Access Addr=0x%X, Access Data[0]=0x%X, Access Data[1]=0x%X\n",\
                            pError->field.dw2to5.dsm.asyncErr.sdmErr.ACCESS_ADDR, pError->field.dw2to5.dsm.asyncErr.sdmErr.ACCESS_DATA[0], pError->field.dw2to5.dsm.asyncErr.sdmErr.ACCESS_DATA[1]));
                //AIM deallocation by FW
            }
            else if (DSM_ASYNC_ERCA_DESC_FETCH_FAIL == pError->field.dw1.dsm.ERCA)
            {
                Debug_Log(cLogMedia, cLogError, ("DSM Async Error: SQ PackId=0x%X, Read Pointer=0x%X, Xfer Size=0x%X\n",\
                            pError->field.dw2to5.dsm.asyncErr.descFetchErr.SQ_PACK_ID, pError->field.dw2to5.dsm.asyncErr.descFetchErr.RD_PTR, pError->field.dw2to5.dsm.asyncErr.descFetchErr.XFER_SIZE));
            }
            break;

        case cDsmErrorMidDecoder:
        case cDsmErrorMidEncoder:
            if (ECU_ASYNC_ERCA_RAID_SO_AXI_WR_ERR == pError->field.dw1.ecu.ERCA)
            {
                Debug_Log(cLogMedia, cLogError, ("ECU Async Error: RAID Swap Out AXI Write Error(ERCA=%X), RAID Operation=0x%X, RAID ID=0x%X, Last Aborted AU=0x%X\n",\
                            pError->field.dw1.ecu.ERCA, pError->field.dw1.ecu.RAID_OP, pError->field.dw1.ecu.RAID_ID, pError->field.dw1.ecu.LAST_ABORT_AU));
            }
            else if (ECU_ASYNC_ERCA_RAID_SO_AXI_WR_ERR == pError->field.dw1.ecu.ERCA)
            {
                Debug_Log(cLogMedia, cLogError, ("ECU Async Error: RAID Swap Out RAID Parity CRC Error(ERCA=%X), RAID Operation=0x%X, RAID ID=0x%X, Last Aborted AU=0x%X\n",\
                            pError->field.dw1.ecu.ERCA, pError->field.dw1.ecu.RAID_OP, pError->field.dw1.ecu.RAID_ID, pError->field.dw1.ecu.LAST_ABORT_AU));
            }
            break;

        case cDsmErrorMidNfid:
            if (NFID_ASYNC_ERCA_JOB_MEM_ERR == pError->field.dw1.ecu.ERCA)
            {
                Debug_Log(cLogMedia, cLogError, ("ECU Async Error: Job Memory Error(ERCA=%X),Number Of Remaining AU=0x%X, Asynchronous Status Message Code=0x%X\n",\
                            pError->field.dw1.nfid.asyncErr.ERCA, pError->field.dw1.nfid.asyncErr.NUM_OF_REMAINING_AU, pError->field.dw1.nfid.asyncErr.ASYNC_STT_MSG_CODE));
                ParseNfidJobStatusMessageOfSyncErr(((pError->field.dw1.nfid.asyncErr.ASYNC_STT_MSG_CODE >> NFID_ASYNC_ORIGINAL_STC_SHIFT) & NFID_ASYNC_ORIGINAL_STC_MASK), pError);
            }
            break;

        default:
            break;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Collect the error information that returned from FCT, co-work with the
    Interrupt of the Error Queue.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void FclErrorQueueIntrHandler(void)
{
    DsmErrorEntry_t* pError = NULL;
    do
    {
        pError = (DsmErrorEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.cqPacks[0].pErrorQueue, sizeof(DsmErrorEntry_t) / 4);

        if (pError != NULL)
        {
            DsmErrorEntry_t* pNode;
            FclCmd_t*        pFclCmd = NULL;
            uint32_t         trkId;
            uint32_t         descId;
            uint32_t         fclCmdIdx;
            uint8_t          errCnt;

            HalDsm_GetTrkIdAndDescId(pError->field.dw0.syncErr.DCMD_ID, &trkId, &descId);

            fclCmdIdx = trkId - (_CORE_ * MAX_NUM_OF_FCL_CMD);
            pFclCmd   = &gFcl.fclCmd[fclCmdIdx];
            errCnt    = pFclCmd->hwErrorCount;

            #if (METADATA_DEBUG == TRUE)
            FioJob_t* errJob = (FioJob_t*)pFclCmd->jobIdx;
            Debug_Log(cLogMedia, cLogInfo, ("op= %d, die= %d, cpuId= %d, readFlowCrtl= %d, aufmt= %d, status= %d, err= %d\n", errJob->reqHdr.op, errJob->reqHdr.die, errJob->reqHdr.cpuId, errJob->reqHdr.readFlowCtrl, errJob->reqHdr.auFmt, errJob->reqHdr.status, errJob->error));

            Debug_Log(cLogMedia, cLogInfo, ("tID|%d errCnt|%d AUCNT|%d AUID|%d\n", trkId, pFclCmd->hwErrorCount, pFclCmd->pMediaCtx->auCount, pError->field.dw2to5.DecSttMsg.decFail.AU_ID));
            Debug_Log(cLogMedia, cLogInfo, ("DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", pError->field.dw0, pError->field.dw1, pError->dw[2], pError->dw[3], pError->dw[4], pError->dw[5]));
            #endif

            // error count overflow
            if (errCnt > MAX_FCT_ERROR_NUM)
            {
                Debug_Log(cLogMedia, cLogInfo, ("TID[0x%4x] DID[0x%4x] errCnt|%d AUCNT|%d AUID|%d\n", trkId, descId, pFclCmd->hwErrorCount, pFclCmd->pMediaCtx->auCount, pError->field.dw2to5.DecSttMsg.decFail.AU_ID));
                Debug_Log(cLogMedia, cLogInfo, ("DW0= %X, DW1= %X, DW2= %X ,DW3= %X , DW4= %X ,DW5= %X\n", pError->field.dw0, pError->field.dw1, pError->dw[2], pError->dw[3], pError->dw[4], pError->dw[5]));
                Debug_Log(cLogMedia, cLogInfo, ("TID[0x%4X] JobIdx|%X OP|%2d MOD[%d] AuFmt[%d] MMH[%d] RAID[%2x.%2x.%4x] PAA[%2d.%d.%d.%d.%4X.%3X.%d]\n",
                         pFclCmd->attributes.bits.trackId,
                         pFclCmd->jobIdx,
                         pFclCmd->nandOp,
                         pFclCmd->pMediaCtx->flowCtrl,
                         pFclCmd->pMediaCtx->dataFormat,
                         pFclCmd->pMediaCtx->MMH,
                         pFclCmd->pMediaCtx->raidInfo.rim,
                         pFclCmd->pMediaCtx->raidInfo.raidCmd,
                         pFclCmd->pMediaCtx->raidInfo.startRaidId,
                         pFclCmd->pMediaCtx->u.l2p.fields.channel,
                         pFclCmd->pMediaCtx->u.l2p.fields.ce,
                         pFclCmd->pMediaCtx->u.l2p.fields.lun,
                         pFclCmd->pMediaCtx->u.l2p.fields.plane,
                         pFclCmd->pMediaCtx->u.l2p.fields.block,
                         pFclCmd->pMediaCtx->u.l2p.fields.page,
                         pFclCmd->pMediaCtx->u.l2p.fields.offset));

                #if (MEDIA_TRACELOG == TRUE)
                Media_TraceLogRecordCmdAbort(pFclCmd, pError, descId);
                #endif

                Fio_DumpJobInfo(1);
                Fio_DumpFclInfo(1);

                #if (MEDIA_BYPASS_ASSERT == TRUE)
                pFclCmd->pMediaCtx->abortStatus = cDsmAbortSttAcqErr;
                #else
                ASSERT(0);
                #endif
            }

            // If Module ID is NFID, print raw NAND status
            // if (pError->field.dw1.common.MID == cDsmErrorMidNfid)
            // {
            //     Debug_Log(cLogMedia, cLogDebug, ("Raw NAND status %X\n",pError->field.dw2to5.nfidSttMsg.nandSttFail.NAND_STT));
            // }

            pNode = &pFclCmd->hwErrorContent[errCnt];
            MEM_COPY(pNode, pError, sizeof(DsmErrorEntry_t));
            pFclCmd->hwErrorCount++;

            // The interrupt is automatically cleared when the firmware updates the read pointer of the queue.
            HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.cqPacks[0].pErrorQueue, sizeof(DsmErrorEntry_t) / 4);
        }
    }
    while (pError != NULL);
}

//-----------------------------------------------------------------------------
/**
    @brief Parse the Asynchronous error.

    @param[in]  pNoti             point to a DSM Notification queue entry data

    @return     void
**/
//-----------------------------------------------------------------------------
static void ParseNotiEntry(DsmNotiEntry_t const* pNoti)
{
    // take different actions according to different Notification Code
    switch (pNoti->dw1.common.NOTI_CODE)
    {
        case FCT_NOTI_CODE_ECU_AU_DEC_STT:
            /* code */
            break;

        case FCT_NOTI_CODE_ECU_DATA_XFER_DONE:
            // if Data xfer done, return status to FE to release data cache early
            break;

        case FCT_NOTI_CODE_NFID_JOB_EXE_STT:
            break;

        case FCT_NOTI_CODE_NFID_MS_STT:
            break;

        case FCT_NOTI_CODE_DSM_AIM_DEALLOC:
            break;

        case FCT_NOTI_CODE_DSM_SKIP_FIFO:
            break;

        default:
            break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Detect the Abort Completion Queue information that returned from FCT, co-work
    with the Interrupt of the Abort Completion Queue.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void FclAcqIntrHandler(void)
{
    DsmAcqEntry_t *pAbortCompletionQueue = (DsmAcqEntry_t*)HalDsm_PopCqEntryUsePhaseBit(gFclDsmQueueMgr.abortCmplQueue, sizeof(DsmAcqEntry_t)/sizeof(uint32_t));

    Debug_Log(cLogMedia, cLogInfo, ("The Abort Completion Queue Interrupt is triggered!\n"));

    if (pAbortCompletionQueue == NULL)
    {
        ASSERT("No available queue entry in Abort Completion Queue!\n");
    }
    else
    {
        uint32_t trkId = 0;
        uint32_t descId = 0;

        if (pAbortCompletionQueue->field.others.AG == cDsmAbortDescriptorLevel)
        {
            HalDsm_GetTrkIdAndDescId(pAbortCompletionQueue->field.others.DCMD_ID, &trkId, &descId);
        }
        else
        {
            trkId = pAbortCompletionQueue->field.others.DCMD_ID;
        }

        uint32_t fclCmdIdx = trkId - (_CORE_ * MAX_NUM_OF_FCL_CMD);
        FclCmd_t* pFclCmd = &gFcl.fclCmd[fclCmdIdx];
        pFclCmd->pMediaCtx->abortStatus = pAbortCompletionQueue->field.others.STATUS;

        //The interrupt is automatically cleared when the firmware updates the read pointer of the queue.
        HalDsm_UpdateCqRdPtr(gFclDsmQueueMgr.abortCmplQueue, sizeof(DsmAcqEntry_t)/sizeof(uint32_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief ECU interrupt handler.
    The SEC-DED error for REDC SRAMs, RAID SRAMs and LDPC code ROM will trigger
    this interrupt

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void FclEcuIntrHandler(void)
{
    EcuSecDedIntrType_t status;

    status = (EcuSecDedIntrType_t)HalEcu_GetSecDedErrIntStatus();
    HalEcu_ClearSecDedErrIntStatus(status);

    if (status & cEcuSecDedRdecErrIntr)
    {
        Debug_Log(cLogMediaNandCh, cLogError, ("RDEC SRAM DPP error\n"));
    }
    if (status & cEcuSecDedRaidErrIntr)
    {
        Debug_Log(cLogMediaNandCh, cLogError, ("RDEC SRAM DPP error\n"));
    }
    if (status & cEcuSecDedRomErrIntr)
    {
        Debug_Log(cLogMediaNandCh, cLogError, ("ROM DPP error\n"));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief CQ Packs interrupt handler.
    For the Track Completion Queue, Error Queue and the Notificaton Queue within a CQ Pack,
    as long as the interrupt is not masked, any queue of them will trigger the interrupt for
    the corresponding CQ set. FW needs to read out some DSM registers to find out which one(s)
    triggered the interrupt and decide how to handle them.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
#include "RegDsm.h"
static void FclCqPackIntrHandler(void)
{
    //It is possible to have more than one type of interrupt is asserted.
    //if (HalDsm_IsTrkComplQueueIntr(CQP_IRQ_PACK_ID))
    //{
        //Exerciser will disable the Track Completion Interrupt of the CPU
    //}
    bool isExpected = false;
    if (HalDsm_IsErrorQueueIntr(CQP_IRQ_PACK_ID))
    {
        FclErrorQueueIntrHandler();
        isExpected = true;
    }
/*
    if (HalDsm_IsNotiQueueIntr(CQP_IRQ_PACK_ID))
    {
        Fcl_NotiQueueIntrHandler();
        isExpected = true;
    }
*/
    if (!isExpected)
    {
        ASSERT(FALSE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Abort Completion Queue Packs interrupt handler.
    For Abort Completion Queue Pack,     as long as the interrupt is not masked, any
    queue of them will trigger the interrupt for the corresponding Abort Completion
    Queue set. FW needs to read out some DSM registers to find out which one(s)
    triggered the interrupt and decide how to handle them.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void FclAcqPackIntrHandler(void)
{
    bool isExpected = false;
    if (HalDsm_IsAcqSttIntr(CQP_IRQ_PACK_ID))
    {
        FclAcqIntrHandler();
        isExpected = true;
    }
    else if (HalDsm_IsAcqAxiWriteErrIntr(CQP_IRQ_PACK_ID))
    {
        isExpected = false;
    }

    if (!isExpected)
    {
        ASSERT(FALSE);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief FCL - Judge whether the active host command need to be aborted

    @param[in|out] pAbortHostCmdBitmap             The aborted host command bitmap

    @return     bool                -TRUE: The active host command need to be aborted
                                    - FALSE: The active host command don't need to be aborted

**/
//-----------------------------------------------------------------------------
static bool ActiveHostCmdNeedAborted(uint32_t *pAbortHostCmdBitmap)
{
    bool IsNeedAborted = FALSE;
    uint32_t hostCmdDwCnt;

    for (hostCmdDwCnt = 0; hostCmdDwCnt < (MAX_HOST_CMD_CNT / 32); hostCmdDwCnt++)
    {
        pAbortHostCmdBitmap[hostCmdDwCnt] = gMediaAbortMgr.hostCmdAbortBm[hostCmdDwCnt] & gMediaAbortMgr.hostCmdCanAborInFctdBm[hostCmdDwCnt];

        if (pAbortHostCmdBitmap[hostCmdDwCnt] != 0)
        {
            IsNeedAborted = TRUE;
        }
    }

    return IsNeedAborted;
}

//-----------------------------------------------------------------------------
/**
    @brief When the track descriptor have submit to DSM submission queue and have
    triggle the write pointer, then FCT HW may be execting, while, at this point,
    host may want to abort those descriptor, this API is using to abort those
    host command.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Fcl_HandleIoCmdAbort(void)
{
    uint32_t abortHostCmdBitmap[MAX_HOST_CMD_CNT / 32];

    MEM_CLR(abortHostCmdBitmap, (sizeof(uint32_t) * (MAX_HOST_CMD_CNT / 32)));

    // Send abort request to abort host command
    if (ActiveHostCmdNeedAborted(abortHostCmdBitmap))
    {
        uint32_t fclCmdIndex;
        uint32_t fclCmdDwCnt;
        uint32_t hostCmdId;
        uint32_t activeFclCmdBitmap[MAX_NUM_OF_FCL_CMD / 32];
        DsmArqEntry_t arqEntry;

        MEM_CLR((void *)&arqEntry, sizeof(DsmArqEntry_t));

        arqEntry.field.RR = 0;
        arqEntry.field.AG = 1;  // Track level

        for (fclCmdDwCnt = 0; fclCmdDwCnt < (MAX_NUM_OF_FCL_CMD / 32); fclCmdDwCnt++)
        {
            activeFclCmdBitmap[fclCmdDwCnt] = gFclCmdMgr.fclCmdInUsedBitmap[fclCmdDwCnt];

            while (activeFclCmdBitmap[fclCmdDwCnt])
            {
                fclCmdIndex = LOG2(activeFclCmdBitmap[fclCmdDwCnt]) + (fclCmdDwCnt * 32);
                hostCmdId = gFcl.fclCmd[fclCmdIndex].pMediaCtx->hostCmdIndex;

                if (abortHostCmdBitmap[hostCmdId / 32] & BIT(hostCmdId % 32))
                {
                    arqEntry.field.DCMD_ID = HalDsm_GetFwDcmdId(gFcl.fclCmd[fclCmdIndex].attributes.bits.trackId, 0);
                    HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.abortReqQueue, (const uint32_t*)&arqEntry, sizeof(DsmArqEntry_t)/sizeof(uint32_t));
                    HalDsm_UpdateExtSqWrPtr(gFclDsmQueueMgr.abortReqQueue, 1);
                    gFcl.fclCmd[fclCmdIndex].pMediaCtx->abortStatus = FCL_SEND_ABORT_REQUEST;
                    BA_CLR_U32_L2M(gMediaAbortMgr.hostCmdCanAborInFctdBm, hostCmdId);
                }

                BA_CLR_U32_L2M(activeFclCmdBitmap, fclCmdIndex);
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief this fucntion is used to initialize the DSM SQ and CQ packs for current _CORE_

    @param[in]                            void

    @return                               none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclFctIntrInit(void)
{
    uint32_t cqUserNum;

    for (cqUserNum = 0; cqUserNum < USER_CQ_PACKS_CNT; cqUserNum++)
    {
        uint32_t hwCqPackId = (_CORE_ * USER_CQ_PACKS_CNT) + cqUserNum;
        HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqErrorQueue, ENABLE);
        HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqNotificationQueue, DISABLE);
        HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqTrackCompletionQueue, DISABLE);
        // Enable Interrupt mask??
    }
    HalDsm_SetCqAcqTickSelAndEntryThreshold(cDsmAbortCmplQueue, 0x0, cDsmTickTimer1);
    HalDsm_SetAcqInterrupt(_CORE_, ENABLE);

    BEGIN_MULTI_CS(cSpinLockMediaInit)
    HalIrqGic_SetTargetsAndPriority(CQP_IRQ_ID, BIT(CQP_IRQ_TARGET_CORE), cIrqPriorityLevel2);
    HalIrqGic_SetTargetsAndPriority(ACQP_IRQ_ID, BIT(CQP_IRQ_TARGET_CORE), cIrqPriorityLevel1);
    //HalIrqGic_SetTargetsAndPriority(ECU_IRQ_ID, BIT(CQP_IRQ_TARGET_CORE), cIrqPriorityLevel3);
    HalIrqGic_SetTriggerMode(CQP_IRQ_ID, cIrqTriggerLevel);
    HalIrqGic_SetTriggerMode(ACQP_IRQ_ID, cIrqTriggerLevel);
    //HalIrqGic_SetTriggerMode(ECU_IRQ_ID, cIrqTriggerLevel);

    //HalIrq_RegisterHandler(CQP_IRQ_ID, (IrqHandler_t)FclCqPackIntrHandler, ENABLE);
    //WA: single core enable all IRQ in GIC register
    //Issue: some bits are missed randomly if each core enable its specific bits in GIC register
    if (HalCpu_GetCoreId() == cCore0)
    {
        HalIrqGic_Enable(CQP_IRQ_ID);
        HalIrqGic_Enable(CQP_IRQ_ID + 1);
        // HalIrqGic_Enable(CQP_IRQ_ID + 2);
        HalIrqGic_Enable(CQP_IRQ_ID + 3);
        HalIrqGic_Enable(ACQP_IRQ_ID);
        HalIrqGic_Enable(ACQP_IRQ_ID + 1);
        // HalIrqGic_Enable(ACQP_IRQ_ID + 2);
        HalIrqGic_Enable(ACQP_IRQ_ID + 3);
    }
    HalIrqGic_RegisterIrqHandler(CQP_IRQ_ID, (IrqHandler_t)FclCqPackIntrHandler);
    HalIrqGic_RegisterIrqHandler(ACQP_IRQ_ID, (IrqHandler_t)FclAcqPackIntrHandler);
    //HalIrqGic_RegisterIrqHandler(ECU_IRQ_ID, (IrqHandler_t)FclEcuIntrHandler);
    END_MULTI_CS(cSpinLockMediaInit)
}

#if (MEDIA_TRACELOG == TRUE)
void Media_TraceLogRecordCmdAbort(FclCmd_t *pFclCmd, DsmErrorEntry_t* pError, uint32_t descId)
{
    TraceCmdAbort_t traceLogCmdAbortErr = {0};
    uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
    FioJob_t* pJob    = (FioJob_t*)pFclCmd->jobIdx;

    /// Mca Information
    traceLogCmdAbortErr.die         = LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel);
    traceLogCmdAbortErr.mca.plane   = pFclCmd->pMediaCtx->u.l2p.fields.plane;
    traceLogCmdAbortErr.mca.ru      = pFclCmd->pMediaCtx->u.l2p.fields.block;
    traceLogCmdAbortErr.mca.wl      = page / gNfInfo.numProgUnit;
    traceLogCmdAbortErr.mca.subpage = page % gNfInfo.numProgUnit;
    traceLogCmdAbortErr.mca.offset  = pFclCmd->pMediaCtx->u.l2p.fields.offset;
    traceLogCmdAbortErr.mca.xlc     = pFclCmd->pMediaCtx->xlcMode;

    traceLogCmdAbortErr.cpuId       = pJob->reqHdr.cpuId;

    /// jobInfo -- dw0
    traceLogCmdAbortErr.fclInfo.jobIdx  = pFclCmd->jobIdx;

    /// jobInfo -- dw1
    traceLogCmdAbortErr.fclInfo.nandOp      = pFclCmd->nandOp;
    traceLogCmdAbortErr.fclInfo.auCnt       = pFclCmd->pMediaCtx->auCount;
    traceLogCmdAbortErr.fclInfo.auId        = pError->field.dw2to5.DecSttMsg.decFail.AU_ID;
    traceLogCmdAbortErr.fclInfo.dataformat  = pFclCmd->pMediaCtx->dataFormat;
    traceLogCmdAbortErr.fclInfo.MMH         = pFclCmd->pMediaCtx->MMH;

    /// jobInfo -- dw2
    traceLogCmdAbortErr.fclInfo.trackId     = pFclCmd->attributes.bits.trackId;
    traceLogCmdAbortErr.fclInfo.flowCtrl    = pFclCmd->pMediaCtx->flowCtrl;
    traceLogCmdAbortErr.fclInfo.rim         = pFclCmd->pMediaCtx->raidInfo.rim;
    traceLogCmdAbortErr.fclInfo.raidCmd     = pFclCmd->pMediaCtx->raidInfo.raidCmd;
    traceLogCmdAbortErr.fclInfo.startRaidId = pFclCmd->pMediaCtx->raidInfo.startRaidId;

    /// jobInfo -- dw3
    traceLogCmdAbortErr.fclInfo.descId      = descId;

    /// jobInfo -- dw4
    traceLogCmdAbortErr.fclInfo.hwErrorCnt  = pFclCmd->hwErrorCount;

    /// Error Queue Information
    traceLogCmdAbortErr.errorQueue.dw0 = pError->dw[0];
    traceLogCmdAbortErr.errorQueue.dw1 = pError->dw[1];
    traceLogCmdAbortErr.errorQueue.dw2 = pError->dw[2];
    traceLogCmdAbortErr.errorQueue.dw3 = pError->dw[3];
    traceLogCmdAbortErr.errorQueue.dw4 = pError->dw[4];
    traceLogCmdAbortErr.errorQueue.dw5 = pError->dw[5];

    TRACELOG_RECORD_INFO(cTrFdCmdAbort, &traceLogCmdAbortErr, sizeof(TraceCmdAbort_t));
}
#endif
