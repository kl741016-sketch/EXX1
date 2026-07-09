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
* @file MctpPcieVdm.h
*
* The MCTP PCIe module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief message link
typedef struct
{
    union
    {
        struct
        {
            void *pBuf0;
            uint32_t buf0Size;

            void *pBuf1;
            uint32_t buf1Size;
        } recvBuf;

        struct
        {
             void *pHdr;
             uint32_t hdrSize;

             void *pMsgPload;
             uint32_t ploadSize;
        } sendBuf;
    };
} MctpXferMsg_t;

typedef struct MctpOps_t MctpMsgHandler_t;
struct MctpOps_t
{
    Error_t (*read)(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pRecvMsg);
    Error_t (*send)(MctpMsgHandler_t* pMctpOps, MctpXferMsg_t *pSendMsg, SendCmdType_t sendCmdtype);
    void (*updateMsgQ)(MctpMsgHandler_t* pMctpOps, uint32_t msgSize);

    uint8_t xferPortType;
    uint32_t xferUnitMaxSize;
    uint32_t xferUnitSize;
    void *xferInfo;
};

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

