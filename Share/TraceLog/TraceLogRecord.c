/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLogRecord.c
//! @brief Record feature code for TraceLog
//!
//=============================================================================

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Timer.h"
#include "Debug.h"
#include "Cpu.h"
#include "MemorySection.h"
#include "MemIo.h"
#include "TraceLogPub.h"
#include "TraceLogWindow.h"
#include "TraceLogRecord.h"
#include "TraceLogMain.h"
#include "MessageTypes.h"
#include "SharedVarsSoc.h"
#include "TraceLogUtil.h"
#include "TraceLogSnapshot.h"

#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "ProtocolProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN || _CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
#include "DataProcessorIpc.h"
#include "DataMsgProc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "BufferProcessorIpc.h"
#elif ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
#include "MediaProcessorIpc.h"
#include "MediaIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "LutProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
#include "AdminProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
#include "ExtraProcessorIpc.h"
#endif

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
#define EXTRA_INIT_FINISH   (0x200)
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
static void SetRecordingState(uint32_t slotId);
static void ResetRecordingState(uint32_t slotId);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
TracelogSnapshot_t*  pTracelogSnapshot;
TracelogInfo_t*      pTracelogInfo;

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
/**
    @brief  initialization of TraceLog.

    @details
            - Set up Window variables.

    @param[in]  void

    @return     void
**/
// DRAM_CODE
void TraceLogRecord_WindowAddrInitialSet(uint32_t initBootMode)
{
    smpTraceLogWinAddr     = TraceLogWindow_AllocateWindows(initBootMode);
    smpTraceLogWinInfoAddr = TraceLogWindow_AllocateWindowInfo(initBootMode);
}

/**
    @brief  One-time initialization of timer.

    @details
            - Set up the periodic timer-0 for kernel.
            - Set up the delay counter timer-1

    @param[in]  void

    @return     void
**/
// DRAM_CODE
void TraceLogRecord_OneTimeInit(void)
{
    #if (LOADER != DISABLE)
    MEM_CLR((void *)HW_DDR_R8TRACELOG_SS_ADDR, HW_DDR_TRACELOG_SS_SIZE);
    #endif
    pTracelogSnapshot = (TracelogSnapshot_t *)HW_DDR_R8TRACELOG_SS_ADDR;
    pTracelogSnapshot = (TracelogSnapshot_t *)TRACELOG_DDR_REMAP((uint32_t)pTracelogSnapshot);
    pTracelogInfo     = &pTracelogSnapshot->info;
}

//DRAM_CODE
Error_t TraceLog_Record(uint16_t sourceDataId, uint8_t slotId, uint16_t size, uint8_t* pSourceData)
{
    TraceLogWindow_t*       pWin;
    TraceLogWinHeader_t*    pWinHeader;
    uint8_t*                pDest;
    TraceLogRecordHeader_t* pRecord;
    Error_t                 result;
    MsgTraceLog_t           reqMsg;
    tSI_PAYLOAD*            pSysInfo;

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] Start state 0x%x\n", TraceLog_GetState()));

    if ((slotId >= TRACELOG_NUM_OF_SLOT) || ((size + sizeof(TraceLogWinHeader_t) + sizeof(TraceLogRecordHeader_t)) > TRACELOG_WIN_SIZE) || (pSourceData == NULL) || (size <= 0))
    {
        Debug_Log(cLogTraceLog, cLogError, ("[TR] exclusion:0x%x 0x%x 0x%x 0x%x\n",slotId, (size + sizeof(TraceLogWinHeader_t) + sizeof(TraceLogRecordHeader_t)), pSourceData, size));
        /* parameter error */
        return cEcOutOfRange;
    }

    /**
     *  Check if TraceLog state is ReadingDDR or not.
     *  If ReadingDDR, give up to record.
     *  Check if Recording window is programming or not.
     *  If window is programming, give up to record.
     *  Check if there is space to reocord.
     *  If no space to record, give up to record.
     *  @note:  Window tail might update in StartRecord().
     *  @note:  Recording State is updated in StartRecord().
     */
    result = StartRecord(slotId, size);
    if (result == cEcInProgress)
    {
        Debug_Log(cLogTraceLog, cLogWarning, ("[TR] DROP:[%x]\n",result));
        pWinHeader = (TraceLogWinHeader_t*)(((TraceLogWindow_t*)TRACELOG_WIN_SET_ADDR(slotId)) + TRACELOG_WIN_TAIL(slotId));
        pWinHeader->dropCntOfRecord++;
        return cEcInProgress;
    }

    if (result == cEcBufferFull || result == cEcOutOfMemory)
    {
        // Check for completion of extra cpu initialization.
        if ((smDebugFeature.bootFinishBitMap & EXTRA_INIT_FINISH) && (smTrCloseIpcFlag == false))
        {
            if (TRACELOG_CHK_ERROR_BMP(slotId, CHK_BAD_BLOCK_STS_BIT))
            {
                Debug_Log(cLogTraceLog, cLogError, ("[TR] no block:0x%x 0x%x \n",slotId, (pTracelogInfo->tracelogErrorFlg[slotId] & BIT(slotId))));
                /* slot has no block. */
                return cEcOutOfResources;
            }
            
            /** request to program window */
            reqMsg.wr.cpuId     = TRACELOG_CPU_ID;
            reqMsg.wr.slot      = slotId;
            reqMsg.error        = cEcNoError;
            reqMsg.hdr.b.opCode = cTraceLogProgarmWindow;

#if (LOADER == DISABLE)
            /** One more Window is Full and require to program to NAND */
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            HostProtocol_SendIpccMsg(cHpEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            Data_SendIpccReq(DATA_IPCC_SQMGR[cDa0Ex_SqTraceLogCmd], &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            BufferCore_SendReqMsg(cBufferEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ex_SqTraceLogCmd], &reqMsg, sizeof(MsgTraceLog_t));
#elif ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
            MediaIpc_SendReqMsg(cBeEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            LutCore_SendReqMsg(cLutEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
            HostAdmin_SendTraceMsg(cAdEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
            TraceLogUtil_SendTraceMsg(cExEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#endif

#endif
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] One window full:[%x]\n",result));
        }
    }

    if (result == cEcOutOfMemory) return result;

    pWin       = (TraceLogWindow_t *)TRACELOG_WIN_SET_ADDR(slotId);
    pWin      += TRACELOG_WIN_TAIL(slotId);
    pWinHeader = (TraceLogWinHeader_t*)pWin;
    pDest      = (uint8_t*)pWin + TRACELOG_WIN_OFFSET(slotId);

    /** make Record Header */
    pRecord = (TraceLogRecordHeader_t*)pDest;
    pRecord->time    = HalTimer_GetCurrentGlobalTimeInUs();
    pRecord->logId   = sourceDataId;
    pRecord->size    = size + sizeof(TraceLogRecordHeader_t);
    pRecord->initCnt = pTracelogSnapshot->initCnt;

    pDest += sizeof(TraceLogRecordHeader_t);

    MEM_COPY(pDest, pSourceData, size);

    pWinHeader->numberOfRecords ++;
    TRACELOG_WIN_OFFSET(slotId) += (sizeof(TraceLogRecordHeader_t) + size);

    StopRecord(slotId);
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR]SUC state 0x%x\n", TraceLog_GetState()));

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

DRAM_CODE
Error_t StartRecord(uint32_t slotId, uint16_t size)
{
    TraceLogWinHeader_t*    pWinHeader;
    Error_t  result = cEcNoError;
    uint32_t programmingState;

    BEGIN_MULTI_CS((uint32_t)cSpinLockTraceLog);

    if (TraceLog_GetState() == TRACELOG_ST_READING_DDR)
    {
        /** Give up to record because it is DDR reading */
        Debug_Log(cLogTraceLog, cLogWarning, ("READING_DDR\n"));
        END_MULTI_CS((uint32_t)cSpinLockTraceLog);
        return cEcInProgress;
    }
    programmingState = GetWinProgrammingState(slotId);
    if (programmingState & TRACELOG_LOCAL_WIN_TAIL_BIT(slotId))
    {
        /** Give up to record because the window is programming */
        Debug_Log(cLogTraceLog, cLogWarning, ("[TR] PRGING ST\n"));
        END_MULTI_CS((uint32_t)cSpinLockTraceLog);
        return cEcInProgress;
    }

    /** Check if source data will not be overflowed */
    if (TRACELOG_WIN_OFFSET(slotId) + sizeof(TraceLogRecordHeader_t) + size >= TRACELOG_WIN_SIZE)
    {
        /** Switch Window */
//        D_PRINTF("WIN_OFFSET:[%x] + [%x] + [%x] \n",TRACELOG_WIN_OFFSET(slotId), sizeof(TraceLogRecordHeader_t), size);
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR] Overflow addr %x|ofset %d|size %x\n", TRACELOG_DDR_REMAP(smpTraceLogWinInfoAddr), TRACELOG_WIN_OFFSET(slotId), size));
        /** Window tail is updated in TraceLogWindow_SwitchLocalWindow() */
        result = TraceLogWindow_SwitchLocalWindow(slotId);

        if (result != cEcNoError)
        {
            /** if there is no new window */
            pWinHeader = (TraceLogWinHeader_t*)(((TraceLogWindow_t*)TRACELOG_WIN_SET_ADDR(slotId)) + TRACELOG_WIN_TAIL(slotId));
            pWinHeader->dropCntOfFullWindow++;
            END_MULTI_CS((uint32_t)cSpinLockTraceLog);
            Debug_Log(cLogTraceLog, cLogDebug, ("[TR] dropCntOfFullWindow:[%x]\n",pWinHeader->dropCntOfFullWindow));
            return cEcOutOfMemory;
        }
        result = cEcBufferFull;
    }

    SetRecordingState(slotId);

    END_MULTI_CS((uint32_t)cSpinLockTraceLog);

    return result;
}

DRAM_CODE
void StopRecord(uint32_t slotId)
{
    BEGIN_MULTI_CS((uint32_t)cSpinLockTraceLog);

    ResetRecordingState(slotId);

    END_MULTI_CS((uint32_t)cSpinLockTraceLog);

}


DRAM_CODE
uint32_t TraceLog_GetState(void)
{
    return smTraceLogMngInfo.state;
}

static void SetRecordingState(uint32_t slotId)
{
    smTraceLogWinState.recording[slotId] |= TRACELOG_LOCAL_WIN_TAIL_BIT(slotId);
}

static void ResetRecordingState(uint32_t slotId)
{
    smTraceLogWinState.recording[slotId] &= ~TRACELOG_LOCAL_WIN_TAIL_BIT(slotId);
}

DRAM_CODE
void TraceLogRecord_MediaUnexpectedError(void* pTraceLogInfo, uint32_t numberOfBytesInArray)
{
    TRACELOG_RECORD_ERROR(cTrMediaUnexpectedError, pTraceLogInfo, numberOfBytesInArray);

    //TODO : flush trace log to nand after record this tracelog
    TraceLogRecord_AdminModeFlush();
}

DRAM_CODE
void TraceLogRecord_AdminModeFlush(void)
{
    smTrCloseIpcFlag = true;
    pTracelogSnapshot->adminMode = true;

    MsgTraceLog_t reqMsg = {0};
    reqMsg.hdr.b.opCode  = cTraceLogSpor;

#if (LOADER == DISABLE)
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
            HostProtocol_SendIpccMsg(cHpEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_DATA0_MAIN)
            Data_SendIpccReq(DATA_IPCC_SQMGR[cDa0Ex_SqTraceLogCmd], &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            BufferCore_SendReqMsg(cBufferEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
            Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ex_SqTraceLogCmd], &reqMsg, sizeof(MsgTraceLog_t));
#elif ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
            MediaIpc_SendReqMsg(cBeEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            LutCore_SendReqMsg(cLutEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
            HostAdmin_SendTraceMsg(cAdEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
            TraceLogUtil_SendTraceMsg(cExEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
#endif
#endif
    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] Admin Mode!!\n"));
}