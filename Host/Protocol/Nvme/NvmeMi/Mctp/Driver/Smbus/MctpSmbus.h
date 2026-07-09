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
* @file MctpSmbus.h
*
* The MCTP SMBus module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "AutoInit.h"
#include "Debug.h"
#include "Smbus.h"
#include "MctpOps.h"
#include "HalNvmeMi.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define SMB_DID_MASK            0x3FFFFFFF  // the 2 MSB bit are reserved for UDID Type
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
typedef struct
{
    uint8_t srcSlAddr;  ///< not use
    uint8_t dstSlAddr;  ///< save target pcie id
} MctpSmbusXferInfo_t;

enum{
    UDID_ADDRTYPE_FRU   = 0,        // FRU Information Device
    UDID_ADDRTYPE_SMBUS = 1,        // SMBus/I2C Mux
    UDID_ADDRTYPE_MEP   = 2,        // Management Endpoint
    UDID_ADDRTYPE_VSD   = 3         // Vendor Specific Devices
};
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init MCTP over SMBus structure.

    @param[in]  pMctpOps    MCTP Message Handler
    @param[in]

    @return     Error_t         cEcNoError: Init Success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
Error_t MctpSmbus_OneTimeInit(MctpMsgHandler_t* pMctpOps);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

