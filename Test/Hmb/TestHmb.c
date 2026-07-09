// =================================================================================
//
// Copyright (C) 2013 Marvell Semiconductor, Inc.
// All rights reserved.
//
// This file contains information that is confidential and proprietary to Marvell
// Semiconductor, Inc. Commercial use of this code is subject to licensing terms
// and is permitted only on semiconductor devices manufactured by or on behalf of
// Marvell Semiconductor, Inc or its affiliates. Distribution subject to written
// consent from Marvell Semiconductor, Inc.
//
// =================================================================================
// = C O M P A N Y P R O P R I E T A R Y M A T E R I A L =
// =================================================================================
/*******************************************************************************//**
*
* @file NvmeHmb.c
*
* <NVMe controller handling code>
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#if (HOST_NVME_FEATURE_HMB == FEATURE_SUPPORTED)
#include "ModuleSectionNormal.h"
#include "MemIo.h"
#include "RegNvmeDataMngr.h"
#include "RegNvmeController.h"
#include "ErrorCodes.h"
#include "HalTimer.h"
#include "HalNvmeHmb.h"
#include "HalNvmeHmbDma.h"
#include "HalDebug.h"
#include "RegNvmeSramData.h"
#include "HalNvmeXfer.h"
#include "RegNvmeCentCtrl.h"
#include "MemAlloc.h"
#include "HalCpu.h"
#include "MessageTypes.h"

#include "ShareContext.h"

/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/
typedef struct
{
    uint32_t RequestIdMap[cNumberofHmbAccessDir];//map 0 for read; map 1 for write
}HmbCpuReadWriteCommandMap_t;

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/
HmbCpuReadWriteCommandMap_t gValidMap[cNumberOfCpus];
const uint8_t cClusterId = (_CLUSTER_);
/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/
void TestNvmeHmb_OneTimeinit(void)
{
    uint32_t i, j;

    for (i = 0; i < cNumberOfCpus; i++)
    {
        for (j = 0; j < 2; j++) {
            gValidMap[i].RequestIdMap[j] = 0xFF;
        }
    }
}

uint32_t GetRequestId(uint32_t *pRequestIdMap)
{
    ASSERT(NULL != pRequestIdMap);
    uint32_t requestId = cInvalidRequestId;

    if (*pRequestIdMap != 0)
    {
        requestId = 31 - __clz(*pRequestIdMap);
        *pRequestIdMap &= ~(BIT(requestId));
    }
    //Debug_Log(cLogHostNonRw, cLogInfo, ("%x %x.\n", *pRequestIdMap, requestId));
    return requestId;
}

void ReleaseRequestId(uint32_t *pRequestIdMap, uint32_t requestId)
{
    ASSERT(NULL != pRequestIdMap);
    *pRequestIdMap |= BIT(requestId);
}

uint32_t *GetCpuReadWriteReqIdMap(uint8_t clusterId, HmbAccessDirection_t dir)
{
    ASSERT(clusterId < 3);

    if (dir == cHmbAccessRead)
    {
        return &gValidMap[clusterId].RequestIdMap[0];
    }
    else
    {
        return &gValidMap[clusterId].RequestIdMap[1];
    }
}

//HMB CPU READ/WRITE command need add hmb command id base, slot id is 0 to 7
uint32_t NvmeHmb_CpuReadWriteGetReqId(HmbAccessDirection_t dir)
{
    uint32_t *pRequestIdMap = GetCpuReadWriteReqIdMap(cClusterId, dir);

    return GetRequestId(pRequestIdMap);
}

void NvmeHmb_CpuReadWriteReleaseReqId(HmbAccessDirection_t dir, uint32_t reqId)
{
    uint32_t *pReqIdmap = GetCpuReadWriteReqIdMap(cClusterId, dir);

    ReleaseRequestId(pReqIdmap, reqId);
}

void TestHmbCpuRead(uint32_t address, uint32_t *pData)
{
    uint32_t reqId;

    reqId = NvmeHmb_CpuReadWriteGetReqId(cHmbAccessRead);
    if (reqId == cInvalidRequestId)
    {
        Debug_Log(cLogHostNonRw, cLogError, ("Alloc slot for cpu access error(dir: read)(cpuid:0x%x).\n", _CLUSTER_));
        return;
    }

    HalNvme_HmbCpuDirectRead(address, pData, reqId);
    NvmeHmb_CpuReadWriteReleaseReqId(cHmbAccessRead, reqId);
}

void TestHmbCpuMultiRead(uint32_t startAddr, uint32_t *pReadBuf, uint32_t byteCount)
{
    HwTimerTick_t lastTick, elapsedTime;
    uint32_t i;

    lastTick = HalTimer_ReadTick();
    for (i = 0 ; i < byteCount / 4; i++)
    {
        TestHmbCpuRead(startAddr + i * 4, pReadBuf++);
    }
    elapsedTime = HalTimer_GetElapsedTimeUsec(lastTick);

    Debug_Log(cLogHostNonRw, cLogInfo, ("CPU%d read %dB elapsedTime = %dus.\n", _CLUSTER_, byteCount, elapsedTime));
}

void TestHmbCpuWrite(uint32_t address, uint32_t data)
{
    uint32_t reqId;

    reqId = NvmeHmb_CpuReadWriteGetReqId(cHmbAccessWrite);
    if (reqId == cInvalidRequestId)
    {
        Debug_Log(cLogHostNonRw, cLogError, ("Alloc slot for cpu access error(dir: write)(cpuid:0x%x).\n", (uint32_t)HalCpu_GetClusterId()));
        return;
    }
    HalNvme_HmbCpuDirectWrite(address, data, reqId);
    NvmeHmb_CpuReadWriteReleaseReqId(cHmbAccessWrite, reqId);

}

void TestHmbCpuMultiWrite(uint32_t startAddr, uint32_t* pWriteBuf, uint32_t byteCount)
{
    uint32_t i;

    HwTimerTick_t lastTick, elapsedTime;
    lastTick = HalTimer_ReadTick();

    for (i = 0 ; i < byteCount / 4; i++)
    {
        TestHmbCpuWrite(startAddr + i * 4, *pWriteBuf++);
    }
    elapsedTime = HalTimer_GetElapsedTimeUsec(lastTick);

    Debug_Log(cLogHostNonRw, cLogInfo, ("CPU%d write %dB elapsedTime = %dus.\n", _CLUSTER_, byteCount, elapsedTime));
}

void TestCpuMultiReadWrite(HmbAccessDirection_t dir, uint32_t hmbAddr, uint32_t byteCount)
{
    uint8_t clusterId = _CLUSTER_;
    uint32_t startAddr = hmbAddr + (byteCount * clusterId);

    M_PRINTF("HMB Read/write cpu(%d) (0x%X 0x%X)\n", clusterId, startAddr, byteCount);

    if (cHmbAccessRead == dir)
    {
        uint32_t* pReadBuff = (uint32_t*)DDR_AllocBuffer("TestCpuMulti pReadBuff", byteCount, 8);
        if (NULL == pReadBuff)
        {
            M_PRINTF("HMB TEST alloc memory failed\n");
            return;
        }
        MEM_CLR(pReadBuff , ALIGN_CEIL(byteCount , 8));
        TestHmbCpuMultiRead(startAddr, pReadBuff, byteCount);
        Debug_DumpMemU32((uint32_t)pReadBuff, byteCount);
        //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    }
    else if (cHmbAccessWrite == dir)
    {
        uint32_t i;
        uint32_t* pWriteBuff = (uint32_t*)DDR_AllocBuffer("TestCpuMulti pWriteBuff", byteCount, 8);
        if (NULL == pWriteBuff)
        {
            M_PRINTF("HMB TEST alloc memory failed\n");
            return;
        }
        MEM_CLR(pWriteBuff , ALIGN_CEIL(byteCount , 8));
        Debug_DumpMemU32((uint32_t)pWriteBuff, byteCount);
        TestHmbCpuMultiWrite(startAddr, pWriteBuff, byteCount);
        //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
    }
    else
    {
        M_PRINTF("HMB TEST input dir err(0x%X)\n", dir);
    }
}

uint32_t TestHmbCheckMultiDmaDone(uint8_t engine, HmbAccessDirection_t dir)
{
    uint32_t stsBmp;
    uint32_t reqId;
    uint32_t cmplCnt = 0;

    stsBmp = HalNvme_HmbDmaCheckAllDoneStatus(engine, dir);
    Debug_Log(cLogHostNonRw, cLogDebug, ("HMB DMA%d Access Done Bitmap (0x%x) dir(0x%x).\n", engine, stsBmp, dir));

    while (stsBmp != 0)
    {
        reqId = 31 - __clz(stsBmp);
        HalNvme_HmbDmaReleaseCommandId(engine, reqId);
        stsBmp &= ~(BIT(reqId));
        cmplCnt++;
    }

    return cmplCnt;
}

void TestHmbMultiDmaTransfer(HmbAccessDirection_t dir, uint32_t hmbAddr, uint32_t byteCount, uint32_t cmdCount)
{
    Error_t result;
    uint32_t reqId;
    uint32_t i;
    uint32_t summittedCmd = 0;
    uint32_t cmplCmd = 0;

    HwTimerTick_t lastTick, elapsedTime;

    uint32_t* pBuf = (uint32_t*)DDR_AllocBuffer("TestHmbMultiDmaTransfer Buffer", byteCount * cmdCount, 8);
    if (NULL == pBuf)
    {
        Debug_Log(cLogHostNonRw, cLogInfo, ("Alloc test memory failed\n"));
        return;
    }
    MEM_CLR(pBuf , ALIGN_CEIL(byteCount * cmdCount , 8));

    if (dir == cHmbAccessRead)
    {
        MEM_CLR(pBuf, byteCount * cmdCount);
    }
    if (dir == cHmbAccessWrite)
    {
        
        MEM_SET(pBuf, 0xA5, byteCount * cmdCount);
        Debug_DumpMemU32((uint32_t)pBuf, byteCount * cmdCount);
    }

    lastTick = HalTimer_ReadTick();
    //sent counts command
    for (i = 0; i < cmdCount; i++)
    {
        HmbDmaCommand_t cmd;

        reqId = HalNvme_HmbDmaAllocateCommandId(cClusterId);
        if (reqId == cInvalidRequestId)
        {
            //HalNvme_PrintMap();
            Debug_Log(cLogHostNonRw, cLogError, ("HMBC allocate cmdid error, CPU(%d)status(0x%x).\n", cClusterId,result));
            return;
        }

        cmd.dw0.all           = 0;
        cmd.dw0.b.cmdid       = reqId;
        cmd.dw0.b.dir         = dir;
        cmd.dw0.b.fid         = 0;
        cmd.hmbAddress        = hmbAddr + i * byteCount + cClusterId * byteCount * cmdCount;
        cmd.memoryBaseAddress = (uint32_t)pBuf;
        cmd.transferCount     = byteCount;

        result = HalNvme_HmbDmaSubmitRequest(&cmd, cClusterId);
        if (cEcNoError != result)
        {
            Debug_Log(cLogHostNonRw, cLogError, ("HMBC submit request error, status(0x%x).\n", result));
            break;
        }
        summittedCmd++;
        cmplCmd += TestHmbCheckMultiDmaDone(cClusterId, dir);
    }

    while (cmplCmd < summittedCmd && HalTimer_GetElapsedTimeMsec(lastTick) < 1000)
    {
        cmplCmd += TestHmbCheckMultiDmaDone(cClusterId, dir);
    }

    elapsedTime = HalTimer_GetElapsedTimeUsec(lastTick);

    if (dir == cHmbAccessRead)
    {
        Debug_DumpMemU32((uint32_t)pBuf, byteCount * cmdCount);
    }
    Debug_Log(cLogHostNonRw, cLogInfo, ("CPU%d HMB DMA(Dir=%d) Send commands %x x %x, transfer time(%dus).\n",
        cClusterId, dir, cmdCount, byteCount, elapsedTime));

    //Debug_DumpMemU32(0x15011000, 0x330);
    //MEM_FreeBuffer.*;//FIXME: No FreeBuffer function , Need to rewrite the resource alloc of dram
}

void HandleSyncMsgHmbService(Msg_t* pMsg)
{
    switch (pMsg->hdr.b.opCode)
    {
        case cSfnHmbCpuReadWrite:
            //M_PRINTF("Cpu(0x%X) HMB CPU READ/WRITE Haddr(0x%X) COUNT(0x%X) DIR(0x%X) Step(0x%X)\n", engine, pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            TestCpuMultiReadWrite(pMsg->param[0], pMsg->param[1], pMsg->param[2]);
            break;
        case cSfnHmbDma:
            //M_PRINTF("Cpu(0x%X) HMB DMA READ/WRITE Haddr(0x%X) SIZE(0x%X) COUNT(0x%X) DIR(0x%X) BASEVALUE(0x%X)\n", engine, pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3], pMsg->param[4]);
            TestHmbMultiDmaTransfer(pMsg->param[0], pMsg->param[1], pMsg->param[2], pMsg->param[3]);
            break;
        default:
            break;
    }
    //M_PRINTF("Operation finished\n");
}

#endif
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
