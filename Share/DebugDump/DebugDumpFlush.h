/*
•	**********************************************************
•	(c) Copyright Kioxia Corporation 2023 All Rights Reserved.
•	Confidential.
•	**********************************************************
*/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysInfo.h"
#include "DebugDumpMain.h"

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
//Full dump status
#define FD_S_IDLE                           (0x00)
#define FD_S_WRITE_FAIL                     (B_0)
#define FD_S_ERASE_FAIL                     (B_1)

//Full dump NAND Info
#define FD_NAND_BAD_BLOCK                   (TRUE)
#define FD_INFO_SIZE                        (sizeof(FullDumpNandInfo_t) + (sizeof(tSI_PARTITION) * SI_PARTITION_FULLDUMP_COUNT) + SI_PARTITION_FULLDUMP_COUNT)
#define FD_INFO_OFFSET                      ((uint32_t)(&MINIDUMP->fullDumpInfo.all) - (uint32_t)MINIDUMP)

#define FD_ONE_JOB_SIZE                     (0x4000) //16 KB
#define FD_TOTAL_JOB                        (HW_DDR_FULLDUMP_SIZE / FD_ONE_JOB_SIZE)
#define FD_TELEMETRY_READ_JOB               (9)
#define FD_JOB_LIMIT                        (8)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    uint8_t     badBlock[SI_PARTITION_FULLDUMP_COUNT];
    
    // R/W handle
    uint32_t    maxStepCnt;
    uint32_t    dataStep;
    uint32_t    doneJob;
    uint32_t    doneBlkIdx;
    uint32_t    doneBlkCnt;
    uint32_t    donePage;

    // nand flash idx
    Paa_t       endPaa;
    uint8_t     endBlkIdx;
    uint8_t     badBlockCnt;

    // Erase
    uint8_t     eraseFailCnt;
    uint8_t     eraseFlow;
    uint8_t     eraseDone;
    uint8_t     eraseBlock;

    uint8_t     status;
    
}FullDumpInfo_t;

extern FullDumpInfo_t gFullDumpInfo;
/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
void DebugDumpFlush_DumpInfo         (void);
void DebugDumpFlush_EraseDump        (void);
void DebugDumpFlush_OneTimeInit      (void);
void DebugDumpFlush_RecordNandInfo   (void);
bool DebugDumpFlush_CheckLoaderFlush (void);
void DebugDumpFlush_ProcData         (FullDumpNandMode_t mode, uint64_t bufAddr, uint32_t offset);