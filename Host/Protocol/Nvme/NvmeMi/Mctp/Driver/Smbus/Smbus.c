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
* @file Smbus.c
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
// #include "HalIrqNvic.h"
#include "AutoInit.h"
#include "Mathematics.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Debug.h"
#include "Smbus.h"
#include "Debug.h"
#include "HalPmu.h"

#if (_CLUSTER_ == _EX_CLUSTER_)
#include "HalIrqNvic.h"
#include "TraceLogRecord.h"
#else
#include "HalIrqGic.h"
#endif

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
#define SMBUS_MSG_MCTP_BIT_DEF_VALUE   (0x01)
#define SMBUS_DST_SLAVE_ADDR_INDEX     (0x00)
#define SMBUS_DST_SLAVE_ADDR_PAYLOAD   (0x01)
#define SMBUS_PAYLOAD_SIZE_INDEX       (0x02)
#define SMBUS_PAYLOAD_SIZE_OFFSET      (0x01)
#define SMBUS_SRC_SLAVE_ADDR_INDEX     (0x03)
#define SMBUS_SRC_SLAVE_ADDR_PAYLOAD   (0x01)
#define SMBUS_PEC_PAYLOAD              (0x01)
#define SMBUS_DST_SLAVE_ADDR_PAYLOAD   (0x01)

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
static uint8_t GetPloadSize(void);
static void NotifyHostDoArp(void);
static uint32_t GetRecvDataLength(void);
static void InitSmbusArp(I2cPort_t i2cPort);
static void InitSmbusSendMsgHdr(SmbusHead_t* pHdr, SmbusMsgCtx_t* pSendMsgCtx);
static void UpdateRecvMsgPloadContext(SmbusMsgCtx_t* pRecvMsgCtx, uint32_t curRdPtr, uint32_t plSize, uint8_t dstSlaveAddr, uint8_t srcSlaveAddr);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
SmbusMsgQueue_t gSmbusRecvBuffer;
static uint8_t * gCrcChkBuf;
uint8_t * gSmbusSendBuf;
static uint32_t gSendBufOffset;
#if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
uint8_t *gVdmIbMsg;
uint32_t gMiMsgLen = 0;
#endif

#if (_CLUSTER_ == _FE_CLUSTER_)
static uint8_t gLoaderSmbusRecvBuffer[SMBUS_BUF_LOADER_MAX_SIZE];
static uint8_t gLoaderSmbusSendBuffer[SMBUS_BUF_LOADER_MAX_SIZE];
static uint8_t gLoaderCrcChkBuf[SMBUS_BUF_LOADER_MAX_SIZE];
#endif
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
#if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
extern Error_t SetTransmitInfo(uint8_t *pPopMsg, uint32_t totalMsgSize);
extern Error_t PcieVdmRecvIbMsg(uint16_t portId, BusXferMsg_t busRecvdMsg);
#endif

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Init smbus message, including port, workMode, Speed, DataLength, recvBuf,
           sendBuf;register smbus interrupt and enable SMBus interrupt.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Smbus_OneTimeInit(void)
{
    #if (_CLUSTER_ == _EX_CLUSTER_)
    /// Init smbus recv buf
    gSmbusRecvBuffer.pBuf = (void *) DDR_AllocBuffer("gSmbusRecvBuffer.pBuf", SMBUS_BUF_MAX_SIZE, 8);
    ASSERT(gSmbusRecvBuffer.pBuf != NULL);
    MEM_CLR(gSmbusRecvBuffer.pBuf,ALIGN_CEIL(SMBUS_BUF_MAX_SIZE, 8));

    /// Init smbus send buf
    gSmbusSendBuf = (uint8_t*) DDR_AllocBuffer("gSmbusSendBuf", SMBUS_SENDBUF_MAX_SIZE, 8);
    MEM_CLR(gSmbusSendBuf, ALIGN_CEIL(SMBUS_SENDBUF_MAX_SIZE, 8));

    /// Init CRC check buf
    gCrcChkBuf = (uint8_t*) DDR_AllocBuffer("CrcChkBuf", SMBUS_BUF_MAX_SIZE, 8);
    MEM_CLR(gCrcChkBuf, ALIGN_CEIL(SMBUS_BUF_MAX_SIZE, 8));

    #if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
    /// Init VDM test buf
    gVdmIbMsg= (uint8_t*) DDR_AllocBuffer("gVdmIbMsg", 4224, 8);
    MEM_CLR(gVdmIbMsg, ALIGN_CEIL(4224, 8));
    #endif

    /// Init read/write pointer
    gSmbusRecvBuffer.rdPtr   = 0x0;
    gSmbusRecvBuffer.wrPtr   = 0x0;
    gSmbusRecvBuffer.maxSize = SMBUS_BUF_MAX_SIZE;
    gSendBufOffset           = 0x0;

    #else
    /// Init smbus recv buf
    gSmbusRecvBuffer.pBuf = gLoaderSmbusRecvBuffer;
    ASSERT(gSmbusRecvBuffer.pBuf != NULL);
    MEM_CLR(gSmbusRecvBuffer.pBuf,ALIGN_CEIL(SMBUS_BUF_LOADER_MAX_SIZE, 4));

    /// Init smbus send buf
    gSmbusSendBuf = gLoaderSmbusSendBuffer;
    ASSERT(gSmbusSendBuf != NULL);
    MEM_CLR(gSmbusSendBuf, ALIGN_CEIL(SMBUS_BUF_LOADER_MAX_SIZE, 4));

    /// Init CRC check buf
    gCrcChkBuf = gLoaderCrcChkBuf;
    ASSERT(gCrcChkBuf != NULL);
    MEM_CLR(gCrcChkBuf, ALIGN_CEIL(SMBUS_BUF_LOADER_MAX_SIZE, 4));

    /// Init read/write pointer
    gSmbusRecvBuffer.rdPtr   = 0x0;
    gSmbusRecvBuffer.wrPtr   = 0x0;
    gSmbusRecvBuffer.maxSize = SMBUS_BUF_LOADER_MAX_SIZE;
    gSendBufOffset           = 0x0;

    #endif

    /// Init smbus i2c
    SmbusI2c_OneTimeInit();
}

//-----------------------------------------------------------------------------
/**
    @brief Update read pointer

    @param[in]  portId    received message port id
    @param[in]  plSize    update read pointer size

    @return    void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Smbus_UpdateRdPtr(uint8_t portId, uint32_t plSize)
{
    uint8_t extraSize = sizeof(SmbusHead_t) + SMBUS_PEC_PAYLOAD;  ///< add Header + PEC payload

    if (gSmbusRecvBuffer.rdPtr + plSize + extraSize < gSmbusRecvBuffer.maxSize)
    {
        gSmbusRecvBuffer.rdPtr  += plSize + extraSize;
    }
    else
    {
        gSmbusRecvBuffer.rdPtr = (gSmbusRecvBuffer.rdPtr + plSize + extraSize - gSmbusRecvBuffer.maxSize);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Update write pointer

    @param[in]  portId    received message port id
    @param[in]  plSize    update read pointer size

    @return    void
**/
//-----------------------------------------------------------------------------
void Smbus_UpdateWrPtr(void)
{
    uint32_t pktSize = SMBUS_NO_PACKET;
    uint32_t wrapAroundSize = 0;
    uint8_t  smbusHdrOffset = 3;
    uint8_t  smbusCmdCodeOffset = 1;
    uint8_t  vdmHdrOffset = 8;
    uint8_t  mctpHdrOffset = 4;
    uint32_t  bufStart = 0;
    SmbusI2cBuf_t pRxInfo = {0};
    SmbusI2c_GetI2cRxDataSize(&pRxInfo);
    pktSize = pRxInfo.length;
    bufStart = pRxInfo.start;
    #if Z170_VDM_MCTP_TEST
    if (pktSize > SMBUS_NO_PACKET)
    #else
    if (pktSize > SMBUS_NO_PACKET)
    #endif
    {
        for (uint32_t idx = 0; idx < pktSize; idx++)
        {
            gSmbusRecvBuffer.wrPtr %= gSmbusRecvBuffer.maxSize;
            bufStart %= gSmbusRecvBuffer.maxSize;

            *((uint8_t *)gSmbusRecvBuffer.pBuf + gSmbusRecvBuffer.wrPtr) = gSmbusI2cRxBuf[bufStart];
            //__asm volatile("DMB        \n");
            // D_PRINTF("RecvBuf|%d, I2cRxBuf|%d \n", *((uint8_t *)gSmbusRecvBuffer.pBuf + gSmbusRecvBuffer.wrPtr), gSmbusI2cRxBuf[bufStart]);

            //D_PRINTF("%02X ", gSmbusI2cRxBuf[idx]);
            //if(idx % 8 == 0) D_PRINTF("\n");
            gSmbusRecvBuffer.wrPtr++;
            bufStart++;
        }
        #if 0
        if (gSmbusRecvBuffer.wrPtr + pktSize < gSmbusRecvBuffer.maxSize)
        {
            #if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
                D_PRINTF("wrPtr = %d, pktSize = %d\n", gSmbusRecvBuffer.wrPtr, pktSize);
                // Copy MCTP header
                MEM_COPY(gVdmIbMsg + vdmHdrOffset, (void *)gSmbusI2cRxBuf + smbusCmdCodeOffset, mctpHdrOffset);
                // Copy Mi Msg
                gMiMsgLen = pktSize- smbusCmdCodeOffset - mctpHdrOffset;
                MEM_COPY(gVdmIbMsg + 64, (void *)gSmbusI2cRxBuf+ smbusCmdCodeOffset + mctpHdrOffset, gMiMsgLen);
            #else
                MEM_COPY(gSmbusRecvBuffer.pBuf + gSmbusRecvBuffer.wrPtr, (void*)gSmbusI2cRxBuf, pktSize);
            #endif
            gSmbusRecvBuffer.wrPtr += pktSize;
        }
        else
        {
            MEM_COPY(gSmbusRecvBuffer.pBuf + gSmbusRecvBuffer.wrPtr, (void*)gSmbusI2cRxBuf, gSmbusRecvBuffer.maxSize - gSmbusRecvBuffer.wrPtr);

            wrapAroundSize = pktSize - (gSmbusRecvBuffer.maxSize - gSmbusRecvBuffer.wrPtr);
            MEM_COPY(gSmbusRecvBuffer.pBuf, (void*) (gSmbusI2cRxBuf + (gSmbusRecvBuffer.maxSize - gSmbusRecvBuffer.wrPtr)), wrapAroundSize);

            gSmbusRecvBuffer.wrPtr = (gSmbusRecvBuffer.wrPtr + pktSize - gSmbusRecvBuffer.maxSize);
        }

        #if (_CLUSTER_ == _EX_CLUSTER_)
        MEM_CLR(gSmbusI2cRxBuf, SMBUS_BUF_MAX_SIZE);
        #else
        MEM_CLR(gSmbusI2cRxBuf, SMBUS_BUF_LOADER_MAX_SIZE);
        #endif
        #endif
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Receive message.

    @param[in]  pRecvMsgCtx  received message context
    @param[in]

    @return     Error_t     cEcInvalidCommand: receive invalid mi command
                            cEcNoError       : receive mi command success
**/
//-----------------------------------------------------------------------------
#if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
Error_t Smbus_ReadPacket(SmbusMsgCtx_t* pRecvMsgCtx)
{
    Error_t error = cEcError;
    uint32_t recvCnt = GetRecvDataLength();
    uint32_t curRdPtr = gSmbusRecvBuffer.rdPtr;
    uint8_t vdmHdr[8] = {0x00,0x00,0x00,0x00, 0x9E,0x00,0x1A,0xB4};
    BusXferMsg_t recvMsg;

    /// check write pointer
    Smbus_UpdateWrPtr();

    if (recvCnt > SMBUS_NO_PACKET)
    {
        // Debug_Log(cLogNvmeMI, cLogDebug, ("Recv VDM packet: %d, %d\n", recvCnt, gMiMsgLen));
        MEM_COPY((void *) gVdmIbMsg, (void *) vdmHdr, NVME_MI_PCIE_VDM_HEADER_SIZE);
        gVdmIbMsg[0x20] = gMiMsgLen;
        #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
        D_PRINTF("gVdmIbMsg data: \n");
        for (uint32_t i=0;i<128;i++)
        {
            D_PRINTF("0X%02x ", gVdmIbMsg[i]);
            if (i%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n");
        #endif

        recvMsg.recvBuf.pBuf0 = (void *)gVdmIbMsg;
        recvMsg.recvBuf.buf0Size = 4288;
        recvMsg.recvBuf.buf1Size = 0x0;

        // error = SetTransmitInfo(gVdmIbMsg, 128);
        error = PcieVdmRecvIbMsg(0, recvMsg);
        if (cEcNoError != error)
        {
            // Debug_Log(cLogNvmeMI, cLogError, ("SetTransmitInfo failed: %x !\n", error));
            MEM_CLR(gVdmIbMsg, 4224);
            return error;
        }
        MEM_CLR(gVdmIbMsg, 4224);

        /// Update read pointer
        gSmbusRecvBuffer.rdPtr = gSmbusRecvBuffer.wrPtr;
    }

    return cEcError;
}

#else
Error_t Smbus_ReadPacket(SmbusMsgCtx_t* pRecvMsgCtx)
{
    Error_t  error              = cEcError;
    uint8_t  byteCnt            = 0x0;
    uint32_t recvCnt            = 0x0;
    uint8_t  pktSize            = 0x0;
    uint32_t wrapAroundSize     = 0x0;
    uint8_t  pecCode            = 0x0;
    uint8_t  hdrSize            = 0x0;
    uint32_t curRdPtr           = 0x0;
    uint8_t  dstSlaveAddr       = 0x0;
    uint8_t  srcSlaveAddr       = 0x0;
    uint8_t  errTraceLogBuf[12] = {NULL};

    /// check write pointer
    Smbus_UpdateWrPtr();

    /// Calculate message length from the message header
    hdrSize = sizeof(SmbusHead_t);
    recvCnt = GetRecvDataLength();

    if (recvCnt > SMBUS_NO_PACKET)
    {
        if (recvCnt > hdrSize)
        {
            curRdPtr = gSmbusRecvBuffer.rdPtr;
            /// Get Byte Count
            byteCnt  = GetPloadSize();

            /// Calculate the length of a completed SMBus packet.
            pktSize = SMBUS_DST_SLAVE_ADDR_PAYLOAD + (hdrSize - SMBUS_SRC_SLAVE_ADDR_PAYLOAD) + byteCnt + SMBUS_PEC_PAYLOAD;
            ///< not including dstSlaveAddr(only for addressing)

            Debug_Log(cLogNvmeMI, cLogInfo, ("[SMB] %d, %d, recvCnt = %d, byteCnt = %d, pktSize = %d\n",
            gSmbusRecvBuffer.rdPtr, gSmbusRecvBuffer.wrPtr, recvCnt, byteCnt, pktSize));

            if (recvCnt >= (pktSize - SMBUS_DST_SLAVE_ADDR_PAYLOAD))
            {
                /// Set dstSlaveAddr
                dstSlaveAddr = HalI2c_GetSlaveAddr(cI2cPort1);
                gCrcChkBuf[SMBUS_DST_SLAVE_ADDR_INDEX] = dstSlaveAddr << 0x1;

                if ((curRdPtr + (pktSize - SMBUS_DST_SLAVE_ADDR_INDEX)) <= gSmbusRecvBuffer.maxSize)
                {
                    MEM_COPY((void *)(gCrcChkBuf + SMBUS_DST_SLAVE_ADDR_PAYLOAD), (void *)&(gSmbusRecvBuffer.pBuf[curRdPtr]), pktSize - SMBUS_DST_SLAVE_ADDR_INDEX);
                }
                else
                {
                    /// Get default message
                    MEM_COPY((void *)(gCrcChkBuf + SMBUS_DST_SLAVE_ADDR_PAYLOAD), (void *)&(gSmbusRecvBuffer.pBuf[curRdPtr]), gSmbusRecvBuffer.maxSize - curRdPtr);

                    /// Get wraparound message
                    wrapAroundSize = (pktSize - SMBUS_DST_SLAVE_ADDR_INDEX) - (gSmbusRecvBuffer.maxSize- curRdPtr);
                    MEM_COPY((void *)(gCrcChkBuf + SMBUS_DST_SLAVE_ADDR_PAYLOAD + (gSmbusRecvBuffer.maxSize - curRdPtr)), (void *)gSmbusRecvBuffer.pBuf, wrapAroundSize);
                }

                #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
                D_PRINTF("gCrcChkBuf data:\n");
                for (uint32_t i=0;i<pktSize;i++)
                {
                    D_PRINTF("0X%02x ", gCrcChkBuf[i]);
                    if (i%8 == 7)
                    {
                        D_PRINTF("\n");
                    }
                }
                D_PRINTF("\n");
                #endif

                #if (_CLUSTER_ == _EX_CLUSTER_)
                // Record TraceLog
                TRACELOG_RECORD_INFO(cTrOobSmbusRxPacket, gCrcChkBuf, 8);
                #endif

                /// SMBus CRC check
                pecCode = CalculateCrc((unsigned char *)gCrcChkBuf, pktSize - SMBUS_PEC_PAYLOAD);

                if (pecCode != gCrcChkBuf[pktSize - SMBUS_PEC_PAYLOAD])
                {
                    Debug_Log(cLogNvmeMI, cLogError, ("SMBus: CRC CHK Failed, pecCode = 0x%4x, calcCrc = 0X%4x\n", gCrcChkBuf[pktSize - SMBUS_PEC_PAYLOAD], pecCode));
                    error = cEcInvalidCommand;
                    #if (_CLUSTER_ == _EX_CLUSTER_)
                    // Record Error TraceLog
                    errTraceLogBuf[0] = TRUE;
                    MEM_COPY((void *)&(errTraceLogBuf[4]), (void *)&(gCrcChkBuf[pktSize - SMBUS_PEC_PAYLOAD]), SMBUS_PEC_PAYLOAD);
                    errTraceLogBuf[8] = pktSize;
                    TRACELOG_RECORD_ERROR(cTrMiCrcError, &errTraceLogBuf, 12);
                    #endif
                }
                else
                {
                    /// Get srcSlaveAddr
                    srcSlaveAddr = gCrcChkBuf[SMBUS_SRC_SLAVE_ADDR_INDEX] >> 0x1;
                    Debug_Log(cLogNvmeMI, cLogDebug, ("SMBus: CRC CHK Success !, Src addr: 0x%x\n", srcSlaveAddr));

                    #if (_CLUSTER_ == _EX_CLUSTER_)
                    // Record TraceLog
                    TRACELOG_RECORD_INFO(cTrOobSmbusRxPacket, gCrcChkBuf, 8);
                    #endif

                    /// Set SMBus message context
                    UpdateRecvMsgPloadContext(pRecvMsgCtx, curRdPtr, byteCnt, dstSlaveAddr, srcSlaveAddr);

                    error = cEcNoError;
                }

                #if (_CLUSTER_ == _EX_CLUSTER_)
                MEM_CLR(gCrcChkBuf, SMBUS_BUF_MAX_SIZE);
                #else
                MEM_CLR(gCrcChkBuf, SMBUS_BUF_LOADER_MAX_SIZE);
                #endif
            }
        }
        /// Update read pointer
        gSmbusRecvBuffer.rdPtr = gSmbusRecvBuffer.wrPtr;
    }

    return  error;
}
#endif

//-----------------------------------------------------------------------------
/**
    @brief Send message.

    @param[in]  pSendMsgCtx    send message context

    @return     Error_t        cEcInvalidParameter: Input parameter is valid
                               cEcTimeOut         : Write time out
                               cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
#if Z170_VDM_MCTP_TEST && (_CLUSTER_ == _EX_CLUSTER_)
DRAM_CODE Error_t Smbus_SendPacket(SmbusMsgCtx_t* pSendMsgCtx)
{
    Error_t error = cEcNoError;
    uint8_t pecCode = 0;
    uint32_t sendMsgSize = 0;

    if (NULL == pSendMsgCtx->msg.sendBuf.pBuf0 || NULL ==  pSendMsgCtx->msg.sendBuf.pBuf1)
    {
        return cEcInvalidParameter;
    }

    /// Set dstSlaveAddr
    gSmbusSendBuf[gSendBufOffset + SMBUS_DST_SLAVE_ADDR_INDEX] = 0x02 << 0x1;

    /// Init SMBus messsage header
    InitSmbusSendMsgHdr((SmbusHead_t *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD), pSendMsgCtx);
    gSmbusSendBuf[gSendBufOffset + 3] = SMBUS_MI_ADDRESS << 0x1 | SMBUS_MSG_MCTP_BIT_DEF_VALUE;

    /// Init SMBus message payload
    MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t)), pSendMsgCtx->msg.sendBuf.pBuf0, pSendMsgCtx->msg.sendBuf.buf0Size);
    MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size), pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size);
    gSmbusSendBuf[gSendBufOffset + SMBUS_PAYLOAD_SIZE_INDEX] = pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size + SMBUS_SRC_SLAVE_ADDR_PAYLOAD; ///< Add srcSlaveAddr as pay load

    /// Calc PEC code
    pecCode = CalculateCrc((unsigned char *)gSmbusSendBuf + gSendBufOffset, SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size);
    gSmbusSendBuf[gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size] = pecCode;
    sendMsgSize = sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size + SMBUS_PEC_PAYLOAD;  ///< Add PEC Code

    // Debug_Log(cLogNvmeMI, cLogInfo, ("sendMsgSize = %d, ploadSize= %d, pecCode 0x%02x\n",
    // sendMsgSize,
    // pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size,
    // pecCode));

    // #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
    // D_PRINTF("SMB sendData0:\n");
    // for (uint32_t index=0; index<sendMsgSize+1; index++)
    // {
    //     D_PRINTF("0x%02x ", gSmbusSendBuf[gSendBufOffset + index]);
    //     if (index%8 == 7)
    //     {
    //         D_PRINTF("\n");
    //     }
    // }
    // D_PRINTF("\n\n");
    // #endif
    SmbusI2c_SetI2cTxBuf(gSmbusSendBuf + gSendBufOffset, sendMsgSize+SMBUS_DST_SLAVE_ADDR_PAYLOAD, 0x02);
    if ((gSendBufOffset + sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD) < SMBUS_SENDBUF_MAX_SIZE)
        gSendBufOffset += (sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD);
    else
        gSendBufOffset = gSendBufOffset + sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD - SMBUS_SENDBUF_MAX_SIZE;

    return error;
}

#else
DRAM_CODE Error_t Smbus_SendPacket(SmbusMsgCtx_t* pSendMsgCtx)
{
    Error_t error = cEcNoError;
    uint8_t pecCode = 0;
    uint32_t sendMsgSize = 0;

    if (NULL == pSendMsgCtx->msg.sendBuf.pBuf0 || NULL ==  pSendMsgCtx->msg.sendBuf.pBuf1)
    {
        return cEcInvalidParameter;
    }

    sendMsgSize = sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size + SMBUS_DST_SLAVE_ADDR_PAYLOAD;

    if ((gSendBufOffset + sendMsgSize) >= SMBUS_SENDBUF_MAX_SIZE)
        gSendBufOffset = gSendBufOffset + sendMsgSize - SMBUS_SENDBUF_MAX_SIZE;

    Debug_Log(cLogNvmeMI, cLogInfo, ("[MI] Smbus_SendPacket 3, %d, 0x%X, %d, 0x%X, %d, sz|%d\n",
        gSendBufOffset,
        pSendMsgCtx->msg.sendBuf.pBuf0, pSendMsgCtx->msg.sendBuf.buf0Size,
        pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size,
        sendMsgSize));

    /// Set dstSlaveAddr
    gSmbusSendBuf[gSendBufOffset + SMBUS_DST_SLAVE_ADDR_INDEX] = pSendMsgCtx->xferInfo.srcSlAddr << 0x1;

    /// Init SMBus messsage header
    InitSmbusSendMsgHdr((SmbusHead_t *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD), pSendMsgCtx);

    /// Init SMBus message payload
    #if 1
    {
        extern void MI_MEM_COPY(void* dscAddr, void* srcAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);
        extern void MI_MEM_CLR(void* dscAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);
        MI_MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t)), pSendMsgCtx->msg.sendBuf.pBuf0, pSendMsgCtx->msg.sendBuf.buf0Size, gSmbusSendBuf, SMBUS_SENDBUF_MAX_SIZE, __FILE__, __LINE__);
        MI_MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size), pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size, gSmbusSendBuf, SMBUS_SENDBUF_MAX_SIZE, __FILE__, __LINE__);
    }
    #else
        MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t)), pSendMsgCtx->msg.sendBuf.pBuf0, pSendMsgCtx->msg.sendBuf.buf0Size);
        MEM_COPY((void *)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size), pSendMsgCtx->msg.sendBuf.pBuf1, pSendMsgCtx->msg.sendBuf.buf1Size);
    #endif

    gSmbusSendBuf[gSendBufOffset + SMBUS_PAYLOAD_SIZE_INDEX] = pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size + SMBUS_SRC_SLAVE_ADDR_PAYLOAD; ///< Add srcSlaveAddr as pay load

    /// Calc PEC code
    pecCode = CalculateCrc((unsigned char *)gSmbusSendBuf + gSendBufOffset, SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size);
    gSmbusSendBuf[gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD + sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size] = pecCode;
    //sendMsgSize = sizeof(SmbusHead_t) + pSendMsgCtx->msg.sendBuf.buf0Size + pSendMsgCtx->msg.sendBuf.buf1Size + SMBUS_PEC_PAYLOAD;  ///< Add PEC Code

    Debug_Log(cLogNvmeMI, cLogInfo, ("Dest Addr|0x%02x, sendMsgSize|%d, pecCode|0x%02X\n",
        pSendMsgCtx->xferInfo.srcSlAddr,
        sendMsgSize,
        pecCode));

    #if SMBUS_MCTP_TEST
        #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
        D_PRINTF("SMB sendData0:\n");
        for (uint32_t index=0; index<sendMsgSize+1; index++)
        {
            D_PRINTF("0x%02x ", gSmbusSendBuf[gSendBufOffset + index]);
            if (index%8 == 7)
            {
                D_PRINTF("\n");
            }
        }
        D_PRINTF("\n\n");
        #endif
        SmbusI2c_SetI2cTxBuf(gSmbusSendBuf + gSendBufOffset, sendMsgSize+SMBUS_DST_SLAVE_ADDR_PAYLOAD, pSendMsgCtx->xferInfo.srcSlAddr);
        if ((gSendBufOffset + sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD) < SMBUS_SENDBUF_MAX_SIZE)
            gSendBufOffset += (sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD);
        else
            gSendBufOffset = gSendBufOffset + sendMsgSize + SMBUS_DST_SLAVE_ADDR_PAYLOAD - SMBUS_SENDBUF_MAX_SIZE;

    #else

        #if 1
        {
            extern void MI_MEM_COPY(void* dscAddr, void* srcAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);
            extern void MI_MEM_CLR(void* dscAddr, uint32_t len, void* dscInitAddr, uint32_t dscInitMaxLen, char* funcName, uint32_t lineNum);

            MI_MEM_COPY(gSmbusSendBuf + gSendBufOffset, (uint8_t*)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD), sendMsgSize, gSmbusSendBuf, SMBUS_SENDBUF_MAX_SIZE, __FILE__, __LINE__);
        }
        #else
            MEM_COPY(gSmbusSendBuf + gSendBufOffset, (uint8_t*)(gSmbusSendBuf + gSendBufOffset + SMBUS_DST_SLAVE_ADDR_PAYLOAD), sendMsgSize);
        #endif

        #if NVME_MI_PRINT_RECVHANDLER_RAWDATA
        // D_PRINTF("SMB sendData1:\n");
        // for (uint32_t index=0; index<sendMsgSize; index++)
        // {
        //     D_PRINTF("0x%02x ", gSmbusSendBuf[gSendBufOffset + index]);
        //     if (index%8 == 7)
        //     {
        //         D_PRINTF("\n");
        //     }
        // }
        // D_PRINTF("\n\n");
        #endif

        SmbusI2c_SetI2cTxBuf(gSmbusSendBuf + gSendBufOffset, sendMsgSize, pSendMsgCtx->xferInfo.srcSlAddr);

        #if (_CLUSTER_ == _EX_CLUSTER_)
        TRACELOG_RECORD_INFO(cTrOobSmbusTxPacket, gSmbusSendBuf, 8);
        #endif

        gSendBufOffset = gSendBufOffset + sendMsgSize;

    #endif

    return error;
}
#endif

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Get smbus received data length.

    @param[in]

    @return    uint32_t   return smbus read pointer
**/
//-----------------------------------------------------------------------------
DRAM_CODE static uint32_t GetRecvDataLength(void)
{
    return (gSmbusRecvBuffer.wrPtr + gSmbusRecvBuffer.maxSize - gSmbusRecvBuffer.rdPtr) % gSmbusRecvBuffer.maxSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Notify Host to do SMBus ARP.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void NotifyHostDoArp(void)
{
    uint32_t hostAddr = 0x0;
    uint32_t totalCnt = 0x0;
    uint8_t notifyArpCmd[] = {0xC2, 0x00, 0x00, 0x00};

    /// Set SMBus work mode as master
    HalI2c_SetWorkMode(cI2cPort1, cI2cMaster, cI2cPortSpeed400k);

    /// Init send message, send message
    hostAddr = 0x10;
    totalCnt = 0x04;
    HalI2c_MasterWrite(cI2cPort1, hostAddr, notifyArpCmd, totalCnt, I2C_TIMEOUT_US);

    /// Set SMBus work mode as slave
    HalI2c_SetWorkMode(cI2cPort1, cI2cSlave, 0);

    /// Enable psa to support ARP command
    HalI2c_SmbusPsaEnable(TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief Config ARP.

    @param[in]  i2cPort   I2C port select

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void InitSmbusArp(I2cPort_t i2cPort)
{
    /// Enable SMBus ARP
    HalI2c_SmbusArpEnable(cI2cPort1, TRUE);

    /// Init ARP flag
    //HalI2c_SmbusPsaEnable(TRUE);

    /// Trigger host to send ARP ops
    //NotifyHostDoArp();
}

//-----------------------------------------------------------------------------
/**
    @brief Update smbus send message header.

    @param[in]  pHdr         message header
    @param[in]  pSendMsgCtx  send message

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void InitSmbusSendMsgHdr(SmbusHead_t* pHdr, SmbusMsgCtx_t* pSendMsgCtx)
{
    pHdr->cmdCode      = 0x0F;
    pHdr->payloadCnt   = 0x0;
    pHdr->srcSlaveAddr = (pSendMsgCtx->xferInfo.dstSlAddr << 0x1) | SMBUS_MSG_MCTP_BIT_DEF_VALUE;  ///< BIT[0]:Support MCTP Protocol
}

//-----------------------------------------------------------------------------
/**
    @brief Get packet payload size.

    @param[in]

    @return    uint32_t         packet payload size
**/
//-----------------------------------------------------------------------------
DRAM_CODE static uint8_t GetPloadSize(void)
{
    if (gSmbusRecvBuffer.rdPtr + SMBUS_PAYLOAD_SIZE_OFFSET < gSmbusRecvBuffer.maxSize)
    {
        return *(uint8_t *)&(gSmbusRecvBuffer.pBuf[gSmbusRecvBuffer.rdPtr + SMBUS_PAYLOAD_SIZE_OFFSET]);
    }
    else
    {
        return *(uint8_t *)&(gSmbusRecvBuffer.pBuf[gSmbusRecvBuffer.rdPtr + SMBUS_PAYLOAD_SIZE_OFFSET - gSmbusRecvBuffer.maxSize]);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Init message payload context.

    @param[in]  pRecvMsgCtx      receive message payload info
    @param[in]  curRdPtr         current read pointer
    @param[in]  plSize           current payload size
    @param[in]  dstSlaveAddr     target slave address
    @param[in]  srcSlaveAddr     host slave address

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void UpdateRecvMsgPloadContext(SmbusMsgCtx_t* pRecvMsgCtx, uint32_t curRdPtr, uint32_t plSize, uint8_t dstSlaveAddr, uint8_t srcSlaveAddr)
{
    if ((curRdPtr + sizeof(SmbusHead_t) + plSize - SMBUS_SRC_SLAVE_ADDR_PAYLOAD) < gSmbusRecvBuffer.maxSize)
    {
        pRecvMsgCtx->msg.recvBuf.pBuf0     = gSmbusRecvBuffer.pBuf + curRdPtr + sizeof(SmbusHead_t);
        pRecvMsgCtx->msg.recvBuf.buf0Size  = plSize - SMBUS_SRC_SLAVE_ADDR_PAYLOAD;
        pRecvMsgCtx->msg.recvBuf.buf1Size  = 0;
    }
    else
    {
        if (curRdPtr + sizeof(SmbusHead_t) < gSmbusRecvBuffer.maxSize)
        {
            pRecvMsgCtx->msg.recvBuf.pBuf0    = gSmbusRecvBuffer.pBuf + curRdPtr + sizeof(SmbusHead_t);
            pRecvMsgCtx->msg.recvBuf.buf0Size = gSmbusRecvBuffer.maxSize - curRdPtr - sizeof(SmbusHead_t);

            pRecvMsgCtx->msg.recvBuf.pBuf1    = gSmbusRecvBuffer.pBuf;
            pRecvMsgCtx->msg.recvBuf.buf1Size = (plSize - SMBUS_SRC_SLAVE_ADDR_PAYLOAD) - pRecvMsgCtx->msg.recvBuf.buf0Size;
        }
        else
        {
            pRecvMsgCtx->msg.recvBuf.pBuf0     = gSmbusRecvBuffer.pBuf + (curRdPtr + sizeof(SmbusHead_t) - gSmbusRecvBuffer.maxSize);
            pRecvMsgCtx->msg.recvBuf.buf0Size  = plSize - SMBUS_SRC_SLAVE_ADDR_PAYLOAD;
            pRecvMsgCtx->msg.recvBuf.buf1Size  = 0;
        }
    }

    /// Update xfer information
    MEM_CLR((void *)&pRecvMsgCtx->xferInfo, sizeof(SmbusXferInfo_t));
    pRecvMsgCtx->xferInfo.dstSlAddr = dstSlaveAddr;
    pRecvMsgCtx->xferInfo.srcSlAddr = srcSlaveAddr;
    pRecvMsgCtx->xferInfo.xferType  = cSmbus;
    // Debug_Log(cLogNvmeMI, cLogDebug, ("SMBus recevie buffer-0 = %d, size = %d!\n", pRecvMsgCtx->msg.recvBuf.pBuf0 - gSmbusRecvBuffer.pBuf, pRecvMsgCtx->msg.recvBuf.buf0Size));
}

void SmbusReset_RegisterIsr(void)
{
    Debug_Log(cLogNvmeMI, cLogInfo, ("Enable and set mode of Smbus interrupt handler\n"));
    HalPmu_SmBusEnableResetInterrupt(cSmBusFallingEdge, true);
}
//DEFINE_INIT_ENTRY(Smbus_OneTimeInit, ORDER_MCTP_SMBUS)
