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
* @file MctpPcieVdm.h
*
* The PCIe VDM module abstract layer header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalNvmeMi.h"
#include "MctpOps.h"
#include "PcieVdm.h"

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
typedef struct
{
    uint8_t portId;     ///< save port id
    uint8_t targetPId;  ///< save target pcie id

    MctpHdr_t  mctpHdr;
} MctpPcieVdmXferInfo_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init MCTP over PCIe VDM structure.

    @param[in]  pMctpOps    MCTP Message Handler
    @param[in]

    @return     Error_t         cEcNoError: Init Success
                                cEcInvalidParameter:Invalid parameter
**/
//-----------------------------------------------------------------------------
Error_t MctpPcieVdm_OneTimeInit(MctpMsgHandler_t* pMctpOps);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

