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
#include "WorkLoadLogRecord.h"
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
typedef struct 
{
    uint32_t entryCnt;
    uint8_t  retry:    1;
    uint8_t  offset:   2;
    uint8_t  checkCnt: 4;
    uint8_t  rsvd:     2;

}WLLMainInfo_t;

extern WLLMainInfo_t gWLLMainInfo;
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void WorkLoadLogMain_CheckRecordBitmap (void);
void WorkLoadLogMain_PurgeMpPreformat  (void);
void WorkLoadLogMain_OneTimeInit       (uint32_t initBootMode);
void WorkLoadLogMain_StopTimer         (void);
void WorkLoadLogMain_Trigger           (void);
void WorkLoadLogMain_SetIntervalTime   (uint32_t time);


