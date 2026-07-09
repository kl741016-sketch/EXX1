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
* @file Timer.c
*
* The Timer module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "TargetRef.h"
#include "HalIrq.h"
#include "HalUart.h"
#include "AutoInit.h"
#include "Monitor.h"
#include "HalCpu.h"
#include "Uart.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
// const uint32_t Uart_Baudrate[2] = {UART_BAUD_RATE, 921600};
const uint32_t Uart_Baudrate[cUart_Baudrate_Count] = {115200, 230400, 460800, 921600};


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

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One time Initialization of UART.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Uart_OneTimeInit(uint32_t uartMode)
{
    if (HalCpu_GetClusterId() == cCluster0 && HalCpu_GetCoreId() == cCore0)
    {
        HalUart_PurgeTxData();

        /// Setup Uart and enable Uart interrupt.
        #if (HW_TYPE == HW_TYPE_SOC)
            // uartMode = 0;
            HalUart_OneTimeInit(Uart_Baudrate[uartMode]);
        #elif (HW_TYPE == HW_TYPE_FPGA || HW_TYPE == HW_TYPE_SIMUL)
            HalUart_FpgaInit(UART_BAUD_RATE);
        #elif (HW_TYPE == HW_TYPE_EMUL)
            HalUart_PalladiumInit(1);
        #endif

        /// Setup Uart to no parity and 1bit stop mode.
        HalUart_SetMode(cUartNoneParity, cUartOneStopBit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Uart send string.

    @param[in] string   pointer of string buffer
    @param[in] length   byte length

    @return     void
**/
//-----------------------------------------------------------------------------
void Uart_SendString(const char* string, uint32_t length)
{
    while (length > 0)
    {
        if (HalUart_IsTxReady())
        {
            HalUart_Transmit((uint8_t)*string);
            length--;

            if (*string == 0x0A && length > 0)
            {
                HalUart_PrintTag();
            }

            string++;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  return ascii key code from user input.

    @param[out] pInKey  Input character key code from user

    @return     bool    FALSE if a key has not been pressed, else pressed key code
**/
//-----------------------------------------------------------------------------
bool Uart_InKey(char* pInKey)
{
    if (!HalUart_IsRxReady())
    {
        return FALSE;
    }

    *pInKey = (char)HalUart_Receive();

    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief  Get ascii key code from user input, wait until key is pressed.

    @param  void

    @return char    return the pressed key code
**/
//-----------------------------------------------------------------------------
char Uart_GetChar(void)
{
    char code;

#if (STDIO_SEMI_HOSTING == ENABLE)
    // When getchar() is enabled for semi-hosting, review-ice looks corrupted.
    code = getchar();
#else
    /// wait for key input
    while (!Uart_InKey(&code))
    {
    }
#endif

    return code;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//DEFINE_INIT_ENTRY(Uart_OneTimeInit, ORDER_UART);
