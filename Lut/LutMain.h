/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file ExtraMain.h
*
* <Header files of ExtraMain >
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
#include "Xor.h"
#include "HalXor.h"
#endif
#include "Fio.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define LUT_SERVICE_IO_PER_LOOP        (32)
#define LUT_FORMAT_TIMEOUT             (2000)


#define LUT_ACK_BUFFER()                {Debug_Log(cLogMediaBuffer, cLogInfo, ("Sync BUFF\n"));  smLutInitFlag = SYNC_BUFFER_W_LUT_FLAG;}
#define LUT_FTL_BUFFER()                {Debug_Log(cLogMediaBuffer, cLogInfo, ("Sync Ftl BUFF\n"));  smLutFtlInitFlag = SYNC_FTL_BUFFER_W_LUT_FLAG;}

#define LUT_GET_MSG_COUNT(O)            (gLutMsgCount[O])
#define LUT_INC_MSG_COUNT(O)            (gLutMsgCount[O]++)
#define LUT_DEC_MSG_COUNT(O)            (gLutMsgCount[O]--)
/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define LUT_MAX_MCOD_COUNT_ONE_SHOT         (16)
#define LUT_TAA_RSVD_CNT                    (10)
#define LUT_MCOD_MAX_BYTE_COUNT_ONE_SHOT    (LUT_MAX_MCOD_COUNT_ONE_SHOT * sizeof(McodCqEntry_t) * cMcodCmdTypeEnd)


#define UPDATE_VAC_SRU_SHIFT_BIT       (16)
#define UPDATE_VAC_SRU_MASK            (0x3FF)

//! @brief: FTL Shutdown Process Stage
#define MAKE_PROCESS_MC_DW0(ID)                      ((uint32_t)(((ID << 8)) | cBufferOpWrite)) //ID/OP, OP:8bit. Cmdid:9 bit.
#define MAKE_PROCESS_UATRIM_DW0(ID)                  ((uint32_t)(((ID << 8)) | cBufferOpTrimMcod)) //ID/OP, OP:8bit. Cmdid:9 bit.
#define MAKE_RELEASE_SRU_DW0(S, PU)                  ((uint32_t)(((PU << OTHER_SHIFT) | (S << OP_IPCBITS)) | cBufferOpReleaseBlock)) //PU/S/OP, OP:8bit. block:10 bit. PU:8 bit: //(8 + 10) = 18
#define MAKE_FTL_NSID_IPCC_DW0()                     ((uint32_t)(cBufferOpNsidCreate))
#define MAKE_TRIM_MCOD_DELETE_DW0(M, CID)            ((uint32_t)((CID << 18) | (M << 8) | cBufferOpTrimMcod)) //CID/MsgIdx/OP, OP:8bit. MsgIdx:10bit Cmdid:9 bit.
#define MAKE_PUSH_RU_TO_CAN_DW0(S, PU, R)            ((uint32_t)(((R << OTHER_CAN_SHIFT) | (PU << OTHER_SHIFT) | (S << OP_IPCBITS)) | cBufferOpPushBlock)) //PU/S/OP, OP:8bit. block:10 bit. PU:8 bit: //(8 + 10) = 18
#define MAKE_PUSH_RU_TO_ERR_DW0(RU, PU, PL, HL, MK)  ((uint32_t)(((MK << ERR_MK_SHIFT) | (HL << ERR_HL_SHIFT) | (PL << ERR_PL_SHIFT) | (PU << ERR_PU_SHIFT) | (RU << ERR_RU_SHIFT)) | cBufferOpPushError)) // OP: 8 bits, RU: 11 bits, PU: 8 bits, plane: 2 bits, HL pool: 1 bits, RB: 1 bits
#define MAKE_RELEASE_SRU_VALUE(S)                    (S)
#define UPDTVACQ_VALUE2SRU(V)                        (V)

enum
{
    cLcMsgCountTrim = 0,                     ///< Trim
    cLcMsgCountMax,
};

enum
{
    cLcqTaaIndex = 0,                   ///< set TAA pba.
    cLcqMCNext,                         ///< process next chunk .
    cLcqUaTrim,
    cLcqTypeCount
};

enum
{
    cShutDownStage_LutStart = 0,
    cShutDownStage_SaveSsLog,
    cShutDownStage_Ftl,
    cShutDownStage_Dummy,
    cShutDownStage_RestVac,
    cShutDownStage_Fio,
    cShutDownStage_SaveSDInfo, // 6
    cShutDownStage_ReadFtlRaid,
    cShutDownStage_ReadFtlRaidSend,
    cShutDownStage_FlushFtlRaid,
    cShutDownStage_CloseWlFtlRaid,
    cShutDownStage_ProcFtl,
    cShutDownStage_SetShutdownFlag,
    cShutDownStage_Sysinfo,
    cShutDownStage_SysinfoWaitDone,
    cShutDownStage_RecoverFtlRaid,
    cShutDownStage_End
};
enum
{
    cShutDownTypeFail = 0,
    cShutDownTypeBoth,
    cShutDownTypePor,
    cShutDownTypeSpor,
};

enum
{
    cCommitActiveLutLastLogCheck = 0,
    cCommitActiveLutWaitSsLog,
    cCommitActiveLutDataOut,
    cCommitActiveLutWaitFio,
    cCommitActiveLutAckBuff,
    cCommitActiveLutStore,
    cCommitActiveLutEnd,
};

#if CO_SUPPORT_LOGPAGE_SMART
typedef struct
{
    uint32_t badPoolBlkCnt;
    uint16_t availableSpare;
    uint8_t  percentageUsed;
    uint8_t  VUC_PercentageUsedValue;
    uint8_t  VUC_ChangePercentage_Set;
    uint8_t  reserved[7];
}NvmeSmartLutLog_t;
COMPILE_ASSERT(sizeof(NvmeSmartLutLog_t)==16, "check smart lut log size = 16");

typedef struct
{
    uint64_t                            hostReadCommands[2];            ///< number of host read commands
    uint64_t                            hostWriteCommands[2];           ///< number of host write commands
    uint64_t                            dataUnitsRead[2];               ///< number of 512 byte data units the host has read
    uint64_t                            dataUnitsWritten[2];            ///< number of 512 byte data units the host has written
    uint64_t                            unAlignCnt;                  ///< number of 4KB unalignment count
}NvmeSmartIOBackupLog_t;
COMPILE_ASSERT(sizeof(NvmeSmartIOBackupLog_t)==72, "check nvme log size = 72");
#endif
#if (PLP_SERVICE_TEST)
typedef struct
{
    uint32_t startLba;
    uint32_t startLbaIdx;
    uint32_t endLba;
    uint32_t endLbaIdx;
    uint32_t lbaCnt;
} PlpNsRange_t;
COMPILE_ASSERT(sizeof(PlpNsRange_t) == 20, "sizeof(PlpNsRange_t) shall be 20 bytes!");

typedef struct
{
    PlpNsRange_t lbaRange[NVME_NUM_OF_NAMESPACES];
    uint32_t     nsCnt;
} PlpNsInfo_t;
COMPILE_ASSERT(sizeof(PlpNsInfo_t) == sizeof(PlpNsRange_t) * NVME_NUM_OF_NAMESPACES + 4, "sizeof(PlpNsInfo_t) shall be 641 bytes!");
#endif

#if (BOOT_TRACELOG_ENABLE == TRUE)
typedef struct
{
    uint32_t    stepBmp;
} TraceLogLutInitInfo_t;
#endif

/***********************************************************************************
*                                                                                  *
* Performance Counter Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define LUT_PERF_TUNE_ENABLE              (FALSE)
#if (LUT_PERF_TUNE_ENABLE)
    enum{
        cLc_HandleFEIpcMsg = 0,             // 0
        cLc_ProcFEMsg,                      // 1
        cLc_ProcMediaReq,                   // 2
        cLc_ProcMediaDone,                  // 3
        cLc_ProcTaaReq,                     // 4
        #if (ENABLE_GC == TRUE)
        #if (MCOD_WRITE_ENABLE == TRUE)
        cLc_McodPendingFiber,               // 5
        #endif
        cLc_ProcGc,                         // 6
        cLc_ProcAcr,                        // 7
        #endif
        cLc_Xor_UpdateJobStatus,            // 8
        cLc_UpdtL2pGAddr,                   // 9
        #if (NPD_FEATURE_ENABLE)
        cLc_ProcNpd,                        //10
        #endif
        cLc_LutServiceLoop,                 //11
        cLc_LutCounterMax,
    };
    extern uint32_t gCounterTemp;
    extern uint32_t gCounterServiceTemp;
    extern uint32_t gCounter[cLc_LutCounterMax];
    #define LUT_PERF_GLOBAL_VARIABLE          \
        uint32_t gCounterTemp;                \
        uint32_t gCounterServiceTemp;         \
        uint32_t gCounter[cLc_LutCounterMax];

    #define BEGIN_LUT_PERF_COUNTER()          gCounterTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_LUT_PERF_COUNTER(X)         gCounter[X]  = HalCpu_ReadPerformanceCounter() - gCounterTemp;
    #define BEGIN_LUT_PERF_COUNTER_MAIN()     gCounterServiceTemp = HalCpu_ReadPerformanceCounter();
    #define STAGE_LUT_PERF_COUNTER_MAIN()     gCounter[cLc_LutServiceLoop] = HalCpu_ReadPerformanceCounter() - gCounterServiceTemp;
    #define DUMP_LUT_PERF_COUNTER()           \
    {                                          \
        uint32_t dumpCounterIdx;               \
        D_PRINTF("Lut Perf Counter[%d]\n", cLc_LutCounterMax); \
        for(dumpCounterIdx = 0; dumpCounterIdx < cLc_LutCounterMax; dumpCounterIdx++) \
        {                                      \
            D_PRINTF("[%d] %dns\n", dumpCounterIdx, gCounter[dumpCounterIdx]); \
        } \
    }
#else
    #define LUT_PERF_GLOBAL_VARIABLE
    #define BEGIN_LUT_PERF_COUNTER()
    #define STAGE_LUT_PERF_COUNTER(X)
    #define BEGIN_LUT_PERF_COUNTER_MAIN()
    #define STAGE_LUT_PERF_COUNTER_MAIN()
    #define DUMP_LUT_PERF_COUNTER()
#endif

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Public                                                         *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
#if _CPU_FUNC_ == CPU_FUNC_LUT_MAIN

extern NfInfo_t             gNfInfo;
extern uint8_t              gFtlMsbEnable;
extern HalFwQueueMgr_t*     gFwiaLutFwllSqMgr;
extern uint8_t              pServiceCnt;
extern uint8_t              gPorRebuild;
extern uint32_t             gFpiMaxCnt;
extern uint32_t             gFpiNext;

extern uint32_t gLutCqQueue[cLcqTypeCount][NUMBER_OF_HW_IO_CMD];
extern uint16_t gLutCqHead[cLcqTypeCount];
extern uint16_t gLutCqTail[cLcqTypeCount];
extern uint16_t gLutCount[cLcqTypeCount];
#if (PLP_SERVICE_TEST)
// extern bool                 gLutNormalShutdown;
extern PlpNsInfo_t*         gPlpNsInfo;
extern uint8_t              gShutDownType;
extern bool                 gLutPlpEvent;
extern uint32_t             gPlpRaidIssue;
extern uint32_t             gPlpMediaIssue;
extern uint32_t*            gPlpLutRaidTestBuf;
extern uint16_t             gPlpMediaReqCnt[BE_CPU_NUM];
#endif

extern uint32_t gLutMsgCount[cLcMsgCountMax];
extern uint16_t gLutRelCnt;
extern uint16_t gLutRelHeadIdx;
extern uint16_t gLutRelTailIdx;

#if (SUPPORT_READ_ONLY_MODE)
extern uint32_t* pHostReadOnlyMode;
extern uint32_t* pBuffReadOnlyMode;
#endif

#endif
/***********************************************************************************
*                                                                                  *
* Exported function: Public                                                        *
*                                                                                  *
***********************************************************************************/
#if (XOR_CQ_ENABLE_CPU == TRUE)
extern void                 Lut_ProcXorCb(void* argv);
extern void                 Lut_ProcMemSet(uint64_t addr,uint64_t size,uint32_t pattern);
extern void                 Lut_ProcMemCopy(uint64_t srcAddr, uint64_t dstAddr, uint32_t size);
#endif
void                        LutMon_StartTask(void);
void                        Lut_StartTask(void);
void                        Lut_SendCQ(MsgUpdtL2P_t *pWrMsg);
void                        Lut_PushQueue(uint8_t qID, uint32_t value);
uint32_t                    Lut_PopQueue(uint8_t qID);
void                        Lut_PushRel(uint16_t value);
uint32_t                    Lut_PopRel(void);
void                        Lut_ProcMediaReq(void);
void                        Lut_ProcMediaDone(void);
bool                        Lut_CheckMediaDone(void);
void                        Lut_PlpProcBeReq(FioReq_t* pReq);
void                        Lut_McodPendingFiber(void);
void                        Lut_GetNewMiniSru(void);
void                        Lut_SporRaidRecovery(uint8_t status);
#if (PLP_SERVICE_TEST)
void                        Lut_ProcSporSysinfo(void);
void                        Lut_RaidRebuild(void);
void                        Lut_PlpPopPushRaidReq(void);
void                        Lut_PlpProcMediaDone(void);
void                        Lut_SendPlpMarker(uint8_t markerID);
#endif

