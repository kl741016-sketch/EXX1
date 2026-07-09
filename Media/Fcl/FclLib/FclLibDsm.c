// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclLibDsm.c
*
* <High level interfaces of DSM>
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "FclLibDsm.h"
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "MemIo.h"
#include "HalNfid.h"
#include "RegDsm.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/
DTCM_DATA FclLibDsmQueueMgr_t gFclDsmQueueMgr;

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief this fucntion is used to initialize the DSM SQ and CQ packs for current _CORE_

    @param[in]                            void

    @return                               none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_DsmInitQueue(void)
{
    Error_t error = cEcNoError;
    uint32_t hwSqPackId = 0;
    uint32_t hwCqPackId = 0;
    uint32_t hwArqId = 0;
    uint32_t hwAcqId = 0;
    uint32_t sqUserNum;
    uint32_t cqUserNum;
    uint32_t arUserNum;
    uint32_t acUserNum;

    // Initialize the submission queue packs
    for (sqUserNum = 0; sqUserNum < USER_SQ_PACKS_CNT; sqUserNum++)
    {
        //Initialize the mapping between UserQueueId and HwQueueId ,in m7 core 0, use queue pack 4
        hwSqPackId = (_CORE_ * USER_SQ_PACKS_CNT) + sqUserNum;

        Debug_Log(cLogMedia, cLogInfo, ("DSM SQ Pack ID:%d\n", hwSqPackId));

        void *pSqDescFifoAddr = MEM_AllocDtcm(DSM_DESC_QUEUE_SIZE, 8);
        void *pSqHlbaFifoAddr = MEM_AllocSids(DSM_HLBA_QUEUE_SIZE, 8);
        void *pSqAuxFifoAddr  = MEM_AllocDtcm(DSM_SQ_AUX_QUEUE_SIZE, 8);
        void *pSqEcFifoAddr   = MEM_AllocSids(DSM_EC_CONFIG_QUEUE_SIZE, 8);

        ASSERT(pSqDescFifoAddr != NULL);
        ASSERT(pSqHlbaFifoAddr != NULL);
        ASSERT(pSqAuxFifoAddr != NULL);
        ASSERT(pSqEcFifoAddr != NULL);

        MEM_CLR(pSqDescFifoAddr, DSM_DESC_QUEUE_SIZE);
        MEM_CLR(pSqHlbaFifoAddr, DSM_HLBA_QUEUE_SIZE);
        MEM_CLR(pSqAuxFifoAddr, DSM_SQ_AUX_QUEUE_SIZE);
        MEM_CLR(pSqEcFifoAddr, DSM_EC_CONFIG_QUEUE_SIZE);
        gFclDsmQueueMgr.sqPacks[sqUserNum].pDescQueue = (HalFwQueueMgr_t*)pSqDescFifoAddr;
        gFclDsmQueueMgr.sqPacks[sqUserNum].pHlbaQueue = (HalFwQueueMgr_t*)pSqHlbaFifoAddr;
        gFclDsmQueueMgr.sqPacks[sqUserNum].pSqAuxDataQueue = (HalFwQueueMgr_t*)pSqAuxFifoAddr;
        gFclDsmQueueMgr.sqPacks[sqUserNum].pEcConfigQueue = (HalFwQueueMgr_t*)pSqEcFifoAddr;

        // Submission queue packs address and size configuration
        error |= HalDsm_SetQueueAddrAndSize(hwSqPackId, cDsmSqDescripterQueue, (HalFwQueueMgr_t*)pSqDescFifoAddr, DSM_DESC_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwSqPackId, cDsmSqAuxDataQueue, (HalFwQueueMgr_t*)pSqAuxFifoAddr, DSM_SQ_AUX_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwSqPackId, cDsmSqHlbaDataQueue, (HalFwQueueMgr_t*)pSqHlbaFifoAddr, DSM_HLBA_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwSqPackId, cDsmSqEcConfigureQueue, (HalFwQueueMgr_t*)pSqEcFifoAddr, DSM_EC_CONFIG_QUEUE_SIZE);

        // SQ packs associate to CQ pack
        HalDsm_SetSqPackAssociatedCqPack(cDsmPackTypeSq, hwSqPackId, hwSqPackId);

        // Submission queue FIFO weight configuration
        HalDsm_SetDescQueueWeight(hwSqPackId, 0xF);

        // Set interaction mode for descriptor queue in SQ Pack#sqNum, other queues can use the same interface
        // HalDsm_SetQueuePackInteractionMode(cDsmPackTypeSq, hwSqPackId, cDsmSqDescripterQueue, cDsmInteractionPointer);
    }

    // Initialize the completion queue packs
    for (cqUserNum = 0; cqUserNum < USER_CQ_PACKS_CNT; cqUserNum++)
    {
        //Initialize the mapping between UserQueueId and HwQueueId,in m7 core 0, use queue pack 4
        hwCqPackId = (_CORE_ * USER_CQ_PACKS_CNT) + cqUserNum;
        Debug_Log(cLogMedia, cLogInfo, ("DSM CQ Pack ID:%d\n", hwCqPackId));

        void *pCqCompleFifoAddr = MEM_AllocDtcm(DSM_TRK_COMPL_QUEUE_SIZE, 8);
        void *pCqAuxFifoAddr = MEM_AllocDtcm(DSM_CQ_AUX_QUEUE_SIZE, 8);
        void *pCqAdminFifoAddr = MEM_AllocSids(DSM_ADMIN_DATA_QUEUE_SIZE, 8);
        void *pCqNotifyFifoAddr = MEM_AllocSids(DSM_NOTI_QUEUE_SIZE, 8);
        void *pCqErrFifoAddr = MEM_AllocSids(DSM_ERROR_QUEUE_SIZE, 8);

        ASSERT(pCqCompleFifoAddr != NULL);
        ASSERT(pCqAuxFifoAddr != NULL);
        ASSERT(pCqAdminFifoAddr != NULL);
        ASSERT(pCqNotifyFifoAddr != NULL);
        ASSERT(pCqErrFifoAddr != NULL);

        MEM_CLR(pCqCompleFifoAddr, DSM_TRK_COMPL_QUEUE_SIZE);
        MEM_CLR(pCqAuxFifoAddr, DSM_CQ_AUX_QUEUE_SIZE);
        MEM_CLR(pCqAdminFifoAddr, DSM_ADMIN_DATA_QUEUE_SIZE);
        MEM_CLR(pCqNotifyFifoAddr, DSM_NOTI_QUEUE_SIZE);
        MEM_CLR(pCqErrFifoAddr, DSM_ERROR_QUEUE_SIZE);

        gFclDsmQueueMgr.cqPacks[cqUserNum].pTrkCmplQueue = (HalFwQueueMgr_t*)pCqCompleFifoAddr;
        gFclDsmQueueMgr.cqPacks[cqUserNum].pCqAuxDataQueue = (HalFwQueueMgr_t*)pCqAuxFifoAddr;
        gFclDsmQueueMgr.cqPacks[cqUserNum].pAdminDataQueue = (HalFwQueueMgr_t*)pCqAdminFifoAddr;
        gFclDsmQueueMgr.cqPacks[cqUserNum].pNotiQueue = (HalFwQueueMgr_t*)pCqNotifyFifoAddr;
        gFclDsmQueueMgr.cqPacks[cqUserNum].pErrorQueue = (HalFwQueueMgr_t*)pCqErrFifoAddr;

        // Completion queue packs address and size configuration
        error |= HalDsm_SetQueueAddrAndSize(hwCqPackId, cDsmCqTrackCompletionQueue, (HalFwQueueMgr_t*)pCqCompleFifoAddr, DSM_TRK_COMPL_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwCqPackId, cDsmCqErrorQueue, (HalFwQueueMgr_t*)pCqErrFifoAddr, DSM_ERROR_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwCqPackId, cDsmCqAuxDataQueue, (HalFwQueueMgr_t*)pCqAuxFifoAddr, DSM_CQ_AUX_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwCqPackId, cDsmCqAdminDataQueue, (HalFwQueueMgr_t*)pCqAdminFifoAddr, DSM_ADMIN_DATA_QUEUE_SIZE);
        error |= HalDsm_SetQueueAddrAndSize(hwCqPackId, cDsmCqNotificationQueue, (HalFwQueueMgr_t*)pCqNotifyFifoAddr, DSM_NOTI_QUEUE_SIZE);

        // Completion queue interrupt entry threshold configuration
        //error |= HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqTrackCompletionQueue, ENABLE);
        //error |= HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqErrorQueue, ENABLE);
        //error |= HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqNotificationQueue, ENABLE);

        // Set interaction mode for track completion queue in CQ Pack#sqNum, other queues can use the same interface
        // HalDsm_SetQueuePackInteractionMode(cDsmPackTypeCq, hwCqPackId, cDsmSqDescripterQueue, cDsmInteractionPointer);

        // Enable tack completion queue interrupt, other queues can use the same interface.
        // HalDsm_SetCqInterrupt(hwCqPackId, cDsmCqTrackCompletionQueue, 2, cDsmTickTimer1);
    }

    for (arUserNum = 0; arUserNum < USER_ABORT_REQ_QUEUE_CNT; arUserNum++)
    {
        //Initialize the mapping between UserQueueId and HwQueueId
        hwArqId = (_CORE_ * USER_ABORT_REQ_QUEUE_CNT) + arUserNum;

        Debug_Log(cLogMedia, cLogInfo, ("DSM Abort REQ Q ID:%d\n", hwArqId));

        void *pAbortReqFifoAddr = MEM_AllocSids(DSM_ABORT_REQ_QUEUE_SIZE, 8);

        MEM_CLR(pAbortReqFifoAddr, DSM_ABORT_REQ_QUEUE_SIZE);

        gFclDsmQueueMgr.abortReqQueue = (HalFwQueueMgr_t *)pAbortReqFifoAddr;

        // Submission queue packs address and size configuration
        error |= HalDsm_SetQueueAddrAndSize(hwArqId, cDsmAbortReqQueue, (HalFwQueueMgr_t *)pAbortReqFifoAddr, DSM_ABORT_REQ_QUEUE_SIZE);

        // Abort REQ Q associate to Abort CMPL Q
        HalDsm_SetSqPackAssociatedCqPack(cDsmPackTypeArq, hwArqId, hwArqId);

        //Enable the abort queue
        HalDsm_EnableAbortQueue(cDsmAbortReqQueue, TRUE, 1 << hwArqId);
    }

    for (acUserNum = 0; acUserNum < USER_ABORT_CMPL_QUEUE_CNT; acUserNum++)
    {
        //Initialize the mapping between UserQueueId and HwQueueId
        hwAcqId = (_CORE_ * USER_ABORT_CMPL_QUEUE_CNT) + acUserNum;

        Debug_Log(cLogMedia, cLogInfo, ("DSM Abort CMPL Q ID:%d\n", hwAcqId));

        void *pAbortCmplFifoAddr = MEM_AllocSids(DSM_ABORT_CMPL_QUEUE_SIZE, 8);

        MEM_CLR(pAbortCmplFifoAddr, DSM_ABORT_CMPL_QUEUE_SIZE);

        gFclDsmQueueMgr.abortCmplQueue = (HalFwQueueMgr_t *)pAbortCmplFifoAddr;

        // Submission queue packs address and size configuration
        error |= HalDsm_SetQueueAddrAndSize(hwAcqId, cDsmAbortCmplQueue, (HalFwQueueMgr_t *)pAbortCmplFifoAddr, DSM_ABORT_CMPL_QUEUE_SIZE);

        //Enable the abort completion queue
        HalDsm_EnableAbortQueue(cDsmAbortCmplQueue, TRUE, 1 << hwAcqId);
    }

    Debug_Log(cLogMedia, cLogInfo, ("DSM Queue Init Done :%s\n", (error) ? "FAIL" : "PASS"));
}
