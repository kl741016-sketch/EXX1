/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file TraceLogRecord.h
*
* <Header files of TraceLogRecord>
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "FwConfig.h"
#include "ErrorCodes.h"
#include "TraceLogId.h"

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

#define TRACELOG_CORE_NUM               (4)
#define TRACELOG_SLOT0_CPU_BIT_ENABLE   (0x03FF)        /** One CPU assigns one bit. eg: (clust=1, core=2)=>0x0040 */
#define TRACELOG_SLOT1_CPU_BIT_ENABLE   (0x03FF)
#define TRACELOG_CPU_BIT                (1u << (_CLUSTER_ * TRACELOG_CORE_NUM + _CORE_))
#if ((TRACELOG_SLOT0_ENABLE == true) || (TRACELOG_SLOT1_ENABLE == true))
    #if (SPOR_TEST)
        #define TRACELOG_POR_ENABLE     (false)
    #else
        #define TRACELOG_POR_ENABLE     (true)
    #endif
    #define TRACELOG_SPOR_ENABLE        (true)
#else
    #define TRACELOG_POR_ENABLE         (false)
    #define TRACELOG_SPOR_ENABLE        (false)
#endif

#if (TRACELOG_SLOT0_ENABLE == TRUE && (TRACELOG_SLOT0_CPU_BIT_ENABLE & TRACELOG_CPU_BIT))
#define TRACELOG_RECORD_INFO(id, adr, sz)  TraceLog_Record(id, 0, sz, (uint8_t*)adr)
#else
#define TRACELOG_RECORD_INFO(id, adr, sz)
#endif

#if (TRACELOG_SLOT1_ENABLE == TRUE && (TRACELOG_SLOT1_CPU_BIT_ENABLE & TRACELOG_CPU_BIT))
#define TRACELOG_RECORD_ERROR(id, adr, sz)  TraceLog_Record(id, 1, sz, (uint8_t*)adr)
#else
#define TRACELOG_RECORD_ERROR(id, adr, sz)
#endif

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
extern uint32_t smTrCloseIpcFlag;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/**
    @brief  initialization of TraceLog.

    @details
            - Set up Window variables.

    @param[in]  void

    @return     void
**/
void TraceLogRecord_WindowAddrInitialSet(uint32_t initBootMode);

/**
    @brief  One-time initialization of TraceLog.

    @details
            - Set up Window variables.

    @param[in]  void

    @return     void
**/
void TraceLogRecord_OneTimeInit(void);

/**
    @brief  Copy source data to Window.

    @details
            - Call cpu is in charge of copy of source data.
            - If can not copy data, return error code.

    @param[in]  sourceDataId: Source data Index
    @param[in]  slotId:       Slot Index
    @param[in]  size:         Payload size of source data in Byte
    @param[in]  pSourceData:  Pointer to source data
    @retval  cEcNoError: Source data has copied to Active Window
    @retval  cEcBufferFull: Can not copy because of not enough buffer.
    @retval  cEcOutOfRange: Parameter is out of range
    @retval  cEcInProgress: Rejected by current status
**/
Error_t TraceLog_Record(uint16_t sourceDataId, uint8_t slotId, uint16_t size, uint8_t* pSourceData);

/**
    @brief  TraceLog state

    @details
            - TraceLog state is grobal variable thus user have to exclude this variable.

    @param[in]  none

    @retval TRACELOG_ST_PROGRAMMABLE
    @retval TRACELOG_ST_INACTIVE
    @retval TRACELOG_ST_READING_NAND
    @retval TRACELOG_ST_WINDOWPROGRAMMING
    @retval TRACELOG_ST_FLUSHING
    @retval TRACELOG_ST_SHUTTING
    @retval TRACELOG_ST_READING_DDR
**/
uint32_t TraceLog_GetState(void);

/**
    @brief  Check if Record() can carry out or not.

    @details
            - Check Tracelog state
            - If TraceLog state is DDR Reading, retuen false
            - Else, update CPU state to "recording".

    @param[in]  none

    @retval  true:  Enabe to record
    @retval  false: Disable to record
**/
Error_t StartRecord(uint32_t slotId, uint16_t size);
void    StopRecord(uint32_t slotId);
void TraceLogRecord_MediaUnexpectedError(void* pTraceLogInfo, uint32_t numberOfBytesInArray);
void TraceLogRecord_AdminModeFlush(void);
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
