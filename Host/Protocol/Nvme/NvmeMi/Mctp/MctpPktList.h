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
* @file MctpCmdList.h
*
* <Header files of MctpPktList.c >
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
#include "Mctp.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

#define MCTPPKT_MAX_JOB_NUM               (512)

typedef enum
{
    MCTP_PKT_POOL_FREE = 0,
    MCTP_PKT_POOL_1,
    MCTP_PKT_POOL_2,
    MCTP_PKT_POOL_3,
    MCTP_PKT_POOL_4,
    MCTP_PKT_POOL_5,
    MCTP_PKT_POOL_6,
    MCTP_PKT_POOL_7,
    MCTP_PKT_POOL_8,
    MCTP_PKT_POOL_COUNT
} MctpPktJobPool_t;


/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    void    *pBuf;
    uint32_t size;
} MctpBuff_t;

typedef struct _MctpPktJob_t
{
    struct _MctpPktJob_t*   next;

    MctpBuff_t   pktInfo;
} MctpPktJob_t;

/// @brief Core & Media Mctp jobs
typedef struct
{
    volatile uint32_t   jobIssueCnt;
    volatile uint32_t   jobDoneCnt;

    MctpPktJob_t*           head[MCTP_PKT_POOL_COUNT];           // Mctp Job linked list head/tail pointer
    MctpPktJob_t*           tail[MCTP_PKT_POOL_COUNT];           // Mctp Job linked list head/tail pointer
    volatile uint32_t   jobCnt[MCTP_PKT_POOL_COUNT];         // Mctp Job list count
} MctpPktJobInfo_t;

extern MctpPktJobInfo_t*    gVdmMctpPktJobInfo;
extern MctpPktJob_t         gVdmMctpPktJobBuf[MCTPPKT_MAX_JOB_NUM];
extern MctpPktJobInfo_t*    gSmbMctpPktJobInfo;
extern MctpPktJob_t         gSmbMctpPktJobBuf[MCTPPKT_MAX_JOB_NUM];

// Renaming & Move it to SIDS Section File
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
Error_t    MctpPktList_OneTimeInit(InitBootMode_t initMode);

MctpPktJob_t*  MctpPkt_PopJob(MctpPktJobPool_t pool, uint8_t portType);
void MctpPkt_PushJob(MctpPktJobPool_t pool, MctpPktJob_t* pJob, uint8_t portType);
volatile uint32_t MctpPktList_GetPoolCnt(MctpPktJobPool_t pool, uint8_t portType);
volatile uint32_t MctpPktList_GetSize(MctpPktJobPool_t pool, uint8_t portType);
