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
* @file Smbus.h
*
* The SMBus module APIs header file.
*
***********************************************************************************/
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "SmbusI2c.h"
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
#define SMBUS_SENDBUF_MAX_SIZE         NVME_MI_MAX_BUF_SIZE

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief smbus message header
typedef struct
{
    uint8_t cmdCode;
    uint8_t payloadCnt;
    uint8_t srcSlaveAddr;
} SmbusHead_t;

/// @brief smbus message
typedef struct
{
    uint32_t maxSize;

    void *pBuf;

    uint32_t wrPtr;
    uint32_t rdPtr;
} SmbusMsgQueue_t;

typedef struct
{
    uint8_t dstSlAddr;  ///< save target pcie id
    uint8_t srcSlAddr;  ///< not use
    uint8_t xferType;   ///< Transfer port type(PcieVdm/Smbus)
} SmbusXferInfo_t;

/// @brief message link
typedef struct
{
    BusXferMsg_t msg;
    SmbusXferInfo_t xferInfo;
} SmbusMsgCtx_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init smbus message, including port, workMode, Speed, DataLength, recvBuf,
           sendBuf;register smbus interrupt and enable SMBus interrupt.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void Smbus_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Smbus irq handler.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void Smbus_IrqHandler(void);
//-----------------------------------------------------------------------------
/**
    @brief SmbusRest irq handler.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void SmbusReset_IrqHandler(uint32_t irqId);
//-----------------------------------------------------------------------------
/**
    @brief Update read pointer

    @param[in]  portId    received message port id
    @param[in]  plSize    update read pointer size

    @return    void
**/
//-----------------------------------------------------------------------------
void Smbus_UpdateRdPtr(uint8_t portId, uint32_t plSize);

//-----------------------------------------------------------------------------
/**
    @brief Receive message.

    @param[in]  pRecvMsgCtx  received message context
    @param[in]

    @return     Error_t     cEcInvalidCommand: receive invalid mi command
                            cEcNoError       : receive mi command success
**/
//-----------------------------------------------------------------------------
Error_t Smbus_ReadPacket(SmbusMsgCtx_t* pRecvMsgCtx);

//-----------------------------------------------------------------------------
/**
    @brief Send message.

    @param[in]  pSendMsgCtx    send message context

    @return     Error_t        cEcInvalidParameter: Input parameter is valid
                               cEcTimeOut         : Write time out
                               cEcNoError         : Write successful
**/
//-----------------------------------------------------------------------------
Error_t Smbus_SendPacket(SmbusMsgCtx_t* pSendMsgCtx);

//-----------------------------------------------------------------------------
/**
    @brief Update write pointer

    @param[in]  none

    @return    void
**/
//-----------------------------------------------------------------------------
void Smbus_UpdateWrPtr(void);

//-----------------------------------------------------------------------------
/**
 *  @brief Register SMBUS Reset ISR
 *
 *  @return     None
 */
//-----------------------------------------------------------------------------
void SmbusReset_RegisterIsr(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
