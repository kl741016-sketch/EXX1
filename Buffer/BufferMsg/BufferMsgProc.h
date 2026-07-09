/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file EngineMsgProc.h
*
* <Header files of Engine Msg Proc >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemAlloc.h"
#include "MessageTypes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
typedef enum
{
    SANITIZE_NOT_CLOSED = 0,
    SANITIZE_CLOSED,
    SANITIZE_CLOSED_STATE_CNT
}Sanitize_CloseCurr_state_t;

typedef enum
{
    SANITIZE_NOT_FILLED = 0,
    SANITIZE_FILLCMD_SEND,
    SANITIZE_FILLED,
    SANITIZE_FILLED_STATE_CNT
}Sanitize_PatternFill_state_t;

typedef enum
{
    SANITIZE_NOT_DEALLOC = 0,
    SANITIZE_DEALLOC_SEND,
    SANITIZE_DEALLOC,
    SANITIZE_DEALLOC_STATE_CNT
}Sanitize_Deallocate_state_t;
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
typedef tBMSG_CMD_STATUS (*BufferMsgHandler_t)(BufferMsg_t*);
typedef struct
{
    BufferMsgHandler_t  fptr;
    uint32_t            attr;
} BufferMsgFucTbl_t;

typedef void (*BufferReqDoneHandler_t)(FioReq_t*);

typedef struct
{
    uint32_t msgCntFree;
    uint32_t taaCnt;
    uint32_t countVac;
    uint32_t waitmsg;
    uint32_t reqCntFree;
    uint32_t fioMaxNum;
    uint32_t acrUpdCnt;
} TraceLogShutDownBuffError_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownBuffError_t) == 4 * 7), "28B only for tBMSG_LIST");

typedef struct
{
    uint32_t smTrimTag;
    uint32_t shutDownEvent;
    uint32_t bootMode;
    uint32_t shutDownType;
    uint32_t fakePlpEvent;
    uint32_t sruPuId;
    uint32_t skipBuff;
    uint32_t skipLut;
    uint32_t shutDownSkip;
}TraceLogShutDownBuffHead_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownBuffHead_t) == 4 * 9), "36B only for tBMSG_LIST");

typedef struct
{
    uint32_t stage;
    uint32_t gcDoneTime;
    uint32_t bufShutTime;
} TraceLogShutDownBuffStage_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownBuffStage_t) == 4 * 3), "12B only for tBMSG_LIST");

typedef struct
{
    uint32_t stream;
    uint32_t sru;
    uint32_t page;
    uint32_t puIdx;
    uint32_t ofst;
    uint32_t maxPuCnt;
    uint32_t endCnt;
    uint32_t sdCount;
    uint32_t wlExtra;
    uint32_t status;
} TraceLogShutDownBuffHost_t;
COMPILE_ASSERT((sizeof(TraceLogShutDownBuffHost_t) == 4 * 10), "40B only for tBMSG_LIST");
/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/

extern const BufferMsgFucTbl_t      gBufferProcMsgFuncTable[cBufferOpCount];
extern const BufferReqDoneHandler_t gBufferReqDoneFT[BUFF2BE_TYPE_COUNT];
extern const BufferReqDoneHandler_t gBufferReqErrorFT[BUFF2BE_TYPE_COUNT];
