/*
�   **********************************************************
�   (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
�   Confidential.
�   **********************************************************
*/
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Debug.h"
#include "HalMcod.h"
#include "Mcod.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "Host.h"
//#include "HostProtocol.h"
#include "FiberScheduler.h"
#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
void McodInitQueue(void);
McodQueueLocationSel_t Mcod_GetLocation(void);
void Mcod_UpdateQueue(uint32_t cmdId, uint32_t opc);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
HalFwQueueMgr64B_t*     gMcodSqMgr;
HalFwQueueMgr64B_t*     gMcodCqMgr;
uint32_t                gMcodCmdInfo[MAX_MCOD_FW_CMD_ID];
uint16_t                gMcodCmdMap[MAX_MCOD_FW_CMD_ID];
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
McodGcInfo_t            gMcodGcInfo[MAX_MCOD_REQ_LUT_CNT];
uint32_t                gMcodFreeBmp[MAX_MCOD_INTERNAL_GROUP_CNT];
uint16_t                gMcodFreeCnt;
uint16_t                gMcodWPtr;
uint16_t                gMcodRPtr;
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
//-----------------------------------------------------------------------------
/**
    @brief Mcod init

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void McodInit(void)
{
    uint32_t index;
    Error_t error;

    MEM_SET(gMcodCmdInfo, 0xFF, sizeof(uint32_t) * MAX_MCOD_FW_CMD_ID);
    MEM_SET(gMcodCmdMap , 0xFF, sizeof(uint16_t) * MAX_MCOD_FW_CMD_ID);

    error = HalMcod_QueueMapToCore(HalCpu_GetClusterId(), HalCpu_GetCoreId(), cMcodQueueId0);
    Debug_Log(cLogHost, cLogInfo, ("MCOD QueueMap [%d]\n", cMcodQueueId0));

    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Mcod QueueMapToCore(%d, %d) Error code=0x%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId(), error));
        ASSERT(0);
    }

    HalMcod_ConfigLbaRange(0xF000000000000000);//Temp
    HalMcod_ConfigSeqNum(0);
    McodInitQueue();
    error = HalMcod_EnableOperation(true);

    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Mcod EnableOperation Error code=0x%x\n", error));
        ASSERT(0);
    }
}
#endif
#if ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
//-----------------------------------------------------------------------------
/**
    @brief Mcod init

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void McodInitOtherCore()//(InitBootMode_t initMode)
{
    uint32_t index;
    uint32_t qid;
    Error_t error;


#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    //if (initMode != cInitBootFwUpdated)
    {
        MEM_SET(gMcodCmdInfo, 0xFF, sizeof(uint32_t)     * MAX_MCOD_FW_CMD_ID);
        MEM_SET(gMcodCmdMap , 0xFF, sizeof(uint16_t)     * MAX_MCOD_FW_CMD_ID);
        MEM_SET(gMcodGcInfo , 0xFF, sizeof(McodGcInfo_t) * MAX_MCOD_REQ_LUT_CNT);
        MEM_CLR(gMcodFreeBmp, sizeof(uint32_t) * MAX_MCOD_INTERNAL_GROUP_CNT);

        for (index = 0; index < MAX_MCOD_INTERNAL_CNT; index++)
        {
            uint32_t group = index >> 5, currIdx = index & 0x1F;

            gMcodFreeBmp[group] |= BIT(currIdx);
        }
        gMcodFreeCnt = MAX_MCOD_INTERNAL_CNT;
        gMcodWPtr    = 0;
        gMcodRPtr    = 0;
    }
#else
    MEM_SET(gMcodCmdInfo, 0xFF, sizeof(uint32_t) * MAX_MCOD_FW_CMD_ID);
    MEM_SET(gMcodCmdMap , 0xFF, sizeof(uint16_t) * MAX_MCOD_FW_CMD_ID);
#endif
    qid = HalCpu_GetCoreId();
    error = HalMcod_QueueMapToCore(HalCpu_GetClusterId(), HalCpu_GetCoreId(), qid);
    Debug_Log(cLogHost, cLogInfo, ("MCOD QueueMap [%d] \n", qid));

    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("Mcod QueueMapToCore(%d, %d) Error code=0x%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId(), error));
        ASSERT(0);
    }
    McodInitQueue();
}
#endif
// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod insert operation.
//  *
//  * @param[in]   pHostCmd      IO command info pointer
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Insert(IpcIoCmdEntry_t xferEntry, uint32_t qid)
// {
//     McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);

//     if (NULL == pEntry)
//     {
//         return cEcError;
//     }
//     else
//     {
// /*
//         pEntry->insertCmd.CMD = cMcodCmdInsert;
//         pEntry->insertCmd.WRITE = (pHostCmd->attr.b.xferDir == ATTR_XFER_D2H) ? 0 : 1;
//         pEntry->insertCmd.READ = (pHostCmd->attr.b.xferDir == ATTR_XFER_D2H) ? 1 : 0;
//         pEntry->insertCmd.CORE_ID = pHostCmd->xferEntry.hostCmdId >> 8;
//         pEntry->insertCmd.CMD_ID = pHostCmd->xferEntry.hostCmdId;
//         pEntry->insertCmd.CHK_READ = (pHostCmd->attr.b.xferDir == ATTR_XFER_D2H) ? 0 : 1;
//         pEntry->insertCmd.CHK_WRITE = 1;
// */
//         // UPDATE_MCOD_INSERT_CHECK_CMD_DW0(pEntry->dw[0], cMcodCmdInsert, ((xferEntry.direction== cXferD2h) ? 2 : 1), xferEntry.hostCmdId >> 8, (xferEntry.hostCmdId & 0xFF), ((xferEntry.direction== cXferD2h) ? 0 : 1), 1)
//         UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(pEntry->dw[0], cMcodCmdInsert, ((xferEntry.direction== cXferD2h) ? 2 : 1), (xferEntry.hostCmdId), ((xferEntry.direction== cXferD2h) ? 0 : 1), 1)

//         pEntry->insertCmd.BLK_CNT = xferEntry.totalNlb;
//         pEntry->insertCmd.LAA_LOW = xferEntry.laa;
//         pEntry->insertCmd.LAA_HIGH = 0;
//         pEntry->insertCmd.NSID = xferEntry.nsId;

//         HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));
//     }

//     Debug_Log(cLogHost, cLogDebug, ("%s Qid[%d] cmdId = %d, BLK_CNT = 0x%x, LBA_LOW = 0x%x, LBA_HIGH = 0x%x \n", __FUNCTION__, qid, xferEntry.hostCmdId, xferEntry.nb, xferEntry.laa, 0));
//     return cEcNoError;
// }

// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod delete operation.
//  *
//  * @param[in]   cmdId         command id to be deleted
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Delete(uint32_t cmdId, uint32_t rid)
// {
//     McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);

//     if (NULL == pEntry)
//     {
//         //Debug_Log(cLogMcod, cLogError, ("[MCOD] Mcod_Delete Entry NULL\n"));
//         return cEcError;
//     }
//     else
//     {
//         // uint16_t value = gMcodCmdMap[cmdId];
//         // if(value == WORD_MASK) ASSERT(0);
//         // UPDATE_MCOD_DELETE_CMD_DW0(pEntry->dw[0], cmdId >> 8, cmdId, col, row)
//         UPDATE_MCOD_DELETE_CMD_DW0_NEW(pEntry->dw[0], cmdId, gMcodCmdMap[cmdId])

//         HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));
//     }

//     Debug_Log(cLogHost, cLogDebug, ("%s SQ[%d] cmdId = %d, row = %d, col = %d \n", __FUNCTION__, HalCpu_GetCoreId(), cmdId, MCOD_INFO2ROW(gMcodCmdMap[cmdId]), MCOD_INFO2COL(gMcodCmdMap[cmdId])));

//     return cEcNoError;
// }

// //-----------------------------------------------------------------------------
// /**
//  * @brief Mcod check operation.
//  *
//  * @param[in]   pHostCmd   Pointer of IO command
//  *
//  * @return      Error Code    cEcNoError: No Error
//                               cEcError: Error, NULL entry
//  */
// //-----------------------------------------------------------------------------
// Error_t Mcod_Check(IpcIoCmdEntry_t xferEntry, uint32_t seqNum, uint32_t qid)
// {
//     McodSqEntry_t* pEntry = HalMcod_RequestSqEntry(gMcodSqMgr);

//     #if ((_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN) || (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN))
//     uint32_t cmdIdx = qid;
//     #else
//     uint32_t cmdIdx = xferEntry.hostCmdId;
//     #endif
//     Error_t error = cEcNoError;
//     if (NULL == pEntry)
//     {
//         return cEcError;
//     }
//     else
//     {
//         // UPDATE_MCOD_INSERT_CHECK_CMD_DW0(pEntry->dw[0], cMcodCmdCheck, ((xferEntry.direction== cXferD2h) ? 2 : 1), cmdIdx >> 8, (cmdIdx & 0xFF), ((xferEntry.direction== cXferD2h) ? 0 : 1), 1);
//         UPDATE_MCOD_INSERT_CHECK_CMD_DW0_NEW(pEntry->dw[0], cMcodCmdCheck, ((xferEntry.direction== cXferD2h) ? 2 : 1), cmdIdx, ((xferEntry.direction== cXferD2h) ? 0 : 1), 1);
//         pEntry->checkCmd.SEQ_NUM  = seqNum;
//         pEntry->checkCmd.BLK_CNT  = xferEntry.totalNlb;
//         pEntry->checkCmd.LAA_LOW  = xferEntry.laa;
//         pEntry->checkCmd.LAA_HIGH = 0;
//         pEntry->insertCmd.NSID    = xferEntry.nsId;

//         HalMcod_UpdateSqWrPtr(gMcodSqMgr, sizeof(McodSqEntry_t));
//     }

//     Debug_Log(cLogHost, cLogDebug, ("%s SQ[%d] cmdId = %d, error = 0x%x, BLK_CNT = 0x%x, LBA_LOW = 0x%x, LBA_HIGH = 0x%x, SEQ_NUM = %d \n", __FUNCTION__, HalCpu_GetCoreId(), xferEntry.hostCmdId, error, xferEntry.nb, xferEntry.laa, 0, gMcodCmdMap[cmdIdx]));

//     return cEcNoError;
// }

//-----------------------------------------------------------------------------
/**
    @brief Allocate the Mcod queue buffer and configure the Mcod queues' information

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void McodInitQueue(void)
{
    void* pQueueBuf;
    McodQueueInfo_t qInfo;
    Error_t error;

    qInfo.qLoc = Mcod_GetLocation();
    qInfo.qSize = MAX_MCOD_REQ_NUM * sizeof(McodSqEntry_t);
    qInfo.qId = (McodQueueId_t)HalCpu_GetCoreId();//cMcodQueueId0
    qInfo.ptrPostEn = 1;

    //-------------------------------------Setup MCOD Sq------------------------------//
    qInfo.qType = cMcodSq;
    pQueueBuf = (HalFwQueueMgr64B_t*)MEM_AllocDtcm(sizeof(HalFwQueueMgr64B_t) + qInfo.qSize, 64);
    ASSERT(pQueueBuf != NULL);
    error = HalMcod_InitQueue(qInfo, pQueueBuf);
    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("MCOD SQ(%d) init EC=%x\n", qInfo.qId, error));
        ASSERT(0);
    }
    else
    {
        gMcodSqMgr = pQueueBuf;
        Debug_Log(cLogHost, cLogInfo, ("MCOD SQ(%d) init Done\n", qInfo.qId, error));
    }

    //-------------------------------------Setup MCOD Cq------------------------------//
    qInfo.qType = cMcodCq;
    qInfo.qSize = MAX_MCOD_REQ_NUM * sizeof(McodCqEntry_t);
    pQueueBuf = (HalFwQueueMgr64B_t*)MEM_AllocDtcm(sizeof(HalFwQueueMgr64B_t) + qInfo.qSize, 64);
    ASSERT(pQueueBuf != NULL);
    error = HalMcod_InitQueue(qInfo, pQueueBuf);
    if (error != cEcNoError)
    {
        Debug_Log(cLogHost, cLogError, ("MCOD CQ(%d) init EC=%x\n", qInfo.qId, error));
        ASSERT(0);
    }
    else
    {
        gMcodCqMgr = pQueueBuf;
        Debug_Log(cLogHost, cLogInfo, ("MCOD CQ(%d) init Done\n", qInfo.qId, error));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Mcod Sq is full

    @param[in]  pQueueMgr       FW queue manager

    @return     true: full
                false: not full
**/
//-----------------------------------------------------------------------------
/*
bool McodSqIsFull(HalFwQueueMgr64B_t const* pQueueMgr)
{
    uint32_t rdPtr = (pQueueMgr->queueMgr.sq.enPtrPost == 1)? pQueueMgr->queueMgr.sq.ptrPost1.rdPtr : *(pQueueMgr->queueMgr.sq.noPtrPost.pHwRdPtr);
    uint32_t targetWrPtr = (pQueueMgr->queueMgr.sq.fwWrPtr + sizeof(McodSqEntry_t)) % pQueueMgr->queueMgr.sq.queueSize;

    if (rdPtr == targetWrPtr)
    {
        return true;
    }
    else
    {
        return false;
    }
}
*/
//-----------------------------------------------------------------------------
/**
    @brief Enable MCOD firmware flow

    @param[in]  enable       1: enable, 0: disable

    @return     N/A
**/
//-----------------------------------------------------------------------------
void McodFwEnable(uint32_t enable)
{
    if (enable)
    {
        FiberScheduler_ActivateFiber(cHostCommandMcodFiberId);
        FiberScheduler_SetWeight(cHostCommandInFiberId, 1);
    }
    else
    {
        FiberScheduler_DeactivateFiber(cHostCommandMcodFiberId);
        FiberScheduler_SetWeight(cHostCommandInFiberId, 32);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Get Mcod queue location.

    @param[in]  void

    @return     McodQueueLocationSel_t index of the location
**/
//-----------------------------------------------------------------------------
McodQueueLocationSel_t Mcod_GetLocation(void)
{
    ClusterId_t clusterId = HalCpu_GetClusterId();
    CoreId_t coreId = HalCpu_GetCoreId();

    return ((McodQueueLocationSel_t)(clusterId * 4 + coreId));
}

//-----------------------------------------------------------------------------
/**
    @brief Dump MCOD FW debug information about Pp Core.

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE void DumpMcodFwInfo(void)
{
    uint32_t i = 0;
    Debug_Log(cLogHost, cLogInfo, ("smMcodFwInfo:\n"));
    Debug_Log(cLogHost, cLogInfo, ("Row  Col  SeqNum:\n"));
    for (i = 0; i < MAX_MCOD_FW_CMD_ID; i++)
    {
        Debug_Log(cLogHost, cLogInfo, ("%2x   %1x    %x\n", MCOD_INFO2ROW(gMcodCmdInfo[i]), MCOD_INFO2COL(gMcodCmdInfo[i]), gMcodCmdMap[i]));
    }
}
