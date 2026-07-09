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
* @file Xmodem.h
*
* The UART Xmodem transfer protocol header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"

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
    @brief  Data receive by using X-Modem 128 Bytes protocol.

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 128)
    @param[out] rxSize      size of received data in byte count

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t Xmodem_Receive(uint8_t *pBuffer, uint32_t size, uint32_t *pReceivedSize);

//-----------------------------------------------------------------------------
/**
    @brief  Send data by using X-Modem 128 Bytes protocol.
            see:  http://wiki.synchro.net/ref:xmodem

    @param[in]  pBuffer     buffer pointer
    @param[in]  size        buffer size in byte count(shall be larger than 128)

    @return     Error_t     cEcError in case of cancellation, cEcNoError for OK.
**/
//-----------------------------------------------------------------------------
Error_t Xmodem_Send(uint8_t *pBuffer, uint32_t size);


Error_t XmodemCRC_Receive(uint8_t** pBuffer, uint32_t size, uint32_t* pReceivedSize);
Error_t XmodemCRC_Send(uint8_t* pBuffer, uint32_t size);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
