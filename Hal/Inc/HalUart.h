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
* @file HalUart.h
*
* The Uart module APIs header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
extern bool uartEN;
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define INVAILD_UART_PARAM                          (0x0)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief Uart module supports power mode
typedef enum
{
    cUartPmActive    = 1,   ///< Active mode - highest power consumption state
    cUartPmDeepSleep = 15   ///< Deep sleep mode - Lowest power consumption state
} UartPowerMode_t;

/// @brief Uart support parity bit type
typedef enum
{
    cUartNoneParity  = 0,   ///< No parity bit is generated on transmitter nor checked on receiver
    cUartEvenParity         ///< Even parity bit is generated on transmitter and checked on receiver
} UartParityType_t;

/// @brief Uart support stop bit type
typedef enum
{
    cUartOneStopBit  = 0,  ///< One stop bit is transmitted at end of character
    cUartTwoStopBit        ///< Two stop bits are transmitted at end of character
} UartStopBitType;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One time Initialization of UART HW.

    @details
        - Set baud rate to 115200.
        - Enable UART output pin.
        - Enable UART periperal Rx,Tx interrupt.

    @param[in]  baudRate    baud rate

    @return      error code
**/
//-----------------------------------------------------------------------------
Error_t HalUart_OneTimeInit(uint32_t baudRate);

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
void HalUart_FpgaInit(uint32_t baudRate);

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
void HalUart_PalladiumInit(uint32_t baudRate);

//-----------------------------------------------------------------------------
/**
    @brief Set UART baud rate.

    @param[in]  baudRate    baud rate

    @return     uint32_t    actual set baud rate
                            INVAILD_UART_PARAM: If input 'baudRate' is 0
**/
//-----------------------------------------------------------------------------
uint32_t HalUart_SetBaudRate(uint32_t baudRate);

//-----------------------------------------------------------------------------
/**
    @brief  Programmable Oversampling Stack.

    @param[in]  stackNum    Oversampling stack entry number
    @param[in]  entry       Oversampling stack entry

    @return     uint32_t    actual set baud rate
**/
//-----------------------------------------------------------------------------
void HalUart_SetOvsmplStack(uint32_t stackNum, uint32_t entry);

//-----------------------------------------------------------------------------
/**
    @brief Set UART mode.

    @param[in]  parity      Parity enable or disable, cUartNoneParity - No parity, cUartEvenParity - Even parity
    @param[in]  stop        Stop bits, cUartOneStopBit - One stop bit , cUartTwoStopBit - Two stop bits

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_SetMode(UartParityType_t parity, UartStopBitType stop);

//-----------------------------------------------------------------------------
/**
    @brief  Purge the data in UART TX FIFO before UART clock switching.
            Since TX hang happen if the clock is switched while a character is
            transmitted on TX, need to be sure that there is no TX data.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PurgeTxData(void);

//-----------------------------------------------------------------------------
/**
    @brief  Purge the data in UART TX FIFO before UART clock switching.
            Since TX hang happen if the clock is switched while a character is
            transmitted on TX, need to be sure that there is no TX data.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PurgeRxFiFo(uint32_t timeOutMsec);


uint8_t HalUart_RxFifoCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO is full or not.

    @param[in]  void

    @return     bool        TRUE: if Tx FIFO is full
                            FALSE: if Tx FIFO is not full
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxFifoFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Test Rx shift register is empty or not.

    @param[in]  void

    @return     bool        TRUE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are empty
                            FALSE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are not empty
**/
//-----------------------------------------------------------------------------
bool HalUart_IsRxFifoEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO and shift register is empty or not.

    @param[in]  void

    @return     bool        TRUE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are empty
                            FALSE: UART_TRANS_HLD and Transmitter Shift Register (TSR) are not empty
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Test Tx FIFO ready or not.

    @param[in]  void

    @return     bool        TRUE: if Tx FIFO is ready
                            FALSE: if Tx FIFO is not ready
**/
//-----------------------------------------------------------------------------
bool HalUart_IsTxReady(void);

//-----------------------------------------------------------------------------
/**
    @brief Test Rx FIFO ready or not.

    @param[in]  void

    @return     bool        TRUE: if Rx FIFO is ready
                            FALSE: if Rx FIFO is not ready
**/
//-----------------------------------------------------------------------------
bool HalUart_IsRxReady(void);

//-----------------------------------------------------------------------------
/**
    @brief Transmit 1 byte data to UART Tx FIFO.\n
        This code doesn't check Tx FIFO ready or not\n

    @param[in]  void
    @param[in]  data        byte data to be sent

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_Transmit(uint8_t data);

//-----------------------------------------------------------------------------
/**
    @brief Receive 1 byte data from UART Rx FIFO.\n
        This code doesn't check RX FIFO ready or not.\n

    @param[in]  void

    @return     uint8_t        return byte data
**/
//-----------------------------------------------------------------------------
uint8_t HalUart_Receive(void);

//-----------------------------------------------------------------------------
/**
    @brief  Uart print out the CPU information tag.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalUart_PrintTag(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
