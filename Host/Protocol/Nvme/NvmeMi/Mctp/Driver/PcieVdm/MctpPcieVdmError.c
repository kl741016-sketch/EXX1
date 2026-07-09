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
* @file MctpPcieVdmError.c
*
* The PCIe VDM Error Handling module abstract layer source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "MemIo.h"
#include "Mctp.h"
#include "PcieVdmError.h"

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

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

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
static Error_t MctpPcieVdmIbErrReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg);
static Error_t MctpPcieVdmIbErrSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdtype);
static void MctpPcieVdmIbErrUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize);
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init MCTP over PCIe VDM Error Handling structure.

    @param[in]  pMctpOps    MCTP Error Message Handler
    @param[in]

    @return     Error_t     cEcNoError: Init Success
                            cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MctpPcieVdmError_OneTimeInit(MctpMsgHandler_t* pMctpOps)
{
    Error_t error = cEcNoError;

    if (NULL == pMctpOps)
    {
        return cEcInvalidParameter;
    }

    /// Init PCIe VDM operation
    pMctpOps->xferPortType = cPcieVdm;
    pMctpOps->xferUnitMaxSize = NVME_MI_PCIE_RING_BUF_MAX_SIZE;
    pMctpOps->xferUnitSize = NVME_MI_MCTP_TRANS_DEFAULT_SIZE;
    pMctpOps->read = MctpPcieVdmIbErrReadMsg;
    pMctpOps->send = MctpPcieVdmIbErrSendMsg;
    pMctpOps->updateMsgQ = MctpPcieVdmIbErrUpdateMsgQ;

    return error;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Receive Interleaving message from PCIe VDM

    @param[in]  pMctpOps        MCTP over PCIe VDM operations and context
    @param[in]  pRecvMsgCtx     received MCTP over PCIe VDM message

    @return     Error_t         cEcInvalidCommand: receive invalid command
                                cEcNoError       : receive command success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t MctpPcieVdmIbErrReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg)
{
    Error_t error = cEcError;
    PcieVdmMsgCtx_t pcieVdmPktCtx = { 0 };
    MctpMsgInfo_t *pMctpMsgInfo = NULL;

    if (NULL == pMctpOps || NULL == pRecvMsg)
    {
        return cEcInvalidParameter;
    }
    pMctpMsgInfo = (MctpMsgInfo_t *)pMctpOps->xferInfo;

    /// Receive PCIe VDM packet
    MEM_SET(&pcieVdmPktCtx, 0x0, sizeof(PcieVdmMsgCtx_t));
    error = PcieVdmError_Handling(&pcieVdmPktCtx);
    if (cEcNoError == error)
    {
        /// Init message header form receive message
        pMctpMsgInfo->pktHdrSize = sizeof(PcieVdmRecvHdr_t);
        pMctpMsgInfo->pcieVdm.portId = pcieVdmPktCtx.xferInfo.portId;
        pMctpMsgInfo->pcieVdm.targetPId = pcieVdmPktCtx.xferInfo.targetPId;
        pMctpMsgInfo->pcieVdm.mctpHdr.all = pcieVdmPktCtx.xferInfo.mctpHdr.all;
        pMctpMsgInfo->mctpHead.all = pcieVdmPktCtx.xferInfo.mctpHdr.all;

        /// Init pay load
        pRecvMsg->recvBuf.pBuf0 = pcieVdmPktCtx.msg.recvBuf.pBuf0;
        pRecvMsg->recvBuf.buf0Size = pcieVdmPktCtx.msg.recvBuf.buf0Size;
        pRecvMsg->recvBuf.pBuf1 = pcieVdmPktCtx.msg.recvBuf.pBuf1;
        pRecvMsg->recvBuf.buf1Size = pcieVdmPktCtx.msg.recvBuf.buf1Size;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Send Interleaving message response to host by PCIe VDM

    @param[in]  pMctpOps        MCTP over PCIe VDM operations and context
    @param[in]  pSendMsgCtx     send MCTP over PCIe VDM message

    @return     Error_t         cEcInvalidParameter: invalid parameters
                                cEcNotReady: Buffer full or is not ready for send
                                cEcNoError : send command success
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t MctpPcieVdmIbErrSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdtype)
{
    Error_t error = cEcError;
    PcieVdmMsgCtx_t pcieVdmMsgCtx = { 0 };
    MctpMsgInfo_t *pMctpMsgInfo = NULL;

    if (NULL == pMctpOps || NULL == pSendMsg)
    {
        return cEcInvalidParameter;
    }
    pMctpMsgInfo = pMctpOps->xferInfo;

    /// Init xferInfo
    pcieVdmMsgCtx.xferInfo.portId = pMctpMsgInfo->pcieVdm.portId;
    pcieVdmMsgCtx.xferInfo.targetPId = pMctpMsgInfo->pcieVdm.targetPId;

    /// Init send message
    // pcieVdmMsgCtx.msg.sendBuf.pBuf0    = pSendMsg->sendBuf.pBuf0;
    // pcieVdmMsgCtx.msg.sendBuf.buf0Size = pSendMsg->sendBuf.buf0Size;
    // pcieVdmMsgCtx.msg.sendBuf.pBuf1    = pSendMsg->sendBuf.pBuf1;
    // pcieVdmMsgCtx.msg.sendBuf.buf1Size = pSendMsg->sendBuf.buf1Size;

    /// Send PCIe VDM packet
    error = PcieVdmError_SendPacket(&pcieVdmMsgCtx);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update message queue infor

    @param[in]  pMctpOps        MCTP over PCIe VDM operations and context
    @param[in]  msgSize         update size

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void MctpPcieVdmIbErrUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize)
{
    /// Do Not Need Update Message Queue
}
