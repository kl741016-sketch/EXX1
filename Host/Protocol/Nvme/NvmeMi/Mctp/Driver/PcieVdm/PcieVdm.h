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
* @file PcieVdm.h
*
* The PCIe VDM module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalNvmeMi.h"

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
#define NVME_MI_INTERLEAVING_CTRL_PRIM_CMD_FLAG   (0xDEAD5AA5)
#define NVME_MI_INTERLEAVING_CMD_TO_BE_DROP_FLAG  (0xDEAD6776)
#define NVME_MI_CTRL_PRIM_CMD_LENGTH              (12)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//@brief Save Last Message Info
typedef struct
{
    uint8_t lastMsgFlag;               ///< Save last message
    uint8_t *pReleaseBufAddr;          ///< Save Malloc Buffer Address
} lastMsgXferInfo_t;

//@brief PCIe VDM Transmit info
typedef struct
{
    uint16_t targetPId;                ///< Save Target Pcie Id
    uint8_t xferType;                  ///< Transfer port type(PcieVdm/Smbus)
    uint8_t portId;                    ///< Save Port Id

    uint32_t pcieReqId;
    uint32_t pcieReqId_MctpCtrl;
    uint32_t pcieReqId_Mi;

    MctpHdr_t  mctpHdr;                ///< MCTP Header Info
    lastMsgXferInfo_t lastMsgInfo;     ///< Last Message Xfer Info
} PcieVdmXferInfo_t;

//@brief PCIe VDM Message Context for MCTP layer
typedef struct
{
    BusXferMsg_t msg;                  ///< MCTP message
    PcieVdmXferInfo_t xferInfo;        ///< PCIe VDM Transmit Info
} PcieVdmMsgCtx_t;

extern PcieVdmMsgCtx_t gRecvMsgCtx;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init PcieVdm message, including inb0_message queue, inb1_message queue,
                interrupt, init done.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void PcieVdm_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Release inbound0, inbound1, outbound queue manager.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void PcieVdm_ReleaseMsgQueue(void);

//-----------------------------------------------------------------------------
/**
    @brief Mctp over PCIe VDM read packet

    @param[in]  portId         port Id, inbound0 or inbound1
    @param[in]  pRecvMsgCtx    receive message context

    @return    Error_t         cEcError:Not received message
                               cecnoerror:received message
**/
//-----------------------------------------------------------------------------
Error_t PcieVdm_ReadPacket(uint16_t portId, PcieVdmMsgCtx_t* pRecvMsgCtx);

//-----------------------------------------------------------------------------
/**
    @brief Receive Inbound Message form Message Queue

    @param[in]

    @return    void
**/
//-----------------------------------------------------------------------------
void PcieVdm_RecvMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief Update message queue

    @param[in]  portId    receive message port
    @param[in]  plSize    update message queue size

    @return
**/
//-----------------------------------------------------------------------------
void PcieVdm_UpdateRdPtr(uint8_t portId, PcieVdmXferInfo_t *pXferInfo);

//-----------------------------------------------------------------------------
/**
    @brief Mctp over PCIe VDM send packet

    @param[in]  pSendMsgCtx    send message context

    @return    Error_t         cEcInvalidParameter:invalid parameters
                               cecnoerror:send message success
**/
//-----------------------------------------------------------------------------
Error_t PcieVdm_SendPacket(PcieVdmMsgCtx_t* pSendMsgCtx);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

