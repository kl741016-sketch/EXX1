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
* @file PcieVdmError.c
*
* The PCIe VDM module Error Handling source file. Only available for 1333 B0.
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
#include "Debug.h"
#include "HalNvmeMi.h"
#include "HalNvmeCent.h"
#include "HalNvmeError.h"
#include "PcieVdmIrq.h"
#include "PcieVdmError.h"
#include "HalNvmeError.h"
#include "HalApb.h"
#include "NvmeMi.h"
#include "TraceLogRecord.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define MCTP_MESSAGE_TYPE_NVMEMI                  0x04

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
extern MiQueueMgr_t gPcieVdmQueueMgr[cNumberOfMiQueue];
extern uint8_t* gVdmErrMsgBuf;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void ResetNvmeMiSubModule(void);
static Error_t UpdateInterleavingMsgPloadSize(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr);
static Error_t UpdateUnexpectedPktMsgPloadSize(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr);
static Error_t ProcessInterleavingCtrlPrimCmd(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr, PcieVdmMsgCtx_t* pRecvMsgCtx);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DRAM_DATA uint8_t gInterleavedAbortFlag[cCmdSlotCount] = {NULL};

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/
extern NvmeMiInfo_t gNvmeMiInfo[cMaxPortType*cCmdSlotCount];
extern PcieVdmMsgCtx_t gRecvMsgCtx;

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/
extern Error_t SetTransmitInfo(uint8_t *pPopMsg, uint32_t totalMsgSize);

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief PCIe VDM Error Data Path Handling

    @param[in]  pRecvMsgCtx    receive message context

    @return    Error_t         cEcError:Not received message
                               cEcNoError:Success to process error message
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t PcieVdmError_Handling(PcieVdmMsgCtx_t* pRecvMsgCtx)
{
    Error_t  error = cEcError;
    uint32_t socVersion   = 0x0;
    uint32_t ibErrMsgCnt  = 0x0;
    uint32_t ibErrCode    = 0x0;
    uint16_t hwTailPtr    = 0x0;
    uint32_t pktSize      = 0x0;
    MiQueueMgr_t* pMiQueueMgr = &gPcieVdmQueueMgr[cInbound0];

    /// Clear inbound error irq status
    HalNvmeMi_ClearIntrStatus(cIntIbError);

    socVersion = HalApb_GetRevision();
    if (SOC_REV_B0 > socVersion)
    {
        // Debug_Log(cLogNvmeMI, cLogInfo,("PCIeVDM: Unsupported MCTP Message !\n"));
        return cEcUnsupported;
    }

    /// Get Error Fifo message count
    ibErrMsgCnt = HalNvmeMi_GetIbErrorMsgCount();
    // Debug_Log(cLogNvmeMI, cLogInfo, ("[VDMErr] = 0x%x\n", ibErrMsgCnt));
    if (ibErrMsgCnt)
    {
        ibErrCode = HalNvmeMi_GetIbErrorCode();  ///< Read Error Code
        Debug_Log(cLogNvmeMI, cLogInfo, ("ibErrCode = 0x%x\n", ibErrCode));
        TRACELOG_RECORD_ERROR(cTrOobPcieVdmIbError, &ibErrCode, 4);
        switch(ibErrCode & 0xF)
        {
            case cPcieVdmIbPayldMismatchError:  ///<  Hw protocol error, need reset NVMe MI module, maybe need to reset NVMe module
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Payload size mismatch, Need Reset NVMe-MI !\n"));
                error = cEcInvalidCommand;
                //ResetNvmeMiSubModule();
                break;

            case cPcieVdmIbPayldAxiError:        ///<  Reset NVMe MI, if ERROR occurs again, Need to check DDR.
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: AXI error response when writing payload to Inbound receive buffer, Need Reset NVMe-MI !\n"));
                error = cEcInvalidCommand;
                //ResetNvmeMiSubModule();
                break;

            case cPcieVdmIbMsgSomToPendingError:    ///<  Only for HW debug
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: This is for HW debug purpose only !\n"));
                error = cEcInvalidCommand;
                break;

            case cPcieVdmIbNonMsgReceivedError:     ///<  Check NVMe and PCIe config, Reset NVMe MI;
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Non-message Received, Need Reset NVMe-Mi and Check NVMe/PCIe Config !\n"));
                error = cEcInvalidCommand;
                //ResetNvmeMiSubModule();
                break;

            case cPcieVdmIbUnexpectedPacketInError: ///<  Interleaving, Error Code:0xA, Unexpected Middle or End of Packet.
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Unexpected Middle or End of Packet !\n"));
                hwTailPtr = ibErrCode >> 16;
                //UpdateUnexpectedPktMsgPloadSize(pMiQueueMgr, hwTailPtr);
                error = cEcInvalidCommand;
                break;

            case cPcieVdmIbNewMsgBreakInError:      ///<  Interleaving, Error Code:0xC
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Unexpected SOM detected in a packet when a message is on-going !\n"));
                hwTailPtr = ibErrCode >> 16;
                //error = ProcessInterleavingCtrlPrimCmd(pMiQueueMgr, hwTailPtr, pRecvMsgCtx);
                error = cEcInvalidCommand;
                break;

            case cPcieVdmIbPktSeqMismatchError:     ///<  Interleaving, Error Code:0xD, End of Interleaving message.
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Packet sequence number not incremental !\n"));
                hwTailPtr = ibErrCode >> 16;
                //UpdateInterleavingMsgPloadSize(pMiQueueMgr, hwTailPtr);
                error = cEcInvalidCommand;
                break;

            default:
                Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: Unknown Error Code !\n"));
                break;
        }
    }

    HalNvmeMi_ClearError(ENABLE);

    Debug_Log(cLogNvmeMI, cLogDebug,("PCIeVDM: exit handler !\n"));
    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Send response for Interleaving message

    @param[in]  pSendMsgCtx    send message context

    @return    Error_t         cEcInvalidParameter:invalid parameters
                               cecnoerror:send message success
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t PcieVdmError_SendPacket(PcieVdmMsgCtx_t* pSendMsgCtx)
{
    Error_t error = cEcNoError;

    error = PcieVdm_SendPacket(pSendMsgCtx);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Release Interleaving Packet Resource

    @param[in]  portId    receive message port
    @param[in]  plSize    update message queue size

    @return    void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PcieVdmError_UpdateRdPtr(uint8_t portId, uint32_t plSize)
{
    /// Do Not Need Update Message Queue
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Reset NVMe-MI Sub-Module

    @param[in]
    @param[in]

    @return  void
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void ResetNvmeMiSubModule(void)
{
    /// Reset NVMe-MI Sub Module
    HalNvme_CentralControlModuleReset(NVME_MI_RST);

    /// Release PCIe VDM message manager
    PcieVdm_ReleaseMsgQueue();

    /// Init PCIe VDM interrupt
    PcieVdmIrq_Init();

    /// ReInit PCIe VDM Message Queue
    PcieVdm_OneTimeInit();
}

//-----------------------------------------------------------------------------
/**
    @brief Process Control Primitive Command in Interleaving Message

    @param[in]  pIbQueueMgr     Inbound0 Queue manager.
    @param[in]  hwTailPtr       Control Primitive Command tail pointer
    @param[out] pRecvMsgCtx     Received Message Context

    @return     Error_t         cEcNoError: Success to process the Control Primitive Command
                                cEcInvalidParameter: if 'pIbQueueMgr' is NULL(UT check) or
                                                     if 'pRecvMsgCtx' is NULL
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t ProcessInterleavingCtrlPrimCmd(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr, PcieVdmMsgCtx_t* pRecvMsgCtx)
{
    Error_t error = cEcError;
    uint32_t pktStartAddr = 0x0;
    BusXferMsg_t recvMsg;
    PcieVdmRecvHdr_t* pRecvHdr= NULL;
    NvmeMiCtrlPrimMsg_t* pCtrlPrimMsg = NULL;
    uint8_t  isFirstPkt, isInterleavedCPCmd = FALSE, cpCmdCSI, prevCmdCSI = 0x0;
    NvmeMiMsgHdr_t* pMiMsgHdr = NULL;
    uint8_t* pPopMsg = NULL;

    if (NULL ==  pRecvMsgCtx)
    {
        return cEcInvalidParameter;
    }

    /// Update Xfer Info
    if (0x0 == hwTailPtr)
    {
        pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
    }
    else
    {
        // Check this addr is VDM header or Mi raw data
        pktStartAddr = pIbQueueMgr->queueBaseAddr + ((uint32_t)hwTailPtr - sizeof(PcieVdmRecvHdr_t)*2);
        if (pktStartAddr >= (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize))
        {
            pktStartAddr = pIbQueueMgr->queueBaseAddr + (pktStartAddr - (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize));
        }
    }

    pRecvHdr = (PcieVdmRecvHdr_t*)pktStartAddr;
    gRecvMsgCtx.xferInfo.portId      = (uint8_t)(pRecvHdr->dw0.b.portId & 0x0F);
    gRecvMsgCtx.xferInfo.targetPId   = (uint16_t)(pRecvHdr->dw1.b.pcieTargetId);
    // Store the real MCTP header before modification to NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG.
    gRecvMsgCtx.xferInfo.mctpHdr.all = pRecvHdr->mctpHead.all;

    // Check Mi header to determine this interleaved message is CP cmd or not
    pMiMsgHdr = (NvmeMiMsgHdr_t*)(pktStartAddr + sizeof(PcieVdmRecvHdr_t));
    if ((pMiMsgHdr->NMP.Byte0.MsgType == MCTP_MESSAGE_TYPE_NVMEMI) && (pMiMsgHdr->NMP.Byte1.NMIMT == cControlPrimitive))
    {
        pRecvHdr->mctpHead.all = NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG;  ///< Set Flag for Processed Control Primitive Command
        isInterleavedCPCmd = TRUE;
        pCtrlPrimMsg = (NvmeMiCtrlPrimMsg_t*)(pktStartAddr+sizeof(PcieVdmRecvHdr_t));
        cpCmdCSI = pCtrlPrimMsg->msgHdr.NMP.Byte1.CSI;

        if (pCtrlPrimMsg->b.c.CPO == cCtrlPrimAbort)
        {
            Debug_Log(cLogNvmeMI, cLogDebug,("VdmError Interleaved Abort!\n"));
            gInterleavedAbortFlag[cpCmdCSI] = TRUE;
        }
    }
    else
    {
        pRecvHdr->mctpHead.all = NVME_MI_INTERLEAVING_CMD_TO_BE_DROP_FLAG; ///< Set Flag for Drop Command
    }
    Debug_Log(cLogNvmeMI, cLogInfo,("VdmError hwTailPtr: 0x%x, RealMctpHdr: 0x%x\n",hwTailPtr, gRecvMsgCtx.xferInfo.mctpHdr.all));

    /// Get Inbound Message
    pPopMsg = gVdmErrMsgBuf;;
    ASSERT(pPopMsg != NULL);
    MEM_CLR((void *)pPopMsg, ALIGN_CEIL(sizeof(PcieVdmRecvHdr_t)*2, 8));
    MEM_COPY((void *)pPopMsg, (void *)pktStartAddr, sizeof(PcieVdmRecvHdr_t)*2);

    #if NVME_MI_PRINT_VDM_RAWDATA
    D_PRINTF("VdmError pPopMsg:\n");
    for (uint32_t index0=0; index0<(sizeof(PcieVdmRecvHdr_t)+NVME_MI_CTRL_PRIM_CMD_LENGTH); index0++)
    {
        D_PRINTF("0x%02x ", *((uint8_t*)pPopMsg + index0));
        if (index0%8 == 7)
        {
            D_PRINTF("\n");
        }
    }
    D_PRINTF("\n");
    #endif

    if (isInterleavedCPCmd)
    {
        do
        {// Locate the first packet before interleaved CP cmd
            pRecvHdr = (PcieVdmRecvHdr_t*)(pktStartAddr - sizeof(PcieVdmRecvHdr_t)*2);
            if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId)
            {/// Message Header
                if (0x1 == pRecvHdr->mctpHead.b.hdrVer && 0x1 == pRecvHdr->mctpHead.b.som)
                {/// SOM = 0x1, Update message MI header
                    isFirstPkt   = TRUE;
                    pMiMsgHdr    = (NvmeMiMsgHdr_t*)(pktStartAddr - sizeof(PcieVdmRecvHdr_t));
                    prevCmdCSI   = pMiMsgHdr->NMP.Byte1.CSI;

                    if (!gInterleavedAbortFlag[prevCmdCSI])
                    {
                        Debug_Log(cLogNvmeMI, cLogDebug,("Set CSI[%d] to receive state!\n", prevCmdCSI));
                        gNvmeMiInfo[prevCmdCSI].state.SSTA = MI_SSTA_RECEIVE;
                    }
                }
            }

            /// Update pktStartAddr
            pktStartAddr -= sizeof(PcieVdmRecvHdr_t);
            if (pktStartAddr == pIbQueueMgr->queueBaseAddr)
            {
                pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
            }
        }  while (!isFirstPkt);

        // Transfer interleaved CP cmd to MCTP layer
        SetTransmitInfo(pPopMsg, sizeof(PcieVdmRecvHdr_t)+NVME_MI_CTRL_PRIM_CMD_LENGTH);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update Interleaving Message payload size, only available for 1333 B0.

    @param[in]  pIbQueueMgr       Inbound queue Manager
    @param[in]  hwTailPtr         Error Code(0xD) Tail Pointer Value

    @return    Error_t            cEcNoError:Success to update Interleaving Message pay load size.
                                  cEcInvalidParameter:Invalid parameter if 'pIbQueueMgr' is NULL
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t UpdateInterleavingMsgPloadSize(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr)
{
    Error_t error = cEcNoError;
    bool isFirstInterPkt = FALSE;
    uint32_t pktStartAddr = 0x0;
    uint32_t realPayloadSize = 0x0;
    PcieVdmRecvHdr_t* pRecvHdr= NULL;

    if (NULL == pIbQueueMgr)
    {
        return cEcInvalidParameter;
    }

    /// Get Message Start Address
    if (0x0 == hwTailPtr)
    {
        pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
    }
    else
    {
        pktStartAddr = pIbQueueMgr->queueBaseAddr + ((uint32_t)hwTailPtr - sizeof(PcieVdmRecvHdr_t));
        if (pktStartAddr >= (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize))
        {
            pktStartAddr = pIbQueueMgr->queueBaseAddr + (pktStartAddr - (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize));
        }
    }

    do
    {
        pRecvHdr = (PcieVdmRecvHdr_t*)pktStartAddr;
        if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId)
        {/// Message Header
            if (NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG == pRecvHdr->mctpHead.all)
            {/// Interleaving Control Primitive Command
                if (realPayloadSize >= sizeof(PcieVdmRecvHdr_t))
                {
                    realPayloadSize -= sizeof(PcieVdmRecvHdr_t);
                }
            }
            else if ( 0x1 == pRecvHdr->mctpHead.b.hdrVer &&  0x1 == pRecvHdr->mctpHead.b.som)
            {/// SOM = 0x1, Update Interleaving message payload size
                pRecvHdr->dw8.b.payloadSize = realPayloadSize;
                isFirstInterPkt = TRUE;
            }
        }
        else
        {/// Message Pay load
            realPayloadSize += sizeof(PcieVdmRecvHdr_t);
        }

        /// Update pktStartAddr
        pktStartAddr -= sizeof(PcieVdmRecvHdr_t);
        if (pktStartAddr == pIbQueueMgr->queueBaseAddr)
        {
            pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
        }

    }  while (!isFirstInterPkt);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update Unexpected packet Message payload size, only available for 1333 B0.

    @param[in]  pIbQueueMgr       Inbound queue Manager
    @param[in]  hwTailPtr         Error Code(0xD) Tail Pointer Value

    @return    Error_t            cEcNoError:Success to update Interleaving Message pay load size.
                                  cEcInvalidParameter:Invalid parameter if 'pIbQueueMgr' is NULL
**/
//-----------------------------------------------------------------------------
DRAM_CODE static Error_t UpdateUnexpectedPktMsgPloadSize(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr)
{
    Error_t error = cEcNoError;
    bool isFirstInterPkt = FALSE;
    uint32_t pktStartAddr = 0x0;
    uint32_t realPayloadSize = 0x0;
    PcieVdmRecvHdr_t* pRecvHdr= NULL;
    // uint32_t debugStartAddr = 0x0;

    if (NULL == pIbQueueMgr)
    {
        return cEcInvalidParameter;
    }

    /// Get Message Start Address
    if (0x0 == hwTailPtr)
    {
        pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
    }
    else
    {
        pktStartAddr = pIbQueueMgr->queueBaseAddr + ((uint32_t)hwTailPtr - sizeof(PcieVdmRecvHdr_t));
        if (pktStartAddr >= (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize))
        {
            pktStartAddr = pIbQueueMgr->queueBaseAddr + (pktStartAddr - (pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize));
        }
    }
    // debugStartAddr = pktStartAddr;

    do
    {
        pRecvHdr = (PcieVdmRecvHdr_t*)pktStartAddr;
        Debug_Log(cLogNvmeMI, cLogDebug,("mctpHdr: 0x%x, 0x%x\n", pRecvHdr->mctpHead.all, pktStartAddr));
        if (NVME_MI_PCIE_VENDOR_DMTF_VDM_ID == pRecvHdr->dw1.b.vendorId)
        {/// Message Header
            if (NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG == pRecvHdr->mctpHead.all)
            {/// Interleaving Control Primitive Command
                if (realPayloadSize >= sizeof(PcieVdmRecvHdr_t))
                {
                    realPayloadSize -= sizeof(PcieVdmRecvHdr_t);
                }
            }
            else if ( 0x1 == pRecvHdr->mctpHead.b.hdrVer &&  0x1 == pRecvHdr->mctpHead.b.som)
            {/// SOM = 0x1, Update Interleaving message payload size
                pRecvHdr->dw8.b.payloadSize = realPayloadSize;
                isFirstInterPkt = TRUE;
            }
        }
        else
        {/// Message Pay load
            realPayloadSize += sizeof(PcieVdmRecvHdr_t);
        }

        /// Update pktStartAddr
        pktStartAddr -= sizeof(PcieVdmRecvHdr_t);
        if (pktStartAddr == pIbQueueMgr->queueBaseAddr)
        {
            pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
        }

    }  while (!isFirstInterPkt);

    #if NVME_MI_PRINT_VDM_RAWDATA
    D_PRINTF("VdmErrPkt:\n");
    for (uint32_t index=0; index<(realPayloadSize + sizeof(PcieVdmRecvHdr_t)); index++)
    {
        D_PRINTF("0x%02x ", *((uint8_t*)pktStartAddr + index));
        if (index%8 == 7)
        {
            D_PRINTF("\n");
        }
    }
    #endif
    gNvmeMiInfo[0].state.UMEP = TRUE;
    gNvmeMiInfo[1].state.UMEP = TRUE;

    return error;
}
