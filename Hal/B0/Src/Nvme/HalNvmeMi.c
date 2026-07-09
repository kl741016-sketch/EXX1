//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file HalNvmeMi.c
*
* The NVME command fetcher module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "RegNvmeMi.h"
#include "HalNvmeMi.h"
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "RegNvmeCent.h"
#include "HalCpu.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"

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
/// Check entry size aligned with specified 'align'
#define MI_CHECK_64BYTE_ALIGNED(addr, returnVal)         do\
{                                                         \
    if (!TEST_ALIGNED((addr), 64))                        \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)

/// Check input pointer whether null or not
#define MI_CHECK_PTR_NOT_NULL(ptr, returnVal)              do\
{                                                         \
    if ((ptr) == NULL)                                    \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)

#define  MIREG32_READ(x)       (*(volatile uint32_t*)(x))
#define  MIREG32_WRITE(x, v)   (*(volatile uint32_t*)(x) = (uint32_t)(v))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//@brief NVMe-MI message queue control structure
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t HEAD_PTR          :16;      ///< BIT [15:0] HEAD_PTR
        uint32_t TAIL_PTR          :16;      ///< BIT [31:16] TAIL_PTR
    } b;
} NvmeMiRwPtr_t;

//@brief NVMe-MI queue control structure
typedef struct MiQueueCtrl_t
{
    uint32_t baseAddr;                      ///< The base address of message queue
    uint32_t limitAddr;                     ///< The limit address of message queue
    NvmeMiRwPtr_t miRwPtr;                  ///< Inbound/Outbound Buffer Pointer
} MiQueueCtrl_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
ATTR_ALWAYS_INLINE static volatile MiQueueCtrl_t* GetQueueAddress(NvmeMiQueueId_t queueId);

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

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable interrupt by bit mask.

    @param[in]  intrMskval      Interrupt bit mask
    @param[in]  enable          TRUE:  Enable the mask interrupt.
                                FALSE: Disable the mask interrupt.

    @return     Error_t         cHalEcInvalidParameter: input value is invalid.
                                cEcNoError: configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_EnIntr(uint32_t intrMskval, bool enable)
{
    if ((intrMskval & BITS_U32(15,6)) || (intrMskval & BITS_U32(31,18)))
    {
        return cEcInvalidParameter;
    }

    if (enable)
    {
        rNvmeMi.managementInterfaceIntrEnable.all |= intrMskval;
    }
    else
    {
        rNvmeMi.managementInterfaceIntrEnable.all &= ~intrMskval;
   }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear interrupt status.

    @param[in]  intrBit      interrupt bit

    @return     Error_t     cHalEcInvalidParameter: input value is invalid.
                            cEcNoError: configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_ClearIntrStatus(uint32_t IntrMskval)
{
    if ((IntrMskval & BITS_U32(15,6)) || (IntrMskval & BITS_U32(31,18)))
    {
        return cEcInvalidParameter;
    }

    rNvmeMi.managementInterfaceIntrStatus.all |= IntrMskval;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe-Mi message queue.

    @param[in]  pQueueInfo      The parameters of MI queue, which is defined by MiMsgQueueInfo_t
    @param[in]  pQueueMgr       FW queue manager which includes queue size and queue pointer

    @return     Error_t         cHalEcInvalidParameter: The input parameter is invalid.
                                cEcNoError: configure the queue successfully.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_InitQueue(NvmeMiQueueInfo_t *pQueueInfo, MiQueueMgr_t* pQueueMgr)
{
    MI_CHECK_PTR_NOT_NULL(pQueueInfo, MI_INVAILD_PARAM);
    MI_CHECK_PTR_NOT_NULL(pQueueMgr, MI_INVAILD_PARAM);
    MI_CHECK_64BYTE_ALIGNED(pQueueInfo->qBufRange, cEcInvalidParameter);

    if (pQueueInfo->queueId >= cNumberOfMiQueue || pQueueInfo->queueId == cInbound1)
    {
        return cEcInvalidParameter;
    }

    if (pQueueInfo->qBufRange < NVME_MI_PCIE_VDM_DEFAULT_QUEUE_RANGE)
    {
        return cEcQueueInvalidSize;
    }

    /// Initialize Inbound Port Queue
    volatile MiQueueCtrl_t* pMsgQueueCtrl = GetQueueAddress(pQueueInfo->queueId);
    if (NULL == pMsgQueueCtrl)
    {
        return cEcInvalidParameter;
    }
    pMsgQueueCtrl->baseAddr = MI_CONVERT_ADDR(HalCpu_GetAxiAddr(pQueueInfo->qBaseAddr));
    pMsgQueueCtrl->limitAddr = MI_CONVERT_ADDR(HalCpu_GetAxiAddr(pQueueInfo->qBaseAddr) + pQueueInfo->qBufRange - 1);

    pQueueMgr->queueId = pQueueInfo->queueId;
    pQueueMgr->queueBaseAddr = pQueueInfo->qBaseAddr;
    pQueueMgr->queueSize = pQueueInfo->qBufRange;
    pQueueMgr->hwPtr = 0;
    pQueueMgr->fwPtr = 0;

    pQueueMgr->pHwHeadPtr = (uint16_t *)&pMsgQueueCtrl->miRwPtr;   /// Low 16bits is head
    pQueueMgr->pHwTailPtr = (uint16_t *)((uint32_t)&pMsgQueueCtrl->miRwPtr + sizeof(uint16_t));   /// High 16bits is tail

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set flag of MI init done.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_InitDone(void)
{
    rNvmeMi.managementInterfaceControl.b.INIT_DONE = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Inbound configure the Header 3DW and 4DW Position of PCIe IP awmisc_info_hdr_34dw.

    @param[in]  select      TRUE:  4DW is upper 64 bit of PCIe IP awmisc_info_hdr_34dw.
                            FALSE: 4DW is lower 64 bit of PCIe IP awmisc_info_hdr_34dw.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_HeaderSelect(NvmeMi34dwSel_t select)
{
    rNvmeMi.managementInterfaceCfg.b.CFG_IB_SEL_HDR_34DW = select;
}

//-----------------------------------------------------------------------------
/**
    @brief Whether is a new receive message or send finish

    @param[in]

    @return     bool         TRUE: Is a new message or send message.
                             FALSE: Not a new message
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsNewIncomingMsg(void)
{
    return  (0x1 == rNvmeCent.centIntp.b.MIGSP);
}

//-----------------------------------------------------------------------------
/**
    @brief Get interrupt status.

    @param[in]

    @return     uint32_t         interrupt status:
                                 BIT(0):cIntIbP0ReceivedMsg
                                 BIT(1):cIntIbP1ReceivedMsg
                                 BIT(2):cIntIbP0BufFull
                                 BIT(3):cIntIbP1BufFull
                                 BIT(4):cIntIbError
                                 BIT(16):cIntObMsgDone
                                 BIT(17):cIntObBufEmpty
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIntrStatus(void)
{
    return  rNvmeMi.managementInterfaceIntrStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Pop all of available entries from Inbound queue.

    @param[in]  pIbQueueMgr     Inbound Queue manager.
    @param[out] pRecvMsg        output informations: buffer address and length(bytes).

    @return     Error_t         cEcNoError: Success to pop entries from queue buffer.
                                MI_INVAILD_PARAM: if 'pIbQueueMgr' is NULL(UT check).
                                                  if 'pRecvMsg' is NULL(UT check).
                                cEcBufferEmpty: No New Message.
**/
//-----------------------------------------------------------------------------
ITCM_CODE Error_t HalNvmeMi_PopIbQueueEntries(MiQueueMgr_t* pIbQueueMgr, BusXferMsg_t* pRecvMsg)
{
    Error_t error = cEcNoError;
    uint32_t pktStartAddr = 0x0;
    uint32_t msgSize   = 0x00;
    uint16_t hwTailPtr = 0x0;
    uint32_t ibHwHeadTailPtr = 0x0;

    MI_CHECK_PTR_NOT_NULL(pIbQueueMgr, MI_INVAILD_PARAM);
    MI_CHECK_PTR_NOT_NULL(pRecvMsg, MI_INVAILD_PARAM);

    /// Init Packet Start Address
    ibHwHeadTailPtr = *(volatile uint32_t*)(pIbQueueMgr->pHwHeadPtr);
    hwTailPtr = (ibHwHeadTailPtr >> 16) & 0xFFFF;

    /// Check Whether a New Message
    if (pIbQueueMgr->fwPtr == hwTailPtr)
    {
        return cEcBufferEmpty;
    }

    /// Update RecvdMsg Info
    pktStartAddr = pIbQueueMgr->queueBaseAddr + (uint32_t)pIbQueueMgr->fwPtr;
    pRecvMsg->recvBuf.pBuf0 = (void *)pktStartAddr;
    if (hwTailPtr > pIbQueueMgr->fwPtr)
    {/// Normal Message Queue
        pRecvMsg->recvBuf.buf0Size = (hwTailPtr - pIbQueueMgr->fwPtr);
        pRecvMsg->recvBuf.buf1Size = 0x0;
    }
    else
    {/// WrapAround Message Queue
        pRecvMsg->recvBuf.buf0Size = pIbQueueMgr->queueSize - pIbQueueMgr->fwPtr;

        if (hwTailPtr > 0)
        {
            pRecvMsg->recvBuf.pBuf1 = (void *)pIbQueueMgr->queueBaseAddr;
            pRecvMsg->recvBuf.buf1Size = hwTailPtr;
        }
        else
        {
            pRecvMsg->recvBuf.pBuf1 = NULL;
            pRecvMsg->recvBuf.buf1Size = 0;
        }
    }

    /// Update firmware pointer
    pIbQueueMgr->fwPtr = hwTailPtr;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Peek Control Primitive Command from interleaving message, only available for 1333 B0.

    @param[in]  pIbQueueMgr     Inbound Queue manager.
    @param[in]  hwTailPtr       Control Primitive Command tail pointer
    @param[out] pRecvMsg        output informations: buffer address and length(bytes)

    @return     Error_t         cEcNoError: Success to peek the Control Primitive Command
                                MI_INVAILD_PARAM: if 'pIbQueueMgr' is NULL(UT check) or
                                                  if 'pRecvMsg' is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_PeekCtrlPrimCmd(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr, BusXferMsg_t* pRecvMsg)
{
    Error_t error = cEcNoError;
    uint32_t msgSize   = 0x00;
    uint32_t pktStartAddr = 0x0;
    PcieVdmRecvHdr_t* pRecvHdr= NULL;

    MI_CHECK_PTR_NOT_NULL(pIbQueueMgr, MI_INVAILD_PARAM);
    MI_CHECK_PTR_NOT_NULL(pRecvMsg, MI_INVAILD_PARAM);

    if (0x0 == hwTailPtr)
    {/// Wrap Around Message
        pktStartAddr = pIbQueueMgr->queueBaseAddr + pIbQueueMgr->queueSize - sizeof(PcieVdmRecvHdr_t);
        pRecvHdr = (PcieVdmRecvHdr_t*)pktStartAddr;
        pRecvMsg->recvBuf.pBuf0 = (void *)pktStartAddr;
        pRecvMsg->recvBuf.buf0Size  = sizeof(PcieVdmRecvHdr_t);

        pRecvMsg->recvBuf.pBuf1 = (void *)pIbQueueMgr->queueBaseAddr;
        pRecvMsg->recvBuf.buf1Size = pRecvHdr->dw8.b.payloadSize;
    }
    else
    {/// Normal message
        pktStartAddr = pIbQueueMgr->queueBaseAddr + ((uint32_t)hwTailPtr - sizeof(PcieVdmRecvHdr_t));
        pRecvHdr = (PcieVdmRecvHdr_t*)pktStartAddr;
        msgSize = sizeof(PcieVdmRecvHdr_t) + pRecvHdr->dw8.b.payloadSize;

        pRecvMsg->recvBuf.pBuf0 = (void *)pktStartAddr;
        pRecvMsg->recvBuf.buf0Size = msgSize;
        pRecvMsg->recvBuf.buf1Size = 0x0;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update Inbound Head pointer after firmware reads buffer

    @param[in]  pIbQueueMgr     Inbound port queue manager which has queue header and queue buffer
    @param[in]  byteCnt         Bytes count to be added to the head pointer of Inbound queue

    @return     Error_t         cEcNoError:Update Inbound Headptr success.
                                cEcInvalidParameter:Invalid parameter.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_UpdateIbHeadPtr(MiQueueMgr_t* pIbQueueMgr, uint32_t byteCnt)
{
    MI_CHECK_PTR_NOT_NULL(pIbQueueMgr, MI_INVAILD_PARAM);
    MI_CHECK_64BYTE_ALIGNED(byteCnt, MI_INVAILD_PARAM);

    pIbQueueMgr->hwPtr += byteCnt;
    if (pIbQueueMgr->hwPtr >= pIbQueueMgr->queueSize)
    {
         pIbQueueMgr->hwPtr -= pIbQueueMgr->queueSize;
    }

    *(pIbQueueMgr->pHwHeadPtr) = pIbQueueMgr->hwPtr;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Request message entries from the Outbound queue.

    @param[in]  pObQueueMgr     Message queue manager.
    @param[in]  sendMsgSize     Requested message size in byte
    @param[out] pBusSendMsg     Request Send Message Buffer

    @return     Error_t         cEcNoError: Success to request entrie for Outbound message.
                                MI_INVAILD_PARAM : if 'pObQueueMgr' is NULL(UT check)
                                                   if 'pBusSendMsg' is NULL
                                cEcOutOfMemory: Outbound Buffer full.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_ReqObEntry(MiQueueMgr_t* pObQueueMgr, uint32_t sendMsgSize, BusXferMsg_t* pBusSendMsg)
{
    Error_t  error = cEcNoError;
    uint32_t obHwHeadTailPtr = 0x0;
    uint16_t hwHeadPtr = 0x0;

    MI_CHECK_PTR_NOT_NULL(pObQueueMgr, MI_INVAILD_PARAM);
    MI_CHECK_PTR_NOT_NULL(pBusSendMsg, MI_INVAILD_PARAM);

    obHwHeadTailPtr = *(volatile uint32_t*)(pObQueueMgr->pHwHeadPtr);
    hwHeadPtr = obHwHeadTailPtr & 0xFFFF;

     /// Update sendMsgSize by 0x40 Align
    if (0x0 != sendMsgSize % NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
    {
        sendMsgSize = (sendMsgSize / NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE + 1 ) * NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    }

    /// Request Send Buffer
    if (pObQueueMgr->fwPtr >= hwHeadPtr)
    {/// Normal
        if (pObQueueMgr->fwPtr + sendMsgSize <= pObQueueMgr->queueSize)
        {
            pBusSendMsg->sendBuf.pBuf0 = (void *)(pObQueueMgr->queueBaseAddr + (uint32_t)pObQueueMgr->fwPtr);
            pBusSendMsg->sendBuf.buf0Size = sendMsgSize;
            pBusSendMsg->sendBuf.buf1Size = 0x0;
        }
        else if ((pObQueueMgr->fwPtr + sendMsgSize - pObQueueMgr->queueSize) > hwHeadPtr)
        {/// Check Outbound Buffer Full
            return cEcOutOfMemory;
        }
        else
        {
            pBusSendMsg->sendBuf.pBuf0 = (void *)(pObQueueMgr->queueBaseAddr + (uint32_t)pObQueueMgr->fwPtr);
            pBusSendMsg->sendBuf.buf0Size = pObQueueMgr->queueSize - (uint32_t)pObQueueMgr->fwPtr;

            pBusSendMsg->sendBuf.pBuf1 = (void *)pObQueueMgr->queueBaseAddr;
            pBusSendMsg->sendBuf.buf1Size = sendMsgSize - pBusSendMsg->sendBuf.buf0Size;
        }
    }
    else
    {/// Wrap Around
        if (hwHeadPtr - pObQueueMgr->fwPtr < sendMsgSize)
        {/// Check Outbound Buffer Full
            return cEcOutOfMemory;
        }
        else
        {
            pBusSendMsg->sendBuf.pBuf0 = (void *)(pObQueueMgr->queueBaseAddr + pObQueueMgr->fwPtr);
            pBusSendMsg->sendBuf.buf0Size = sendMsgSize;
            pBusSendMsg->sendBuf.buf1Size = 0x0;
        }
    }

    /// Update firmware pointer
    pObQueueMgr->fwPtr += sendMsgSize;
    if (0x0 != pObQueueMgr->fwPtr % NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
    {
        pObQueueMgr->fwPtr = (pObQueueMgr->fwPtr / NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE + 1 ) * NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    }

    if (pObQueueMgr->fwPtr >= pObQueueMgr->queueSize)
    {
        pObQueueMgr->fwPtr -= pObQueueMgr->queueSize;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Update Outbound Tail pointer after firmware reads buffer, If firmware updates this tail pointer,
           MI fetches data from transmit buffer then sends to host system based on header configuration

    @param[in]  pObQueueMgr  Outbound port queue manager which has queue header and queue buffer
    @param[in]  byteCnt      Bytes count to be added to the tail pointer of Outbound queue

    @return     Error_t         cEcNoError:Update Outbound hardware Header pointer success.
                                cEcInvalidParameter:Invalid parameter.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_UpdateObTailPtr(MiQueueMgr_t* pObQueueMgr, uint32_t byteCnt)
{
    uint32_t updateHeadTailPtr  = 0x0;

    MI_CHECK_PTR_NOT_NULL(pObQueueMgr, MI_INVAILD_PARAM);

    /// Update byteCnt by 0x40 Align
    if (0x0 != byteCnt % NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE)
    {
        byteCnt = (byteCnt / NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE + 1 ) * NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE;
    }

    pObQueueMgr->hwPtr += byteCnt;
    if (pObQueueMgr->hwPtr >= pObQueueMgr->queueSize)
    {
        pObQueueMgr->hwPtr -= pObQueueMgr->queueSize;
    }

    updateHeadTailPtr = *(volatile uint32_t*)(pObQueueMgr->pHwHeadPtr);
    updateHeadTailPtr = (updateHeadTailPtr & 0xFFFF) | (pObQueueMgr->hwPtr << 16);
    MIREG32_WRITE(pObQueueMgr->pHwHeadPtr, updateHeadTailPtr);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the IB buffer is full

    @param[in]  queueId  IB0 or IB1.

    @return     uint32_t   0     : IB buffer is full
                           1     : IB buffer is not full
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_IsIbBufFull(NvmeMiQueueId_t queueId)
{
    if (queueId > cInbound0)
    {
        return MI_QUEUE_TYPE_ERROR;
    }

    return (rNvmeMi.managementInterfaceIntrStatus.b.INT_IB_P0_BUF_FULL == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the outbound buffer is empty.

    @param[in]  None

    @return     bool   TRUE:  OB buffer is empty
                       FALSE: OB buffer is not empty
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsObBufEmpty(void)
{
    return (rNvmeMi.managementInterfaceIntrStatus.b.INT_OB_BUF_EMPTY == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the inbound prot0 receive message.

    @param[in]  None

    @return     bool   TRUE:  IB0 receive a message
                       FALSE: IB0 do not receive a message
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsIbP0ReceiveMsg(void)
{
    return (rNvmeMi.managementInterfaceIntrStatus.b.INT_IB_P0_RECEIVED_MSG == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the OB message Transmitted is done

    @param[in]  None

    @return     bool   TRUE:  OB message Transmitted done
                       FALSE: OB message still Transmitted
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsObMsgTransDone(void)
{
    return (rNvmeMi.managementInterfaceIntrStatus.b.INT_OB_MSG_DONE == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Inbound Error, disabled because error request would recovered by retry.

    @param[in]  bool    ENABLE:Enable Inbound clear error
                        DISABLE:Disable Inbound Clear error

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_ClearError(bool enable)
{
    rNvmeMi.managementInterfaceControl.b.SIG_IB_CLEAR_ERROR = enable;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound error code.

    @param[in]  none

    @return     uint32_t  inbound error code
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIbErrorCode(void)
{
    rNvmeMi.managementInterfaceCfg.b.CFG_IB_ERR_ACCESS = 0x1;  ///< write 1 to pop mi error fifo
    return rNvmeMi.errorCodeForInboundDatapath;
}

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Inbound Error Fifo is full, only available for 1333 B0.

    @param[in]  None

    @return     bool   TRUE:  Inbound error fifo is full
                       FALSE: Inbound error fifo is not full
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsIbErrorFifoFull(void)
{
    return (rNvmeMi.managementInterfaceIntrStatus.b.INT_IB_ERROR_FIFO_FULL == 1);
}

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe VDM configuration status, only available for 1333 B0.

    @param[in]  none

    @return     uint32_t  configuration status:
                          bit0: Set IB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit1: Set WRONG_ADDR_RPT_EN enable; ///< 0x0:Disable; 0x1:Enable;
                          bit2: Set OB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit3: Set IB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit4: Set OB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit5: Set IGNORE_NON_MSG enable;    ///< 0x0:Disable; 0x1:Enable Ignore Non Message;
                          bit6: Set EN_R3_ERR_CHK enable;     ///< 0x0:Disable R3 ERR CHK; 0x1:Enable R3 ERR CHK;
                          bit7: Set IB_ERR_ACCESS enable;     ///< 0x0:Disable ERR Access; 0x1:Enable ERR Access;
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetVdmConfiguration(void)
{
    return rNvmeMi.managementInterfaceCfg.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Bit Mode, only available for 1333 B0.

    @param[in]  queueId      Message queue id
    @param[in]  bitMode      Use Upper64bit or Lower64bit for 34DW.

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// Error_t HalNvmeMi_SetVdmBitMode(NvmeMiQueueId_t queueId, NvmeMiBitMode_t bitMode)
// {
//     Error_t error = cEcNoError;
//
//     if (cInbound0 == queueId)
//     {
//         rNvmeMi.managementInterfaceCfg.b.CFG_IB_SEL_HDR_34DW = bitMode;
//     }
//     else if (cOutbound == queueId)
//     {
//         rNvmeMi.managementInterfaceCfg.b.CFG_OB_SEL_HDR_34DW = bitMode;
//     }
//     else
//     {
//         error = cEcInvalidParameter;
//     }
//
//     return error;
// }

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Endian mode, only available for 1333 B0.

    @param[in]  queueId      Message queue id
    @param[in]  bitMode      Set IB/OB BigEndian or Little Endian

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// Error_t HalNvmeMi_SetVdmEndianMode(NvmeMiQueueId_t queueId, NvmeMiEndianMode_t endianMode)
// {
//     Error_t error = cEcNoError;
//
//     if (cInbound0 == queueId)
//     {
//         rNvmeMi.managementInterfaceCfg.b.CFG_IB_SEL_ENDIAN = endianMode;
//     }
//     else if (cOutbound == queueId)
//     {
//         rNvmeMi.managementInterfaceCfg.b.CFG_OB_SEL_ENDIAN = endianMode;
//     }
//     else
//     {
//         error = cEcInvalidParameter;
//     }
//
//     return error;
// }

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM error status, only available for 1333 B0.

    @param[in]  cfgItemSel    Select configuration items
    @param[in]  enable        Enable/Disable error status.

    @return    Error_t        cEcNoError:Set configuration success.
                              cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_SetVdmErrorStatus(PcieVdmConfigurationItem_t cfgItemSel, bool enable)
{
    Error_t error = cEcNoError;

    if (cPcieVdmErrAddrReportEnable == cfgItemSel)
    {
        rNvmeMi.managementInterfaceCfg.b.CFG_WRONG_ADDR_ERROR = enable;
    }
    else if (cPcieVdmIgnoreNonMsgEnable == cfgItemSel)
    {
        rNvmeMi.managementInterfaceCfg.b.CFG_IGNORE_NON_MSG = enable;
    }
    else  if (cPcieVdmR3ErrChkEnable == cfgItemSel)
    {
        rNvmeMi.managementInterfaceCfg.b.CFG_EN_R3_ERR_CHK = enable;
    }
    else
    {
        error = cEcInvalidParameter;
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound firmware tail pointer, only available for 1333 B0.

    @param[in]

    @return    uint16_t       inbound firmware tail pointer value
**/
//-----------------------------------------------------------------------------
uint16_t HalNvmeMi_GetFwTailPointer(void)
{
    return rNvmeMi.managementInterfaceInboundFwPointer.b.IB_FW_TAIL_PTR;
}

//-----------------------------------------------------------------------------
/**
    @brief Get inbound error fifo message count, only available for 1333 B0.

    @param[in]

    @return    uint32_t    Inbound Error Fifo message count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIbErrorMsgCount(void)
{
    return rNvmeMi.managementInterfaceErrorCount.b.ERROR_COUNT;
}

//-----------------------------------------------------------------------------
/**
    @brief Get request Id.

    @param[in]  portId            Pcie port index

    @return     uint16_t          requester PCIe id
**/
//-----------------------------------------------------------------------------
uint16_t HalNvmeMi_GetRequestId(PciePort_t portId)
{
    if (portId == cPciePort0)
    {
       return rPcieAssistX4.pcieX4AssistPcieCoreRadmGeneral0.b.RADM_MSG_REQ_ID;
    }
    else
    {
       return rPcieAssistX2.pcieX2AssistPcieCoreRadmGeneral0.b.RADM_MSG_REQ_ID;
    }
}
/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief NVMe Mi get queue context base address for inbound0/1 or outbound.

    @param[in]  queueId            Queue type

    @return     NvmeMiQueue_t*     Register base address of the target queue
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static volatile MiQueueCtrl_t* GetQueueAddress(NvmeMiQueueId_t queueId)
{
    volatile MiQueueCtrl_t* pMiQueueContext = NULL;

    if (cInbound0 == queueId)
    {
        pMiQueueContext = (volatile MiQueueCtrl_t*)(uint32_t)(&rNvmeMi.inboundBufferPort0BaseAddress);
    }
    else if (cOutbound == queueId)
    {
        pMiQueueContext = (volatile MiQueueCtrl_t*)(uint32_t)(&rNvmeMi.outboundBufferBaseAddress);
    }
    else
    {
        pMiQueueContext = NULL;
    }

    return pMiQueueContext;
}
