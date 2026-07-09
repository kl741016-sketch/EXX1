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

#include "MctpPktList.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
MctpPktJobInfo_t*    gVdmMctpPktJobInfo;
MctpPktJob_t         gVdmMctpPktJobBuf[MCTPPKT_MAX_JOB_NUM];
MctpPktJobInfo_t*    gSmbMctpPktJobInfo;
MctpPktJob_t         gSmbMctpPktJobBuf[MCTPPKT_MAX_JOB_NUM];
#if (_CLUSTER_ == _FE_CLUSTER_)
MctpPktJobInfo_t     gLoaderMctpJobInfo;
#endif

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
DRAM_CODE Error_t MctpPktList_OneTimeInit(InitBootMode_t initMode)
{
    uint32_t idx = 0;

    // Job Init
    #if (_CLUSTER_ == _EX_CLUSTER_)
    gVdmMctpPktJobInfo = DDR_AllocBuffer("gVdmMctpPktJobInfo", sizeof(MctpPktJobInfo_t), 4);
    gSmbMctpPktJobInfo = DDR_AllocBuffer("gSmbMctpPktJobInfo", sizeof(MctpPktJobInfo_t), 4);
    #else
    gSmbMctpPktJobInfo = &gLoaderMctpJobInfo;
    #endif

    #if (_CLUSTER_ == _EX_CLUSTER_)
    MEM_CLR(gVdmMctpPktJobInfo, ALIGN_CEIL(sizeof(MctpPktJobInfo_t), 4));
    MEM_CLR(gVdmMctpPktJobBuf,  sizeof(MctpPktJob_t) * MCTPPKT_MAX_JOB_NUM);

    for (idx = 0; idx < MCTPPKT_MAX_JOB_NUM; idx++)
    {
        MctpPktJob_t* pJob = &gVdmMctpPktJobBuf[idx];
        MctpPkt_PushJob(MCTP_PKT_POOL_FREE, pJob, cPcieVdm);
    }
    #endif

    MEM_CLR(gSmbMctpPktJobInfo, ALIGN_CEIL(sizeof(MctpPktJobInfo_t), 4));
    MEM_CLR(gSmbMctpPktJobBuf,  sizeof(MctpPktJob_t) * MCTPPKT_MAX_JOB_NUM);

    for (idx = 0; idx < MCTPPKT_MAX_JOB_NUM; idx++)
    {
        MctpPktJob_t* pJob = &gSmbMctpPktJobBuf[idx];
        MctpPkt_PushJob(MCTP_PKT_POOL_FREE, pJob, cSmbus);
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
DRAM_CODE MctpPktJob_t* MctpPkt_PopJob(MctpPktJobPool_t pool, uint8_t portType)
{
    MctpPktJob_t* pJob = NULL;
    switch (portType)
    {
    case cPcieVdm:
        ASSERT(gVdmMctpPktJobInfo->jobCnt[pool]);
        pJob = gVdmMctpPktJobInfo->head[pool];

        if (pJob == gVdmMctpPktJobInfo->tail[pool])
        {
            gVdmMctpPktJobInfo->head[pool] = gVdmMctpPktJobInfo->tail[pool] = NULL;
        }
        else
        {
            gVdmMctpPktJobInfo->head[pool] = pJob->next;
        }

        pJob->next = NULL;
        gVdmMctpPktJobInfo->jobCnt[pool]--;

        break;
    case cSmbus:
        ASSERT(gSmbMctpPktJobInfo->jobCnt[pool]);
        pJob = gSmbMctpPktJobInfo->head[pool];

        if (pJob == gSmbMctpPktJobInfo->tail[pool])
        {
            gSmbMctpPktJobInfo->head[pool] = gSmbMctpPktJobInfo->tail[pool] = NULL;
        }
        else
        {
            gSmbMctpPktJobInfo->head[pool] = pJob->next;
        }

        pJob->next = NULL;
        gSmbMctpPktJobInfo->jobCnt[pool]--;

        break;
    default:
        ASSERT(0);
        break;
    }
    return pJob;
}

//-----------------------------------------------------------------------------
/**
    Push Mctp job into specific pool

    @param[in]  pool number
    @param[in]  pJob
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MctpPkt_PushJob(MctpPktJobPool_t pool, MctpPktJob_t* pJob, uint8_t portType)
{
    // D_PRINTF("[PktPool_%d_%d]: %d\n", portType, pool, MctpPktList_GetPoolCnt(pool, portType));
    switch (portType)
    {
    case cPcieVdm:
        if (gVdmMctpPktJobInfo->tail[pool] == NULL)
        {
            gVdmMctpPktJobInfo->head[pool] = gVdmMctpPktJobInfo->tail[pool] = pJob;
        }
        else
        {
            gVdmMctpPktJobInfo->tail[pool]->next = pJob;
            gVdmMctpPktJobInfo->tail[pool]       = pJob;
        }

        gVdmMctpPktJobInfo->jobCnt[pool]++;
        break;
    case cSmbus:
        if (gSmbMctpPktJobInfo->tail[pool] == NULL)
        {
            gSmbMctpPktJobInfo->head[pool] = gSmbMctpPktJobInfo->tail[pool] = pJob;
        }
        else
        {
            gSmbMctpPktJobInfo->tail[pool]->next = pJob;
            gSmbMctpPktJobInfo->tail[pool]       = pJob;
        }

        gSmbMctpPktJobInfo->jobCnt[pool]++;
        break;

    default:
        ASSERT(0);
        break;
    }
}

//-----------------------------------------------------------------------------
/**
    Get the job count of pool

    @param[in]  pool number
    @return     job count
**/
//-----------------------------------------------------------------------------
DRAM_CODE volatile uint32_t MctpPktList_GetPoolCnt(MctpPktJobPool_t pool, uint8_t portType)
{
    switch (portType)
    {
    case cPcieVdm:
        return gVdmMctpPktJobInfo->jobCnt[pool];
        break;
    case cSmbus:
        return gSmbMctpPktJobInfo->jobCnt[pool];
        break;

    default:
        ASSERT(0);
        break;
    }
    return 0;
}

//-----------------------------------------------------------------------------
/**
    Get the packet size of job

    @param[in]  pool number
    @return     packet size
**/
//-----------------------------------------------------------------------------
DRAM_CODE volatile uint32_t MctpPktList_GetSize(MctpPktJobPool_t pool, uint8_t portType)
{
    switch (portType)
    {
    case cPcieVdm:
        return gVdmMctpPktJobInfo->head[pool]->pktInfo.size;
        break;
    case cSmbus:
        return gSmbMctpPktJobInfo->head[pool]->pktInfo.size;
        break;

    default:
        ASSERT(0);
        break;
    }
    return 0;
}