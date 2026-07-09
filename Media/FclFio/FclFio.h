// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file FclFio.h
*
* <Header files of Fclfio.c >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildPkg.h"
#include "HalTimer.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define FIO_MAX_LAA_PER_JOB           (4 * 2 * 3) // Should be au_num * plane Num * progUnit // by die
#define FIO_MAX_PAA_PER_JOB           (FIO_MAX_LAA_PER_JOB)
#define FIO_MAX_AUX_PER_JOB           (FIO_MAX_PAA_PER_JOB)

#define FIO_JOB_NUM                   (256)

#if (NPD_FEATURE_ENABLE)
#define NPD_FIO_JOB_NUM               (NPD_TOTAL_MAX_JOB_CNT) // 16
#else
#define NPD_FIO_JOB_NUM               (0)
#endif

#define FIO_MAX_JOB_NUM               (FIO_JOB_NUM + NPD_FIO_JOB_NUM)
#define FIO_PLP_JOB_RSVD              (16)

typedef enum
{
    FIO_JOB_POOL_FREE = 0,      // 0
    //--- break point -----------
    FIO_JOB_POOL_WAIT,          // 1
    FIO_JOB_POOL_URGENT,        // 2  -> for DSM insufficient urgent pool
    //--- break point -----------
    FIO_JOB_POOL_NPD_FREE,      // 3
    //--- break point -----------
    FIO_JOB_POOL_DONE,          // 4
    FIO_JOB_POOL_FREEZE,        // 5
    FIO_JOB_POOL_PARITY,        // 6
    //--- break point -----------
    FIO_JOB_POOL_WORKLOADLOG,   // 7 -> for work load log
    FIO_JOB_POOL_COUNT,         // 8
    FIO_JOB_POOL_NULL           // Illegal
} FioJobPool_t;

typedef enum
{
    FIO_CMD_1PLANE = 1,
    FIO_CMD_2PLANE = 2,
    FIO_CMD_4PLANE = 4,
    FIO_CMD_8PLANE = 8
}FioJobPlane_t;

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

typedef struct
{
    uint32_t            errMap[1];                //4B   |ERR_BMP_ENTRY_CNT=1
    Pma_t               vth[NAND_AUS_PER_PAGE];   //16B  |vth list pointer

    uint16_t            VTInfofid;                //2B   |vtjob to fiojob info
    uint8_t             maxRRCnt;                 //1B   |maximum read retry count
    uint8_t             planeCnt : 4;             //1B-1 |plane number
    uint8_t             PE3kIdx  : 4;             //1B-2 |PE 3k Idx
} FioRRData_t; ///4B align///

typedef struct _FioJob_t
{
//---------- Variable --------------------------- Default Value ------------ Description ------------------- Attributes
    FioReqHeader_t      reqHdr;                   // 8B message FIO Req header
    FioReqSq_t          sq;                       // 24B (RAID_DISABLE) or 32B (RAID_ENABLE)

    struct _FioJob_t*   next;                     //4B  |next pointer
    struct _FioJob_t*   prev;                     //4B  |prev pointer

    uint32_t            error;                    //4B  |error code
    uint16_t            fid;                      //2B  |fio job id
    uint16_t            pool;                     //2B  |fio job pool

    FioRRData_t*        pRRData;                  //4B  |read retry data
    uint16_t            fclIdx;                   //2B
    uint8_t             drrDomainIdx;             //1B
    uint8_t             xordonecnt;
} FioJob_t;
COMPILE_ASSERT((sizeof(FioJob_t) == 56), "56 bytes only");

/// @brief Core & Media fio jobs
typedef struct
{
    uint32_t   jobIssueCnt;
    uint32_t   jobDoneCnt;

    //volatile uint32_t   fillupJobCnt;                       // for PLP check fillup Job Complete
    //volatile uint32_t   jobFreezeCnt;

    //uint32_t            currTimeStamp;

    //Pma_t*              pDramPaa;
    //Aux_t*              pDramAux;

    FioJob_t*           head[FIO_JOB_POOL_COUNT];           // FIO Job linked list head/tail pointer
    FioJob_t*           tail[FIO_JOB_POOL_COUNT];           // FIO Job linked list head/tail pointer
    uint32_t            jobCnt[FIO_JOB_POOL_COUNT];         // FIO Job list count
} FioJobInfo_t;

extern FioJobInfo_t    *gFioJobInfo;
extern FioJob_t        *gFioJobBuf;

// Renaming & Move it to SIDS Section File
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
Error_t    Fio_OneTimeInit(void);

void       Fio_PopSpecificJob(FioJob_t* pJob, FioJobPool_t pool);
FioJob_t*  Fio_PopJob(FioJobPool_t pool);
void       Fio_PushJob(FioJobPool_t pool, FioJob_t* pJob);
void       FIO_PushJobToHead(FioJobPool_t pool, FioJob_t* pJob);

void       Fio_DumpJobInfo(uint32_t level);
void       Fio_DumpPlpFclInfo(void);
void       Fio_DumpFclInfo(uint32_t level);
ATTR_ALWAYS_INLINE void FIO_JobInit(FioJob_t* pJob);
