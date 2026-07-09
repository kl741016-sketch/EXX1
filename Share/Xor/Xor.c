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
* @file Xor.c
*
* The XOR APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalCpu.h"
#include "HalXorQueue.h"
#include "Xor.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "Debug.h"
#include "TestXor.h"
#include "AutoInit.h"
#include "SharedVarsSoc.h"
#include "FirmwareConfig.h"
/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
///< XOR queue status manager bitmap
uint8_t cmdIdBitmap1[XOR_QUEUE1_DEPTH / 8 + 1];
uint8_t cmdIdBitmap2[XOR_QUEUE2_DEPTH / 8 + 1];
uint8_t cmdIdBitmap3[XOR_QUEUE3_DEPTH / 8 + 1];
uint8_t cmdIdBitmap4[XOR_QUEUE4_DEPTH / 8 + 1];
uint8_t cmdIdBitmap5[XOR_QUEUE5_DEPTH / 8 + 1];

/// @brief XOR setting information for all queues
static const XorQueueInfo_t qInfoTable[] =
{
/// queue1 ---- qId          cmdType             depth                   offset            cmdBitmap
        {cXorQueueId0,   cXorMixedCmd,     XOR_QUEUE1_DEPTH,     XOR_QUEUE1_OFFSET,      cmdIdBitmap1 },

/// queue2 ---- qId          cmdType             depth                   offset            cmdBitmap
        {cXorQueueId1,   cXorMixedCmd,     XOR_QUEUE2_DEPTH,     XOR_QUEUE2_OFFSET,      cmdIdBitmap2 },

/// queue3 ---- qId          cmdType             depth                   offset            cmdBitmap
        {cXorQueueId2,   cXorMixedCmd,     XOR_QUEUE3_DEPTH,     XOR_QUEUE3_OFFSET,      cmdIdBitmap3 },

/// queue4 ---- qId          cmdType             depth                   offset            cmdBitmap
        {cXorQueueId3,   cXorMixedCmd,     XOR_QUEUE4_DEPTH,     XOR_QUEUE4_OFFSET,      cmdIdBitmap4 },

/// queue5 ---- qId          cmdType             depth                   offset            cmdBitmap
        {cXorQueueId4,   cXorMixedCmd,     XOR_QUEUE5_DEPTH,     XOR_QUEUE5_OFFSET,      cmdIdBitmap5 }
};

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/
#define TEST_32B_ALIGNED(X)         (((uint32_t)(X) & 0x1F) == 0)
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

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DATA_SECTION_XORQ_MODE_DONE_BMP ATTR_USED volatile uint32_t gXorQModeInitDone = 0;
XorQueueMgr_t* pXorQueueMgr;      ///< XOR queue header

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
    @brief XOR queue mode initialization.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_OneTimeInit(void)
{
    uint32_t coreIndex;
    uint32_t byteCount = 131072;
    uint64_t addr;
    uint32_t qIndex = DWORD_MASK;

    /// 1. Init XOR queue mode
    //if ((HalCpu_GetClusterId() == cCluster0) && (HalCpu_GetCoreId() == cCore0))
    if ((HalCpu_GetClusterId() == cCluster1) && (HalCpu_GetCoreId() == cCore0))
    {
        FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
        addr = (((uint64_t)pFwCfg->ddrInfo.size) * MBYTE) + XOR_DRAM_EXTENDED_PHYSICALSTARTADDRESS;

        void* statusAddr;
        void* resultAddr;

        // Xor_PatternFill(XOR_DRAM_EXTENDED_PHYSICALFTLADDRESS, addr, 0, byteCount);
        /// Allocate status buffer and result buffer, then clear to 0
        statusAddr = MEM_AllocSids(XOR_QUEUES_STATUS_BUFFER_SIZE, 32);
        ASSERT(statusAddr != NULL);
        resultAddr = DDR_AllocBuffer("Xor Queue Result Buffer", XOR_QUEUES_RESULT_BUFFER_SIZE, 32);
        //resultAddr = MEM_AllocDtcm(XOR_QUEUES_RESULT_BUFFER_SIZE, 32);
        ASSERT(resultAddr != NULL);
        MEM_CLR(resultAddr, ALIGN_CEIL(XOR_QUEUES_RESULT_BUFFER_SIZE, 32));
        memset((void*)statusAddr, 0, XOR_QUEUES_STATUS_BUFFER_SIZE);
        memset((void*)resultAddr, 0, XOR_QUEUES_STATUS_BUFFER_SIZE);

        Xor_EnableQueueMode(statusAddr, resultAddr);    ///< Start to enable queue mode
    }

    /// 2. Init XOR queue
    #if _CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN
        qIndex = 1;
    #elif _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0
        qIndex = 2;
    #elif _CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1
        qIndex = 3;
    #elif _CPU_FUNC_ == CPU_FUNC_LUT_MAIN
        qIndex = 0;
    #elif _CPU_FUNC_ == CPU_FUNC_BUFF_MAIN
        qIndex = 4;
    #endif
    if(qIndex != DWORD_MASK)
    {
        pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[qIndex].depth), 4);
        ASSERT(pXorQueueMgr != NULL);
        memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[qIndex].depth));
        Xor_QueueInit(qInfoTable[qIndex], pXorQueueMgr);

        #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
        xorTrkInfo.rsvd = XOR_QUEUE2_DEPTH;
        smXorTrkMedia = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&xorTrkInfo);
        #endif
    }

    // coreIndex = (HalCpu_GetClusterId() * 4) + HalCpu_GetCoreId();
    // switch (coreIndex)
    // {
    //     case 2://LUT CORE
    //         pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[0].depth), 4);
    //         ASSERT(pXorQueueMgr != NULL);
    //         memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[0].depth));
    //         Xor_QueueInit(qInfoTable[0], pXorQueueMgr);
    //         break;
    //
    //     case 4:
    //         //pXorQueueMgr = MEM_AllocBuffer(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[1].depth), 4);
    //         pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[1].depth), 4);
    //         ASSERT(pXorQueueMgr != NULL);
    //         memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[1].depth));
    //         Xor_QueueInit(qInfoTable[1], pXorQueueMgr);
    //         break;
    //
    //     case 5:
    //         //pXorQueueMgr = MEM_AllocBuffer(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[2].depth), 4);
    //         pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[2].depth), 4);
    //         ASSERT(pXorQueueMgr != NULL);
    //         memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[2].depth));
    //         Xor_QueueInit(qInfoTable[2], pXorQueueMgr);
    //         break;
    //
    //     case 6:
    //         //pXorQueueMgr = MEM_AllocBuffer(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[3].depth), 4);
    //         pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[3].depth), 4);
    //         ASSERT(pXorQueueMgr != NULL);
    //         memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[3].depth));
    //         Xor_QueueInit(qInfoTable[3], pXorQueueMgr);
    //         break;
    //
    //     case 7:
    //         //pXorQueueMgr = MEM_AllocBuffer(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[4].depth), 4);
    //         pXorQueueMgr = MEM_AllocDtcm(XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[4].depth), 4);
    //         ASSERT(pXorQueueMgr != NULL);
    //         memset(pXorQueueMgr, 0, XOR_GET_TOTAL_QUEUE_SIZE(qInfoTable[4].depth));
    //         Xor_QueueInit(qInfoTable[4], pXorQueueMgr);
    //         break;
    //
    //     default:
    //         return;
    // }
}

//-----------------------------------------------------------------------------
/**
    @brief XOR mode initialization.

    @param[in]  statusAddr    the base address pointer of status buffer
    @param[in]  resultAddr    the base address pointer of result buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_EnableQueueMode(void const* statusAddr, void const* resultAddr)
{
    Error_t error;
    void* addr1;
    void* addr2;

    if (!TEST_32B_ALIGNED(statusAddr) || !TEST_32B_ALIGNED(resultAddr))
    {
        Debug_Log(cLogCommon, cLogInfo, ("XOR status 0x%8x and result 0x%8x buffer must 32 bytes aligned.\n", statusAddr, resultAddr));
        return;
    }
    ///< Convert CPU address to AXI address
    addr1 = (void*)HalCpu_GetAxiAddr((uint64_t)statusAddr);
    addr2 = (void*)HalCpu_GetAxiAddr((uint64_t)resultAddr);

    gXorQModeInitDone = 0;
    error = HalXor_InitQueueMode(TRUE, addr1, addr2);

    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("XOR queue mode initialization error 0x%x.\n", error));
        return;
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("XOR queue mode initialization done\n"));
    }

    gXorQModeInitDone = 1;     ///< Set up bitmap of XOR queue mode init done
}

//-----------------------------------------------------------------------------
/**
    @brief XOR queue initialization.

    @param[in]  qInfo         XOR queue information table
    @param[in]  pQueueMgr     FW queue manager which has queue header and queue buffer

    @return     void
**/
//-----------------------------------------------------------------------------
void Xor_QueueInit(const XorQueueInfo_t qInfo, XorQueueMgr_t const* pQueueMgr)
{
    /// Wait for XOR queue mode init done
    while (gXorQModeInitDone != 1);

    Error_t error;

    /// Start to init queue
    error = HalXor_InitCmdQueue((XorQueueInfo_t*)&qInfo, (XorQueueMgr_t*)HalCpu_GetAxiAddr((uint64_t)pQueueMgr));
    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogInfo, ("XOR queue init error 0x%x\n", error));
    }
    else
    {
        Debug_Log(cLogCommon, cLogInfo, ("XORQ init done\n"));
    }

#if (XOR_CQ_ENABLE_CPU == TRUE)
    uint16_t initCnt = 0;

    xorJobInfo  = (XorCQJobInfo_t *) MEM_AllocDtcm(sizeof(XorCQJobInfo_t) * pQueueMgr->qDepth, 4);

    MEM_CLR(&xorTrkInfo, sizeof(XorCQTrkInfo_t));
    MEM_CLR(xorJobInfo, sizeof(XorCQJobInfo_t) * pQueueMgr->qDepth);

    for(initCnt = 0; initCnt <= (pQueueMgr->qDepth - 1) ; initCnt++)
    {
        if (initCnt != (pQueueMgr->qDepth - 1))
        {
            xorJobInfo[initCnt].next = &xorJobInfo[initCnt + 1];
        }
        else
        {
            xorJobInfo[initCnt].next = &xorJobInfo[0];
        }
    }

    xorTrkInfo.head[XOR_CQ_POOL_FREE]   = &xorJobInfo[0];
    xorTrkInfo.tail[XOR_CQ_POOL_FREE]   = &xorJobInfo[pQueueMgr->qDepth - 1];
    xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] = pQueueMgr->qDepth;
    xorTrkInfo.forceUpdCQ               = FALSE;
#endif
}

Error_t Xor_PatternFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount)
{
    XorPatternFillCommand_t patternFillCmd;

    uint32_t count=0;
    uint64_t tempAddr;
    bool bTimeout = false;

    MEM_CLR((void *)&patternFillCmd,sizeof(patternFillCmd));

    patternFillCmd.pattern = pattern;

    patternFillCmd.addrMode = 1;
    patternFillCmd.byteCount = byteCount;
    patternFillCmd.blockCount = 1;

    tempAddr = startAddr;
    while (tempAddr < endAddr)
    {
        patternFillCmd.address.dest = tempAddr;
        HalXor_StartPatternFill(&patternFillCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogInfo, ("\ncount:%x Xor fill failed @0x%2x%8x with status 0x%8x.\n",
                                        count, (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += (uint64_t)byteCount;

        count++;
    }

    return cEcNoError;
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//DEFINE_INIT_ENTRY(Xor_OneTimeInit, ORDER_XOR);
