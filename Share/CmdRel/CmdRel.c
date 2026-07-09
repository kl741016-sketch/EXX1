// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
/***********************************************************************************
*
* @file Cpu.c
*
* The Cpu module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "CmdRel.h"
#include "HalFwQueueMgr.h"
#include "NvmeFwia.h"
#include "HalNvmeCsrm.h"
#include "NvmeFetchCmd.h"
#include "HalNvmeBsrm.h"
#include "NvmeAdminCommands.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
#if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
extern uint32_t gBufferXferCnt;
#endif
/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE Error_t StartIoCmdDataXfer(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//MultiChunkMgr_t gMultiChunkMgr;
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Cpu initialization.

    @param[in]  @param[in]   spinlockBase   Spin lock base address.

    @return     void
**/
//-----------------------------------------------------------------------------

HalFwQueueMgr_t* Fwia_InitSq(uint32_t qIndex, uint32_t entrySize, uint32_t entryCnt)
{
    if (qIndex >= cNvmeFwiaSqCqMaxNumber)
    {
        return NULL;
    }

    if ((0 == entrySize) || (0 == entryCnt))
    {
        return NULL;
    }

    //Init SQ
    uint32_t queueSize = entrySize * entryCnt;
    uint32_t queueBufferSize = NVME_FWIA_GET_TOTAL_QUEUE_SIZE(queueSize * sizeof(uint32_t));
    void* pSqTcmAddr = MEM_AllocDtcm(queueBufferSize, NVME_FWIA_QUEUE_ALIGN);

    ASSERT(pSqTcmAddr != NULL);
    MEM_CLR(pSqTcmAddr, queueBufferSize);
    Error_t result = HalNvme_FwiaInitSq(qIndex, queueSize, entrySize, (HalFwQueueMgr_t *)pSqTcmAddr);

    if (cEcNoError != result)
    {
        return NULL;
    }

    Debug_Log(cLogHost, cLogInfo, ("create FWIA SQ(0x%x), address(0x%x)!\n", qIndex, pSqTcmAddr));
    //Debug_DumpMemU32((uint32_t)pSqTcmAddr, sizeof(HalFwQueueMgr_t));

    return (HalFwQueueMgr_t *)pSqTcmAddr;
}


HalFwQueueMgr_t *Fwia_InitCq(uint32_t qIndex, uint32_t cqEntryNum)
{
    if (qIndex >= cNvmeFwiaSqCqMaxNumber)
    {
        return NULL;
    }

    uint32_t queueSize = cqEntryNum;
    uint32_t queueBufferSize = NVME_FWIA_GET_TOTAL_QUEUE_SIZE(queueSize * sizeof(uint32_t));
    void* pCqTcmAddr = NULL;
    pCqTcmAddr = MEM_AllocDtcm(queueBufferSize, NVME_FWIA_QUEUE_ALIGN);
    ASSERT(pCqTcmAddr != NULL);
    MEM_CLR(pCqTcmAddr, queueBufferSize);

    Error_t result = HalNvme_FwiaInitCq(qIndex, queueSize, (HalFwQueueMgr_t *)pCqTcmAddr);
    if (cEcNoError != result)
    {
        return NULL;
    }

    Debug_Log(cLogHost, cLogInfo, ("create FWIA CQ(0x%x), address(0x%x)!\n", qIndex, pCqTcmAddr));
    //Debug_DumpMemU32((uint32_t)pCqTcmAddr, sizeof(HalFwQueueMgr_t));

    return (HalFwQueueMgr_t *)pCqTcmAddr;
}

Error_t Fwia_PresetIoCmdQueue(HalFwQueueMgr_t *pQueueInfo)
{
    if (NULL == pQueueInfo)
    {
        return cEcIllegalRequest;
    }

    NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)((uint32_t)pQueueInfo + sizeof(HalFwQueueMgr_t));
    uint32_t cmdCnt = pQueueInfo->sq.queueSize / NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t);

    for (uint32_t i = 0; i < cmdCnt; i++)
    {
        pCmd->dw1.dwId = 1;
        pCmd->dw1.did = cHwCsrm;
        pCmd->dw1.format = cFwiaHwIoCmd;
        pCmd->dw1.dataMask = 0;

        pCmd->rcaWca.did = cRcaFifo;
        pCmd->rcaWca.dw1v = 0;
        pCmd->rcaWca.dw2v = 0;
        pCmd++;
    }
    return cEcNoError;
}

ATTR_ALWAYS_INLINE Error_t StartIoCmdDataXfer(const XferRequest_t* pRequest, HalFwQueueMgr_t *pQueueInfo)
{
    if (pRequest == NULL)
    {
        return cEcIllegalRequest;
    }

    Error_t ret = cEcNoError;

    #if (FWIA_EN)
    {
        #if (HOST_LOG_DUMP)
        Debug_Log(cLogHost, cLogDebug, ("FWIA XFER\n"));
        #endif

        if (pRequest->attr.b.flowCtrl == cXferFwll)
        {
            if (pRequest->attr.b.multiChunk)
            {
                HalNvme_ProgramHwIoSramByFifo(pRequest->attr.b.cmdId, 0, HW_IO_DW0_RM_POSITION, HW_IO_DW0_RM_POSITION);
                ret = HalNvme_UpdateHwIoSramForMultiChunk(pRequest);
            }
            // ret = HalNvme_TransferIoCmdDataByFwia(pRequest, pQueueInfo);
            ret = HALNVME_TRANSFER_IO_DATA(pRequest, pQueueInfo);

            if (pRequest->attr.b.direction == cXferD2h)
            {
                HalNvme_BsrmSetRdrbm0(pRequest->attr.b.cmdId);
            }
        }
        else
        {
            if (pRequest->attr.b.multiChunk)
            {
                HalNvme_ProgramHwIoSramByFifo(pRequest->attr.b.cmdId, 0, 0, HW_IO_DW0_RM_POSITION);
                ret = HalNvme_UpdateHwIoSramForMultiChunk(pRequest);
            }

            if (smFctActNvmeEnable)
            {
                if (pRequest->attr.b.multiChunk == 1)
                {
                    ret = HalNvme_TransferHwllReadDataByFwia(pRequest, pQueueInfo);
                }
            }
            else
            {
                ret = HalNvme_TransferHwllReadDataByFwia(pRequest, pQueueInfo);
            }
        }
    }
    #else
    {
        if (pRequest->attr.b.flowCtrl == cXferFwll)
        {
            HalNvme_ProgramHwIoSramByFifo(pRequest->attr.b.cmdId, 1, (uint32_t)(pRequest->bufDesc.ssdIndex | (pRequest->bufDesc.segment << 24)), U32_ALL_BIT_SET);
        }

        ret = HalNvme_TransferIoCmdDataByFifo(pRequest);

        if ((pRequest->attr.b.direction == cXferD2h) && (pRequest->attr.b.flowCtrl == cXferFwll))
        {
            HalNvme_BsrmSetRdrbm0(pRequest->attr.b.cmdId);
        }
    }
    #endif
    return ret;

}
#if _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN

ATTR_ALWAYS_INLINE Error_t TransferOne(MsgRW_t* pCtx, HalFwQueueMgr_t *pQueueInfo, MultiChunkRequest_t* pMultiChunkRequest)
{
    Error_t error;
    XferRequest_t xferRequest = {0};
    // MEM_CLR((void*)&xferRequest, sizeof(XferRequest_t));

    xferRequest.attr.b.cmdId     = pCtx->xferEntry.hostCmdId;
    xferRequest.attr.b.direction = pCtx->xferEntry.direction;
    xferRequest.attr.b.flowCtrl  = pCtx->flowCtrl;
    //xferRequest.attr.b.cmdType   = pCtx->cmdType;
    // xferRequest.attr.b.zeroize   = 0;//pCtx->zeroCmd;

    #if (MULTI_CHUNK_ENABLE)
    if (pMultiChunkRequest != NULL)
    {
        xferRequest.attr.b.multiChunk = pMultiChunkRequest->multiChunk;
    }
    #endif

    //TODO:  need consider
    xferRequest.bufDesc.ssdIndex       = (uint16_t)pCtx->ssdIndex;

    if (xferRequest.bufDesc.ssdIndex == 0)
    {
        D_PRINTF("zlssdIndex\n");
        ASSERT(0);
    }

    xferRequest.bufDesc.ssdBlockOffset = 0;

    #if (MULTI_CHUNK_ENABLE)
    if (xferRequest.attr.b.multiChunk)
    {
        uint8_t ratio_shift = LOG2(_deviceDataFormatList[pCtx->xferEntry.dataFormat].auRatio);
        NvmeNamespaceBaseLba_t baseLba = { .all = 0 };
        baseLba.b.lba = pCtx->xferEntry.laa << ratio_shift;
        baseLba.b.nsId1 = pCtx->xferEntry.nsId + 1;
        xferRequest.xferCount                               = pCtx->xferEntry.nb << ratio_shift;
        if ((pMultiChunkRequest->chunkMode == cFirstChunk) && (pCtx->xferEntry.ioWt.sLaaofst))
        {
            baseLba.b.lba         += (pCtx->xferEntry.ioWt.sLaaofst);
            xferRequest.xferCount -= (pCtx->xferEntry.ioWt.sLaaofst);
        }
        else if ((pMultiChunkRequest->chunkMode == cLastChunk) && (pCtx->xferEntry.ioWt.eLaaofst))
        {
            xferRequest.xferCount -= (pCtx->xferEntry.ioWt.eLaaofst);
        }
        xferRequest.bufDesc.multiChunkDesc.startLba         = baseLba.all;
        pCtx->xferEntry.ioWt.lbaNb -= xferRequest.xferCount;
        xferRequest.bufDesc.multiChunkDesc.remainBlockCount = pCtx->xferEntry.ioWt.lbaNb;
        xferRequest.bufDesc.multiChunkDesc.nlbCurrentChunk  = xferRequest.xferCount;
        xferRequest.bufDesc.multiChunkDesc.chunkMode        = pMultiChunkRequest->chunkMode;
        xferRequest.bufDesc.multiChunkDesc.expectedIlbrt    = pCtx->xferEntry.initialLbaRefTag;
        //xferRequest.bufDesc.multiChunkDesc.metadataPointer  = MAKE_U64(pCtx->metaPtrH, pCtx->metaPtrL);
    }
    #endif

    if (xferRequest.attr.b.direction == cXferH2d)
    {
        #if (MULTI_WRITE_CH_ENABLE == DISABLE)
        xferRequest.bufDesc.segment = 0;                                                                 //      all command to write channel 0
        #else
        xferRequest.bufDesc.segment = (uint8_t)(xferRequest.attr.b.cmdId % SUPPORTED_WRITE_CHANNEL_NUM); // separate command to each write channel 0~2
        #endif
    }

    Debug_Log(cLogHost, cLogDebug, ("%s cmd=%4X xferCount=%X ssdIndex=%X cmdType=%d\n", __FUNCTION__, pCtx->xferEntry.hostCmdId, xferRequest.xferCount, xferRequest.bufDesc.ssdIndex, xferRequest.attr.b.cmdType));

    error = StartIoCmdDataXfer(&xferRequest, pQueueInfo);

    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Activate IO Cmd Fail cmd=%4X, ErrCode = %X\n", pCtx->xferEntry.hostCmdId, error));
    }
    gBufferXferCnt++;

    return error;
}
#endif
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
