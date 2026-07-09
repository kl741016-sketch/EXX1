//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file Xor.h
*
* The XOR APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalXorQueue.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define XOR_DRAM_EXTENDED_PHYSICALSTARTADDRESS       0x1000000000
#define XOR_DRAM_EXTENDED_PHYSICALFTLADDRESS         0x10C0000000
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define XOR_QUEUE1_DEPTH    16           ///< define the depth of XOR command queue1
#define XOR_QUEUE2_DEPTH    16           ///< define the depth of XOR command queue2
#define XOR_QUEUE3_DEPTH    16           ///< define the depth of XOR command queue3
#define XOR_QUEUE4_DEPTH    16           ///< define the depth of XOR command queue4
#define XOR_QUEUE5_DEPTH    16           ///< define the depth of XOR command queue5

#define XOR_QUEUE1_OFFSET   0            ///< The offset of status base address/result base address of current queue1
#define XOR_QUEUE2_OFFSET   (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH))
#define XOR_QUEUE3_OFFSET   (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH + XOR_QUEUE2_DEPTH))
#define XOR_QUEUE4_OFFSET   (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH + XOR_QUEUE2_DEPTH + XOR_QUEUE3_DEPTH))
#define XOR_QUEUE5_OFFSET   (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH + XOR_QUEUE2_DEPTH + XOR_QUEUE3_DEPTH + XOR_QUEUE4_DEPTH))

///< The size of status buffer for all queues, the size of each queue is only related to the type of each queue
#define XOR_QUEUES_STATUS_BUFFER_SIZE    (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH + XOR_QUEUE2_DEPTH + XOR_QUEUE3_DEPTH + XOR_QUEUE4_DEPTH + XOR_QUEUE5_DEPTH))
///< The size of status buffer for all queues, not need allocate space when queue type is not 'cXorMixedCmd'/'cXorSearchCmd'/'cXorBitCountCmd'
#define XOR_QUEUES_RESULT_BUFFER_SIZE    (XOR_GET_QUEUE_RESULT_SIZE(XOR_QUEUE1_DEPTH + XOR_QUEUE2_DEPTH + XOR_QUEUE3_DEPTH + XOR_QUEUE4_DEPTH + XOR_QUEUE5_DEPTH))

#define DATA_SECTION_XORQ_MODE_DONE_BMP        ATTR_SECTION(xorq_mode_done_bmp_data)
#define XOR_SBE_TRIGGER_ASSERT_MAX_NUM         (0x2000)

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
    @brief XOR queue mode initialization.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief XOR mode initialization.

    @param[in]  statusAddr    the base address pointer of status buffer
    @param[in]  resultAddr    the base address pointer of result buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_EnableQueueMode(void const* statusAddr, void const* resultAddr);

//-----------------------------------------------------------------------------
/**
    @brief XOR queue initialization.

    @param[in]  qInfo         XOR queue information table
    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_QueueInit(const XorQueueInfo_t qInfo, XorQueueMgr_t const* pQueueMgr);

/***********************************************************************************
*                                                                                  *
* Exported variable reference                                                      *
*                                                                                  *
***********************************************************************************/
extern XorQueueMgr_t* pXorQueueMgr;
Error_t Xor_PatternFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

