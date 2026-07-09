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
* @file Timer.h
*
* The Timer module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define UART_BAUDRATE_LOADER    (cUart_Baudrate_921600)
#define UART_BAUDRATE_MAF       (cUart_Baudrate_460800)
#define UART_BAUDRATE_SBL       (cUart_Baudrate_921600)
#define UART_BAUDRATE_MAIN      (cUart_Baudrate_921600)

enum
{
    cUart_Baudrate_115200 = 0,
    cUart_Baudrate_230400,
    cUart_Baudrate_460800,
    cUart_Baudrate_921600,
    cUart_Baudrate_Count
};
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One time Initialization of UART.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Uart_OneTimeInit(uint32_t uartMode);

//-----------------------------------------------------------------------------
/**
    @brief  Uart send string.

    @param[in] string    pointer of string buffer
    @param[in] length    byte length

    @return     void
**/
//-----------------------------------------------------------------------------
void Uart_SendString(const char* string, uint32_t length);

//-----------------------------------------------------------------------------
/**
    @brief  return ascii key code from user input.

    @param[out] pInKey  Input character key code from user

    @return     bool    FALSE if a key has not been pressed, else pressed key code
**/
//-----------------------------------------------------------------------------
bool Uart_InKey(char* pInKey);

//-----------------------------------------------------------------------------
/**
    @brief  Get ascii key code from user input, wait until key is pressed.

    @param  void

    @return char    return the pressed key code
**/
//-----------------------------------------------------------------------------
char Uart_GetChar(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
