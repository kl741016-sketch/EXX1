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
* <Header files of MctpCmdList.c >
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
#include "HalNvmeMi.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

#define MCTPCMD_MAX_JOB_NUM           (32)
#define RECEIVE_DONE_OFFSET           (3)

typedef enum
{
    MCTP_VDM_CMD_POOL_CP0,
    MCTP_VDM_CMD_POOL_MiCmd0,
    MCTP_VDM_CMD_POOL_CP1,
    MCTP_VDM_CMD_POOL_MiCmd1,
    MCTP_VDM_CMD_POOL_MCTP_CTRL,
    MCTP_VDM_CMD_POOL_REPLAY_CSI0,
    MCTP_VDM_CMD_POOL_REPLAY_CSI1,
    MCTP_VDM_CMD_POOL_RECEIVE,

    MCTP_CMD_POOL_CNT,
    MCTP_SMBUS_CMD_POOL_CP0=MCTP_CMD_POOL_CNT,
    MCTP_SMBUS_CMD_POOL_MiCmd0,
    MCTP_SMBUS_CMD_POOL_CP1,
    MCTP_SMBUS_CMD_POOL_MiCmd1,
    MCTP_SMBUS_CMD_POOL_MCTP_CTRL,
    MCTP_SMBUS_CMD_POOL_REPLAY_CSI0,
    MCTP_SMBUS_CMD_POOL_REPLAY_CSI1,
    MCTP_SMBUS_CMD_POOL_RECEIVE,

    // If need: Implement another pool for Pcie port1
    MCTP_CMD_POOL_IDLE,
    MCTP_CMD_POOL_COUNT
} MctpCmdPool_t;


/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    uint16_t length;
    union
    {
        uint8_t all;
        struct{
            uint8_t version:4;
            uint8_t reserve:4;
        }d;
    }hdrVer;
    uint8_t destEPID;
    uint8_t srcEPID;
    union
    {
        uint8_t all;
        struct{
            uint8_t tag:3;
            uint8_t to:1;        // tag owner
            uint8_t psn:2;       // packet sequence number
            uint8_t EOM:1;       // End of message flag
            uint8_t SOM:1;       // Start of message flag
        }d;
    }flag;
}PCIE_HEADER_s;

typedef struct _MctpCmdJob_t
{
    struct _MctpCmdJob_t*   next;
    struct _MctpCmdJob_t*   prev;
    union{
        MctpHdr_t   hdr;
        // PCIE_HEADER_s   phdr;
        // struct{
        //     uint8_t          opCode;
        //     uint8_t          phase;
        //     uint32_t         CmdPtr;     // in-band tunneling
        // }NvmeMI;
    };
    MctpMsgInfo_t mctpHdr;
    uint8_t dataPool;
    uint8_t EID;        // Endpoint ID, updated while MCTP set endpoint command
    uint8_t isMCTPctrl; // Type of message is 00h
    uint8_t MiMT;       // Type of Nvme-Mi message
    uint8_t CSI;        // If MiMT is 04h, record its command Slot
} MctpCmdJob_t;

/// @brief Core & Media Mctp jobs
typedef struct
{
    volatile uint32_t   jobIssueCnt;
    volatile uint32_t   jobDoneCnt;

    MctpCmdJob_t*           head[MCTP_CMD_POOL_COUNT];           // Mctp Job linked list head/tail pointer
    MctpCmdJob_t*           tail[MCTP_CMD_POOL_COUNT];           // Mctp Job linked list head/tail pointer
    volatile uint32_t   jobCnt[MCTP_CMD_POOL_COUNT];         // Mctp Job list count
} MctpCmdJobInfo_t;

extern MctpCmdJobInfo_t*    gMctpCmdJobInfo;
extern MctpCmdJob_t*        gMctpCmdJobBuf;

// Renaming & Move it to SIDS Section File
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
Error_t    MctpCmdList_OneTimeInit(InitBootMode_t initMode);

MctpCmdJob_t*  MctpCmd_PopJob(MctpCmdPool_t pool);
MctpCmdJob_t* MctpCmd_PopAssembledJob(MctpCmdPool_t pool);
void       MctpCmd_PushJob(MctpCmdPool_t pool, MctpCmdJob_t* pJob);
void       MctpCmd_PushJobToHead(MctpCmdPool_t pool, MctpCmdJob_t* pJob);

void       MctpCmd_DumpJobInfo(uint32_t level);
void       MctpCmd_DumpFclInfo(uint32_t level);
void       MctpCmd_JobInit(MctpCmdJob_t* pJob);
volatile uint32_t MctpCmdList_GetPoolCnt(MctpCmdPool_t pool);
MctpCmdJob_t* Mctp_CheckMsgTag(uint8_t tag, uint16_t cmdPoolIndex);
MctpCmdJob_t* MctpCmd_PeekHead(MctpCmdPool_t pool);
void       MctpCmd_SetEID(uint8_t EID);
