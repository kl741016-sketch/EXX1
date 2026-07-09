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
/***********************************************************************************
*
* @file MctpSmbus.c
*
* The IRQ module APIs source file, Only for M7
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
#include "MctpSmbus.h"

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
static Error_t MctpSmbusReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg);
static Error_t MctpSmbusSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdType);
static void MctpSmbusUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize);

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
extern MctpMsgInfo_t gMctpXferInfo[cMaxPortType];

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
    @brief Init MCTP over SMBus structure.

    @param[in]  pMctpOps    MCTP Message Handler
    @param[in]

    @return     Error_t         cEcNoError       : Init Success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MctpSmbus_OneTimeInit(MctpMsgHandler_t* pMctpOps)
{
    Error_t error = cEcNoError;

    if (NULL == pMctpOps)
    {
        return cEcInvalidParameter;
    }

    /// Init SMBus Driver
    Smbus_OneTimeInit();

    /// Init SMBus operation
    pMctpOps->xferPortType = cSmbus;
    pMctpOps->xferUnitMaxSize = NVME_MI_SMBUS_TRANS_UINT_MAX_SIZE;
    pMctpOps->xferUnitSize = NVME_MI_MCTP_TRANS_DEFAULT_SIZE;
    pMctpOps->read = MctpSmbusReadMsg;
    pMctpOps->send = MctpSmbusSendMsg;
    pMctpOps->updateMsgQ = MctpSmbusUpdateMsgQ;
    pMctpOps->xferInfo = &gMctpXferInfo[cSmbus];

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Receive message from SMBus

    @param[in]  pMctpOps        SMBus operations and context
    @param[in]  pRecvMsgCtx     received SMBus message

    @return     Error_t         cEcInvalidCommand: receive invalid command
                                cEcNoError       : receive command success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
static Error_t MctpSmbusReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg)
{
    Error_t error = cEcError;
    SmbusMsgCtx_t smbusPktCtx = { 0 };
    MctpMsgInfo_t *pMctpMsgInfo = NULL;

    if (NULL == pMctpOps || NULL == pRecvMsg)
    {
        return cEcInvalidParameter;
    }
    pMctpMsgInfo = (MctpMsgInfo_t *)pMctpOps->xferInfo;

    /// Receive SMBus packet
    MEM_CLR((void *)&smbusPktCtx, sizeof(SmbusMsgCtx_t));
    error = Smbus_ReadPacket(&smbusPktCtx);
    if (cEcNoError == error)
    {
        /// Init message header form receive message
        pMctpMsgInfo->pktHdrSize = sizeof(MctpHdr_t);
        if (smbusPktCtx.msg.recvBuf.buf0Size >= sizeof(MctpHdr_t))
        {
            MEM_COPY((void *)&pMctpMsgInfo->mctpHead, smbusPktCtx.msg.recvBuf.pBuf0, sizeof(MctpHdr_t));
        }
        else
        {
            MEM_COPY((void *)&pMctpMsgInfo->mctpHead, smbusPktCtx.msg.recvBuf.pBuf0, smbusPktCtx.msg.recvBuf.buf0Size);
            MEM_COPY((void *)((uint8_t *)&pMctpMsgInfo->mctpHead.all + smbusPktCtx.msg.recvBuf.buf0Size), smbusPktCtx.msg.recvBuf.pBuf1, sizeof(MctpHdr_t) - smbusPktCtx.msg.recvBuf.buf0Size);
        }

        /// Get packet xferinfo
        pMctpMsgInfo->smbus.xferType = smbusPktCtx.xferInfo.xferType;
        pMctpMsgInfo->smbus.dstSlAddr = smbusPktCtx.xferInfo.dstSlAddr;
        pMctpMsgInfo->smbus.srcSlAddr = smbusPktCtx.xferInfo.srcSlAddr;

        /// Init pay load
        pRecvMsg->recvBuf.pBuf0    = smbusPktCtx.msg.recvBuf.pBuf0;
        pRecvMsg->recvBuf.buf0Size = smbusPktCtx.msg.recvBuf.buf0Size;
        pRecvMsg->recvBuf.pBuf1    = smbusPktCtx.msg.recvBuf.pBuf1;
        pRecvMsg->recvBuf.buf1Size = smbusPktCtx.msg.recvBuf.buf1Size;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Send response to host by SMBus

    @param[in]  pMctpOps        SMBus operations and context
    @param[in]  pSendMsgCtx     send SMBus message

    @return     Error_t         cEcInvalidParameter: invalid parameters
                                cEcNotReady: Buffer full or is not ready for send
                                cEcNoError : send command success
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t MctpSmbusSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdType)
{
    Error_t error = cEcError;
    SmbusMsgCtx_t smbusMsgCtx = { 0 };
    MctpMsgInfo_t *pMctpMsgInfo = NULL;

    if (NULL == pMctpOps || NULL == pSendMsg)
    {
        return cEcInvalidParameter;
    }

    pMctpMsgInfo = pMctpOps->xferInfo;

    /// Init xferInfo
    smbusMsgCtx.xferInfo.dstSlAddr = pMctpMsgInfo->smbus.dstSlAddr;
    smbusMsgCtx.xferInfo.srcSlAddr = pMctpMsgInfo->smbus.srcSlAddr;

    /// Init send message
    smbusMsgCtx.msg.sendBuf.pBuf0    = pSendMsg->sendBuf.pHdr;
    smbusMsgCtx.msg.sendBuf.buf0Size = pSendMsg->sendBuf.hdrSize;
    smbusMsgCtx.msg.sendBuf.pBuf1    = pSendMsg->sendBuf.pMsgPload;
    smbusMsgCtx.msg.sendBuf.buf1Size = pSendMsg->sendBuf.ploadSize;

    /// Send SMBus packet
    error = Smbus_SendPacket(&smbusMsgCtx);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update message queue infor

    @param[in]  pMctpOps        SMBus operations and context
    @param[in]  msgSize         update size

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void MctpSmbusUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize)
{
    uint8_t portId = 0x0;

    if (NULL == pMctpOps)
    {
        return;
    }

    msgSize += sizeof(MctpHdr_t);
    Smbus_UpdateRdPtr(portId, msgSize);
}

