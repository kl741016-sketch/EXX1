/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file  TraceLog.c
//! @brief TraceLog module feature code
//!
//=============================================================================

/***********************************************************************************
 *                                                                                  *
 * Dependencies                                                                     *
 *                                                                                  *
 ***********************************************************************************/
#include "Debug.h"
#include "Cpu.h"
#include "MemIo.h"
#include "MemorySection.h"
#include "ExtraProcessorIpc.h"
#include "TraceLogBlock.h"
#include "TraceLogPub.h"
#include "TraceLogSnapshot.h"
#include "TraceLog.h"
#include "TraceLogUtil.h"
#include "TraceLogRecord.h"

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
#define TRACELOG_UNKNOWN_CPUID  (0xFF)
#define TRACELOG_UNKNOWN_SLOTID (0xFF)

/***********************************************************************************
 *                                                                                  *
 * Private Data Type Definitions                                                    *
 *                                                                                  *
 ***********************************************************************************/
typedef struct
{
    struct
    {
        uint32_t curSlotId; ///< currnt slot processing read or write
        uint32_t curCpuId;  ///< currnt cpu processing read or write
        bool     waiting;   ///< waiting program with some reason
        const MsgTraceLog_t *pCmd; ///< pointer to command message
    } wr;
    struct
    {
        uint32_t curPage;          ///< currnt page to read
        uint32_t curBuffAddr;      ///< currnt buffer address to read or write
        uint32_t restOfPageNum;    ///< rest of number of page to be read or written
        uint32_t restoreState;     ///< TraceLog pre-state to go back to original state
        bool     waiting;           ///< waiting program with some reason
        const MsgTraceLog_t *pCmd; ///< pointer to command message
    } rd;
} TraceLog_Ctrl_t;

typedef struct
{
    uint32_t cpuId;
    uint32_t slotId;
} TraceLog_WinSet_t;
COMPILE_ASSERT((sizeof(TraceLog_WinSet_t) == 8), "shall be 8 bytes size");

typedef struct
{
    uint32_t errPrgRejectedCnt;
    uint32_t errPrgRspCnt;
} TraceLog_NorSaveData_t;
COMPILE_ASSERT((sizeof(TraceLog_NorSaveData_t) == 8), "shall be 8 bytes size");

/***********************************************************************************
 *                                                                                  *
 * Private Function Declarations                                                    *
 *                                                                                  *
 ***********************************************************************************/
static ATTR_ALWAYS_INLINE void SetProgrammingState(uint32_t cpuid, uint32_t slotId);
static ATTR_ALWAYS_INLINE void ResetProgrammingState(uint32_t cpuid, uint32_t slotId);

static ATTR_ALWAYS_INLINE uint32_t SetTraceLogState(uint32_t tracelogState);
static ATTR_ALWAYS_INLINE bool IsInTraceLogSubState(uint32_t tracelogState);
static ATTR_ALWAYS_INLINE uint32_t UpdateReadingDDRState(void);
static TraceLog_WinSet_t GetNextWindowSetWithData(uint32_t startCpuId, uint32_t startSlotId);

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StopOneShot(Error_t error);
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StartSequence(Error_t error);
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StopSequence(Error_t error);
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_ContinueSequence(Error_t error);
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_CallAgain(Error_t error);
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_CompleteResponse(Error_t error);
static ATTR_ALWAYS_INLINE void TraceLog_MakeEmptyWindowSetForSlot(uint32_t slotId);

Error_t StartProgramWindow(uint32_t cpuId, uint32_t slotId, bool moveTail);
void    StopProgramWindow(uint32_t cpuId, uint32_t slotId);
TraceLogRet_t TraceLog_EntryFlushCommon(const MsgTraceLog_t* pMsg, uint32_t nextState, uint32_t skipState, EgIpcSqId_t ipcSqId, Error_t (*postFlushFunc)(void));
TraceLogRet_t TraceLog_DoFlushCommon(const MsgReqCq_t* pMsg, uint32_t nextState, EgIpcSqId_t ipcSqId, Error_t (*postFlushFunc)(void));

/***********************************************************************************
 *                                                                                  *
 * Private Variable Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
DRAM_SOC_SHARED_DATA TraceLog_Ctrl_t smTraceLogCtrl; /** @note: IDS or DTCS is better If possible */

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
#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
extern void TraceLogBlock_Init(uint32_t initBootMode);
#endif

/***********************************************************************************
 *                                                                                  *
 * Public Function Definitions                                                      *
 *                                                                                  *
 ***********************************************************************************/
/**
    @brief  One-time initialization of timer.

    @details
            - Set up the periodic timer-0 for kernel.
            - Set up the delay counter timer-1

    @param[in]  void

    @return     void
**/
DRAM_CODE
void TraceLog_OneTimeInit(uint32_t initBootMode)
{
    #if 0
    smTraceLogMngInfo.state           = TRACELOG_ST_PROGRAMMABLE;
    smTraceLogMngInfo.serialNumber    = 0; /** @note: This value will be over written the latest value in NOR during initialization */
    smTraceLogWinState.recording[0]   = 0;
    smTraceLogWinState.recording[1]   = 0;
    smTraceLogWinState.programming[0] = 0;
    smTraceLogWinState.programming[1] = 0;
    #endif

    smTraceLogCtrl.wr.curCpuId        = TRACELOG_UNKNOWN_CPUID;
    smTraceLogCtrl.wr.curSlotId       = TRACELOG_UNKNOWN_SLOTID;
    smTraceLogCtrl.wr.waiting         = false;
    smTraceLogCtrl.wr.pCmd            = NULL;

    smTraceLogCtrl.rd.curPage         = 0;
    smTraceLogCtrl.rd.curBuffAddr     = NULL;
    smTraceLogCtrl.rd.restOfPageNum   = 0;
    smTraceLogCtrl.rd.restoreState    = TRACELOG_ST_UNKNOWN;
    smTraceLogCtrl.rd.waiting         = false;
    smTraceLogCtrl.rd.pCmd            = NULL;

#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    /* Block info Initialize */
    TraceLogBlock_Init(initBootMode); 
#endif
}

DRAM_CODE
TraceLogRet_t TraceLog_EntryRead(const MsgTraceLog_t* pMsg)
{
    uint32_t readBufAddr = pMsg->rd.bufferAddr;
    uint32_t startPageId = pMsg->rd.serialPageId;
    uint32_t readPageNum = pMsg->rd.numberOfPage;
    Error_t error;
    MsgTraceLog_t rspMsg;

    ASSERT(IsInTraceLogSubState(TRACELOG_ST_SUB_READABLE));

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] EntryRead (0) Start readBufAddr=%x / startPageId=%x / readPageNum=%x \n",readBufAddr,startPageId,readPageNum));

    if ((startPageId >= TRACELOG_DDR_START_PAGE_ID + TRACELOG_DDR_PAGE_NUM) ||
        (startPageId + readPageNum > TRACELOG_DDR_START_PAGE_ID + TRACELOG_DDR_PAGE_NUM) ||
        (readBufAddr == NULL) ||
        (readPageNum == 0))
    {
        /** Out of Range*/
        /** Send Response with error */
        memcpy(&rspMsg, pMsg, sizeof(MsgTraceLog_t));
        rspMsg.error = cEcOutOfRange;
        if (TraceLogUtil_SendTraceMsg(cExAd_SqTraceLogRead, &rspMsg, sizeof(MsgTraceLog_t)) == cEcError)
        {
            /** Keep response msg to wait for next call*/
            return GetReturn_CallAgain(cEcOutOfRange);
        }

        return GetReturn_StopOneShot(cEcOutOfRange);
    }
    else if (startPageId >= TRACELOG_DDR_START_PAGE_ID)
    {
        /** Start DDR Copy */
        /**
         *  Check if all CPU state is not recording
         *  If any CPU state is recording, wait here, then set TraceLog State to ReadingDDR
         */
        uint32_t restoreState;
        while ((restoreState = UpdateReadingDDRState()) == TRACELOG_ST_UNKNOWN)
            if (PLP_GET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())) == PLP_DISCHARGE)
                return GetReturn_StopOneShot(cEcNoError);

        error = TraceLog_ReadDDR(readBufAddr, startPageId, readPageNum);

        memcpy(&rspMsg, pMsg, sizeof(MsgTraceLog_t));
        rspMsg.error = error;
        if (TraceLogUtil_SendTraceMsg(cExAd_SqTraceLogRead, &rspMsg, sizeof(MsgTraceLog_t)) == cEcError)
        {
            /** Keep response msg to wait for next call*/
            return GetReturn_CallAgain(cEcNoError);
        }
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR]State during ReadDDR 0x%x n",TraceLog_GetState()));
        /** restore TraceLog state */
        SetTraceLogState(restoreState);
        return GetReturn_StopOneShot(error);
    }
    else
    {
        /** Start NAND Read */
        smTraceLogCtrl.rd.restoreState  = SetTraceLogState(TRACELOG_ST_READING_NAND);
        smTraceLogCtrl.rd.curPage       = startPageId;
        smTraceLogCtrl.rd.curBuffAddr   = readBufAddr;
        smTraceLogCtrl.rd.restOfPageNum = readPageNum;
        smTraceLogCtrl.rd.pCmd          = pMsg;

        error = TraceLog_ReadNAND(readBufAddr, startPageId);
        if (error != cEcNoError)
        {
            SetTraceLogState(smTraceLogCtrl.rd.restoreState);
            return GetReturn_CallAgain(cEcNoError);
        }
        return GetReturn_StartSequence(error);
    }
}

DRAM_CODE
TraceLogRet_t TraceLog_DoRead(const MsgReqCq_t* pMsg)
{
    MsgTraceLog_t rspMsg;
    Error_t error;

    ASSERT(smTraceLogCtrl.rd.curPage <= TRACELOG_DDR_START_PAGE_ID + TRACELOG_DDR_PAGE_NUM);
    ASSERT(smTraceLogCtrl.rd.restOfPageNum >= 1);

    Debug_Log(cLogTraceLog, cLogDebug, ("[TR] DoRead (0) Start restoreState=%x / curPage=%x / curBuffAddr=%x / restOfPageNum=%x\n",
                smTraceLogCtrl.rd.restoreState, smTraceLogCtrl.rd.curPage,
                smTraceLogCtrl.rd.curBuffAddr, smTraceLogCtrl.rd.restOfPageNum));

    if (smTraceLogCtrl.rd.waiting == false)
    {
        /** If smTraceLogCtrl.rd.waiting == true,
         *  it means that TraceLogBlock_ReadFinish() has already called.
         *  Thus needless to call TraceLogBlock_ReadFinish() again.
         **/
        TraceLogBlock_ReadFinish(pMsg);    /** Notify NAND read completion to TraceLogBlock */
    }

    if (pMsg->reqHdr.status)
    {
        #if 0
        /** Make message in Read Data when read error accepted. */
        ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[3] = TRACELOG_READ_ERROR_MSG[0];
        ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[2] = TRACELOG_READ_ERROR_MSG[1];
        ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[1] = TRACELOG_READ_ERROR_MSG[2];
        ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[0] = TRACELOG_READ_ERROR_MSG[3];
        #endif
        if (smTraceLogCtrl.rd.curBuffAddr != NULL)
        {
            MEM_CLR((void *)(smTraceLogCtrl.rd.curBuffAddr - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR), TRACELOG_WIN_SIZE);
        }
    }

    if (smTraceLogCtrl.rd.restOfPageNum == 1)
    {
        /** The last page is releady read */
        /** Send Response */
        memcpy(&rspMsg, smTraceLogCtrl.rd.pCmd, sizeof(MsgTraceLog_t));
        rspMsg.error = cEcNoError;
        rspMsg.hdr.b.opCode = cTraceLogRead;
        if (TraceLogUtil_SendTraceMsg(cExAd_SqTraceLogRead, &rspMsg, sizeof(MsgTraceLog_t)) == cEcError)
        {
            /** Set waiting flag for skipping TraceLogBlock_ReadFinish() */
            smTraceLogCtrl.rd.waiting       = true;
            /** Keep response msg to wait for next call */
            return GetReturn_CallAgain(cEcNoError);
        }
        SetTraceLogState(smTraceLogCtrl.rd.restoreState);
        smTraceLogCtrl.rd.curBuffAddr  = NULL;
        smTraceLogCtrl.rd.restoreState = TRACELOG_ST_UNKNOWN;
        smTraceLogCtrl.rd.waiting      = false;
        smTraceLogCtrl.rd.pCmd         = NULL;
        return GetReturn_StopSequence(cEcNoError);
    }

    if (smTraceLogCtrl.rd.curPage + 1 == TRACELOG_DDR_START_PAGE_ID)
    {
        /** Start DDR Copy */
        /**
         *  Check if all CPU state is not recording
         *  If any CPU state is redording, wait here, then set TraceLog State to ReadingDDR
         */
        while (UpdateReadingDDRState() == TRACELOG_ST_UNKNOWN)
            if (PLP_GET_STATUS((HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())) == PLP_DISCHARGE)
                return GetReturn_StopSequence(cEcNoError);

        error = TraceLog_ReadDDR(smTraceLogCtrl.rd.curBuffAddr + TRACELOG_WIN_SIZE,
                                smTraceLogCtrl.rd.curPage + 1, smTraceLogCtrl.rd.restOfPageNum - 1);

        memcpy(&rspMsg, smTraceLogCtrl.rd.pCmd, sizeof(MsgTraceLog_t));
        rspMsg.error = cEcNoError;
        rspMsg.hdr.b.opCode = cTraceLogRead;
        if (TraceLogUtil_SendTraceMsg(cExAd_SqTraceLogRead, &rspMsg, sizeof(MsgTraceLog_t)) == cEcError)
        {
            /** Set waiting flag for skipping TraceLogBlock_ReadFinish() */
            smTraceLogCtrl.rd.waiting       = true;
            /** Keep response msg to wait for next call*/
            return GetReturn_CallAgain(cEcNoError);
        }
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR]State during ReadDDR 0x%x n",TraceLog_GetState()));
        /** restore TraceLog state */
        SetTraceLogState(smTraceLogCtrl.rd.restoreState);
        smTraceLogCtrl.rd.curBuffAddr  = NULL;
        smTraceLogCtrl.rd.restoreState = TRACELOG_ST_UNKNOWN;
        smTraceLogCtrl.rd.waiting      = false;
        smTraceLogCtrl.rd.pCmd         = NULL;
        return GetReturn_StopSequence(error);
    }
    else
    {
        /** Continue NAND Read */
        smTraceLogCtrl.rd.restOfPageNum--;
        smTraceLogCtrl.rd.curPage++;
        smTraceLogCtrl.rd.curBuffAddr += TRACELOG_WIN_SIZE;
        smTraceLogCtrl.rd.waiting = false;
        error = TraceLog_ReadNAND(smTraceLogCtrl.rd.curBuffAddr, smTraceLogCtrl.rd.curPage);
        if (error != cEcNoError)
        {
            #if 0
            /** Make message in Read Data when read error accepted. */
            ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[3] = TRACELOG_READ_ERROR_MSG[0];
            ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[2] = TRACELOG_READ_ERROR_MSG[1];
            ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[1] = TRACELOG_READ_ERROR_MSG[2];
            ((uint8_t*)((uint32_t)smTraceLogCtrl.rd.curBuffAddr | TRACELOG_DDR_M7_TO_R8_REMAP_BIT))[0] = TRACELOG_READ_ERROR_MSG[3];
            #endif
            if (smTraceLogCtrl.rd.curBuffAddr != NULL)
            {
                MEM_CLR((void *)(smTraceLogCtrl.rd.curBuffAddr - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR), TRACELOG_WIN_SIZE);
            }
            return GetReturn_CallAgain(cEcNoError);
        }
        return GetReturn_ContinueSequence(error);
    }
}

DRAM_CODE
Error_t TraceLog_ReadDDR(uint32_t readBufAddr, uint32_t startPageId, uint32_t readPageNum)
{
    TraceLogWindow_t *pSrc;
    TraceLogWindow_t *pDst;
    uint32_t slotId;
    uint32_t cpuId;
    uint32_t winId;
    uint32_t winPageId;
    uint32_t winStartPageId;

    pDst = (TraceLogWindow_t *)TRACELOG_DDR_REMAP(readBufAddr);
    winStartPageId = startPageId - TRACELOG_DDR_START_PAGE_ID;
    for (winPageId = winStartPageId; winPageId < winStartPageId + readPageNum; winPageId++, pDst++)
    {
        /** convert from pageId to window location */
        slotId = (winPageId / TRACELOG_NUM_OF_WIN) % TRACELOG_NUM_OF_SLOT;
        cpuId = (winPageId / (TRACELOG_NUM_OF_SLOT * TRACELOG_NUM_OF_WIN));
        winId = (winPageId % TRACELOG_NUM_OF_WIN);
        pSrc = &((TraceLogWindow_t *)TRACELOG_DDR_REMAP(smpTraceLogWinAddr))
                   [(cpuId * TRACELOG_NUM_OF_SLOT * TRACELOG_NUM_OF_WIN) + (slotId * TRACELOG_NUM_OF_WIN) + winId];
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR] pSrc %x slotId %x cpuId %x winId = %x\n",pSrc,slotId,cpuId,winId));

        MEM_COPY(pDst, pSrc, TRACELOG_WIN_SIZE); /** @note check memcpy() */
    }

    return cEcNoError;
}

DRAM_CODE
Error_t TraceLog_ReadNAND(uint32_t readBufAddr, uint32_t pageId)
{
    return TraceLogBlock_Read(pageId, (uint32_t*)readBufAddr);
}

DRAM_CODE
TraceLogRet_t TraceLog_EntryProgramWindow(const MsgTraceLog_t *pMsg)
{
    Error_t error;
    TraceLogRet_t ret;
    uint32_t cpuId = pMsg->wr.cpuId;
    uint32_t slotId = pMsg->wr.slot;

    ASSERT(IsInTraceLogSubState(TRACELOG_ST_PROGRAMMABLE));

    if (!TraceLogWindow_HaveFullWindow(cpuId, slotId))
    {
        return GetReturn_StopOneShot(cEcNoError);
    }

    if (StartProgramWindow(cpuId, slotId, FALSE) != cEcNoError)
    {
        Debug_Log(cLogTraceLog, cLogDebug, ("StartProgramWindow ERR\n"));
        return GetReturn_CallAgain(cEcInProgress);
    }

    SetTraceLogState(TRACELOG_ST_WINDOWPROGRAMMING);
    smTraceLogCtrl.wr.curCpuId  = cpuId;
    smTraceLogCtrl.wr.curSlotId = slotId;
    smTraceLogCtrl.wr.waiting   = false;

    error = TraceLog_ProgramWindow(cpuId, slotId);
    if (error != cEcNoError)
    {
        Debug_Log(cLogTraceLog, cLogDebug, ("ProgramWindow ERR\n"));
        /** Give up to program */
        TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TraceLogWindow_GetNextHead(cpuId, slotId);
        TraceLogBlock_IncrementProgRejectCnt(slotId);
        SetTraceLogState(TRACELOG_ST_PROGRAMMABLE);
        StopProgramWindow(cpuId, slotId);
        return GetReturn_StopOneShot(error);
    }

    return GetReturn_StartSequence(error);
}

DRAM_CODE
TraceLogRet_t TraceLog_DoProgramWindow(const MsgReqCq_t *pMsg)
{
    Error_t error;
    TraceLogRet_t ret;
    uint32_t cpuId = smTraceLogCtrl.wr.curCpuId;
    uint32_t slotId = smTraceLogCtrl.wr.curSlotId;

    if (smTraceLogCtrl.wr.waiting == false)
    {
        /** if smTraceLogCtrl.wr.waiting == true,
         *  it means that TraceLogBlock_ProgramFinish() has already called
         *  then needless to call TraceLogBlock_ProgramFinish() again.
         **/
        TraceLogBlock_ProgramFinish(pMsg);
    }

    ASSERT(smTraceLogMngInfo.state == TRACELOG_ST_WINDOWPROGRAMMING);

    if (pMsg->error)
    {
        /** ret.error       = error; */
        Debug_Log(cLogTraceLog, cLogDebug, ("DoProgramWindow ERR(0x%X) cpuId %d slotId %d \n", pMsg->error,cpuId,slotId));
        /** @note: If there is Full Window, no need to program the rest of window
         *         Because one window is opened here, the rest of window will be programmed in future.
         */
        TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TraceLogWindow_GetNextHead(cpuId, slotId);

        SetTraceLogState(TRACELOG_ST_PROGRAMMABLE);
        smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
        smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
        smTraceLogCtrl.wr.waiting   = false;
        StopProgramWindow(cpuId, slotId);

        return GetReturn_StopSequence(pMsg->error);
    }

    /** One window program is over */
    StopProgramWindow(cpuId, slotId);

    /** Update head of Window */
    if (smTraceLogCtrl.wr.waiting == false)
    {
        Debug_Log(cLogTraceLog, cLogDebug, ("DoProgramWindow waiting(0x%X) cpuId %d slotId %d \n", (smTraceLogCtrl.wr.waiting),cpuId,slotId));
        /** if smTraceLogCtrl.wr.waiting == true,
         *  it means that TraceLogWindow_GetNextHead() has already called
         *  then needless to call TraceLogWindow_GetNextHead().
         **/
        TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TraceLogWindow_GetNextHead(cpuId, slotId);
    }

    if (TraceLogWindow_HaveFullWindow(cpuId, slotId))
    {
        /** Rest of programmable Window in Window Set */
        if (StartProgramWindow(cpuId, slotId, FALSE) != cEcNoError)
        {
            /** Set waiting flag for skipping TraceLogWindow_GetNextHead() and TraceLogBlock_ProgramFinish() next time */
            smTraceLogCtrl.wr.waiting = true;
            return GetReturn_CallAgain(cEcInProgress);
        }
        Debug_Log(cLogTraceLog, cLogDebug, ("DoProgramWindow TraceLog_ProgramWindow() cpuId %d slotId %d \n",cpuId,slotId));
        smTraceLogCtrl.wr.waiting   = false;
        error = TraceLog_ProgramWindow(cpuId, slotId);
        if (error != cEcNoError)
        {
            /**
             * Give up to program
             */
            TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TraceLogWindow_GetNextHead(cpuId, slotId);

            TraceLogBlock_IncrementProgRejectCnt(slotId);
            SetTraceLogState(TRACELOG_ST_PROGRAMMABLE);
            StopProgramWindow(cpuId, slotId);
            smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
            smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
            return GetReturn_StopSequence(error);
        }
        ret = GetReturn_ContinueSequence(cEcNoError);
    }
    else
    {
        Debug_Log(cLogTraceLog, cLogDebug, ("DoProgramWindow NOT TraceLogWindow_HaveFullWindow cpuId %d slotId %d \n",cpuId,slotId));
        /** No programmable Window in Window Set */
        SetTraceLogState(TRACELOG_ST_PROGRAMMABLE);
        smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
        smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
        smTraceLogCtrl.wr.waiting   = false;
        StopProgramWindow(cpuId, slotId);
        ret = GetReturn_StopSequence(cEcNoError);
    }

    return ret;
}

DRAM_CODE
Error_t TraceLog_ProgramWindow(uint32_t cpuId, uint32_t slotId)
{
    TraceLogWindow_t *writeBufAddr;
    Error_t error;

    writeBufAddr = (TraceLogWindow_t*)&TRACELOG_CPU_WIN_SET_ADDR(cpuId, slotId);
    writeBufAddr += TRACELOG_CPU_WIN_HEAD(cpuId, slotId);
    ((TraceLogWinHeader_t*)writeBufAddr)->serialNo = smTraceLogMngInfo.serialNumber;

    error = TraceLogBlock_Program((uint32_t*)((uint32_t)writeBufAddr & ~TRACELOG_DDR_M7_TO_R8_REMAP_BIT), TRACELOG_WIN_SIZE, slotId);
    if (error == cEcNoError)
    {
        smTraceLogMngInfo.serialNumber++;
    }
    return error;
}

DRAM_CODE
Error_t StartProgramWindow(uint32_t cpuId, uint32_t slotId, bool moveTail)
{
    uint32_t recordingState;
    Error_t  result;

    BEGIN_MULTI_CS((uint32_t)cSpinLockTraceLog);

    recordingState = GetWinRecordingState(slotId);

    if (recordingState & TRACELOG_LOCAL_WIN_HEAD_BIT(slotId))
    {
        /**
         * Now this window is recording, give up to program.
         **/
        Debug_Log(cLogTraceLog, cLogDebug, ("StartProgramWindow ERR(RS:0x%X)\n",recordingState));
        END_MULTI_CS((uint32_t)cSpinLockTraceLog);
        return cEcInProgress;
    }
    if (!IsInTraceLogSubState(TRACELOG_ST_PROGRAMMABLE)
     && !IsInTraceLogSubState(TRACELOG_ST_SUB_PROGRAMMING))
    {
        Debug_Log(cLogTraceLog, cLogDebug, ("StartProgramWindow ERR\n"));
        /** Give up to record because it is not programmable state */
        END_MULTI_CS((uint32_t)cSpinLockTraceLog);
        return cEcInProgress;
    }

    if (moveTail == true)
    {
        /** moveTail == true means that Window Head should update to new window */
        /** Switch Window */
        /** Window tail is updated in TraceLogWindow_SwitchLocalWindow() */
        result = TraceLogWindow_SwitchWindow(cpuId, slotId);
        ASSERT(result == cEcNoError);
    }

    SetProgrammingState(cpuId, slotId);
    END_MULTI_CS((uint32_t)cSpinLockTraceLog);

    return cEcNoError;
}

DRAM_CODE
void StopProgramWindow(uint32_t cpuId, uint32_t slotId)
{
    BEGIN_MULTI_CS((uint32_t)cSpinLockTraceLog);
    ResetProgrammingState(cpuId, slotId);
    END_MULTI_CS((uint32_t)cSpinLockTraceLog);
}


DRAM_CODE
TraceLogRet_t TraceLog_EntryFlush(const MsgTraceLog_t *pMsg)
{
    ASSERT(IsInTraceLogSubState(TRACELOG_ST_PROGRAMMABLE));
    return TraceLog_EntryFlushCommon(pMsg, TRACELOG_ST_FLUSHING, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogFlushShutdown, TracelogSnapshot_NorWrite);
}

DRAM_CODE
TraceLogRet_t TraceLog_DoFlush(const MsgReqCq_t *pMsg)
{
    ASSERT(smTraceLogMngInfo.state == TRACELOG_ST_FLUSHING);
    return TraceLog_DoFlushCommon(pMsg, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogFlushShutdown, TracelogSnapshot_NorWrite);
}

DRAM_CODE
TraceLogRet_t TraceLog_EntryShutDown(const MsgTraceLog_t *pMsg)
{
    ASSERT(IsInTraceLogSubState(TRACELOG_ST_PROGRAMMABLE));
    return TraceLog_EntryFlushCommon(pMsg, TRACELOG_ST_SHUTTING, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogFlushShutdown, TracelogSnapshot_NorWrite);
}

DRAM_CODE
TraceLogRet_t TraceLog_DoShutDown(const MsgReqCq_t *pMsg)
{
    ASSERT(smTraceLogMngInfo.state == TRACELOG_ST_SHUTTING);
    return TraceLog_DoFlushCommon(pMsg, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogFlushShutdown, TracelogSnapshot_NorWrite);
}

DRAM_CODE
TraceLogRet_t TraceLog_EntryActive(const MsgTraceLog_t *pMsg)
{
    ASSERT(IsInTraceLogSubState(TRACELOG_ST_INACTIVE));
    return TraceLog_EntryFlushCommon(pMsg, TRACELOG_ST_RESTORING, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogActive, NULL);
}

DRAM_CODE
TraceLogRet_t TraceLog_DoActive(const MsgReqCq_t *pMsg)
{
    ASSERT(smTraceLogMngInfo.state == TRACELOG_ST_RESTORING);
    return TraceLog_DoFlushCommon(pMsg, TRACELOG_ST_PROGRAMMABLE, cExAd_SqTraceLogActive, NULL);
}

/**
    @brief  Program all Windows to NAND

    @details
            - This is common function between Flush and Shutdown.
            - The differences are picked up as parameters.

    @param[in]  pMsg          : Pointer to Flush or Shutdown request
    @param[in]  nextState     : Next state when Flush or Shutdown is finished
    @param[in]  skipState     : Next next state when program window is nothing.
    @param[in]  ipcSqId       : IPC to be returnd
    @param[in]  postFlushFunc : Function which will be called at end of Shudown(save management data)

    @retval cEcNoError:     Read data has copied to Telemetry Buffer.
    @retval cEcOutOfRange:  Parameter is out of range
    @retval cEcInProgress:  Rejected by current status
**/
DRAM_CODE
TraceLogRet_t TraceLog_EntryFlushCommon(const MsgTraceLog_t* pMsg, uint32_t nextState, uint32_t skipState, EgIpcSqId_t ipcSqId, Error_t (*postFlushFunc)(void))
{
    MsgTraceLog_t rspMsg;
    Error_t error;
    TraceLogRet_t ret;
    TraceLog_WinSet_t winSetId;
    bool    moveTail;
    uint32_t restoreState;

    /** Find first data in Windows */
    winSetId = GetNextWindowSetWithData(0, 0);

    if (winSetId.cpuId == TRACELOG_UNKNOWN_CPUID || winSetId.slotId == TRACELOG_UNKNOWN_SLOTID)
    {
        /** No Window to Flush */
        if (smTraceLogCtrl.wr.waiting == false)
        {
            /* Execute Nor Write if necessary. */
            if (postFlushFunc != NULL) {
                postFlushFunc();
            }
        }

        /** Send Response */
        memcpy(&rspMsg, pMsg, sizeof(MsgTraceLog_t));
        rspMsg.error = cEcNoError;

        #if (TRACELOG_SPOR_ENABLE)
        if (rspMsg.hdr.b.opCode != cTraceLogSpor)
        #endif
        {
            if (TraceLogUtil_SendTraceMsg(ipcSqId, &rspMsg, sizeof(MsgTraceLog_t)) != cEcNoError)
            {
                Debug_Log(cLogTraceLog, cLogError, ("[TR]Comp Send Fail \n"));
                /** Keep response msg to wait for next call*/
                smTraceLogCtrl.wr.waiting = true;
                return GetReturn_CallAgain(cEcNoError);
            }
        }

        Debug_Log(cLogTraceLog, cLogDebug, ("[TR]No Window to Flush \n"));
        /** The last slot was already programmed */
        SetTraceLogState(skipState);    /* Should update to TRACELOG_ST_PROGRAMMABLE or TRACELOG_ST_INACTIVE */
        smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
        smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
        smTraceLogCtrl.wr.waiting   = false;
        smTraceLogCtrl.wr.pCmd      = NULL;

        return GetReturn_StopOneShot(cEcNoError);
    }

    /** Check if Head == Tail, If so, move tail for program in StartProgramWindow() on purpose */
    moveTail = !TraceLogWindow_HaveFullWindow(winSetId.cpuId, winSetId.slotId);

    error = StartProgramWindow(winSetId.cpuId, winSetId.slotId, moveTail);
    if (error == cEcInProgress)
    {
        /**
         * It is possible to call GetReturn_CallAgain() after StartProgramWindow(),
         * because StartProgramWindow() has not update any variable yet.
         **/
        return GetReturn_CallAgain(cEcInProgress);
    }
    restoreState = SetTraceLogState(nextState); /* Should update to TRACELOG_ST_FLUSHING or TRACELOG_ST_SHUTTING */

    smTraceLogCtrl.wr.curCpuId  = winSetId.cpuId;
    smTraceLogCtrl.wr.curSlotId = winSetId.slotId;
    smTraceLogCtrl.wr.waiting   = false;
    smTraceLogCtrl.wr.pCmd      = pMsg;

    error = TraceLog_ProgramWindow(winSetId.cpuId, winSetId.slotId);
    if (error != cEcNoError)
    {
        /*
            Call Again
        */
        SetTraceLogState(restoreState);    /* Restore state. */
        smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
        smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
        smTraceLogCtrl.wr.waiting   = false;
        smTraceLogCtrl.wr.pCmd      = NULL;
        return GetReturn_CallAgain(error);
    }
    return GetReturn_StartSequence(cEcNoError);
}

DRAM_CODE
TraceLogRet_t TraceLog_DoFlushCommon(const MsgReqCq_t* pMsg, uint32_t nextState, EgIpcSqId_t ipcSqId, Error_t (*postFlushFunc)(void))
{
    MsgTraceLog_t rspMsg;
    Error_t error;
    TraceLogRet_t ret;
    TraceLog_WinSet_t winSetId;
    uint32_t cpuId = smTraceLogCtrl.wr.curCpuId;
    uint32_t slotId = smTraceLogCtrl.wr.curSlotId;
    bool    moveTail;

    if (smTraceLogCtrl.wr.waiting == false)
    {
        /** if smTraceLogCtrl.wr.waiting == true,
         *  it means that TraceLogBlock_ProgramFinish() has already called
         *  then needless to call TraceLogBlock_ProgramFinish() again.
         **/
        TraceLogBlock_ProgramFinish(pMsg);
    }

    if (pMsg->error)
    {
        Debug_Log(cLogTraceLog, cLogError, ("[TR] DoFlushCommon ERR(0x%X) cpuId %d slotId %d \n", pMsg->error,cpuId,slotId));
    }

    StopProgramWindow(cpuId, slotId);

    /** Update Windows */
    TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TraceLogWindow_GetNextHead(cpuId, slotId);

    /** Find next data in Windows */
    winSetId = GetNextWindowSetWithData(cpuId, slotId);

    if (winSetId.cpuId == TRACELOG_UNKNOWN_CPUID || winSetId.slotId == TRACELOG_UNKNOWN_SLOTID)
    {
        if (smTraceLogCtrl.wr.waiting == false)
        {
            /* Execute Nor Write if necessary. */
            if (postFlushFunc != NULL) {
                postFlushFunc();
            }
        }
        /** Send Response */
        memcpy(&rspMsg, smTraceLogCtrl.wr.pCmd, sizeof(MsgTraceLog_t));
        rspMsg.error = cEcNoError;

        #if (TRACELOG_SPOR_ENABLE)
        if (rspMsg.hdr.b.opCode != cTraceLogSpor)
        #endif
        {
            if (TraceLogUtil_SendTraceMsg(ipcSqId, &rspMsg, sizeof(MsgTraceLog_t)) != cEcNoError)
            {
                /**
                 * Keep response msg to wait for next call
                 * It is possible to call this function again, because global variables is not updated yet.
                 **/
                smTraceLogCtrl.wr.waiting = true;
                return GetReturn_CallAgain(cEcNoError);
            }
        }

        /** The last slot was already programmed */
        Debug_Log(cLogTraceLog, cLogDebug, ("[TR] Notification of completion. status change to 0x%04x\n", nextState));
        SetTraceLogState(nextState);    /* Should update to TRACELOG_ST_PROGRAMMABLE or TRACELOG_ST_INACTIVE */
        smTraceLogCtrl.wr.curCpuId  = TRACELOG_UNKNOWN_CPUID;
        smTraceLogCtrl.wr.curSlotId = TRACELOG_UNKNOWN_SLOTID;
        smTraceLogCtrl.wr.waiting   = false;
        smTraceLogCtrl.wr.pCmd      = NULL;

        ret = GetReturn_StopSequence(cEcNoError);
    }
    else
    {
        /** if Head == Tail, move tail for program in StartProgramWindow() on purpose */
        moveTail = !TraceLogWindow_HaveFullWindow(winSetId.cpuId, winSetId.slotId);

        error = StartProgramWindow(winSetId.cpuId, winSetId.slotId, moveTail);
        if (error == cEcInProgress)
        {
            /**
             * It is possible to call GetReturn_CallAgain() after StartProgramWindow(),
             * because StartProgramWindow() has not update any variable yet.
             **/
            smTraceLogCtrl.wr.waiting   = true;
            return GetReturn_CallAgain(cEcInProgress);
        }
        /** Go next window */
        smTraceLogCtrl.wr.curCpuId  = winSetId.cpuId;
        smTraceLogCtrl.wr.curSlotId = winSetId.slotId;

        error = TraceLog_ProgramWindow(winSetId.cpuId, winSetId.slotId);
        if (error != cEcNoError)
        {
            /*
                Give up to program & Call Again.
                Fail to program request.
            */
            smTraceLogCtrl.wr.waiting   = true;
            TraceLogBlock_IncrementProgRejectCnt(winSetId.slotId);
            return GetReturn_CallAgain(error);
        }
        smTraceLogCtrl.wr.waiting   = false;
        ret = GetReturn_ContinueSequence(error);
    }
    return ret;
}

DRAM_CODE
TraceLogRet_t TraceLog_ExitErase(const MsgReqCq_t* pMsg)
{
    Error_t res;
    res = TraceLogBlock_EraseFinish(pMsg);
    if (res == cEcOutOfResources)
    {
        TraceLog_MakeEmptyWindowSetForSlot(smTraceLogCtrl.wr.curSlotId);
    }
    return GetReturn_CompleteResponse(cEcNoError);
}

/***********************************************************************************
 *                                                                                  *
 * Private Function Definitions                                                     *
 *                                                                                  *
 ***********************************************************************************/
DRAM_CODE
static ATTR_ALWAYS_INLINE uint32_t SetTraceLogState(uint32_t tracelogState)
{
    uint32_t restoreState = smTraceLogMngInfo.state;
    smTraceLogMngInfo.state = tracelogState;

    return restoreState;
}

static ATTR_ALWAYS_INLINE bool IsInTraceLogSubState(uint32_t subState)
{
    uint32_t curSubState = smTraceLogMngInfo.state & ~TRACELOG_ST_MSK;

    if (curSubState & subState)
    {
        return true;
    }

    return false;
}


static ATTR_ALWAYS_INLINE void SetProgrammingState(uint32_t cpuid, uint32_t slotId)
{
    smTraceLogWinState.programming[slotId] |= TRACELOG_WIN_HEAD_BIT(cpuid, slotId);
    Debug_Log(cLogTraceLog, cLogDebug, ("ProgrammingST[%d](0x%x)\n", slotId, smTraceLogWinState.programming[slotId]));
}

static ATTR_ALWAYS_INLINE void ResetProgrammingState(uint32_t cpuid, uint32_t slotId)
{
    smTraceLogWinState.programming[slotId] = 0x00;
}

/**
    @brief  Check all cpu state and set DDR Reading state.

    @details
            - Wait for all CPU are not recording.
            - Then set Set TRACELOG_ST_READING_DDR

    @param[in]  void

    @return     ex-Trcelog state
**/
static ATTR_ALWAYS_INLINE uint32_t UpdateReadingDDRState(void)
{
    uint32_t restoreState;

    BEGIN_MULTI_CS((uint32_t)cSpinLockTraceLog);

    /** Check if all CPU finish recording or not */
    if (GetWinRecordingState(0) != 0x0000 || GetWinRecordingState(1) != 0x0000)
    {
        END_MULTI_CS((uint32_t)cSpinLockTraceLog);

        return TRACELOG_ST_UNKNOWN;
    }

    restoreState = SetTraceLogState(TRACELOG_ST_READING_DDR);

    END_MULTI_CS((uint32_t)cSpinLockTraceLog);

    return restoreState;
}

/**
    @brief  Find next window which has programable data.

    @details
            - Find from startCpuId and startSlotIdWaite to end of windows.
            - Even if window is not full, check data in the window
            - If found, return the cpuId and slotId
            - If not found, return unknown Id

    @param[in]  startCpuId:  Start of cpuId to find
    @param[in]  startSlotId: Start of slotId to find

    @return     Set of cpuId and slotId of window which has programmable data.
**/
DRAM_CODE
static TraceLog_WinSet_t GetNextWindowSetWithData(uint32_t startCpuId, uint32_t startSlotId)
{
    uint32_t cpuId;
    uint32_t slotId;
    TraceLog_WinSet_t ret;

    ret.cpuId = TRACELOG_UNKNOWN_CPUID;
    ret.slotId = TRACELOG_UNKNOWN_SLOTID;

    for (cpuId = startCpuId; cpuId < TRACELOG_NUM_OF_CPU; cpuId++)
    {
        for (slotId = startSlotId; slotId < TRACELOG_NUM_OF_SLOT; slotId++)
        {
            if (TraceLogWindow_HaveFullWindow(cpuId, slotId) == true || TraceLogWindow_IsDataInActiveWindow(cpuId, slotId) == true)
            {
                ret.cpuId = cpuId;
                ret.slotId = slotId;
                return ret;
            }
        }
        startSlotId = 0;
    }

    return ret;
}

/**
    @brief  Decide TraceLogMain behavior by return value.

    @details
            - StopOneShot:      Finish Command Message without sequential procedure
            - StartSequence:    Start Command Message with sequential procedure
            - StopSequence:     Finish Command Message with sequential procedure
            - ContinueSequence: Continue Command Message with sequential procedure
            - CallAgain:        Try again to call for the Command Message

    @param[in]  error:  error code to pass to TraceLogMain

    @return     Set of IPC handling and error code
**/
static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StopOneShot(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_POP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_NOP;
    return ret;
}

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StartSequence(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_KEEP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_NOP;
    return ret;
}

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_StopSequence(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_POP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_POP;
    return ret;
}

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_ContinueSequence(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_KEEP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_POP;
    return ret;
}

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_CallAgain(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_KEEP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_KEEP;
    return ret;
}

static ATTR_ALWAYS_INLINE TraceLogRet_t GetReturn_CompleteResponse(Error_t error)
{
    TraceLogRet_t ret;
    ret.error = error;
    ret.reqMsgAct = TRACELOG_RET_MSGACT_NOP;
    ret.rspMsgAct = TRACELOG_RET_MSGACT_POP;
    return ret;
}

static ATTR_ALWAYS_INLINE void TraceLog_MakeEmptyWindowSetForSlot(uint32_t slotId)
{
    uint32_t cpuId;
    for (cpuId = 0; cpuId < TRACELOG_NUM_OF_CPU; cpuId++)
    {
        TRACELOG_CPU_WIN_HEAD(cpuId, slotId) = TRACELOG_CPU_WIN_TAIL(cpuId, slotId) = 0;
        TRACELOG_CPU_WIN_OFFSET(cpuId, slotId) = 0;
    }
}

DRAM_CODE
void TraceLogBlock_ClearTraceLog(void)
{
    smTraceLogMngInfo.state           = TRACELOG_ST_PROGRAMMABLE;
    smTraceLogMngInfo.serialNumber    = 0; 
    smTraceLogWinState.recording[0]   = 0;
    smTraceLogWinState.recording[1]   = 0;
    smTraceLogWinState.programming[0] = 0;
    smTraceLogWinState.programming[1] = 0;

    smTraceLogCtrl.wr.curCpuId        = 0xFF;
    smTraceLogCtrl.wr.curSlotId       = 0xFF;
    smTraceLogCtrl.wr.waiting         = false;
    smTraceLogCtrl.wr.pCmd            = NULL;

    smTraceLogCtrl.rd.curPage         = 0;
    smTraceLogCtrl.rd.curBuffAddr     = NULL;
    smTraceLogCtrl.rd.restOfPageNum   = 0;
    smTraceLogCtrl.rd.restoreState    = TRACELOG_ST_UNKNOWN;
    smTraceLogCtrl.rd.waiting         = false;
    smTraceLogCtrl.rd.pCmd            = NULL;

    extern TracelogInfo_t* pTracelogInfo;
    MEM_CLR((void*)pTracelogInfo, sizeof(TracelogInfo_t));
    TraceLogBlock_Erase((uint16_t)pTracelogInfo->eraseReqBlkId, TRUE);

    smTraceLogMngInfo.serialNumber = pTracelogInfo->serialNumber;
}