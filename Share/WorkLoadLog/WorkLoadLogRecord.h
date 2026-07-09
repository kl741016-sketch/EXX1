/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Include files                                                        *
*                                                                                  *
***********************************************************************************/
#include "SysInfoTypes.h"
#include "WorkLoadLog.h"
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
extern uint8_t gWllHostMsgCnt;
extern uint8_t gWllDataMsgCnt;
extern uint8_t gWllBufMsgCnt;
extern uint8_t gWllLutMsgCnt;
extern uint8_t gWllMediaMsgCnt;
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void WorkLoadLogRecord_OneTimeInit (void);
void WorkLoadLogRecord_IrqHandler  (uint32_t irqId);
void WorkLoadLogRecord_SaveEntry   (uint32_t offset);


