/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file TraceLog.h
*
* Public definition for TraceLog module.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MessageTypes.h"
#include "TraceLogWindow.h"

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
#define TRACELOG_ST_SUB_READABLE       (0x0100)
#define TRACELOG_ST_SUB_RECORDABLE     (0x0200)
#define TRACELOG_ST_SUB_READING        (0x0400)
#define TRACELOG_ST_SUB_PROGRAMMING    (0x0800)
#define TRACELOG_ST_MSK                (0x00FF)

#define TRACELOG_ST_PROGRAMMABLE        (TRACELOG_ST_SUB_READABLE | TRACELOG_ST_SUB_RECORDABLE                                                         | 0)
#define TRACELOG_ST_INACTIVE            (TRACELOG_ST_SUB_READABLE | TRACELOG_ST_SUB_RECORDABLE                                                         | 1)
#define TRACELOG_ST_READING_NAND        (                           TRACELOG_ST_SUB_RECORDABLE | TRACELOG_ST_SUB_READING                               | 2)
#define TRACELOG_ST_WINDOWPROGRAMMING   (                           TRACELOG_ST_SUB_RECORDABLE                           | TRACELOG_ST_SUB_PROGRAMMING | 3)
#define TRACELOG_ST_FLUSHING            (                           TRACELOG_ST_SUB_RECORDABLE                           | TRACELOG_ST_SUB_PROGRAMMING | 4)
#define TRACELOG_ST_SHUTTING            (                           TRACELOG_ST_SUB_RECORDABLE                           | TRACELOG_ST_SUB_PROGRAMMING | 5)
#define TRACELOG_ST_RESTORING           (                           TRACELOG_ST_SUB_RECORDABLE                           | TRACELOG_ST_SUB_PROGRAMMING | 6)
#define TRACELOG_ST_READING_DDR         (                                                        TRACELOG_ST_SUB_READING                               | 7)
#define TRACELOG_ST_UNKNOWN             (0xFF)

#define TRACELOG_RET_MSGACT_KEEP    (0)
#define TRACELOG_RET_MSGACT_POP     (1)
#define TRACELOG_RET_MSGACT_NOP     (TRACELOG_RET_MSGACT_KEEP)


/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct {
    uint32_t    state;
    uint32_t    serialNumber;
} TraceLogMngInfo_t;
COMPILE_ASSERT((sizeof(TraceLogMngInfo_t) == 8), "shall be 8 bytes size");

typedef struct 
{
    uint32_t recording[TRACELOG_NUM_OF_SLOT];   /** 
                                                 * Eacn bit assochiates with cpuId 
                                                 * 1: recording, 0: not recording
                                                 */
    uint32_t programming[TRACELOG_NUM_OF_SLOT]; /**
                                                 * Each bit associates with window in CPU
                                                 * One CPU assignes 3 bits each for windows
                                                 * Note that only 1 bit is set during programming.
                                                 * 1: programming, 0: not programming
                                                 */
} TraceLogWinState_t;
COMPILE_ASSERT((sizeof(TraceLogWinState_t) == 16), "shall be 8 bytes size");

typedef struct {
    Error_t             error;          ///> Error code
    uint32_t            reqMsgAct:1;    ///> Request  Message action to caller
    uint32_t            rspMsgAct:1;    ///> Response Message action to caller
    uint32_t            rsv:30;         ///> Reserved
} TraceLogRet_t;
COMPILE_ASSERT((sizeof(TraceLogRet_t) == 8), "shall be 8 bytes size");

typedef TraceLogRet_t (*TraceLogFeature_t)(const MsgTraceLog_t* pMsg);

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
extern TraceLogMngInfo_t    smTraceLogMngInfo;
extern TraceLogWinState_t   smTraceLogWinState;

/**
    @brief  Window status accessor
    
    @details
            - GetWinRecordingState() returns recording window by bitmap
            - GetWinProgrammingState() returns programming window by bitmap

    @param[in]  slotId: slot Id

    @retern State of Window.
**/
void TraceLogPub_OneTimeInit (void);
uint32_t GetWinRecordingState(uint32_t slotId);
uint32_t GetWinProgrammingState(uint32_t slotId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
