// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//
//! @file ProtocolProcessorIpc.c
//! @brief Source file for Host Protocol core(R8-1-Core0) IPC.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"

#include "MctpCmdList.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
MctpCmdJobInfo_t*    gMctpCmdJobInfo;
MctpCmdJob_t*        gMctpCmdJobBuf;
#if (_CLUSTER_ == _FE_CLUSTER_)
MctpCmdJobInfo_t     gIDSMctpCmdJobInfo;
MctpCmdJob_t         gIDSMctpCmdJobBuf[MCTPCMD_MAX_JOB_NUM];
#endif

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MctpCmdList_OneTimeInit(InitBootMode_t initMode)
{
    uint32_t idx;

    // Job Init
    #if (_CLUSTER_ == _EX_CLUSTER_)
    gMctpCmdJobInfo = DDR_AllocBuffer("gMctpCmdJobInfo", sizeof(MctpCmdJobInfo_t), 32);
    gMctpCmdJobBuf = DDR_AllocBuffer("gMctpCmdJobBuf", sizeof(MctpCmdJob_t) * MCTPCMD_MAX_JOB_NUM, 32);
    #else
    gMctpCmdJobInfo = &gIDSMctpCmdJobInfo;
    gMctpCmdJobBuf  = &gIDSMctpCmdJobBuf[0];
    #endif

    MEM_CLR(gMctpCmdJobInfo, ALIGN_CEIL(sizeof(MctpCmdJobInfo_t), 32));
    MEM_CLR(gMctpCmdJobBuf, ALIGN_CEIL(sizeof(MctpCmdJob_t) * MCTPCMD_MAX_JOB_NUM, 32));

    for (idx = 0; idx < MCTPCMD_MAX_JOB_NUM; idx++)
    {
        MctpCmdJob_t* pJob = &gMctpCmdJobBuf[idx];
        MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pJob);
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    Pop Mctp job from specific pool

    @param[in]  pool number
    @return     pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE MctpCmdJob_t* MctpCmd_PopJob(MctpCmdPool_t pool)
{
    MctpCmdJob_t* pJob;

    if (gMctpCmdJobInfo->jobCnt[pool] <= 0)
    {
        return NULL;
    }

    pJob = gMctpCmdJobInfo->head[pool];

    if (pJob == gMctpCmdJobInfo->tail[pool])
    {
        gMctpCmdJobInfo->head[pool] = gMctpCmdJobInfo->tail[pool] = NULL;
    }
    else
    {
        gMctpCmdJobInfo->head[pool] = pJob->next;
        pJob->next->prev    = NULL;
    }

    pJob->next = pJob->prev = NULL;

    gMctpCmdJobInfo->jobCnt[pool]--;

    return pJob;
}

//-----------------------------------------------------------------------------
/**
    Pop Mctp job which is assembled from specific pool

    @param[in]  pool number
    @return     pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE MctpCmdJob_t* MctpCmd_PopAssembledJob(MctpCmdPool_t pool)
{
    MctpCmdJob_t* pJob = NULL;
    uint32_t poolCnt = MctpCmdList_GetPoolCnt(pool);

    ASSERT(gMctpCmdJobInfo->jobCnt[pool]);

    pJob = gMctpCmdJobInfo->head[pool];
    while(poolCnt--)
    {
        pJob = MctpCmd_PeekHead(pool);

        if (pJob->hdr.b.som == TRUE && pJob->hdr.b.eom == TRUE)
        {
            pJob = MctpCmd_PopJob(pool);
            return pJob;
        }
        else
        {
            pJob = MctpCmd_PopJob(pool);
            MctpCmd_PushJob(pool, pJob);
        }
    }
    return NULL;
}

//-----------------------------------------------------------------------------
/**
    Push Mctp job into specific pool

    @param[in]  pool number
    @param[in]  pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MctpCmd_PushJob(MctpCmdPool_t pool, MctpCmdJob_t* pJob)
{
    if (gMctpCmdJobInfo->tail[pool] == NULL)
    {
        gMctpCmdJobInfo->head[pool] = gMctpCmdJobInfo->tail[pool] = pJob;
    }
    else
    {
        gMctpCmdJobInfo->tail[pool]->next = pJob;
        pJob->prev                    = gMctpCmdJobInfo->tail[pool];
        gMctpCmdJobInfo->tail[pool]       = pJob;
    }

    gMctpCmdJobInfo->jobCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    Get the job count of pool

    @param[in]  pool number
    @return     job count
**/
//-----------------------------------------------------------------------------
DRAM_CODE volatile uint32_t MctpCmdList_GetPoolCnt(MctpCmdPool_t pool)
{
    return gMctpCmdJobInfo->jobCnt[pool];
}

//-----------------------------------------------------------------------------
/**
    Check MCTP message tag from each pool

    @param[in]  tag MCTP message tag
    @return     pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE MctpCmdJob_t* Mctp_CheckMsgTag(uint8_t tag, uint16_t cmdPoolIndex)
{
    MctpCmdJob_t* pJob;
    uint32_t poolCnt = MctpCmdList_GetPoolCnt(MCTP_VDM_CMD_POOL_RECEIVE+cmdPoolIndex);
    while(poolCnt--)
    {
        pJob = MctpCmd_PeekHead(MCTP_VDM_CMD_POOL_RECEIVE+cmdPoolIndex);

        if (pJob->hdr.b.msgTag == tag)
        {
            return pJob;
        }
        else
        {
            pJob = MctpCmd_PopJob(MCTP_VDM_CMD_POOL_RECEIVE+cmdPoolIndex);
            MctpCmd_PushJob(MCTP_VDM_CMD_POOL_RECEIVE+cmdPoolIndex, pJob);
        }
    }
    return NULL;
}

//-----------------------------------------------------------------------------
/**
    Peek head node information

    @param[in]  pool number
    @return     head pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE MctpCmdJob_t* MctpCmd_PeekHead(MctpCmdPool_t pool)
{
    return     gMctpCmdJobInfo->head[pool];
}

//-----------------------------------------------------------------------------
/**
    Set EID after receive MCTP control Set EID command

**/
//-----------------------------------------------------------------------------
DRAM_CODE void MctpCmd_SetEID(uint8_t EID)
{
    MctpCmdJob_t* pJob = NULL;
    uint32_t idx = 0;
    uint32_t FreePoolCnt = MctpCmdList_GetPoolCnt(MCTP_CMD_POOL_IDLE);

    for (idx = 0; idx < FreePoolCnt; idx++)
    {
        pJob = MctpCmd_PopJob(MCTP_CMD_POOL_IDLE);
        pJob->EID = EID;
        MctpCmd_PushJob(MCTP_CMD_POOL_IDLE, pJob);
    }
}
