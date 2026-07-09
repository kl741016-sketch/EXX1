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
* @file PcieVdmError.h
*
* The PCIe VDM module Error Handling header file. Only available for 1333 B0.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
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

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief PCIe VDM Error Data Path Handling

    @param[in]  pRecvMsgCtx    receive message context

    @return    Error_t         cEcError:Not received message
                               cEcNoError:Success to process error message
**/
//-----------------------------------------------------------------------------
Error_t PcieVdmError_Handling(PcieVdmMsgCtx_t* pRecvMsgCtx);

//-----------------------------------------------------------------------------
/**
    @brief Send response for Interleaving message

    @param[in]  pSendMsgCtx    send message context

    @return    Error_t         cEcInvalidParameter:invalid parameters
                               cecnoerror:send message success
**/
//-----------------------------------------------------------------------------
Error_t PcieVdmError_SendPacket(PcieVdmMsgCtx_t* pSendMsgCtx);

//-----------------------------------------------------------------------------
/**
    @brief Update Error Handling Message Queue

    @param[in]  portId    receive message port
    @param[in]  plSize    update message queue size

    @return
**/
//-----------------------------------------------------------------------------
void PcieVdmError_UpdateRdPtr(uint8_t portId, uint32_t plSize);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

