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
* The TraceLog module header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MessageTypes.h"
#include "TraceLogPub.h"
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

#define TRACELOG_BLOCK_NUM_SLOT0    (8)
#define TRACELOG_BLOCK_NUM_SLOT1    (4)
#define TRACELOG_PAGE_NUM_PER_BLOCK (0x540 / 3)
/** @note : TRACELOG_PAGE_NUM_PER_BLOCK should be defined as (NAND_PAGES_PER_BLOCK / NAND_BITS_PER_CELL) */

#define TRACELOG_NAND_START_PAGE_ID     (0)
#define TRACELOG_NAND_PAGE_NUM          ((TRACELOG_BLOCK_NUM_SLOT0 + TRACELOG_BLOCK_NUM_SLOT1) * TRACELOG_PAGE_NUM_PER_BLOCK)
#define TRACELOG_DDR_START_PAGE_ID      (TRACELOG_NAND_START_PAGE_ID + TRACELOG_NAND_PAGE_NUM)
#define TRACELOG_DDR_PAGE_NUM           (TRACELOG_NUM_OF_CPU * TRACELOG_NUM_OF_WIN * TRACELOG_NUM_OF_SLOT)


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

/**
    @brief  One-time initialization of TraceLog.

    @details
            - Set up Window variables.

    @param[in]  void

    @return     void
**/
void TraceLog_OneTimeInit(uint32_t initBootMode);

/**
    @brief  Read TraceLog data from NAND and DDR
    
    @details
            - Read data in NAND to read buffer.
            - When the copy finished, pop message in caller function.
            - Copy data in windows to read buffer.
            - When the copy finished, pop message in caller function.
    @note
            - User have to parpare enough read buffer.
            - Read buffer must be consecutive.

    @param[in]  pMsg:           Request or Response message
    @param[in]  readBufAddr:    Pointer to Read Buffer
    @param[in]  startPageId:    Start Serial Page Id

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current state
**/
TraceLogRet_t TraceLog_EntryRead(const MsgTraceLog_t* pMsg);
TraceLogRet_t TraceLog_DoRead(const MsgReqCq_t* pMsg);
Error_t TraceLog_ReadNAND(uint32_t readBufAddr, uint32_t pageId);
Error_t TraceLog_ReadDDR(uint32_t readBufAddr, uint32_t startPageId, uint32_t readPageNum);

/**
    @brief  Program Window to NAND
    
    @details
            - If window has data, program the date.
            - If window does not have data, pop message in caller function.

    @param[in]  pMsg    Request or Response message
    @param[in]  cpuId   CPU Id
    @param[in]  slotId  Slot Id

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current status
**/
TraceLogRet_t TraceLog_EntryProgramWindow(const MsgTraceLog_t* pMsg);
TraceLogRet_t TraceLog_DoProgramWindow(const MsgReqCq_t* pMsg);
Error_t TraceLog_ProgramWindow(uint32_t cpuId, uint32_t slotId);


/**
    @brief  Program all Windows to NAND
    
    @details
            - Check if a window has data or not.
            - If window has data, program the date.
            - If all window does not have data, pop message in caller function.

    @param[in]  pMsg    Request or Response message

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current status
**/
TraceLogRet_t TraceLog_EntryFlush(const MsgTraceLog_t* pMsg);
TraceLogRet_t TraceLog_DoFlush(const MsgReqCq_t* pMsg);

/**
    @brief  Program all Windows to NAND and transit to Inactive state
    
    @details
            - See TraceLog_EntryFlush/TraceLog_DoFlush()
            - If all window does not have data, transit to Inactive state.

    @param[in]  pMsg    Request or Response message

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current status
**/
TraceLogRet_t TraceLog_EntryShutDown(const MsgTraceLog_t* pMsg);
TraceLogRet_t TraceLog_DoShutDown(const MsgReqCq_t* pMsg);

/**
    @brief  Program all Windows to NAND duaing Inactive and transit to Programmable state
    
    @details
            - During Inactive state, TraceLog does not program but accepts TrceLog_Record()
            - Activate Command programs stored data during Inactive State.
            - If all window does not have data, transit to Programmable state.

    @param[in]  pMsg    Request or Response message

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current status
**/
TraceLogRet_t TraceLog_EntryActive(const MsgTraceLog_t* pMsg);
TraceLogRet_t TraceLog_DoActive(const MsgReqCq_t* pMsg);

/**
    @brief  ExitErase TraceLog
    @details TraceLog_ExitErase() notifies result of Erase request.
    @param[in]  pMsg: Pointer to response of Erase request

    @retval cEcNoError:
**/
TraceLogRet_t TraceLog_ExitErase(const MsgReqCq_t* pMsg);
DRAM_CODE void TraceLogBlock_ClearTraceLog(void);
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
