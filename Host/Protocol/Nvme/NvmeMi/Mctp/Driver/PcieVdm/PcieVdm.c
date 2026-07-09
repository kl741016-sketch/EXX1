// =================================================================================
//
//  Copyright (C) 2022 Marvell International Ltd.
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
 * @file PcieVdm.c
 *
 * The PCIe VDM module source file.
 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                  *
 * Dependencies                                                                     *
 *                                                                                  *
 ***********************************************************************************/
#include "MemorySection.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "PcieVdm.h"
#include "HalNvmeMi.h"
#include "HalApb.h"
#include "HalCpu.h"
#include "Debug.h"
#include "Cpu.h"
#include "HalCpu.h"
#include "LinkList.h"
#include "NvmeMi.h"
#include "TraceLogRecord.h"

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
#define NVME_MI_MISCELLANEOUS_DEF_VALUE (0x008FE012)

/***********************************************************************************
 *                                                                                  *
 * Private Data Type Definitions                                                    *
 *                                                                                  *
 ***********************************************************************************/
/// @brief PCIe VDM Message List Node
typedef struct
{
    SlinkEntry_t entry;         ///< entry for link
    PcieVdmMsgCtx_t recvMsgCtx; ///< message node
} PcieVdmMsgNode_t;

/// @brief PCIe VDM Message List Manager
typedef struct
{
    uint32_t count;              ///< elements count in list
    LinkHeadTail_t msgListEntry; ///< head and tail pointer
} PcieVdmMsgListMgr_t;

PcieVdmMsgListMgr_t gPcieVdmMsgMgr[cNumberOfMiQueue - 1];
MiQueueMgr_t gPcieVdmQueueMgr[cNumberOfMiQueue];

/***********************************************************************************
 *                                                                                  *
 * Private Function Declarations                                                    *
 *                                                                                  *
 ***********************************************************************************/
static void ReleasePcieVdmMsgQueue(MiQueueMgr_t *pPcieVdmQueueMgr);
static void InitPcieVdmSendMsgHdr(PcieVdmTransHdr_t *pHdr, PcieVdmMsgCtx_t *pSendMsgCtx);
static Error_t InitPcieVdmMsgQueue(MiQueueMgr_t *pPcieVdmQueueMgr, uint32_t queueId, uint32_t queueSize);

#if Z170_VDM_MCTP_TEST
Error_t PcieVdmRecvIbMsg(uint16_t portId, BusXferMsg_t busRecvdMsg);
#else
Error_t PcieVdmRecvIbMsg(uint16_t portId);
#endif
static void AddTransmitInfoToLinkList(PcieVdmMsgCtx_t *pRecvMsgCtx);
Error_t SetTransmitInfo(uint8_t *pPopMsg, uint32_t totalMsgSize);
static uint32_t GetB0IbPopMsg(BusXferMsg_t *pBusRecvdMsg, uint8_t *pPopMsg);

/***********************************************************************************
 *                                                                                  *
 * Private Variable Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
DTCM_DATA uint8_t  gLastMsgFlag = 0x0;
DRAM_DATA uint8_t  gIsMultiPkt = 0x0;
DRAM_DATA uint16_t gPktSize = 0x0;
DRAM_DATA uint16_t gPktIndex = 0x0;
DRAM_DATA PcieVdmMsgCtx_t gRecvMsgCtx;
DRAM_DATA uint16_t gPayloadSize = 0x0;
DRAM_DATA uint8_t* gVdmIbMsgBuf;
DRAM_DATA uint8_t* gVdmErrMsgBuf;
DRAM_DATA uint16_t gRecvVdmMsg = 0x0;
DRAM_DATA uint8_t  gDropMsgFlag = 0x0;

/***********************************************************************************
 *                                                                                  *
 * Imported data proto-type without header include                                  *
 *                                                                                  *
 ***********************************************************************************/
extern uint8_t gInterleavedAbortFlag[cCmdSlotCount];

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
    @brief Init mctp over pcie, including ib_p0_base_addr, ib_p0_limit_addr,
           ib_p1_base_addr, ib_p1_limit_addr, ob_base_addr, and ob_limit_addr.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PcieVdm_OneTimeInit(void)
{
    uint32_t socVersion = 0x0;

    /// Init MI message queue.
    InitPcieVdmMsgQueue(&gPcieVdmQueueMgr[cInbound0], cInbound0, 16 * KBYTE);
    InitPcieVdmMsgQueue(&gPcieVdmQueueMgr[cOutbound], cOutbound, 16 * KBYTE);

    /// Init Linklist for PCIe VDM received message
    SlInit(&gPcieVdmMsgMgr[cInbound0].msgListEntry);
    gPcieVdmMsgMgr[cInbound0].count = 0x0;

    socVersion = HalApb_GetRevision();
    if (SOC_REV_B0 != socVersion)
    {
        /// Only Ax support Inbound Port1
        InitPcieVdmMsgQueue(&gPcieVdmQueueMgr[cInbound1], cInbound1, 16 * KBYTE);

        /// Init link list for PCIe VDM received message
        SlInit(&gPcieVdmMsgMgr[cInbound1].msgListEntry);
        gPcieVdmMsgMgr[cInbound1].count = 0x0;
    }

    /// Init VDM recv buffer
    gRecvMsgCtx.msg.recvBuf.pBuf0 = (void *) DDR_AllocBuffer("VdmRecvBuf", NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8);
    ASSERT(gRecvMsgCtx.msg.recvBuf.pBuf0 != NULL);
    MEM_CLR(gRecvMsgCtx.msg.recvBuf.pBuf0,ALIGN_CEIL(NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8));

    gVdmIbMsgBuf = (void *) DDR_AllocBuffer("VdmIbMsg", NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8);
    ASSERT(gVdmIbMsgBuf != NULL);
    MEM_CLR((void *)gVdmIbMsgBuf, ALIGN_CEIL(NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8));

    gVdmErrMsgBuf = (void *) DDR_AllocBuffer("VdmItrlvMsg", NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8);
    ASSERT(gVdmErrMsgBuf != NULL);
    MEM_CLR((void *)gVdmErrMsgBuf, ALIGN_CEIL(NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8));

    // Debug_Log(cLogNvmeMI, cLogDebug, ("**Vdm init done**\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Release inbound0, inbound1, outbound queue manager

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PcieVdm_ReleaseMsgQueue(void)
{
    uint32_t socVersion = 0x0;

    /// Release PCIe VDM space
    ReleasePcieVdmMsgQueue(&gPcieVdmQueueMgr[cInbound0]);
    ReleasePcieVdmMsgQueue(&gPcieVdmQueueMgr[cOutbound]);

    /// Release Message List
    SlInit(&gPcieVdmMsgMgr[cInbound0].msgListEntry);
    gPcieVdmMsgMgr[cInbound0].count = 0x0;

    socVersion = HalApb_GetRevision();
    if (SOC_REV_B0 != socVersion)
    {
        ReleasePcieVdmMsgQueue(&gPcieVdmQueueMgr[cInbound1]);

        SlInit(&gPcieVdmMsgMgr[cInbound1].msgListEntry);
        gPcieVdmMsgMgr[cInbound1].count = 0x0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Mctp over PCIe VDM read packet

    @param[in]  portId         inbound port0 or port1
    @param[in]  pRecvMsgCtx    receive message context

    @return    Error_t         cEcError:Not received message
                               cEcNoError:received message
**/
//-----------------------------------------------------------------------------
Error_t PcieVdm_ReadPacket(uint16_t portId, PcieVdmMsgCtx_t *pRecvMsgCtx)
{
    Error_t error = cEcError;
    uint32_t msgCnt = 0x0;
    SlinkEntry_t *pEntry = NULL;
    PcieVdmMsgNode_t *pVdmMsgNode = NULL;

    if (gLastMsgFlag)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("**[Read] %d, 0x%x, 0x%x, 0x%x, 0x%x**\n", gRecvMsgCtx.msg.recvBuf.buf0Size, gRecvMsgCtx.xferInfo.targetPId, gRecvMsgCtx.xferInfo.pcieReqId, gRecvMsgCtx.xferInfo.mctpHdr));
        pRecvMsgCtx->xferInfo.xferType = cPcieVdm;
        pRecvMsgCtx->xferInfo.portId = gRecvMsgCtx.xferInfo.portId;
        pRecvMsgCtx->xferInfo.targetPId = gRecvMsgCtx.xferInfo.targetPId;
        pRecvMsgCtx->xferInfo.pcieReqId = gRecvMsgCtx.xferInfo.pcieReqId;
        pRecvMsgCtx->xferInfo.mctpHdr.all = gRecvMsgCtx.xferInfo.mctpHdr.all;
        pRecvMsgCtx->xferInfo.mctpHdr.b.som = TRUE;
        pRecvMsgCtx->xferInfo.mctpHdr.b.eom = TRUE;
        pRecvMsgCtx->xferInfo.lastMsgInfo.pReleaseBufAddr = gRecvMsgCtx.xferInfo.lastMsgInfo.pReleaseBufAddr;

        pRecvMsgCtx->msg.recvBuf.pBuf0 = gRecvMsgCtx.msg.recvBuf.pBuf0;
        pRecvMsgCtx->msg.recvBuf.buf0Size = gRecvMsgCtx.msg.recvBuf.buf0Size;

        gLastMsgFlag = 0x0;
        error = cEcNoError;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update Inbound hardware header pointer

    @param[in]  portId       receive message port
    @param[in]  pXferInfo    PcieVdm Xfer Info

    @return  void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PcieVdm_UpdateRdPtr(uint8_t portId, PcieVdmXferInfo_t *pXferInfo)
{
    if (NULL == pXferInfo)
    {
        return;
    }

    /// Check whether the last message
    if (0x1 == pXferInfo->lastMsgInfo.lastMsgFlag)
    {
        /// Release the malloc buffer for pop message
        if (NULL != pXferInfo->lastMsgInfo.pReleaseBufAddr)
        {
            MEM_CLR(pXferInfo->lastMsgInfo.pReleaseBufAddr, sizeof(PcieVdmRecvHdr_t));
            // MEM_FreeBuffer(pXferInfo->lastMsgInfo.pReleaseBufAddr);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Mctp over PCIe VDM send packet

    @param[in]  pSendMsgCtx    send message context

    @return    Error_t         cEcInvalidParameter:invalid parameters
                               cecnoerror:send message success
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t PcieVdm_SendPacket(PcieVdmMsgCtx_t *pSendMsgCtx)
{
    Error_t error = cEcNoError;
    BusXferMsg_t sendMsg;
    uint32_t sendMsgSize = 0x0;
    uint32_t normalSize = 0x0;
    uint32_t wrapAroundSize = 0x0;
    PcieVdmTransHdr_t vdmTransHdr;
    MiQueueMgr_t *pMiQueueMgr = &gPcieVdmQueueMgr[cOutbound];

    if (NULL == pSendMsgCtx->msg.sendBuf.pBuf0 || NULL == pSendMsgCtx->msg.sendBuf.pBuf1)
    {
        ASSERT(0);
        return cEcInvalidParameter;
    }

    /// Init Send Messsage Header
    MEM_CLR((void *)&vdmTransHdr, sizeof(PcieVdmTransHdr_t));
    InitPcieVdmSendMsgHdr(&vdmTransHdr, pSendMsgCtx);

    /// Lock the Outbound Buffer
    BEGIN_MULTI_CS((uint32_t)(int)cSpinLockNvmeMi);

    /// Request Outbound Buffer for sending
    MEM_CLR((void *)&sendMsg, sizeof(BusXferMsg_t));
    sendMsgSize = sizeof(PcieVdmTransHdr_t) + pSendMsgCtx->msg.sendBuf.buf1Size;

    Debug_Log(cLogNvmeMI, cLogInfo, ("[VDM] sendMsgSize|%d, fwPtr|%d, hwPtr|%d, Qsz|%d\n", sendMsgSize, pMiQueueMgr->fwPtr, pMiQueueMgr->hwPtr, pMiQueueMgr->queueSize));

    error = HalNvmeMi_ReqObEntry(pMiQueueMgr, sendMsgSize, &sendMsg);
    if (cEcNoError != error)
    {
        Debug_Log(cLogNvmeMI, cLogError, ("ReqOb err: %x\n", error));
        /// Unlock the Outbound Buffer
        END_MULTI_CS((uint32_t)(int)cSpinLockNvmeMi);
        ASSERT(cEcNoError == error);
    }

    /// Fill Outbound Buffer with Sending Message
    if (0x0 == sendMsg.sendBuf.buf1Size)
    { /// Normal Message
        MEM_COPY((void *)sendMsg.sendBuf.pBuf0, (void *)&vdmTransHdr, sizeof(PcieVdmTransHdr_t));
        MEM_COPY((void *)((uint32_t)(sendMsg.sendBuf.pBuf0) + sizeof(PcieVdmTransHdr_t)), (void *)pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size);

        #if 0
        //#if NVME_MI_PRINT_VDM_RAWDATA
        D_PRINTF("VDM sendData0:\n");
        for (uint32_t index=0; index<sendMsgSize; index++)
        {
            D_PRINTF("0x%02x ", *((uint8_t*)sendMsg.sendBuf.pBuf0 + index));
            if (index%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n\n");
        #endif
    }
    else
    { /// Wrap Around Message
        if (sizeof(PcieVdmTransHdr_t) == sendMsg.sendBuf.buf0Size)
        {
            MEM_COPY((void *)sendMsg.sendBuf.pBuf0, (void *)&vdmTransHdr, sizeof(PcieVdmTransHdr_t));
            MEM_COPY((void *)sendMsg.sendBuf.pBuf1, (void *)pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size);

            #if 0
            //#if NVME_MI_PRINT_VDM_RAWDATA
            D_PRINTF("VDM sendData1:\n");
            for (uint32_t index=0; index<sendMsgSize; index++)
            {
                D_PRINTF("0x%02x ", *((uint8_t*)sendMsg.sendBuf.pBuf0 + index));
                if (index%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n\n");
            #endif
        }
        else if (sizeof(PcieVdmTransHdr_t) < sendMsg.sendBuf.buf0Size)
        {
            normalSize = sendMsg.sendBuf.buf0Size - sizeof(PcieVdmTransHdr_t);
            wrapAroundSize = sendMsgSize - sendMsg.sendBuf.buf0Size;

            MEM_COPY((void *)sendMsg.sendBuf.pBuf0, (void *)&vdmTransHdr, sizeof(PcieVdmTransHdr_t));
            MEM_COPY((void *)((uint32_t)(sendMsg.sendBuf.pBuf0) + sizeof(PcieVdmTransHdr_t)), (void *)pSendMsgCtx->msg.sendBuf.pBuf1, normalSize);
            MEM_COPY((void *)sendMsg.sendBuf.pBuf1, (void *)((uint32_t)(pSendMsgCtx->msg.sendBuf.pBuf1) + normalSize), wrapAroundSize);

            #if 0
            //#if NVME_MI_PRINT_VDM_RAWDATA
            uint32_t msgSize1 = sizeof(PcieVdmTransHdr_t) + normalSize;
            uint32_t msgSize2 = wrapAroundSize;
            D_PRINTF("VDM sendData2:\n");
            for (uint32_t index=0; index<msgSize1; index++)
            {
                D_PRINTF("0x%02x ", *((uint8_t*)sendMsg.sendBuf.pBuf0 + index));
                if (index%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            for (uint32_t index=0; index<msgSize2; index++)
            {
                D_PRINTF("0x%02x ", *((uint8_t*)sendMsg.sendBuf.pBuf1 + index));
                if (index%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n\n");
            #endif
        }
    }

    // Record TraceLog
    TRACELOG_RECORD_INFO(cTrOobPcieVdmTxPacket, &vdmTransHdr, 16);

    /// Update Firmware Pointer
    HalNvmeMi_UpdateObTailPtr(pMiQueueMgr, sendMsgSize);

    /// Unlock the Outbound Buffer
    END_MULTI_CS((uint32_t)(int)cSpinLockNvmeMi);
    Debug_Log(cLogNvmeMI, cLogInfo, ("**VDM Send done**\n"));

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Receive Inbound Message from Message Queue

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void PcieVdm_RecvMsg(void)
{
    uint32_t socVersion = 0x0;

    #if (!Z170_VDM_MCTP_TEST)
    /// Receive PCIe VDM Inbound0 Message
    PcieVdmRecvIbMsg(cInbound0);
    #endif

    // socVersion = HalApb_GetRevision();
    // if (SOC_REV_B0 != socVersion)
    // {
    //     /// Receive PCIe VDM Inbound1 Message
    //     PcieVdmRecvIbMsg(cInbound1);
    // }
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Init PCIe VDM send message header.

    @param[in]  pHdr         message header
    @param[in]  pSendMsgCtx  send message context

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void InitPcieVdmSendMsgHdr(PcieVdmTransHdr_t *pHdr, PcieVdmMsgCtx_t *pSendMsgCtx)
{
    uint8_t  dummyDataCnt = 0x0;
    uint16_t reqId = 0;
    uint16_t reqId2 = 0;
    //TODO: need to support dual port
    //reqId = HalNvmeMi_GetRequestId(cPciePort0);
    reqId = pSendMsgCtx->xferInfo.pcieReqId;

    reqId2 = HalNvmeMi_GetRequestId(cPciePort0);

    Debug_Log(cLogNvmeMI, cLogInfo, ("[NNN] 0x%x, 0x%x\n", reqId, reqId2));

    pHdr->dw0.b.type = 0x10;
    pHdr->dw0.b.portId = pSendMsgCtx->xferInfo.portId;
    pHdr->dw1.b.pcieRequestId = pSendMsgCtx->xferInfo.targetPId;
    pHdr->dw2.b.vendorId = NVME_MI_PCIE_VENDOR_DMTF_VDM_ID;
    pHdr->dw2.b.pcieTargetId = ((reqId >> 8) & U8_MAX) | ((reqId & U8_MAX) << 8);
    pHdr->mctpHead.all = *(uint32_t *)pSendMsgCtx->msg.sendBuf.pBuf0;
    pHdr->dw4_7[0x0] = NVME_MI_MISCELLANEOUS_DEF_VALUE; ///< [23] ATU_Bypass=1, [20:13] msg_code = 0_1111_1110b, [4:0} Type = 1_0000b (To RC)
    pHdr->dw8.all = pSendMsgCtx->msg.sendBuf.buf1Size;

    /// Calc dummy data count
    dummyDataCnt = pHdr->dw8.all % 4;
    if (dummyDataCnt)
    {
        dummyDataCnt = 0x4 - dummyDataCnt;
    }
    pHdr->dw1.b.pad = dummyDataCnt;
}

//-----------------------------------------------------------------------------
/**
    @brief Init PCIe VDM message queue

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t InitPcieVdmMsgQueue(MiQueueMgr_t *pPcieVdmQueueMgr, uint32_t queueId, uint32_t queueSize)
{
    Error_t error = cEcNoError;
    NvmeMiQueueInfo_t queueInfo = {0};

    /// Init MI message queue
    queueInfo.queueId = queueId;
    queueInfo.qBufRange = queueSize;
    queueInfo.qBaseAddr = (uint32_t)DDR_AllocBuffer("qBaseAddr", queueInfo.qBufRange, 64 * KBYTE);
    ASSERT(NULL != queueInfo.qBaseAddr);

    MEM_CLR((void *) queueInfo.qBaseAddr, ALIGN_CEIL(queueInfo.qBufRange, 64 * KBYTE));

    if (queueInfo.qBaseAddr != NULL)
    {
        error = HalNvmeMi_InitQueue(&queueInfo, pPcieVdmQueueMgr);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Release PCIe VDM message queue manager

    @param[in]  pPcieVdmQueueMgr    queue manager

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void ReleasePcieVdmMsgQueue(MiQueueMgr_t *pPcieVdmQueueMgr)
{
    if (NULL != pPcieVdmQueueMgr)
    {
        // MEM_FreeBuffer((void *)pPcieVdmQueueMgr->queueBaseAddr);
        MEM_SET(pPcieVdmQueueMgr, 0x0, sizeof(MiQueueMgr_t));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Add transmit info to link list.

    @param[in]  pRecvMsgCtx       Received Inbound Message Context
    @param[in]

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void AddTransmitInfoToLinkList(PcieVdmMsgCtx_t *pRecvMsgCtx)
{
    uint16_t portId = 0X0;
    PcieVdmMsgNode_t *pMsgNode = NULL;

    if (NULL == pRecvMsgCtx)
    {
        return;
    }
    portId = pRecvMsgCtx->xferInfo.portId;

    /// Malloc buffer for add node
    pMsgNode = (void *)DDR_AllocBuffer("pMsgNode", sizeof(PcieVdmMsgNode_t), 8);
    ASSERT(pMsgNode != NULL);

    MEM_CLR(pMsgNode, ALIGN_CEIL(sizeof(PcieVdmMsgNode_t), 8));

    /// Init message node
    pMsgNode->recvMsgCtx.xferInfo.portId = pRecvMsgCtx->xferInfo.portId;
    pMsgNode->recvMsgCtx.xferInfo.targetPId = pRecvMsgCtx->xferInfo.targetPId;
    pMsgNode->recvMsgCtx.xferInfo.mctpHdr.all = pRecvMsgCtx->xferInfo.mctpHdr.all;
    pMsgNode->recvMsgCtx.xferInfo.lastMsgInfo.pReleaseBufAddr = pRecvMsgCtx->xferInfo.lastMsgInfo.pReleaseBufAddr;

    pMsgNode->recvMsgCtx.msg.recvBuf.pBuf0 = pRecvMsgCtx->msg.recvBuf.pBuf0;
    pMsgNode->recvMsgCtx.msg.recvBuf.buf0Size = pRecvMsgCtx->msg.recvBuf.buf0Size;

    /// Add message node to message list
    SlAddToTail((LinkHeadTail_t *)&(gPcieVdmMsgMgr[portId].msgListEntry), (SlinkEntry_t *)&(pMsgNode->entry));

    gPcieVdmMsgMgr[portId].count++;
    if (!gIsMultiPkt)
    {
        /// Update message count
        gPcieVdmMsgMgr[portId].count++;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set Transmit Context for MCTP layer.

    @param[in]  pPopMsg           Pop Messages from Inbound Buffer
    @param[in]  totalMsgSize      Pop Messages Size

    @return     Error_t           cEcNoError:Success to add transmit info to link list
                                  MI_INVAILD_PARAM:Invalid Parameters
                                  cEcInvalidCommand:Invalid Command
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t SetTransmitInfo(uint8_t *pPopMsg, uint32_t totalMsgSize)
{
    Error_t error = cEcNoError;
    uint32_t msgSize = 0x0;
    PcieVdmRecvHdr_t *pRecvHdr = NULL;
    PcieVdmMsgCtx_t recvMsgCtx = {0};
    uint8_t *pSaveMsgStartAddr = NULL;

    if (NULL == pPopMsg)
    {
        return cEcInvalidParameter;
    }

    pSaveMsgStartAddr = (uint8_t *)pPopMsg;
    gPayloadSize = 0x0;
    do
    {
        pRecvHdr = (PcieVdmRecvHdr_t *)pPopMsg;
        if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId && 0x1 == pRecvHdr->mctpHead.b.som)
        { /// Message Header, Update Xfer Info
            gRecvMsgCtx.xferInfo.portId = (uint8_t)(pRecvHdr->dw0.b.portId & 0x0F);
            gRecvMsgCtx.xferInfo.targetPId = (uint16_t)(pRecvHdr->dw1.b.pcieTargetId);
            gRecvMsgCtx.xferInfo.pcieReqId = HalNvmeMi_GetRequestId(cPciePort0);

            Debug_Log(cLogNvmeMI, cLogDebug, ("**[SetInfo] targetPId|%x, getRqeId|%x, dw4|%x \n", gRecvMsgCtx.xferInfo.targetPId, gRecvMsgCtx.xferInfo.pcieReqId, pRecvHdr->dw4.all));
            if (gRecvMsgCtx.xferInfo.pcieReqId == ((gRecvMsgCtx.xferInfo.targetPId << 8) | (gRecvMsgCtx.xferInfo.targetPId >> 8)))
            {
                gRecvMsgCtx.xferInfo.pcieReqId = (uint16_t)((pRecvHdr->dw4.b.pcieReqId << 8) | (pRecvHdr->dw4.b.pcieReqId >> 8));
                Debug_Log(cLogNvmeMI, cLogInfo, ("**[SetInfo] pcieReqId Abnormal, get reqID from dw4 |0x%x\n",(uint16_t)(pRecvHdr->dw4.b.pcieReqId)));
            }
            gRecvMsgCtx.xferInfo.mctpHdr.all = pRecvHdr->mctpHead.all;

            gPayloadSize = pRecvHdr->dw8.b.payloadSize;
            Debug_Log(cLogNvmeMI, cLogInfo, ("**[SetInfo] %d, %d, TargID|0x%x, hd|0x%X, reqID|0x%x**\n", totalMsgSize, gPayloadSize, gRecvMsgCtx.xferInfo.targetPId, gRecvMsgCtx.xferInfo.mctpHdr.all, gRecvMsgCtx.xferInfo.pcieReqId));
            /// Update MCTP header
            MEM_COPY(gRecvMsgCtx.msg.recvBuf.pBuf0, (void *)&(gRecvMsgCtx.xferInfo.mctpHdr.all), sizeof(MctpHdr_t));
            gRecvMsgCtx.msg.recvBuf.buf0Size += sizeof(MctpHdr_t);
        }
        else if (pRecvHdr->mctpHead.all == NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG)
        {// Interleaved CP cmd
            gRecvMsgCtx.xferInfo.portId = (uint8_t)(pRecvHdr->dw0.b.portId & 0x0F);
            gRecvMsgCtx.xferInfo.targetPId = (uint16_t)(pRecvHdr->dw1.b.pcieTargetId);
            gPayloadSize = NVME_MI_CTRL_PRIM_CMD_LENGTH;
            Debug_Log(cLogNvmeMI, cLogInfo, ("**[SetInfo || CP case] %d, %d, TargID|0x%x**\n", totalMsgSize, gPayloadSize, gRecvMsgCtx.xferInfo.targetPId));

            MEM_COPY(gRecvMsgCtx.msg.recvBuf.pBuf0, (void *)&(gRecvMsgCtx.xferInfo.mctpHdr.all), sizeof(MctpHdr_t));
            gRecvMsgCtx.msg.recvBuf.buf0Size += sizeof(MctpHdr_t);
        }
        else
        {
            Debug_Log(cLogNvmeMI, cLogInfo, ("**[SetInfo] %d, %d, %d**\n", totalMsgSize, gRecvMsgCtx.msg.recvBuf.buf0Size, gPayloadSize));
            /// Update MI Info
            if (gPayloadSize < NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
            { /// Last packet
                MEM_COPY(gRecvMsgCtx.msg.recvBuf.pBuf0 + gRecvMsgCtx.msg.recvBuf.buf0Size, pPopMsg, gPayloadSize);
                gRecvMsgCtx.msg.recvBuf.buf0Size += gPayloadSize;
                gPayloadSize -= gPayloadSize;
                break;
            }
            else
            {
                MEM_COPY(gRecvMsgCtx.msg.recvBuf.pBuf0 + gRecvMsgCtx.msg.recvBuf.buf0Size, pPopMsg, NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE);
                gRecvMsgCtx.msg.recvBuf.buf0Size += NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
                gPayloadSize -= NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
            }
        }
        /// Loop next message
        pPopMsg      += NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
        totalMsgSize -= NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    } while (totalMsgSize);

    /// Set Flag to label the last message
    if (gPayloadSize == 0x0)
    {
        // Record TraceLog
        TRACELOG_RECORD_INFO(cTrOobPcieVdmRxPacket, pRecvHdr, 12);

        #if NVME_MI_PRINT_VDM_RAWDATA
        D_PRINTF("VDM RecvData3: %d\n", gRecvMsgCtx.msg.recvBuf.buf0Size);
        for (uint32_t index3=0; index3<gRecvMsgCtx.msg.recvBuf.buf0Size; index3++)
        {
            D_PRINTF("0x%02x ", *((uint8_t*)gRecvMsgCtx.msg.recvBuf.pBuf0 + index3));
            if (index3%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n");
        #endif
        gLastMsgFlag = 0x1; ///< The last message
        gRecvMsgCtx.xferInfo.lastMsgInfo.pReleaseBufAddr = (uint8_t *)pSaveMsgStartAddr;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Copy Inbound message to local malloc buffer, Only available for 1333 B0.

    @param[in]  pBusRecvdMsg      Received message
    @param[in]  pPopMsg           Malloc Buffer to save Inbound Message

    @return     uint32_t          real pop message size.
**/
//-----------------------------------------------------------------------------
DRAM_CODE static uint32_t GetB0IbPopMsg(BusXferMsg_t *pBusRecvdMsg, uint8_t *pPopMsg)
{
    uint32_t index = 0x0;
    uint8_t *pMsgStartAddr = NULL;
    uint32_t totalMsgSize = 0x0;
    uint32_t realPopMsgSize = 0x0;
    PcieVdmRecvHdr_t *pRecvHdr = NULL;
    uint16_t timeoutCnt = 0x0;
    NvmeMiMsgHdr_t* pMiMsgHdr = NULL;

    // Debug_Log(cLogNvmeMI, cLogDebug, ("[GetIbMsg0]: msgSize: %d\n", pBusRecvdMsg->recvBuf.buf0Size));

    /// Init message start address and message size
    pMsgStartAddr = (uint8_t *)pBusRecvdMsg->recvBuf.pBuf0;
    totalMsgSize = pBusRecvdMsg->recvBuf.buf0Size;
    pBusRecvdMsg->recvBuf.buf0Size = 0x0;

    gRecvMsgCtx.msg.recvBuf.buf0Size = 0x0;
    MEM_CLR((void *)gRecvMsgCtx.msg.recvBuf.pBuf0, NVME_MI_VAIL_VDM_MAX_UNIT_SIZE);
    MEM_CLR((void *)&gRecvMsgCtx.xferInfo, sizeof(PcieVdmXferInfo_t));

    do
    { /// Fill in the Pop message buffer by MCTP Message format
        Debug_Log(cLogNvmeMI, cLogDebug, ("[GetIbMsg]: %d, 0x%x\n", totalMsgSize, pMsgStartAddr));
        pRecvHdr = (PcieVdmRecvHdr_t *)pMsgStartAddr;
        if (NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG == pRecvHdr->mctpHead.all || NVME_MI_INTERLEAVING_CMD_TO_BE_DROP_FLAG == pRecvHdr->mctpHead.all)
        { /// Interleaved Message, ignore.
            Debug_Log(cLogNvmeMI, cLogInfo, ("[GetIbMsg]: Itrlv packt, ignore 128 Byte, mctpHead|0x%X\n", pRecvHdr->mctpHead.all));
            if (totalMsgSize >= 2 * sizeof(PcieVdmRecvHdr_t))
            {
                totalMsgSize -= 2 * sizeof(PcieVdmRecvHdr_t);
                if (0x0 == totalMsgSize && pBusRecvdMsg->recvBuf.buf1Size)
                {
                    totalMsgSize = pBusRecvdMsg->recvBuf.buf1Size;
                    pMsgStartAddr = (uint8_t *)pBusRecvdMsg->recvBuf.pBuf1;
                    pBusRecvdMsg->recvBuf.buf1Size = 0x0;
                }
                else
                {
                    pMsgStartAddr += 2 * sizeof(PcieVdmRecvHdr_t);
                }
            }
        }
        else
        { /// Normal Message
            Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM, VID:0x%x, MctpHdr: 0x%x\n", pRecvHdr->dw1.b.vendorId, pRecvHdr->mctpHead.all));
            if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId && 0x1 == pRecvHdr->mctpHead.b.hdrVer && 0x1 == pRecvHdr->mctpHead.b.som)
            { /// Message with SOM
                if (!pRecvHdr->dw8.b.payloadSize)
                {
                    do
                    {
                        HalCpu_DelayMsec(10);
                        timeoutCnt++;
                        if (pRecvHdr->dw8.b.payloadSize)
                        {
                            break;
                        }
                    } while (timeoutCnt<=300);

                    ASSERT(timeoutCnt<300);
                }
                Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM: Wait %d ms for payloadSize, 0x%x\n", timeoutCnt*10, pRecvHdr->dw8.b.payloadSize));

                pMiMsgHdr = (NvmeMiMsgHdr_t *)(pMsgStartAddr + sizeof(PcieVdmRecvHdr_t));
                if (gInterleavedAbortFlag[pMiMsgHdr->NMP.Byte1.CSI])
                {
                    Debug_Log(cLogNvmeMI, cLogInfo, ("[GetIbMsg]: Itrlv Abort 0x%01x, 0x%01x, 0x%02x\n",
                     gInterleavedAbortFlag[0], gInterleavedAbortFlag[1], pMiMsgHdr->NMP.Byte1.CSI));
                    gInterleavedAbortFlag[pMiMsgHdr->NMP.Byte1.CSI] = FALSE;
                    gDropMsgFlag = TRUE;
                }

                MEM_COPY((void *)(pPopMsg + index * sizeof(PcieVdmRecvHdr_t)), (void *)pMsgStartAddr, sizeof(PcieVdmRecvHdr_t));
                index++;
                realPopMsgSize += sizeof(PcieVdmRecvHdr_t);

                if ((pRecvHdr->dw8.b.payloadSize) > NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
                {
                    Debug_Log(cLogNvmeMI, cLogDebug, ("Multi packet! %d\n", pRecvHdr->dw8.b.payloadSize));
                    gPktSize = pRecvHdr->dw8.b.payloadSize;
                }
            }
            else if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId && 0x1 == pRecvHdr->mctpHead.b.hdrVer && 0x1 != pRecvHdr->mctpHead.b.som)
            { /// Message without SOM
                Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM: HEAD SOM == 0 !\n"));
            }
            else
            { /// Message Payload
                Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM: Pay Load !\n"));
                MEM_COPY((void *)(pPopMsg + index * sizeof(PcieVdmRecvHdr_t)), (void *)pMsgStartAddr, sizeof(PcieVdmRecvHdr_t));
                if (gPktSize)
                {
                    gPktIndex++;
                    gPktSize -= NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
                }
                index++;
                realPopMsgSize += sizeof(PcieVdmRecvHdr_t);
                if (totalMsgSize <= sizeof(PcieVdmRecvHdr_t) && 0x0 == pBusRecvdMsg->recvBuf.buf1Size)
                {
                    totalMsgSize = 0;
                }
            }

            Debug_Log(cLogNvmeMI, cLogDebug, ("[GetIbMsg2]: %d\n", totalMsgSize));

            pMsgStartAddr += sizeof(PcieVdmRecvHdr_t);
            if (totalMsgSize >= sizeof(PcieVdmRecvHdr_t))
            {
                totalMsgSize -= sizeof(PcieVdmRecvHdr_t);
                if (0x0 == totalMsgSize && pBusRecvdMsg->recvBuf.buf1Size)
                {
                    Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM: Wrap Around Pay Load !\n"));
                    totalMsgSize = pBusRecvdMsg->recvBuf.buf1Size;
                    pMsgStartAddr = (uint8_t *)pBusRecvdMsg->recvBuf.pBuf1;
                    pBusRecvdMsg->recvBuf.buf1Size = 0x0;
                }
            }
            Debug_Log(cLogNvmeMI, cLogDebug, ("[GetIbMsg3]: %d\n", totalMsgSize));
        }
    } while (totalMsgSize);

    if (gPktSize > 0)
    {
        gIsMultiPkt = TRUE;
    }

    return realPopMsgSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Receive PCIE VDM Message from Inbound Buffer

    @param[in]  portId         inbound port0 or port1
    @param[in]

    @return    Error_t         cEcError:Not received message
                               cEcNoError:received message
**/
//-----------------------------------------------------------------------------
#if Z170_VDM_MCTP_TEST
Error_t PcieVdmRecvIbMsg(uint16_t portId, BusXferMsg_t busRecvdMsg)
{
    Error_t error = cEcError;
    uint32_t socVersion = 0x0;
    uint32_t totalMsgSize = 0x0;
    uint32_t realMsgSize = 0x0;
    uint8_t *pPopIbMsg = NULL;
    PcieVdmRecvHdr_t *pRecvHdr = NULL;

    /// Malloc Buffer for Inboud Messages
    totalMsgSize = busRecvdMsg.recvBuf.buf0Size + busRecvdMsg.recvBuf.buf1Size;

    Debug_Log(cLogNvmeMI, cLogInfo, ("PCIeVDM: totalMsgSize= %d !\n", totalMsgSize));

    //#if NVME_MI_PRINT_VDM_RAWDATA
    #if 0
        if (busRecvdMsg.recvBuf.buf0Size)
        {
            D_PRINTF("VDM RecvData0:\n");
            for (uint32_t index0=0; index0<busRecvdMsg.recvBuf.buf0Size; index0++)
            {
                D_PRINTF("0x%02x ", *((uint8_t*)busRecvdMsg.recvBuf.pBuf0 + index0));
                if (index0%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n");
        }

        if (busRecvdMsg.recvBuf.buf1Size)
        {
            D_PRINTF("VDM RecvData1:");
            for (uint32_t index1=0; index1<busRecvdMsg.recvBuf.buf1Size; index1++)
            {
                D_PRINTF("0x%02x ", *((uint8_t*)busRecvdMsg.recvBuf.pBuf1 + index1));
                if (index1%8 == 7)
                {
                    D_PRINTF("\n");
                }
            }
            D_PRINTF("\n\n");
        }
    #endif

    if (totalMsgSize % NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
    {
        totalMsgSize = (totalMsgSize / NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE + 1) * NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    }

    pPopIbMsg = gVdmIbMsgBuf;
    ASSERT(pPopIbMsg != NULL);
    MEM_CLR((void *)pPopIbMsg, ALIGN_CEIL(NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8));

    /// Get B0 Inbound Message
    realMsgSize = GetB0IbPopMsg(&busRecvdMsg, pPopIbMsg);

    /// Set Transmit Info for MCTP layer
    error = SetTransmitInfo(pPopIbMsg, realMsgSize);

    return error;
}
#else
Error_t PcieVdmRecvIbMsg(uint16_t portId)
{
    Error_t error = cEcError;
    uint32_t socVersion = 0x0;
    uint32_t totalMsgSize = 0x0;
    uint32_t realMsgSize = 0x0;
    uint8_t *pPopIbMsg = NULL;
    BusXferMsg_t busRecvdMsg;
    PcieVdmRecvHdr_t *pRecvHdr = NULL;
    MiQueueMgr_t *pIbQueueMgr = &gPcieVdmQueueMgr[portId];

    /// Read Message form Inbound buffer
    error = HalNvmeMi_PopIbQueueEntries(pIbQueueMgr, &busRecvdMsg);
    if (cEcNoError != error)
    {
        return error;
    }

    /// Malloc Buffer for Inboud Messages
    totalMsgSize = busRecvdMsg.recvBuf.buf0Size + busRecvdMsg.recvBuf.buf1Size;

    Debug_Log(cLogNvmeMI, cLogInfo, ("PCIeVDM: totalMsgSize= %d !\n", totalMsgSize));

    #if NVME_MI_PRINT_VDM_RAWDATA
    if (busRecvdMsg.recvBuf.buf0Size)
    {
        D_PRINTF("VDM RecvData0:\n");
        for (uint32_t index0=0; index0<busRecvdMsg.recvBuf.buf0Size; index0++)
        {
            D_PRINTF("0x%02x ", *((uint8_t*)busRecvdMsg.recvBuf.pBuf0 + index0));
            if (index0%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n");
    }
    if (busRecvdMsg.recvBuf.buf1Size)
    {
        D_PRINTF("VDM RecvData1:");
        for (uint32_t index1=0; index1<busRecvdMsg.recvBuf.buf1Size; index1++)
        {
            D_PRINTF("0x%02x ", *((uint8_t*)busRecvdMsg.recvBuf.pBuf1 + index1));
            if (index1%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n\n");
    }
    #endif

    if (totalMsgSize % NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
    {
        totalMsgSize = (totalMsgSize / NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE + 1) * NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    }

    pPopIbMsg = gVdmIbMsgBuf;
    ASSERT(pPopIbMsg != NULL);
    MEM_CLR((void *)pPopIbMsg, ALIGN_CEIL(NVME_MI_VAIL_VDM_MAX_UNIT_SIZE, 8));

    /// Count real length of B0 Inbound Message
    realMsgSize = GetB0IbPopMsg(&busRecvdMsg, pPopIbMsg);

    /// Update hwTailPtr
    HalNvmeMi_UpdateIbHeadPtr(&gPcieVdmQueueMgr[portId], totalMsgSize);

    if (!gDropMsgFlag)
    {
        /// Set Transmit Info for MCTP layer
        error = SetTransmitInfo(pPopIbMsg, realMsgSize);
    }
    else
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("PCIeVDM: DropPkt silently.\n"));
        Debug_Log(cLogNvmeMI, cLogDebug, ("DropFlag: 0x%02x, 0x%02x, 0x%02x\n",
                      gDropMsgFlag, gInterleavedAbortFlag[0], gInterleavedAbortFlag[1]));
        // When a interleaved abort command was received between SOM packet and EOM packet,
        // the complete command need to be drop silently.
        gDropMsgFlag = FALSE;
        error = SetTransmitInfo(pPopIbMsg, realMsgSize);
    }

    return error;
}
#endif
