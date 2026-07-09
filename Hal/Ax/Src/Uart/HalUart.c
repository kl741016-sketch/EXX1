// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalUart.c
*
* The UART module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "RegClockPll.h"
#include "RegUart.h"
#include "MrvlGen.h"
#include "HalCpu.h"
#include "HalUart.h"
#include "HalClock.h"
#include "FwConfig.h"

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
#ifdef UT_DEBUG
/// Check if input parameter is 0
#define CHECK_PARAM_NOT_ZERO(val, returnVal)            do\
{                                                         \
    if ((val) == 0)                                       \
    {                                                     \
        return (returnVal);                               \
    }                                                     \
} while(0)
#else
#define CHECK_PARAM_NOT_ZERO(val, returnVal)
#endif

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
bool uartEN = UART_LOG_ENABLE;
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
    @brief One time Initialization of UART HW.

    @details
        - Set baudrate.
        - Enable UART periperal Rx & Tx interrupt.

    @param[in]  void

    @return     error code
**/
//-----------------------------------------------------------------------------
Error_t HalUart_OneTimeInit(uint32_t baudRate)
{
    /// Setup the baudrate of Uart
    if (baudRate == 115200)
    {
        volatile Uart_t* pUart = &rUart;
        pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = 12 * 8;
    }
    else if (baudRate == 230400)
    {
        volatile Uart_t* pUart = &rUart;
        pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = 12 * 4;
    }
    else if (baudRate == 460800)
    {
        volatile Uart_t* pUart = &rUart;
        pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = 12 * 2;
    }
    else if (baudRate == 921600)
    {
        volatile Uart_t* pUart = &rUart;
        pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = 12;
    }
    else
    {
        return cEcInvalidParameter;
    }

    HalUart_SetOvsmplStack(0, 27);
    HalUart_SetOvsmplStack(1, 26);
    HalUart_SetOvsmplStack(2, 26);
    HalUart_SetOvsmplStack(3, 26);

    /// Enable UART0 interrupts
    rUart.uartControl.b.RX_RDY_INT_EN_UART = 1;
    rUart.uartControl.b.TX_EMPTY_INT_EN_UART = 1;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize the PFGA UART.

    @details
        - Set baudrate.
        - Enable UART periperal Rx & Tx interrupt.

    @param[in]  baudRate    baud rate

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_FpgaInit(uint32_t baudRate)
{
    volatile Uart_t* pUart = &rUart;

//    /// Setup the baudrate to 9600kbps for FPGA 5MHz Uart clock.
//    pUart->uartProgOvsmplStack1.b.BAUD_RATE_DIV_UART = 50;
//    HalUart_SetOvsmplStack(0, 9);
//    HalUart_SetOvsmplStack(1, 9);
//    HalUart_SetOvsmplStack(2, 10);
//    HalUart_SetOvsmplStack(3, 10);

    /// Setup the baudrate to 9600kbps for FPGA 1.25MHz Uart clock.
    pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = 10;
    HalUart_SetOvsmplStack(0, 12);
    HalUart_SetOvsmplStack(1, 12);
    HalUart_SetOvsmplStack(2, 12);
    HalUart_SetOvsmplStack(3, 12);

    /// Enable UART0 interrupts
    rUart.uartControl.b.RX_RDY_INT_EN_UART = 1;
    rUart.uartControl.b.TX_EMPTY_INT_EN_UART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Initialize the Palladium UART.

    @details
        - Set baudrate.
        - Enable UART periperal Rx & Tx interrupt.

    @param[in]  baudRate    baud rate

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PalladiumInit(uint32_t baudRate)
{
    volatile Uart_t* pUart = &rUart;

    /// Setup the baudrate to 1200bps for Palladium Uart clock.
    pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = baudRate;

    /// Enable UART0 interrupts
    rUart.uartControl.b.RX_RDY_INT_EN_UART = 1;
    rUart.uartControl.b.TX_EMPTY_INT_EN_UART = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Set UART baud rate.

    @param[in]  baudRate    baud rate

    @return     uint32_t    actual set baud rate
                            INVAILD_UART_PARAM: If input 'baudRate' is 0
**/
//-----------------------------------------------------------------------------
uint32_t HalUart_SetBaudRate(uint32_t baudRate)
{
    CHECK_PARAM_NOT_ZERO(baudRate, INVAILD_UART_PARAM);

    volatile Uart_t* pUart = &rUart;

    pUart->uartPrgrmmblOversamplingStack1.b.BAUD_RATE_DIV_UART = (HalClock_GetUartClock() * 1000 * 1000) / (16 * baudRate);

    return baudRate;
}

//-----------------------------------------------------------------------------
/**
    @brief  Programmable Oversampling Stack.

    @param[in]  stackNum    Oversampling stack entry number
    @param[in]  entry       Oversampling stack entry

    @return     uint32_t    actual set baud rate
**/
//-----------------------------------------------------------------------------
void HalUart_SetOvsmplStack(uint32_t stackNum, uint32_t entry)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    switch (stackNum)
    {
        case 0:
            pUart->uartPrgrmmblOversamplingStack1.b.POSSR_ENT_1_UART = entry;
            break;

        case 1:
            pUart->uartPrgrmmblOversamplingStack1.b.POSSR_ENT_2_UART = entry;
            break;

        case 2:
            pUart->uartPrgrmmblOversamplingStack2.b.POSSR_ENT_3_UART = entry;
            break;

        case 3:
            pUart->uartPrgrmmblOversamplingStack2.b.POSSR_ENT_4_UART = entry;
            break;

        default:
             break;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set UART mode.

    @param[in]  parity      Parity enable or disable, cUartNoneParity - No parity, cUartEvenParity - Even parity
    @param[in]  stop        Stop bits, cUartOneStopBit - One stop bit , cUartTwoStopBit - Two stop bits

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_SetMode(UartParityType_t parity, UartStopBitType stop)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    pUart->uartControl.b.PARITY_EN_UART = parity;
    pUart->uartControl.b.TWO_STOP_BITS_UART = stop;
}

//-----------------------------------------------------------------------------
/**
    @brief  Purge the data in UART TX FIFO before UART clock switching.
            Since TX hang happen if the clock is switched while a character is
            transmitted on TX, need to be sure that there is no TX data.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PurgeTxData(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    ///< Output the remained the data in UART TX FIFO until TX FIFO is empty.
    Mrvl_WaitUntil(pUart->uartStatus.b.TX_EMPTY_UART, 1000000, NULL);

    /// Even if TX FIFO is empty, there is a case that the last character is transmitted.
    /// Wait 200usec (115.2Kbps 11bit -> 10.4KByte/s)
    HalCpu_DelayUsec(200);
}

//-----------------------------------------------------------------------------
/**
    @brief  Purge the data in UART RX FIFO.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------

void HalUart_PurgeRxFiFo(uint32_t timeOutMsec)
{
    TimerTick_t tick, tick1;
    /// Take a snapshot of the timer.
    tick = HalTimer_ReadGlobalTimerTick();
    do
    {
        if(HalUart_IsRxReady())
        {
            HalUart_Receive();
        }
        // HalTimer_DelayTick(100);
        if(HalUart_IsRxFifoEmpty()) break;
    } while(HalTimer_GetElapsedTimeUsec(tick) < timeOutMsec);
}
//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO is full or not.

    @param[in]  void

    @return     bool        TRUE: if Tx FIFO is full
                            FALSE: if Tx FIFO is not full
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxFifoFull(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus.b.TX_FIFO_FULL_UART;
}

//-----------------------------------------------------------------------------
/**
    @brief Test Rx shift register is empty or not.

    @param[in]  void

    @return     bool        TRUE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are empty
                            FALSE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are not empty
**/
//-----------------------------------------------------------------------------
bool HalUart_IsRxFifoEmpty(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus.b.RX_FIFO_EMPTY_UART;
}

//-----------------------------------------------------------------------------
/**
    @brief Rx FIFO register Count.

    @param[in]  void

    @return     uint8_t
**/
//-----------------------------------------------------------------------------
uint8_t HalUart_RxFifoCount(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus2.b.RX_FIFO_BYTE_CNT;
}
//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO and shift register is empty or not.

    @param[in]  void

    @return     bool        TRUE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are empty
                            FALSE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are not empty
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxEmpty(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus.b.TX_EMPTY_UART;
}

//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO ready or not.

    @param[in]  void

    @return     bool        TRUE: if Tx FIFO is ready
                            FALSE: if Tx FIFO is not ready
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxReady(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus.b.TX_READY_UART;
}

//-----------------------------------------------------------------------------
/**
    @brief Test Rx FIFO ready or not.

    @param[in]  void

    @return     bool        TRUE: if Rx FIFO is ready
                            FALSE: if Rx FIFO is not ready
**/
//-----------------------------------------------------------------------------
bool HalUart_IsRxReady(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartStatus.b.RX_READY_UART;
}

//-----------------------------------------------------------------------------
/**
    @brief Transmit 1 byte data to UART Tx FIFO.\n
        This code doesn't check Tx FIFO ready or not\n

    @param[in]  data        byte data to be sent

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_Transmit(uint8_t data)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    pUart->uartTransmitterHolding.all = data;
}

//-----------------------------------------------------------------------------
/**
    @brief Receive 1 byte data from UART Rx FIFO.\n
        This code doesn't check RX FIFO ready or not.\n

    @param[in]  void

    @return     uint8_t        return byte data
**/
//-----------------------------------------------------------------------------
uint8_t HalUart_Receive(void)
{
    volatile Uart_t* pUart;

    pUart = &rUart;

    return pUart->uartReceiverBuffer.b.UART_RCVR_BFR;
}

//-----------------------------------------------------------------------------
/**
    @brief  Uart print out the CPU information tag.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PrintTag(void)
{
    volatile Uart_t* pUart = &rUart;
    uint8_t tag[6];
    uint32_t i = 0;

    tag[0] = '[';
    tag[1] = 'C';
    tag[2] = (uint8_t)HalCpu_GetClusterId() + '0';
    tag[3] = 'C';
    tag[4] = (uint8_t)HalCpu_GetCoreId() + '0';
    tag[5] = ']';

    while(i < 6)
    {
        if (HalUart_IsTxReady())
        {
            if (uartEN == DISABLE)
            {
                pUart->uartTransmitterHolding.all = 0;
            }
            else
            {
                pUart->uartTransmitterHolding.all = tag[i];
            }
            i++;
        }
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

