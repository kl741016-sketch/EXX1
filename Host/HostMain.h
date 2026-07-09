// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

#pragma once

//=============================================================================
//
//! @file
//! @brief Host Protocol module
//!
//=============================================================================
#include "SysTypes.h"
#include "Host.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "TcgCommon.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

#define MAX_MCOD_COUNT_ONE_SHOT         (32)
#define MCOD_MAX_BYTE_COUNT_ONE_SHOT    (MAX_MCOD_COUNT_ONE_SHOT * sizeof(McodCqEntry_t) * cMcodCmdTypeEnd)

#define HOST_IO_INITIAL_TIMEOUT         (5 * 60 * 1000)

#define GET_BUFF_IPCC_CID(M)            (U32_TO_U16_L(M))
#define GET_BUFF_IPCC_OP(M)             (U32_TO_U16_H(M))

#define HOST_PLP_CHECK_TIMEOUT          (40000)
#define HOST_PLP_CHECK_WDT              (8000)

#define HOST_CMD_STATE_ENABLE           (TRUE)

#if HOST_CMD_STATE_ENABLE
    #define HCMD_SET_STATE(C, S)            ((C)->state = S)
    #define HCMD_STATE(I)                   (gHostProMgr.gHostIoCmd[I].state)
#else
    #define HCMD_SET_STATE(C, S)
    #define HCMD_STATE(C)
#endif

#define HOST_DATASETMANAGEMENT_QD1         (TRUE)

#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
extern bool gTrimQD1;
#define HOST_TRIM_SET_QD1(B)               (gTrimQD1 = B)
#else
#define HOST_TRIM_SET_QD1(B)                do{}while(0)
#endif

#define HOST_PERF_TUNE_ENABLE              (FALSE)
#if (HOST_PERF_TUNE_ENABLE)
    enum{
        cHc_HostCommandInFiber = 0,
        cHc_HostServiceCpl,
        cHc_HostCommandMcodFiber,
        cHc_HostCommandPendingFiber,
        cHc_HostProtocolIpcFiber,
        cHc_Host_HandleIpcEvent,
        cHc_HostPendingIOHandle,
        cHc_HostServiceLoop,
        cHc_HostCounterMax,
    };
    extern uint32_t gCounterTemp;
    extern uint32_t gCounterServiceTemp;
    extern uint32_t gCounter[cHc_HostCounterMax];
    #define HOST_PERF_GLOBAL_VARIABLE          \
        uint32_t gCounterTemp;                 \
        uint32_t gCounterServiceTemp;          \
        uint32_t gCounter[cHc_HostCounterMax];

    #define BEGIN_HOST_PERF_COUNTER()          gCounterTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_HOST_PERF_COUNTER(X)         gCounter[X]  = HalCpu_ReadPerformanceCounter() - gCounterTemp;
    #define BEGIN_HOST_PERF_COUNTER_MAIN()     gCounterServiceTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_HOST_PERF_COUNTER_MAIN()     gCounter[cHc_HostServiceLoop] = HalCpu_ReadPerformanceCounter() - gCounterServiceTemp;
    #define DUMP_HOST_PERF_COUNTER()           \
    {                                          \
        uint32_t dumpCounterIdx;               \
        D_PRINTF("Host Perf Counter[%d]\n", cHc_HostCounterMax); \
        for(dumpCounterIdx = 0; dumpCounterIdx < cHc_HostCounterMax; dumpCounterIdx++) \
        {                                      \
            D_PRINTF("[%d] %dns\n", dumpCounterIdx, gCounter[dumpCounterIdx]); \
        } \
    }
#else
    #define HOST_PERF_GLOBAL_VARIABLE
    #define BEGIN_HOST_PERF_COUNTER()
    #define STAGE_HOST_PERF_COUNTER(X)
    #define BEGIN_HOST_PERF_COUNTER_MAIN()
    #define STAGE_HOST_PERF_COUNTER_MAIN()
    #define DUMP_HOST_PERF_COUNTER()
#endif

#define HOST_QUEUE_MSG(O, I)        (((O) << 16) | (I))
#define HOST_QUEUE_MSG2OP(M)        (U32_TO_U16_H(M))
#define HOST_QUEUE_MSG2CID(M)       (U32_TO_U16_L(M))

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

enum
{
    cHcqDeleteMCOD = 0,                  ///< Mcod Delete
    cHcqSendCQ,                          ///< Send CQ
    cHcqTypeCount
};

enum
{
    cHcResetCheckPlp = 0,
    cHcResetCheckHost,
    cHcReset2Data0,
    cHcReset2Data1,
    cHcReset2Buff,
    cHcResetHost,
    cHcResetSkipIo,
    cHcResetWaitIoDone,
    cHcResetDone,
};
#define RESET_BMP_MASK        (BIT(cHcReset2Data0) | BIT(cHcReset2Data1) | BIT(cHcReset2Buff))

enum
{
    // cHcFwCommitPauseIo = 0,
    // cHcFwCommitCheckIo,
    cHcFwCommitDownload = 0,
    cHcFwCommitSyncSyIn,
    cHcWaitSyInComplete,
    cHcFwCommitDone,
    cHcFwCommitCount
};

enum
{
    cHcRebootFwPauseIo = 0,
    cHcRebootFwCheckIo,
    cHcRebootFwAction,
    cHcRebootFwSyncBuffer,
    cHcRebootFwWaitBuffer,
    cHcRebootFwSyncOther,
    cHcRebootFwWaitOther,
    cHcRebootFwReLoadSBL,
    cHcRebootFwCount,
};

enum
{
    cHcIoAbortCheckCABM = 0,
    cHcIoAbortDone,
    cHcIoAbortCount,
};

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

#if _CPU_FUNC_ == CPU_FUNC_HOST_MAIN
extern NvmeSsd_t* gSsdTable;
extern uint32_t   gMrkCnt;
extern uint32_t   gWdtAlarmTime;
extern uint8_t    gWdtAlarmTag;
extern uint32_t   gCurrIOcnt;
extern uint32_t   gNewIOcnt;
extern uint32_t   gHostBlinkPattern;
#if (SUPPORT_READ_ONLY_MODE)
extern uint32_t   gReadOnlyMode;
#endif
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern uint64_t     gWriteStartTimerms[NUMBER_OF_HW_IO_CMD];
extern uint64_t     gTrimStartTimerms[NUMBER_OF_HW_IO_CMD];
extern uint64_t     gFlushStartTimerms[NUMBER_OF_HW_IO_CMD];
#endif
#if (TCG_ENABLE)
extern uint8_t    gTcgStatus;
extern uint16_t   gTcgRdLckBmp, gTcgWrLckBmp;
extern sEnabledLockingTable gLockingRangeTable[9];
#endif
//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void Host_StartTask(void);
void Host_PorcPendingQueue(void);
void Host_HandlePlpMarkerSpiFlush(PlpMarkerInfo_t* plpMarker, uint32_t ofset, bool isHeader);
void Host_HandlePlpExceptionDump(void);


typedef struct
{
    uint32_t    stepBmp;
} TraceLogProtocolInitInfo_t;

typedef struct
{
    uint32_t    smCacheAddr;
    uint32_t    smCacheSize;
    uint32_t    smR0BufAddr;
    uint32_t    smR0BufSize;
    uint32_t    smR1BufAddr;
    uint32_t    smR1BufSize;
} TraceLogHostCacheInitInfo_t;
