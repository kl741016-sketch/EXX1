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
* @file MctpPcieVdm.c
*
* The PCIe VDM module abstract layer source file.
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
#include "MctpPcieVdm.h"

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
static Error_t MctpPcieVdmReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg);
static Error_t MctpPcieVdmSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdtype);
static void MctpPcieVdmUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize);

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
    @brief Init MCTP over PCIe VDM structure.

    @param[in]  pMctpOps    MCTP Message Handler
    @param[in]

    @return     Error_t         cEcNoError: Init Success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MctpPcieVdm_OneTimeInit(MctpMsgHandler_t* pMctpOps)
{
    Error_t error = cEcNoError;

    if (NULL == pMctpOps)
    {
        return cEcInvalidParameter;
    }

    /// Init PCIe VDM Driver
    PcieVdm_OneTimeInit();

    /// Init PCIe VDM operation
    pMctpOps->xferPortType = cPcieVdm;
    pMctpOps->xferUnitMaxSize = NVME_MI_VDM_TRANS_UINT_MAX_SIZE;
    pMctpOps->xferUnitSize = NVME_MI_MCTP_TRANS_DEFAULT_SIZE;
    pMctpOps->read = MctpPcieVdmReadMsg;
    pMctpOps->send = MctpPcieVdmSendMsg;
    pMctpOps->updateMsgQ = MctpPcieVdmUpdateMsgQ;
    pMctpOps->xferInfo = &gMctpXferInfo[cPcieVdm];

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Receive message from PCIe VDM

    @param[in]  pMctpOps        MCTP over PCIe VDM operations and context
    @param[in]  pRecvMsgCtx     received MCTP over PCIe VDM message

    @return     Error_t         cEcInvalidCommand: receive invalid command
                                cEcNoError       : receive command success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
static Error_t MctpPcieVdmReadMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg)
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
    error = PcieVdm_ReadPacket(pMctpMsgInfo->portId, &pcieVdmPktCtx);
    if (cEcNoError == error)
    {
        Debug_Log(cLogNvmeMI, cLogDebug, ("**IsVdm Msg, mctpHdr 0x%x**\n", pcieVdmPktCtx.xferInfo.mctpHdr.all));
        /// Init message header form receive message
        pMctpMsgInfo->pktHdrSize = sizeof(MctpHdr_t);
        pMctpMsgInfo->pcieVdm.xferType = pcieVdmPktCtx.xferInfo.xferType;
        pMctpMsgInfo->pcieVdm.portId = pcieVdmPktCtx.xferInfo.portId;
        pMctpMsgInfo->pcieVdm.targetPId = pcieVdmPktCtx.xferInfo.targetPId;
        pMctpMsgInfo->pcieVdm.pcieReqId = pcieVdmPktCtx.xferInfo.pcieReqId;
        pMctpMsgInfo->pcieVdm.mctpHdr.all = pcieVdmPktCtx.xferInfo.mctpHdr.all;
        pMctpMsgInfo->pcieVdm.lastMsgInfo.pReleaseBufAddr = pcieVdmPktCtx.xferInfo.lastMsgInfo.pReleaseBufAddr;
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
    @brief Send response to host by PCIe VDM

    @param[in]  pMctpOps        MCTP over PCIe VDM operations and context
    @param[in]  pSendMsgCtx     send MCTP over PCIe VDM message

    @return     Error_t         cEcInvalidParameter: invalid parameters
                                cEcNotReady: Buffer full or is not ready for send
                                cEcNoError : send command success
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t MctpPcieVdmSendMsg(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdtype)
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

    if (sendCmdtype == cMTCP_CTRL_Cmd)
        pcieVdmMsgCtx.xferInfo.pcieReqId = pMctpMsgInfo->pcieVdm.pcieReqId_MctpCtrl;
    else
        pcieVdmMsgCtx.xferInfo.pcieReqId = pMctpMsgInfo->pcieVdm.pcieReqId_Mi;

    /// Init send message
    pcieVdmMsgCtx.msg.sendBuf.pBuf0    = pSendMsg->sendBuf.pHdr;
    pcieVdmMsgCtx.msg.sendBuf.buf0Size = pSendMsg->sendBuf.hdrSize;
    pcieVdmMsgCtx.msg.sendBuf.pBuf1    = pSendMsg->sendBuf.pMsgPload;
    pcieVdmMsgCtx.msg.sendBuf.buf1Size = pSendMsg->sendBuf.ploadSize;

    /// Send PCIe VDM packet
    #if !(Z170_VDM_MCTP_TEST)
    error = PcieVdm_SendPacket(&pcieVdmMsgCtx);
    #else
    error = Smbus_SendPacket((SmbusMsgCtx_t *)&pcieVdmMsgCtx);
    #endif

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
DRAM_CODE static void MctpPcieVdmUpdateMsgQ(MctpMsgHandler_t* pMctpOps, uint32_t msgSize)
{
    uint32_t portId = 0x0;
    MctpMsgInfo_t *pMctpMsgInfo = NULL;

    if (NULL == pMctpOps)
    {
        return;
    }
    pMctpMsgInfo = pMctpOps->xferInfo;

    portId = pMctpMsgInfo->pcieVdm.portId;
    PcieVdm_UpdateRdPtr(portId, &pMctpMsgInfo->pcieVdm);
}
