/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file LutMsg.h
*
* <Header files of Engine Msg >
*
***********************************************************************************/
#pragma once
//#include "Ftl.h"
#include "MemIo.h"
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define LUT_INT_MSG_CNT         (8)
#define FTL_MSG_NUM             (512)
#define LUT_INTER_RSVD_MSG_CNT  (LUT_INT_MSG_CNT)

typedef enum
{
    FMSG_POOL_FREE = 0,
    FMSG_POOL_WAIT_PROC,
    FMSG_POOL_WAIT_MSB_UPDATE,
    FMSG_POOL_WAIT_SEND_CQ,
    FMSG_POOL_WAIT_SI,
    FMSG_POOL_WAIT_ACR_UPDATE,
    FMSG_POOL_WAIT_NPD,
    FMSG_POOL_WAIT_IPCC_DATA,
    FMSG_POOL_WAIT_TRIM,
    FMSG_POOL_WAIT_WORKLOADLOG,
    FMSG_POOL_COUNT
} tFMSG_POOL;

enum
{
    FMSG_STEP_FREE = 0,
    FMSG_STEP_POP,
    FMSG_STEP_WAIT_PROC,
    FMSG_STEP_NM_WRITE,
    FMSG_STEP_XFER_ISSUE,
    FMSG_STEP_XFER_DONE,
    FMSG_STEP_WAIT_L2P,
    FMSG_STEP_TAA_LOOKUP_ROOT,
    FMSG_STEP_TAA_UPDATE_ROOT,
    FMSG_STEP_TAA_ISSUE,
    FMSG_STEP_TAA_DONE,
    FMSG_STEP_MCOD_ISSUE,
    FMSG_STEP_WAIT_MCOD,
    FMSG_STEP_MCOD_DONE,
    FMSG_STEP_WAIT_SEND_CQ,
    FMSG_STEP_SEND_CQ,
    FMSG_STEP_COUNT
};
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    LutMsg_t*   head[FMSG_POOL_COUNT];
    LutMsg_t*   tail[FMSG_POOL_COUNT];
    uint32_t    msgCnt[FMSG_POOL_COUNT];
} tFMSG_INFO;

typedef enum
{
    LUT_REQ_COMPLETE = 0,
    LUT_REQ_POSTPONE,
    LUT_REQ_HALT
} tLUT_REQ_STATUS;

typedef enum
{
    FMSG_CMD_COMPLETE = 0,
    FMSG_CMD_POSTPONE,
    FMSG_CMD_HALT
} tFMSG_CMD_STATUS;
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/
extern tFMSG_INFO gLutMsgInfo;

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
void      LutMsg_InitQueue(void);
uint32_t  LutMsg_FastPeek(tFMSG_POOL pool);
void      LutMsg_PushTail(tFMSG_POOL pool, LutMsg_t* pMsg);
void      LutMsg_PushHead(tFMSG_POOL pool, LutMsg_t* pMsg);
LutMsg_t* LutMsg_PopHead(tFMSG_POOL pool);
void      LutMsg_DumpInfo(uint8_t level);
ATTR_ALWAYS_INLINE void FMSG_PushPool(tFMSG_CMD_STATUS cmdStatus, LutMsg_t* pMsg);
