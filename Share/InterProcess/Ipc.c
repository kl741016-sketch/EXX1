//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file Ipc.c
*
* The IPC Queue module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#if _CLUSTER_ == 2
    MODULE_SECTION_IDS
#endif
#include "SysTypes.h"
#include "MemoryMapShared.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "HalIpcc.h"
#include "HalTimer.h"
#include "Debug.h"
#include "Cpu.h"
#include "MrvlGen.h"

#include "Ipc.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static Error_t CheckQueueMapping(void);
static void DumpMapping(void);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DATA_SECTION_IPCCQ_BMP uint32_t ipccQueueBmp[IPCCQ_BMP_SIZE / 4] = {0};
// DATA_SECTION_IPCCQ_INIT_DONE_BMP uint32_t gIpccQueueInitDone[IPCCQ_INIT_DONE_BMP_SIZE / 4] = {0xFFFFFFFF};
DATA_SECTION_IPCCQ_INIT_DONE_BMP uint32_t gIpccQueueInitDone[IPCCQ_INIT_DONE_BMP_SIZE / 4] = {0};
/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  One-time initialization routine of IPC Queue.

    @details
            - Disable IPC engines before set up IPC queue.
            - Reset write and read pointer of all the IPC queues.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_OneTimeInit(void)
{
    bool     bTimeout = FALSE;
    Error_t  error;
    uint32_t cpuId;

    Mrvl_WaitUntil(((error = CheckQueueMapping()) != cEcInProgress), 5 * 1000 * 1000, &bTimeout);

    if (bTimeout || error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogError,("IPC queue conflicted | error|%X TO|%d\n", error, bTimeout));
        DumpMapping();
    }

    for (cpuId = 0; cpuId < 10; cpuId++)
    {
        if (gIpccQueueInitDone[cpuId] == 1)
        {
            HalIpcc_EnableIrq((cpuId / 4), (cpuId % 4), IPCC_IRQ_CMDCOMPTLT);
        }
    }

    HalIpcc_Enable(TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief  Get IPC queue location.

    @param[in]  void

    @return     IpccQueueLocation_t index of the location
**/
//-----------------------------------------------------------------------------
IpccQueueLocation_t Ipc_GetLocation(void)
{
    ClusterId_t clusterId = HalCpu_GetClusterId();
    CoreId_t coreId = HalCpu_GetCoreId();

    return ((IpccQueueLocation_t)(clusterId * 4 + coreId));
}

//-----------------------------------------------------------------------------
/**
    @brief  update IPC Queue bitmap.

    @param[in]  qType                   Queue type
    @param[in]  qId                     Queue ID

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_SetQueueBmp(IpccQueueType_t qType, uint32_t qId)
{
    uint32_t coreIndex;

    /// Calculate the bit map offset of each core.
    coreIndex = (HalCpu_GetClusterId() * 4) + HalCpu_GetCoreId();

    HalCpu_FlushPipeline();
    if (qType == cIpccProducerQueue)
    {
        BA_SET_U32_L2M(&ipccQueueBmp[(IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex], qId);
    }
    else if (qType == cIpccConsumerQueue)
    {
        BA_SET_U32_L2M(&ipccQueueBmp[((IPCCQ_BMP_SIZE_PER_CORE / 4) / 2) + (IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex], qId);
    }
    HalCpu_FlushPipeline();
}

//-----------------------------------------------------------------------------
/**
    @brief  Set IPC Queue initialization done bitmap.
    1 DW per core, totally 10 DWs for 8*R8, 2*M7, the dedicated DW is set to 1h
    when the core complete its IPCC queue initialization.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Ipc_SetQueueInitDoneBmp()
{
    //HalCpu_FlushPipeline();
    uint32_t coreIndex = (HalCpu_GetClusterId() * 4) + HalCpu_GetCoreId();
    BIT_SET(gIpccQueueInitDone[coreIndex], BIT(0));
    D_PRINTF("[IPCC] C%dC%d init done\n", HalCpu_GetClusterId(), HalCpu_GetCoreId());
    //HalCpu_FlushPipeline();
}

//-----------------------------------------------------------------------------
/**
    @brief  Set IPC Queue initialization done bitmap.
    1 DW per core, totally 10 DWs for 8*R8, 2*M7, the dedicated DW is set to 1h
    when the core complete its IPCC queue initialization.

    @param[in]  qInfo               Queue Info
    @param[in]  queueMgr            Queue Manger for local

    @return     void
**/
//-----------------------------------------------------------------------------
void SetupIpccQueue(const IpccQueueInfo_t* qInfo, IpccQueueMgr_t* queueMgr)
{
    HalFwQueueMgr64B_t* pQueueBuf;
    Error_t error;
    uint32_t localId;

    pQueueBuf = (HalFwQueueMgr64B_t*)MEM_AllocDtcm(sizeof(HalFwQueueMgr64B_t) + qInfo->qSize, IPCC_QUEUE_ALIGN);
    ASSERT(pQueueBuf != NULL);

    // Debug_Log(cLogCommon, cLogInfo,("CPU|%u IPCC init %s hwQid=%X ADDR=%X qSize=%X\n", _CPU_FUNC_, (qInfo->qType == cIpccProducerQueue) ? "SQ":"CQ", qInfo->qId, pQueueBuf, qInfo->qSize));

    MEM_CLR(pQueueBuf, sizeof(HalFwQueueMgr64B_t) + qInfo->qSize);

    if (qInfo->qType == cIpccProducerQueue)
    {
        localId = queueMgr->sqCnt;
        queueMgr->sqMgr[localId] = pQueueBuf;

        queueMgr->sqCnt++;
    }
    else if (qInfo->qType == cIpccConsumerQueue)
    {
        localId = queueMgr->cqCnt;
        queueMgr->cqMgr[localId] = pQueueBuf;

        queueMgr->cqCnt++;
    }

    error = HalIpcc_InitQueue(*qInfo, pQueueBuf);

    if (error == cEcNoError)
    {
        Ipc_SetQueueBmp(qInfo->qType, qInfo->qId);
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo,("IPC init hwQid=%X EC=%X\n", qInfo->qId, error));
        ASSERT(FALSE);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
Error_t CheckQueueMapping(void)
{
    HalCpu_InsertDataSynchronizationBarrier();

    // FrontEnd
    uint32_t cpuId;

    for (cpuId = 0; cpuId < (_FE_CLUSTER_ * 4 + _BE_CLUSTER_ * 4 + 2); cpuId++)
    {
        if (((1 << cpuId) & CPU_ENABLE_MASK) && gIpccQueueInitDone[cpuId] != 1)
        {
            // Debug_Log(cLogCommon, cLogAllLevels,("----&gIpccQueueInitDone[%d]=%X, value=%X\n", cpuId, &gIpccQueueInitDone[cpuId], gIpccQueueInitDone[cpuId]));
            return cEcInProgress;
        }
    }

    /// This method is incorrect (SQ and CQ bitmap is different in same cpu)

    // uint32_t scqBmp[IPCCQ_BMP_SIZE_PER_CORE / 4];
    // uint32_t i;
    // //Overall: check if the paring of the queues are correct
    // for (i = 0; i < IPCCQ_BMP_SIZE_PER_CORE / 4; i++)
    // {
    //     uint32_t bitmap = ipccQueueBmp[i];
    //     uint32_t coreIndex = 1;
    //     while (coreIndex < 10)
    //     {
    //         if ((bitmap & ipccQueueBmp[(IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex + i]) != 0)
    //         {
    //             //Debug_Log(cLogCommon, cLogError,("Error: Bitmap mis-match-1 ipccQueueBmp[%d] = %X conflict!\n", coreIndex, ipccQueueBmp[(IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex + i]));
    //             Debug_Log(cLogCommon, cLogAllLevels,("Error: Bitmap mis-match-1 ipccQueueBmp[%d] = %X conflict!\n", coreIndex, ipccQueueBmp[(IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex + i]));
    //             return cEcError;
    //         }

    //         bitmap |= ipccQueueBmp[(IPCCQ_BMP_SIZE_PER_CORE / 4) * coreIndex + i];
    //         coreIndex++;
    //     }

    //     scqBmp[i] = bitmap;
    // }

    // for (i = 0; i < IPCCQ_BMP_SIZE_PER_CORE / 8; i++)
    // {
    //     if (scqBmp[i] != scqBmp[IPCCQ_BMP_SIZE_PER_CORE / 8 + i])
    //     {
    //         //Debug_Log(cLogCommon, cLogError,("Error! Bitmap mis-match-2 dw%d, SQ Bitmap =0x%X, CQ Bitmap=0x%X\n", i, scqBmp[i], scqBmp[IPCCQ_BMP_SIZE_PER_CORE / 8 + i]));
    //         Debug_Log(cLogCommon, cLogAllLevels,("Error! Bitmap mis-match-2 dw%d, SQ Bitmap =0x%X, CQ Bitmap=0x%X\n", i, scqBmp[i], scqBmp[IPCCQ_BMP_SIZE_PER_CORE / 8 + i]));
    //         return cEcError;
    //     }
    // }

    return cEcNoError;
}

void DumpMapping(void)
{
    uint32_t idx;

    Debug_Log(cLogCommon, cLogInfo,("--------------IPC Bitmap Dump Start-----------------\n"));
    Debug_Log(cLogCommon, cLogInfo,("IPC queue init done flag:\n"));
    Debug_DumpMemU32((uint32_t)gIpccQueueInitDone, IPCCQ_INIT_DONE_BMP_SIZE);

    for (idx = 0; idx < 10; idx++)
    {
        Debug_Log(cLogCommon, cLogInfo,("IPC SQ Bitmap Core %d:\n", idx));
        Debug_DumpMemU32((uint32_t)&ipccQueueBmp[idx * (IPCCQ_BMP_SIZE_PER_CORE / 4)], IPCCQ_BMP_SIZE_PER_CORE / 8);
    }

    for (idx = 0; idx < 10; idx++)
    {
        Debug_Log(cLogCommon, cLogInfo,("IPC CQ Bitmap Core %d:\n", idx));
        Debug_DumpMemU32((uint32_t)&ipccQueueBmp[idx * (IPCCQ_BMP_SIZE_PER_CORE / 4) + (IPCCQ_BMP_SIZE_PER_CORE / 8)], IPCCQ_BMP_SIZE_PER_CORE / 8);
    }

    Debug_Log(cLogCommon, cLogInfo,("--------------IPC Bitmap Dump Done-----------------\n"));
}
