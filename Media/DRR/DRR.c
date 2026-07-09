/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

// ============================================================================
//!
//! @file   DRR.h
//! @brief  Deficit Round Robin Code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "DRR.h"
#include "MemIo.h"
#include "SyncAck.h"
#include "SharedVarsSoc.h"
#include "FwConfig.h"
#include "WorkLoadLogRecord.h"

#if (MEDIA_DRR_ENABLE)

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
        DrrDieQueueInfo_t*  gpDrrDieQueueInfo;
        DrrDieDomainInfo_t* gpDrrDieDomainInfo;

        uint32_t            gDrrMaxDie;
        DrrDieQueueBmp_t*   gpDieQueueBmp;
static  DrrDieQueueBmp_t    gDomainBmp[DRR_DOMAIN_COUNT];
static  uint8_t             gDomainTable[DRR_QUEUE_COUNT];

static  uint16_t    gMaxVtCredit[DRR_DOMAIN_COUNT] = { 1000u, 1000u, 1000u, 1000u };
static  uint16_t    gWeight[DRR_DOMAIN_COUNT]      = {    1u,    1u,    1u,    1u };
static  uint8_t     gSuspendEn[DRR_DOMAIN_COUNT]   = { FALSE,  TRUE,  TRUE,  TRUE };

        uint8_t*    gLowerDomainIdx;
static  uint8_t*    gMinDomainIdx;
static  uint8_t*    gMaxDomainIdx;

        uint8_t*    gProgErasePushed;
        uint8_t*    gInternalReadPushed;

        uint32_t    gDrrDebug;

//-----------------------------------------------------------------------------
//  Imported data prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Push fio job to intermediate queue

    @param[in]  die             target die number
    @param[in]  qIdx            target queue number
    @param[in]  pDrrJob         fio job pointer to be pushed

    @return
**/
//-----------------------------------------------------------------------------
void Drr_PushJob(uint32_t die, uint32_t qIdx, FioJob_t* pDrrJob)
{
    DrrFio_t* pFifo = &(gpDrrDieQueueInfo[die].queueFifo[qIdx]);
    uint16_t fioIdx;

    ASSERT(pDrrJob != NULL);
    ASSERT(qIdx < DRR_QUEUE_COUNT);

    fioIdx = DRR_FIO_OFST(pDrrJob);
    if (pFifo->tail == WORD_MASK)
    {
        pFifo->head = pFifo->tail = fioIdx;
    }
    else
    {
        FioJob_t* pNextFifo = DRR_OFST_MSG(pFifo->tail);
        pNextFifo->next = pDrrJob;
        pFifo->tail = fioIdx;
    }

    gpDrrDieQueueInfo[die].dieJobCnt++;

    if (qIdx != DRR_WRITE_Q_IDX)
        gpDieQueueBmp[die].queueBmp[qIdx >> 5u] |= BIT(qIdx & 0x1F);
    else
        gpDieQueueBmp[die].queueBmp[DRR_WRITE_Q_GROUP_IDX] |= BIT(0u);
}

//-----------------------------------------------------------------------------
/**
    @brief Pop fio job from intermediate queue

    @param[in]  die             target die number
    @param[in]  qIdx            target queue number

    @return     FioJob_t*       pointer of popped fio job
**/
//-----------------------------------------------------------------------------
FioJob_t* Drr_PopJob(uint32_t die, uint32_t qIdx)
{
    DrrFio_t* pFifo = &(gpDrrDieQueueInfo[die].queueFifo[qIdx]);
    FioJob_t* pDrrJob = NULL;

    ASSERT(qIdx < DRR_QUEUE_COUNT);
    ASSERT(pFifo->head != WORD_MASK); //assert pop empty

    pDrrJob = DRR_OFST_MSG(pFifo->head);

    if (pFifo->head == pFifo->tail)
    {
        pFifo->head = pFifo->tail = WORD_MASK;
    }
    else
    {
        pFifo->head = DRR_FIO_OFST(pDrrJob->next);
    }

    pDrrJob->next = NULL;

    gpDrrDieQueueInfo[die].dieJobCnt--;

    if (pFifo->head == WORD_MASK)  //empty
    {
        if (qIdx != DRR_WRITE_Q_IDX)
            gpDieQueueBmp[die].queueBmp[qIdx >> 5u] &= ~(BIT(qIdx & 0x1F));
        else
            gpDieQueueBmp[die].queueBmp[DRR_WRITE_Q_GROUP_IDX] &= ~(BIT(0u));
    }

    return pDrrJob;
}

//-----------------------------------------------------------------------------
/**
    @brief Push fio job to intermediate queue

    @param[in]  die
    @param[in]  dmnIdx
    @param[in]  pDrrJob

    @return
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Drr_DomainPushJob(uint32_t die, uint32_t dmnIdx, FioJob_t* pDrrJob)
{
    DrrDieDomainInfo_t*   pDmnInfo = &gpDrrDieDomainInfo[die];

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    //Debug_Log(cLogDrr, cLogDebug, ("domain Push %d/%d\n", die, dmnIdx));
    #endif

    //ASSERT(die < gDrrMaxDie);
    ASSERT(dmnIdx < DRR_DOMAIN_COUNT);
    ASSERT(pDrrJob != NULL);

    if (pDmnInfo->tail[dmnIdx] == NULL)
    {
        pDmnInfo->head[dmnIdx] = pDmnInfo->tail[dmnIdx] = pDrrJob;
    }
    else
    {
        pDmnInfo->tail[dmnIdx]->next = pDrrJob;
        pDmnInfo->tail[dmnIdx] = pDrrJob;
    }

    pDmnInfo->jobCnt[dmnIdx]++;

    if (gLowerDomainIdx[die] == DRR_DOMAIN_COUNT ||
        gpDrrDieDomainInfo[die].vt[dmnIdx] < gpDrrDieDomainInfo[die].vt[gLowerDomainIdx[die]])
    {
        gLowerDomainIdx[die] = dmnIdx;
    }

    if (gMaxDomainIdx[die] == DRR_DOMAIN_COUNT)
        gMaxDomainIdx[die] = dmnIdx;

    if (gMinDomainIdx[die] == DRR_DOMAIN_COUNT)
        gMinDomainIdx[die] = dmnIdx;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop fio job from target domain

    @param[in]  die             target die
    @param[in]  dmnIdx          target domain

    @return     FioJob_t*       pointer of popped fio job
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE  FioJob_t* Drr_DomainPopJob(uint32_t die, uint32_t dmnIdx)
{
    DrrDieDomainInfo_t*   pDmnInfo = &gpDrrDieDomainInfo[die];
    FioJob_t*   pDrrJob = NULL;

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    //Debug_Log(cLogDrr, cLogDebug, ("domain pop %d/%d\n", die, dmnIdx));
    #endif

    //ASSERT(die < gDrrMaxDie);
    ASSERT(dmnIdx < DRR_DOMAIN_COUNT);
    ASSERT(pDmnInfo->jobCnt[dmnIdx]);

    pDrrJob = pDmnInfo->head[dmnIdx];

    if (pDrrJob == pDmnInfo->tail[dmnIdx])
    {
        pDmnInfo->head[dmnIdx] = pDmnInfo->tail[dmnIdx] = NULL;
    }
    else
    {
        pDmnInfo->head[dmnIdx] = pDrrJob->next;
    }

    pDrrJob->next = NULL;

    pDmnInfo->jobCnt[dmnIdx]--;

    return pDrrJob;
}

//-----------------------------------------------------------------------------
/**
    @brief SSDAE-A-15052-04_Bellrock_Host_IF_InternalReviewVer_03112022.pdf
           2.3.1  Scheduling Domain Configuration (Feature Identifier D0h)

            bits   description
            -----  -------------
            31:16  Maximum Virtual Credit in microseconds
            15:08  Weight: 0's based value
            07     Suspend Enable
            06:02  Reserved
            01:00  Scheduling Domain

    @param[in] dw11

    @return
**/
//-----------------------------------------------------------------------------
void Drr_DomainSchedCfgSet(uint32_t dw11)
{
    Dw11SchedulingDomainConfiguration_t* pPara = (Dw11SchedulingDomainConfiguration_t*) &dw11;
    uint32_t dmnIdx = pPara->SchedulingDomain;

    /**
        2023-05-31+FW+tech+meeting.pdf
        1. In XD6g, Read commands belong to Domain 0 can not suspend any Write/Erase command.
        2. Host read in domain 0 can not suspend.
        3. FX1 will keep XD6g Host IF spec (i.e. Domain 0 Suspend Enable = True)
    **/

    gMaxVtCredit[dmnIdx] = pPara->MaximumVirtualCredit;
    gWeight[dmnIdx] = pPara->Weight + 1u;

    if (dmnIdx != DRR_DOMAIN_0)
        gSuspendEn[dmnIdx] = pPara->SuspendEnable;

    Debug_Log(cLogDrr, cLogDebug, ("D0, %d %d %d %d\n",
                                dmnIdx,
                                gMaxVtCredit[dmnIdx],
                                gWeight[dmnIdx],
                                gSuspendEn[dmnIdx]));
}

//-----------------------------------------------------------------------------
/**
    @brief SSDAE-A-15052-04_Bellrock_Host_IF_InternalReviewVer_03112022.pdf
           2.3.2  Scheduling Domain Assignment (Feature Identifier D1h)

            bits   description
            -----  -------------
            31:16  Queue Identifier (QID)
            15:02  Reserved
            01:00  Scheduling Domain

            QID starts with 01h and shall not exceed the value reported in the Number of Queues
            feature for I/O Submission Queues (i.e., 128 in Bellrock1).
            If QID value is 0h or larger than Number of Queues, the controller returns an error of Invalid Field in Command.

    @param[in] dw11

    @return
**/
//-----------------------------------------------------------------------------
void Drr_DomainSchedAssign(uint32_t dw11)
{
    Dw11SchedulingDomainAssignment_t* pPara = (Dw11SchedulingDomainAssignment_t*) &dw11;
    uint32_t qIdx = pPara->QID - 1u;
    uint32_t dmnIdx = pPara->SchedulingDomain;

    gDomainBmp[gDomainTable[qIdx]].queueBmp[qIdx >> 5u] &= ~BIT(qIdx & 0x1F);
    gDomainBmp[dmnIdx].queueBmp[qIdx >> 5u] |= BIT(qIdx & 0x1F);
    gDomainTable[qIdx] = dmnIdx;
    Debug_Log(cLogDrr, cLogDebug, ("D1, qIdx|%d, d|%d\n", qIdx, dmnIdx));
}

//-----------------------------------------------------------------------------
/**
    @brief

    @param[in]  die
    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Drr_JobClassify(FioJob_t* pJob)
{
    uint32_t die = pJob->reqHdr.die / (SCHED_BE_CPU_NUM);
    uint32_t opCode = pJob->reqHdr.op;
    uint32_t qIdx = DRR_WRITE_Q_IDX;
    uint32_t dmnIdx = DRR_DOMAIN_0;
    uint32_t cacheSize;

    uint32_t byteCount, blockCnt;
    uint64_t copySrc, copyDest;
    bool     DmacGenBcrc;
    Error_t  error = cEcNoError;

    ASSERT(die < gDrrMaxDie);

    if (opCode == cReqMediaDmacZeroBuf)
    {
        if (XOR_CQ_FREE_FASTPEEK())
        {
            copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
            copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2));

            cacheSize   = gAuFmtSize[pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux];
            byteCount   = pJob->sq.paaCnt * cacheSize;
            blockCnt    = 1;
            DmacGenBcrc = FALSE;
            // #endif
            error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, byteCount, blockCnt, DmacGenBcrc, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, 0);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            if (error)
                Debug_Log(cLogDrr, cLogDebug, ("ZeroBuf XOR Err\n"));
            return cEcNoError;
        }
        else
        {
            return cEcOutOfResources;
        }
    }

    if (opCode == cReqMediaDmacWriteBuf)
    {
        if (XOR_CQ_FREE_FASTPEEK())
        {
            copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
            copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2));
            cacheSize = gFcl.flcEcuAuFmtInfo[pJob->reqHdr.auFmt].ecuFmtHlbuSize;
            byteCount = (pJob->sq.paaCnt * cacheSize);
            error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, byteCount, 1, 0, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, 0);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            if (error)
                Debug_Log(cLogDrr, cLogDebug, ("WBuf XOR Err\n"));
            return cEcNoError;
        }
        else
        {
            return cEcOutOfResources;
        }
    }

    pJob->sq.flag |= FIO_F_SUSPEND_ENABLE;

    if (opCode <= cReqMediaCmdTypeReadEnd)
    {
        if (opCode == cReqMediaRead)
        {
            qIdx = pJob->reqHdr.sqId % NUMBER_OF_FW_IO_QUEUE;
            dmnIdx = gDomainTable[qIdx];
        }

        // if (gSuspendEn[dmnIdx] == FALSE)
        //     pJob->sq.flag &= ~(FIO_F_SUSPEND_ENABLE);
    }

    if (gpDrrDieDomainInfo[die].jobCnt[dmnIdx] == 0u)
    {
        if (gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD)
        {
            return cEcOutOfResources;
        }
        else if (gActiveDie[pJob->reqHdr.die] < MAX_ACTIVE_DIE_CNT)
        {
            if (opCode > cReqMediaCmdTypeReadEnd)
            {
                if (gProgErasePushed[die] < MAX_FCT_PROGRAM_ERASE_CNT)
                {
                    return Media_IssueJob(pJob);
                }
            }
            else if (opCode >= cReqMediaReadLowPriority)
            {
                if (gInternalReadPushed[die] < MAX_FCT_INTERNAL_READ_CNT)
                {
                    return Media_IssueJob(pJob);
                }
            }
            else
            {
                return Media_IssueJob(pJob);
            }
        }
        else
        {
            /* Empty statement, pJob will be pushed to Domain queue or DRR queue */
        }
    }

    if (gpDrrDieDomainInfo[die].jobCnt[dmnIdx] < DRR_DOMAIN_FIFO_SIZE)
    {
        Drr_DomainPushJob(die, dmnIdx, pJob);
    }
    else
    {
        Drr_PushJob(die, qIdx, pJob);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Reference:
            Google SSD Scheduling Requirements for Vendor v1.3 (TTD_2458).pdf
            SSDAE-A-15052-04_Bellrock_Host_IF_InternalReviewVer_03112022.pdf


           Notes
           1. Pick the job from lowest VT domain (only consider domains which has jobs)

           2. Suspend Enable indicates a configuration that Read commands on this domain can
              suspend prior Write/Erase command when the Read commands have higher priority than
              the Write/Erase command.

           3. Write/Erase commands always use Domain 0 internally regardless of used SQ as well as
              other internal NAND accesses.  Therefore, Read commands belong to Domain 0 cannot
              suspend any Write/Erase command.

           4. Maximum Virtual Credit indicates an acceptable gap between Virtual Time of this domain
              (VTcur) and Virtual Time of the domain which has the largest Virtual Time (VTmax).  If the
              gap between VTcur and VTmax becomes larger than Maximum Virtual Credit of this
              domain, VTcur is updated to value (VTmax - Maximum Virtual Credit) immediately.

    @param[in]  die

    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Drr_IssueDomainJob(uint32_t die)
{
    DrrDieDomainInfo_t* pDieDmnInfo = &gpDrrDieDomainInfo[die];
    FioJob_t*           pDrrJob = NULL;
    int                 dmnIdx = DRR_DOMAIN_0;
    uint32_t            lowerVtDmnIdx = gLowerDomainIdx[die];
    uint32_t            maxVt = 0u;
    uint32_t            minVt = DWORD_MASK;
    uint32_t            tmpLowerVt = DWORD_MASK;

    uint32_t            currVt = 0u;
    uint32_t            weightVt = 0u;
    uint32_t            opCode = 0u;
    DrrDieDomainInfo_t* pLowerVtDmnInfo = &(gpDrrDieDomainInfo[die]);

    maxVt = pDieDmnInfo->vt[gMaxDomainIdx[die]];

    // < -------------------------------------------------------------------------------------------------------------->
    //   Prepare weightVt
    // < -------------------------------------------------------------------------------------------------------------->
    pDrrJob = pLowerVtDmnInfo->head[lowerVtDmnIdx];
    opCode = pDrrJob->reqHdr.op;

    if (opCode <= cReqMediaCmdTypeReadEnd)
    {
        weightVt = DRR_READ_VT;
    }
    else if (opCode <= cReqMediaCmdTypeWriteEnd)
    {
        weightVt = DRR_WRITE_VT;
    }
    else if (opCode <= cReqMediaCmdTypeEraseEnd)
    {
        weightVt = DRR_ERASE_VT;
    }
    else
    {
        //D_PRINTF("Err op|%d, %d, %d, %d\n", opCode, gLowerDomainIdx[die], gMinDomainIdx[die], gMaxDomainIdx[die]);
        ASSERT(0u);
    }

    weightVt = weightVt / gWeight[lowerVtDmnIdx];

    // < -------------------------------------------------------------------------------------------------------------->
    //   Issue Job
    // < -------------------------------------------------------------------------------------------------------------->
    Drr_DomainPopJob(die, lowerVtDmnIdx);

    if ((gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD) || (Media_IssueJob(pDrrJob)))
    {
        //Debug_Log(cLogDrr, cLogDebug, ("[DRR] DSM NG\n"));
        Fio_PushJob(FIO_JOB_POOL_URGENT, pDrrJob);
    }

    // < -------------------------------------------------------------------------------------------------------------->
    //   Handle virtual time
    // < -------------------------------------------------------------------------------------------------------------->
    // Check VT exceeds DWORD_MASK
    if (weightVt >= (DWORD_MASK - pLowerVtDmnInfo->vt[lowerVtDmnIdx]))
    {
        #if 0
        Debug_Log(cLogDrr, cLogDebug, ("pick vt reset\n"));
        Debug_Log(cLogDrr, cLogDebug, ("  0x%X 0x%X 0x%X 0x%X, 0x%X\n",
                        pDieDmnInfo->vt[0],
                        pDieDmnInfo->vt[1],
                        pDieDmnInfo->vt[2],
                        pDieDmnInfo->vt[3],
                        minVt));
        #endif

        minVt = pDieDmnInfo->vt[gMinDomainIdx[die]];
        maxVt = 0u;

        for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
        {
            pDieDmnInfo->vt[dmnIdx] -= minVt;

            if (pDieDmnInfo->vt[dmnIdx] > maxVt)
            {
                maxVt = pDieDmnInfo->vt[dmnIdx];
                gMaxDomainIdx[die] = dmnIdx;
            }
        }

        #if 0
        Debug_Log(cLogDrr, cLogDebug, ("  0x%X 0x%X 0x%X 0x%X\n",
                        pDieDmnInfo->vt[0],
                        pDieDmnInfo->vt[1],
                        pDieDmnInfo->vt[2],
                        pDieDmnInfo->vt[3]));
        #endif
    }

    pLowerVtDmnInfo->vt[lowerVtDmnIdx] += weightVt;

    if (pLowerVtDmnInfo->vt[lowerVtDmnIdx] > maxVt)
    {
        gMaxDomainIdx[die] = gLowerDomainIdx[die];
        maxVt = pLowerVtDmnInfo->vt[lowerVtDmnIdx];
    }

    // < -------------------------------------------------------------------------------------------------------------->
    //   Pull 1 job from SQ to domainQ
    // < -------------------------------------------------------------------------------------------------------------->
    if (gpDrrDieQueueInfo[die].dieJobCnt)
    {
        FioJob_t*          pDrrJob = NULL;
        uint32_t           currQueue = pDieDmnInfo->currQueue[lowerVtDmnIdx];
        uint32_t           qBmpGrpIdx = currQueue >> 5u;
        uint32_t           queueBmp = 0u;
        uint32_t           loopCnt = 0u;

        DrrDieQueueBmp_t*  pDieQueueBmp = &(gpDieQueueBmp[die]);
        DrrDieQueueBmp_t*  pDomainBmp = &(gDomainBmp[lowerVtDmnIdx]);

        // check queue bitmap by group
        while (TRUE)
        {
            queueBmp = pDieQueueBmp->queueBmp[qBmpGrpIdx] & pDomainBmp->queueBmp[qBmpGrpIdx];

            if (loopCnt == 0u && qBmpGrpIdx != DRR_WRITE_Q_GROUP_IDX)
                queueBmp &= ~(DWORD_MASK << (currQueue & 0x1F));  // DRR start from the current queue + 1

            if (queueBmp)
            {
                currQueue = (qBmpGrpIdx << 5u) + (31UL - __clz(queueBmp));
                pDieDmnInfo->currQueue[lowerVtDmnIdx] = currQueue;

                pDrrJob = Drr_PopJob(die, currQueue);
                Drr_DomainPushJob(die, lowerVtDmnIdx, pDrrJob);

                break;
            }

            if (++loopCnt > DRR_GRP_CNT) // extra 1 group count loop
                break;

            if (++qBmpGrpIdx >= DRR_GRP_CNT)
                qBmpGrpIdx = 0u;
        }
    }

    // < -------------------------------------------------------------------------------------------------------------->
    //   Handle VT Gap with VTmax, update gMinDomainIdx and gLowerDomainIdx.
    // < -------------------------------------------------------------------------------------------------------------->
    minVt = DWORD_MASK;
    lowerVtDmnIdx = DRR_DOMAIN_COUNT;
    gLowerDomainIdx[die] = DRR_DOMAIN_COUNT;

    for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
    {
        if ((maxVt - pDieDmnInfo->vt[dmnIdx]) > gMaxVtCredit[dmnIdx])
        {
            //Debug_Log(cLogDrr, cLogDebug, ("update vt gap\n"));
            pDieDmnInfo->vt[dmnIdx] = maxVt - gMaxVtCredit[dmnIdx];
        }

        currVt = pDieDmnInfo->vt[dmnIdx];
        if (pDieDmnInfo->jobCnt[dmnIdx] && (lowerVtDmnIdx == DRR_DOMAIN_COUNT || tmpLowerVt > currVt))
        {
            lowerVtDmnIdx = dmnIdx;
            tmpLowerVt = currVt;
            gLowerDomainIdx[die] = dmnIdx;
        }

        if (pDieDmnInfo->vt[dmnIdx] < minVt)
        {
            minVt = pDieDmnInfo->vt[dmnIdx];
            gMinDomainIdx[die] = dmnIdx;
        }
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief

    @param[in]  die

    @return
**/
//-----------------------------------------------------------------------------
void Drr_OneTimeInit(void)
{
    uint32_t  die = 0u;
    uint32_t  qIdx = 0u;
    uint32_t  dmnIdx = DRR_DOMAIN_0;

    gDrrMaxDie = gNfInfo.numDie / SCHED_BE_CPU_NUM;

    #if (SCHED_BE_CPU_NUM == 3u)
    /**
        For 3 media CPUs, +1 gDrrMaxDie to general fix total die per CPU for difference capacity.

        =====================================================================================
        BiCS6
        =====================================================================================
                                                           B0   B1   B2            gDrrMaxDie
        4TB,  Die|32,  FW die|0~31,  Die/CPU | 32/3  = 10  (11 + 11 + 10 =  32)   10 + 1 = 11
        8TB,  Die|64,  FW die|0~63,  Die/CPU | 64/3  = 21  (22 + 21 + 21 =  64)   21 + 1 = 22
        16TB, Die|128, FW die|0~127, Die/CPU | 128/3 = 42  (43 + 43 + 42 = 128)   42 + 1 = 43

        =====================================================================================
        BiCS5
        =====================================================================================
                                                          B0   B1   B2            gDrrMaxDie
        4TB,  Die|64,  FW die|0~63,  Die/CPU | 64/3  = 21  (22 + 21 + 21 =  64)   21 + 1 = 22
        8TB,  Die|128, FW die|0~127, Die/CPU | 128/3 = 42  (43 + 43 + 42 = 127)   42 + 1 = 43
        16TB, Die|256, FW die|0~255, Die/CPU | 256/3 = 85  (86 + 85 + 85 = 256)   85 + 1 = 86
    **/
    gDrrMaxDie++;
    #endif

    /**
        Allocate size (size*gDrrMaxDie)

        =====================================================================================
        BiCS6
        =====================================================================================
        DTCM
                            sizeof | 4TB (sz*11)     | 8TB (sz*22)     | 16TB (sz*43)
        ----------------------------------------------------------------------------------
        gpDrrDieDomainInfo  56     | 56*11   = 616   | 56*22   = 1232  | 56*43   = 2408
        gpDieQueueBmp       20     | 20*11   = 220   | 20*22   =  440  | 20*43   =  860
        ----------------------------------------------------------------------------------
        total               76    |            836   |           1672  |           3268
        ----------------------------------------------------------------------------------

        IDS
        gpDrrDieQueueInfo   1036   | 1036*11 = 11396 | 1036*22 = 22792 | 1036*43 = 44548


        =====================================================================================
        BiCS5
        =====================================================================================
        DTCM
                            sizeof | 4TB (sz*22)     | 8TB (sz*43)     | 16TB (sz*86)
        ----------------------------------------------------------------------------------
        gpDrrDieDomainInfo  56     | 56*22   = 1232  | 56*43   = 2408  | 56*86   = 4816
        gpDieQueueBmp       20     | 20*22   =  440  | 20*43   =  860  | 20*86   = 1720
        ----------------------------------------------------------------------------------
        total               76     |          1672   |           3268  |           6536
        ----------------------------------------------------------------------------------

        IDS
        gpDrrDieQueueInfo   520    | 520*22  = 11440 | 520*43  = 22360 | 520*86  = 44720

    **/
    gpDrrDieDomainInfo = (DrrDieDomainInfo_t*)MEM_AllocDtcm(sizeof(DrrDieDomainInfo_t) * gDrrMaxDie, 4);
    gpDieQueueBmp      = (DrrDieQueueBmp_t*)  MEM_AllocDtcm(sizeof(DrrDieQueueBmp_t)   * gDrrMaxDie, 4);
    gpDrrDieQueueInfo  = (DrrDieQueueInfo_t*) MEM_AllocSids(sizeof(DrrDieQueueInfo_t)  * gDrrMaxDie, 4);
    //gpDrrDieQueueInfo  = (DrrDieQueueInfo_t*) MEM_AllocDtcm(sizeof(DrrDieQueueInfo_t)  * gDrrMaxDie, 4);

    MEM_CLR(gpDrrDieQueueInfo , sizeof(DrrDieQueueInfo_t)      * gDrrMaxDie);
    MEM_CLR(gpDrrDieDomainInfo, sizeof(DrrDieDomainInfo_t)     * gDrrMaxDie);
    MEM_CLR(gpDieQueueBmp     , sizeof(DrrDieQueueBmp_t)       * gDrrMaxDie);

    gLowerDomainIdx = (uint8_t*)MEM_AllocDtcm(sizeof(uint8_t)  * gDrrMaxDie, 4);
    gMinDomainIdx   = (uint8_t*)MEM_AllocDtcm(sizeof(uint8_t)  * gDrrMaxDie, 4);
    gMaxDomainIdx   = (uint8_t*)MEM_AllocDtcm(sizeof(uint8_t)  * gDrrMaxDie, 4);

    MEM_SET(gLowerDomainIdx, DRR_DOMAIN_COUNT, sizeof(uint8_t) * gDrrMaxDie);
    MEM_SET(gMinDomainIdx  , DRR_DOMAIN_COUNT, sizeof(uint8_t) * gDrrMaxDie);
    MEM_SET(gMaxDomainIdx  , DRR_DOMAIN_COUNT, sizeof(uint8_t) * gDrrMaxDie);

    gProgErasePushed = (uint8_t*)MEM_AllocDtcm(sizeof(uint8_t) * gDrrMaxDie, 4);
    gInternalReadPushed = (uint8_t*)MEM_AllocDtcm(sizeof(uint8_t) * gDrrMaxDie, 4);
    MEM_CLR(gProgErasePushed , sizeof(uint8_t) * gDrrMaxDie);
    MEM_CLR(gInternalReadPushed , sizeof(uint8_t) * gDrrMaxDie);

    for (qIdx = 0u; qIdx < DRR_QUEUE_COUNT-1u; qIdx++)
    {
        dmnIdx = DRR_DOMAIN_1;
        gDomainTable[qIdx] = dmnIdx;
        gDomainBmp[dmnIdx].queueBmp[qIdx >> 5u] |= BIT(qIdx & 0x1F);
    }

    for (qIdx = 0u; qIdx < gDrrMaxDie; qIdx++)
    {
        MEM_SET(&gpDrrDieQueueInfo[qIdx].queueFifo[0], 0xFF, sizeof(DrrFio_t) * DRR_QUEUE_COUNT);
    }

    /**
        Reference: Google SSD Scheduling Requirements for Vendor v1.3 (TTD_2458).pdf
        Write/Erase commands always use Domain 0 internally regardless of used SQ as well as
        other internal NAND accesses.
    **/
    gDomainTable[DRR_WRITE_Q_IDX] = DRR_DOMAIN_0;
    gDomainBmp[DRR_DOMAIN_0].queueBmp[DRR_WRITE_Q_GROUP_IDX] |= BIT(0u);

    gDrrDebug = 0;
}

//-----------------------------------------------------------------------------
/**
    @brief

    @param[in]  die

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void Drr_DumpInfo(uint32_t inputDie, uint32_t para2)
{
    DrrDieQueueInfo_t*  pDieQueueInfo;
    DrrDieDomainInfo_t* pDieDomainInfo;
    mDrrDomain_e        dmnIdx;
    uint32_t            qIdx;
    uint32_t            idx;
    uint32_t            die = 0;
    uint32_t            maxDie = gDrrMaxDie;

    Debug_Log(cLogDrr, cLogDebug, ("=== DRR Dump Info ===\n"));

    if (inputDie == 0xFF)
    {
        // print all die
        die = 0;
        maxDie = gDrrMaxDie;
    }
    else
    {
        // print single die
        if (inputDie > gDrrMaxDie)
        {
            Debug_Log(cLogDrr, cLogDebug, ("error die!\n"));
            return ;
        }

        die = inputDie;
        maxDie = inputDie+1;
    }

    // Queue Info
    if (para2)
    {
        Debug_Log(cLogDrr, cLogDebug, ("[Q] Qcnt|%d \n", DRR_QUEUE_COUNT));
        for (qIdx = 0u; qIdx < DRR_QUEUE_COUNT; qIdx++)
        {
            //Debug_Log(cLogDrr, cLogDebug, ("  Q|%d D|%d j|%d\n", qIdx, gDomainTable[qIdx], pDieQueueInfo->queueFifo[qIdx].jobCnt));
            Debug_Log(cLogDrr, cLogDebug, ("  Q|%d D|%d\n", qIdx, gDomainTable[qIdx]));
        }
    }

    // DomainTable Bitmap
    if (para2)
    {
        for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
        {
            Debug_Log(cLogDrr, cLogDebug, ("DomainTblBmp[%d]\n", dmnIdx));
            for (idx = 0u; idx < DRR_GRP_CNT; idx++)
                Debug_Log(cLogDrr, cLogDebug, ("  %X\n", gDomainBmp[dmnIdx].queueBmp[idx]));
        }
    }

    // Domain config
    if (para2)
    {
        Debug_Log(cLogDrr, cLogDebug, ("DmnCfg\n", dmnIdx));
        for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
        {
            Debug_Log(cLogDrr, cLogDebug, ("  [%d] v|%d w|%d s|%d\n",
                            idx,
                            gMaxVtCredit[dmnIdx],
                            gWeight[dmnIdx],
                            gSuspendEn[dmnIdx]));
        }
    }

    if (para2)
    {
        Debug_Log(cLogDrr, cLogDebug, ("gDrrMaxDie|%d\n", gDrrMaxDie));
        Debug_Log(cLogDrr, cLogDebug, ("sz|%d, sz|%d\n", sizeof(DrrDieDomainInfo_t), sizeof(DrrDieDomainInfo_t) * gDrrMaxDie));
        Debug_Log(cLogDrr, cLogDebug, ("sz|%d, sz|%d\n", sizeof(DrrDieQueueBmp_t)  , sizeof(DrrDieQueueBmp_t)   * gDrrMaxDie));
        Debug_Log(cLogDrr, cLogDebug, ("sz|%d, sz|%d\n", sizeof(DrrDieQueueInfo_t) , sizeof(DrrDieQueueInfo_t)  * gDrrMaxDie));
    }

    for ( ; die < maxDie; die++)
    {
        pDieDomainInfo = &gpDrrDieDomainInfo[die];

        // Domain Info
        Debug_Log(cLogDrr, cLogDebug, ("[Dmn] Die|%d\n", die));
        for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
        {
            Debug_Log(cLogDrr, cLogDebug, ("  D|%d v|0x%X l|0x%X j|%d\n", dmnIdx, pDieDomainInfo->vt[dmnIdx], gLowerDomainIdx[die], pDieDomainInfo->jobCnt[dmnIdx]));
        }

        // Queue Bitmap
        Debug_Log(cLogDrr, cLogDebug, ("DieQueueBmp\n"));
        for (idx = 0u; idx < DRR_GRP_CNT; idx++)
        {
            Debug_Log(cLogDrr, cLogDebug, ("  [%d] %X\n", idx, gpDieQueueBmp[die].queueBmp[idx]));
        }

        Debug_Log(cLogDrr, cLogDebug, ("Q jobCnt|%d\n\n", gpDrrDieQueueInfo[die].dieJobCnt));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief

    @param[in]  para0, para1, para2, para3

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE
void Drr_Debug(uint32_t para0, uint32_t para1, uint32_t para2, uint32_t para3)
{
    switch(para0)
    {
        case 0:
            //uart cmd: drr 1
            Drr_DumpInfo(para1, para2);
        break;

        case 1:
        {
            //uart cmd: drr 1 1 0 FFFF0000
            gpDrrDieDomainInfo[para1].vt[0] = para2;
            gpDrrDieDomainInfo[para1].vt[1] = para2;
            gpDrrDieDomainInfo[para1].vt[2] = para2;
            gpDrrDieDomainInfo[para1].vt[3] = para2;
            Debug_Log(cLogDrr, cLogDebug, ("set d|%d, vt|0x%X\n", para1, para2));
        }
        break;

        case 2:
        {
        }
        break;

        case 3:
        {
            //uart cmd: drr F 3 1
            gDrrDebug = para1;
            Debug_Log(cLogDrr, cLogDebug, ("gDrrDebug|%d\n", gDrrDebug));
        }
        break;

        default:
            Drr_DumpInfo(para1, para2);
        break;
    }
}

#endif
