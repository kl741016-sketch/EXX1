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
* @file Xmodem.c
*
* The UART Xmodem source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalCpu.h"
#include "HalUart.h"
#include "CharIo.h"
#include "Debug.h"
#include "MemIo.h"
#include "Xmodem.h"
#include "HalTimer.h"
#include "Uart.h"

#include "Mathematics.h"
#include "MemoryMapShared.h"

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
#define XMODEM_SOH                   1    ///< Start Of Header
#define XMODEM_STX                   2    ///< Start Of Header (XModem 1k)
#define XMODEM_EOT                   4    ///< End Of Transmission
#define XMODEM_ACK                   6    ///< Acknowledge (positive)
#define XMODEM_DLE                  16    ///< Data Link Escape
#define XMODEM_XON                  17    ///< transmit ON
#define XMODEM_XOFF                 19    ///< transmit OFF
#define XMODEM_NAK                  21    ///< Negative Acknowledge 0x15
#define XMODEM_SYN                  22    ///< Synchronous idle
#define XMODEM_CAN                  24    ///< Cancel
#define XMODEM_CRC                  67    ///< XMODEM CRC

#define XMODEM_SEND_1KENABLE        (ENABLE)
#define XMODEM_BLOCK_128B           128   ///< XModem block size (128 Bytes)
#define XMODEM_1KBLOCK_SIZE         1024  ///< XModem1k block size (1024 Bytes)
#if XMODEM_SEND_1KENABLE == FEATURE_SUPPORTED
    #define XMODEM_BLOCK_SIZE           (XMODEM_1KBLOCK_SIZE)
#else
    #define XMODEM_BLOCK_SIZE           (XMODEM_BLOCK_128B)
#endif
#define XMODEM_128B_PACKET_HEADER   3     ///< SOH ,SEQ, SEQ cmpl, 128 data byte, CSUM
#define XMODEM_128B_PACKET_CKSUM    1     ///< SOH ,SEQ, SEQ cmpl, 128 data byte, CSUM
#define XMODEM_128B_PACKET_SIZE     132   ///< SOH ,SEQ, SEQ cmpl, 128 data byte,

#define XMODEM_SOH_TIMEOUT_MSEC     2000  ///< SOH waiting timeout
#define XMODEM_DATA_TIMEOUT_MSEC    5000  ///< DATA watiting timeout
#define XMODEM_ACK_TIMEOUT_MSEC     10000 ///< DATA watiting timeout

#define XMODEM_CRC_TIMEOUT_MSEC     1000  ///< CRC waiting timeout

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
static bool GetData(uint8_t* pInChar, uint32_t timeOutMsec);
static uint8_t SendAndReceiveControlChar(uint8_t controlChar, uint32_t timeOutMsec);
static uint8_t ReceiveOneBlock(uint8_t* pBuffer, uint32_t* pExpectedSeqNum, uint32_t blockSize);
static Error_t SendOneBlock (uint8_t sequence, uint32_t ptr, uint32_t endPtr);
Error_t XmodemSendExit(Error_t rc);
Error_t SendOneBlock (uint8_t sequence, uint32_t ptr, uint32_t endPtr);

static uint8_t CrcReceiveOneBlock(uint8_t** pBuffer, uint32_t size, uint32_t* pOffset, uint32_t blockSize);
Error_t CrcSendOneBlock (uint8_t sequence, uint32_t ptr, uint32_t endPtr);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static uint8_t xModemBuffer[XMODEM_BLOCK_SIZE];
static uint8_t xModemCurrentIdx = 1;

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
/**
XMODEM protocol quickie:
Receiving sequence:   Receiver drives.

Initialization:
    TRAN                RECV
    [wait for NAK] <-   [Send NAK]
    [transmit    ] ->
    Note:
        TRAN ignores anything other than CAN/NAK.
        if CAN -> end of protocol, perhaps demanding two in a row.
        if NAK seen by TRAN, it should send data withing 10 secs,
        otherwise, RECV can send NAK 10 more times.  After that,
        RECV quits.

Data Phase:
    Data packet is in this format [] -> a byte:
    [SOH] [SEQ] [1's complement of SEQ] [fixed 128 data bytes] [CSUM]

    SOH:  Start of header, 0x01
    SEQ:  sequence number, starts at 1, wraps to 0

    DATA: fill it up.
    CSUM: byte checksum of DATA.

    TRAN                RECV
    [SEND a packet] ->
                        [VERIFICATION, see below]
                    <-  [ACK or NACK]
    [NACK: resend]
    [ACK: send next or EOT]

Completion:
    TRAN        RECV
    [EOT]   ->
            <-  [ACK]

Verification/Exceptions:
a)Cancellation:
    1) TRAN, while expecting ACK/NACK but sees CAN, leaves protocol
    2) RECV, while expecing SOH but sees CAN, leaves protocol
    Some implementations require two CANs.

b) [SEQ] and [^SEQ] should jive.

c) DUPLICATE [SEQ]: still ACK, discard the duplicate packet

d) [SEQ] incoherent: [SEQ] and [^SEQ] checks but out of sequence, send 2 CANs.

e) RECV timeout -- every 10 seconds, NACK.

f) RECV looks for SOH in data phase.  Once found, it checks [SEQ] and [^SEQ],
   if the two do not match, back to look for SOH.
   else check [CSUM].
**/
//-----------------------------------------------------------------------------
/**
    @brief  Data receive by using X-Modem 128 Bytes protocol.

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 128)
    @param[out] rxSize      size of received data in byte count

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t Xmodem_Receive(uint8_t* pBuffer, uint32_t size, uint32_t* pReceivedSize)
{
    bool transferFinished = false;
    uint8_t controlChar = XMODEM_NAK;
    Error_t error = cEcNoError;

    *pReceivedSize = 0;
    xModemCurrentIdx = 1;

    /// In critical section in case status change between before restore it
    BEGIN_CS
    while (!transferFinished)
    {
        switch (controlChar)
        {
            case XMODEM_ACK:
            case XMODEM_NAK:
                controlChar = SendAndReceiveControlChar(controlChar, XMODEM_SOH_TIMEOUT_MSEC);
                break;

            case XMODEM_SOH:
                controlChar = ReceiveOneBlock(pBuffer, pReceivedSize, 128);
                break;

            case XMODEM_STX:
                controlChar = ReceiveOneBlock(pBuffer, pReceivedSize, 1024);
                break;

            case XMODEM_CAN:
                PutChar(XMODEM_CAN);
                PutChar(XMODEM_CAN);
                PutChar(XMODEM_CAN);
                error = cEcError;
                transferFinished = true;
                break;

            case XMODEM_EOT:
                PutChar(XMODEM_ACK);
                transferFinished = true;
                break;

            default:
                break;
        }
    }
    END_CS

    /// If we don't wait after receiving a file, we might miss Debug_Logs
    HalCpu_DelayMsec(10);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send data by using X-Modem 128 Bytes protocol.
            see:  http://wiki.synchro.net/ref:xmodem

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 128)

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t Xmodem_Send(uint8_t* pBuffer, uint32_t size)
{
    uint8_t sequence = 1;   // starting at 1
    uint16_t retry = 300, xmitRetry = 10;
    uint8_t controlChar = XMODEM_ACK;
    uint32_t ptr = (uint32_t) pBuffer;
    uint32_t endPtr = ptr + size;
    Error_t rc;

    while (TRUE)
    {
        // try every 100 ms with 300 retries
        HalTimer_DelayMsec(100);
        controlChar = SendAndReceiveControlChar(XMODEM_ACK, XMODEM_SOH_TIMEOUT_MSEC);
        if (controlChar == XMODEM_NAK)
        {
            break;
        }
        if (controlChar == XMODEM_CAN)
        {
            return XmodemSendExit (cEcXmodemTransferAborted);
        }

        // timeout or not NAK
        retry--;
        if (retry == 0)
        {
            return XmodemSendExit (cEcXmodemTransferFail);
        }
    }

    // data phase
    while (TRUE)
    {
        // Prepare then send a 132-byte packet
        rc = SendOneBlock (sequence, ptr, endPtr);
        if (rc == cEcNoError)
        {
            sequence++;
            ptr += XMODEM_BLOCK_128B;
            // handling EOT
            if (ptr >= endPtr)
            {
                retry = 10;
                while (TRUE)
                {
                    uint8_t txCC;

                    while (TRUE)
                    {
                        if (HalUart_IsTxReady())
                            break;
                    }
                    PutChar(XMODEM_EOT);

                    while (TRUE)
                    {
                        if (HalUart_IsRxReady())
                            break;
                    }
                    GetData(&txCC, XMODEM_ACK_TIMEOUT_MSEC);
                    //Debug_Log(cLogCommon, cLogInfo, ("finalACK %d\n", txCC));
                    if (txCC == XMODEM_ACK)
                    {
                        return rc;  // Completed
                    }
                    else
                    {
                        retry --;
                        if (retry == 0)
                        {
                            return XmodemSendExit (cEcXmodemTransferFail);
                        }
                    }
                }
            }

            xmitRetry = 10; // Restore retry count for every good packet sent
            continue;
        }

        xmitRetry --;
        if (xmitRetry == 0)
        {
            return XmodemSendExit (cEcXmodemTransferFail);
        }
        // retry the same packet.
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Get a byte data with timeout.

    @param[out] pData           data
    @param[in]  timeOutMsec     timeout in milli-seconds unit

    @return     bool            TRUE if received data, FALSE if timed out
**/
//-----------------------------------------------------------------------------
static bool GetData(uint8_t* pInChar, uint32_t timeOutMsec)
{
    TimerTick_t tick;

    /// Take a snapshot of the timer.
    tick = HalTimer_ReadGlobalTimerTick();

    do
    {
        if (Uart_InKey((char*)pInChar)) return TRUE;

    } while (HalTimer_GetElapsedTimeMsec(tick) < timeOutMsec);

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send and receive control character.\n

    @param[in]  controlChar     control character to send

    @return     uint8_t         if SOH, EOT and CAN were received, pass it on.\
                                If not, return control char sent (argument 0).
**/
//-----------------------------------------------------------------------------
static uint8_t SendAndReceiveControlChar(uint8_t controlChar, uint32_t timeOutMsec)
{
    uint8_t rxControlChar = controlChar;

    PutChar((char)controlChar);
    GetData(&rxControlChar, timeOutMsec);

    switch (rxControlChar)
    {
        case XMODEM_SOH:
        case XMODEM_STX:
        case XMODEM_EOT:
        case XMODEM_CAN:
        case XMODEM_NAK:
        case XMODEM_CRC:
            return rxControlChar;
        default:
            break;
    }

    return controlChar;
}

//-----------------------------------------------------------------------------
/**
    @brief  Receive one data packet(128 bytes). Don't check block number.

    @param[out]  pBuffer    buffer pointer to store data
    @param[out]  pOffset    buffer offset to store data

    @return     uint8_t     return next control character to send
**/
//-----------------------------------------------------------------------------
static uint8_t ReceiveOneBlock(uint8_t* pBuffer, uint32_t* pOffset, uint32_t blockSize)
{
    uint32_t idx;
    uint8_t  data;
    uint8_t  checkSum = 0;
    uint8_t  blockNumber0;    // sequence number [SEQ]
    uint8_t  blockNumber1;   // [^SEQ]
    uint8_t  sendersCheckSum;
    uint32_t expectedBlockNumber;

    expectedBlockNumber = ((*pOffset) / blockSize) + 1;
    pBuffer = pBuffer + (*pOffset);

    if (!GetData(&blockNumber0, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
    if (!GetData(&blockNumber1, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;

    for (idx = 0; idx < blockSize ; idx++)
    {
        if (!GetData(&data, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
        checkSum += data;
        *pBuffer++ = data;
    }

    if (!GetData(&sendersCheckSum, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;

    if ((sendersCheckSum != checkSum) || ((blockNumber0 + blockNumber1) != 0xFF)) // || (expectedBlockNumber != blockNumber0))
    {
        Debug_Log(cLogCommon, cLogInfo, (" %X %X %X %X %X %X\n", sendersCheckSum, checkSum, expectedBlockNumber, blockNumber0, blockNumber1, blockSize));
        return XMODEM_NAK;
    }

    if(xModemCurrentIdx  != blockNumber0)
    {
        return(XMODEM_ACK);
    }

    xModemCurrentIdx++;


    *pOffset += blockSize;

    return XMODEM_ACK;
}

//-----------------------------------------------------------------------------
/**
    @brief Send Cancel

    @param[in]  rc      Error code

    @return     Error_t Error code
**/
//-----------------------------------------------------------------------------
Error_t XmodemSendExit (Error_t rc)
{
    PutChar(XMODEM_CAN);
    PutChar(XMODEM_CAN);

    return rc;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send one data packet.

    @param[in]  sequence    sequence number
    @param[in]  ptr         buffer pointer to store data
    @param[in]  endPtr      buffer end pointer to store data

    @return     Error_t    return the error code
**/
//-----------------------------------------------------------------------------
Error_t SendOneBlock (uint8_t sequence, uint32_t ptr, uint32_t endPtr)
{
    Error_t rc = cEcNoError;
    uint8_t checksum = 0;
    uint8_t controlChar;

    xModemBuffer[0] = XMODEM_SOH;
    xModemBuffer[1] = sequence;
    xModemBuffer[2] = 0xFF - sequence;

    MEM_COPY((void*)&(xModemBuffer[3]), (void *)ptr, XMODEM_BLOCK_128B);

    // for now, just sending incremental pattern
    // send and compute checksum loop
    {
        uint16_t i;

        for (i = 0; i < XMODEM_128B_PACKET_SIZE-1; i++)
        {
            if ((i >= 3) && (i <= 130))// data packet
            {
// if inc pattern                xModemBuffer[i] = i - 3 + sequence;
                checksum += xModemBuffer[i];
            }
            PutChar((char)xModemBuffer[i]);
        }
        PutChar((char)checksum);
    }

    // do this get, the character seems to be lost
    while (TRUE)
    {
        if (HalUart_IsRxReady())
            break;
    }
    GetData(&controlChar, XMODEM_ACK_TIMEOUT_MSEC);

    // if you do this, seeing 06 and 15 from host    controlChar = SendAndRecevieControlChar(0);
    if (controlChar != XMODEM_ACK)
    {
        Debug_Log(cLogCommon, cLogInfo, ("\nTBAD %d\n", controlChar));
        rc = cEcXmodemTransferFail;
    }

    return rc;
}

//-----------------------------------------------------------------------------
/**
    @brief  Data receive by using X-Modem 1024 Bytes protocol.

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 1024)
    @param[out] rxSize      size of received data in byte count

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t XmodemCRC_Receive(uint8_t** pBuffer, uint32_t size, uint32_t* pReceivedSize)
{
    bool transferFinished = false;
    uint8_t controlChar = XMODEM_CRC;
    Error_t error = cEcNoError;

    *pReceivedSize = 0;

    /// In critical section in case status change between before restore it
    BEGIN_CS
    while (!transferFinished)
    {
        switch (controlChar)
        {
            case XMODEM_ACK:
            case XMODEM_NAK:
            case XMODEM_CRC:
                controlChar = SendAndReceiveControlChar(controlChar, XMODEM_CRC_TIMEOUT_MSEC);
                break;

            case XMODEM_SOH:
                controlChar = CrcReceiveOneBlock(pBuffer, size, pReceivedSize, 128);
                break;

            case XMODEM_STX:
                controlChar = CrcReceiveOneBlock(pBuffer, size, pReceivedSize, 1024);
                break;

            case XMODEM_CAN:
                PutChar(XMODEM_CAN);
                PutChar(XMODEM_CAN);
                PutChar(XMODEM_CAN);
                error = cEcError;
                transferFinished = true;
                break;

            case XMODEM_EOT:
                PutChar(XMODEM_ACK);
                transferFinished = true;
                break;

            default:
                break;
        }
    }
    END_CS

    /// If we don't wait after receiving a file, we might miss Debug_Logs
    // HalCpu_DelayMsec(10);

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send data by using X-Modem 1024 Bytes protocol.
            see:  http://wiki.synchro.net/ref:xmodem

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 1024)

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t XmodemCRC_Send(uint8_t* pBuffer, uint32_t size)
{
    uint8_t sequence = 1;   // starting at 1
    uint16_t retry = 300, xmitRetry = 10;
    uint8_t controlChar = XMODEM_ACK;
    uint32_t ptr = (uint32_t) pBuffer;
    uint32_t endPtr = ptr + size;
    Error_t rc;

    while (TRUE)
    {
        // try every 100 ms with 300 retries
        // HalTimer_DelayMsec(100);
        GetData(&controlChar, XMODEM_CRC_TIMEOUT_MSEC);
        // SendAndReceiveControlChar(XMODEM_ACK, XMODEM_CRC_TIMEOUT_MSEC);
        if (controlChar == XMODEM_CRC)
        {
            break;
        }
        if (controlChar == XMODEM_CAN)
        {
            return XmodemSendExit (cEcXmodemTransferAborted);
        }
        // try every 100 ms with 300 retries
        HalTimer_DelayMsec(100);

        // timeout or not NAK
        retry--;
        if (retry == 0)
        {
            return XmodemSendExit (cEcXmodemTransferFail);
        }
    }

    // data phase
    while (TRUE)
    {
        // Prepare then send a 132-byte packet
        rc = CrcSendOneBlock (sequence, ptr, endPtr);
        if (rc == cEcNoError)
        {
            sequence++;
            ptr += XMODEM_BLOCK_SIZE;
            // handling EOT
            if (ptr >= endPtr)
            {
                retry = 10;
                while (TRUE)
                {
                    uint8_t txCC;

                    while (TRUE)
                    {
                        if (HalUart_IsTxReady())
                            break;
                    }
                    PutChar(XMODEM_EOT);

                    while (TRUE)
                    {
                        if (HalUart_IsRxReady())
                            break;
                    }
                    GetData(&txCC, XMODEM_ACK_TIMEOUT_MSEC);
                    //Debug_Log(cLogCommon, cLogInfo, ("finalACK %d\n", txCC));
                    if (txCC == XMODEM_ACK)
                    {
                        return rc;  // Completed
                    }
                    else
                    {
                        retry --;
                        if (retry == 0)
                        {
                            return XmodemSendExit (cEcXmodemTransferFail);
                        }
                    }
                }
            }

            xmitRetry = 10; // Restore retry count for every good packet sent
            continue;
        }

        xmitRetry --;
        if (xmitRetry == 0)
        {
            return XmodemSendExit (cEcXmodemTransferFail);
        }
        // retry the same packet.
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Receive one data packet(128 bytes). Don't check block number.

    @param[out]  pBuffer    buffer pointer to store data
    @param[out]  pOffset    buffer offset to store data

    @return     uint8_t     return next control character to send
**/
//-----------------------------------------------------------------------------
static uint8_t CrcReceiveOneBlock(uint8_t** pBuffer, uint32_t size, uint32_t* pOffset, uint32_t blockSize)
{
    uint32_t idx;
    uint8_t  data;
    uint8_t  *ptr;
    uint16_t checkCrc = 0;
    uint8_t  blockNumber0;    // sequence number [SEQ]
    uint8_t  blockNumber1;   // [^SEQ]
    uint16_t sendersCheckCrc = 0;
    uint32_t expectedBlockNumber;

    expectedBlockNumber = ((*pOffset) / blockSize) + 1;
    ptr = *pBuffer + (*pOffset);

    if (!GetData(&blockNumber0, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
    if (!GetData(&blockNumber1, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
    if (((*pOffset + blockSize) > size) && (((uint32_t)*pBuffer) != HW_DDR_R8DWFW_ADDR))
    {
        // MEM_COPY((uint8_t*)TMP_DDR_DWFW_ADDR, (uint8_t*)(*pBuffer), *pOffset);
        Mrvl_MemCopy((void*)HW_DDR_R8DWFW_ADDR, (void*)(*pBuffer), *pOffset);
        *pBuffer = (uint8_t*)HW_DDR_R8DWFW_ADDR;
        ptr      = *pBuffer + (*pOffset);
    }

    for (idx = 0; idx < blockSize ; idx++)
    {
        if (!GetData(&data, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
        *ptr++ = data;
        checkCrc = Crc16(data, checkCrc);
    }

    for (idx = 0; idx < 2; idx++)
    {
        if (!GetData(&data, XMODEM_DATA_TIMEOUT_MSEC)) return XMODEM_CAN;
        sendersCheckCrc = (sendersCheckCrc << 8) | data;
    }
    // checkCrc = CalcCrc16(*pBuffer, blockSize);

    if ((sendersCheckCrc != checkCrc) || ((blockNumber0 + blockNumber1) != 0xFF)) // || (expectedBlockNumber != blockNumber0))
    {
        Debug_Log(cLogCommon, cLogInfo, (" %X %X %X %X %X %X\n", sendersCheckCrc, checkCrc, expectedBlockNumber, blockNumber0, blockNumber1, blockSize));
        return XMODEM_NAK;
    }

    *pOffset += blockSize;

    return XMODEM_ACK;
}

//-----------------------------------------------------------------------------
/**
    @brief  Send one data packet.

    @param[in]  sequence    sequence number
    @param[in]  ptr         buffer pointer to store data
    @param[in]  endPtr      buffer end pointer to store data

    @return     Error_t    return the error code
**/
//-----------------------------------------------------------------------------
Error_t CrcSendOneBlock (uint8_t sequence, uint32_t ptr, uint32_t endPtr)
{
    Error_t  rc = cEcNoError;
    uint16_t checkCrc = 0;
    uint8_t  controlChar;
    uint32_t size;

    size = endPtr - ptr;
    if (size < XMODEM_BLOCK_SIZE)
    {
        MEM_SET((void*)&(xModemBuffer[0]), 0x1a, XMODEM_BLOCK_SIZE);
    }
    else size = XMODEM_BLOCK_SIZE;

    MEM_COPY((void*)&(xModemBuffer[0]), (void *)ptr, size);

    checkCrc = CalcCrc16((void*)&(xModemBuffer[0]), XMODEM_BLOCK_SIZE);
    // for now, just sending incremental pattern
    // send and compute checksum loop
    {
        #if XMODEM_SEND_1KENABLE == FEATURE_SUPPORTED
        PutChar((char)(XMODEM_STX));
        #else
        PutChar((char)(XMODEM_SOH));
        #endif
        PutChar((char)(sequence));
        PutChar((char)(0xFF - sequence));
        uint16_t i;
        for (i = 0; i < XMODEM_BLOCK_SIZE; i++)
        {
            PutChar((char)xModemBuffer[i]);
        }
        HalUart_PurgeRxFiFo(4);
        PutChar((char)((checkCrc >> 8) & 0xFF));
        PutChar((char)(checkCrc & 0xFF));
    }

    // do this get, the character seems to be lost
    while (TRUE)
    {
        if (HalUart_IsRxReady())
            break;
    }
    GetData(&controlChar, XMODEM_ACK_TIMEOUT_MSEC);

    // if you do this, seeing 06 and 15 from host    controlChar = SendAndRecevieControlChar(0);
    if (controlChar != XMODEM_ACK)
    {
        // Debug_Log(cLogCommon, cLogInfo, ("\nTBAD %d\n", controlChar));
        rc = cEcXmodemTransferFail;
    }

    return rc;
}
