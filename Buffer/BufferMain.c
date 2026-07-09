/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

//=============================================================================
//
//! @file
//! @brief NVME host I/F protocol service code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "SysTypes.h"
#include "FiberScheduler.h"
#include "MrvlGen.h"
#include "HalIpcc.h"
#include "AutoInit.h"

#include "Taa.h"
#include "BufferMain.h"
#include "BufferMsg.h"
#include "BufferMsgProc.h"
#include "BufferProcessorIpc.h"
#include "MemIo.h"
#include "CmdRel.h"
#include "FirmwareConfig.h"
#include "PlacementCtrl.h"
#include "Multichunk.h"
#include "NvmeFetchCmd.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "SysInfo.h"
#include "reclainUnitManager.h"
#include "P2L.h"

#include "miniReclainUnitManager.h"
#include "FtlSpor.h"
#if (PLP_SERVICE_TEST)
#include "PlacementCtrl.h"
#include "SerialFlash.h"
#include "HalSflash.h"
#include "SharedVarsApi.h"
#endif
#if (ENABLE_GC == TRUE)
#include "Gc.h"
#endif
#if (RMW_ENABLE)
#include "RMWrite.h"
#endif
// #include "BufferDbg.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "TraceLogRecord.h"

#if (UNC_TABLE_ENABLE)
#include "UncTable.h"
#endif
//-----------------------------------------------------------------------------
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif

#include "HalNvmeBsrm.h"

#include "IdlePowerDown.h"
#include "WarmBootStatistics.h"
#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogRecord.h"
#endif

#include "Cache.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
uint64_t            gFtlFragStartAddr;
uint32_t*           gFtlTable;
uint32_t            gNsidStartIdx[FTL_NS_COUNT];
uint32_t*           gFtlMsbBmp;
uint32_t            gBufNPDDummy = FALSE;
uint32_t            gBufferXferCnt = 0;
uint32_t            gBufForceFlush;
uint16_t            gMediaReqCnt[BE_CPU_NUM];
uint32_t            gMaxDieFlushThres;
NvmeDatmErrorMsg_t* gNvmeErrorCode;
#if (WRITE_PERFORMANCE_MONITOR)
uint32_t            gWP1cnt;
uint32_t            gWP2cnt;
uint32_t            gWP3cnt;
uint32_t            gWP4cnt;
uint32_t            gWP5cnt;
uint32_t            gWP6cnt;
uint32_t            gWP7cnt = 0;
uint32_t            gWP8cnt = 0;
uint32_t            gWP9cnt = 0;
uint32_t            gWP10cnt = 0;
uint32_t            gWP11cnt = 0;
uint32_t            gWP12cnt = 0;
#endif
uint32_t            gFailPlaneBmp;
uint16_t            gTaaCnt;
uint32_t            gIdleCount;
bool                gIdleFlag;
uint32_t            gCheckCssBmp;
uint32_t            gCheck1sCnt  = 0;
uint32_t            gCheckStream = 0;
bool                gPauseFlush[MAX_FLUSH_STREAM_CNT] = {0};
uint16_t            gChkDie[MAX_FLUSH_STREAM_CNT];
uint16_t            gNPDErrBmp = 0;
#if (PLP_SERVICE_TEST)
Paa_t*              gPlpInitBuffer  = NULL;
Paa_t*              gPlpInitHistory = NULL;
bool                gPlpInitChk = TRUE;
uint32_t            gPlpInitRecordNorAddr  = NULL;
uint32_t            gPlpInitHistoryIdx = 0;
uint32_t*           gPlpP2lInfoBuff;
uint32_t*           gPlpP2lDataBuff;
uint32_t            fakePlpCnt;
uint32_t            gPlpGcOfst = 0;
uint32_t            gPlpRaidIssue;
bool                gFakePlpEvent = FALSE;
uint32_t            gPlpPorTag    = 0;
#if (BE_WRITE_DONE_EN == FALSE) // AutoCQ
uint32_t            gWrPtr;
uint32_t            gRdPtr;
#endif
uint16_t            gPlpMediaReqCnt[BE_CPU_NUM];
uint8_t             gShutDownType = cShutDownTypeFail;
bool                gPlpEvent = FALSE;
bool                gPlpLoop  = FALSE;
bool                gShutDownDump = TRUE;
bool                gShutDownEvent = FALSE;
bool                gShutDownSkip  = FALSE;
bool                gGcProgErrorPlpTest = FALSE;
#if (TCG_ENABLE)
bool                gTcgSendLutIpcc = FALSE;
#endif
uint32_t            gGcNPDDummy[MAX_STREAM_NUM] = {0};
uint8_t             gGcOpenRuStream  = BYTE_MASK;
uint8_t             gGcCloseRuStream = BYTE_MASK;
#endif
uint16_t*           gFlushOrder;
uint8_t*            gTrimBuffer;
uint8_t*            gFastDataSetBuf;

#if (CO_SUPPORT_SMART_ADD)
uint64_t            graidRecoveryGCFailCnt = 0;
#endif

#if CO_SUPPORT_SANITIZE
BufSanitizeMgr_t    gBufSanitizeMgr;
#endif

uint64_t            gBufferNandBytesWritten = 0;
uint32_t            gUATrimCnt = 0;

#if (SUPPORT_READ_ONLY_MODE)
uint32_t*           pReadOnlyMode;
uint32_t            gReadOnlyMode;
#endif
NvmeNsMgrNamespace_t gNsInfo[NVME_NUM_OF_NAMESPACES] = {0};

uint32_t gBufferQueue[cBuffTypeCount][QBUFFER_DEPTH];
uint16_t gBufferHead[cBuffTypeCount], gBufferTail[cBuffTypeCount], gBufferCount[cBuffTypeCount];
uint32_t gWCmdCnt = 0;
// uint16_t            gXferCnt;
uint32_t Buffer_PopQueue(uint8_t qID)
{
    uint32_t value;

    gBufferCount[qID]--;
    value = gBufferQueue[qID][gBufferHead[qID]];
    if(++gBufferHead[qID] >= QBUFFER_DEPTH)  gBufferHead[qID] = 0;
    return value;
}

void Buffer_PushQueue(uint8_t qID, uint32_t value)
{
    gBufferQueue[qID][gBufferTail[qID]] = value;
    gBufferCount[qID]++;
    if(++gBufferTail[qID] >= QBUFFER_DEPTH)  gBufferTail[qID] = 0;
}

static const WarmBootStsTable_t cWarmBootStsTagBuffer[] =
{
    {WARM_BOOT_TAG_BUFMGR,     WARM_BOOT_STS_SIZE_BUFMGR},
    {WARM_BOOT_TAG_RUMI,       WARM_BOOT_STS_SIZE_RUMI},
    {WARM_BOOT_TAG_PLACECTRL,  WARM_BOOT_STS_SIZE_PLACECTRL},
    {WARM_BOOT_TAG_P2L,        WARM_BOOT_STS_SIZE_P2L},
};
COMPILE_ASSERT(sizeof(cWarmBootStsTagBuffer) == (cBufferBackUp_NumberOfTypes * sizeof(WarmBootStsTable_t)), "Check the size of cWarmBootStsTagLut!");

const WarmBootFuncTbl_t gBufferWarmBootStore[cBufferBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)BuffMgr_StoreToStatic,         (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)RU_StoreToStatic,              (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)PlmtCtrl_StoreToStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)P2L_StoreToStatic,             (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
};

const WarmBootFuncTbl_t gBufferWarmBootLoad[cBufferBackUp_NumberOfTypes] =
{
    {(WarmBootHandler_t)BuffMgr_LoadFromStatic,        (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)RU_LoadFromStatic,             (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)PlmtCtrl_LoadFromStatic,       (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
    {(WarmBootHandler_t)P2L_LoadFromStatic,            (WARM_BOOT_ATTR_RESET | WARM_BOOT_ATTR_OTF)},
};

const uint32_t gStreamSsdSize[NORMAL_STREAM_COUNT] =
{   (CACHE_DEFAULT_SIZE),
    #if (METADATA_FUNC_SUPPORT)
    (CACHE_DEFAULT_SIZE + META_SIZE_8B),
    (CACHE_DEFAULT_SIZE + META_SIZE_64B)
    #else
    (CACHE_DEFAULT_SIZE),
    (CACHE_DEFAULT_SIZE),
    #endif
};

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if (PLP_SERVICE_TEST)
bool                    gStopBe = FALSE;
#endif
//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
static          void    Buffer_OneTimeInit(void);
static inline void      Buffer_ProcFEMsg(void);
static inline void      Buffer_ProcMediaDone(void);
static inline void      Buffer_ServiceLoop(void);
static          void    Buffer_GlobalVarInit(void);
static inline void      Buffer_ProcMediaReq(void);
static inline void      Buffer_ProcPendingIoMsg(void);
              void      Buffer_ProcForceFlush(PaaL_t paaL, uint32_t pu, uint32_t bufIdx, uint32_t stream);
static inline void      Buffer_ProcXferDone(void);
static          void    Buffer_Rebuild(void);
static inline void      Buffer_CheckCoreIdle(void);
#if (PLP_SERVICE_TEST)
static          void    Buffer_OpenRuCheck(void);
static          void    Buffer_GetPlpInfoSlot(void);
static          void    Buffer_GetPlpMarkerSlot(void);
                void    Buffer_FakePlpMarkerDump(void);
                void    Buffer_PlpMarkerDump(void);
                void    Buffer_PlpMarkerDumpError(void);
static          void    Buffer_SporRebuild(void);
static          void    Buffer_WriteBufferRebuild(void);
static          void    Buffer_updatePbaInfo(FioReq_t* pReq);
static          void    Buffer_PrintBMP(uint32_t* emptyBMP, uint32_t plmtID, uint8_t stream);
static      uint32_t    Buffer_BuildBMap(uint16_t puId, uint32_t plmtID, uint32_t* emptyBMP, uint8_t stream, bool raid);
static          void    Buffer_PorFtlRaidRebuild(void);
static          void    Buffer_PlpFilterFio(void);
static          void Buffer_ProcSporHostRaid(uint8_t stream, bool read);
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
static          void    Buffer_SporRaidRecovery(uint8_t stream);
#endif
#endif
ATTR_ALWAYS_INLINE void Buffer_L2pUpdate2Data(IpcUpdtL2P_t *pEntry, MsgRW_t *pMsg, uint32_t qid);

#if (LOADER == DISABLE)
    static void Buffer_MediaSyncPuMgr(void);
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
static          void    Buffer_WorkLoadLog(BufferMsg_t* pMsg);
#endif

uint32_t BufferTrimSendIpcc(MsgRW_t *pMsg);

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
BUFF_PERF_GLOBAL_VARIABLE
//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
NfInfo_t         gNfInfo;
uint8_t          gFtlMsbEnable;
uint16_t         gXferID2MsgID[NUMBER_OF_HW_IO_CMD] = {0};
uint16_t         gCmdID2MsgID[NUMBER_OF_HW_IO_CMD] = {0};
HalFwQueueMgr_t* gFwiaBufferFwllSqMgr;
HalFwQueueMgr_t* gFwiaBufferFwllCqMgr;

NvmeSsd_t*       gSsdTable;
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern PlacementMgr_t *gPlmtMgr;
extern uint8_t gNumAuPerChunkforW;
uint8_t pServiceCnt = BUFF_SERVICE_IO_PER_LOOP;
//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

DRAM_CODE static void Buffer_GlobalVarInit(void)
{
    //Init FWLL Sq
    HalFwQueueMgr_t *pAddr = Fwia_InitSq(cNvmeFwiaBufferFwllXferQueue, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t), 512);
    gFwiaBufferFwllSqMgr = pAddr;
    Fwia_PresetIoCmdQueue(pAddr);

    //Init FWLL Cq
    pAddr = Fwia_InitCq(cNvmeFwiaBufferFwllXferQueue, 512);
    gFwiaBufferFwllCqMgr = pAddr;
    // gXferCnt = 0;
}

//-----------------------------------------------------------------------------
/**
    Buffer Manual One Time Initial Function

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Buffer_OneTimeInit(void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t bootMode = pFwCfg->bootMode;
    bool bTimeout = false;
    uint32_t mode;

    Mrvl_WaitUntil((smMediaInitFlag == SYNC_LUT_W_MEDIA_FLAG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("Media Init TO\n"));
        SharedVarsSoc_Dump();
        ASSERT(FALSE);
    }
    SET_INIT_BMP(cInitBmpBuffIpccDone);

    gCheckCssBmp = BIT(BUFF2BE_GCWRITE) | BIT (BUFF2BE_WRITE) | BIT(BUFF2BE_P2LWRITE);
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    gCheckCssBmp |= BIT(BUFF2BE_PARITYWRITE);
    #endif

    #if (PLP_SERVICE_TEST)
    gCheckCssBmp |= BIT(BUFF2BE_SPOR_W);
    #endif

    gMaxDieFlushThres = MAX_DIE_FLUSH_THRES;

    #if (XOR_CQ_ENABLE_CPU == TRUE)
    Xor_OneTimeInit();
    SET_INIT_BMP(cInitBmpBuffXor);
    #endif

    Buffer_GlobalVarInit();
    SET_INIT_BMP(cInitBmpBuffGlobalVar);

    BufferMsg_InitQueue();
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] BufMsg    D\n"));
    FIO_OneTimeInit();
    Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] FIO       D\n"));
    SET_INIT_BMP(cInitBmpBuffFIO);

    Mrvl_WaitUntil((smLutInitFlag == SYNC_BUFFER_W_LUT_FLAG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("Buffer Init TO\n"));
        SharedVarsSoc_Dump();
        ASSERT(FALSE);
    }

    RuManager_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffRuMgr);
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] RuManager D\n"));

    #if (SMALL_SIZE_TEST == DISABLE)
    if (smAdminSync == FALSE)
    {
        SyIn_SyncAdmin();
    }
    #endif

    BufMgr_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffBufMgr);
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] BufMgr    D\n"));

    #if (LOADER == DISABLE)
    Buffer_MediaSyncPuMgr();
    #endif

    PlmtCtrl_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffPlmctrl);
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] PlmtCtrl  D\n"));

    P2L_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffP2L);
    Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] P2l  D\n"));

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Raid_ReqInit();
    Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] RAID D\n"));
    #endif

    if(bootMode != cInitBootFwUpdated && bootMode != cInitBootRecovery)
    {
        // Set ShutDownType
        if      ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) && (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG))       gShutDownType = cShutDownTypeBoth;
        else if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT)                                                              gShutDownType = cShutDownTypePor;
        else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_SSLOG)                                                           gShutDownType = cShutDownTypeSpor;
        else if (SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART || SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART) gShutDownType = cShutDownTypeNoClearSmart;
        Debug_Log(cLogFtl ,cLogInfo, ("[BUFF] Type|%1X POR|%8X SPOR|%8X\n", gShutDownType, SYSINFO->d.FtlData.d.PorQbtTag, SYSINFO->d.FtlData.d.SporPbtTag));

        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = gShutDownType;
        traceLog.dw[1] = SYSINFO->d.FtlData.d.SporPbtTag;
        traceLog.dw[2] = SYSINFO->d.FtlData.d.PorQbtTag;
        TRACELOG_RECORD_INFO(cTrBuffShutdownType, &traceLog, sizeof(uint32_t) * 3);
        #endif
        #if (BUF_ENABLE_POR == TRUE)
        if (gShutDownType != cShutDownTypeFail)
        {
            Buffer_Rebuild();
            Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] Buf  Rebuild Complete\n"));
        }
        #endif
    }

#if (ENABLE_GC == TRUE)
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] RW    D\n"));
    GC_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffGc);
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] GC    D\n"));

    ACR_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffAcr);
    Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] ACR   D\n"));
#endif

    BUFF_ACK_LUT();

    TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
    uint32_t timer;

    Mrvl_WaitUntil((smLutFtlInitFlag == SYNC_FTL_BUFFER_W_LUT_FLAG), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogError,("BUFFER Init TO\n"));
        ASSERT(FALSE);
    }

    do
    {
        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        if (timer > 30000)
        {
            D_PRINTF(" timeout!!,timer:%X\n",timer);
            Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Addr Timeout!! Timer:%X Frag|%2X.%8X Root|%8X Msb|%8X\n", timer,
            U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
            smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr));
            break;
        }

        if ((smDramC0FtlFragTblAddr != 0) && (smDramC0FtlRootTblAddr != 0))
        {
            Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Addr Get TableAddr Timer:%5d ms Frag|%2X.%8X Root|%8X Msb|%8X\n", timer,
                U64_TO_U32_H(smDramC0FtlFragTblAddr), U64_TO_U32_L(smDramC0FtlFragTblAddr),
                smDramC0FtlRootTblAddr, smDramC0FtlMsbBmpAddr));
            break;
        }
    }
    while (TRUE);

    gFtlFragStartAddr = (uint64_t)smDramC0FtlFragTblAddr;
    gFtlTable         = (uint32_t*)smDramC0FtlRootTblAddr;
    gFtlMsbBmp        = (uint32_t*)smDramC0FtlMsbBmpAddr;
    MEM_COPY(&gNsidStartIdx[0], (uint32_t*)smDramC0FtlRootIdxAddr, sizeof(uint32_t) * FTL_NS_COUNT);
    gNvmeErrorCode = (NvmeDatmErrorMsg_t*)smNvmeErrorCode;


    WarmBoot_OneTimeInit(gBufferWarmBootLoad, gBufferWarmBootStore, cWarmBootStsTagBuffer, cBufferBackUp_NumberOfTypes, bootMode);
    if(bootMode == cInitBootFwUpdated)
    {
        WarmBoot_LoadFromStaticArea(_CPU_FUNC_);
    }
    SET_INIT_BMP(cInitBmpBuffWarmBoot);

    // after Lut FTL rebuild
    #if (PLP_SERVICE_TEST)
    FtlSpor_OneTimeInit();
    Debug_Log(cLogFtl ,cLogDebug, ("[BUF ] FtlSpor   D\n"));
    SET_INIT_BMP(cInitBmpBuffFtlSpor);

    #if (!(CHK_FW_TYPE(FW_AGING)))
    FtlSpor_InitSporInfoAddr();
    #endif
    #if (FTL_MSB_ENABLE == TRUE)
    gFtlMsbEnable  = TRUE;
    #else
    gFtlMsbEnable  = (gNfInfo.numDie == SI_MAX_PU_PER_RU)? TRUE : FALSE;
    #endif
    //Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] SPOR Info Init Complete %d\n" , FtlSpor_GetSporState()));
    FtlSpor_SporProc(); //must after get gFtlTable addr && gFtlFragStartAddr addr
    Debug_Log(cLogFtl ,cLogInfo, ("[BUF ] FTL SPOR Rebuild Complete\n"));
    SET_INIT_BMP(cInitBmpBuffFtlSporRB);
    // Wait till SsLog rebuild done
    Mrvl_WaitUntil((smLutSsLogRebuildDone == TRUE), 160000 * 1000, &bTimeout);

    //PLP Marker handle
    #if (!(CHK_FW_TYPE(FW_AGING)))
    Buffer_GetPlpMarkerSlot();
    Buffer_GetPlpInfoSlot();
    if ((gShutDownType == cShutDownTypeSpor) || (gShutDownType == cShutDownTypeBoth) || (smSrsVucInfo.operationMode == ADMIN_MODE))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Dump Plp Marker\n"));
        Buffer_PlpMarkerDump();
        if (smPlpMrkReadAddr == SFH_PLPMRKA_BYTE && smPlpMrkWriteAddr == SFH_PLPMRKA_BYTE)
        {
            Buffer_PlpMarkerDumpError();
        }
    }
    #endif
    // PLP Rebuild
    if (gShutDownType == cShutDownTypeSpor)
    {
        Buffer_SporRebuild();
        GC_PlpCheckWFailPool();
        GC_PlpFillInfo();
    }
    else if ((gShutDownType == cShutDownTypePor) || (gShutDownType == cShutDownTypeBoth))
    {
        #if (LUT_RAID_ENABLE) /* OneBinOK */
        Buffer_PorFtlRaidRebuild();
        #endif
    }
    Spor_OneTimeInit(bootMode);
    SET_INIT_BMP(cInitBmpBuffSpor1TimeInit);
    Buffer_OpenRuCheck();
    SET_INIT_BMP(cInitBmpBuffOpenRuCHK);
	#endif

    smBufInitDone  = TRUE;

// #if CHK_FW_TYPE(FW_AGING)
//     Aging_OneTimeInit(cInitBootCold);
//     SET_INIT_BMP(cInitBmpBuffAging);
// #endif
    gBufForceFlush = FALSE;
    gTaaCnt        = TAA_SUBMISSION_QUEUE_PROC_CNT;
    gSsdTable      = smSSDTable.pHostSsd;

    MEM_CLR(gMediaReqCnt, sizeof(uint16_t)* BE_CPU_NUM);
    #if (WRITE_PERFORMANCE_MONITOR)
    gWP1cnt = gWP2cnt = gWP3cnt = gWP4cnt = gWP5cnt = gWP6cnt = 0;
    #endif
    gBufferXferCnt = 0;
    MEM_SET(gXferID2MsgID, BYTE_MASK, sizeof(uint16_t) * NUMBER_OF_HW_IO_CMD);
    MEM_SET(gCmdID2MsgID, BYTE_MASK, sizeof(uint16_t) * NUMBER_OF_HW_IO_CMD);

    #if (PLP_SERVICE_TEST)
    gPlpBufferMediaReqCnt = 0;
    gPlpBufferRaidReadCnt = 0;
    #endif
    #if (SMALL_SIZE_TEST == DISABLE)
    while (!smHostCapSize)
    {
        __nop();
    }
    #endif

    GC_WlInit();
    PlmtCtrl_CheckGcTrigger();
    gCurrFreeSru = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE);

    #if (SMALL_SIZE_TEST == DISABLE)
    uint64_t overProvision = (((smNandCapSize - smHostCapSize) * 100) / smHostCapSize), floatNum;

    floatNum = ((((smNandCapSize - smHostCapSize) * 1000) / smHostCapSize) % 10);

    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] HOST CAP|%x%x NAND CAP|%x%x OP|%d.%d(%%)\n",
            U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize),
            U64_TO_U32_H(smNandCapSize), U64_TO_U32_L(smNandCapSize),
            (uint32_t)overProvision, (uint32_t)floatNum));
    #endif

    gIdleCount = 0;
    gIdleFlag = TRUE;

    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogRecord_OneTimeInit();
        SET_INIT_BMP(cInitBmpBuffWLL1TimeInit);
    #endif

    #if CO_SUPPORT_SANITIZE
    MEM_CLR(&gBufSanitizeMgr, sizeof(BufSanitizeMgr_t));

    gBufSanitizeMgr.processRu   = SI_SLC_RU_PER_PU;
    #endif

    #if (SUPPORT_READ_ONLY_MODE)
    bTimeout = false;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_HOST_MAIN), cInitBmpHostRoInitDone)), 160000 * 1000, &bTimeout);

    pReadOnlyMode = (uint32_t*) smHostReadOnlyAxiAddr;

    if (SYSINFO->d.FtlData.d.ruFOB)
    {
        MEM_COPY(&smNmInitGoodRuCnt , &SYSINFO->d.FtlData.d.initGoodRuCnt , (sizeof(uint32_t)));
        MEM_COPY(&smCurrOpGoodRuCnt , &SYSINFO->d.FtlData.d.currOpGoodRuCnt , (sizeof(uint32_t)));
    }

    gChkDie[HOST_FLUSH_STREAM_ID] = gChkDie[GC_FLUSH_STREAM_ID] = WORD_MASK;

    gReadOnlyMode = *pReadOnlyMode;

    smBuffReadOnlyAxiAddr   = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gReadOnlyMode);

    Debug_Log(cLogCommon, cLogInfo, ("[BUFF] RO|%d AxiAddr|%x%x\n", *pReadOnlyMode,
        U64_TO_U32_H(smHostReadOnlyAxiAddr), U64_TO_U32_L(smBuffReadOnlyAxiAddr)));
    #endif

    Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_HOST_MAIN, cInitBmpHostPortocol)), 1000 * 1000, &bTimeout);
    // Allocate Trim Buffer
    gTrimBuffer = smTrimBuffer;
    // TODO : Not enough DTCM to allocate fast trim buffer
    gFastDataSetBuf = (uint8_t *)MEM_AllocDtcm(TRIM_BUFFER_SIZE, 8);
    // gFastDataSetBuf = (uint8_t*)DDR_AllocBuffer("Fast Trim Buffer", TRIM_BUFFER_SIZE, 4);
    ASSERT(gFastDataSetBuf != NULL);
    MEM_CLR((void *)gFastDataSetBuf, ALIGN_CEIL(TRIM_BUFFER_SIZE, 8));
    D_PRINTF("[BUFF] Trim Buffer|%x\n", gTrimBuffer);

    // Update default NSMgr
    MEM_COPY(gNsInfo, &smSysInfoR8->d.NVMeData.d.Namespace.ns[0], sizeof(NvmeNsMgrNamespace_t) * NVME_NUM_OF_NAMESPACES);
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSRUVac)), 160000 * 1000, &bTimeout);

    Buffer_ProcMemSet((uint32_t)gP2LAuxBufAddr      , ALIGN_CEIL(sizeof(Aux_t)        * MAX_PL_PER_RU         * TLC_VALID_ADU_PER_PL                     , 8) , DWORD_MASK);

    SET_INIT_BMP(cInitBmpBuffInitDone);
}


//-----------------------------------------------------------------------------
/**
    LPFTL - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Buffer_StartTask(void)
{
    Debug_Log(cLogFtl ,cLogInfo,("[BUFF] StartTask\n"));
    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));
    Buffer_OneTimeInit();
    Buffer_ServiceLoop();
}

#if (XOR_CQ_ENABLE_CPU == TRUE)
void Buffer_ProcMemSet(uint64_t addr, uint64_t  size, uint32_t pattern)
{
    // uint64_t maxLen = 1023*MBYTE;
    uint64_t maxLen = 256 * KBYTE;

    while(size)
    {
        uint64_t len = MIN(size,maxLen);

        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
        {
            Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Buffer_ProcXorCb);

            if (error == cEcNoError)
            {
                addr += len;
                size-=len;
            }
        }

        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}

void Buffer_ProcFillupXorCb(void* argv)
{
    XorCQJobInfo_t* pXorJob     = argv;
    MsgRW_t*        pWriteMsg   = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(pXorJob->jobParam.callBackArg[0]);
    BuffEntry_t     entry;
    uint32_t        srcBufIdx = ((pXorJob->jobParam.callBackArg[1]) & WORD_MASK), destBufIdx = ((pXorJob->jobParam.callBackArg[1] >> 16) & WORD_MASK);

    //Dest buff idx
    gWrBufInfo[destBufIdx].infRCnt--;

    //Src buff idx
    ASSERT(gDmaProcCnt[srcBufIdx] != 0);
    gDmaProcCnt[srcBufIdx]--;

    ASSERT(pWriteMsg->wr.dmaCnt != 0);
    pWriteMsg->wr.dmaCnt--;

    entry = gBuffEntry[srcBufIdx];

    if (BUF_CHK_RCNT(entry, srcBufIdx))
    {
        Buffer_Delete(srcBufIdx);
    }

    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d D\n", destBufIdx));
    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt S Buf|%3d D\n", srcBufIdx));
}

#if TCG_ENABLE
DRAM_CODE void Buffer_ProcTcgWriteXorCb(void* argv)
{
    XorCQJobInfo_t* pXorJob = argv;
    BufferMsg_t*    pMsg    = (BufferMsg_t*)GET_MSG_PTR_FROM_IDX(pXorJob->jobParam.callBackArg[0]);
    BuffEntry_t     entry;
    uint16_t        bufIdx  = pXorJob->jobParam.callBackArg[1];
    uint32_t*       pWaitAllDone = &(pMsg->ipcParam[6]);
    gTcgWriteBuff->doneCnt++;

    // D_PRINTF("[TCGX] Msg|%3d BuffIdx|%d FBmp|%2d T.I.D|%2d.%2d.%2d\n",
    //     pXorJob->jobParam.callBackArg[0], bufIdx, pMsg->ipcParam[5],
    //     gTcgWriteBuff->totalCnt, gTcgWriteBuff->issueCnt, gTcgWriteBuff->doneCnt);
    if(pMsg->ipcParam[5] == gTcgWriteBuff->doneCnt)
    {
        // IPCC MEDIA flush
        D_PRINTF("[TCGX] NAND FLUSH\n");

        Pba_t pba = gTcgWriteBuff->pba[(pMsg->ipcParam[5] - 1)];
        Buffer_ProcForceFlush(pba.paaL, pba.puIdx, bufIdx, HOST_STREAM_ID_4K);
        pMsg->ipcParam[5] = 0;
    }
    if(gTcgWriteBuff->doneCnt == gTcgWriteBuff->totalCnt)
    {
        D_PRINTF("[TCGX] IPCC UPDATE L2P\n");
        // *pWaitAllDone = FALSE;

        // LUT update complete.
        // IPCC LUT update L2P
        IpcUpdtL2P_t* pEntry;
        if((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            uint16_t cnt;
            *pWaitAllDone = FALSE;
            pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpTcgWrite, 0, 0, FALSE, HOST_STREAM_ID_4K, FTL_TCG_NSID, 0);
            pEntry->dw[1] = (uint32_t)gTcgWriteBuff;
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
        }
        else
        {
            D_PRINTF("[TCGX] buffer No IPCC \n");
            gTcgSendLutIpcc = TRUE;
        }
    }
}
#endif

void Buffer_ProcXorCb(void* argv)
{
    Error_t         error   = cEcNoError;
    XorCQJobInfo_t *pXorJob = argv;

    switch(pXorJob->jobParam.cmdType)
    {
        case cXorSearchCmd:
        {
            XorSearchResult_t   searchResult;
            uint8_t             matchCnt, index;
            error = HalXor_GetSearchCmdResult(pXorQueueMgr, pXorJob->jobParam.cmdID, &searchResult);
            if (error == cEcNoError)
            {
                matchCnt = (uint8_t)searchResult.patternSearchMatchCount;
                matchCnt = (matchCnt > 16) ? 16 : matchCnt;
                Debug_Log(cLogCommon, cLogInfo,("Search count is %d!\n", matchCnt));

                for (index = 0; index < matchCnt; index++)
                {
                    Debug_Log(cLogCommon, cLogInfo,("Addr[%d] = 0x%X\n", index, searchResult.patternMatchAddress[index]));
                }
            }
            break;
        }
        case cXorCopyCmd:
        {
            if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorCompareCmd:
        {
            if (pXorJob->jobParam.error == cEcMisCompare)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor Compare result is miscompare Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x\n",
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount));
            }
            else if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorGeneralCmd:
        {
            //Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Xor general Done\n"));
            break;
        }
        case cXorBitCountCmd:
        {
            if (pXorJob->jobParam.callBackArg[0] == INVALID_XOR_COUNT_NUM)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor bit count Command fail\n"));
            }
            Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor bit count Command result is %d\n", pXorJob->jobParam.callBackArg[0]));
            break;
        }
        case cXorPatternFillCmd:
        {
            if (pXorJob->jobParam.error == cEcError)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            break;
        }
        case cXorMemSelfChkCmd:
        {
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }
}
#endif

#if (PLP_SERVICE_TEST)

//-----------------------------------------------------------------------------
/**
    Check open ru in right pool
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Buffer_OpenRuCheck(void)
{
    PlacementMgr_t* plmtMgr;
    uint32_t plmtID;
    uint16_t stream, pu = SRU_PU_ID, ru, pool;

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr    = &PLMTMGR(plmtID);
        ru = PU_POOL_TAIL(pu, (RU_STATE_OPEN + stream));

        if (ru != WORD_MASK)
        {
            if (plmtMgr->paaL.ru != ru)
            {
                if (!gPlpEvent) // OneTimeInit
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] PU|%03x SRU|0x%04x SRU|0x%04x ST|%02x no match\n", pu, ru, plmtMgr->paaL.ru, stream));
                    ASSERT(0);
                }
                else // FakePlp
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] PU|%03x SRU|0x%04x SRU|0x%04x ST|%02x no match FakePlp\n", pu, ru, plmtMgr->paaL.ru, stream));
                }
            }
        }
        else if (plmtMgr->paaL.ru != INVALID_RU)
        {
            pool = SRU_NODE_ST(plmtMgr->paaL.ru);

            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] PU|%03x SRU|0x%04x SRU|0x%04x ST|%02x P|%04x\n", pu,
                ru, plmtMgr->paaL.ru, stream, pool));

            if (stream == GC_STREAM_ID)
            {
                if ((pool == RU_STATE_WFAIL) || (pool == RU_STATE_ERROR_HIGH))
                {
                    TraceLogGcCommonInfo_t  traceLogInfo = {0};
                    uint16_t                servRu;

                    servRu  = plmtMgr->paaL.ru;

                    if (gForceStopGc == TRUE)
                    {
                        gForceStopGc    = FALSE;

                        gGcStateInfo.forceStopGc    = FALSE;
                        PlmtCtrl_CheckGcTrigger();
                    }

                    if ( (pool != RU_STATE_ERROR_HIGH) && (pool != RU_STATE_GC) )
                    {
                        PlmtCtrl_PushRu(servRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);

                        //Tracelog
                        traceLogInfo.dw[0] = servRu;

                        #if (BUF_TRACELOG_ENABLE)
                        TRACELOG_RECORD_ERROR(cTrGcPushToErrorAfterPowerOn, &traceLogInfo, (sizeof(uint32_t)));
                        #endif

                        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X gc prog error push to error pool#\n", servRu));
                    }

                    // Check RAID POOL Status
                    bool popRaid = TRUE;
                    if (gRaidReqInfo->reqCnt[stream]) //search
                    {
                        uint32_t   cnt = gRaidReqInfo->reqCnt[stream];
                        RaidReq_t* pRaidReq = gRaidReqInfo->head[stream];
                        while(cnt--)
                        {
                            if (pRaidReq->sRuIdx == plmtMgr->paaL.ru && pRaidReq->wlIdx == (plmtMgr->paaL.page / gNfInfo.numProgUnit))
                            {
                                popRaid = FALSE;
                                break;
                            }
                            pRaidReq = pRaidReq->next;
                        }
                    }
                    if (popRaid)
                    {
                        uint32_t raidDie, maxDieCnt = gBadDieInfo[stream].maxDieCnt;
                        raidDie = gBadDieInfo[stream].raidDie;

                        RaidReq_t* pRaidReq  = Raid_PopReqHead(RAID_REQ_POOL_FREE);
                        pRaidReq->wlIdx      = (plmtMgr->paaL.page / gNfInfo.numProgUnit);
                        pRaidReq->sRuIdx     = plmtMgr->paaL.ru;
                        pRaidReq->ru         = pRaidReq->sRuIdx;
                        pRaidReq->reqDoneCnt = (PU_NUM_PER_SPU - maxDieCnt - 1);
                        pRaidReq->procDie    = raidDie;
                        #if (VPINFO_ENABLE)
                        pRaidReq->fullPlane  = FALSE;
                        #endif
                        Raid_PushReq(stream, pRaidReq);
                        Debug_Log(cLogSpor, cLogInfo, ("[GC  ] POP RG for second Error handle SRU|0x%4x RG|%d WL|%03x RD|%d\n", plmtMgr->paaL.ru,
                            pRaidReq->raidGroup, pRaidReq->wlIdx, pRaidReq->reqDoneCnt));
                    }

                    GC_ProcPuProgError(servRu, WORD_MASK, TRUE);

                    //Tracelog
                    traceLogInfo.dw[0] = plmtMgr->paaL.ru;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcErrorHandleAfterPowerOn, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogSpor, cLogInfo, ("[GC  ] SRU|0x%4x prog error handle recovery\n", plmtMgr->paaL.ru));
                }
                else
                {
                    ASSERT(0);
                }
            }
            else
            {
                ASSERT(0);
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Send updatVac IPCC to LUT
**/
//-----------------------------------------------------------------------------
void Buffer_SendUpdateVac(void)
{
    while (gBufferCount[cBuffUpdateVac])
    {
        IpcUpdtL2P_t* pEntry;
        if((pEntry = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        {
            pEntry->dw[0] = cLutOpUpdateVac;
            pEntry->dw[1] = Buffer_PopQueue(cBuffUpdateVac);
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
        }
        Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Send Update Vac Cmd to LUT\n"));
    }
}
//-----------------------------------------------------------------------------
/**
    Check all media job done
**/
//-----------------------------------------------------------------------------

bool Buffer_CheckMediaDone(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        if(gMediaReqCnt[idx]!=0)
        {
            return FALSE;
        }
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Check all FCT job done
**/
//-----------------------------------------------------------------------------

bool Buffer_CheckFctDone(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        if (smPlpBeCheck[idx] == 0 || ((smPlpBufFreCnt[idx] + smPlpBufParityCnt[idx] + smPlpBufRRCnt[idx]) != gMediaReqCnt[idx]))
        {
            return FALSE;
        }
    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Check BE IPCC empty
**/
//-----------------------------------------------------------------------------

IDS_CODE bool Buffer_IsBeIpccEmpty(void)
{

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        uint32_t localQID = cB0Buffer_CqReqDone + idx;
        if (HalIpcc_PeekConsumerQueueEntry(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t)) == TRUE) return FALSE;

    }
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    Record all media Req Cnt
**/
//-----------------------------------------------------------------------------

void Buffer_RecordMediaReqCnt(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        ASSERT(gMediaReqCnt[idx] >= smPlpBufParityCnt[idx]);
        gPlpMediaReqCnt[idx] = gMediaReqCnt[idx] - smPlpBufParityCnt[idx];
        gMediaReqCnt[idx]    = smPlpBufParityCnt[idx];
    }
}

//-----------------------------------------------------------------------------
/**
    Record all media Req Cnt
**/
//-----------------------------------------------------------------------------

void Buffer_RecoverMediaReqCnt(void)
{
    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        gMediaReqCnt[idx] = gPlpMediaReqCnt[idx];
    }
}
//-----------------------------------------------------------------------------
/**
    BUFF Process Raid parity recover
**/
//-----------------------------------------------------------------------------
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
static void Buffer_ProcRecoverRaid(void)
{
    uint32_t plmtID;
    uint8_t  stream = 0, streamCnt;

    streamCnt = (gGcCloseRuStream != BYTE_MASK) ? (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM) : MAX_STREAM_NUM;
    while(stream < streamCnt)
    {
        if (stream == GC_STREAM_ID_CLOSE)
        {
            plmtID   = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
        }
        else

        {
            plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
        }

        // if(IS_CUR_PLMT_NEW(plmtID))
        // {
        //     Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] No Need Recover RAID|%d\n", stream));
        // }
        // else
        {
            if(GET_BIT(gPlpRaidReadBMP, stream))
            {
                PlmtCtrl_PlpStreamRaidRecover(stream, BYTE_MASK);
            }
        }
        stream++;
    }

    #if (LUT_RAID_ENABLE) /* OneBinOK */
    // FTL RAID
    uint8_t raidGroup;
    for (uint8_t pool = MINIRU_STATE_SS_LOG; pool < MINIRU_STATE_MAX; pool++)
    {
        raidGroup = smFtlRaidGroup[pool - MINIRU_STATE_POR];
        if (raidGroup != BYTE_MASK)
        {
            if (smSDFtlRaidReadBMP & BIT(pool))
            {
                Debug_Log(cLogSpor, cLogInfo, ("[RAID] Read by POR Type|%02x\n", pool));
            }
            else
            {
                PlmtCtrl_PlpStreamRaidRecover(BYTE_MASK, raidGroup);
            }
        }
    }
    #endif
    while(gPlpBufferMediaReqCnt)
    {
        Buffer_ProcMediaDone();
    }
}
#endif

static void Buffer_RecoverVac(void)
{
    // Check all pWriteMsg and deal with VAC
    // Premise that we deal with all WAIT_FIO_JOB, here only include no xferdone
    MsgRW_t* pMsg;
    uint32_t msgIdx, pu, ru, nullMsgcnt, wdrCnt0;
    uint16_t sRu, waitProcCnt;
    uint8_t  opCode, idx, wdrCnt, srvdLaaCnt;

    opCode = cBufferOpWrite4k;
    nullMsgcnt = wdrCnt0 = 0;

    for (msgIdx = 0; msgIdx < BUFMSG_CNT; msgIdx++)
    {
        pMsg = (MsgRW_t*)(&gBufferMsgPool[msgIdx]);
        if ((uint32_t)pMsg == NULL)
        {
            nullMsgcnt++;
            continue;
        }
        if ((pMsg->xferEntry.opCode <= opCode) && pMsg->xferEntry.ioWt.wXferWait == TRUE)
        {
            wdrCnt = pMsg->wr.wdrCnt;
            if (wdrCnt == 0)
            {
                if (pMsg->xferEntry.rand4k)
                {
                    wdrCnt++;
                }
                else
                {
                    wdrCnt0++;
                }
            }
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu = ru;
                ASSERT(sRu != WORD_MASK);
                SRU_VAC(sRu) += (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
            }
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && pMsg->xferEntry.ioWt.wXferWait == TRUE)
        {
            wdrCnt = pMsg->wr.wdrCnt;
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu = ru;
                ASSERT(sRu != WORD_MASK);
                SRU_VAC(sRu) ++;
                Debug_Log(cLogSpor, cLogInfo,("[VAC ] inFlght SRU|0x%4X i|%d cid|%d\n", sRu, idx, pMsg->xferEntry.hostCmdId));
            }
        }
        #endif
        #if (TCG_ENABLE)
        else if (pMsg->xferEntry.opCode == cBufferOpTcgWriteLaa)
        {
            uint32_t pWaitAllDone = ((BufferMsg_t*)pMsg)->ipcParam[6];
            if (pWaitAllDone == TRUE)
            {
                for (uint32_t issueCnt = 0; issueCnt < gTcgWriteBuff->issueCnt; issueCnt++)
                {
                    Pba_t* pba = NULL;
                    pba = &(gTcgWriteBuff->pba[issueCnt]);
                    sRu = pba->paaL.ru;
                    ASSERT(sRu != WORD_MASK);
                    SRU_VAC(sRu) ++;
                    D_PRINTF("Issue|%d SRU|%d\n", issueCnt, sRu);
                }
            }
        }
        #endif
    }
    if (wdrCnt0)
    {
        D_PRINTF("wdrCnt0|%03x\n", wdrCnt0);
    }
    if (nullMsgcnt)
    {
        D_PRINTF("NullMsgCnt|%03x\n", nullMsgcnt);
    }

    // corner case
    waitProcCnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC];
    for (msgIdx = 0; msgIdx < waitProcCnt; msgIdx++)
    {
        pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
        if ((pMsg->xferEntry.opCode <= opCode)  && pMsg->xferEntry.ioWt.wXferWait == FALSE && pMsg->wr.srvdLaaCnt != 0)
        {
            wdrCnt     = pMsg->wr.wdrCnt;
            srvdLaaCnt = pMsg->wr.srvdLaaCnt;
            if (wdrCnt == 0 && pMsg->xferEntry.rand4k)
            {
                wdrCnt++;
                srvdLaaCnt++;
            }
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu  = ru;
                ASSERT(sRu != WORD_MASK);
                SRU_VAC(sRu) += (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
                Debug_Log(cLogSpor, cLogInfo,("[VAC ] SRU|0x%4X i|%d C|%d\n", sRu, idx, pba->paaCnt));
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = sRu;
                traceLog.dw[1] = idx;
                traceLog.dw[2] = pba->paaCnt;
                TRACELOG_RECORD_INFO(cTrFakePlpVacRecover, &traceLog, sizeof(uint32_t) * 3);
                #endif
                srvdLaaCnt -= (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
            }
            ASSERT(srvdLaaCnt == 0);
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && pMsg->xferEntry.ioWt.wXferWait == FALSE && pMsg->wr.wdrCnt != 0)
        {
            //???
            wdrCnt = pMsg->wr.wdrCnt;
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu = ru;
                ASSERT(sRu != WORD_MASK);
                SRU_VAC(sRu) ++;
                Debug_Log(cLogSpor, cLogInfo,("[VAC ] uTrimC SRU|0x%4X i|%d cid|%d\n", sRu, idx, pMsg->xferEntry.hostCmdId));
            }
        }
        #endif
        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pMsg);
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE])
    {
        uint16_t msgCnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE];

        for (uint16_t i = 0; i < msgCnt; i++)
        {
            pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
            if ((uint32_t)pMsg == NULL) ASSERT(0);

            if ((pMsg->xferEntry.opCode <= opCode) && pMsg->xferEntry.ioWt.wXferWait == FALSE)
            {
                wdrCnt = pMsg->wr.wdrCnt;
                if (wdrCnt == 0)
                {
                    if (pMsg->xferEntry.rand4k)
                    {
                        wdrCnt++;
                    }
                    else
                    {
                        ASSERT(0);
                    }
                }

                for (idx = 0; idx < wdrCnt; idx++)
                {
                    Pba_t* pba = NULL;
                    pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                    pu  = pba->puIdx;
                    ru  = pba->paaL.ru;
                    sRu = ru;
                    ASSERT(sRu != WORD_MASK);
                    SRU_VAC(sRu) += (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
                }
            }
            #if (TCG_ENABLE)
            else if(pMsg->xferEntry.opCode == cBufferOpTcgWriteLaa)
            {
                uint32_t pWaitAllDone = ((BufferMsg_t*)pMsg)->ipcParam[6];
                if (pWaitAllDone == FALSE)
                {
                    for (uint32_t issueCnt = 0; issueCnt < gTcgWriteBuff->issueCnt; issueCnt++)
                    {
                        Pba_t* pba = NULL;
                        pba = &(gTcgWriteBuff->pba[issueCnt]);
                        sRu = pba->paaL.ru;
                        ASSERT(sRu != WORD_MASK);
                        SRU_VAC(sRu) ++;
                        D_PRINTF("L2P Issue|%d SRU|%d\n", issueCnt, sRu);
                    }
                }
                else
                {
                    ASSERT(0);
                }
            }
            #endif
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && pMsg->xferEntry.ioWt.wXferWait == FALSE)
            {
                uint32_t trimdiv = pMsg->xferEntry.ioWt.trimdiv;
                wdrCnt = pMsg->wr.wdrCnt - trimdiv;
                for (idx = 0; idx < wdrCnt; idx++)
                {
                    Pba_t* pba = NULL;
                    pba = PBABUF(pMsg->xferEntry.hostCmdId, idx + trimdiv);
                    pu  = pba->puIdx;
                    ru  = pba->paaL.ru;
                    sRu = ru;
                    ASSERT(sRu != WORD_MASK);
                    SRU_VAC(sRu) ++;
                    Debug_Log(cLogSpor, cLogInfo,("[VAC ] L2P SRU|0x%4X i|%d.%d div|%d cid|%d\n", sRu, i, idx, trimdiv, pMsg->xferEntry.hostCmdId));
                }
            }
            else if (((pMsg->xferEntry.opCode <= opCode) || (pMsg->xferEntry.opCode == cBufferOpTrimUnalign)) && pMsg->xferEntry.ioWt.wXferWait == TRUE)
            #else
            else if (pMsg->xferEntry.opCode <= opCode && pMsg->xferEntry.ioWt.wXferWait == TRUE)
            #endif
            {
                ASSERT(0);
            }
            BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t*)pMsg);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR Fake Plp
**/
//-----------------------------------------------------------------------------

IDS_CODE static void Buffer_ProcFakePlp(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    PlpAreaInfo_t* areaInfo;
    Error_t  errorSpi   = cEcNoError;
    uint32_t addr;
    uint32_t size       = sizeof(PlpStateInfo_t);
    uint32_t jobCnt     = 0;
    uint16_t retryCount = 3, pu;
    uint8_t  waitPool, waitPoolhalt, cpuId, eraseNorSlot;
    bool     pgbOk = TRUE, pgsOk = TRUE; //pgb:bus pgs:storage

    // fakePlp status set
    if (smPlpIC == MPS_MP5515)
    {
        pgsOk = FALSE; //Low
    }

    if (Buffer_CheckMediaDone())
    {
        // Recover mediaReqCnt and let media go out plp first
        Buffer_RecoverMediaReqCnt();
        PLP_SET_STATUS(CPU_FUNC_MEDIA_MAIN, PLP_CHARGE);
        PLP_SET_STATUS(CPU_FUNC_MEDIA_PARA0, PLP_CHARGE);
        PLP_SET_STATUS(CPU_FUNC_MEDIA_PARA1, PLP_CHARGE);
    }
    else
    {
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            D_PRINTF("[BUFF] Idx|%01x Cnt|%03x\n", idx, gMediaReqCnt[idx]);
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = idx;
            traceLog.dw[1] = gMediaReqCnt[idx];
            TRACELOG_RECORD_INFO(cTrFakePlpReqCntError, &traceLog, sizeof(uint32_t) * 2);
            #endif
        }
        ASSERT(0);
    }

    // Reset dummy vac (normal mode) and P2L updatIdx()
    Buffer_RecoverVac();
    smPlpSporStage = PlpSporFakeRecoverVac;

    //Reset POR tag
    SYSINFO->d.FtlData.d.PorQbtTag = gPlpPorTag;
    // Reset gUpdateIdx
    uint32_t plmtID;
    uint8_t  stream;
    for (stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
        if (BUFIDX_OF_PLID(plmtID) != BUF_NULL_START)
        {

            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = gUpdateIdx[stream];
            traceLog.dw[1] = stream;
            TRACELOG_RECORD_INFO(cTrFakePlpP2lRecover, &traceLog, sizeof(uint32_t) * 2);
            #endif
            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Reset gUdateIdx|%x stream|%02x\n", gUpdateIdx[stream], stream));
            gUpdateIdx[stream]--;
        }
    }

    // push halt job back
    for (waitPoolhalt = FIO_REQ_POOL_SPOR_HALT_BE; waitPoolhalt <= FIO_REQ_POOL_SPOR_ORDER_GFLUSH; waitPoolhalt++)
    {
        jobCnt = gFioReqInfo->reqCnt[waitPoolhalt];
        while(jobCnt--)
        {
            FioReq_t* pReq = FIO_PopReqHead(waitPoolhalt);
            if (waitPoolhalt == FIO_REQ_POOL_SPOR_HALT_BE)
            {
                uint16_t  die  = pReq->reqHdr.die;
                waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
            }
            else
            {
                waitPool = FIO_REQ_POOL_ORDER_HOST_FLUSH + (waitPoolhalt - FIO_REQ_POOL_SPOR_ORDER_HFLUSH);
            }
            FIO_PushReq(waitPool, pReq);
        }
    }

    // Reset RAID
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Buffer_ProcRecoverRaid();
    #endif

    // Debug plpStateInfo
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] stateTag|%x MiniSru|%x\n", gPlpStateInfo.stateTag, gPlpStateInfo.miniSru));
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = gPlpStateInfo.stateTag;
    traceLog.dw[1] = gPlpStateInfo.miniSru;
    TRACELOG_RECORD_INFO(cTrFakePlpInfo, &traceLog, sizeof(uint32_t) * 2);
    #endif
    areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
    for(uint8_t idx = 0; idx < (PLP_AREA_TOTAL_CNT); idx++)
    {
        if(areaInfo[idx].tag != DWORD_MASK)
        {
            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Area[%02x] Tag|%x aucnt|%04x Paa|%x\n", idx, areaInfo[idx].tag,
            areaInfo[idx].auCnt,  areaInfo[idx].startPaa));

            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = idx;
            traceLog.dw[1] = areaInfo[idx].tag;
            traceLog.dw[2] = areaInfo[idx].auCnt;
            traceLog.dw[3] = areaInfo[idx].startPaa.all;
            TRACELOG_RECORD_INFO(cTrFakePlpAreaInfo, &traceLog, sizeof(uint32_t) * 4);
            #endif
        }
    }

    // reset gPlpSPORInfo, gPlpStateInfo
    MEM_SET(&gPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
    MEM_SET(&gPlpStateInfo, 0xFF, sizeof(PlpStateInfo_t));

    // reset auCnt to 0
    for (uint8_t stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        gPlpStateInfo.areaWriteBuffer[stream].auCnt = 0;
    }
    gPlpStateInfo.areaLBAList.auCnt     = 0;
    for (uint8_t idx = 0; idx < PLP_PLPSI_AREA_CNT; idx++)
    {
        gPlpStateInfo.areaPLPSI[idx].auCnt = 0;
    }
    for (uint8_t stream = 0; stream < (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM); stream++)
    {
        gPlpStateInfo.areaP2LD[stream].auCnt = 0;
        gPlpStateInfo.areaP2LI[stream].auCnt = 0;
        gPlpStateInfo.areaRAID[stream].auCnt = 0;
    }
    for (uint8_t pool = MINIRU_STATE_POR; pool < MINIRU_STATE_MAX; pool++)
    {
        gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt = 0;
    }
    SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.auCnt = 0;
    MEM_SET((void*)&smPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
    MEM_SET((void*)&smPlpStateInfo, 0xFF, sizeof(PlpStateInfo_t));

    // GC related
    if (gForceStopGc == TRUE)
    {
        if (smShutDownTag == FALSE || gGcStateInfo.shutdownGc)
        {
            gGcStateInfo.forceStopGc = (gCaFakePlp == TRUE)? TRUE : FALSE;
            gForceStopGc             = FALSE;
        }

        PlmtCtrl_CheckGcTrigger();

        // Wait LUT sync VAC
        while (smPlpSporStage != PlpSporFakeSyncVac){__nop();}
        Buffer_PorRelease(TRUE);
        smPlpSporStage = PlpSporFakeVacChk;

        if (gShutdownInfo.shutDownTag == FALSE)
        {
            gGcShutInfo.all32 = 0;
        }

        gGcStateInfo.srcRu = GC_DEFAULT_RU;

        Buffer_OpenRuCheck();
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Recover Gc\n"));
    }
    if (gShutdownInfo.shutDownTag == FALSE) // not in shutdown
    {
        MEM_CLR(&gShutdownInfo, sizeof(ShutdownInfo_t));
        gShutdownInfo.oldPu = WORD_MASK;
    }
    MEM_CLR((void*)&(smPlpBeCheck[0]), sizeof(uint8_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufFreCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpLutFreCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufParityCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    MEM_CLR((void*)&(smPlpBufRRCnt[0]), sizeof(uint16_t) * BE_CPU_NUM);
    smGcLastBufIdx        = WORD_MASK;
    xorTrkInfo.forceUpdCQ = FALSE;
    smSporDoneFlag        = FALSE;
    smBuffWaitDone        = FALSE;
	gMaxDieFlushThres     = MAX_DIE_FLUSH_THRES;
    while (smPlpSporStage != PlpSporFakeLut){Buffer_ProcMediaDone();}

    // debug dump
    Buffer_FakePlpMarkerDump();

    // INFO ERASE
    eraseNorSlot = (smSDNorSlot) ? 0 : 1;
    addr         = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * eraseNorSlot);
    errorSpi = HalSflash_EraseSector(deviceId, addr, 1, retryCount, pSfDevices);
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] SPI E %X error=%X\n", addr, errorSpi));
    smSDNorEraseDone = TRUE;
    smSDNorSlot      = eraseNorSlot;

    // MRK ERASE
    if (smPlpMrkWriteAddr != SFH_PLPMRKA_BYTE)
    {
        ASSERT((smPlpMrkWriteAddr == SFH_PLPMRK0_BYTE) || (smPlpMrkWriteAddr == SFH_PLPMRK1_BYTE));
        smPlpMrkWriteAddr = (smPlpMrkWriteAddr == SFH_PLPMRK0_BYTE) ? SFH_PLPMRK1_BYTE : SFH_PLPMRK0_BYTE;
    }
    errorSpi = HalSflash_EraseSector(deviceId, smPlpMrkWriteAddr, SFH_PLPMRK0_COUNT, retryCount, pSfDevices);
    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] MRK E %X error=%X\n", smPlpMrkWriteAddr, errorSpi));

    // Erase TraceLog Nor
    if (pFwCfg->bootMode != cInitBootFwUpdated)
    {
        HalSflash_EraseSector(cSfDeviceIndex0, SFH_TRACE_BYTE, SFH_TRACE_COUNT, 3, SerailFlash_GetDeviceTable());
        HalSflash_EraseSector(cSfDeviceIndex0, SFH_WORKLOADLOG_BYTE, SFH_WORKLOADLOG_COUNT, 3, SerailFlash_GetDeviceTable());
        Debug_Log(cLogSpor, cLogInfo, ("[TR] Erase NOR\n"));
    }

#if (PLP_TRACELOG)
    // TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = addr;
    traceLog.dw[1] = smPlpMrkWriteAddr;
    traceLog.dw[2] = errorSpi;
    TRACELOG_RECORD_INFO(cTrFakePlpSpi, &traceLog, sizeof(uint32_t) * 3);
    #endif
    Debug_Log(cLogSpor, cLogInfo, ("[RAID] DieCnt H|%d GC|%d\n", gDieProgCnt[0 + MAX_DIE_NUM * HOST_FLUSH_STREAM_ID], gDieProgCnt[0 + MAX_DIE_NUM * GC_FLUSH_STREAM_ID]));

    // check PGS & PGB, make sure power is ok
    while ((HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS) != pgbOk) || (HalApb_GetGpioInputValue(PLP_TESTPIN_STRPG) != pgsOk)){__nop();};
    // Go out PLP
    for (cpuId = 0; cpuId < 10; cpuId++)
    {
        PLP_SET_STATUS(cpuId, PLP_CHARGE);
    }
    MEM_CLR((void*)&smPlpCoreStat[0], (sizeof(uint8_t) * TOTAL_CORE_NUMBER));
    SharedVarApi_ThermalThrottlingDisable(FALSE);
    smPlpSporStage = PlpSPOREnd;
    gFakePlpEvent  = TRUE;
    gPlpEvent      = FALSE;
    gPlpIrq        = FALSE;
    #if (BE_WRITE_DONE_EN == FALSE) // AutoCQ
    uint32_t wrPointer, rdPointer;
    wrPointer = (gFwiaBufferFwllCqMgr->cq.enPtrPost) ? gFwiaBufferFwllCqMgr->cq.ptrPost0.wrPtr : *(gFwiaBufferFwllCqMgr->cq.noPtrPost.pHwWrPtr);
    rdPointer = gFwiaBufferFwllCqMgr->cq.fwRdPtr;
    Debug_Log(cLogSpor, cLogInfo, ("[FWIA] Wd|%x.%x Rd|%x.%x\n", gWrPtr, wrPointer, gRdPtr, rdPointer));
    HalNvme_FwiaEnable(ENABLE);
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Enable FWIA\n"));
    #endif
}

//-----------------------------------------------------------------------------
/**
    BUFFER Process shared memory update
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcSmUpdate(uint8_t type, bool g2sm)
{
    switch(type)
    {
        case PlpSPORInfo:
        {
            if(g2sm)
            {
                MEM_COPY((void*)&smPlpSPORInfo, &gPlpSPORInfo, sizeof(PlpSPORInfo_t));
            }
            else
            {
                ASSERT(smPlpSPORInfo.blk != WORD_MASK);
                MEM_COPY(&gPlpSPORInfo, (void*)&smPlpSPORInfo, sizeof(PlpSPORInfo_t));
                #if (PLP_LOG_MUTE == FALSE)
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] BLK|%d.%d pg|%d.%d pl|%d.%d die|%d.%d\n", gPlpSPORInfo.blk, smPlpSPORInfo.blk,
                gPlpSPORInfo.page, smPlpSPORInfo.page, gPlpSPORInfo.plane, smPlpSPORInfo.plane, gPlpSPORInfo.die, smPlpSPORInfo.die));
                #endif
            }
            break;
        }
        case PlpStateInfo:
        {
            if(g2sm)
            {
                MEM_COPY((void*)&smPlpStateInfo, &gPlpStateInfo, sizeof(PlpStateInfo_t));
            }
            else
            {
                MEM_COPY(&gPlpStateInfo, (void*)&smPlpStateInfo, sizeof(PlpStateInfo_t));
            }
            break;
        }
        default:
        {
            ASSERT(0);
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    Modify BE FIO req at Plp.
**/
//-----------------------------------------------------------------------------

static void Buffer_ModifyReq(void)
{
    FioReq_t*   pReq;
    uint32_t    jobCnt = 0;
    uint16_t    bufIdx, reqCnt[BUFF2BE_TYPE_COUNT] = {0};
    uint8_t     waitPool, waitPoolhalt;

    // Check all stream RAID pool
    PlmtCtrl_SporRaidFullChk();

    if (gFioReqInfo->reqWaitBmap)
    {
        // First: Push all to halt pool
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool <= FIO_REQ_POOL_ORDER_GC_FLUSH; waitPool++)
        {
            jobCnt = gFioReqInfo->reqCnt[waitPool];
            waitPoolhalt = (waitPool > FIO_REQ_POOL_WAIT_BE2_IPC) ? \
                (FIO_REQ_POOL_SPOR_ORDER_HFLUSH + (waitPool - FIO_REQ_POOL_ORDER_HOST_FLUSH)) : (FIO_REQ_POOL_SPOR_HALT_BE);
            // ASSERT(gFioReqInfo->reqCnt[waitPoolhalt] == 0);
            Debug_Log(cLogSpor, cLogDebug, ("Pool|%x Cnt|%x\n", waitPool, jobCnt));
            while (jobCnt--)
            {
                pReq = FIO_PopReqHead(waitPool);
                reqCnt[pReq->sq.css]++;
                Buffer_updatePbaInfo(pReq); // deal with GC read write and P2L
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                if(pReq->sq.css != BUFF2BE_PARITYWRITE)
                #endif
                {
                    if (pReq->sq.css == BUFF2BE_GCREAD)
                    {
                        bufIdx = pReq->sq.gcBufIdx;
                        ASSERT(bufIdx!=GC_BUF_UNALLOC_IDX);
                        if (bufIdx == gGcSporRelBufIdx) // release read fio of last aloc bufIdx
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("Pop CSS|%02x buf|%04x\n", pReq->sq.css, pReq->sq.gcBufIdx));
                        }
                        else
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("NoRe CSS|%x buf|%x\n", pReq->sq.css, pReq->sq.gcBufIdx));
                            FIO_PushReq(waitPoolhalt, pReq);
                        }
                    }
                    else
                    {
                        FIO_PushReq(waitPoolhalt, pReq);
                    }
                }
                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                else
                {
                    // Send parity write cmd to BE, won't have order issue
                    Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Get prity write cmd Pool|%x\n", waitPool));
                    FIO_PushReq(waitPool, pReq);
                }
                #endif
            }
        }

        // Second: Modify NM write cmd & Find P2L flush cmd
        ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LD_FLUSH] == 0);
        ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LI_FLUSH] == 0);
        for (waitPoolhalt = FIO_REQ_POOL_SPOR_HALT_BE; waitPoolhalt <= FIO_REQ_POOL_SPOR_ORDER_GFLUSH; waitPoolhalt++)
        {
            // Need to consider job of shutdownflush & flush
            // if (waitPoolhalt == FIO_REQ_POOL_SPOR_ORDER_GFLUSH)
            // {
            //     Debug_Log(cLogSpor, cLogInfo, ("GC P|%x JC|%x\n", waitPoolhalt, gFioReqInfo->reqCnt[waitPoolhalt]));
            //     continue;
            // }

            jobCnt = gFioReqInfo->reqCnt[waitPoolhalt];
            if (jobCnt)
            {
                Debug_Log(cLogSpor, cLogDebug, ("NM Pool|%x JobCnt|%x\n", waitPoolhalt, jobCnt));
            }
            while (jobCnt--)
            {
                pReq =  FIO_PopReqHead(waitPoolhalt);
                // ToDo: consider P2L job
                if (pReq->reqHdr.op == cReqMediaWrite)
                {
                    if (pReq->sq.css == BUFF2BE_P2LWRITE)
                    {
                        // Copy & push P2L job to FIO_REQ_POOL_SPOR_P2L_FLUSH
                        while (!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
                            Buffer_ProcMediaDone();
                        }
                        // FioReq_t* pReqCpy = FIO_PopReqHead(FIO_REQ_POOL_FREE);
                        // MEM_COPY(pReqCpy, pReq, sizeof(FioReq_t));
                        FioReq_t* pReqCpy = P2L_PlpCopyReq(pReq, FALSE);
                        // P2L info flush
                        if (pReq->reqHdr.die == (P2L_GetP2lInfoDie(pReq->sq.paaL.ru)) && pReq->sq.paaL.page == (TLC_PAGE_NUM - gNfInfo.numProgUnit))
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("Get P2L Info FIO, push Pool|%x\n", FIO_REQ_POOL_SPOR_P2LI_FLUSH));
                            FIO_PushReq(FIO_REQ_POOL_SPOR_P2LI_FLUSH, pReqCpy);
                        }
                        // P2L data flush
                        else
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("Get P2L Data FIO, push Pool|%x\n", FIO_REQ_POOL_SPOR_P2LD_FLUSH));
                            FIO_PushReq(FIO_REQ_POOL_SPOR_P2LD_FLUSH, pReqCpy);
                        }
                    }
                }
                // push Req back to halt pool for fake plp
                // Need to consider whether halt all run time req is ok?
                FIO_PushReq(waitPoolhalt, pReq);
            }
        }
    }
    else
    {
        Debug_Log(cLogSpor, cLogDebug, ("[BUFF] No job need modify!\n"));
    }
    //debug log
    for (uint8_t css = 0; css < BUFF2BE_TYPE_COUNT; css++)
    {
        if (reqCnt[css])
        {
            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] cs|%02x C|%03x\n", css, reqCnt[css]));
        }
    }
    // Send FIO to BE ASAP
    while (gFioReqInfo->reqWaitBmap)
    {
        for (uint32_t idx = 0; idx < MAX_FLUSH_STREAM_CNT; idx++)
        {
            ASSERT(gPauseFlush[idx] == FALSE);
        }
        Buffer_ProcMediaReq();
    }
}

//-----------------------------------------------------------------------------
/**
    Clean wait_L2P & wait_FIO pool at Plp.
**/
//-----------------------------------------------------------------------------

static void Buffer_CleanWaitPoolMsg(void)
{
    PlacementMgr_t *plmtMgr;
    uint32_t plmtID;
    uint8_t stream = 0;

    // clean pool to avoid assert at UpdateVac
    Buffer_SendUpdateVac();

    while(stream < MAX_STREAM_NUM)
    {
        plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr = &PLMTMGR(plmtID);
        if (gDummyVac[stream]) // P2L
        {
            Debug_Log(cLogSpor, cLogDebug, ("[P2L ] DV: %d\n", gDummyVac[stream]));
            PlmtCtrl_UpdateVac(plmtMgr->paaL.ru, 0, gDummyVac[stream]);
            gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gDummyVac[stream];
            gDummyVac[stream] = 0;
        }
        stream++;
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE])
    {
        uint16_t msgCnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE];
        uint32_t msgIdx, flushBmp, pu, ru, pbaCnt;
        uint16_t sRu;
        uint8_t  idx, wdrCnt, vacChange = FALSE;
        bool     noXferDone;
        noXferDone = FALSE;
        for (uint16_t i = 0; i < msgCnt; i++)
        {
            MsgRW_t* pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
            // pMsg = (MsgRW_t*)gCmdId2MsgAddr[msgIdx];
            if ((uint32_t)pMsg == NULL)
            {
                ASSERT(0);
            }

            if ((pMsg->xferEntry.opCode <= cBufferOpWrite4k) && pMsg->xferEntry.ioWt.wXferWait == FALSE)
            {
                noXferDone = TRUE;
                wdrCnt = pMsg->wr.wdrCnt;
                if (wdrCnt == 0)
                {
                    if (pMsg->xferEntry.rand4k)
                    {
                        wdrCnt++;
                    }
                    else
                    {
                        ASSERT(0);
                    }
                }
                for (idx = 0; idx < wdrCnt; idx++)
                {
                    Pba_t* pba = NULL;
                    pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                    pbaCnt = (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
                    pu  = pba->puIdx;
                    ru  = pba->paaL.ru;
                    sRu = ru;
                    ASSERT(sRu != WORD_MASK);
                    PlmtCtrl_UpdateVac(sRu, 0, pbaCnt); // normal mode
                }
            }
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && pMsg->xferEntry.ioWt.wXferWait == FALSE)
            {
                uint32_t trimdiv = pMsg->xferEntry.ioWt.trimdiv;
                wdrCnt = pMsg->wr.wdrCnt - trimdiv;
                for (idx = 0; idx < wdrCnt; idx++)
                {
                    Pba_t* pba = NULL;
                    pba = PBABUF(pMsg->xferEntry.hostCmdId, idx + trimdiv);
                    pu  = pba->puIdx;
                    ru  = pba->paaL.ru;
                    sRu = ru;
                    ASSERT(sRu != WORD_MASK);
                    PlmtCtrl_UpdateVac(sRu, 0, 1); // normal mode
                }
            }
            #if (TCG_ENABLE)
            else if(pMsg->xferEntry.opCode == cBufferOpTcgWriteLaa)
            {
                uint32_t pWaitAllDone = ((BufferMsg_t*)pMsg)->ipcParam[6];
                if (pWaitAllDone == FALSE)
                {
                    for (uint32_t issueCnt = 0; issueCnt < gTcgWriteBuff->issueCnt; issueCnt++)
                    {
                        Pba_t* pba = NULL;
                        pba = &(gTcgWriteBuff->pba[issueCnt]);
                        sRu = pba->paaL.ru;
                        ASSERT(sRu != WORD_MASK);
                        PlmtCtrl_UpdateVac(sRu, 0, 1); // normal mode
                        D_PRINTF("L2P Issue|%d SRU|%d\n", issueCnt, sRu);
                    }
                }
                else
                {
                    ASSERT(0);
                }
            }
            #endif
            else if (((pMsg->xferEntry.opCode <= cBufferOpWrite4k) || (pMsg->xferEntry.opCode == cBufferOpTrimUnalign)) && pMsg->xferEntry.ioWt.wXferWait == TRUE)
            #else
            else if (pMsg->xferEntry.opCode <= cBufferOpWrite && pMsg->xferEntry.ioWt.wXferWait == TRUE)
            #endif
            {
                D_PRINTF("opCode|%x wXferWait|%x\n", pMsg->xferEntry.opCode, pMsg->xferEntry.ioWt.wXferWait);
                ASSERT(0);
            }
            else
            {
                D_PRINTF("opCode|%x wXferWait|%x\n", pMsg->xferEntry.opCode, pMsg->xferEntry.ioWt.wXferWait);
                ASSERT(0);
            }

            BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t*)pMsg);
        }
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] DWU L2P Cmd\n"));
    }

    Buffer_SendUpdateVac();

    Buffer_SendPlpMarker(PlpMrkBufChkLutIpc);
    BufferCore_HandleSporLutIpc();

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_FIO_JOB])
    {
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] WFJ P|%d\n", gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_FIO_JOB]));
    }

    ASSERT((gBufferCount[cBuffUpdateVac] == 0));
}

//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR P2L
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcP2L(uint8_t stream)
{

    while(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 4) //max 3 data + 1 info
    {
        Buffer_ProcMediaReq();
        Buffer_ProcMediaDone();
    }
    P2L_PlpProcP2L(stream);

    // ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LD_FLUSH] == 0);
    // ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LI_FLUSH] == 0);
}
//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR update Pba info
**/
//-----------------------------------------------------------------------------

static void Buffer_updatePbaInfo(FioReq_t* pReq)
{
    PlacementMgr_t *plmtMgr;
    uint32_t ofst, plmtID;
    uint16_t pu, puId, puStream, bufIdx, sRu, sRuCur, sRuSys;
    uint8_t  stream;
    PaaL_t   paaL, paaLSys;

    if(pReq->sq.css == BUFF2BE_P2LWRITE || \
       pReq->sq.css == BUFF2BE_GCWRITE  || \
       pReq->sq.css == BUFF2BE_GCREAD)
    {
        if (pReq->sq.css == BUFF2BE_GCREAD)
        {
            bufIdx        = pReq->sq.gcBufIdx;
            paaL.ru       = gGcBufInfo[bufIdx].destRu;
            paaL.page     = gGcBufInfo[bufIdx].progWl * gNfInfo.numProgUnit;
            pu            = gGcBufInfo[bufIdx].progPu;
            stream        = GC_STREAM_ID;
            plmtID        = PLMTID(CURR_PLMT_PU_ID, stream);
            if (pReq->sq.gcBufIdx == gGcSporRelBufIdx) return;
        }
        else
        {
            paaL.all32    = pReq->sq.paaL.all32;
            plmtID        = pReq->plmtID;
            pu            = pReq->reqHdr.die;
            puStream      = CURR_PLMT_PU_ID;
            stream        = (pReq->sq.css == BUFF2BE_GCWRITE) ? GC_STREAM_ID : (plmtID - (puStream * MAX_STREAM_NUM));
        }

        plmtMgr       = &PLMTMGR(plmtID);
        ofst          = (stream * SI_MAX_PU_PER_RU) + pu;
        paaLSys.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
        ASSERT(ofst<MAX_PU_STREAM_CNT);
        sRuCur = plmtMgr->paaL.ru;
        sRu    = paaL.ru;

        if (paaLSys.all32 == DWORD_MASK) // new
        {
            SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
        }
        else if (sRu != sRuCur) // cross sRu
        {
            sRuSys = paaLSys.ru;
            if ((sRuSys == sRu) && (paaL.page > paaLSys.page)) return;
            SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
        }
        else if (paaL.page < paaLSys.page) // less page
        {
            sRuSys = paaLSys.ru;
            if ((sRuSys != sRu)) return;
            SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = paaL.all32;
        }
        else // no update
        {
            Debug_Log(cLogSpor, cLogDebug, ("NoUp css|%02x pu|%02x page|%04x stream|%02x\n",
            pReq->sq.css, pu, paaL.page, stream));
        }
    }
    else
    {
        Debug_Log(cLogSpor, cLogDebug, ("No update css|%x\n", pReq->sq.css));
    }
}

static void Buffer_NoXferdoneVac(void)
{
    // Check all pWriteMsg and deal with VAC
    // Premise that we deal with all WAIT_FIO_JOB, here only include no xferdone
    MsgRW_t* pMsg;
    uint32_t msgIdx, flushBmp, pu, ru, nullMsgcnt, wdrCnt0, pbaCnt;
    uint16_t sRu, waitProcCnt, srvdLaaCnt;
    uint8_t  opCode, idx, wdrCnt;

    nullMsgcnt = 0;
    wdrCnt0    = 0;
    opCode = cBufferOpWrite4k;

    Buffer_SendUpdateVac();
    for (msgIdx = 0; msgIdx < BUFMSG_CNT; msgIdx++)
    {
        pMsg = (MsgRW_t*)(&gBufferMsgPool[msgIdx]);
        if ((uint32_t)pMsg == NULL)
        {
            nullMsgcnt++;
            continue;
        }
        if ((pMsg->xferEntry.opCode <= opCode) && pMsg->xferEntry.ioWt.wXferWait == TRUE)
        {
            wdrCnt = pMsg->wr.wdrCnt;
            if (wdrCnt == 0)
            {
                if (pMsg->xferEntry.rand4k)
                {
                    wdrCnt++;
                }
                else
                {
                    wdrCnt0++;
                }
            }
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba  = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pbaCnt = (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
                pu   = pba->puIdx;
                ru   = pba->paaL.ru;
                sRu  = ru;
                ASSERT(sRu != WORD_MASK);
                PlmtCtrl_UpdateVac(sRu, 0, pbaCnt);
            }
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && (pMsg->xferEntry.ioWt.wXferWait == TRUE))
        {
            wdrCnt = pMsg->wr.wdrCnt;
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu = ru;
                ASSERT(sRu != WORD_MASK);
                PlmtCtrl_UpdateVac(sRu, 0, 1); // normal mode
            }
        }
        #endif
        #if (TCG_ENABLE)
        else if(pMsg->xferEntry.opCode == cBufferOpTcgWriteLaa)
        {
            uint32_t pWaitAllDone = ((BufferMsg_t*)pMsg)->ipcParam[6];
            if (pWaitAllDone == TRUE)
            {
                for (uint32_t issueCnt = 0; issueCnt < gTcgWriteBuff->issueCnt; issueCnt++)
                {
                    Pba_t* pba = NULL;
                    pba = &(gTcgWriteBuff->pba[issueCnt]);
                    sRu = pba->paaL.ru;
                    ASSERT(sRu != WORD_MASK);
                    PlmtCtrl_UpdateVac(sRu, 0, 1); // normal mode
                    D_PRINTF("Issue|%d SRU|%d\n", issueCnt, sRu);
                }
            }
        }
        #endif
    }
    // corner case
    waitProcCnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC];
    for (msgIdx = 0; msgIdx < waitProcCnt; msgIdx++)
    {
        pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
        if ((pMsg->xferEntry.opCode <= opCode) && pMsg->xferEntry.ioWt.wXferWait == FALSE && pMsg->wr.srvdLaaCnt != 0)
        {
            wdrCnt     = pMsg->wr.wdrCnt;
            srvdLaaCnt = pMsg->wr.srvdLaaCnt;
            if (wdrCnt == 0 && pMsg->xferEntry.rand4k)
            {
                wdrCnt++;
                srvdLaaCnt++;
            }
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba    = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pbaCnt = (pMsg->xferEntry.rand4k) ? 1 : pba->paaCnt;
                pu     = pba->puIdx;
                ru     = pba->paaL.ru;
                sRu    = ru;
                ASSERT(sRu != WORD_MASK);
                PlmtCtrl_UpdateVac(sRu, 0, pbaCnt);
                srvdLaaCnt -= pbaCnt;
                Debug_Log(cLogSpor, cLogInfo,("[VAC ] SRU|0x%4X i|%d C|%d\n", sRu, idx, pbaCnt));
            }
            ASSERT(srvdLaaCnt == 0);
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        else if ((pMsg->xferEntry.opCode == cBufferOpTrimUnalign) && pMsg->xferEntry.ioWt.wXferWait == FALSE && pMsg->wr.wdrCnt != 0)
        {
            //???
            wdrCnt = pMsg->wr.wdrCnt;
            for (idx = 0; idx < wdrCnt; idx++)
            {
                Pba_t* pba = NULL;
                pba = PBABUF(pMsg->xferEntry.hostCmdId, idx);
                pu  = pba->puIdx;
                ru  = pba->paaL.ru;
                sRu = ru;
                ASSERT(sRu != WORD_MASK);
                PlmtCtrl_UpdateVac(sRu, 0, 1); // normal mode
                Debug_Log(cLogSpor, cLogInfo,("[VAC ] uTrim SRU|0x%4X i|%d cid|%d\n", sRu, idx, pMsg->xferEntry.hostCmdId));
            }
        }
		#endif
        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pMsg);
    }

    if (wdrCnt0)
    {
        Debug_Log(cLogSpor, cLogInfo,("[VAC ] wdrCnt0|%03x\n", wdrCnt0));
    }
    if (nullMsgcnt)
    {
        Debug_Log(cLogSpor, cLogInfo,("[VAC ] NullMsgCnt|%03x\n", nullMsgcnt));
    }
    Buffer_SendUpdateVac();
}

IDS_CODE static bool Buffer_PlpChkInflighFio(FioReq_t* pReq)
{
    uint32_t pool;
    if (pReq->next == NULL && pReq->prev == NULL)
    {
        for (pool = FIO_REQ_POOL_WAIT_BE0_IPC; pool < FIO_REQ_POOL_HALT; pool++)
        {
            if (gFioReqInfo->reqCnt[pool] && pReq == gFioReqInfo->head[pool])
            {
                ASSERT(gFioReqInfo->reqCnt[pool] == 1);
                ASSERT(pReq == gFioReqInfo->tail[pool]);
                Debug_Log(cLogSpor, cLogInfo, ("CSS|%x Last FIO in Pool|%x\n", pReq->sq.css, pool));
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

IDS_CODE static void Buffer_PlpChkGcRead(bool isBE)
{
    // deal with last buffIdx GC read (include in BE freeze pool and Buffer wait pool)
    FioReq_t* pReq;
    uint32_t  idx;
    uint16_t  bufIdx;
    for (idx = 0; idx < FIO_MAX_REQ_NUM; idx++)
    {
        pReq = &gFioReqBuf[idx];
        if (pReq->sq.css == BUFF2BE_GCREAD && Buffer_PlpChkInflighFio(pReq)) // in flght FIO
        {
            bufIdx = pReq->sq.gcBufIdx;
            ASSERT(bufIdx != GC_BUF_UNALLOC_IDX);
            if (bufIdx == gGcSporRelBufIdx) // release read fio of last aloc bufIdx
            {
                // handle GC readCnt
                uint16_t servRu = pReq->sRu;
                GC_DecReadCount(servRu, pReq->sq.paaCnt, GC_R_DEC_PLP);
                if (isBE)
                {
                    uint8_t idx;
                    idx = BE_CORE_ID(pReq->reqHdr.die);
                    ASSERT(gPlpMediaReqCnt[idx] > 0);
                    gPlpMediaReqCnt[idx]--;
                }
                FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
                // Debug_Log(cLogSpor, cLogInfo, ("ID|%x CSS|%x buf|%x isBE|%01x\n", pReq->reqHdr.rid, pReq->sq.css, pReq->sq.gcBufIdx, isBE));
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR Write entrance
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcSporWrite(void)
{
    PlacementMgr_t* plmtMgr;
    uint32_t        plmtID, gcDestRu;
    plmtID   = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr  = &PLMTMGR(plmtID);
    gcDestRu = plmtMgr->paaL.ru;
    if (gcDestRu != INVALID_RU)
    {
        gGcOpenRuStream = SRU_NODE_STRM(gcDestRu);
    }
    // abandon all GC WAIT_ISSUE_ACR_UPD jobs
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD])
    {
        Debug_Log(cLogSpor, cLogInfo, ("[GC  ] Abd ACR UPD|%04x.%04x.%d\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD], gGcActInfo.acrUpdCnt, gTaaCnt));
        GC_SporAbandonWaitAcrUpd();
    }

    Buffer_CleanWaitPoolMsg();
    Buffer_SendPlpMarker(PlpMrkBufCleanWaitPool);

    GC_ProcSporShutDown();
    Buffer_SendPlpMarker(PlpMrkProcGcSpor);

    PlmtCtrl_PlpGcBufIdx();
    Buffer_SendPlpMarker(PlpMrkProcGcBuf);

    Buffer_PlpChkGcRead(TRUE);
    Buffer_SendPlpMarker(PlpMrkChkGcRead1);

    Buffer_ModifyReq();
    Buffer_SendPlpMarker(PlpMrkModifyReq);
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo,("[SPOR] MRC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
    Buffer_PlpChkGcRead(FALSE);
    Buffer_SendPlpMarker(PlpMrkChkGcRead2);

    Buffer_NoXferdoneVac();
    Buffer_SendPlpMarker(PlpMrkNoXferDoneVac);
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo,("[SPOR] NC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
    // Send FIO to BE ASAP
    while (gFioReqInfo->reqWaitBmap)
    {
        // ASSERT(gPauseFlush == FALSE);
        Buffer_ProcMediaReq();
    }

    for (uint8_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        gPlpHostDataCnt = 0;
        // Host Data Raid Read
        Buffer_ProcSporHostRaid(stream, TRUE);

        if (stream != GC_STREAM_ID)
        {
            PlmtCtrl_PlpFlushBufIdx(stream);
            Buffer_SendPlpMarker(PlpMrkFlushBufIdx);
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo,("[SPOR] BF Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
            #endif

            PlmtCtrl_PlpFlush(stream);
            Buffer_SendPlpMarker(PlpMrkFlush);
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo,("[SPOR] PF Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
            #endif
        }

        Buffer_ProcP2L(stream);
        Buffer_SendPlpMarker(PlpMrkP2L);
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo,(" P2LF Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
        #endif

        while (gPlpBufferRaidReadCnt)
        {
            Buffer_ProcMediaReq();
            Buffer_ProcMediaDone(); // Wait all Raid Read Done
        }

        // Host Data Raid Flush
        Buffer_ProcSporHostRaid(stream, FALSE);

        // Dummy
        PlmtCtrl_PlpFlushDummy(stream);
    }

    // Check GC across SRU
    if (gGcCloseRuStream != BYTE_MASK)
    {
        Debug_Log(cLogSpor, cLogInfo,("[SPOR] GC CLOSE RU|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
        Buffer_ProcSporHostRaid(GC_STREAM_ID_CLOSE, TRUE);
        Buffer_ProcP2L(GC_STREAM_ID_CLOSE);
        Buffer_SendPlpMarker(PlpMrkP2L);
        while (gPlpBufferRaidReadCnt)
        {
            Buffer_ProcMediaReq();
            Buffer_ProcMediaDone(); // Wait all Raid Read Done
        }
        Buffer_ProcSporHostRaid(GC_STREAM_ID_CLOSE, FALSE);
        PlmtCtrl_PlpFlushDummy(GC_STREAM_ID_CLOSE);
    }

    ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LD_FLUSH] == 0);
    ASSERT(gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_P2LI_FLUSH] == 0);

    // Send FIO to BE ASAP
    while (gFioReqInfo->reqWaitBmap)
    {
        // ASSERT(gPauseFlush == FALSE);
        Buffer_ProcMediaReq();
    }

}
//-----------------------------------------------------------------------------
/**
    BUFFER Process RAID Info at SPOR
**/
//-----------------------------------------------------------------------------
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
static void Buffer_ProcRaidInfoSave(void)
{
    // ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP] <= 1);

    uint8_t idx, raidIdx, jobCnt, pool, cnt;
    RaidReq_t* pRaidReq;
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        //ASSERT(idx<87);
        SYSINFO->d.MiscData.d.raidInfo[idx].wlIdx      = gRaidReqBuf[idx].wlIdx;
        SYSINFO->d.MiscData.d.raidInfo[idx].sRuIdx     = gRaidReqBuf[idx].sRuIdx;
        SYSINFO->d.MiscData.d.raidInfo[idx].raidGroup  = gRaidReqBuf[idx].raidGroup;
        SYSINFO->d.MiscData.d.raidInfo[idx].reqDoneCnt = gRaidReqBuf[idx].reqDoneCnt;
        if(gRaidReqBuf[idx].next!=NULL)
        {
            SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx    = gRaidReqBuf[idx].next->raidGroup;
        }
        else
        {
            SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx = MASK(6); // nextIdx have 6 bit
        }
    }

    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        jobCnt = gRaidReqInfo->reqCnt[pool];
        pRaidReq = gRaidReqInfo->head[pool];
        cnt = 0;
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] pool[%02x] reqCnt|%x\n", pool, jobCnt));
        while(jobCnt--)
        {
            raidIdx = pRaidReq->raidGroup;
            Debug_Log(cLogSpor, cLogDebug,("[BUFF] raidIdx[%02x] Cnt|%x\n", raidIdx, cnt));
            SYSINFO->d.MiscData.d.raidInfo[raidIdx].pool    = pool;
            SYSINFO->d.MiscData.d.raidInfo[raidIdx].poolIdx = cnt++;
            pRaidReq = pRaidReq->next;
        }
        ASSERT(pRaidReq==NULL);
    }
    // MEM_COPY((void*)(&SYSINFO->d.MiscData.d.raidPu[0]), (void*)gParityPu, sizeof(uint16_t) * MAX_RU_CNT_PER_PU);
    // debug log
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x Pool|%02x poolIdx|%02x\n",
        idx, SYSINFO->d.MiscData.d.raidInfo[idx].wlIdx, SYSINFO->d.MiscData.d.raidInfo[idx].sRuIdx,
        SYSINFO->d.MiscData.d.raidInfo[idx].raidGroup, SYSINFO->d.MiscData.d.raidInfo[idx].reqDoneCnt,
        SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx, SYSINFO->d.MiscData.d.raidInfo[idx].pool,
        SYSINFO->d.MiscData.d.raidInfo[idx].poolIdx));
        Debug_Log(cLogSpor, cLogDebug,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
        idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx,
        gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
        gRaidReqBuf[idx].next == NULL ? RAID_GROUP_MASK : gRaidReqBuf[idx].next->raidGroup));
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR SPI Flush Job
**/
//-----------------------------------------------------------------------------

static bool Buffer_ProcSporSpi(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(FALSE);
    uint32_t addr = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * smSDNorSlot);
    uint32_t srcAddr       = (uint32_t)&gPlpStateInfo;
    uint32_t size;
    uint16_t retryCount    = 3;
    uint8_t  round;
    Error_t  errorSpi      = cEcNoError;
    Error_t  errorCmp      = cEcNoError;
    Error_t  errorTraceLog = cEcNoError;

    gPlpStateInfo.stateTag   = PLP_TAG_PLP; // data save success
    gPlpStateInfo.miniSru    = gPlpSPORInfo.blk;
    // ASSERT((sizeof(PlpStateInfo_t) % 3) == 0);
    // ASSERT((sizeof(PlpStateInfo_t) % 256) == 0);
    // size  = sizeof(PlpStateInfo_t) / 3;
    // round = sizeof(PlpStateInfo_t) / 256;
    // for (uint8_t idx = 0; idx < round; idx++)
    // {
    //     errorSpi = HalSflash_Program(deviceId, (void*)srcAddr, addr, size, pSfDevices);
    //     errorCmp = HalSflash_Compare(deviceId, (void*)srcAddr, addr, size, pSfDevices);
    //     if (errorCmp || errorSpi)
    //     {
    //         Debug_Log(cLogSpor, cLogInfo, ("[BUFF] %01x.%01x SPI round|%01x size|%03x des|%x src|%x\n",
    //         errorSpi, errorCmp, idx, size, addr, srcAddr));
    //     }
    //     addr    += size;
    //     srcAddr += size;
    // }

    size     = sizeof(PlpStateInfo_t); // For miscompare debug
    errorSpi = HalSflash_Program(deviceId, (void*)&gPlpStateInfo, addr, size, pSfDevices);
    Buffer_SendPlpMarker(PlpMrkSpiDone);
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] SPIP Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    errorCmp = HalSflash_Compare(deviceId, (void*)&gPlpStateInfo, addr, size, pSfDevices);
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] SPIC Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] P|%03X C|%03x\n", errorSpi, errorCmp));
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Waiting power loss......\n"));

    if (!errorCmp && !errorSpi)
    {
        Buffer_SendPlpMarker(PlpMrkPlpDone);
    }

    #if (TRACELOG_SPOR_ENABLE)
    #if 0
    MsgTraceLog_t reqMsg = {0};
    uint32_t      tryCnt = 0, retryCnt = 3;
    reqMsg.hdr.b.opCode  = cTraceLogSpor;
    do
    {
        errorTraceLog = BufferCore_SendReqMsg(cBufferEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
        Debug_Log(cLogSpor, cLogInfo, ("[TR] Send to Extra|retry %d\n", retryCnt));
        if (errorTraceLog == cEcNoError)
        {
            break;
        }
        retryCnt--;
    }while (retryCnt);
    #else
    while (!smSporMrkDone){__nop();}
    if (pFwCfg->bootMode != cInitBootFwUpdated)
    {
        Buffer_SendTraceLogFlush();
    }
    #endif
    #endif

    // #################################Debug code#################################
    PlpAreaInfo_t* areaInfo;
    areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
    for(uint8_t idx = 0; idx < (PLP_AREA_TOTAL_CNT); idx++)
    {
        if(areaInfo[idx].tag != DWORD_MASK)
        {
            #if (PLP_LOG_MUTE == FALSE)
            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Area[%02x] Tag|%x aucnt|%04x Paa|%x\n", idx, areaInfo[idx].tag,
            areaInfo[idx].auCnt,  areaInfo[idx].startPaa));
            #endif
        }
    }
    // ###########################################################################
    if(errorSpi==cEcNoError)return TRUE;
    else return FALSE;
}

//-----------------------------------------------------------------------------
/**
    BUFFER wait all BE job done
**/
//-----------------------------------------------------------------------------

static void Buffer_WaitAllBeJob(void)
{
    uint32_t waitCnt = 0;
    bool     debugLog = TRUE;
    do
    {
        Buffer_ProcMediaDone();
        if (debugLog && waitCnt++ > 20)
        {
            for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
            {
                if(gMediaReqCnt[idx]!=0)
                {
                    Debug_Log(cLogSpor, cLogDebug,("Id|%01x C|%02x\n", idx, gMediaReqCnt[idx]));
                }
            }
            debugLog = FALSE;
        }

    } while (!(Buffer_CheckFctDone()) || !(Buffer_IsBeIpccEmpty()));
    smBuffWaitDone = TRUE;
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] WBEC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
    #endif
}

//-----------------------------------------------------------------------------
/**
    BUFFER proc Xor update
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcXorUpdate(void)
{
    while(xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT])
    {
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }
}

//-----------------------------------------------------------------------------
/**
    BUFFER set plp type
**/
//-----------------------------------------------------------------------------

static void Buffer_SetPlpType(void)
{
    uint16_t plmtID;
    uint8_t  stream, streamCnt;
    streamCnt = 0;

    for (stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
        if(IS_CUR_PLMT_NEW(plmtID))
        {
            continue;
        }
        streamCnt++;
    }

    gPlpStateInfo.plpType = PlpFull;
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR FTL Raid Flush Job
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcSporHostRaid(uint8_t stream, bool read)
{
    uint32_t plmtID;
    if (stream == GC_STREAM_ID_CLOSE)
    {
        plmtID   = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    }
    else
    {
        plmtID   = PLMTID(CURR_PLMT_PU_ID, stream);
    }

    // if (IS_CUR_PLMT_NEW(plmtID))
    // {
    //     if(read)
    //     {
    //         Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] No Need Read RAID|%d\n", stream));
    //     }
    //     else
    //     {
    //         Debug_Log(cLogSpor, cLogDebug, ("[Plp RAID] No Need Flush RAID|%d\n", stream));
    //     }
    // }
    // else
    {
        // ToDo: Read parity first and then flush
        if(read)
        {
            PlmtCtrl_PlpStreamRaidRead(stream, BYTE_MASK);
            Buffer_SendPlpMarker(PlpMrkRaidReadHost);
        }
        else
        {
            if(GET_BIT(gPlpRaidReadBMP, stream))
            {
                PlmtCtrl_PlpStreamRaidFlush(stream, BYTE_MASK, NULL);
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    BUFFER Process SPOR FTL Raid Flush Job
**/
//-----------------------------------------------------------------------------

static void Buffer_ProcSporFtlRaid(bool read)
{
    #if (LUT_RAID_ENABLE) /* OneBinOK */
    // FTL RAID
    uint8_t raidGroup;
    for (uint8_t pool = MINIRU_STATE_SS_LOG; pool < MINIRU_STATE_MAX; pool++)
    {
        ASSERT((pool - MINIRU_STATE_POR) < 6);
        raidGroup = smFtlRaidGroup[pool - MINIRU_STATE_POR];
        if (raidGroup != BYTE_MASK)
        {
            if (gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].tag != PLP_TAG_FTLRAID)
            {
                gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].tag = PLP_TAG_FTLRAID;
                #if (PLP_LOG_MUTE == FALSE)
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] T|%02x RG|%02x\n", pool, raidGroup));
                #endif
            }
            if (read)
            {
                if (smSDFtlRaidReadBMP & BIT(pool))
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] AlreadyRead Type|%02x RAID Group|%x\n", pool, raidGroup));
                }
                else
                {
                    PlmtCtrl_PlpStreamRaidRead(BYTE_MASK, raidGroup);
                    Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Read  Type|%02x RAID Group|%x\n", pool, raidGroup));
                }

            }
            else
            {
                PlmtCtrl_PlpStreamRaidFlush(BYTE_MASK, raidGroup, pool - MINIRU_STATE_POR);
                Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Flush Type|%02x RAID Group|%x\n", pool, raidGroup));
            }
        }
    }
    SYSINFO->d.FtlData.d.lLogRaidInfo.miniSru = gPlpSPORInfo.blk;
    if (read) Buffer_SendPlpMarker(PlpMrkRaidReadLut);
    #endif
}
IDS_CODE bool Buffer_ChkSkipPlp(void)
{
    if (smNormalSDCplt && gForceStopGc && (!smFtlNsid) && (!smTrimTag) && PlmtCtrl_ShutDownSkip(HOST_STREAM_ID_START) && PlmtCtrl_ShutDownSkip(GC_STREAM_ID) && \
    !(CountNumberOfOnesInArray(&gGcNPDDummy[0], MAX_STREAM_NUM)))
    {
        return TRUE;
    }
    gPlpPorTag = SYSINFO->d.FtlData.d.PorQbtTag; // reset at fakePlp
    if (smNormalSDCplt == TRUE)
    {
        if (CountNumberOfOnesInArray(&gGcNPDDummy[0], MAX_STREAM_NUM))
        {
            SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
        }
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] No Skip SD|%01x GC|%01x Ns|%01x Tr|%01x H|%01x G|%01x HD|%01x.%01x.%01x GD|%01x\n", smNormalSDCplt, gForceStopGc, smFtlNsid,
            smTrimTag, PlmtCtrl_ShutDownSkip(HOST_STREAM_ID_START), PlmtCtrl_ShutDownSkip(GC_STREAM_ID), gGcNPDDummy[HOST_STREAM_ID_4K], gGcNPDDummy[HOST_STREAM_ID_4K8],
            gGcNPDDummy[HOST_STREAM_ID_4K64], gGcNPDDummy[GC_STREAM_ID]));
    }

    return FALSE;
}

#endif
IDS_CODE void Buffer_SendPlpMarker(uint8_t markerID)
{
    if (gPlpEvent)
    {
        bool  success = FALSE;
        void* pEntry = NULL;
        do
        {
            if ((pEntry = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferHp_SqPlpMrk], sizeof(PlpMarkerInfo_t))) != NULL)
            {
                ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
                ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
                HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferHp_SqPlpMrk], sizeof(PlpMarkerInfo_t));
                Debug_Log(cLogSpor, cLogDebug, ("[MRK ] Send marker|%d time|%d\n", ((PlpMarkerInfo_t*)pEntry)->id, ((PlpMarkerInfo_t*)pEntry)->timeDelta));
                success = TRUE;
            }
        } while (!success);
    }
}
IDS_CODE void Buffer_SendTraceLogFlush(void)
{
    MsgTraceLog_t reqMsg   = {0};
    uint32_t      retryCnt = 3;
    Error_t       error    = cEcNoError;
    reqMsg.hdr.b.opCode    = cTraceLogSpor;

    do
    {
        error = BufferCore_SendReqMsg(cBufferEx_SqTraceLogCmd, &reqMsg, sizeof(MsgTraceLog_t));
        Debug_Log(cLogSpor, cLogInfo, ("[TR] Send to Extra|retry %d\n", retryCnt));
        if (error == cEcNoError)
        {
            break;
        }
        retryCnt--;
    }while (retryCnt);
}
#endif
#if (_PLP_ != PLP_NONE)
/*__________________________________________________________________________________
  _____  _      _____     _____                 _          _
 |  __ \| |    |  __ \   / ____|               (_)        | |
 | |__) | |    | |__) | | (___   ___ _ ____   ___  ___ ___| |     ___   ___  _ __
 |  ___/| |    |  ___/   \___ \ / _ \ '__\ \ / / |/ __/ _ \ |    / _ \ / _ \| '_ \
 | |    | |____| |       ____) |  __/ |   \ V /| | (_|  __/ |___| (_) | (_) | |_) |
 |_|    |______|_|      |_____/ \___|_|    \_/ |_|\___\___|______\___/ \___/| .__/
                                                                            | |
                                                                            |_|
____________________________________________________________________________________*/
// For PLP Only, please do NOT jump to this service loop arbitrary!!!
IDS_CODE void Buffer_ServiceLoopPLP(void)
{
    #if (PLP_SERVICE_TEST)
    static bool dumpLog = TRUE;
    uint32_t    timer, timeoutLutInit = 5, timeout = 200; // 200 msec (need to choose suitable value of Fake Plp timeout)
    uint8_t     cpuId;
    bool        dump = TRUE;
    bool        pgbOk = TRUE, pgsOk = (smPlpIC == MPS_MP5515) ? FALSE : TRUE; //pgb:bus pgs:storage

    // Make sure LUT Init done
    while (!CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutDone))
    {
        if (dump && HalTimer_GetElapsedTimeMsec(smPlpTickPloss) > timeoutLutInit)
        {
            Debug_Log(cLogSpor, cLogError, ("[PLP ] LUT Init Timeout\n"));
            dump = FALSE;
            while (TRUE)
            {
                if ((HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS) == pgbOk) && (HalApb_GetGpioInputValue(PLP_TESTPIN_STRPG) == pgsOk))
                {
                    PLP_SET_STATUS(HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId(), PLP_CHARGE);
                    gPlpIrq = FALSE;
                    return;
                }
            }
        }
    }

    if(Buffer_ChkSkipPlp() == TRUE)
    {
        FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(false);
        if (pFwCfg->bootMode != cInitBootFwUpdated)
        {
            #if (TRACELOG_POR_ENABLE)
            Buffer_SendTraceLogFlush();
            #endif
        }
        Debug_Log(cLogPlp, cLogInfo, ("[BUFF ] Normal Shutdown \n"));
        while (TRUE)
        {
            if ((HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS) == pgbOk) && (HalApb_GetGpioInputValue(PLP_TESTPIN_STRPG) == pgsOk))
            {
                if (pFwCfg->bootMode != cInitBootFwUpdated)
                {
                    HalSflash_EraseSector(cSfDeviceIndex0, SFH_TRACE_BYTE, SFH_TRACE_COUNT, 3, SerailFlash_GetDeviceTable());
                    HalSflash_EraseSector(cSfDeviceIndex0, SFH_WORKLOADLOG_BYTE, SFH_WORKLOADLOG_COUNT, 3, SerailFlash_GetDeviceTable());
                }
                PLP_SET_STATUS(HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId(), PLP_CHARGE);
                gPlpIrq = FALSE;
                return;
            }
        }
    }
    else
    {
        gPlpEvent = TRUE;

        for (cpuId = 0; cpuId < 10; cpuId++)
        {
            if (cpuId != HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())
            {
                PLP_SET_STATUS(cpuId, PLP_DISCHARGE);
            }
        }
        if (dumpLog == TRUE)
        {
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
            smPlpCoreStat[_CPU_FUNC_] = TRUE;
            Buffer_SendPlpMarker(PlpMrkStartBuff);
            // dumpLog = FALSE;
        }
        // DISABLE FWIA
        #if (BE_WRITE_DONE_EN == FALSE) // AutoCQ
        HalNvme_FwiaEnable(DISABLE);
        gWrPtr = (gFwiaBufferFwllCqMgr->cq.enPtrPost) ? gFwiaBufferFwllCqMgr->cq.ptrPost0.wrPtr : *(gFwiaBufferFwllCqMgr->cq.noPtrPost.pHwWrPtr);
        gRdPtr = gFwiaBufferFwllCqMgr->cq.fwRdPtr;
        Buffer_ProcXferDone();
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Disable FWIA\n"));
        ASSERT(FWIA_CHK_XFER_DONE(gFwiaBufferFwllCqMgr) == WORD_MASK);
        #endif

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        RaidReq_t* pHeadReq;
        #endif
        bool       plpBeFlag = FALSE, plpSpiFlag = FALSE, plpRaidReadFlag = FALSE, plpRaidFlag = FALSE, plpBlockRaidFlag = FALSE, warningLog=TRUE;

        // SPOR init
        MEM_CLR((void*)gPlpP2LDCnt, sizeof(uint8_t) * (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM));
        MEM_CLR((void*)gPlpP2LICnt, sizeof(uint8_t) * (MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM));
        MEM_SET((void*)smFtlRaidGroup, 0xFF, 6);
        // xorTrkInfo.forceUpdCQ = TRUE;
        gPlpRaidReadBMP = gPlpBufferMediaReqCnt = gPlpBufferRaidReadCnt = 0;
        gPlpHostDataCnt = gPlpHostDataTotalCnt = 0;
        gGcSporRelBufIdx = GC_BUF_UNALLOC_IDX;
        gForceStopGc     = TRUE;
        gGcStateInfo.forceStopGc = TRUE;
        gGcOpenRuStream  = BYTE_MASK;
        gGcCloseRuStream = BYTE_MASK;
        // Set GC last Bufidx for BE
        GC_PlpSetGcLastBufIdx();
        Buffer_SendPlpMarker(PlpMrkSetGcLastBufIdx);
        while((gServeRelQPu != 0) && gBufferCount[cBuffReleaseSRU]) PlmtCtrl_ProcReleaseSru();
        // Check PLP type
        Buffer_SetPlpType();
        Buffer_SendPlpMarker(PlpMrkSetPlpType);
        // if ((PlmtCtrl_ShutDownSkip(HOST_STREAM_ID_START) == FALSE) || (PlmtCtrl_ShutDownSkip(GC_STREAM_ID) == FALSE) || (smShutDownTag))
        if ((PlmtCtrl_ShutDownSkip(HOST_STREAM_ID_START) == FALSE) || (PlmtCtrl_ShutDownSkip(GC_STREAM_ID) == FALSE) || (smShutDownTag) || \
             gFakePlpEvent)
        {
            SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
        }
        // start PLP
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] SWBED Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
        #endif
        Buffer_WaitAllBeJob();
        Buffer_SendPlpMarker(PlpMrkBufferWaitBeDone);
        Buffer_RecordMediaReqCnt();
        // Set after wait all BE done
        gMaxDieFlushThres = RAID_REQ_NUM_TLC;
        gPauseFlush[HOST_FLUSH_STREAM_ID]   = gPauseFlush[GC_FLUSH_STREAM_ID]   = FALSE;
        gChkDie[HOST_FLUSH_STREAM_ID]       = gChkDie[GC_FLUSH_STREAM_ID]       = WORD_MASK;
        SPOR_STAGE_SET(PlpSPORStart);
        // Stage: Write
        SPOR_STAGE_WAIT(PlpWriteRelated);
        Buffer_ProcSmUpdate(PlpSPORInfo, FALSE); // sm->g
        // get Raid Req
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        PlmtCtrl_PlpPopPushRaidReq();
        Buffer_SendPlpMarker(PlpMrkGetRaid);
        #endif
        // Host data write flow
        #if (TCG_ENABLE)
        Buffer_ProcXorUpdate(); // for TCG XOR copy
        #endif
        Buffer_ProcSporWrite();
        Buffer_SendPlpMarker(PlpMrkSporWrite);
        Buffer_ProcSmUpdate(PlpSPORInfo, TRUE); // g->sm

        SPOR_STAGE_SET(PlpFtlRelated);
        Buffer_ProcXorUpdate();

        // Stage: RAID
        SPOR_STAGE_WAIT_SEND(PlpHostRaidRelated);
        Buffer_ProcSmUpdate(PlpSPORInfo, FALSE); // sm->g
        SYSINFO->d.FtlData.d.gBadBlockCnt = gBadBlockCnt;
        Debug_Log(cLogSpor, cLogDebug, ("[BUFF] reqWaitBmap|%x gPlpBufferMediaReqCnt|%x\n", gFioReqInfo->reqWaitBmap, gPlpBufferMediaReqCnt));
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Start loop...\n"));
        #endif
        // Check CPU in PLP ServiceLoop (admin might in falling edge handler, pass)
        bool plpFail = FALSE;
        for (uint8_t cpuId = 0; cpuId <= CPU_FUNC_MEDIA_PARA1; cpuId++)
        {
            if (smPlpCoreStat[cpuId] != TRUE)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] CPU|%02X Not in PLP ServiceLoop TAG|%02x\n", cpuId, PLP_GET_STATUS(cpuId)));
                plpFail = TRUE;
            }
        }
        Buffer_SendPlpMarker(PlpMrkBufWhileLoop);
        while (TRUE)
        {
            //TODO : plp service flow
            if (!plpBeFlag)
            {
                //be core relative
                #if(RAM_DRIVE == FALSE)
                Buffer_ProcMediaReq();
                Buffer_ProcMediaDone();
                #endif

                // ToDo: Need to check every flag check is essential
                if (gFioReqInfo->reqWaitBmap==0 && gPlpBufferMediaReqCnt==0)
                {
                    // Smart Add
                    #if (CO_SUPPORT_SMART_ADD)
                    MEM_COPY(SYSINFO->d.LogInfo.d.LogSmartAdd.wearLevelingCount_raw, &gGcWllSmartInfo, sizeof(GcWearLevelingSmartInfo_t));
                    SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw  = (gBufferNandBytesWritten & SMART_ADD_MASK);
                    SYSINFO->d.LogInfo.d.LogSmartAdd.gcCnt                 = gGcSmartCnt;
                    SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryGCFailCnt = graidRecoveryGCFailCnt;
                    #endif

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    if (!plpRaidReadFlag)
                    {
                        Buffer_SendPlpMarker(PlpMrkRaidReadStart);
                        Buffer_ProcSporFtlRaid(TRUE);
                        Buffer_SendPlpMarker(PlpMrkRaidReadSend);
                        #if (PLP_LOG_MUTE == FALSE)
                        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] HD RAID RC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                        #endif
                        plpRaidReadFlag = TRUE;
                    }
                    else if (!plpRaidFlag)
                    {
                        Buffer_SendPlpMarker(PlpMrkRaidWriteStart);
                        Buffer_ProcSporFtlRaid(FALSE);
                        Buffer_SendPlpMarker(PlpMrkRaidWriteSend);
                        #if (PLP_LOG_MUTE == FALSE)
                        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] HD RAID WC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                        #endif
                        plpRaidFlag = TRUE;

                        // flush dummy to close wl
                        PlmtCtrl_PlpFlushDummy(BYTE_MASK);
                        Buffer_SendPlpMarker(PlpMrkFlushDummy);
                    }
                    else
                    {
                        if (!plpBlockRaidFlag)
                        {
                            // save Raid Info
                            Buffer_ProcRaidInfoSave();
                            ASSERT(gPlpSPORInfo.die == 0);
                            if (gPlpSPORInfo.die == 0 && gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP])
                            {
                                ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP] == 1);
                                Raid_PushReq(RAID_REQ_POOL_FREE, Raid_PopReqHead(RAID_REQ_POOL_PLP));
                            }
                            ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP] == 0);
                            Buffer_ProcSmUpdate(PlpSPORInfo,  TRUE); // g->sm
                            Buffer_ProcSmUpdate(PlpStateInfo, TRUE); // g->sm
                            SPOR_STAGE_SET(PlpLutBe);
                            SPOR_STAGE_WAIT(PlpBlockRaid);
                            Buffer_ProcSmUpdate(PlpSPORInfo,  FALSE); // sm -> g
                            Buffer_ProcSmUpdate(PlpStateInfo, FALSE); // sm -> g
                            plpBlockRaidFlag = TRUE;
                        }
                        else if (gPlpSPORInfo.raidReq[0] != DWORD_MASK)
                        {
                            // ToDo: Need to sync RAID group when sysinfo flush done
                            #if (PLP_LOG_MUTE == FALSE)
                            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] RAID PLP|%02x\n",((RaidReq_t*)gPlpSPORInfo.raidReq)->raidGroup));
                            #endif
                            ASSERT(gRaidReqInfo->reqCnt[RAID_REQ_POOL_PLP] == 0);
                            pHeadReq = ((RaidReq_t*)&gPlpSPORInfo.raidReq[0]);
                            if(pHeadReq->reqDoneCnt != 0)
                            {
                                Buffer_ProcSmUpdate(PlpStateInfo, FALSE);
                                PlmtCtrl_PlpRaidFlush(pHeadReq, TRUE, BYTE_MASK);
                                Buffer_ProcSmUpdate(PlpStateInfo, TRUE);
                                Buffer_SendPlpMarker(PlpMrkPlpRaidWrite);
                            }
                            gPlpSPORInfo.raidReq[0] = DWORD_MASK;
                            #if (PLP_LOG_MUTE == FALSE)
                            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] PLP RAID Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                            #endif
                        }
                        else if (Buffer_CheckMediaDone()) // wait all host parity write done
                        {
                            #if (PLP_LOG_MUTE == FALSE)
                            Debug_Log(cLogSpor, cLogInfo, ("[BUFF] BC Dur|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                            #endif
                            Buffer_SendPlpMarker(PlpMrkBufBeCmplt);
                            SPOR_STAGE_SET(PlpSpi);
                            plpBeFlag = TRUE;
                        }
                    }
                    #else
                    Buffer_ProcSmUpdate(PlpSPORInfo,  TRUE); // g->sm
                    Buffer_ProcSmUpdate(PlpStateInfo, TRUE); // g->sm
                    SPOR_STAGE_SET(PlpLutBe);
                    SPOR_STAGE_WAIT(PlpBlockRaid);
                    Buffer_ProcSmUpdate(PlpSPORInfo,  FALSE); // sm -> g
                    Buffer_ProcSmUpdate(PlpStateInfo, FALSE); // sm -> g
                    #if (PLP_LOG_MUTE == FALSE)
                    Debug_Log(cLogSpor, cLogInfo, ("[BUFF] BEC Done|%d\n", (uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss)));
                    #endif
                    Buffer_SendPlpMarker(PlpMrkBufBeCmplt);
                    SPOR_STAGE_SET(PlpSpi);
                    plpBeFlag = TRUE;
                    #endif
                }
            }
            if (!plpSpiFlag)
            {
                if (plpBeFlag && smPlpSporStage == PlpSpi)
                {
                    Buffer_ProcSmUpdate(PlpStateInfo, FALSE); // sm -> g
                    Buffer_SendPlpMarker(PlpMrkSpi);
                    plpSpiFlag = Buffer_ProcSporSpi();
                    if(plpSpiFlag)
                    {
                        smSporDoneFlag = TRUE;
                    }
                }
            }
            #if (XOR_CQ_ENABLE_CPU == TRUE)
            if (XOR_CQ_ACT)
            {
                HalXor_UpdateJobStatus(pXorQueueMgr);
            }
            #endif
            if (smTempRawData.thmlShutdown != true)
            {
                // Fake Plp
                timer = HalTimer_GetElapsedTimeMsec(smPlpTickPloss);
                if (smSporDoneFlag && (HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS) == pgbOk) && (HalApb_GetGpioInputValue(PLP_TESTPIN_STRPG) == pgsOk))
                {
                    PLP_SET_STATUS(6, PLP_CHARGE); // set LUT charge
                    dumpLog = TRUE;
                    Buffer_ProcFakePlp();
                    Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
                    break;
                }

                // For Debug
                if (timer >= timeout)
                {
                    if(warningLog==TRUE)
                    {
                        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Warninig Timeout! Bmap|%x PlpReqCnt|%x\n", gFioReqInfo->reqWaitBmap, gPlpBufferMediaReqCnt));
                        Debug_Log(cLogSpor, cLogInfo, ("PLOSS|%x.%x PSTRG|%x.%x\n", HalApb_GetGpioInputValue(PLP_TESTPIN_PLOSS), pgbOk, HalApb_GetGpioInputValue(PLP_TESTPIN_STRPG), pgsOk));
                        Debug_Log(cLogSpor, cLogInfo, ("BE|%04x.%04x.%04x\n", gMediaReqCnt[0], gMediaReqCnt[1], gMediaReqCnt[2]));
                        Debug_Log(cLogSpor, cLogInfo, ("PauseFlush H|%02x GC|%02x ChkDie H|%x GC|%x\n", gPauseFlush[HOST_FLUSH_STREAM_ID], gPauseFlush[GC_FLUSH_STREAM_ID], gChkDie[HOST_FLUSH_STREAM_ID], gChkDie[GC_FLUSH_STREAM_ID]));
                        warningLog = FALSE;
                    }
                }
            }
        }
    }
    #else
    static bool dumpLog = TRUE;

    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        dumpLog = FALSE;

        // set other core STATUS
        uint8_t cpuId;
        for (cpuId = 0; cpuId < 10; cpuId++)
        {
            if (cpuId != HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId())
            {
                PLP_SET_STATUS(cpuId, PLP_DISCHARGE);
            }
        }
    }

    while (TRUE)
    {
        //TODO : plp service flow
        break;
    }
    #endif
}
#endif
//-----------------------------------------------------------------------------
/**
    Process Command Msg
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Buffer_PorRelease(bool plpSDTag)
{
    CSTR     canPool[2] = {"CANL", "CANM"};
    CSTR     errPool[2] = {"ERR0", "ERR1"};
    uint32_t vac;
    uint16_t pu = SRU_PU_ID, currRu, nextRu, plmtID, destPool;
    uint8_t  pool, stream, desPool, errorStat;
    bool     releaseFlag = TRUE;

    Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Check Vac start\n"));

    pool = RU_STATE_OPEN;
    while (pool <= RU_STATE_WFF)
    {
        currRu = PU_POOL_HEAD(pu, pool);

        if (PU_POOL_CNT(pu, pool))
        {
            Debug_Log(cLogFtl, cLogInfo, ("[%s] P[%x]Pu|0x%x H.T.C|%x.%x.%x\n", __FUNCTION__, pool, pu, currRu, PU_POOL_TAIL(pu, pool), PU_POOL_CNT(pu, pool)));
        }

        while (currRu != WORD_MASK)
        {
            nextRu  = SRU_NODE_NEXT(currRu);
            vac     = SRU_VAC(currRu);

            if (vac == 0) // release
            {
                //Check this ru can be release
                releaseFlag = TRUE;
                desPool     = RU_STATE_FREE;
                if (GC_INF_BUF_FAST_PEEK() != GC_MAX_INF_RU_CNT)
                {
                    for (uint8_t idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
                    {
                        GcInfInfo_t* pInfBuf = NULL;

                        pInfBuf = GC_GET_INF_PTR_FROM_IDX(idx);
                        if ((pInfBuf->srcRu == currRu) && ((pInfBuf->readCnt != 0) || !pInfBuf->srcDone))
                        {
                            D_PRINTF("[REL] Pool|%x\n", pool);

                            if (pool != RU_STATE_WFR)
                            {
                                desPool = RU_STATE_WFR;
                                releaseFlag = TRUE;
                            }
                            else
                            {
                                D_PRINTF("[REL] Can't release\n");
                                releaseFlag = FALSE;
                            }
                        }
                    }
                }
                if (releaseFlag && !(plpSDTag && (SRU_NODE_TAG(currRu) == FALSE)))
                {
                    if (PlmtCtrl_PushRu(currRu, desPool, RU_SORT_TAIL) == FALSE)
                    {
                        Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4x REL A|%4d F|%4d P|%d\n", currRu,
                                PU_AVAILABLE_RU_CNT(), PU_POOL_CNT(pu, RU_STATE_FREE), pool));
                    }
                }
                #if PLP_REL_DEBUG
                else if (releaseFlag)
                {
                    Debug_Log(cLogFtl, cLogInfo, ("[PLMT] WAIT DATA REL SRU|0x%4x A|%4d F|%4d P|%d\n", currRu,
                                                        PU_AVAILABLE_RU_CNT(), PU_POOL_CNT(pu, RU_STATE_FREE), pool));
                }
                #endif
            }
            else if (pool == RU_STATE_WFF)
            {
                errorStat = SRU_NODE_ERR_ST(currRu);
                if (errorStat != GC_ERROR_NON)
                {
                        destPool = RU_STATE_ERROR_HIGH + errorStat - 1;
                        Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4x %4s\n",  currRu,
                    (destPool == RU_STATE_ERROR_HIGH)? errPool[0] : errPool[1]));
                }
                else
                {
                    destPool  = ((vac <= GC_THRESHOLD_LOW())? RU_STATE_GC_CANDIDATE_LOW : RU_STATE_GC_CANDIDATE_MID);
                    Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4x %4s vac|0x%X\n", currRu,
                    (destPool == RU_STATE_GC_CANDIDATE_LOW)? canPool[0] : canPool[1], vac));

                    destPool += SRU_NODE_STRM(currRu);
                }

                PlmtCtrl_PushRu(currRu, destPool, RU_SORT_HEAD);
            }
            currRu = nextRu;
        }
        pool++;
        if (pool == RU_STATE_GC) pool = RU_STATE_WFR;
    }

    Debug_Log(cLogFtl, cLogInfo, ("[BUFF] Check Vac finish\n"));
}

DRAM_CODE void Buffer_OrderFlushRebuild(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    uint16_t puIdx, orderOfst, raidDie;
    uint32_t bool32;

    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogOrderFlush_t traceLogOrderFlush = {0};
	#endif

    for (puIdx = 0; puIdx < MAX_DIE_NUM; puIdx++)
    {
        orderOfst = (puIdx + stream * MAX_DIE_NUM);

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */

        raidDie = gBadDieInfo[stream].raidDie;
        bool32  = (puIdx != raidDie);
        #else
        bool32  = TRUE;
        #endif

        if (CHK_PU_VALID(puIdx, stream) == FALSE)
        {
            continue;
        }

        if ((puIdx < plmtMgr->puIdx) && bool32)
        {
            gFlushOrder[orderOfst] = plmtMgr->paaL.page + gNfInfo.numProgUnit;
            if (gFlushOrder[orderOfst] == gNfInfo.numPage) gFlushOrder[orderOfst] = 0;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] gFlushOrder Warning!: puIdx|%2d page|%3d gFlushOrder|%3d\n",
                puIdx, plmtMgr->paaL.page, gFlushOrder[orderOfst] ));
        }
        else
        {
            gFlushOrder[orderOfst] = plmtMgr->paaL.page;
            if (puIdx == 0)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUF RB] gFlushOrder: puIdx|%2d page|%3d gFlushOrder|%3d\n",
                    puIdx, plmtMgr->paaL.page, gFlushOrder[orderOfst] ));

                //Tracelog
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogOrderFlush.puIdx        = puIdx;
                traceLogOrderFlush.page         = plmtMgr->paaL.page;
                traceLogOrderFlush.flushOrder   = gFlushOrder[orderOfst];
                TRACELOG_RECORD_INFO(cTrOderFlush, &traceLogOrderFlush, sizeof(TraceLogOrderFlush_t));
                #endif
            }
        }
    }
}

DRAM_CODE void Buffer_TableCycleRebuild(void)
{
    PlacementMgr_t* plmtMgr;
    uint16_t plmtID, ru;
    uint8_t stream;

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);

        if(IS_CUR_PLMT_NEW(plmtID))
        {
            continue;
        }
        plmtMgr = &PLMTMGR(plmtID);

        if ((plmtMgr->puIdx >= gNfInfo.numDie) || (plmtMgr->paaL.ru >= gNfInfo.numBlockLogical) ||
            (plmtMgr->paaL.page >= gNfInfo.numPage))
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L ] cycleRebuild: pu|%8x ru|%8x pg|%8x plmtID|%3d stId|%2d plmtMgr|%8x\n",
                plmtMgr->puIdx, plmtMgr->paaL.ru, plmtMgr->paaL.page, plmtID, stream, plmtMgr));

            #if (DEBUGDUMP_ENABLE == TRUE)
            DebugDump_Trigger(MAIN_STOP_POR_REBUILD_ERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }

        ru      = plmtMgr->paaL.ru; // SRU
        Buffer_OrderFlushRebuild(plmtMgr, stream);

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if (gShutDownType != cShutDownTypeSpor)
        {
            PlmtCtrl_GetRaidGroup(plmtMgr, stream);
        }
        #endif

        if (stream == GC_STREAM_ID)
        {
            BUFIDX_OF_PLID(plmtID)  = GC_BUF_UNALLOC_IDX;
        }

        #if (P2L_DEBUG_SHUTDOWN == TRUE)
        P2L_RebuildInfoDebug(stream, plmtID, CURR_PLMT_PU_ID, ru, TRUE);
        #endif
    }
    // uint32_t param[5] = {6, 6, 0, 0, 0};
    // P2L_DumpInfo(&param[0]);
}

DRAM_CODE static void Buffer_Rebuild(void)
{
    // reclainUnitManager.C
    uint16_t plmtID, puId;
    uint8_t  stream;
    uint32_t puAddrOfst;

    if(SYSINFO->d.FtlData.d.SporPbtTag == SI_TAG_NOCLSMART || SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART) // FOR SRS Vendor Cmd: Root Pointer Clear (No Clear Smart)
    {
        ruMgrSruNode_t* pRuSysPtr;
        pRuSysPtr = (ruMgrSruNode_t*)&SYSINFO->d.RuNodeList.all[NODE_OFFSET];

        MEM_COPY(gBadBlock, &SYSINFO->d.TlcBadBlk , sizeof(BadBlockMgr_t)     * BAD_BLOCK_CNT); // 8KB
        gBadBlockCnt = SYSINFO->d.FtlData.d.gBadBlockCnt;

        for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
        {
            switch (gBadBlock[idx].errorType)
            {
                case cEraseError:
                    gEraseFailCnt++;
                    break;
                case cProgramError:
                    gWriteFailCnt++;
                    break;
                default:
                    break;
            }
        }

        for(uint32_t i = 0; i <  MAX_RU_CNT_PER_PU; i++)
        {
            gSRuNodeBuff[i].eraseCnt = pRuSysPtr[i].eraseCnt;

            if (i >= SI_SLC_RU_PER_PU)
            {
                gTotalEc += gSRuNodeBuff[i].eraseCnt;
            }
        }
        return;
    }

    MEM_COPY(gPuMgr         , &SYSINFO->d.PuMgr                         , sizeof(parallelUintMgr_t) * MAX_TOTAL_PU_NUM);

    MEM_COPY(gRuNode        , &SYSINFO->d.RuNodeList                    , sizeof(ruMgrPuRuNode_t)   * MAX_DIE_NUM      * MAX_RU_CNT_PER_PU);
    MEM_COPY(gSRuNodeBuff   , &SYSINFO->d.RuNodeList.all[NODE_OFFSET]   , sizeof(ruMgrSruNode_t)                       * MAX_RU_CNT_PER_PU);
    MEM_COPY(&smNandCapSize , &SYSINFO->d.FtlData.d.nandCapSize         , (sizeof(uint64_t)));
    MEM_COPY(gSRUVac        , &SYSINFO->d.RuMgrVac                      , sizeof(uint32_t)                             * MAX_RU_CNT_PER_PU);

    // PlacementCtrl.C
    MEM_COPY(gPlmtMgr       , &SYSINFO->d.PlmtMgr                       , sizeof(PlacementMgr_t)    * MAX_PLACEMENT_ID_CNT);
    MEM_COPY(gCurrHeaderBmp , &SYSINFO->d.FtlData.d.currHeaderBmp[0]    , sizeof(uint32_t)          * MAX_PU_GROUP     * MAX_STREAM_NUM);
    MEM_COPY(gCurrEraseBmp  , &SYSINFO->d.FtlData.d.currEraseBmp[0]     , sizeof(uint32_t)          * MAX_PU_GROUP     * (MAX_ERASE_DONE_CNT + 1));
    #if (VPINFO_ENABLE == TRUE)
    MEM_COPY(gSRUFullPlaneCnt , &SYSINFO->d.FtlData.d.vpInfo[0]         , (sizeof(uint16_t)         * MAX_RU_CNT_PER_PU ));
    MEM_COPY(gCurrEraseVpI  , &SYSINFO->d.FtlData.d.eraseVpI[0]         , sizeof(ValidPlaneInfo_t)  * PU_NUM_PER_SPU   * (MAX_ERASE_DONE_CNT + 1));
    #endif
    MEM_COPY(gBadDieInfo    , &SYSINFO->d.FtlData.d.badDieInfo[0]       , sizeof(BadDieInfo)                           * MAX_STREAM_NUM);
    gErrorSruThres = smErrorSruThres = SYSINFO->d.FtlData.d.errorSruThres;

    #if (CO_SUPPORT_SMART_ADD)
    MEM_COPY(&gGcWllSmartInfo, SYSINFO->d.LogInfo.d.LogSmartAdd.wearLevelingCount_raw, sizeof(GcWearLevelingSmartInfo_t));
    gBufferNandBytesWritten = SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw;
    gGcSmartCnt = SYSINFO->d.LogInfo.d.LogSmartAdd.gcCnt;
    graidRecoveryGCFailCnt = SYSINFO->d.LogInfo.d.LogSmartAdd.raidRecoveryGCFailCnt;
    #endif

    MEM_COPY(&gEraseMgr, &SYSINFO->d.FtlData.d.nmEraseMgr[0], sizeof(NMEraseMgr_t));

    if (gShutDownType == cShutDownTypeSpor)
    {
        uint16_t maxGroup = (gNfInfo.numDie >> 5);
        gEraseMgr.issueGroup = 0;
        gEraseMgr.maxCnt     = 0;
        for (uint8_t group = 0; group < maxGroup; group++)
        {
            gEraseMgr.issuebmp[group] = ~(gEraseMgr.donebmp[group]);
        }
    }

#if (VPINFO_ENABLE == TRUE)
    for(uint32_t plmtID = 0; plmtID < MAX_PLACEMENT_ID_CNT; plmtID++)
    {
        gPlmtMgr[plmtID].validPlInfo = (ValidPlaneInfo_t*)(gVpInfoAddr + (plmtID * PU_NUM_PER_SPU));
    }
    MEM_COPY(gVpInfoAddr  , &SYSINFO->d.VpInfoNM                      , sizeof(ValidPlaneInfo_t) * PU_NUM_PER_SPU * MAX_NM_PLACEMENT_ID_CNT);
#endif

    MEM_COPY(gBadBlock,     &SYSINFO->d.TlcBadBlk,  sizeof(BadBlockMgr_t) * BAD_BLOCK_CNT); // 8KB
    gBadBlockCnt                    = SYSINFO->d.FtlData.d.gBadBlockCnt;
    smSrsVucInfo.badBlockQuanity    = SYSINFO->d.FtlData.d.gBadBlockCnt;
    gCurMaxEc                       = SYSINFO->d.FtlData.d.curMaxEc;

    for (uint32_t sru = SI_SLC_RU_PER_PU; sru < MAX_RU_CNT_PER_PU; sru++)
    {
        gTotalEc += SRU_NODE_EC(sru);
    }

    for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
    {
        switch (gBadBlock[idx].errorType)
        {
            case cEraseError:
                gEraseFailCnt++;
                break;
            case cProgramError:
                gWriteFailCnt++;
                break;
            default:
                break;
        }
    }

    Buffer_TableCycleRebuild(); // check each PlmtId(tableQS, bufferOrder, GcBufIdx)

    // P2L.C
    // if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT)
    #if CHK_FW_TYPE(FW_NORMAL)
    if ((SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_QBT) && (smDebugDumpInfo.adminMode == false))
    {
        TimerTick_t lastTick = HalTimer_ReadGlobalTimerTick();
        uint32_t timer = HalTimer_GetElapsedTimeMsec(lastTick);
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("\n[BUFF] P2L Rebuild: startTime|%d porCnt|%2d \n", timer, SYSINFO->d.FtlData.d.porCnt));

        P2L_RebuildStart();

        timer = HalTimer_GetElapsedTimeMsec(lastTick);
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] P2L Rebuild: Complete!|%d \n", timer ));
    }
    #endif
    // Release close, gc_cand, WFF and WFR pool, which vac = 0;
    #if CHK_FW_TYPE(FW_NORMAL)
    if (smDebugDumpInfo.adminMode == false) // release
    #endif
    {
        Buffer_PorRelease(FALSE);
    }
}

#if (LOADER == DISABLE)
static void Buffer_MediaSyncPuMgr(void)
{
    FioReq_t*   pReq;
    uint8_t     localQID,puId;
    void*       pEntry;

    for (puId = 0; puId < MEDIA_CORE_NUM ; puId++)
    {
        localQID = (cBufferB0_SqIoCmd + BE_CORE_ID(puId));
        pEntry   = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
        if (pEntry != NULL)
        {
            pReq = (FioReq_t*)pEntry;
            pReq->reqHdr.op     = cReqMediaSyncPuMgr;
            MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
        }
    }
}
#endif

static inline void Buffer_ProcFEMsg(void)
{
    BufferMsg_t*  pMsg = NULL;
    tBMSG_CMD_STATUS cmdStatus;
    uint32_t count;

    BEGIN_BUFF_PERF_COUNTER();

    count = MIN(pServiceCnt, gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC]);

    while (count--)
    {
        // Check message proc count; Reset command may empty proc poll;  
        if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC] == 0)
        {
            break;
        }
        pMsg = gBufferMsgInfo.head[BMSG_POOL_WAIT_PROC];

        ASSERT(pMsg != NULL);
        cmdStatus = gBufferProcMsgFuncTable[pMsg->hdr.b.opCode].fptr(pMsg);

        switch (cmdStatus)
        {
            case BMSG_CMD_COMPLETE:
            {
                BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                break;
            }
            case BMSG_CMD_HALT:
            {
                count = 0;
                break;
            }
            case BMSG_CMD_POSTPONE:
            {
                BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                BMSG_PushPool(cmdStatus, pMsg);
                break;
            }
            case BMSG_CMD_SPECIAL_CASE: //Only wait for dmac use
            {
                BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                BufferMsg_PushTail(BMSG_POOL_WAIT_DAMC, pMsg);
                break;
            }
            case BMSG_CMD_FREE:
            {
                BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                BufferMsg_PushTail(BMSG_POOL_FREE, pMsg);
                break;
            }
            default:
            {
                ASSERT(0);
                break;
            }
        }
    }

    STAGE_BUFF_PERF_COUNTER(cBc_ProcFEMsg);
}

void Buffer_AbortUpdateVac(uint32_t opCode, uint32_t hostCID, uint8_t wdrCnt)
{
    for(uint8_t wdrIdx = 0; wdrIdx < wdrCnt; wdrIdx++)
    {
        Pba_t* tmpPba   = PBABUF(hostCID, wdrIdx);
        uint32_t sRu    = tmpPba->paaL.ru;

        PlmtCtrl_UpdateVac(sRu, 0, tmpPba->paaCnt);
    }
}

void Buffer_SendLutIpcc(IpcUpdtL2P_t* pEntry, MsgRW_t* pMsg)
{
    uint32_t hostCmdId = pMsg->xferEntry.hostCmdId;
    uint32_t wdrCnt;//= pMsg->wr.wdrCnt;
    bool     multiChunk = FALSE;

    #if (MULTI_CHUNK_ENABLE == TRUE)
    if (pMsg->chunkInfo.leftNlb)
    {
        multiChunk = TRUE;
    }
    else
    {
        gCmdID2MsgID[hostCmdId] = BMSG_INVALID_INDEX;
    }
    #endif

    if (pMsg->xferEntry.rand4k)
    {
        wdrCnt = 1;
    }
    else
    {
        wdrCnt = pMsg->wr.wdrCnt;
    }

    pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpWrite, hostCmdId, pMsg->xferEntry.rand4k, multiChunk, pMsg->xferEntry.ioWt.stream, pMsg->xferEntry.nsId, wdrCnt);
    pEntry->dw[1] = BUFF2LUT_IPCC_DW1(pMsg->xferEntry.laa);

    //D_PRINTF("[Buffer_SendLutIpcc] CID|%d laa|%x\n", pMsg->xferEntry.hostCmdId,pMsg->xferEntry.laa);

    MEM_COPY(&pEntry->PbaBuff[0], PBABUF(hostCmdId, 0), sizeof(Pba_t) * wdrCnt);

    HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));

    if (pMsg->wr.flushBmp)
    {
        BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t*)pMsg);
        SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_FIO);
    }
    else
    {
        #if (MULTI_CHUNK_ENABLE == TRUE)
        if (pMsg->chunkInfo.leftNlb == 0)
        #endif
        {
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
            SET_MSG_STEP(pMsg, BMSG_STEP_FREE);
        }
    }
}

static inline void Buffer_ProcPendingIoMsg(void)
{
    BEGIN_BUFF_PERF_COUNTER();

    uint32_t cnt, msb = gFtlMsbEnable, fioMaxCnt, fioCnt, gcActive = gGcActInfo.activate;

    PlmtCtrl_ProcReleaseSru();

    if (gBufferCount[cBuffUpdateVac])
    {
        IpcUpdtL2P_t* pEntry;
        if((pEntry = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        {
            pEntry->dw[0] = cLutOpUpdateVac;
            pEntry->dw[1] = Buffer_PopQueue(cBuffUpdateVac);
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
        }
    }

    if (gBufferCount[cBuffSendCQ])
    {
        IpcUpdateVac_t* pEntry;
        if((pEntry = (IpcUpdateVac_t*)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        {
            pEntry->dw = Buffer_PopQueue(cBuffSendCQ);
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
        }
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_RESET_HANDLE])
    {
        BufferMsg_t* pMsg = BufferMsg_PopHead(BMSG_POOL_RESET_HANDLE);
        tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
        ASSERT(pMsg != NULL);
        
        cmdStatus = gBufferProcMsgFuncTable[pMsg->hdr.b.opCode].fptr(pMsg);

        if (cmdStatus == BMSG_CMD_POSTPONE)
            BufferMsg_PushTail(BMSG_POOL_RESET_HANDLE, pMsg);
        else if (cmdStatus == BMSG_CMD_HALT)
            BufferMsg_PushHead(BMSG_POOL_RESET_HANDLE, pMsg);
    }

    cnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE];

    while (cnt--)
    {
        MsgRW_t* pMsg;
        IpcUpdtL2P_t* pEntry;

        pMsg = (MsgRW_t*)gBufferMsgInfo.head[BMSG_POOL_WAIT_L2P_UPDATE];

        // if (msb && pMsg->xferEntry.rand4k && (gGcActInfo.activate == FALSE))
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        if (pMsg->xferEntry.opCode == cBufferOpTrimUnalign)
        {
            #if (RMW_ENABLE)
            if (pMsg->wr.dmaCnt != 0)
            {
                pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
            }
            else
            #endif
            {
                while (pMsg->xferEntry.ioWt.trimdiv < pMsg->wr.wdrCnt)
                {
                    if ((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
                    {
                        FioTrimFmt_t*   data;
                        uint32_t hostCmdId = pMsg->xferEntry.hostCmdId;
                        data  = (FioTrimFmt_t*)((uint32_t)NvmeCmd_GetTrimBufferPointer(hostCmdId));
                        uint32_t laa, laaType;
                        uint64_t lbaStart   = data[pMsg->wr.srvdLaaCnt].lbaStart;
                        uint64_t lbaLen     = data[pMsg->wr.srvdLaaCnt].lbaLen;
                        uint32_t laaStart   = (uint32_t)(lbaStart >> 3);
                        uint32_t nb         = ((lbaStart + lbaLen + 7) >> 3) - laaStart;
                        if (pMsg->xferEntry.ioWt.sLaaofst)
                        {
                            laa = pMsg->xferEntry.laa;
                            laaType = startLaa;
                        }
                        else
                        {
                            laa = (pMsg->xferEntry.laa + nb - 1);
                            laaType = endLaa;
                        }
                        pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpTrimUnalign, hostCmdId, 1, 0, pMsg->xferEntry.ioWt.stream, pMsg->xferEntry.nsId, pMsg->xferEntry.ioWt.trimdiv);
                        pEntry->dw[1] = BUFF2LUT_IPCC_DW1(laa);
                        pEntry->data.trimupdate = TRUE;
                        // pEntry->dw[6] = FALSE;//trimdone
                        pEntry->dw[7] = (GET_MSG_IDX_FROM_PTR(pMsg) << 1) | (FALSE);//Buffer msgidx
                        MEM_COPY(&pEntry->PbaBuff[0], PBABUF(hostCmdId, (pMsg->xferEntry.ioWt.trimdiv)), sizeof(Pba_t));
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d.%d Up L2P laa|%x Pba[%d]=%X div.wdr.s.e|%d.%d.%d.%d\n", hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), (pMsg->xferEntry.laa == laa) ? startLaa : endLaa, laa, pMsg->xferEntry.ioWt.trimdiv, pEntry->PbaBuff[0], pMsg->xferEntry.ioWt.trimdiv + 1, pMsg->wr.wdrCnt, pMsg->xferEntry.ioWt.sLaaofst, pMsg->xferEntry.ioWt.eLaaofst));
                        pMsg->xferEntry.ioWt.trimdiv ++;
                        if (laaType == startLaa)
                        {
                            pMsg->xferEntry.ioWt.sLaaofst = 0;
                        }
                        else
                        {
                            pMsg->xferEntry.ioWt.eLaaofst = 0;
                        }
                        if (pMsg->xferEntry.ioWt.trimdiv == pMsg->wr.wdrCnt)
                        {
                            BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                            pMsg->xferEntry.ioWt.trimchk = TRUE;
                            pMsg->wr.srvdLaaCnt ++;//entryidx done
                            if (pMsg->wr.srvdLaaCnt == pMsg->xferEntry.totalNlb)
                            {
                                pEntry->dw[7] |= TRUE;//trimdone
                            }
                            if (pMsg->wr.flushBmp)
                            {
                                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d Push free to do flush\n", GET_MSG_IDX_FROM_PTR(pMsg)));
                                BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t*)pMsg);
                            }
                            else
                            {
                                Buffer_TrimProcNextEntry(pMsg);
                            }
                        }
                        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
                    }
                    else
                    {
                        // D_PRINTF("no ipcc to lut update M.T|%3d div.wdr|%d.%d\n", GET_MSG_IDX_FROM_PTR(pMsg), pMsg->xferEntry.ioWt.trimdiv, pMsg->wr.wdrCnt);
                        break;
                    }
                }
            }
        }
        else
		#endif
        {
            if (msb && pMsg->xferEntry.rand4k)
            {

                #if (RMW_ENABLE)
                if (pMsg->wr.dmaCnt != 0)
                {
                    pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                    BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
                }
                else
                #endif
                {
                    uint32_t qid = cBufferData0_SqIoCmd + (pMsg->xferEntry.hostCmdId & 1);
                    if ((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[qid], sizeof(IpcIOMsg_t))) != NULL)
                    {
                        pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                        Buffer_L2pUpdate2Data(pEntry, pMsg, qid);
                    }
                    else break;
                }
            }
            else
            {
                #if (RMW_ENABLE)
                if (pMsg->wr.dmaCnt != 0)
                {
                    pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                    BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
                }
                else
                #endif
                {
                    if ((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
                    {
                        pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);
                        gWCmdCnt--;
                        Buffer_SendLutIpcc(pEntry, pMsg);
                    }
                    else break;
                }
            }
        }

        // if((pEntry = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        // {
        //     uint8_t multiChunk = FALSE;
        //     pMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_WAIT_L2P_UPDATE);

        //     Buffer_SendLutIpcc(pEntry, pMsg);
        // }
        // else break;
    }

    cnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_FIO_JOB];
    fioCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE];

    fioMaxCnt = FIO_INTER_RSVD_CNT;

    #if (WRITE_PERFORMANCE_MONITOR)
    if (fioCnt <= fioMaxCnt) gWP9cnt++;
    #endif

    while ((cnt--) && (fioCnt > fioMaxCnt))
    {
        MsgRW_t* pMsg;
        PaaL_t   paaL;
        uint32_t flushBmp, idx, bufIdx, pu, jobCnt, errFlag;

        pMsg     = (MsgRW_t*)gBufferMsgInfo.head[BMSG_POOL_WAIT_FIO_JOB];
        errFlag  = ((gNvmeErrorCode[pMsg->xferEntry.hostCmdId].b.ERROR_CODE == 0x85) || (pMsg->xferEntry.ioWt.abortCMD)) ? TRUE : FALSE; // cDatmWeE2eDppAesErrors

        flushBmp = pMsg->wr.flushBmp;
        idx      = (flushBmp) ? GET_FIRST_ACT_BIT_FROM_BMP(flushBmp) : 0;

        bufIdx   = pMsg->wr.bufIdx[idx];

        if (gWrBufInfo[bufIdx].infRCnt == 0) //Need to check reWrite case
        {
            BuffEntry_t   entry = gBuffEntry[bufIdx];
            paaL.ru     = entry.paaL & (BIT(RU_BITS) - 1);
            paaL.page   = entry.paaL >> RU_BITS;
            pu          = entry.puIdx;

            if (flushBmp)
            {
                Buffer_ProcForceFlush(paaL, pu, bufIdx, pMsg->xferEntry.ioWt.stream);

                if (errFlag)
                {
                    SRU_NODE_AFTER_FORMAT(paaL.ru) = TRUE;
                    D_PRINTF("[BUFF] pend errFlag ru|%0x4x \n", paaL.ru);
                    #if 0
                    if (pMsg->xferEntry.rand4k)
                    {
                        PlmtCtrl_UpdateVac(paaL.ru, 0, 1);
                    }
                    else
                    {
                        #if (VPINFO_ENABLE == TRUE)
                        PlacementMgr_t* plmtMgr;
                        uint32_t        plmtID, plmPU, vpInfo, vpCnt, puSize;

                        plmtID  = PLMTID(CURR_PLMT_PU_ID, pMsg->xferEntry.ioWt.stream);
                        plmtMgr = &PLMTMGR(plmtID);
                        plmPU   = plmtMgr->puIdx;

                        vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmPU);
                        vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
                        puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
                        #else
                        uint32_t puSize = MAX_AU_CNT_PER_WL;
                        #endif

                        PlmtCtrl_UpdateVac(paaL.ru, 0, (puSize - pMsg->wr.bufOfst));
                        pMsg->wr.leftCnt -= (puSize - pMsg->wr.bufOfst);

                        if (idx == 0) pMsg->wr.bufOfst = 0;
                    }
                    #endif
                }

                BIT_CLR(pMsg->wr.flushBmp, BIT(idx));
                fioCnt--;
            }

            if (pMsg->wr.flushBmp == 0)
            {
                //if ((errFlag) && (pMsg->wr.leftCnt))
                if (errFlag)
                {
                    #if 1
                    Pba_t *pba = PBABUF(pMsg->xferEntry.hostCmdId, pMsg->wr.wdrCnt - 1);
                    //PlmtCtrl_UpdateVac(pba->paaL.ru, 0, pMsg->wr.leftCnt);
                    SRU_NODE_AFTER_FORMAT(pba->paaL.ru) = TRUE;
                    D_PRINTF("[BUFF] pend 1 errFlag ru|%0x4x \n", pba->paaL.ru);
                    #endif
                }

                BufferMsg_PopHead(BMSG_POOL_WAIT_FIO_JOB);
            #if (MULTI_CHUNK_ENABLE == TRUE)
                if ((pMsg->chunkInfo.leftNlb) && (pMsg->xferEntry.ioWt.updateDone))//prev chunk already update done
                {
                    if (pMsg->xferEntry.ioWt.abortCMD == TRUE)
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t*) pMsg);
                    }
                    else
                    {
                        pMsg->wr.wdrCnt = 0;
                        pMsg->wr.srvdLaaCnt = 0;
                        pMsg->xferEntry.ioWt.updateDone = 0;
                        MultiChunk_IssueCheck(pMsg);
                        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*) pMsg);
                    }
                }
                else if (pMsg->chunkInfo.leftNlb == 0)//this is the last chunk , alldone
            #endif
                {
                    if (errFlag)
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t*)pMsg);
                        SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_SEND_CQ);
                    }
                    else
                    {
                        #if (TRIM_UNALIGN_ENABLE == TRUE)
                        if (pMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                        {
                            // BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
                            Buffer_TrimProcNextEntry(pMsg);
                        }
                        else
                        #endif
                        {
                            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
                            SET_MSG_STEP(pMsg, BMSG_STEP_FREE);
                        }
                    }
                }
            }
        }
        else //break;
        {
            BufferMsg_PopHead(BMSG_POOL_WAIT_FIO_JOB);
            BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t*)pMsg);
        }
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_HOSTFLUSH_ORDER_CQ])
    {
        MsgRW_t* pFlushMsg = (MsgRW_t*)BufferMsg_PopHead(BMSG_POOL_HOSTFLUSH_ORDER_CQ);
        IpcUpdateVac_t* pEntry;
        ASSERT(pFlushMsg != NULL);

        if ((pFlushMsg->fh.flushissue == pFlushMsg->fh.flushdone) && ((pEntry = (IpcUpdateVac_t *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL))
        {
            ASSERT(pFlushMsg->xferEntry.ioFlush.cnt == 0);
            gCmdID2MsgID[pFlushMsg->xferEntry.hostCmdId] = BMSG_INVALID_INDEX;
            pEntry->dw = MAKE_SEND_CQ_DW0(cLutOpFlush, pFlushMsg->xferEntry.hostCmdId);
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t* )pFlushMsg);
        }
        else
        {
            BufferMsg_PushHead(BMSG_POOL_HOSTFLUSH_ORDER_CQ, (BufferMsg_t* )pFlushMsg);
        }
    }

    cnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_DAMC];

    while (cnt--)
    {
        if ((XOR_CQ_FREE_FASTPEEK() >= BUFF_DMAC_RSVD_CNT) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT))
        {
            MsgRW_t* pMsg    = (MsgRW_t *)gBufferMsgInfo.head[BMSG_POOL_WAIT_DAMC];
            uint32_t pendBmp = pMsg->xferEntry.ioWt.pendIngBmp, laaType;

            ASSERT(pendBmp != 0);

            laaType = GET_FIRST_ACT_BIT_FROM_BMP(pendBmp);

            uint32_t sts = RMWrite_Get4k(GET_MSG_IDX_FROM_PTR(pMsg), laaType);

            ASSERT(sts != RMW_STS_PENDING);

            pendBmp &= ~BIT(laaType);
            pMsg->xferEntry.ioWt.pendIngBmp = pendBmp;

            if (pendBmp == 0)
            {
                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M.T|%3d.%d clr wDma\n", GET_MSG_IDX_FROM_PTR(pMsg), laaType));
                pMsg->xferEntry.ioWt.waitDma = FALSE;
                BufferMsg_PopHead(BMSG_POOL_WAIT_DAMC);
                #if (TRIM_UNALIGN_ENABLE == TRUE)
                if (pMsg->xferEntry.opCode == cBufferOpTrimUnalign)
                {
                    if (CHK_RMW_MGR_BMP(GET_MSG_IDX_FROM_PTR(pMsg)) == 0)
                    {
                        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d update 11\n", GET_MSG_IDX_FROM_PTR(pMsg), laaType));
                        Buffer_TrimPushL2pUpdate(pMsg);
                    }
                }
                else if ( (pMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(GET_MSG_IDX_FROM_PTR(pMsg)) == 0) )
                #else
                if ( (pMsg->xferEntry.ioWt.noXfer) && (CHK_RMW_MGR_BMP(GET_MSG_IDX_FROM_PTR(pMsg)) == 0) )
                #endif
                {
                    PlmtCtrl_TrasferOne(pMsg);
                    pMsg->xferEntry.ioWt.noXfer = FALSE;
                }
            }
        }
        else
        {
            break;
        }
    }

    cnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC];
    while (cnt--)
    {
        MsgRW_t* pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_IPCC);
        if(BufferTrimSendIpcc(pMsg) != cEcNoError)
            break;
    }

    cnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT];
    while(cnt--)
    {
        MsgRW_t *pMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_ABORT);
        IpcSendCq_t *pEntry;
        if ((pEntry = (void *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            // D_PRINTF("Trim[%d]Buf[%x]E[%d]\n", pMsg->xferEntry.hostCmdId, pMsg->xferEntry.ioTrim.trimBufAddr, entryCnt);
            pEntry->opCode     = cLutOpSendCq;
            if (pMsg->error == cEcNvmeFuncReset)
            {
                pEntry->hostOpCode = cHcqDelMcodOpRelCmd;
            }
            else
            {
                pEntry->hostOpCode = cLutOpSendCq;
            }
            pEntry->hostCmdId  = pMsg->xferEntry.hostCmdId;
            gWCmdCnt--;
            pMsg->error = cEcNoError;
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t));
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
        }
        else
        {
            BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t *)pMsg);
            break;
        }
    }

    #if TCG_ENABLE
    if (gTcgSendLutIpcc)
    {
        IpcUpdtL2P_t* pEntry;
        BufferMsg_t*  pMsg = gBufferMsgInfo.head[BMSG_POOL_WAIT_PROC];
        uint32_t*     pWaitAllDone = &(pMsg->ipcParam[6]);
        ASSERT(pMsg->hdr.b.opCode == cLutOpTcgWrite);
        if((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpTcgWrite, 0, 0, 0, HOST_STREAM_ID_4K, FTL_TCG_NSID, 0);
            pEntry->dw[1] = (uint32_t)gTcgWriteBuff;
            *pWaitAllDone = FALSE;
            gTcgSendLutIpcc = FALSE;

            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] pending cnt:%d. writeBuff:%x\n",gTcgWriteBuff->totalCnt, pEntry->dw[1]));
        }
    }
    #endif
    STAGE_BUFF_PERF_COUNTER(cBc_ProcPendingIoMsg);
}

ATTR_ALWAYS_INLINE void Buffer_OrderFlushReq(FioReq_t* pReq, uint32_t stream)
{
    uint32_t die = pReq->reqHdr.die, orderOfst = die + stream * gNfInfo.numDie, destPool, flushStream = GET_FLUSH_STREAM(stream);

    if ((gPauseFlush[flushStream] == FALSE) && (gFlushOrder[orderOfst] == pReq->sq.paaL.page))
    {
        if (++gDieProgCnt[die + MAX_DIE_NUM * flushStream] >= gMaxDieFlushThres)
        {
            gPauseFlush[flushStream]    = TRUE;
            gChkDie[flushStream]        = die;
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP10cnt++;
            #endif
        }

        destPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);
        gFlushOrder[orderOfst] += gNfInfo.numProgUnit;
        if (gFlushOrder[orderOfst] == gNfInfo.numPage) gFlushOrder[orderOfst] = 0;
    }
    else
    {
        #if (GC_PERF_MONITOR)
        if (stream == GC_STREAM_ID)
        {
            gGcPerfMon.orderFlush++;
        }
        else
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP11cnt++;
            #endif
        }
        #endif
        destPool = (stream == GC_STREAM_ID)? FIO_REQ_POOL_ORDER_GC_FLUSH : FIO_REQ_POOL_ORDER_HOST_FLUSH;
    }

    FIO_PushReq(destPool, pReq);
}

static inline uint8_t Buffer_ProcWaitBeReq(uint16_t waitPool)
{
    FioReq_t* pReq = gFioReqInfo->head[waitPool];
    void*     pEntry;
    uint32_t  localQID, stream;

    if (waitPool == FIO_REQ_POOL_ORDER_HOST_FLUSH || waitPool == FIO_REQ_POOL_ORDER_GC_FLUSH)
    {
        uint32_t checkJobCnt = gFioReqInfo->reqCnt[waitPool], servPu;

        pReq = gFioReqInfo->head[waitPool];

        while (checkJobCnt--)
        {
            servPu  = CURR_PLMT_PU_ID;

            if (waitPool == FIO_REQ_POOL_ORDER_HOST_FLUSH)
            {
                stream  = pReq->plmtID - servPu * MAX_STREAM_NUM;
            }
            else
            {
                stream  = GC_STREAM_ID;
            }

            uint32_t die = pReq->reqHdr.die, orderOfst = die + stream * gNfInfo.numDie, destPool, flushStream = GET_FLUSH_STREAM(stream);;

            if ((gPauseFlush[flushStream] == FALSE) && (gFlushOrder[orderOfst] == pReq->sq.paaL.page))
            {
                if (++gDieProgCnt[die + MAX_DIE_NUM * flushStream] >= gMaxDieFlushThres)
                {
                    gPauseFlush[flushStream]    = TRUE;
                    gChkDie[flushStream]        = die;
                    #if (WRITE_PERFORMANCE_MONITOR)
                    gWP10cnt++;
                    #endif
                }

                uint32_t destPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);

                gFlushOrder[orderOfst] += gNfInfo.numProgUnit;
                if (gFlushOrder[orderOfst] == gNfInfo.numPage) gFlushOrder[orderOfst] = 0;
                FioReq_t* pTemp = pReq->next;
                FIO_PopReq(waitPool, pReq);
                FIO_PushReq(destPool, pReq);
                pReq = pTemp;
            }
            else
            {
                pReq = pReq->next;
            }
        }
        return FALSE;
    }
    else
    {
        localQID = cBufferB0_SqIoCmd + waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;
    }

    #if (PLP_PARTIAL_RB_TEST)
    if (gStopBe && pReq->sq.css == BUFF2BE_P2LWRITE && pReq->reqHdr.die == (P2L_GetP2lInfoDie(pReq->sq.paaL.ru)) && pReq->sq.paaL.page == (TLC_PAGE_NUM - gNfInfo.numProgUnit))
    // if (gStopBe && pReq->sq.css == BUFF2BE_P2LWRITE)
    {
        SRU_NODE_ERR_ST(pReq->sq.paaL.ru) = GC_ERROR_H;
        return FALSE;
    }
    #endif
    if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
    {
        pReq = FIO_PopReqHead(waitPool);

        MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));

        // Update statistic information
        // if (BUF_CHECK_CSS(pReq->sq.css))
        // {
        //     uint32_t plmtId = pReq->plmtID;
        //     uint32_t servPu, die = pReq->reqHdr.die, addAuCnt = (FTL_PLANE_NUM * FTL_FRAG_NUM * FTL_PAGE_TYPE_NUM), addPageCnt = (FTL_PLANE_NUM * FTL_PAGE_TYPE_NUM);

        //     servPu  = CURR_PLMT_PU_ID;
        //     stream  = plmtId - servPu * MAX_STREAM_NUM;

        //     if (stream == GC_STREAM_ID)
        //     {
        //         gGcStatistic.gcWritePageCnt     += addPageCnt;
        //     }
        // }
        // else if ((pReq->sq.css == BUFF2BE_GCREAD) || (pReq->sq.css == BUFF2BE_GCAUXREAD) || (pReq->sq.css == BUFF2BE_P2LREAD))
        // {
        //      gDieReadCnt[pReq->reqHdr.die]++;
        // }

        #if (BUFF_PERF_MEDIA_CHK)
        gFioTimeMonitor[pReq->reqHdr.rid].tick = (uint64_t)HalTimer_ReadGlobalTimerTick();
        #endif

        return TRUE;
    }
    #if (WRITE_PERFORMANCE_MONITOR)
    else
    {
        gWP7cnt++;
    }
    #endif

    return FALSE;
}

void Buffer_OpenBlock_Checker(uint32_t stream, bool normalChk)
{
    PlmtBufMgr_t*   plmtBufMgr;
    PlacementMgr_t* plmtMgr;
    uint32_t        plmtID;

    plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr    = &PLMTMGR(plmtID);
    plmtBufMgr = &PLMT_BUFFMGR(plmtID);

    // EndPage Editor
    if (plmtMgr->paaL.ru != INVALID_RU)
    {
        if (SRU_NODE_ERR_ST(plmtMgr->paaL.ru) == GC_ERROR_H)
        {
            gNPDErrBmp |= BIT(stream);
            if (normalChk) gBufNPDMgr[plmtID].endPage = gNfInfo.numPage;
        }
        else
        {
            gNPDErrBmp &= ~BIT(stream);
            if (((SRU_NODE_ERR_ST(plmtMgr->paaL.ru) == GC_ERROR_NON) && (gCheck1sCnt == DUMMY_CLOSE_PERIOD_NORMAL)) || ((SRU_NODE_ERR_ST(plmtMgr->paaL.ru) == GC_ERROR_ML) && ((gCheck1sCnt % DUMMY_CLOSE_PERIOD_ML == 0))))
            {
                if (normalChk) gBufNPDMgr[plmtID].endPage += gNfInfo.numProgUnit;
            }
        }
    }

    // Issue DummyWrite Job
    while ((plmtMgr->paaL.ru == gBufNPDMgr[plmtID].block) && (plmtMgr->paaL.page < gBufNPDMgr[plmtID].endPage))
    {
        uint32_t bufIdx = plmtBufMgr->alocIdx;

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        uint32_t raidBool = (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] > RAID_REQ_RSVD_PLP);
        if ((gWrBufCnt) &&
            (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT) && (gBufferCount[cBuffUpdateVac] < (QBUFFER_DEPTH - 1)) &&
            (gGcActInfo.activate == FALSE) && (gWrBufInfo[bufIdx].infRCnt == 0) && (gPlpIrq == FALSE) && (gP2LFlushJobCnt > P2L_RSVD_JOB_CNT) &&
            (gBufSanitizeMgr.status != SAN_STATUS_OPERATION) &&
            (raidBool))
        #else
        if ((gWrBufCnt) &&
            (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT) && (gBufferCount[cBuffUpdateVac] < (QBUFFER_DEPTH - 1)) &&
            (gGcActInfo.activate == FALSE) && (gWrBufInfo[bufIdx].infRCnt == 0) && (gPlpIrq == FALSE) && (gP2LFlushJobCnt > P2L_RSVD_JOB_CNT) &&
            (gBufSanitizeMgr.status != SAN_STATUS_OPERATION))
        #endif
        {
            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogNPDDummyInfo_t TraceLogNPDDummyInfo = {0};

            TraceLogNPDDummyInfo.stream  = stream;
            TraceLogNPDDummyInfo.puIdx   = plmtMgr->puIdx;
            TraceLogNPDDummyInfo.ru      = plmtMgr->paaL.ru;
            TraceLogNPDDummyInfo.page    = plmtMgr->paaL.page;
            TraceLogNPDDummyInfo.endPage = gBufNPDMgr[plmtID].endPage;

            TRACELOG_RECORD_INFO(cTrNPDDummy, &TraceLogNPDDummyInfo, sizeof(TraceLogNPDDummyInfo_t));
            #endif

            PlmtCtrl_DieDummy(stream);
            gGcNPDDummy[stream] = TRUE;

            if (plmtMgr->paaL.ru == INVALID_RU)
            {
                Debug_Log(cLogMediaBuffer, cLogInfo, ("[NPD] Dummy close STRM.RU|%X.%X\n", stream, gBufNPDMgr[plmtID].block));
            }
        }
        else break;
    }
}

static void Buffer_ProcMediaReq(void)
{
    uint8_t     waitPool;
    bool        plpEvent = gPlpEvent;
    BEGIN_BUFF_PERF_COUNTER();

    if (plpEvent == 0)
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        // Raid Recovery event.
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY])
        {
            FioReq_t*   pReq = gFioReqInfo->head[FIO_REQ_POOL_WAIT_RAID_RECOVERY];
            PlmtCtrl_ProcIssueRaidRecovery(pReq);
        }
        #endif

		// Erase event.
        PlmtCtrl_CheckEraseCnt();
    }

    //TODO:  need optimize
    if (gFioReqInfo->reqWaitBmap)
    {
        for (waitPool = FIO_REQ_POOL_WAIT_BE0_IPC; waitPool < FIO_REQ_POOL_HALT; waitPool++)
        {
            uint32_t cnt = 0, waitCnt = gFioReqInfo->reqCnt[waitPool], reqResult;

            while (waitCnt--)
            {
                reqResult = Buffer_ProcWaitBeReq(waitPool);

                if (reqResult == TRUE)
                {
                    cnt++;
                }
                else if (reqResult != 2)
                {
                    break;
                }
            }

            gMediaReqCnt[(waitPool - FIO_REQ_POOL_WAIT_BE0_IPC)] += cnt;
        }
    }

    if ((plpEvent == FALSE) && (gBufNPDDummy == TRUE) && (gShutDownEvent == FALSE))
    {
        uint32_t errBmp = gNPDErrBmp;

        gBufNPDDummy = FALSE;

        while (errBmp)
        {
            uint32_t idx = GET_FIRST_ACT_BIT_FROM_BMP(errBmp);
            Buffer_OpenBlock_Checker(idx, FALSE);
            BIT_CLR(errBmp, BIT(idx));
        }

        Buffer_OpenBlock_Checker(gCheckStream, TRUE);
        if (++gCheckStream == NORMAL_STREAM_COUNT) gCheckStream = 0;

        if (gCheck1sCnt++  == DUMMY_CLOSE_PERIOD_NORMAL)
        {
            gCheck1sCnt  = 0;

            #if (GC_OPEN_BLOCK_FILL_DUMMY == TRUE)
            // GC open block check
            bool gcActive = GC_CHK_ACT();

            if ( (gcActive == FALSE) || \
                 ((gcActive) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM) && (GC_CheckQos(QOS_GC_CHECK) == FALSE)) )
            {
                PlacementMgr_t* plmtMgr;
                uint32_t        plmtID;

                plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
                plmtMgr = &PLMTMGR(plmtID);

                if ((plmtMgr->paaL.ru != INVALID_RU) && (gGcShutInfo.step == GC_SHUTDOWN_MOVE_EXTRA_DATA))
                {
                        PlmtCtrl_CloseGcSingleWL();
                        gGcNPDDummy[GC_STREAM_ID] = TRUE;
                }
            }
            #endif
        }
    }

    STAGE_BUFF_PERF_COUNTER(cBc_ProcMediaReq);
}

static void Buffer_ProcMediaDone(void)
{
    BEGIN_BUFF_PERF_COUNTER();

    for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
    {
        uint32_t originalCnt = gMediaReqCnt[idx], writeAddCnt = 0;
        if ((originalCnt > 0) && gIdleFlag) gIdleFlag = FALSE;

        if (originalCnt)
        {
            HalFwAvailBufAddr_t ipcBufferInfo = {0};
            uint32_t cmdCnt = 0;
            uint32_t localQID = cB0Buffer_CqReqDone + idx;
            uint32_t fetchCnt, loopCount, ipcByteCnt;
            ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gBufferIpccCqMgr[localQID], &ipcBufferInfo, sizeof(MsgReqCq_t), sizeof(MsgReqCq_t) * MAX_CMD_COUNT_ONE_SHOT);
            if (ipcByteCnt)
            {
                MsgReqCq_t *pMsg = (MsgReqCq_t *)ipcBufferInfo.pBufAddr0;

                fetchCnt = loopCount = (ipcByteCnt / sizeof(MsgReqCq_t));

                while (loopCount--)
                {
                    // TODO: Copy pMsg Information to gFioReqBuf[] buffer (PAUL)
                    FioReq_t* pReq = &gFioReqBuf[pMsg->reqHdr.rid];
                    uint32_t  css  = pReq->sq.css;

                    #if (TEST_RMW_READ_FAIL)
                    if (pReq->sq.css == BUFF2BE_RMWREAD)
                    {
                        Debug_Log(cLogRMW, cLogError, ("[RMW] RMW Read Done M.T|%3d.%d\n", pReq->sq.msgIdx, pReq->sq.laaType));
                        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_RAID_RECOVERY] < 2)// <1 :test one err // <2 :test sLaa & eLaa err
                        {
                            Debug_Log(cLogRMW, cLogError, ("[DONE] RMW Read M.T|%3d.%d Errorrrrrrrrrrrr\n", pReq->sq.msgIdx, pReq->sq.laaType));
                            pMsg->reqHdr.status = 1;
                        }
                    }
                    #if (TEST_R_FAIL_INSERT_UNC)
                    if (pReq->sq.css == BUFF2BE_RAIDDATAOUT)
                    {
                        D_PRINTF("[DBG] RMW Raid Data out error\n");
                        pMsg->reqHdr.status = 1;
                    }
                    #endif
                    #endif

                    #if (TEST_GCR_FAIL)
                    css = pReq->sq.css;

                    if (css == BUFF2BE_RAIDDATAOUT)
                    {
                        uint32_t testPara = RANDOM(DWORD_MASK);

                        if (testPara <= (DWORD_MASK / 9876))
                        {
                            Debug_Log(cLogData, cLogError, ("[DONE] CSS|%4d Error @\n", pReq->sq.css));
                            pMsg->reqHdr.status = 1;
                        }
                    }

                    if ((css == BUFF2BE_P2LREAD) ||
                        (css == BUFF2BE_GCREAD)  ||
                        (css == BUFF2BE_GCAUXREAD))
                    {
                        uint32_t testPara = RANDOM(DWORD_MASK);
                        uint32_t testPage = DWORD_MASK;
                        bool     testDie;

                        if (testPara < 5000)
                        {
                            testPage = pReq->sq.paaL.page;
                            testDie  = TRUE;
                        }

                        #if (TEST_AUX)
                        if (css == BUFF2BE_P2LREAD)
                        {
                            if (testPara < 5000000)
                            {
                                testPage = pReq->sq.paaL.page;
                                testDie  = TRUE;
                            }
                        }
                        #endif

                        if ((pReq->sq.paaL.page == testPage) && (testDie == TRUE) && (pMsg->reqHdr.status == 0))
                        {
                            Debug_Log(cLogData, cLogError, ("[DONE] CSS|%4d Error\n", pReq->sq.css));
                            pMsg->reqHdr.status = 1;
                            if (pReq->sq.css == BUFF2BE_GCAUXREAD)
                            {
                                Aux_t* pAux = (Aux_t*)pReq->sq.auxAddr;
                                Debug_Log(cLogData, cLogError, ("[AUX ] aux buffer 0x%8X\n",pReq->sq.auxAddr));
                                for(uint8_t i = 0 ; i < 4 ; i++)
                                {
                                    Debug_Log(cLogData, cLogError, ("[DONE][AUX ]laa %8X nsId %4d\n", pAux[i].wr.laa , pAux[i].wr.nsId));
                                }
                                MEM_CLR((void*)pReq->sq.auxAddr, sizeof(Aux_t) * gNfInfo.numFrag);
                                Debug_Log(cLogData, cLogError, ("[AUX ] aux buffer clr\n"));
                            }
                        }
                    }
                    #endif

                    #if (PLP_TEST_READ_FAIL)
                    if (pReq->sq.css == BUFF2BE_SPOR_R && pReq->reqHdr.op == cReqMediaReadSlc)
                    {
                        pMsg->reqHdr.status = 1;
                    }
                    #if (PLP_TEST_XOR_FAIL)
                    if (pReq->sq.css == BUFF2BE_RAIDXOR && pReq->sq.flag == FIO_F_SLC)
                    {
                        pMsg->reqHdr.status = 1;
                    }
                    #endif
                    #endif

                    pReq->reqHdr.status = pMsg->reqHdr.status;

                    if (BUF_CHECK_CSS(css))
                    {
                        uint32_t die = pReq->reqHdr.die, stream = pReq->plmtID, flushStream = GET_FLUSH_STREAM(stream);

                        gDieProgCnt[die + MAX_DIE_NUM * flushStream]--;

                        if ((gChkDie[flushStream] == die) && (gDieProgCnt[die + MAX_DIE_NUM * flushStream] < (gMaxDieFlushThres - 1)))
                        {
                            gPauseFlush[flushStream]    = FALSE;
                            gChkDie[flushStream]        = WORD_MASK;
                        }

                        #if (VPINFO_ENABLE == TRUE)
                        uint32_t plCnt = pReq->sq.plCnt;
                        writeAddCnt             += (uint64_t)plCnt * NAND_AUS_PER_WL;
                        #else
                        writeAddCnt             += (uint64_t)MAX_AU_CNT_PER_WL;
                        #endif
                    }
                    // else if (css == BUFF2BE_ERASE)
                    // {
                    //     gDieEraseCnt[pReq->reqHdr.die]--;
                    // }
                    // else if ((css == BUFF2BE_GCREAD) || (css == BUFF2BE_GCAUXREAD) || (css == BUFF2BE_P2LREAD))
                    // {
                    //     gDieReadCnt[pReq->reqHdr.die]--;
                    // }

                    #if (TEST_ERASE_FAIL == TRUE)
                    if (pReq->sq.css == BUFF2BE_ERASE)
                    {
                        uint32_t seed = RANDOM(512);

                        if ((seed % 512) == 0)
                        {
                            pMsg->reqHdr.status = 1;
                        }
                    }
                    #endif

                    #if (TEST_GCW_FAIL_AT_SHUTDOWN)
                    if (gGcForceFailPu != WORD_MASK)
                    {
                        if (pReq->sq.css == BUFF2BE_GCWRITE)
                        {
                            if (gGcForceFailPu == SRU_PU_ID)
                            {
                                if (gGcShutInfo.step >= GC_SHUTDOWN_WAIT_FIO)
                                {
                                    pMsg->reqHdr.status = 1;
                                }
                            }
                        }
                    }
                    #endif

                    #if (TEST_W_FAIL == TRUE)
                    if (BUF_CHECK_CSS(css))
                    {
                        uint32_t plmtID = pReq->plmtID;

                        if (plmtID != GC_STREAM_ID)
                        {
                            uint32_t testVal        = gNfInfo.numDie * 10;
                            uint32_t testPara       = RANDOM(gNfInfo.numWl * testVal);

                            if (testPara == 8)
                            {
                                pMsg->reqHdr.status = 1;

                                PU_RU_NODE_PROG_ERROR(pReq->reqHdr.die, pReq->sq.paaL.ru) = TRUE;
                                SRU_NODE_PROG_ERROR(pReq->sq.paaL.ru) = TRUE; //For open sRu use
                            }
                        }
                    }
                    #endif

                    #if (TEST_GCW_FAIL == TRUE)
                    if (BUF_CHECK_CSS(css))
                    {
                        uint32_t plmtID = pReq->plmtID;

                        if (plmtID == GC_STREAM_ID)
                        {
                            uint32_t testVal        = gNfInfo.numDie * 5;
                            uint32_t testPara       = RANDOM(gNfInfo.numWl * testVal);

                            if (testPara == 8)
                            {
                                pMsg->reqHdr.status = 1;

                                PU_RU_NODE_PROG_ERROR(pReq->reqHdr.die, pReq->sq.paaL.ru) = TRUE;
                                SRU_NODE_PROG_ERROR(pReq->sq.paaL.ru) = TRUE; //For open sRu use
                            }
                        }
                    }
                    #endif

                    #if (BUFF_PERF_MEDIA_CHK)
                    gFioTimeMonitor[pReq->reqHdr.rid].time = HalTimer_GetElapsedTimeUsec(gFioTimeMonitor[pReq->reqHdr.rid].tick);
                    #endif

                    if (pMsg->reqHdr.status)
                    {
                        uint32_t pba;
                        uint16_t ru = pReq->sq.paaL.ru, pu = pReq->reqHdr.die, css = pReq->sq.css, wl;
                        uint8_t  type, doErr = TRUE;
                        bool     markBad = TRUE;

                        if ((pReq->sq.css == BUFF2BE_ERASE) || (BUF_CHECK_CSS(css)))
                        {
                            #if ((TEST_GCW_FAIL) || (TEST_GCW_FAIL_AT_SHUTDOWN) || (TEST_ERASE_FAIL) || (TEST_W_FAIL))
                            uint32_t errPlBmp = BIT(RANDOM(gNfInfo.numPlane)), para1 = RANDOM(512);

                            if      (para1 == 511) errPlBmp |= BIT(0);
                            else if (para1 == 510) errPlBmp  = (BIT(gNfInfo.numPlane) - 1);
                            else if (para1 == 509) errPlBmp  = (BIT(gNfInfo.numPlane) - 2);

                            pMsg->error = errPlBmp;
                            #endif

                            gFailPlaneBmp = pMsg->error;
                        }

                        #if (MEDIA_BYPASS_ASSERT == TRUE)
                        if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
                        {
                            // Record TraceLog
                            TraceLogRecord_MediaUnexpectedError(&pReq->reqHdr, (sizeof(FioReq_t) - 2 * sizeof(uint32_t)));

                            // Enter admin mode
                            DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
                        }
                        #endif

                        if ((css == BUFF2BE_GCREAD) || (css == BUFF2BE_P2LREAD) || (css == BUFF2BE_GCAUXREAD))
                        {
                            pba = pReq->sq.paaAddr;
                            ru  = (((FtlFragPba4B_t*)&pba)->b.block);
                            wl  = (gFtlMsbEnable)? ((((FtlReadFioPba_t*)&pba)->wl) | ((((FtlReadFioPba_t*)&pba)->msb) << FTL_FRAG_16T_WL_BITS)) : (((FtlFragPba4B_t*)&pba)->b.wl);

                            gGcStatistic.compactionReadErrorCnt += pReq->sq.paaCnt;

                            gGcStateInfo.weight.errorCase   = GC_ERROR_H;
                            gGcStateInfo.weight.gcByPass    = TRUE;
                            SRU_NODE_ERR_ST(ru)             = GC_ERROR_H;

                            TraceLogGcCommonInfo_t traceLogInfo = {0};

                            traceLogInfo.dw[0] = ru;

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_ERROR(cTrReadErrorSru, &traceLogInfo, sizeof(uint32_t));
                            #endif

                            if (pReq->reqHdr.status & FIO_S_BLANK_ERR)
                            {
                                Debug_Log(cLogGc, cLogInfo, ("[BUFF] SRU|0x%4X read empty\n", ru));
                            }
                            else
                            {
                                Debug_Log(cLogGc, cLogInfo, ("[BUFF] SRU|0x%4X read unc\n", ru));
                            }

                            traceLogInfo.dw[0] = css;
                            traceLogInfo.dw[1] = pu;
                            traceLogInfo.dw[2] = ru;
                            traceLogInfo.dw[3] = wl;
                            traceLogInfo.dw[4] = (((FtlFragPba4B_t*)&pba)->b.pageType);
                            traceLogInfo.dw[5] = (((FtlFragPba4B_t*)&pba)->b.plane);
                            traceLogInfo.dw[6] = (((FtlFragPba4B_t*)&pba)->b.clst);

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_ERROR(cTrReadErrorRu, &traceLogInfo, (sizeof(uint32_t) * 7));
                            #endif

                            Debug_Log(cLogGc, cLogInfo, ("[BUFF] CSS|%2d Die|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d Read error\n",
                                css, pu, ru, wl, (((FtlFragPba4B_t*)&pba)->b.pageType), (((FtlFragPba4B_t*)&pba)->b.plane), (((FtlFragPba4B_t*)&pba)->b.clst)));

                            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                            #if (TEST_AUX)
                            bool doRaid = TRUE;

                            if (css == BUFF2BE_P2LREAD)
                            {
                                if (RANDOM(10) < 7)
                                {
                                    doRaid = FALSE;
                                }
                            }

                            if (doRaid)
                            #endif
                            {
                                PlmtCtrl_ProcRaidRecovery(pReq);
                                doErr = FALSE;
                            }
                            #endif
                        }
                        else if (css == BUFF2BE_SPOR_R || css == BUFF2BE_SPOR_W || css == BUFF2BE_PLP)
                        {
                            if (pReq->reqHdr.op == cReqMediaReadSlc)
                            {
                                if (css == BUFF2BE_SPOR_R)
                                {
                                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
                                    Raid_ProcRecovery(pReq);
                                    #endif
                                    doErr = FALSE;
                                }
                                else
                                {
                                    ASSERT(0);
                                }
                            }
                        }
                        else if (css == BUFF2BE_RMWREAD)
                        {
                            RMWrite_CheckAllocWL(pReq);
                            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                            PlmtCtrl_ProcRaidRecovery(pReq);
                            doErr = FALSE;
                            #endif
                        }

                        if ((css != BUFF2BE_PLP) && (css != BUFF2BE_SPOR_R) && (!(pReq->reqHdr.status & FIO_S_BLANK_ERR)))
                        {
                            PU_RU_NODE_BAD(pReq->reqHdr.die, ru) = TRUE;
                        }

                        // update Host Bad block table.
                        switch(css)
                        {
                            case BUFF2BE_ERASE:
                            {
                                type = cEraseError;
                                break;
                            }
                            case BUFF2BE_WRITE:
                            case BUFF2BE_GCWRITE:
                            case BUFF2BE_P2LWRITE:
                            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                            case BUFF2BE_PARITYWRITE:
                            #endif
                            {
                                PU_RU_NODE_PROG_ERROR(pReq->reqHdr.die, pReq->sq.paaL.ru) = TRUE;
                                SRU_NODE_PROG_ERROR(pReq->sq.paaL.ru) = TRUE; //For open sRu use

                                type = cProgramError;
                                break;
                            }
                            case BUFF2BE_RMWREAD:
                            case BUFF2BE_GCREAD:
                            case BUFF2BE_GCAUXREAD:
                            case BUFF2BE_P2LREAD:
                            {
                                uint32_t errorPl;

                                pba         = pReq->sq.paaAddr;
                                pu          = pReq->reqHdr.die;
                                ru          = (((FtlFragPba4B_t*)&pba)->b.block);
                                errorPl     = (((FtlFragPba4B_t*)&pba)->b.plane);
                                pMsg->error = BIT(errorPl);
                                type        = cInternalReadError;
                                break;
                            }
                            default :
                            {
                                markBad = FALSE;
                            }
                        }

                        if (markBad)
                        {
                            if (!(pReq->reqHdr.status & FIO_S_BLANK_ERR))
                            {
                                for (uint8_t plane = 0; plane < gNfInfo.numPlane; plane++)
                                {
                                    if (pMsg->error & BIT(plane))
                                    {
                                        PlmtCtrl_SetBadBlock(type, pu, plane, ru);
                                    }
                                }
                            }
                        }

                        if (doErr)
                        {
                            gBufferReqErrorFT[css](pReq);
                        }
                    }
                    else
                    {
                        gBufferReqDoneFT[css](pReq);
                    }
                    HALLIPCC_NEXT_ENTRY(ipcBufferInfo, MsgReqCq_t, pMsg);
                }
                gMediaReqCnt[idx] -= fetchCnt;
                HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[localQID], sizeof(MsgReqCq_t) * fetchCnt);
            }
        }

        if (writeAddCnt)
        {
            gBufferNandBytesWritten += writeAddCnt;
        }
    }
    STAGE_BUFF_PERF_COUNTER(cBc_ProcMediaDone);
}

void Buffer_ProcForceFlush(PaaL_t paaL, uint32_t pu, uint32_t bufIdx, uint32_t stream)
{
    PlacementMgr_t* plmtMgr;
    FioReq_t*       pReq    = NULL;
    uint32_t        plmtID;
    uint32_t        ru, sRuIdx, wlIdx;

    #if (VPINFO_ENABLE == TRUE)
    uint32_t        vpInfo;
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*      pRaidReq = NULL;
    sRuIdx      = paaL.ru;
    wlIdx       = (paaL.page / gNfInfo.numProgUnit);
    #endif

    ru          = paaL.ru;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);
    // fill Request common info, laa & paa
    #if (VPINFO_ENABLE == TRUE)
    vpInfo              = gBufVpInfo[bufIdx].vpInfo;
    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_WRITE, plmtMgr->flushIsIdx++, plmtID, stream);
    #else
    pReq                = PlmtCtrl_PopFioReq(cReqMediaWrite, BUFF2BE_WRITE, paaL.page, plmtID, stream);
    #endif
    pReq->reqHdr.die    = pu;
    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plInfo     = vpInfo;
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif
    pReq->sq.paaL.all32 = paaL.all32;
    pReq->sq.bufAddr    = ((uint64_t)WBUFF_ADDR(bufIdx, 0, stream)) >> 2; //(((uint64_t)gWBufferStartAddr + bufIdx * WBUFFER_ENTRY_SIZE) >> 2);
    pReq->sq.auxAddr    = ((uint32_t)(gAuxBufAddr + bufIdx * gMaxAduPerPu));
    pReq->cmdIdx        = U16_MAX;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    pReq->sq.raidCmd    = RAID_CMD_XOR;

    if ((gRaidReqInfo->tail[stream]->sRuIdx == sRuIdx) && (gRaidReqInfo->tail[stream]->wlIdx == wlIdx))
    {
        pReq->sq.raidGroup = gRaidReqInfo->tail[stream]->raidGroup;
    }
    else
    {
        pReq->sq.raidGroup = Raid_FindRaidGroup(stream, sRuIdx, wlIdx);
    }
    #endif

    #if(RAM_DRIVE == FALSE)
        Buffer_OrderFlushReq(pReq, stream);
    #else
        PlmtCtrl_ProcWriteCmplt(pReq);
    #endif
}

#if (SUPPORT_READ_ONLY_MODE)
//-----------------------------------------------------------------------------
/**
    BUFF - Enter read only mode
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Buffer_EnterReadOnlyMode(bool notifyAdmin)
{
    if (gReadOnlyMode == FALSE)
    {
        // *pReadOnlyMode = smReadOnly = gReadOnlyMode = TRUE;
        gReadOnlyMode = TRUE;

        if ((*pReadOnlyMode == FALSE) && (smReadOnly == FALSE))
        {
            if (notifyAdmin)
            {
                uint32_t*   pEntry  = NULL;
                bool        waitIpc = TRUE;

                //Send ipcc to admin
                while (waitIpc)
                {
                    if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqReadOnly], sizeof(uint32_t))) != NULL)
                    {
                        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqReadOnly], sizeof(uint32_t));
                        waitIpc = FALSE;
                    }
                    else
                    {
                        HalCpu_DelayUsec(100);
                    }
                }
            }

            smReadOnly = TRUE;
        }

        Debug_Log(cLogCommon, cLogError, ("[BUFF] Enter read only mode\n"));
    }
    else
    {
        Debug_Log(cLogCommon, cLogError, ("[BUFF] Already in read only mode\n"));
    }
}
#endif

ATTR_ALWAYS_INLINE void Buffer_L2pUpdate2Data(IpcUpdtL2P_t* pEntry, MsgRW_t *pMsg, uint32_t qid)
{
    uint32_t hostCmdId = pMsg->xferEntry.hostCmdId;

    gCmdID2MsgID[hostCmdId] = BMSG_INVALID_INDEX;

    pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpWrite, hostCmdId, 1, 0, pMsg->xferEntry.ioWt.stream, pMsg->xferEntry.nsId, 1);
    pEntry->dw[1] = BUFF2LUT_IPCC_DW1(pMsg->xferEntry.laa);

    // Debug_Log(cLogFtl, cLogInfo, ("[%s] CID|%3d N|%2d Laa|%8X\n", __FUNCTION__, pMsg->xferEntry.hostCmdId, pMsg->xferEntry.nsId, pMsg->xferEntry.laa));
    MEM_COPY(&pEntry->PbaBuff[0], PBABUF(hostCmdId, 0), sizeof(Pba_t));

    HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[qid], sizeof(IpcUpdtL2P_t));

    if (pMsg->wr.flushBmp)
    {
        BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t *)pMsg);
        SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_FIO);
    }
    else
    {
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
        SET_MSG_STEP(pMsg, BMSG_STEP_FREE);
    }
}

ATTR_ALWAYS_INLINE void Buffer_L2pUpdateIpc(MsgRW_t *pMsg, uint32_t msbEnable)
{
    void *pEntry;

    // if ((msbEnable) && (pMsg->xferEntry.rand4k) && (gGcActInfo.activate == FALSE))
    if ((msbEnable) && (pMsg->xferEntry.rand4k))
    {
        uint32_t qid = cBufferData0_SqIoCmd + (pMsg->xferEntry.hostCmdId & 1);
        if ((gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE] == 0) && (pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[qid], sizeof(IpcIOMsg_t))) != NULL)
        {
            gWCmdCnt--;
            Buffer_L2pUpdate2Data(pEntry, pMsg, qid);
        }
        else
        {
            BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
            SET_MSG_STEP(pMsg, BMSG_STEP_SEND_CQ);
        }
    }
    else
    {
        if ((gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE] == 0) && (pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
        {
            gWCmdCnt--;
            Buffer_SendLutIpcc(pEntry, pMsg);
        }
        else
        {
            BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
            SET_MSG_STEP(pMsg, BMSG_STEP_SEND_CQ);
        }
    }
}

/// ============================= Trim =========================================
#define NVME_DSM_QUICKSORT_EN (FALSE)

#if NVME_DSM_QUICKSORT_EN
void NvmeDataSetSorting(NvmeIoDsmRangeDefinition_t *pDsm, uint32_t len)
{
    uint32_t low, mid, high, k, start1, end1, start2, end2, seg, start, i;
    uint8_t *pFastDsm = (uint8_t *)pDsm;
    NvmeIoDsmRangeDefinition_t *a = pDsm;
    NvmeIoDsmRangeDefinition_t *b = (NvmeIoDsmRangeDefinition_t *)&pFastDsm[TRIM_BUFFER_SIZE / 2];
    NvmeIoDsmRangeDefinition_t *temp;

    for (seg = 1; seg < len; seg += seg)
    {
        for (start = 0; start < len; start += seg * 2)
        {
            mid = MIN(start + seg, len);
            high = MIN(start + seg * 2, len);
            start1 = k = low = start;
            start2 = end1 = mid;
            end2 = high;
            while (start1 < end1 && start2 < end2)
            {
                b[k++] = a[start1].startingLba < a[start2].startingLba ? a[start1++] : a[start2++];
            }
            while (start1 < end1)
            {
                b[k++] = a[start1++];
            }
            while (start2 < end2)
            {
                b[k++] = a[start2++];
            }
        }
        temp = a;
        a = b;
        b = temp;
    }
    if (a != pDsm)
    {
        // for (i = 0; i < len; i++)
        // {
        //     b[i] = a[i];
        // }
        MEM_COPY(b, a, len * sizeof(NvmeIoDsmRangeDefinition_t));
    }
}
#else
void NvmeDatasetLbaSorting(void *pBuffer, uint32_t entryCnt)
{
    NvmeIoDsmRangeDefinition_t tempEntry;
    NvmeIoDsmRangeDefinition_t *pDataset = (NvmeIoDsmRangeDefinition_t *)pBuffer;
    uint8_t needSwap = TRUE;
    uint8_t i, j;

    for (i = 0; (i < entryCnt - 1) && needSwap; i++)
    {
        needSwap = FALSE;
        for (j = 0; j < entryCnt - 1 - i; j++)
        {
            if (pDataset[j].startingLba > pDataset[j + 1].startingLba)
            {
                tempEntry = pDataset[i];
                pDataset[i] = pDataset[j];
                pDataset[j] = tempEntry;
                needSwap = TRUE;
            }
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Rearrange data set management buffer.

    @param[in]  pSrcBuf    Original data set management buffer pointer
    @param[in]  pDestBuf   Re-arrange buffer pointer
    @param[in]  entryCnt   Data set management entry count
    @param[in]  pHcmdQ     Host command queue pointer
    @param[in]  nsId0      namespace id (zero base)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint16_t NvmeDataSetParsebuf(uint8_t *pSrcBuf, uint8_t *pDestBuf, MsgRW_t *pTrim)
{
    uint64_t newLen  = 0, newLba = 0;
    uint16_t currIdx = 0, newIdx = 0;
    uint16_t uatrim  = FALSE;
    uint32_t entryCnt = pTrim->xferEntry.nb + 1;
    uint32_t nsId0    = pTrim->xferEntry.nsId;

    NvmeNsMgrNamespace_t       *pNsInfo      = &gNsInfo[nsId0];
    NvmeIoDsmRangeDefinition_t *pNvmeDataSet = (NvmeIoDsmRangeDefinition_t *)&gFastDataSetBuf[0];
    FioTrimFmt_t               *pFioDataSet  = (FioTrimFmt_t *)pDestBuf;


    // Current workaround update NsInfo
    MEM_COPY(pNsInfo, &smSysInfoR8->d.NVMeData.d.Namespace.ns[nsId0], sizeof(NvmeNsMgrNamespace_t));

    uint8_t laaMask  = _deviceDataFormatList[pNsInfo->LBAF].cau_mask;
    uint8_t laaShift = _deviceDataFormatList[pNsInfo->LBAF].cau_shift;

    // pHostCmd->TrimTotalnb = 0;
    // MEM_CLR(pNvmeDataSet, TRIM_BUFFER_SIZE);
    MEM_COPY(pNvmeDataSet, pSrcBuf, entryCnt * sizeof(NvmeIoDsmRangeDefinition_t));
    if (entryCnt > 1)
    {
        //D_PRINTF("TrimSort|%d\n", entryCnt);
#if NVME_DSM_QUICKSORT_EN
        NvmeDataSetSorting(pNvmeDataSet, entryCnt);
#else
        NvmeDatasetLbaSorting(pNvmeDataSet, entryCnt);
#endif
    }

    while (currIdx < entryCnt)
    {

// Debug_Log(cLogHost, cLogAllLevels, ("[TRIM] NCAP|%X_%X  LBA|%X_%X NB|%X\n", GET_B63_32(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B31_00(sNvmeIoMgr.nsInfo.ns[nsId0].NCAP), GET_B63_32(pNvmeDataSet[currIdx].startingLba), GET_B31_00(pNvmeDataSet[currIdx].startingLba), pNvmeDataSet[currIdx].lengthInLogicalBlocks));
#if (DEBUG_DSM_TIMING == ENABLE)
        Debug_Log(cLogHost, cLogAllLevels, ("[TRIM] NCAP|%X_%X  LBA|%X_%X NB|%X\n", GET_B63_32(pNsInfo->NCAP), GET_B31_00(pNsInfo->NCAP), GET_B63_32(pNvmeDataSet[currIdx].startingLba), GET_B31_00(pNvmeDataSet[currIdx].startingLba), pNvmeDataSet[currIdx].lengthInLogicalBlocks));
#endif

        if (pNvmeDataSet[currIdx].contextAttributes.af > 5) // 6h:Fh  Reserved
        {
            pTrim->error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return 0;
        }

        if ((pNvmeDataSet[currIdx].startingLba > pNsInfo->NCAP) || ((pNvmeDataSet[currIdx].startingLba + pNvmeDataSet[currIdx].lengthInLogicalBlocks) > pNsInfo->NCAP))
        {
            if (pNvmeDataSet[currIdx].startingLba >= pNsInfo->NCAP) // error parameter, SLBA or NLB ?
            {
                pTrim->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                pTrim->error = Nvme_MakeGenericCommandErrorCode(cLbaOutOfRange, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            return 0;
        }
        // pHostCmd->TrimTotalnb += pNvmeDataSet[currIdx].lengthInLogicalBlocks;

        #if (UNC_TABLE_ENABLE)
        if(((uint8_t *)smUnctSyncFlag)[nsId0])
        {
            if(UNCT_CHECK_DO_DELETE(pNvmeDataSet[currIdx].startingLba, pNvmeDataSet[currIdx].lengthInLogicalBlocks, pNsInfo->laa_start, nsId0, pNsInfo->LBAF) == UNCT_NO_ERROR);
            else
            {
            }
        }
        #endif

        if (currIdx == 0)
        {
            newLba = pNvmeDataSet[currIdx].startingLba;
            newLen = pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }
        else if ((newLba + newLen) == pNvmeDataSet[currIdx].startingLba) // continue lba
        {
            newLen += pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }
        else
        {
            pFioDataSet[newIdx].laaStart = ((newLba + laaMask) >> laaShift);
            pFioDataSet[newIdx].laaEnd   = ((newLba + newLen)  >> laaShift);
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            if ((laaShift == 3) && ((newLba & laaMask) || ((newLba + newLen) & laaMask)))
            {
                pFioDataSet[newIdx].lbaStart = newLba;
                pFioDataSet[newIdx].lbaLen   = newLen;
                uatrim = TRUE;
                // D_PRINTF("[TRIM] UA Record[%d] lbaS.Len|%x%x.%x%x 000\n", newIdx, (U32)((newLba) >> 32), (U32)((newLba)), (U32)((newLen) >> 32), (U32)((newLen)));
            }
            else
            {
                pFioDataSet[newIdx].lbaStart = 0;
                pFioDataSet[newIdx].lbaLen   = 0;
            }
            #endif

            if (TRIM_CHECK_VALID(pFioDataSet[newIdx].laaStart, pFioDataSet[newIdx].laaEnd))
            {
                newIdx++;
            }
            else
            {
                pFioDataSet[newIdx].laaStart = pFioDataSet[newIdx].laaEnd = 0;
                #if (TRIM_UNALIGN_ENABLE == TRUE)
                newIdx++;
                #endif
            }

            newLba = pNvmeDataSet[currIdx].startingLba;
            newLen = pNvmeDataSet[currIdx].lengthInLogicalBlocks;
        }

        // if ((laaShift == 3) && ((newLba & laaMask) || ((newLba + newLen) & laaMask)))
        // {
        //     D_PRINTF("[TRIM] F[%d]LAA|%x%x Len|%x%x not align 4k\n", pNsInfo->LBAF, (U32)((newLba) >> 32), (U32)((newLba)), (U32)((newLen) >> 32), (U32)((newLen)));
        // }

        currIdx++;
    }

    pFioDataSet[newIdx].laaStart = ((newLba + laaMask) >> laaShift);
    pFioDataSet[newIdx].laaEnd   = ((newLba + newLen)  >> laaShift);
    #if (TRIM_UNALIGN_ENABLE == TRUE)
    if ((laaShift == 3) && ((newLba & laaMask) || ((newLba + newLen) & laaMask)))
    {
        pFioDataSet[newIdx].lbaStart = newLba;
        pFioDataSet[newIdx].lbaLen   = newLen;
        uatrim = TRUE;
        // D_PRINTF("[TRIM] UA Record[%d] lbaS.Len|%x%x.%x%x\n", newIdx, (U32)((newLba) >> 32), (U32)((newLba)), (U32)((newLen) >> 32), (U32)((newLen)));
    }
    else
    {
        pFioDataSet[newIdx].lbaStart = 0;
        pFioDataSet[newIdx].lbaLen   = 0;
    }
    #endif

    // D_PRINTF("Trim[%3d] E|%d S|%x%x N|%x%x newIdx|%d\n", pTrim->xferEntry.hostCmdId, entryCnt, (U32)((newLba) >> 32), (U32)((newLba)), (U32)((newLen) >> 32), (uint32_t)newLen, newIdx);
    if ((laaShift == 0) && (entryCnt == 1) && (newLen == 1))//4K trim
    {
        pTrim->xferEntry.ioTrim.trimBufAddr = (uint32_t)pFioDataSet[newIdx].laaStart;
        pTrim->xferEntry.rand4k = 1;
        return 1;
    }
    else
    {
        pTrim->xferEntry.rand4k = 0;
        pTrim->xferEntry.uatrim = (uatrim) ? TRUE : FALSE;
        if (TRIM_CHECK_VALID(pFioDataSet[newIdx].laaStart, pFioDataSet[newIdx].laaEnd))
        {
            newIdx++;
        }
        #if (TRIM_UNALIGN_ENABLE == TRUE)
        else
        {
            // D_PRINTF("[TRIM] UA CID:%d Record[%d] lbaS.Len|%x%x.%x%x\n", pTrim->xferEntry.hostCmdId, newIdx, (U32)((newLba) >> 32), (U32)((newLba)), (U32)((newLen) >> 32), (U32)((newLen)));
            pFioDataSet[newIdx].laaStart = pFioDataSet[newIdx].laaEnd = 0;
            newIdx++;
        }
        #endif
    }

    return newIdx;
}

#if (TRIM_UNALIGN_ENABLE == TRUE)
/// ============================= Trim ========================================
void BufferTrimProcUnalign(MsgRW_t *pMsg)
{
    // if (pMsg->xferEntry.ioTrim.entryCnt > 1)
    // {
    //     D_PRINTF("[TRIM] UA CID|%3d Ecnt|%d @@@\n", pMsg->xferEntry.hostCmdId, pMsg->xferEntry.ioTrim.entryCnt);
    // }
    //Proc unalign trim msg
    pMsg->xferEntry.opCode    = cBufferOpTrimMcod;
    pMsg->xferEntry.nb        = 0;
    pMsg->xferEntry.totalNlb  = pMsg->xferEntry.ioTrim.entryCnt;
    pMsg->trim.buffOfst       = 0;
    pMsg->trim.reserve_DW[0]  = 0;
    pMsg->trim.reserve_DW[1]  = 0;
    pMsg->trim.reserve_DW[2]  = 0;
    pMsg->xferEntry.dw[0]     = 0;
    pMsg->xferEntry.dw[1]     = 0;
    uint32_t lbaf_Idx = pMsg->xferEntry.dataFormat;
    if ((lbaf_Idx == cDeviceDataFormatHost512B) || (lbaf_Idx == cDeviceDataFormatHost4K))
    {
        pMsg->xferEntry.ioWt.stream = HOST_STREAM_ID_4K;
    }
    else if (lbaf_Idx == cDeviceDataFormatHost4KMeta8B)
    {
        pMsg->xferEntry.ioWt.stream = HOST_STREAM_ID_4K8;
    }
    else if ((lbaf_Idx == cDeviceDataFormatHost512BMeta8B) || (lbaf_Idx == cDeviceDataFormatHost4KMeta64B))
    {
        pMsg->xferEntry.ioWt.stream = HOST_STREAM_ID_4K64;
    }
}
#endif

uint32_t BufferTrimSendIpcc(MsgRW_t *pMsg)
{
    if (pMsg->error != cEcNoError)
    {
        // Error send complete to host
        uint64_t *pEntry;
        if ((pEntry = (void *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferHp_SqIoError], sizeof(uint64_t))) != NULL)
        {
            IpcIOMsg_t IoMsg = {0};
            IoMsg.xferEntry = pMsg->xferEntry;
            // D_PRINTF("Trim[%d]Err[%x]\n", pMsg->xferEntry.hostCmdId, pMsg->error);
            *pEntry = (((uint64_t)pMsg->error) << 32) | (((uint64_t)pMsg->xferEntry.opCode) << 16) | ((uint64_t)pMsg->xferEntry.hostCmdId);
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferHp_SqIoError], sizeof(uint64_t));
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
        }
        else
        {
            BufferMsg_PushTail(BMSG_POOL_WAIT_IPCC, (BufferMsg_t *)pMsg);
            return cEcError;
        }
    }
    else
    {
        // Issue trim to LUT
        IpcTrimCmd_t *pEntry;
        if ((pEntry = (void *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t))) != NULL)
        {
            pEntry->dw[0] = BUFF2LUT_TRIM_DW0(cLutOpTrim, pMsg->xferEntry.hostCmdId, pMsg->xferEntry.rand4k, pMsg->xferEntry.ioTrim.wunc, pMsg->xferEntry.uatrim, pMsg->xferEntry.nsId, 0);
            pEntry->dw[1] = BUFF2LUT_TRIM_DW1(pMsg->xferEntry.ioTrim.trimBufAddr);
            pEntry->dw[2] = BUFF2LUT_TRIM_DW2(pMsg->xferEntry.ioTrim.entryCnt);
            pEntry->dw[3] = 0;
            // D_PRINTF("Trim[%d]R4k[%d]Buf[%x]E[%d]\n", pMsg->xferEntry.hostCmdId, pMsgxferEntry.rand4k, pMsg->xferEntry.ioTrim.trimBufAddr, pMsg->xferEntry.ioTrim.entryCnt);
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t));

            #if (TRIM_UNALIGN_ENABLE == TRUE)
            if ((pMsg->xferEntry.rand4k == 1) || (pMsg->xferEntry.uatrim == FALSE))
            {
                BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
            }
            else
            {
                gUATrimCnt ++;
                BufferTrimProcUnalign(pMsg);
                BufferMsg_PushTail(BMSG_POOL_WAIT_UATRIM, (BufferMsg_t *)pMsg);
            }
            #else
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
            #endif
        }
        else
        {
            BufferMsg_PushTail(BMSG_POOL_WAIT_IPCC, (BufferMsg_t *)pMsg);
            return cEcError;
        }
    }
    return cEcNoError;
}
void BufferTrimXferDone(MsgRW_t *pMsg)
{
    void *pEntry = NULL;
    uint8_t *pRange;
    uint8_t *pTrim;

    pRange = pTrim = (uint8_t *)pMsg->xferEntry.ioTrim.trimBufAddr;
    pRange += pMsg->trim.buffOfst;
    pMsg->xferEntry.ioTrim.entryCnt = NvmeDataSetParsebuf(pRange, pTrim, pMsg);
    // pMsg->xferEntry.ioTrim.entryCnt = 0;
    pMsg->xferEntry.ioTrim.reqCnt = 0;
    pMsg->xferEntry.ioTrim.wunc = 0;
    pMsg->xferEntry.opCode = cLutOpTrim;
    BufferTrimSendIpcc(pMsg);
}

static inline void Buffer_ProcXferDone(void)
{
    BEGIN_BUFF_PERF_COUNTER();
    uint32_t fioMaxCnt;
    uint32_t gcActive = gGcActInfo.activate;
    uint32_t msbEnable = gFtlMsbEnable;

    fioMaxCnt = FIO_INTER_RSVD_CNT;

    HalFwAvailBufAddr_t fwiaBufferInfo = {0};
    uint32_t cmdDwSize, cnt = 0;
    cmdDwSize = HalNvme_FwiaPopCqEntries(gFwiaBufferFwllCqMgr, &fwiaBufferInfo, gBufferXferCnt * DTD_CMD_SIZE);

    if (cmdDwSize)
    {
        NvmeFwiaCqCcDtdEntry_t *pCmdInfo = (NvmeFwiaCqCcDtdEntry_t *)fwiaBufferInfo.pBufAddr0;
        uint32_t loop, cmdCnt;

        loop = cmdCnt = cmdDwSize / DTD_CMD_SIZE;
        while (loop--)
        {
            uint32_t xferCid = pCmdInfo->cmdIdx;
            MsgRW_t* pMsg = (MsgRW_t*)GET_MSG_PTR_FROM_IDX(gXferID2MsgID[xferCid]);
            uint32_t errFlag = ((gNvmeErrorCode[xferCid].b.ERROR_CODE == 0x85) || (pMsg->xferEntry.ioWt.abortCMD)) ? TRUE : FALSE; // cDatmWeE2eDppAesErrors

            // ASSERT(gXferID2MsgID[xferCid] != BMSG_INVALID_INDEX);
            // ASSERT(gXferID2MsgID[xferCid] < NUMBER_OF_HW_IO_CMD);
            ASSERT(pMsg->xferEntry.hostCmdId == xferCid);
            gXferID2MsgID[xferCid] = BMSG_INVALID_INDEX;

            SET_MSG_STEP(pMsg, BMSG_STEP_XFER_DONE);

            if (pMsg->xferEntry.opCode != cBufferOpTrim)
            {
                uint32_t flushBmp = pMsg->wr.flushBmp, wdrCnt, rand4k = pMsg->xferEntry.rand4k;
                // if (flushBmp) D_PRINTF("CID|%3d XferDDDD F.wdr.buf|%X.%d[%d][%d][%d][%d]\n", pMsg->xferEntry.hostCmdId, pMsg->wr.flushBmp, pMsg->wr.wdrCnt, pMsg->wr.bufIdx[0], pMsg->wr.bufIdx[1], pMsg->wr.bufIdx[2], pMsg->wr.bufIdx[3]);

                if (rand4k)
                {
                    uint32_t bufIdx = pMsg->wr.bufIdx[0];
                    gWrBufInfo[bufIdx].infRCnt--;
                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d D\n", bufIdx));
                }
                else
                {
                    wdrCnt   = pMsg->wr.wdrCnt;
                    for (uint8_t idx = 0; idx < wdrCnt; idx++)
                    {
                        uint32_t bufIdx = pMsg->wr.bufIdx[idx];
                        gWrBufInfo[bufIdx].infRCnt--;
                        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d \n", bufIdx));
                    }
                }

                while (flushBmp)
                {
                    uint32_t idx = GET_FIRST_ACT_BIT_FROM_BMP(flushBmp);

                    uint32_t bufIdx = pMsg->wr.bufIdx[idx];

                    #if (WRITE_PERFORMANCE_MONITOR)
                    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (fioMaxCnt)) gWP9cnt++;
                    #endif

                    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > (fioMaxCnt)) &&
                        (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_FIO_JOB] == 0) &&
                        (gWrBufInfo[bufIdx].infRCnt == 0))
                    {
                        Pba_t *pba = NULL;
                        uint32_t pu, stream = pMsg->xferEntry.ioWt.stream;;

                        pba = PBABUF(xferCid, idx);
                        pu = pba->puIdx;

                        Buffer_ProcForceFlush(pba->paaL, pu, bufIdx, stream);

                        if (errFlag)
                        {
                            SRU_NODE_AFTER_FORMAT(pba->paaL.ru) = TRUE;
                            D_PRINTF("[BUFF] errFlag ru|%0x4x \n", pba->paaL.ru);
                            #if 0
                            if (pMsg->xferEntry.rand4k)
                            {
                                PlmtCtrl_UpdateVac(pba->paaL.ru, 0, 1);
                            }
                            else
                            {
                                #if (VPINFO_ENABLE == TRUE)
                                PlacementMgr_t* plmtMgr;
                                uint32_t        plmtID, plmPU, vpInfo, vpCnt, puSize;

                                plmtID  = PLMTID(CURR_PLMT_PU_ID, pMsg->xferEntry.ioWt.stream);
                                plmtMgr = &PLMTMGR(plmtID);
                                plmPU   = plmtMgr->puIdx;

                                vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmPU);
                                vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
                                puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
                                #else
                                uint32_t puSize = MAX_AU_CNT_PER_WL;
                                #endif

                                PlmtCtrl_UpdateVac(pba->paaL.ru, 0, (puSize - pMsg->wr.bufOfst));
                                pMsg->wr.leftCnt -= (puSize - pMsg->wr.bufOfst);

                                if (idx == 0) pMsg->wr.bufOfst = 0;
                            }
                            #endif
                        }

                        BIT_CLR(pMsg->wr.flushBmp, BIT(idx));
                        pMsg->wr.bufIdx[idx] = BUF_NULL_START;
                    }
                    else
                        break;
                    BIT_CLR(flushBmp, BIT(idx));
                }

            #if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
                if (pMsg->chunkInfo.multiChunk)
                {
                #if (BE_WRITE_DONE_EN == ENABLE)
                    TransferDataDoneHandleMultiChunk(xferCid, pMsg, FALSE);
                #else
                    TransferDataDoneHandleMultiChunk(xferCid, pMsg, TRUE);
                #endif
                }
            #endif

                if (errFlag)
                {
                    if (pMsg->wr.leftCnt)
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t*)pMsg);
                        SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_FIO);
                    }
                    else
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t*)pMsg);
                        SET_MSG_STEP(pMsg, BMSG_STEP_WAIT_SEND_CQ);
                    }
                }
                else
                {
                    #if (RMW_ENABLE)
                    if (pMsg->wr.dmaCnt != 0)
                    {
                        BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pMsg);
                    }
                    else
                    #endif
                    {
                        Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M|%d UPD\n", pMsg->xferEntry.hostCmdId));
                        Buffer_L2pUpdateIpc(pMsg, msbEnable);
                    }
                }

                pMsg->xferEntry.ioWt.wXferWait = FALSE;
            }
            else
            {
                gCmdID2MsgID[xferCid] = BMSG_INVALID_INDEX;

                BufferTrimXferDone(pMsg);
            }
            HALLNVME_FWIA_NEXT_ENTRY(fwiaBufferInfo, NvmeFwiaCqCcDtdEntry_t, pCmdInfo, DTD_CMD_SIZE);
        }

        if (gBufferXferCnt >= cmdCnt)
            gBufferXferCnt -= cmdCnt;
        else
        {
            Debug_Log(cLogCommon, cLogError, ("Error XferCnt|%d DoneCnt|%d\n", gBufferXferCnt, cmdCnt));
            ASSERT(0);
        }
        HalNvme_FwiaUpdateCqReadPointer(gFwiaBufferFwllCqMgr, cmdCnt);
    }
    STAGE_BUFF_PERF_COUNTER(cBc_XferDone);
}

#if (ENABLE_GC == TRUE)
static inline void Buffer_ProcGc(void)
{
    BEGIN_BUFF_PERF_COUNTER();
    BEGIN_GC_PERF_COUNTER_MAIN();

    //Issue update l2p after gc write done
    BEGIN_GC_PERF_COUNTER();
    GC_ProcL2pUpdIssue();
    STAGE_GC_PERF_COUNTER(cGc_ProcL2pIssue);

    //Fetch update l2p dome ipcc msg from LUT
    BEGIN_GC_PERF_COUNTER();
    GC_ProcL2pUpdDone();
    STAGE_GC_PERF_COUNTER(cGc_ProcL2pDone);

    //GC Entrance Function
    GC_Main();
    STAGE_BUFF_PERF_COUNTER(cBc_ProcGc);
}
#endif

static inline void Buffer_CheckCoreIdle(void)
{
    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM)
    {
        if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] == BUFMSG_CNT)
        {
            if (gIdleFlag)
            {
                if ((!gGcActInfo.activate) || \
                    ((GC_CHK_ACT()) && (GC_CheckQos(QOS_GC_CHECK) == FALSE)))
                {
                    if (gBufferCount[cBuffUpdateVac] == 0)
                    {
                        gIdleCount++;
                        return;
                    }
                }
            }
            else
            {
                gIdleFlag = TRUE;
            }
        }
    }

    if (gIdleCount) gIdleCount = 0;
    if (smIdlePwrDnRdy[_CPU_FUNC_]) smIdlePwrDnRdy[_CPU_FUNC_] = false;
}

//-----------------------------------------------------------------------------
/**
    Buffer - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void Buffer_ServiceLoop(void)
{
    // TimerTick_t tick = HalTimer_ReadGlobalTimerTick();
    #if (PLP_SERVICE_LOOP_TEST)
    TimerTick_t plpTick;
    #endif
    //wait until IPCC is enabled
    if (!HalIpcc_IsEnabled())
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("IPC NotRdy\n"));
        while (!HalIpcc_IsEnabled());
    }

    uint32_t loopCnt = 0;

    Debug_Log(cLogMediaBuffer, cLogInfo, ("[BUFF] ServiceLoop\n"));
    SET_INIT_BMP(cInitBmpBuffSrvLoop);

    pServiceCnt = BUFF_SERVICE_IO_PER_LOOP;
    #if (PLP_SERVICE_LOOP_TEST)
    plpTick  = HalTimer_ReadGlobalTimerTick();
    gPlpLoop = TRUE;
    #endif
    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);

        if (smDebugFeature.bootFinishBitMap == ALL_CPU_BOOT_FINISH)
        {
            D_PRINTF("[BUF] smPorPerf|%d \n", (uint32_t)(HalTimer_GetElapsedTimeMsec(smPorPerf)) );
        }

    #endif
    while (TRUE)
    {
        BEGIN_BUFF_PERF_COUNTER_MAIN();
        #if (_PLP_ != PLP_NONE)
        //if (PLP_GET_STATUS(_CPU_FUNC_) == PLP_DISCHARGE)
        if (gPlpIrq)
        {
            SharedVarApi_ThermalThrottlingDisable(TRUE);
            Buffer_ServiceLoopPLP();
            #if (PLP_SERVICE_LOOP_TEST)
            plpTick = HalTimer_ReadGlobalTimerTick();
            #endif
        }
        #endif
        #if (FTL_SPOR_DEBUG == TRUE)
        FtlSpor_SporProc();
        #endif
        //fe core relative
        BufferCore_HandleFEIpcMsg();

        Buffer_ProcFEMsg();
        //be core relative
        #if(RAM_DRIVE == FALSE)
        Buffer_ProcMediaDone();

        Buffer_ProcMediaReq();

        FTL_ProcBufferTaaReq();
        #endif

        //internal relative
        Buffer_ProcXferDone();
        Buffer_ProcPendingIoMsg();

        #if (XOR_CQ_ENABLE_CPU == TRUE)
        if (XOR_CQ_ACT)
        {
            BEGIN_BUFF_PERF_COUNTER();
            if (++loopCnt == 32)
            {
                HalXor_UpdateJobStatus(pXorQueueMgr);
                loopCnt = 0;
            }
            STAGE_BUFF_PERF_COUNTER(cBc_XorComplete);
        }
        #endif

        #if (ENABLE_GC == TRUE)
        Buffer_ProcGc();
        #endif

        #if (PLP_SERVICE_LOOP_TEST)
        if ((gShutDownEvent == FALSE) && ((gGcProgErrorPlpTest) || (HalTimer_GetElapsedTimeMsec(plpTick) > 30000 && gPlpLoop && (smStopFakePlp == FALSE)))) // every 30sec
        {
            D_PRINTF("FK|%05x\n", fakePlpCnt++);
            uint32_t cpuId = HalCpu_GetClusterId() * 4 + HalCpu_GetCoreId();
            PLP_SET_STATUS(cpuId, PLP_DISCHARGE);
            gPlpIrq = TRUE;
            smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
            gGcProgErrorPlpTest = FALSE;
        }
        #endif

        // Need to optimize (Milton)
        #if (WORKLOADLOG_ENABLE == TRUE)
        if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_WORKLOADLOG])
        {
            BufferMsg_t* pMsg = BufferMsg_PopHead(BMSG_POOL_WAIT_WORKLOADLOG);
            Buffer_WorkLoadLog(pMsg);
        }
        #endif

        STAGE_BUFF_PERF_COUNTER_MAIN();

#if SUPPORT_POWER_DOWN
        Buffer_CheckCoreIdle();
        if(gIdleCount > IDLE_COUNT_TO_POWERDOWN)
        {
            PowerDown_CoreIdleEntry();
            gIdleCount = 0;
        }
#endif
    }
}

// SPOR Rebuild Related Code
#if (PLP_SERVICE_TEST)
DRAM_CODE static void Buffer_PlpProcBeReq(FioReq_t* pReq)
{
    // Send FIO to BE Directly
    void*      pEntry;
    uint32_t   dataSize = sizeof(FioReqHeader_t) + sizeof(FioReqSq_t);
    uint8_t    localQID;
    bool       success  = FALSE;

    localQID = cBufferB0_SqIoCmd + BE_CORE_ID(pReq->reqHdr.die);

    do
    {
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL)
        {
            MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
            HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
            gMediaReqCnt[(localQID - cBufferB0_SqIoCmd)]++;
            success = TRUE;
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if (pReq->sq.css == BUFF2BE_RAIDXOR || pReq->sq.css == BUFF2BE_RAIDDATAOUT)
            {
                gPlpRaidIssue++;
            }
            #endif
        }
        else
        {
            Debug_Log(cLogSpor, cLogDebug, ("[BUFFER] No Free IPCC to BE\n"));
            Buffer_ProcMediaDone();
        }
    }while(!success);
}

DRAM_CODE static void Buffer_ReadPage(uint32_t plpBlk, uint32_t die, uint8_t plane, uint32_t page, uint64_t bufferAddress, uint32_t auxAddress, bool aux, uint8_t stream)
{
    FioReq_t* pReq;
    Paa_t     paa;
    uint16_t  paaIdx, startPlane, planeCount, sRu;

    pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    paa.all = 0;
    pReq->pMsgHost        = NULL;
    pReq->reqHdr.op       = cReqMediaReadSlc;
    pReq->sq.css          = BUFF2BE_SPOR_R;
    pReq->sq.flag         = FIO_F_NO_MKERR;
    //pReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)];
    pReq->reqHdr.readFlowCtrl = cXferFwll;

    #if (METADATA_FUNC_SUPPORT == TRUE)
    if (stream != BYTE_MASK)
    {
        if (stream == GC_STREAM_ID_CLOSE)
        {
            #if (CHECK_VALID_STREAM)
            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
            #endif
            pReq->reqHdr.auFmt  = gStreamAuFmt[gGcCloseRuStream];
        }
        else
        {
            #if (CHECK_VALID_STREAM)
            if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
            else {ASSERT(stream < NORMAL_STREAM_COUNT);}
            #endif
            pReq->reqHdr.auFmt  = (stream != GC_STREAM_ID) ? gStreamAuFmt[stream] : gStreamAuFmt[gGcOpenRuStream];
        }
    }
    else
    {
        pReq->reqHdr.auFmt  = cMediaAuFmtE2e512BAux;
    }

    #else
    pReq->reqHdr.auFmt      = cMediaAuFmtE2e512BAux;
    #endif

    pReq->reqHdr.die      = MINIRU_TO_DIE(plpBlk, die);
    // pReq->lutSq.bufAddr   = (addr >> SSD_ADDR_SHIFT);
    pReq->sq.bufAddr      = bufferAddress >> SSD_ADDR_SHIFT;
    pReq->reqHdr.cpuId    = _CPU_FUNC_;
    if (aux)
    {
        pReq->sq.flag    |= FIO_F_AUX;
        pReq->sq.auxAddr  = ((uint32_t)auxAddress);
    }
    else
    {
        pReq->sq.auxAddr  = ((uint32_t)gP2LAuxBufAddr);
    }


    paaIdx = 0;
    startPlane = plane;
    planeCount = startPlane + 1; // Single plane
    sRu       = MINIRU_TO_SRU(plpBlk);
    pReq->sRu = sRu;
    paa.b.lun = DIE_TO_LN(pReq->reqHdr.die);
    paa.b.ce  = DIE_TO_CE(pReq->reqHdr.die);
    paa.b.ch  = DIE_TO_CH(pReq->reqHdr.die);
    paa.b.page= page;
    for (uint8_t pl = startPlane; pl < planeCount; pl++)
    {
        paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pReq->reqHdr.die, sRu, pl)];
        paa.b.plane = pl;
        //gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid) + paaIdx] = paa;
        paaIdx++;

        Debug_Log(cLogSpor, cLogDebug, ("[SPOR] F SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d PG|%3d Pl|%1d B|%4X\n",
            sRu, pReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block));
    }
    pReq->sq.paaAddr = paa.all;
    pReq->sq.paaCnt = paaIdx * gNfInfo.numFrag;
    Buffer_PlpProcBeReq(pReq);
}

DRAM_CODE static Paa_t Buffer_ReadFromNand(Paa_t paa, uint32_t plpBlk, uint64_t bufferAddress, uint32_t auxAddress, uint32_t auCnt, bool aux, uint8_t stream)
{
    Paa_t    paaChkbadBlock;
    uint64_t buffer;
    uint32_t auxAddr;
    uint8_t  phyDie, logDie, readCnt, plane;
    uint32_t Format_size;
    // phyDie = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    // logDie = phyDie - ((plpBlk % SRU_PER_MINI_CNT) * MINISRU_PER_DIE);
    logDie = LEH_TO_DIE(paa.b.lun, paa.b.ce, paa.b.ch);
    plane  = paa.b.plane;
    readCnt = 0;
    Debug_Log(cLogSpor, cLogDebug, ("[SPOR] Start read from Paa|%x AuCnt|%x\n", paa, auCnt));

    do
    {
        while (!gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            Debug_Log(cLogSpor, cLogDebug, ("[F] No Free Fio\n"));
            Buffer_ProcMediaDone();
        }
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if (logDie != gSlcBadBlk[plpBlk].raidPu)
        #endif
        {
            // Paa Info
            paaChkbadBlock.all     = 0;
            paaChkbadBlock.b.lun   = DIE_TO_LN(logDie);
            paaChkbadBlock.b.ce    = DIE_TO_CE(logDie);
            paaChkbadBlock.b.ch    = DIE_TO_CH(logDie);
            paaChkbadBlock.b.plane = plane;
            paaChkbadBlock.b.page  = paa.b.page;
            paaChkbadBlock.b.block = plpBlk;

            if (!FTL_ChkBadBlock(paaChkbadBlock))
            {
                #if (METADATA_FUNC_SUPPORT == TRUE)
                if (stream != BYTE_MASK)
                {
                    if (stream == GC_STREAM_ID_CLOSE)
                    {
                        #if (CHECK_VALID_STREAM)
                        ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
                        #endif
                        Format_size = gStreamSsdSize[gGcCloseRuStream];
                    }
                    else
                    {
                        #if (CHECK_VALID_STREAM)
                        if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
                        else {ASSERT(stream < NORMAL_STREAM_COUNT);}
                        #endif
                        Format_size = (stream == GC_STREAM_ID) ? gStreamSsdSize[gGcOpenRuStream] : gStreamSsdSize[stream];
                    }
                    buffer  = bufferAddress + (readCnt * gNfInfo.numFrag * Format_size);
                }
                else
                {
                    buffer = bufferAddress + (readCnt * gNfInfo.numFrag * gNfInfo.sizeFrag);
                }
                #else
                buffer  = bufferAddress + (readCnt * gNfInfo.numFrag * gNfInfo.sizeFrag);
                #endif
                auxAddr = auxAddress + (readCnt * gNfInfo.numFrag * sizeof(Aux_t));
                Buffer_ReadPage(plpBlk, logDie, plane, paa.b.page, buffer, auxAddr, aux, stream);
                if(++plane == gNfInfo.numPlane)
                {
                    plane = 0;
                    if (++logDie == gSlcBadBlk[plpBlk].raidPu)
                    {
                        logDie = 0;
                        paa.b.page++;
                    }
                }
                paa.b.lun     = DIE_TO_LN(logDie);
                paa.b.ce      = DIE_TO_CE(logDie);
                paa.b.ch      = DIE_TO_CH(logDie);
                readCnt++;
                auCnt -= gNfInfo.numFrag; // single plane in SLC
            }
            else
            {
                if (++logDie == gSlcBadBlk[plpBlk].raidPu)
                {
                    logDie = 0;
                    paa.b.page++;
                }
            }
        }
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        else
        {
            if (++logDie == gSlcBadBlk[plpBlk].raidPu)
            {
                logDie = 0;
                paa.b.page++;
            }
        }
        #endif
    }while (auCnt);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    while ((!Buffer_CheckMediaDone()) || gPlpRaidIssue || gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] || gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY])
    #else
    while (!Buffer_CheckMediaDone())
    #endif
    {
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SLC_RAID_RECOVERY] && gPlpRaidIssue == 0) // Recovery RAID, QD 1
        {
            Buffer_SporRaidRecovery(stream);
        }

        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_RAID_RECOVERY]) // Send FIO to BE
        {
            FioReq_t* pRaidFioReq;
            pRaidFioReq = FIO_PopReqHead(FIO_REQ_POOL_SPOR_RAID_RECOVERY);
            Buffer_PlpProcBeReq(pRaidFioReq);
        }
        #endif
        Buffer_ProcMediaDone();
    }
    return paa;
}

DRAM_CODE static void Buffer_DumpBuffer(uint32_t buffer, uint32_t auCnt)
{
    uint32_t auSize;
    auSize = gNfInfo.sizeFrag;

    if(auCnt==0)return;
    do
    {
        // Debug_DumpMemU32CrossAu(buffer, auSize, 16);
        Debug_DumpMemU32((uint32_t)buffer, 4096);
        buffer += auSize; ///< TODO: Need to revisit
        D_PRINTF("[next adu]==========================================================================\n");
    }
    while (--auCnt);
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
DRAM_CODE static void Buffer_SporRaidStatusRebuild(void)
{
    uint8_t idx, raidIdx, jobCnt, pool, cnt;
    uint8_t reqCnt[RAID_REQ_POOL_COUNT] = {0};
    RaidReq_t* pRaidReq;

    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        //ASSERT(idx<87);
        gRaidReqBuf[idx].wlIdx           = SYSINFO->d.MiscData.d.raidInfo[idx].wlIdx;
        gRaidReqBuf[idx].sRuIdx          = SYSINFO->d.MiscData.d.raidInfo[idx].sRuIdx;
        gRaidReqBuf[idx].raidGroup       = SYSINFO->d.MiscData.d.raidInfo[idx].raidGroup;
        gRaidReqBuf[idx].reqDoneCnt      = SYSINFO->d.MiscData.d.raidInfo[idx].reqDoneCnt;
        if(SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx == MASK(6))
        {
            gRaidReqBuf[idx].next        = NULL;
        }
        else
        {
            gRaidReqBuf[idx].next        = &gRaidReqBuf[SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx];
        }

        reqCnt[SYSINFO->d.MiscData.d.raidInfo[idx].pool]++;
        if(SYSINFO->d.MiscData.d.raidInfo[idx].poolIdx == 0)// head
        {
            gRaidReqInfo->head[SYSINFO->d.MiscData.d.raidInfo[idx].pool] = &gRaidReqBuf[idx];
        }
    }
    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        gRaidReqInfo->reqCnt[pool] = jobCnt = reqCnt[pool];
        pRaidReq = gRaidReqInfo->head[pool];
        while((pRaidReq!=NULL) && (--jobCnt))
        {
            pRaidReq = pRaidReq->next;
        }
        gRaidReqInfo->tail[pool] = pRaidReq;
    }
    // MEM_COPY((void*)gParityPu, (void*)(&SYSINFO->d.MiscData.d.raidPu[0]), sizeof(uint16_t) * MAX_RU_CNT_PER_PU);

    // debug log
    for(idx=0; idx<RAID_MAX_REQ_NUM; idx++)
    {
        Debug_Log(cLogSpor, cLogInfo,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x Pool|%02x poolIdx|%02x\n",
        idx, SYSINFO->d.MiscData.d.raidInfo[idx].wlIdx, SYSINFO->d.MiscData.d.raidInfo[idx].sRuIdx,
        SYSINFO->d.MiscData.d.raidInfo[idx].raidGroup, SYSINFO->d.MiscData.d.raidInfo[idx].reqDoneCnt,
        SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx, SYSINFO->d.MiscData.d.raidInfo[idx].pool,
        SYSINFO->d.MiscData.d.raidInfo[idx].poolIdx));
        Debug_Log(cLogSpor, cLogInfo,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
        idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx,
        gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
        gRaidReqBuf[idx].next->raidGroup));
    }
    for(pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
    {
        Debug_Log(cLogSpor, cLogInfo,("[BUFF] pool[%02x] head|%04x tail|%04x Cnt|%02x\n",
        pool, gRaidReqInfo->head[pool]->raidGroup, gRaidReqInfo->tail[pool]->raidGroup,
        gRaidReqInfo->reqCnt[pool]));
    }
}

DRAM_CODE static void Buffer_SporRaidStatusRebuild_V2(void)
{
    PlacementMgr_t* plmtMgr;
    PaaL_t          paaL;
    uint32_t emptyBMP[PU_BMP_SIZE_WL];
    uint32_t plmtID, page;
    uint16_t ofst, puId, maxPu, headSRu, headRu, lastWl, wl;
    uint16_t wlSeq[(PU_BMP_SIZE_WL / PU_BMP_SIZE_1WL)];
    uint8_t  stream, maxWl, wlIdx;
    bool     NM;

    maxWl   = PU_BMP_SIZE_WL / PU_BMP_SIZE_1WL;
    maxPu   = 256; //16T
    NM      = TRUE;

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);

        // if (IS_CUR_PLMT_NEW(plmtID))
        // {
        //     continue;
        // }

        plmtMgr    = &PLMTMGR(plmtID);
        headSRu    = plmtMgr->paaL.ru;
        headRu     = headSRu;
        Debug_Log(cLogSpor, cLogInfo, ("[RB  ] RAID RB Stream|%02x lastPu|%02x ofst|%02x page|%04x ru|%03x sRu|%03x\n",
        stream, plmtMgr->puIdx, plmtMgr->paaL.ofst, plmtMgr->paaL.page, headRu, headSRu));

        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = stream;
        traceLog.dw[1] = plmtMgr->puIdx;
        traceLog.dw[2] = plmtMgr->paaL.ofst;
        traceLog.dw[3] = plmtMgr->paaL.page;
        traceLog.dw[4] = headRu;
        TRACELOG_RECORD_INFO(cTrBuffPlpRaidRBHead, &traceLog, sizeof(uint32_t) * 5);
        #endif

        lastWl = Buffer_BuildBMap(SRU_PU_ID, plmtID, emptyBMP, stream, TRUE);
        wl    = lastWl;
        wlIdx = maxWl;
        while (wlIdx-- != 0)
        {
            wlSeq[wlIdx] = wl;
            wl = (wl == 0) ? (gNfInfo.numWl - 1) : (wl - 1);
            // D_PRINTF("wlIdx|%x wl|%x\n", wlIdx, wlSeq[wlIdx]);
        }
        for (wlIdx = 0; wlIdx < maxWl; wlIdx++)
        {
            bool popRaid;
            popRaid = FALSE;
            wl = wlSeq[wlIdx];
            for (uint16_t pu = 0; pu < gNfInfo.numDie; pu+=32)
            {
                if (GET_EMPTY_BMP(wlIdx, pu) == 0 && (((wlIdx == maxWl - 1) && (IS_CUR_PLMT_NEW(plmtID))) || (wlIdx != maxWl - 1))) continue;
                else
                {
                    popRaid = TRUE;
                    break;
                }
            }

            if (popRaid) // pop raidGroup
            {
                Debug_Log(cLogSpor, cLogInfo, ("wlIdx|%x popRaid|%x\n", wlIdx, popRaid));
                uint16_t reqDoneCnt;
                uint16_t sRuIdx;
                uint16_t ru, lastDie, raidDie;
                bool     fullPlane = FALSE;
                reqDoneCnt = 0;
                sRuIdx     = WORD_MASK;
                lastDie    = ((wlIdx == maxWl - 1) && (!IS_CUR_PLMT_NEW(plmtID))) ? plmtMgr->puIdx : gNfInfo.numDie;
                for (uint16_t pu = 0; pu < lastDie; pu++)
                {
                    if (GET_BIT(GET_EMPTY_BMP(wlIdx, pu), (pu % 32)) == 0)
                    {
                        // D_PRINTF("pu|%x Flush Done\n", pu);
                        reqDoneCnt++;
                    }
                    else
                    {
                        ofst = (maxPu * stream) + pu;
                        paaL.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
                        Debug_Log(cLogSpor, cLogInfo, ("pu|%x paaL|%08x\n", pu, paaL.all32));
                        #if (PLP_TRACELOG)
                        TracelogPlpCommon_t traceLog = {0};
                        traceLog.dw[0] = pu;
                        traceLog.dw[1] = paaL.all32;
                        TRACELOG_RECORD_INFO(cTrBuffPlpRaidpaaL, &traceLog, sizeof(uint32_t) * 2);
                        #endif
                        if (sRuIdx == WORD_MASK && paaL.all32 != DWORD_MASK)
                        {
                            page = wlSeq[wlIdx] * gNfInfo.numProgUnit;
                            ru = (page > plmtMgr->paaL.page || IS_CUR_PLMT_NEW(plmtID)) ? paaL.ru : plmtMgr->paaL.ru;
                            sRuIdx = ru;
                            Debug_Log(cLogSpor, cLogInfo, ("pu|%x ru|%x sru|%x\n", pu, ru, sRuIdx));
                            #if (PLP_TRACELOG)
                            TracelogPlpCommon_t traceLog = {0};
                            traceLog.dw[0] = pu;
                            traceLog.dw[1] = ru;
                            traceLog.dw[2] = sRuIdx;
                            TRACELOG_RECORD_INFO(cTrBuffPlpRaidpaaLStart, &traceLog, sizeof(uint32_t) * 3);
                            #endif
                        }
                    }
                }

                RaidReq_t* pRaidReq;
                pRaidReq = Raid_PopReqHead(RAID_REQ_POOL_FREE);
                pRaidReq->wlIdx      = wl;
                pRaidReq->sRuIdx     = (sRuIdx == WORD_MASK) ? plmtMgr->paaL.ru : sRuIdx;

                raidDie = RAID_DIE;

                #if (VPINFO_ENABLE)
                while (PU_RU_NODE_ST(raidDie, pRaidReq->sRuIdx) == RU_STATE_DEFECT || ((PU_RU_NODE_V_PLCNT(raidDie, pRaidReq->sRuIdx)) != MAX_PL_PER_RU))
                #else
                while (PU_RU_NODE_ST(raidDie, pRaidReq->sRuIdx) == RU_STATE_DEFECT)
                #endif
                {
                    raidDie++;
                }
                Debug_Log(cLogSpor, cLogInfo, ("[RAID] RD|%d\n", raidDie));
                // handle reqDoneCnt
                if (wlIdx != maxWl - 1 && reqDoneCnt) reqDoneCnt--; // sub parity pu
                else if ((wlIdx == maxWl - 1) && ((plmtMgr->puIdx >= raidDie) || (IS_CUR_PLMT_NEW(plmtID))))
                {
                    Debug_Log(cLogSpor, cLogInfo, ("Modify DoneCnt puIdx|%x RaidPu|%x\n", plmtMgr->puIdx, raidDie));
                    #if (PLP_TRACELOG)
                    TracelogPlpCommon_t traceLog = {0};
                    traceLog.dw[0] = plmtMgr->puIdx;
                    traceLog.dw[1] = raidDie;
                    TRACELOG_RECORD_INFO(cTrBuffPlpRaidDoneCnt, &traceLog, sizeof(uint32_t) * 2);
                    #endif
                    reqDoneCnt--;
                }

                if (wlIdx == (maxWl - 1) && (!IS_CUR_PLMT_NEW(plmtID)))
                {
                    uint16_t checkPu;

                    for (checkPu = plmtMgr->puIdx; checkPu < MAX_DIE_NUM; checkPu++)
                    {
                        if (PU_RU_NODE_ST(checkPu, pRaidReq->sRuIdx) == RU_STATE_DEFECT)
                        {
                            reqDoneCnt++;
                        }
                    }
                }

                // Handle full plane check
                #if (VPINFO_ENABLE)
                uint32_t sRuChkPlane;
                sRuChkPlane = (sRuIdx == WORD_MASK) ? plmtMgr->paaL.ru : sRuIdx;
                for (uint16_t pu = 0; pu < lastDie; pu++)
                {
                    if (pu == raidDie) continue;
                    if (GET_BIT(GET_EMPTY_BMP(wlIdx, pu), (pu % 32)) == 0)
                    {
                        if ((PU_RU_NODE_V_PLCNT(pu, sRuChkPlane)) == MAX_PL_PER_RU)
                        {
                            fullPlane = TRUE;
                            Debug_Log(cLogSpor, cLogInfo, ("[RAID] sru|%x full plane get\n", sRuChkPlane));
                            break;
                        }
                    }
                }
                if (fullPlane == FALSE)
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[RAID] sru|%x full plane no get\n"));
                }
                #endif

                #if (VPINFO_ENABLE)
                pRaidReq->fullPlane  = fullPlane;
                #endif
                pRaidReq->procDie    = raidDie;
                pRaidReq->ru         = pRaidReq->sRuIdx;
                pRaidReq->reqDoneCnt = reqDoneCnt; //0;

                Debug_Log(cLogSpor, cLogInfo,("[RB  ] Raidgroup[%04x] Cnt[%04x] wl[%04x] sRu[%04x] die[%04x]\n", pRaidReq->raidGroup, pRaidReq->reqDoneCnt, pRaidReq->wlIdx, pRaidReq->sRuIdx, RAID_DIE));
                #if (PLP_TRACELOG)
                Plp_TraceLogRecordPlpRaid(pRaidReq->raidGroup, pRaidReq->reqDoneCnt, pRaidReq->wlIdx, pRaidReq->sRuIdx);
                #endif
                Raid_PushReq(stream, pRaidReq);
            }
        }
    }
}

DRAM_CODE static void Buffer_RaidRebuild(void)
{
    Paa_t      paa;
    RaidReq_t* pHeadReq = NULL;
    uint32_t   bufferAddress, auxAddress, auCnt;
    uint16_t   invalidPuCnt = 0;
    uint8_t    reqIdx, raidReqCnt, stream = 0, streamOrigin, streamCnt = MAX_STREAM_NUM;

    // rebuild raid status first
    // Buffer_SporRaidStatusRebuild();
    Buffer_SporRaidStatusRebuild_V2();

    // read back raid parity
    if (gPlpStateInfo.areaRAID[GC_STREAM_ID_CLOSE].tag == PLP_TAG_RAID)
    {
        streamCnt = MAX_STREAM_NUM + PLP_GC_ACROSS_SRU_STREAM;
    }
    while(stream < streamCnt)
    {
        streamOrigin = (stream == GC_STREAM_ID_CLOSE) ? GC_STREAM_ID : stream;
        raidReqCnt = gRaidReqInfo->reqCnt[streamOrigin];
        auCnt      = gPlpStateInfo.areaRAID[stream].auCnt;
        paa        = gPlpStateInfo.areaRAID[stream].startPaa;
        for(reqIdx=0; reqIdx < raidReqCnt; reqIdx++)
        {
            pHeadReq = Raid_PopReqHead(streamOrigin);
            uint8_t curGcStream  = SRU_NODE_STRM(pHeadReq->sRuIdx);
            // Check GC across SRU
            if (stream == GC_STREAM_ID)
            {
                if (gGcOpenRuStream != curGcStream)
                {
                    if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = curGcStream;
                    ASSERT(gGcCloseRuStream == curGcStream);
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }
            else if (stream == GC_STREAM_ID_CLOSE)
            {
                if (gGcCloseRuStream != curGcStream)
                {
                    Raid_PushReq(streamOrigin, pHeadReq);
                    continue;
                }
            }
            invalidPuCnt = 0;
            for (uint16_t pu = 0; pu < PU_NUM_PER_SPU; pu++)
            {
                if (PU_RU_NODE_ST(pu, pHeadReq->sRuIdx) == RU_STATE_DEFECT)
                {
                    invalidPuCnt++;
                }
            }

            if(pHeadReq->reqDoneCnt != invalidPuCnt)
            {
                bufferAddress = ((uint32_t)gPlpRaidReadBuf + (pHeadReq->raidGroup * gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage));
                auxAddress    = ((uint32_t)gPlpRaidAuxBuf  + (pHeadReq->raidGroup * sizeof(Aux_t) * MAX_AU_CNT_PER_WL));
                MEM_CLR((void*)bufferAddress, gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage);

                paa = Buffer_ReadFromNand(paa, gPlpStateInfo.miniSru, (uint64_t)bufferAddress, auxAddress, TLC_VALID_ADU_PER_PL * MAX_PL_PER_RU, TRUE, stream);
                auCnt-= TLC_VALID_ADU_PER_PL * MAX_PL_PER_RU; // read 48 au (one TLC raidGroup)
                // Buffer_DumpBuffer(bufferAddress, TLC_VALID_ADU_PER_PL * MAX_PL_PER_RU);
            }
            Raid_PushReq(streamOrigin, pHeadReq);
        }
        ASSERT(auCnt==0);
        Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Read stream|%x raid done\n", stream));
        stream++;
    }

    // rebuild raid parity (Raid related code in PlmtCtrl)
    stream = 0;
    while(stream < streamCnt)
    {
        PlmtCtrl_PlpStreamRaidRecover(stream, BYTE_MASK);
        while(gPlpBufferMediaReqCnt)
        {
            PlmtCtrl_ProcMediaDone();
        }
        stream++;
    }
}

#if (LUT_RAID_ENABLE) /* OneBinOK */
DRAM_CODE static void Buffer_FtlRaidRebuild(bool isSpor) /* OneBinOK */
{
    Paa_t      paa;
    uint32_t   bufferAddress, auCnt, blk;
    // read back raid parity
    for (uint8_t pool = MINIRU_STATE_SS_LOG; pool < MINIRU_STATE_MAX; pool++)
    {
        if (smFtlRaidGroup[pool - MINIRU_STATE_POR] != BYTE_MASK)
        {
            if (isSpor)
            {
                auCnt = gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt;
                paa   = gPlpStateInfo.areaFTLP[pool - MINIRU_STATE_POR].startPaa;
                blk   = gPlpStateInfo.miniSru;
            }
            else
            {
                if ((pool == MINIRU_STATE_LAST_LOG) && (gShutDownType == cShutDownTypeBoth))
                {
                    auCnt = SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.auCnt;
                    paa   = SYSINFO->d.FtlData.d.lLogRaidInfo.areaFTLP.startPaa;
                    blk   = SYSINFO->d.FtlData.d.lLogRaidInfo.miniSru;
                }
                else
                {
                    auCnt = SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[pool - MINIRU_STATE_POR].auCnt;
                    paa   = SYSINFO->d.FtlData.d.porRaidInfo.areaFTLP[pool - MINIRU_STATE_POR].startPaa;
                    blk   = SYSINFO->d.FtlData.d.porRaidInfo.miniSru;
                }
                Debug_Log(cLogSpor, cLogInfo, ("[RAID] Set miniSru fo raid recovery|%d.%d pool|%d isSpor|%d\n", gPlpStateInfo.miniSru, blk, pool, isSpor));
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = gPlpStateInfo.miniSru;
                traceLog.dw[1] = blk;
                TRACELOG_RECORD_INFO(cTrBuffPlpFtlRaidSetSru, &traceLog, sizeof(uint32_t) * 2);
                #endif
                gPlpStateInfo.miniSru = blk;
            }

            ASSERT(auCnt != 0);
            ASSERT(paa.all != DWORD_MASK);
            bufferAddress = ((uint32_t)gPlpRaidReadBufSlc + ((smFtlRaidGroup[pool - MINIRU_STATE_POR] - RAID_REQ_NUM_TLC)* NAND_PLANES * gNfInfo.sizeFullPage));
            MEM_CLR((void*)bufferAddress, NAND_PLANES * gNfInfo.sizeFullPage);

            paa = Buffer_ReadFromNand(paa, blk, (uint64_t)bufferAddress, 0, ELS_VALID_ADU_PER_PL * MAX_PL_PER_RU, FALSE, BYTE_MASK);
            auCnt-= ELS_VALID_ADU_PER_PL * MAX_PL_PER_RU; // read 48 au (one TLC raidGroup)
            // Buffer_DumpBuffer(bufferAddress, TLC_VALID_ADU_PER_PL * MAX_PL_PER_RU);

            ASSERT(auCnt == 0);
            Debug_Log(cLogSpor, cLogDebug, ("[BUFF] Read stream|%x raid done\n", stream));
        }
    }

    // rebuild raid parity (Raid related code in PlmtCtrl)
    for (uint8_t pool = MINIRU_STATE_SS_LOG; pool < MINIRU_STATE_MAX; pool++)
    {
        if (smFtlRaidGroup[pool - MINIRU_STATE_POR] != BYTE_MASK)
        {
            PlmtCtrl_PlpStreamRaidRecover(BYTE_MASK, smFtlRaidGroup[pool - MINIRU_STATE_POR]);
            while(gPlpBufferMediaReqCnt)
            {
                PlmtCtrl_ProcMediaDone();
            }
        }
    }
}

DRAM_CODE static void Buffer_PorFtlRaidRebuild(void)
{
    gPlpStateInfo.plpLastRaidWl  = WORD_MASK;
    gPlpStateInfo.plpLastRaidDie = BYTE_MASK;
    Buffer_FtlRaidRebuild(FALSE);
}

DRAM_CODE static void Buffer_SporRaidRecovery(uint8_t stream)
{
    FioReq_t*   pReq;
    RaidReq_t*  pRaidReq;

    pReq = gFioReqInfo->head[FIO_REQ_POOL_SLC_RAID_RECOVERY];

    if (pReq->sq.readRaidGroup == RAID_RECOVERY_DONE)
    {
        D_PRINTF("RaidGroup|%x Wait Done\n", pReq->sq.readRaidGroup);
        return;
    }
    Raid_ProcIssueSlcRecovery(pReq, RAID_PLP, stream);

    if (pReq->sq.readRaidGroup != BYTE_MASK)
    {
        pRaidReq = (RaidReq_t*)&gRaidReqBuf[pReq->sq.readRaidGroup];
        if (pRaidReq->procDie == gRaidRecoverDieIssueMax[pReq->sq.readRaidGroup])
        {
            pReq->sq.readRaidGroup = RAID_RECOVERY_DONE;
            pRaidReq->procDie   = 0;
            // FIO_PopReqHead(FIO_REQ_POOL_SLC_RAID_RECOVERY);
        }
    }
}
#endif
#endif
DRAM_CODE static void Buffer_PrintBMP(uint32_t* emptyBMP, uint32_t plmtID, uint8_t stream)
{
    PlacementMgr_t* plmtMgr;
    plmtMgr = &PLMTMGR(plmtID);

    Debug_Log(cLogSpor, cLogInfo, ("plmtMgr stream|%x, puIdx|%x page|%x\n", stream, plmtMgr->puIdx, plmtMgr->paaL.page));
    for(uint8_t wl = 0; wl < PU_BMP_WL_CNT; wl++)
    {
        Debug_Log(cLogSpor, cLogInfo, ("wl|%01x|Pu", wl));
        for(uint16_t pu = 0; pu < 256; pu += 32)
        {
            D_PRINTF("|%02x|%x", pu, GET_EMPTY_BMP(wl, pu));
        }
        D_PRINTF("\n");
    }
}

DRAM_CODE static uint32_t Buffer_BuildBMap(uint16_t puId, uint32_t plmtID, uint32_t* emptyBMP, uint8_t stream, bool raid)
{
    PlacementMgr_t* plmtMgr;
    PaaL_t          paaL;
    bool            puIdxUpd = FALSE;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t*      pRaidReq = NULL;
    #endif
    uint32_t ofst, lastWl, goalWl, wl;
    uint16_t pu, maxPu, lastPu, page;
    uint8_t  deltaWl, totalWl, startIdx, maxWl, idx;
    uint16_t sRu, checkPu = 0, checkRu;

    plmtMgr = &PLMTMGR(plmtID);
    maxPu   = SI_MAX_PU_PER_RU;
    maxWl   = PU_BMP_SIZE_WL / PU_BMP_SIZE_1WL;
    lastWl = IS_CUR_PLMT_NEW(plmtID) ? (gNfInfo.numWl - 1) :  (plmtMgr->paaL.page / gNfInfo.numProgUnit); // last wl id
    lastPu = IS_CUR_PLMT_NEW(plmtID) ? 0 : plmtMgr->puIdx;
    if (stream == GC_STREAM_ID)
    {
        gPlpGcOfst = 0;
    }

    // build BMP
    MEM_CLR((void*)emptyBMP, sizeof(uint32_t) * PU_BMP_SIZE_WL);
    for (pu = 0; pu < gNfInfo.numDie; pu++)
    {
        ofst       = (maxPu * stream) + pu;
        paaL.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
        if (paaL.all32 != DWORD_MASK)
        {
            checkRu     = paaL.ru;
            sRu         = checkRu;
            wl          = paaL.page / gNfInfo.numProgUnit;
            deltaWl     = (wl > lastWl) ? (gNfInfo.numWl - wl + lastWl) : (lastWl - wl);
            totalWl     = (pu >= lastPu) ? deltaWl : (deltaWl + 1);
            if (IS_CUR_PLMT_NEW(plmtID) && (pu >= lastPu))
            {
                totalWl++;
            }
            if(totalWl > maxWl)
            {
                D_PRINTF("pu|%02x wl|%03x delta|%03x total|%03x lastwl|%03x\n", pu, wl, deltaWl, totalWl, lastWl);
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = pu;
                traceLog.dw[1] = wl;
                traceLog.dw[2] = deltaWl;
                traceLog.dw[3] = totalWl;
                traceLog.dw[4] = lastWl;
                TRACELOG_RECORD_INFO(cTrPlpBMPWlError, &traceLog, sizeof(uint32_t) * 5);
                #endif
                ASSERT(0);
            }

            if ((lastPu == 0 || pu >= lastPu) && (!IS_CUR_PLMT_NEW(plmtID))) goalWl = maxWl - 1;
            else                                                             goalWl = maxWl;
            startIdx = goalWl - totalWl;
            for (idx = startIdx; idx < goalWl; idx++)
            {
                if ((idx == maxWl - 1) && (pu == lastPu) && !IS_CUR_PLMT_NEW(plmtID))
                {
                    if (++wl == gNfInfo.numWl)
                    {
                        sRu = plmtMgr->paaL.ru;
                        wl  = 0;
                    }
                    continue;
                }

                checkRu = sRu;

                if (++wl == gNfInfo.numWl)
                {
                    sRu = plmtMgr->paaL.ru;
                    wl  = 0;
                }

                if (PU_RU_NODE_ST(pu, checkRu) != RU_STATE_DEFECT)
                {
                    BIT_SET(GET_EMPTY_BMP(idx, pu), BIT((pu % 32)));
                }
            }
        }
    }
    // if not for raid rebuild BMP
    if (!raid)
    {
        uint32_t streamChk, streamEnd;
        streamEnd = (stream == GC_STREAM_ID) ? GC_STREAM_ID_CLOSE : stream;
        for(streamChk = stream; streamChk <= streamEnd; streamChk++)
        {
            D_PRINTF("chk full p2l stream|%x\n", streamChk);
            // if there is full p2l data or info, find and mark
            // FtlFragPba4B_t pba = {0};
            Paa_t          pba = {0};
            uint16_t       die;
            uint8_t        cnt;

            // P2L data
            cnt = SYSINFO->d.MiscData.d.sporFullP2LDCnt[streamChk];
            while (cnt--)
            {
                pba.all = SYSINFO->d.MiscData.d.P2LDataPba[cnt + (streamChk * MAX_FULL_P2LD_CNT)];
                die = LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                wl  = (pba.b.page / gNfInfo.numProgUnit);
                deltaWl = (wl > lastWl) ? (gNfInfo.numWl - wl + lastWl) : (lastWl - wl);
                idx = (maxWl - 1) - deltaWl;
                BIT_CLR(GET_EMPTY_BMP(idx, die), BIT((die % 32)));
                D_PRINTF("[P2L ] Data idx|%01x pu|%02x\n", idx, die);
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = idx;
                traceLog.dw[1] = die;
                TRACELOG_RECORD_INFO(cTrBuffPlpBMPGetP2LD, &traceLog, sizeof(uint32_t) * 2);
                #endif
            }

            // P2L info
            cnt = SYSINFO->d.MiscData.d.sporFullP2LICnt[streamChk];
            while (cnt--)
            {
                pba.all = SYSINFO->d.MiscData.d.P2LInfoPba[streamChk];
                die = LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                wl  = (pba.b.page / gNfInfo.numProgUnit);
                deltaWl = (wl > lastWl) ? (gNfInfo.numWl - wl + lastWl) : (lastWl - wl);
                idx = (maxWl - 1) - deltaWl;
                BIT_CLR(GET_EMPTY_BMP(idx, die), BIT((die % 32)));
                D_PRINTF("[P2L ] Info idx|%01x pu|%02x\n", idx, die);
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = idx;
                traceLog.dw[1] = die;
                TRACELOG_RECORD_INFO(cTrBuffPlpBMPGetP2LI, &traceLog, sizeof(uint32_t) * 2);
                #endif
            }
        }
    }
    Buffer_PrintBMP(emptyBMP, plmtID, stream);
    #if (PLP_GC_PLMT_MOVE == TRUE)
    // move plmtMgr->puIdx
    if((!IS_CUR_PLMT_NEW(plmtID)) && (stream == GC_STREAM_ID) && (!raid) && (plmtMgr->puIdx != gBadDieInfo[stream].firstDataDie)) // full plp host data don't move
    {
        for(uint8_t i = maxWl; i > 0; i--)
        {
            idx = i - 1;
            for(uint16_t j = gNfInfo.numDie; j > 0; j--)
            {
                pu = j - 1;
                if(idx == maxWl - 1 && pu >= lastPu) continue;
                page = (lastWl - (maxWl - 1 - idx)) * gNfInfo.numProgUnit;
                // D_PRINTF("idx|%x pu|%x bit|%x page|%X\n", idx, pu, GET_BIT(GET_EMPTY_BMP(idx, pu), (pu % 32)), page);

                if(GET_BIT(GET_EMPTY_BMP(idx, pu), (pu % 32)) == 0)
                {
                    plmtMgr->puIdx     = pu + 1;
                    plmtMgr->paaL.page = page;
                    if((pu + 1) == gNfInfo.numDie) // move to next wl
                    {
                        plmtMgr->puIdx = 0;
                        plmtMgr->paaL.page += gNfInfo.numProgUnit;
                    }
                    puIdxUpd = TRUE;
                    break;
                }
                else
                {
                    BIT_CLR(GET_EMPTY_BMP(idx, pu), BIT((pu % 32)));
                    if (stream == GC_STREAM_ID)
                    {
                        gPlpGcOfst++;
                    }
                    ofst       = (maxPu * stream) + pu;
                    paaL.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
                    if((paaL.all32 != DWORD_MASK) && (paaL.page == page))
                    {
                        // D_PRINTF("mask pu|%x page|%x\n", pu, paaL.page);
                        SYSINFO->d.MiscData.d.sporPbaInfo[ofst] = DWORD_MASK;
                    }
                }
            }
            if(puIdxUpd) break;

            // release RAID Group
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            if (gRaidReqInfo->reqCnt[stream] > 1) // if only one, should not pop
            {
                pRaidReq = gRaidReqInfo->head[stream];
                if (pRaidReq == NULL) ASSERT(0);
                while (pRaidReq != NULL)
                {
                    D_PRINTF("[RAID] sRu.wl|%d.%d\n", pRaidReq->sRuIdx, pRaidReq->wlIdx);
                    #if (PLP_TRACELOG)
                    TracelogPlpCommon_t traceLog = {0};
                    traceLog.dw[0] = pRaidReq->sRuIdx;
                    traceLog.dw[1] = pRaidReq->wlIdx;
                    TRACELOG_RECORD_INFO(cTrBuffPlpBMPRaidRelease, &traceLog, sizeof(uint32_t) * 2);
                    #endif
                    if ((pRaidReq->sRuIdx == plmtMgr->paaL.ru) && (pRaidReq->wlIdx == lastWl - (maxWl - 1 - idx)))
                    {
                        uint8_t    cnt = gRaidReqInfo->reqCnt[stream];
                        RaidReq_t* pRaidReqTmp = NULL;
                        for (uint8_t raidCnt = 0; raidCnt < cnt; raidCnt++)
                        {
                            pRaidReqTmp = Raid_PopReqHead(stream);
                            if (pRaidReq != pRaidReqTmp)
                            {
                                Raid_PushReq(stream, &gRaidReqBuf[pRaidReqTmp->raidGroup]);
                            }
                        }
                        Raid_PushReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pRaidReq->raidGroup]);
                        break;
                    }
                    pRaidReq = pRaidReq->next;

                    if (pRaidReq == NULL)
                    {
                        D_PRINTF("[RAID] no RaidReq with sRu.wl|%d.%d\n", plmtMgr->paaL.ru, lastWl - (maxWl - 1 - idx));
                        #if (PLP_TRACELOG)
                        TracelogPlpCommon_t traceLog = {0};
                        traceLog.dw[0] = plmtMgr->paaL.ru;
                        traceLog.dw[1] = lastWl - (maxWl - 1 - idx);
                        TRACELOG_RECORD_INFO(cTrBuffPlpBMPRaidNoFind, &traceLog, sizeof(uint32_t) * 2);
                        #endif
                        ASSERT(0);
                    }
                }
            }
            else
            {
                pRaidReq = gRaidReqInfo->head[stream];
                D_PRINTF("[RAID] Cnt|%d RaidReq|%d with sRu.wl|%d.%d\n", gRaidReqInfo->reqCnt[stream], pRaidReq->raidGroup, pRaidReq->sRuIdx, pRaidReq->wlIdx);
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = gRaidReqInfo->reqCnt[stream];
                traceLog.dw[1] = pRaidReq->raidGroup;
                traceLog.dw[2] = pRaidReq->sRuIdx;
                traceLog.dw[3] = pRaidReq->wlIdx;
                TRACELOG_RECORD_INFO(cTrBuffPlpBMPRaidNoRelease, &traceLog, sizeof(uint32_t) * 4);
                #endif
                ASSERT(lastPu == 0 && idx == maxWl - 1); // only at lastWl and lastPu == 0 will in
            }
            #endif
            // wl 0 pu 0
            if(lastWl - (maxWl - 1 - idx) == 0)
            {
                // release ru
                D_PRINTF("Release ru\n");
                PlmtCtrl_PushRu(plmtMgr->paaL.ru, RU_STATE_FREE, RU_SORT_TAIL);
                plmtMgr->puIdx     = 0;
                plmtMgr->paaL.page = 0;
                plmtMgr->paaL.ru   = INVALID_RU;
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = plmtMgr->paaL.ru;
                TRACELOG_RECORD_INFO(cTrBuffPlpBMPRURelease, &traceLog, sizeof(uint32_t) * 1);
                #endif
                break;
            }
        }
    }
    #endif
    // Buffer_PrintBMP(emptyBMP, plmtID, stream);
    return lastWl;
}

DRAM_CODE static void Buffer_OrderFlushModify(PlacementMgr_t* plmtMgr, uint8_t stream)
{
    PaaL_t   paaL;
    uint32_t ofst;
    uint16_t orderOfst, pu, maxPu, raidPu, raidDie;
    bool     bool32, byPass = FALSE;

    maxPu   = SI_MAX_PU_PER_RU;

    for (pu = 0; pu < gNfInfo.numDie; pu++)
    {
        orderOfst  = (pu + stream * MAX_DIE_NUM);

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */

        raidDie = gBadDieInfo[stream].raidDie;
                                                bool32 = (pu != raidDie);
        #else
                                                bool32 = TRUE;
        #endif

        if (CHK_PU_VALID(pu, stream) == FALSE)
        {
            byPass = TRUE;
        }

        if (byPass == FALSE)
        {
            if ((pu < plmtMgr->puIdx) && bool32)
            {
                gFlushOrder[orderOfst] = plmtMgr->paaL.page + gNfInfo.numProgUnit;
                if (gFlushOrder[orderOfst] == gNfInfo.numPage) gFlushOrder[orderOfst] = 0;
            }
            else
            {
                gFlushOrder[orderOfst] = plmtMgr->paaL.page;
            }
        }

        ofst       = (maxPu * stream) + pu;
        paaL.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
        if(paaL.all32 != DWORD_MASK)
        {
            gFlushOrder[orderOfst] = paaL.page;
        }
        byPass = FALSE;
        Debug_Log(cLogSpor, cLogInfo, ("[BUFF] pu|%2d gFlushOrder|%3d\n", pu, gFlushOrder[orderOfst]));
    }

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (gRaidReqInfo->reqCnt[stream])
    {
        uint16_t sRu = gRaidReqInfo->head[stream]->sRuIdx;

        raidDie = RAID_DIE;

        #if (VPINFO_ENABLE)
        while (PU_RU_NODE_ST(raidDie, sRu) == RU_STATE_DEFECT || ((PU_RU_NODE_V_PLCNT(raidDie, sRu)) != MAX_PL_PER_RU))
        #else
        while (PU_RU_NODE_ST(raidDie, sRu) == RU_STATE_DEFECT)
        #endif
        {
            raidDie++;
        }
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] RD|%d\n", raidDie));
        orderOfst  = (raidDie + stream * MAX_DIE_NUM);
        gFlushOrder[orderOfst] = (gRaidReqInfo->head[stream]->wlIdx * gNfInfo.numProgUnit);
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] pu|%2d gFlushOrder|%3d\n", raidDie, gFlushOrder[orderOfst]));
    }
    #endif
}

DRAM_CODE static bool Buffer_ChkPlpFlushFio(uint16_t destPool, Paa_t pba)
{
    FioReq_t* pReq;
    Paa_t* history;
    Paa_t  historyPba;
    historyPba.all = 0;

    ASSERT(gPlpInitHistory != NULL);
    history     = gPlpInitHistory;
    historyPba  = history[gPlpInitHistoryIdx];

    ASSERT(pba.all != DWORD_MASK);
    if (pba.all == historyPba.all) // Already flush
    {
        Debug_Log(cLogSpor , cLogDebug, ("[BUFF] Already flush pba|%x\n", pba.all));
        ASSERT(gFioReqInfo->reqCnt[destPool] == 1);

        // Modify FIO Req
        pReq = gFioReqInfo->head[destPool];

        if (pReq->sq.css == BUFF2BE_SPOR_W || pReq->sq.css == BUFF2BE_P2LWRITE)
        {
            pReq->sq.raidCmd = RAID_CMD_XORONLY;
            Debug_Log(cLogSpor , cLogDebug, ("CSS|%d PAA|%x die|%d SRU|%04x Pg|%d\n", pReq->sq.css, pReq->sq.paaAddr, pReq->reqHdr.die, pReq->sq.paaL.ru, pReq->sq.paaL.page));
        }
        else if (pReq->sq.css == BUFF2BE_PARITYWRITE)
        {
            // uint32_t bufAddr = ((uint32_t)gPlpRaidReadBuf + ((pReq->sq.raidGroup) * gNfInfo.numProgUnit * NAND_PLANES * gNfInfo.sizeFullPage));
            pReq->pMsgHost            = 0;
            pReq->reqHdr.op           = cReqMediaRaidRelease;
            pReq->reqHdr.cpuId        = _CPU_FUNC_;
            pReq->sq.css              = BUFF2BE_PARITYWRITE;
            pReq->sq.flag             = FIO_F_NO_MKERR;
            pReq->sq.cmdIdx           = 0;
            pReq->sq.paaCnt           = NAND_AUS_PER_PAGE * NAND_PLANES * gNfInfo.numProgUnit;
            // pReq->sq.bufAddr          = (bufAddr >> SSD_ADDR_SHIFT);
            pReq->reqHdr.readFlowCtrl = cXferFwll;
            Debug_Log(cLogSpor , cLogDebug, ("CSS|%d PAA|%x die|%d SRU|%04x Pg|%d\n", pReq->sq.css, pReq->sq.paaAddr, pReq->reqHdr.die, pReq->sq.paaL.ru, pReq->sq.paaL.page));
        }
        else
        {
            Debug_Log(cLogSpor , cLogInfo, ("[BUFF] FIO Req CSS|%d PAA|%x die|%d SRU|%04x Pg|%d!!\n", pReq->sq.css, pReq->sq.paaAddr, pReq->reqHdr.die, pReq->sq.paaL.ru, pReq->sq.paaL.page));
            ASSERT(0);
        }

    }
    else
    {
        ASSERT(historyPba.all == DWORD_MASK);
        ASSERT(history[gPlpInitHistoryIdx + 1].all == DWORD_MASK);
        Debug_Log(cLogSpor , cLogInfo, ("[BUFF] History tail\n"));
        gPlpInitChk = FALSE;
    }
    return TRUE;
}

DRAM_CODE static void Buffer_RecordPlpHistory(Paa_t* pba)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t addr;
    uint32_t size;
    Error_t  errorSpi   = cEcNoError;

    size     = sizeof(Paa_t);
    addr     = gPlpInitRecordNorAddr + (gPlpInitHistoryIdx * size);
    errorSpi = HalSflash_Program(deviceId, (void*)pba, addr, size, pSfDevices);
    if (errorSpi) ASSERT(0);
}

DRAM_CODE static Paa_t Buffer_GetPlpFlushPba(uint16_t destPool)
{
    FioReq_t* pReq;
    Paa_t  pba;
    pba.all = 0;

    ASSERT(gFioReqInfo->reqCnt[destPool] == 1);
    pReq = gFioReqInfo->head[destPool];
    pba.b.ch    = DIE_TO_CH(pReq->reqHdr.die);
    pba.b.ce    = DIE_TO_CE(pReq->reqHdr.die);
    pba.b.lun   = DIE_TO_LN(pReq->reqHdr.die);
    pba.b.page  = pReq->sq.paaL.page;
    pba.b.block = pReq->sq.paaL.ru;
    return pba;
}

DRAM_CODE static void Buffer_ProcQD1Fio(uint16_t destPool)
{
    while (PLP_CHECK_STATUS(PLP_DISCHARGE))
    {
        D_PRINTF("[BUFF] PLP_DISCHARGE\n");
        __nop();
    }

    Paa_t flushPba;
    bool  send2BE = TRUE;
    uint16_t maxHistoryCnt = ((PLP_HISTORY_SIZE - sizeof(PlpNorTag_t))/ sizeof(Paa_t));

    ASSERT(gPlpInitHistoryIdx < maxHistoryCnt);
    flushPba = Buffer_GetPlpFlushPba(destPool);
    if (gPlpInitChk)
    {
        send2BE = Buffer_ChkPlpFlushFio(destPool, flushPba);
    }

    if (send2BE)
    {
        // Send BE request
        if (!Buffer_ProcWaitBeReq(destPool)) ASSERT(0);
        gMediaReqCnt[(destPool - FIO_REQ_POOL_WAIT_BE0_IPC)]++;
        ASSERT((gMediaReqCnt[0] + gMediaReqCnt[1] + gMediaReqCnt[2]) == 1);

        // Wait for BE completion
        while (!Buffer_CheckMediaDone())
        {
            Buffer_ProcMediaDone();
        }
    }
    // Record flush history
    Buffer_RecordPlpHistory(&flushPba);
    gPlpInitHistoryIdx++;

}

DRAM_CODE static void Buffer_HandlePlpRebuildFio(uint8_t stream)
{
        FioReq_t* pReq;
        void*     pEntry;
        uint16_t  checkJobCnt, servPu, destPool, cnt = 0;
        uint8_t   reqStream;
        bool      getFlushJob = FALSE, flushed = FALSE;

        while (gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_ORDER_HFLUSH])
        {
            checkJobCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_ORDER_HFLUSH];
            pReq        = gFioReqInfo->head[FIO_REQ_POOL_SPOR_ORDER_HFLUSH];

            for (uint32_t idx = 0; idx < checkJobCnt; idx++)
            {
                servPu  = (pReq->plmtID / MAX_STREAM_NUM);
                reqStream  = pReq->plmtID - servPu * MAX_STREAM_NUM;
                if (pReq->sq.css == BUFF2BE_SPOR_W)
                {
                    ASSERT(stream == reqStream);
                }
                else if (pReq->sq.css != BUFF2BE_P2LWRITE)
                {
                    D_PRINTF("[BUFF] pReq->sq.css|%d\n", pReq->sq.css);
                    #if (PLP_TRACELOG)
                    TracelogPlpCommon_t traceLog = {0};
                    traceLog.dw[0] = pReq->sq.css;
                    TRACELOG_RECORD_INFO(cTrBuffPlpRebuildCssError, &traceLog, sizeof(uint32_t) * 1);
                    #endif
                    ASSERT(0);
                }
                uint16_t die = pReq->reqHdr.die, orderOfst = die + reqStream * gNfInfo.numDie, flushStream = GET_FLUSH_STREAM(stream);

                if ((gPauseFlush[flushStream] == FALSE) && (gFlushOrder[orderOfst] == pReq->sq.paaL.page))
                {
                    if (++gDieProgCnt[die + MAX_DIE_NUM * flushStream] >= gMaxDieFlushThres)
                    {
                        gPauseFlush[flushStream]    = TRUE;
                        gChkDie[flushStream]        = die;
                    }
                    destPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die);

                    gFlushOrder[orderOfst] += gNfInfo.numProgUnit;
                    if (gFlushOrder[orderOfst] == gNfInfo.numPage) gFlushOrder[orderOfst] = 0;
                    FIO_PopReq(FIO_REQ_POOL_SPOR_ORDER_HFLUSH, pReq);
                    FIO_PushReq(destPool, pReq);
                    getFlushJob = TRUE;
                    break;
                }
                else
                {
                    pReq = pReq->next;
                }
            }
            if (getFlushJob)
            {
                #if (PLP_PARTIAL_RB_TEST)
                flushed = TRUE;
                #endif
                Buffer_ProcQD1Fio(destPool);

                // Check RAID send?
                if (gFioReqInfo->reqWaitBmap)
                {
                    destPool = GET_FIRST_ACT_BIT_FROM_BMP(gFioReqInfo->reqWaitBmap);
                    ASSERT(gFioReqInfo->reqCnt[destPool] == 1);
                    ASSERT((gFioReqInfo->head[destPool])->sq.css == BUFF2BE_PARITYWRITE);
                    Buffer_ProcQD1Fio(destPool);
                }
                getFlushJob = FALSE;
            }
            else
            {
                checkJobCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_SPOR_ORDER_HFLUSH];
                pReq        = gFioReqInfo->head[FIO_REQ_POOL_SPOR_ORDER_HFLUSH];
                for (uint32_t idx = 0; idx < checkJobCnt; idx++)
                {
                    reqStream  = pReq->plmtID - servPu * MAX_STREAM_NUM;
                    if (pReq->sq.css != BUFF2BE_P2LWRITE || reqStream == stream) ASSERT(0);
                }
                break;
            }
        }

        #if (PLP_PARTIAL_RB_TEST)
        if (flushed)
        {
            D_PRINTF("[BUFF] Flush pause\n");
            HalCpu_DelayMsec(10000);
        }
        #endif
}

DRAM_CODE static void Buffer_WriteBufferRebuild(void)
{
    PlacementMgr_t* plmtMgr;
    PaaL_t   paaL;
    uint32_t emptyBMP[PU_BMP_SIZE_WL];
    uint32_t ofst, plmtID, page, bufIdx, flushTotalCnt = 0;
    uint16_t maxPu, pu, sRu, headSRu, headRu, ru, lastWl, wl, raidDie;
    uint8_t  stream, wlIdx, maxWl, dummyAuPerDie = MAX_PL_PER_RU * TLC_VALID_ADU_PER_PL;
    bool     NM, getRaidDie = FALSE;

    maxWl   = PU_BMP_SIZE_WL / PU_BMP_SIZE_1WL;
    maxPu   = SI_MAX_PU_PER_RU; //16T
    NM      = TRUE;

    uint16_t wlSeq[maxWl];

    for (stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr    = &PLMTMGR(plmtID);
        headSRu    = plmtMgr->paaL.ru;
        headRu     = headSRu;
        Debug_Log(cLogSpor, cLogInfo, ("[RB  ] Head! Stream|%02x lastPu|%02x ofst|%02x page|%04x ru|%03x sRu|%03x\n",
        stream, plmtMgr->puIdx, plmtMgr->paaL.ofst, plmtMgr->paaL.page, headRu, headSRu));
        #if (PLP_TRACELOG)
        Plp_TraceLogRecordPlpPlmt(stream, plmtMgr->puIdx, plmtMgr->paaL.ofst, headSRu, plmtMgr->paaL.page, 0);
        #endif
        if (stream == GC_STREAM_ID) // GC (flush dummy)
        {
            lastWl = Buffer_BuildBMap(SRU_PU_ID, plmtID, emptyBMP, stream, FALSE);
            Buffer_OrderFlushModify(plmtMgr, stream);

            wl    = lastWl;
            wlIdx = maxWl;
            while (wlIdx-- != 0)
            {
                wlSeq[wlIdx] = wl;
                wl = (wl == 0) ? (gNfInfo.numWl - 1) : (wl - 1);
                // D_PRINTF("wlIdx|%x wl|%x\n", wlIdx, wlSeq[wlIdx]);
            }

            bufIdx = 0; // 0 use for dummy data
            MEM_SET((void*)gAuxBufAddr, 0xFF, sizeof(Aux_t) * gMaxAduPerPu); // Set Aux to 0xFF (dummy data)
            for (wlIdx = 0; wlIdx < maxWl; wlIdx++)
            {
                getRaidDie = FALSE;
                page = wlSeq[wlIdx] * gNfInfo.numProgUnit;

                for (pu = 0; pu < gNfInfo.numDie; pu++)
                {
                    // D_PRINTF("wlIdx|%x pu|%x bit|%x\n",wlIdx, pu, GET_BIT(GET_EMPTY_BMP(wlIdx, pu), (pu % 32)));
                    if (GET_BIT(GET_EMPTY_BMP(wlIdx, pu), (pu % 32)))
                    {
                        ofst       = (maxPu * stream) + pu;
                        paaL.all32 = SYSINFO->d.MiscData.d.sporPbaInfo[ofst];
                        ASSERT(paaL.all32 != DWORD_MASK);

                        ru  = (page > plmtMgr->paaL.page || IS_CUR_PLMT_NEW(plmtID)) ? paaL.ru : plmtMgr->paaL.ru;
                        sRu = ru;
                        uint16_t checkRu;

                        if (getRaidDie == FALSE)
                        {
                            raidDie = RAID_DIE;
                            checkRu = sRu;

                            #if (VPINFO_ENABLE)
                            while (PU_RU_NODE_ST(raidDie, checkRu) == RU_STATE_DEFECT || ((PU_RU_NODE_V_PLCNT(raidDie, checkRu)) != MAX_PL_PER_RU))
                            #else
                            while (PU_RU_NODE_ST(raidDie, checkRu) == RU_STATE_DEFECT)
                            #endif
                            {
                                raidDie++;
                            }
                            Debug_Log(cLogSpor, cLogInfo, ("[RAID] RD|%d\n", raidDie));
                            getRaidDie = TRUE;
                        }

                        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                        if (pu != raidDie)
                        #endif
                        {
                            Debug_Log(cLogSpor, cLogDebug, ("[RB  ] wlIdx|%01x Stream|%02x puId|%02x pu|%02x page|%04x sRu|%03x ru|%03x\n",
                            wlIdx, stream, puId, pu, paaL.page, sRu, paaL.ru));
                            // ToDo: check overlap with P2LData or P2LInfo FIO
                            PlmtCtrl_PlpRebuildFlush(pu, ru, page, bufIdx, stream); // GC dummy bufIdx == 0
                            BIT_CLR(GET_EMPTY_BMP(wlIdx, pu), BIT((pu % 32)));
                            #if (PLP_PARTIAL_RB_TEST)
                            SRU_NODE_ERR_ST(ru) = GC_ERROR_H;
                            #endif
                        }
                        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                        else
                        {
                            Debug_Log(cLogSpor, cLogInfo, ("[RB  ] RAID pu|%x\n", pu));
                            BIT_CLR(GET_EMPTY_BMP(wlIdx, pu), BIT((pu % 32)));
                        }
                        #endif
                    }
                }
            }
            Buffer_PrintBMP(emptyBMP, plmtID, stream);
        }
        else if (gPlpStateInfo.plpType == PlpFull && gPlpStateInfo.areaWriteBuffer[stream].tag == PLP_TAG_WRITE) // Host Data stream 0 (flush original data)
        {
            #if (VPINFO_ENABLE)
            ValidPlaneInfo_t  vpInfo;
            #endif
            // FtlFragPba4B_t    pba, pbaTaa;
            uint64_t          bufferAddress;
            uint32_t*         ftlTable   = (uint32_t*)smDramC0FtlRootTblAddr;
            uint32_t          laa, rootEntry, fragId, buffOfset, /*bufferAddress,*/ auxAddress;
            uint16_t          auIdx, auCnt, numSlcReq, reqCnt, validAuCnt, flushCnt, dummyCnt, validCnt, readAuCnt;
            uint8_t           nsId;
            bool              aux, last;
            Paa_t             paa, pba;

            // Step 0. Setup emptyBMP and modify orderFlush
            lastWl = Buffer_BuildBMap(SRU_PU_ID, plmtID, emptyBMP, stream, FALSE);
            Buffer_OrderFlushModify(plmtMgr, stream);
            wl    = lastWl;
            wlIdx = maxWl;
            while (wlIdx-- != 0)
            {
                wlSeq[wlIdx] = wl;
                wl = (wl == 0) ? (gNfInfo.numWl - 1) : (wl - 1);
                // D_PRINTF("wlIdx|%x wl|%x\n", wlIdx, wlSeq[wlIdx]);
            }

            flushCnt      = 0;
            auCnt         = gPlpStateInfo.areaWriteBuffer[stream].auCnt;
            paa           = gPlpStateInfo.areaWriteBuffer[stream].startPaa;
            aux           = TRUE;
            bufIdx        = 1; // start with 1 (0 use for dummy data)
            ASSERT(auCnt > 0);

            while (auCnt)
            {
                ASSERT(bufIdx < WBUFFER_ENTRY_COUNT);
                // Step 1. Get PBA from SYSINFO
                ASSERT(gPlpHostDataCnt < MAX_PU_2WL_CNT);
                pba.all = SYSINFO->d.MiscData.d.hostDataPba[flushTotalCnt];
                if (pba.all == DWORD_MASK)
                {
                    Debug_Log(cLogSpor, cLogInfo, ("flushCnt|%02x.%02x.%02X\n",
                    SYSINFO->d.MiscData.d.sporHostDataCnt[stream], flushCnt, flushTotalCnt));
                    #if (PLP_TRACELOG)
                    TracelogPlpCommon_t traceLog = {0};
                    traceLog.dw[0] = SYSINFO->d.MiscData.d.sporHostDataCnt[stream];
                    traceLog.dw[1] = flushCnt;
                    traceLog.dw[2] = flushTotalCnt;
                    TRACELOG_RECORD_INFO(cTrBuffPlpFlushCntError, &traceLog, sizeof(uint32_t) * 3);
                    #endif
                    ASSERT(0);
                }
                Debug_Log(cLogSpor, cLogDebug, ("[RB  ]pba|%x ch|%02x ce|%02x lun|%02x bk|%04x pl|%02x pg|%04x\n",
                pba.all, pba.b.ch, pba.b.ce, pba.b.lun, pba.b.block, pba.b.plane, pba.b.page));

                // Step 2. Get vpInfo & Get remaining AU
                pu               = LEH_TO_DIE(pba.b.lun, pba.b.ce, pba.b.ch);
                ru               = pba.b.block; // TLC ru == block
                sRu              = ru;
                page             = pba.b.page;
                // #if (VPINFO_ENABLE == TRUE)
                // vpInfo.all8      = PU_RU_NODE_V_PLINFO(pu, ru);
                // validAuCnt       = TLC_VALID_ADU_PER_PL * vpInfo.cnt;
                // Debug_Log(cLogSpor, cLogDebug, ("[RB  ] pu|%02x ru|%03x sRu|%03x page|%04x vpCnt|%01x vpBmp|%02x\n",
                // pu, ru, sRu, page, vpInfo.cnt, vpInfo.bmp));
                // #else
                validAuCnt       = TLC_VALID_ADU_PER_PL * gNfInfo.numPlane;
                // #endif

                // ToDO: Double check
                if (auCnt <= validAuCnt)
                {
                    if (plmtMgr->paaL.ofst)
                    {
                        last = TRUE;
                        Debug_Log(cLogSpor, cLogInfo, ("[RB  ] last cnt|%02x\n", auCnt));
                    }
                    else
                    {
                        last = FALSE;
                    }
                    numSlcReq = (auCnt / (SI_PAA_PER_DIE));
                    ASSERT(!(auCnt % (SI_PAA_PER_DIE)));
                }
                else
                {
                    if ((auCnt - validAuCnt) < SI_PAA_PER_DIE) // for 3plane TLC (36au) and remain 33-35 au (48au SLC)
                    {
                        last = TRUE;
                        Debug_Log(cLogSpor, cLogInfo, ("[RB  ] last cnt|%02x\n", auCnt));
                    }
                    else
                    {
                        last = FALSE;
                    }
                    numSlcReq = (validAuCnt / (SI_PAA_PER_DIE)) + ((validAuCnt % (SI_PAA_PER_DIE)) ? 1 : 0);
                }
                for (reqCnt = 0; reqCnt < numSlcReq; reqCnt++)
                {
                    bufferAddress = ((uint64_t)WBUFF_ADDR(bufIdx, (reqCnt * SI_PAA_PER_DIE), stream));
                    auxAddress    = ((uint32_t)(gAuxBufAddr + bufIdx * gMaxAduPerPu)) + (sizeof(Aux_t) * (SI_PAA_PER_DIE * reqCnt));
                    paa = Buffer_ReadFromNand(paa, gPlpStateInfo.miniSru, (uint64_t)bufferAddress, auxAddress, SI_PAA_PER_DIE, aux, stream);
                    validAuCnt   -= SI_PAA_PER_DIE;
                }

                // Step 5. Flush to corresponding PBA
                if (last)
                {
                    PlmtCtrl_PlpRebuildFlushLast(pu, ru, page, bufIdx, stream);
                }
                else
                {
                    PlmtCtrl_PlpRebuildFlush(pu, ru, page, bufIdx, stream);
                }
                // debug#################
                wl = page / gNfInfo.numProgUnit;
                for (wlIdx = 0; wlIdx < maxWl; wlIdx++)
                {
                    if (wl == wlSeq[wlIdx])
                    {
                        if (GET_BIT(GET_EMPTY_BMP(wlIdx, pu), (pu % 32)) == 0 && !last)
                        {
                            D_PRINTF("WARNING!! OVERWRITE RISK pu|%x wl|%x.%x\n", pu, wl, wlIdx);
                        }
                        BIT_CLR(GET_EMPTY_BMP(wlIdx, pu), BIT((pu % 32)));
                        break;
                    }
                }
                if (wl != wlSeq[wlIdx])ASSERT(0);
                // debug##################

                // Step 6. variable ++ --
                bufIdx++;
                flushCnt++;
                flushTotalCnt++;
                ASSERT(auCnt >= (numSlcReq * SI_PAA_PER_DIE));
                auCnt -= numSlcReq * SI_PAA_PER_DIE;
                // D_PRINTF("flushCnt|%02x.%02x auCnt|%x\n", SYSINFO->d.MiscData.d.sporHostDataCnt, flushCnt, auCnt);
                #if (PLP_PARTIAL_RB_TEST)
                SRU_NODE_ERR_ST(ru) = GC_ERROR_H;
                #endif
            }
            if (SYSINFO->d.MiscData.d.sporHostDataCnt[stream] != flushCnt)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[RB  ] No match flushCnt|%03x.%03x\n",
                    SYSINFO->d.MiscData.d.sporHostDataCnt[stream], flushCnt));
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = SYSINFO->d.MiscData.d.sporHostDataCnt[stream];
                traceLog.dw[1] = flushCnt;
                traceLog.dw[2] = flushTotalCnt;
                TRACELOG_RECORD_INFO(cTrBuffPlpFlushCntError, &traceLog, sizeof(uint32_t) * 3);
                #endif
                ASSERT(0);
            }
            Debug_Log(cLogSpor, cLogInfo, ("[RB  ] flushCnt|%03x.%03x.%03X\n",SYSINFO->d.MiscData.d.sporHostDataCnt[stream], flushCnt, flushTotalCnt));
            Buffer_PrintBMP(emptyBMP, plmtID, stream); // check all "no flush die" be flushed
        }

        // Send IPCC to LUT
        Buffer_SendUpdateVac();

        // Filter Req in FIO_REQ_POOL_SPOR_ORDER_HFLUSH to avoid overWrite hostdata when plp happened at init flow
        Buffer_PlpFilterFio();
        ASSERT(gFioReqInfo->reqWaitBmap == 0);
        ASSERT(Buffer_CheckMediaDone());
        Buffer_HandlePlpRebuildFio(stream);


        // ToDo: send BE req
        // while (gFioReqInfo->reqWaitBmap || (!Buffer_CheckMediaDone()))
        // {
        //     Buffer_ProcMediaReq();
        //     Buffer_ProcMediaDone();
        // }

        Debug_Log(cLogSpor, cLogInfo, ("[RB  ] End ! Stream|%02x lastPu|%02x ofst|%02x page|%04x\n",
        stream, plmtMgr->puIdx, plmtMgr->paaL.ofst, plmtMgr->paaL.page));
        #if (PLP_TRACELOG)
        uint32_t flushCnt = (stream == GC_STREAM_ID) ? 0 : flushTotalCnt;
        Plp_TraceLogRecordPlpPlmt(stream, plmtMgr->puIdx, plmtMgr->paaL.ofst, headSRu, plmtMgr->paaL.page, flushCnt);
        #endif
    }
}

DRAM_CODE bool Buffer_CheckPlpMarkerAdminSlot(void)
{
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    PlpMarkerHeader_t          plpMarkerHeader = {0};
    uint32_t                   addr = SFH_PLPMRKA_BYTE;

    HalSflash_Read(deviceId, (void*)&plpMarkerHeader, addr, sizeof(PlpMarkerHeader_t), pSfDevices);
    if ((plpMarkerHeader.plpMrkVer != BYTE_MASK) && (plpMarkerHeader.plpMrkVer != 0))
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}
DRAM_CODE void Buffer_PlpMarkerSlotRead(void)
{
    // PING PONG
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    PlpMarkerHeader_t          plpMarkerHeader0 = {0};
    PlpMarkerHeader_t          plpMarkerHeader1 = {0};

    HalSflash_Read(deviceId, (void*)&plpMarkerHeader0, SFH_PLPMRK0_BYTE, sizeof(PlpMarkerHeader_t), pSfDevices);
    HalSflash_Read(deviceId, (void*)&plpMarkerHeader1, SFH_PLPMRK1_BYTE, sizeof(PlpMarkerHeader_t), pSfDevices);

    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = plpMarkerHeader0.validTag;
    traceLog.dw[1] = plpMarkerHeader0.SN;
    traceLog.dw[2] = plpMarkerHeader1.validTag;
    traceLog.dw[3] = plpMarkerHeader1.SN;
    TRACELOG_RECORD_INFO(cTrBuffMrkSlotRead, &traceLog, sizeof(uint32_t) * 4);
    #endif
    if (plpMarkerHeader0.validTag == PLP_MRK_TAG && plpMarkerHeader1.validTag == PLP_MRK_TAG)
    {
        if (plpMarkerHeader0.SN > plpMarkerHeader1.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[MK0]%d.%d\n", plpMarkerHeader0.SN, plpMarkerHeader1.SN));
            smPlpMrkReadAddr  = SFH_PLPMRK0_BYTE;
            smPlpMrkWriteAddr = SFH_PLPMRK1_BYTE;
        }
        else if (plpMarkerHeader1.SN > plpMarkerHeader0.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[MK1]%d.%d\n", plpMarkerHeader0.SN, plpMarkerHeader1.SN));
            smPlpMrkReadAddr  = SFH_PLPMRK1_BYTE;
            smPlpMrkWriteAddr = SFH_PLPMRK0_BYTE;
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[MK]%d.%d\n", plpMarkerHeader0.SN, plpMarkerHeader1.SN));
            HalSflash_EraseSector(deviceId, SFH_PLPMRK0_BYTE, SFH_PLPMRK0_COUNT, 3, pSfDevices);
            ASSERT(0);
        }
    }
    else if (plpMarkerHeader0.validTag == PLP_MRK_TAG)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[MKT0]%d\n", plpMarkerHeader0.SN));
        smPlpMrkReadAddr  = SFH_PLPMRK0_BYTE;
        smPlpMrkWriteAddr = SFH_PLPMRK1_BYTE;
    }
    else if (plpMarkerHeader1.validTag == PLP_MRK_TAG)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[MKT1]%d\n", plpMarkerHeader1.SN));
        smPlpMrkReadAddr  = SFH_PLPMRK1_BYTE;
        smPlpMrkWriteAddr = SFH_PLPMRK0_BYTE;
    }
    else
    {
        smPlpMrkReadAddr  = SFH_PLPMRK0_BYTE;
        smPlpMrkWriteAddr = SFH_PLPMRK0_BYTE;
    }
}
DRAM_CODE void Buffer_GetPlpMarkerSlot(void)
{
    Buffer_PlpMarkerSlotRead();
    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        if (Buffer_CheckPlpMarkerAdminSlot())
        {
            smPlpMrkReadAddr = SFH_PLPMRKA_BYTE;
        }
        smPlpMrkWriteAddr = SFH_PLPMRKA_BYTE;
    }
    Debug_Log(cLogSpor, cLogInfo, ("[MRK ] R|%x W|%x\n", smPlpMrkReadAddr, smPlpMrkWriteAddr));
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = smPlpMrkReadAddr;
    traceLog.dw[1] = smPlpMrkWriteAddr;
    TRACELOG_RECORD_INFO(cTrBuffMrkAddr, &traceLog, sizeof(uint32_t) * 2);
    #endif

}

DRAM_CODE void Buffer_GetPlpInfoSlot(void)
{
    SfDeviceIndex_t              deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t norAddr0 = SFH_PLPINFO_BYTE;
    uint32_t norAddr1 = SFH_PLPINFO_BYTE + SFLASH_SIZE_SECTOR;
    PlpNorTag_t tag0, tag1;
    HalSflash_Read(deviceId, (void*)&tag0, norAddr0 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);
    HalSflash_Read(deviceId, (void*)&tag1, norAddr1 + sizeof(PlpStateInfo_t) + sizeof(PlpSDInfo_t), sizeof(PlpNorTag_t), pSfDevices);

    if ((tag0.validTag == PLP_TAG_PLP) && (tag1.validTag == PLP_TAG_PLP))
    {
        ASSERT(tag0.SN != DWORD_MASK);
        ASSERT(tag1.SN != DWORD_MASK);
        if (tag0.SN > tag1.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN0]%d.%d\n", tag0.SN, tag1.SN));
            smSDNorSlot = 0;
            smSDNorSN   = tag0.SN + 1;
        }
        else if (tag1.SN > tag0.SN)
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN1]%d.%d\n", tag0.SN, tag1.SN));
            smSDNorSlot = 1;
            smSDNorSN   = tag1.SN + 1;
        }
        else
        {
            Debug_Log(cLogSysInfo, cLogInfo, ("[SN]%d.%d\n", tag0.SN, tag1.SN));
            HalSflash_EraseSector(deviceId, SFH_PLPINFO_BYTE, SFH_PLPINFO_COUNT, 3, pSfDevices);
            ASSERT(0);
        }
    }
    else if (tag0.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG0]%d\n", tag0.SN));
        smSDNorSlot = 0;
        smSDNorSN   = tag0.SN + 1;
    }
    else if (tag1.validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[TAG1]%d\n", tag1.SN));
        smSDNorSlot = 1;
        smSDNorSN   = tag1.SN + 1;
    }
    else
    {
        Debug_Log(cLogSysInfo, cLogInfo, ("[SN] ZERO match\n"));
    }
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = tag0.validTag;
    traceLog.dw[1] = tag0.SN;
    traceLog.dw[2] = tag1.validTag;
    traceLog.dw[3] = tag1.SN;
    TRACELOG_RECORD_INFO(cTrBuffPlpInfoSlotRead, &traceLog, sizeof(uint32_t) * 4);
    #endif
}

DRAM_CODE void Buffer_FakePlpMarkerDump(void)
{
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    PlpMarkerEntry_t           plpMarkerEntry = {0};
    PlpMarkerHeader_t          plpMarkerHeader = {0};
    uint32_t                   addr     = smPlpMrkWriteAddr;
    uint16_t                   ofst = 0, cnt = 0;

    HalSflash_Read(deviceId, (void*)&plpMarkerHeader, addr, sizeof(PlpMarkerHeader_t), pSfDevices);
    ofst += sizeof(PlpMarkerHeader_t);
    cnt++;
    Debug_Log(cLogSpor, cLogInfo, ("[MRK ] timeStamp=%d.%d id=%d plpMrkVer=%d\n", U64_TO_U32_H(plpMarkerHeader.timeStamp), U64_TO_U32_L(plpMarkerHeader.timeStamp),
        plpMarkerHeader.id, plpMarkerHeader.plpMrkVer));
    U8 *revision = (U8*)&plpMarkerHeader.fwRevision[0];
    Debug_Log(cLogFwImage, cLogInfo, ("FW Revision|%c%c %c%c %c%c\n",
            *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5)));
    do
    {
        HalSflash_Read(deviceId, (void*)&plpMarkerEntry, addr + ofst, sizeof(PlpMarkerEntry_t), pSfDevices);
        ofst += sizeof(PlpMarkerEntry_t);
        cnt++;
        if (plpMarkerEntry.id == BYTE_MASK || ofst >= SFH_PLPMRK0_COUNT * SFLASH_SIZE_SECTOR)
        {
            break;
        }
        Debug_Log(cLogSpor, cLogInfo, ("[MRK ] id=%d time=%d\n", plpMarkerEntry.id, *((uint32_t*)plpMarkerEntry.timeDelta)));
         #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = plpMarkerEntry.id;
        traceLog.dw[1] = *((uint32_t*)plpMarkerEntry.timeDelta);
        TRACELOG_RECORD_INFO(cTrFakePlpMrk, &traceLog, sizeof(uint32_t) * 2);
        #endif
    } while (TRUE);
    Debug_Log(cLogSpor, cLogInfo, ("[MRK ] Total count=%d\n", cnt));
}

DRAM_CODE void Buffer_PlpMarkerDump(void)
{
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    PlpMarkerEntry_t           plpMarkerEntry = {0};
    PlpMarkerHeader_t          plpMarkerHeader = {0};
    uint32_t                   addr = smPlpMrkReadAddr;
    uint16_t                   ofst = 0, cnt = 0;
    bool                       plpSuccess = FALSE;

    HalSflash_Read(deviceId, (void*)&plpMarkerHeader, addr, sizeof(PlpMarkerHeader_t), pSfDevices);
    ofst += sizeof(PlpMarkerHeader_t);
    cnt++;
    if ((plpMarkerHeader.plpMrkVer != BYTE_MASK) && (plpMarkerHeader.plpMrkVer != 0))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[MRK ] timeStamp=%d.%d id=%d plpMrkVer=%d\n", U64_TO_U32_H(plpMarkerHeader.timeStamp), U64_TO_U32_L(plpMarkerHeader.timeStamp),
            plpMarkerHeader.id, plpMarkerHeader.plpMrkVer));
        U8 *revision = (U8*)&plpMarkerHeader.fwRevision[0];
        Debug_Log(cLogFwImage, cLogInfo, ("FW Revision|%c%c %c%c %c%c\n",
                *revision, *(revision + 1), *(revision + 2), *(revision + 3), *(revision + 4), *(revision + 5)));
        do
        {
            HalSflash_Read(deviceId, (void*)&plpMarkerEntry, addr + ofst, sizeof(PlpMarkerEntry_t), pSfDevices);
            ofst += sizeof(PlpMarkerEntry_t);
            cnt++;
            if (plpMarkerEntry.id == PlpMrkPlpDone) {plpSuccess = TRUE;}
            if (plpMarkerEntry.id == BYTE_MASK || ofst >= SFH_PLPMRK0_COUNT * SFLASH_SIZE_SECTOR) {break;}
            Debug_Log(cLogSpor, cLogInfo, ("[MRK ] id=%d time=%d\n", plpMarkerEntry.id, *((uint32_t*)plpMarkerEntry.timeDelta)));

            #if (PLP_TRACELOG)
            Plp_TraceLogRecordPlpMrk(plpMarkerEntry.id, *((uint32_t*)plpMarkerEntry.timeDelta));
            #endif
        } while (TRUE);

        if (!plpSuccess)
        {
            Debug_Log(cLogSpor, cLogInfo, ("[MRK ] PlpMarker record fail\n"));
            #if (PLP_FAIL_FACTOR)
            // read exceptionDump
            HalSflash_Read(deviceId, (void*)PLPEXDUMP, SFH_PLPEXD_BYTE, HW_DDR_PLPEXDUMP_SIZE, pSfDevices);

            DebugDump_PrintPlpExDump(0);

            DebugDump_Trigger(MAIN_STOP_PLP_BACKUP_FAILED, 0, 0, __FILE__, __LINE__);
            #endif
        }
    }
    else
    {
        Debug_Log(cLogSpor, cLogInfo, ("[MRK ] No valid PlpMarker\n"));

        #if (PLP_TRACELOG)
        Plp_TraceLogRecordPlpMrk(DWORD_MASK, DWORD_MASK);
        #endif
    }
}

DRAM_CODE void Buffer_PlpMarkerDumpError(void)
{
    // Dump slot 0
    smPlpMrkWriteAddr =SFH_PLPMRK0_BYTE;
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = smPlpMrkReadAddr;
    traceLog.dw[1] = smPlpMrkWriteAddr;
    TRACELOG_RECORD_INFO(cTrBuffMrkAddr, &traceLog, sizeof(uint32_t) * 2);
    #endif
    Buffer_FakePlpMarkerDump();

    // Dump slot 1
    smPlpMrkWriteAddr =SFH_PLPMRK1_BYTE;
    #if (PLP_TRACELOG)
    traceLog.dw[0] = smPlpMrkReadAddr;
    traceLog.dw[1] = smPlpMrkWriteAddr;
    TRACELOG_RECORD_INFO(cTrBuffMrkAddr, &traceLog, sizeof(uint32_t) * 2);
    #endif
    Buffer_FakePlpMarkerDump();

    // Restore to admin slot
    smPlpMrkWriteAddr =SFH_PLPMRKA_BYTE;
    #if (PLP_TRACELOG)
    traceLog.dw[0] = smPlpMrkReadAddr;
    traceLog.dw[1] = smPlpMrkWriteAddr;
    TRACELOG_RECORD_INFO(cTrBuffMrkAddr, &traceLog, sizeof(uint32_t) * 2);
    #endif
}

DRAM_CODE void Buffer_SporP2lDataRebuild(uint8_t stream)
{
    uint32_t p2LFlushAddr;
    uint8_t  streamAuFmt;
    Buffer_ReadFromNand(gPlpStateInfo.areaP2LD[stream].startPaa, gPlpStateInfo.miniSru,
        (uint64_t)gPlpP2lDataBuff, 0, gPlpStateInfo.areaP2LD[stream].auCnt, false, stream);

    if (gPlpP2LDCnt[stream] > 0)
    {
        if (stream != GC_STREAM_ID_CLOSE)
        {
            gP2LFlushCnt[stream] = 0; // -= gPlpP2LDCnt[stream];
        }

        for (uint32_t fullDataIdx = 0; fullDataIdx < gPlpP2LDCnt[stream]; fullDataIdx++)
        {
            uint32_t plmtID  = (stream == GC_STREAM_ID_CLOSE) ? PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID) : PLMTID(CURR_PLMT_PU_ID, stream);
            Paa_t    dataPba = (Paa_t)SYSINFO->d.MiscData.d.P2LDataPba[fullDataIdx + (stream * MAX_FULL_P2LD_CNT)];
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: fullDataIdx|%2d ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                fullDataIdx,
                dataPba.b.ch,       dataPba.b.ce,       dataPba.b.lun,
                dataPba.b.page,     dataPba.b.plane,    dataPba.b.block ));
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = fullDataIdx;
            traceLog.dw[1] = dataPba.b.ch;
            traceLog.dw[2] = dataPba.b.ce;
            traceLog.dw[3] = dataPba.b.lun;
            traceLog.dw[4] = dataPba.b.page;
            traceLog.dw[5] = dataPba.b.plane;
            traceLog.dw[6] = dataPba.b.block;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LD, &traceLog, sizeof(uint32_t) * 7);
            #endif

            if (stream == GC_STREAM_ID_CLOSE)
            {
                if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = SRU_NODE_STRM(dataPba.b.block);
                ASSERT(gGcCloseRuStream == SRU_NODE_STRM(dataPba.b.block));

                gP2LFlushAddr[GC_STREAM_ID] = p2LFlushAddr = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                streamAuFmt                 = gGcCloseRuStream;
            }
            else
            {
                gP2LFlushAddr[stream] = p2LFlushAddr = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                streamAuFmt           = stream;
            }

            uint32_t flushSize = PLMT_OPEN_STREAM_FMT_16K(streamAuFmt) * (gNfInfo.numPlane * gNfInfo.numProgUnit);
            MEM_COPY((uint8_t*)p2LFlushAddr, (uint8_t*)(((uint32_t)(&gPlpP2lDataBuff[0])) + (fullDataIdx * flushSize)), flushSize);
            P2L_SporRebuildFlush(&dataPba, stream, plmtID); // dataRebuild
            if (stream == GC_STREAM_ID_CLOSE)
            {
                gP2LFlushAddr[GC_STREAM_ID] = DWORD_MASK;
            }
            else
            {
                gP2LFlushAddr[stream] = DWORD_MASK;
            }
        }
    }

    if (gPlpP2LDCnt[stream] > 6)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Warning!: areaP2LDAuCnt|%2d P2LDCnt|%2d\n",
            gPlpStateInfo.areaP2LD[stream].auCnt, gPlpP2LDCnt[stream]));
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = gPlpStateInfo.areaP2LD[stream].auCnt;
        traceLog.dw[1] = gPlpP2LDCnt[stream];
        TRACELOG_RECORD_INFO(cTrBuffPlpP2lDCntFail, &traceLog, sizeof(uint32_t) * 2);
        #endif
        ASSERT(0);
    }
}

DRAM_CODE void Buffer_SporP2lRebuild(void)
{
    // Check GC_STREAM_ID_CLOSE
    if (((gPlpStateInfo.areaP2LI[GC_STREAM_ID_CLOSE].tag != DWORD_MASK) || (gPlpStateInfo.areaP2LD[GC_STREAM_ID_CLOSE].tag != DWORD_MASK)))
    {
        gPlpP2LDCnt[GC_STREAM_ID_CLOSE] = SYSINFO->d.MiscData.d.sporFullP2LDCnt[GC_STREAM_ID_CLOSE];
        gPlpP2LICnt[GC_STREAM_ID_CLOSE] = SYSINFO->d.MiscData.d.sporFullP2LICnt[GC_STREAM_ID_CLOSE];
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L GC CLOSE D|%d I|%d\n", gPlpP2LDCnt[GC_STREAM_ID_CLOSE], gPlpP2LICnt[GC_STREAM_ID_CLOSE]));
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = gPlpP2LDCnt[GC_STREAM_ID_CLOSE];
        traceLog.dw[1] = gPlpP2LICnt[GC_STREAM_ID_CLOSE];
        TRACELOG_RECORD_INFO(cTrBuffPlpGcCloseP2L, &traceLog, sizeof(uint32_t) * 2);
        #endif

        if (gPlpStateInfo.areaP2LD[GC_STREAM_ID_CLOSE].tag == PLP_TAG_P2LData)
        {
            Buffer_SporP2lDataRebuild(GC_STREAM_ID_CLOSE);
        }
        if (gPlpStateInfo.areaP2LI[GC_STREAM_ID_CLOSE].tag == PLP_TAG_P2LINFO)
        {
            // 2.2 read Full Info and Part Info
            Buffer_ReadFromNand(gPlpStateInfo.areaP2LI[GC_STREAM_ID_CLOSE].startPaa, gPlpStateInfo.miniSru,
                (uint64_t)gPlpP2lInfoBuff, 0, gPlpStateInfo.areaP2LI[GC_STREAM_ID_CLOSE].auCnt, false, GC_STREAM_ID_CLOSE);
            // Debug_Log(cLogSpor, cLogInfo, ("[SPOR Buf] ReadFromNand after!---------------------------\n"));
            // Buffer_DumpBuffer((uint32_t)gPlpP2lInfoBuff, gPlpStateInfo.areaP2LI[stream].auCnt/16);

            uint32_t plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
            Paa_t    infoPba = (Paa_t)SYSINFO->d.MiscData.d.P2LInfoPba[GC_STREAM_ID_CLOSE];
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                infoPba.b.ch,       infoPba.b.ce,       infoPba.b.lun,
                infoPba.b.page,     infoPba.b.plane,    infoPba.b.block ));
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = infoPba.b.ch;
            traceLog.dw[1] = infoPba.b.ce;
            traceLog.dw[2] = infoPba.b.lun;
            traceLog.dw[3] = infoPba.b.page;
            traceLog.dw[4] = infoPba.b.plane;
            traceLog.dw[5] = infoPba.b.block;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LI, &traceLog, sizeof(uint32_t) * 6);
            #endif

            if (gGcCloseRuStream == BYTE_MASK) gGcCloseRuStream = SRU_NODE_STRM(infoPba.b.block);
            ASSERT(gGcCloseRuStream == SRU_NODE_STRM(infoPba.b.block));

            gP2LFlushAddr[GC_STREAM_ID] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
            #if (CHECK_VALID_STREAM)
            ASSERT(gGcCloseRuStream < NORMAL_STREAM_COUNT);
            #endif
            MEM_COPY((uint8_t*)gP2LFlushAddr[GC_STREAM_ID], (uint8_t*)(&gPlpP2lInfoBuff[0]),
                PLMT_STREAM_FMT_16K(gGcCloseRuStream) * (gNfInfo.numPlane * gNfInfo.numProgUnit));

            P2L_SporRebuildFlush(&infoPba, GC_STREAM_ID_CLOSE, plmtID); // infoRebuild
            gP2LFlushAddr[GC_STREAM_ID] = DWORD_MASK;
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Across fullInfo\n"));
        }
    }

    for (uint8_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        if ((gPlpStateInfo.areaP2LI[stream].tag == DWORD_MASK) && (gPlpStateInfo.areaP2LD[stream].tag == DWORD_MASK))
        {
            if ((gPlpStateInfo.areaP2LI[stream].auCnt != 0) || (SYSINFO->d.MiscData.d.sporFullP2LICnt[stream] != 0) ||
                (gPlpStateInfo.areaP2LD[stream].auCnt != 0) || (SYSINFO->d.MiscData.d.sporFullP2LDCnt[stream] != 0))
            {
                ASSERT(0);
            }
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] stream|%2d minisru|0x%4x\n", stream, gPlpStateInfo.miniSru ));
            // check open Plmt's gP2LFlushAddr[stream] status

            PlacementMgr_t* plmtMgr;
            uint32_t       plmtID, firstPu;
            plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
            plmtMgr = &PLMTMGR(plmtID);

            if ((IS_CUR_PLMT_NEW(plmtID) == FALSE) && gP2LFlushAddr[stream] == DWORD_MASK)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[P2L SPOR] Pop P2L Buff ST|%d\n", stream));
                gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                firstPu = 0;
                while ((CHK_PU_VALID(firstPu, stream) == FALSE) || (firstPu == gBadDieInfo[stream].raidDie))
                {
                    firstPu++;
                }
                if ((plmtMgr->paaL.page == 0) && (plmtMgr->puIdx == firstPu))
                {
                    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt = SRU_VAC(plmtMgr->paaL.ru);
                    #if (VPINFO_ENABLE)
                    // 4T 3PL handle
                    uint32_t p3Cnt, maxPuNum, p3VacCnt;
                    maxPuNum = (gBadDieInfo[stream].maxDieCnt + 1); // add Raid die
                    p3Cnt    = (maxPuNum - gSRUFullPlaneCnt[plmtMgr->paaL.ru]);
                    p3VacCnt = p3Cnt * gNfInfo.numFrag * TLC_PAGE_NUM;
                    gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt += p3VacCnt;
                    Debug_Log(cLogSpor, cLogInfo, ("[P2L SPOR] ST|%d MaxPuNum|%02x p3Cnt|%d VAC|%d\n", stream, maxPuNum, p3Cnt, p3VacCnt));
                    #endif
                    Debug_Log(cLogSpor, cLogInfo, ("[P2L SPOR] Set Total Cnt ST|%d PU|%02x VAC|%d\n", stream, firstPu, SRU_VAC(plmtMgr->paaL.ru)));
                    #if (PLP_TRACELOG)
                    TracelogPlpCommon_t traceLog = {0};
                    traceLog.dw[0] = stream;
                    traceLog.dw[1] = SRU_VAC(plmtMgr->paaL.ru);
                    TRACELOG_RECORD_INFO(cTrBuffPlpP2LSetVac, &traceLog, sizeof(uint32_t) * 2);
                    #endif
                }
            }
            continue;
        }
        else
        {
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] stream|%2d minisru|0x%4x\n", stream, gPlpStateInfo.miniSru ));
        }

        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L INFO: auCnt|%3d FullInfoCnt|%2d startPaa|0x%8x bufAddr|0x%8x tag|0x%8x\n",
            gPlpStateInfo.areaP2LI[stream].auCnt,     SYSINFO->d.MiscData.d.sporFullP2LICnt[stream],
            gPlpStateInfo.areaP2LI[stream].startPaa,  gPlpP2lInfoBuff,
            gPlpStateInfo.areaP2LI[stream].tag ));
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L Data: auCnt|%3d FullInfoCnt|%2d startPaa|0x%8x bufAddr|0x%8x tag|0x%8x\n",
            gPlpStateInfo.areaP2LD[stream].auCnt,     SYSINFO->d.MiscData.d.sporFullP2LDCnt[stream],
            gPlpStateInfo.areaP2LD[stream].startPaa,  gPlpP2lDataBuff,
            gPlpStateInfo.areaP2LD[stream].tag ));

        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        // P2LI
        traceLog.dw[0] = gPlpStateInfo.areaP2LI[stream].auCnt;
        traceLog.dw[1] = SYSINFO->d.MiscData.d.sporFullP2LICnt[stream];
        traceLog.dw[2] = gPlpStateInfo.areaP2LI[stream].startPaa.all;
        traceLog.dw[3] = (uint32_t)gPlpP2lInfoBuff;
        traceLog.dw[4] = gPlpStateInfo.areaP2LI[stream].tag;
        traceLog.dw[5] = stream;
        TRACELOG_RECORD_INFO(cTrBuffPlpP2LIHead, &traceLog, sizeof(uint32_t) * 6);

        // P2LD
        traceLog.dw[0] = gPlpStateInfo.areaP2LD[stream].auCnt;
        traceLog.dw[1] = SYSINFO->d.MiscData.d.sporFullP2LDCnt[stream];
        traceLog.dw[2] = gPlpStateInfo.areaP2LD[stream].startPaa.all;
        traceLog.dw[3] = (uint32_t)gPlpP2lDataBuff;
        traceLog.dw[4] = gPlpStateInfo.areaP2LD[stream].tag;
        traceLog.dw[5] = stream;
        TRACELOG_RECORD_INFO(cTrBuffPlpP2LDHead, &traceLog, sizeof(uint32_t) * 6);
        #endif

        gPlpP2LICnt[stream] = SYSINFO->d.MiscData.d.sporFullP2LICnt[stream];
        if (gPlpStateInfo.areaP2LI[stream].tag == PLP_TAG_P2LINFO)
        {
            uint32_t diff = (gPlpStateInfo.areaP2LI[stream].auCnt - (gPlpP2LICnt[stream] * P2L_PU_PER_AUCNT));
            if ((diff == 0) || (diff == MAX_SLC_AU_PER_DIE)) // 8-0, 24-24, 32-24
            {
                if ((gPlpStateInfo.areaP2LI[stream].auCnt != MAX_SLC_AU_PER_DIE) &&
                    (gPlpStateInfo.areaP2LI[stream].auCnt != P2L_PU_PER_AUCNT) &&
                    (gPlpStateInfo.areaP2LI[stream].auCnt != (P2L_PU_PER_AUCNT + MAX_SLC_AU_PER_DIE)))
                {
                    ASSERT(0);
                }
            }
            else
            {
                ASSERT(0);
            }
        }
        else
        {
            if ((gPlpStateInfo.areaP2LI[stream].auCnt != 0) || (gPlpP2LICnt[stream] != 0))
            {
                ASSERT(0);
            }
        }

        gPlpP2LDCnt[stream] = SYSINFO->d.MiscData.d.sporFullP2LDCnt[stream];
        if (gPlpStateInfo.areaP2LD[stream].tag == PLP_TAG_P2LData)
        {
            uint32_t diff = (gPlpStateInfo.areaP2LD[stream].auCnt - (gPlpP2LDCnt[stream] * P2L_PU_PER_AUCNT));
            if ((diff >= 0) && (diff <= P2L_PU_PER_AUCNT)) // 5 - 0, 24 - 0, 24-24, 25-24, 48-24, 48-48
            {
                if (gPlpStateInfo.areaP2LD[stream].auCnt == 0)
                {
                    ASSERT(0);
                }
            }
            else
            {
                ASSERT(0);
            }
        }
        else
        {
            if ((gPlpStateInfo.areaP2LD[stream].auCnt != 0) || (gPlpP2LDCnt[stream] != 0))
            {
                ASSERT(0);
            }
        }

        uint32_t offset = 0;
        uint32_t aduSize = 0;
        uint16_t lastTblDie = WORD_MASK;
        uint32_t totalCnt   = DWORD_MASK;
        #if (METADATA_FUNC_SUPPORT == TRUE)
        #if (CHECK_VALID_STREAM)
        if (stream == GC_STREAM_ID) {ASSERT(gGcOpenRuStream < NORMAL_STREAM_COUNT);}
        else {ASSERT(stream < NORMAL_STREAM_COUNT);}
        #endif
        aduSize = (stream != GC_STREAM_ID) ? gStreamSsdSize[stream] : gStreamSsdSize[gGcOpenRuStream];
        #else
        aduSize = ADU_SIZE;
        #endif

        // 1. inside one sru
        if ((gPlpStateInfo.areaP2LI[stream].auCnt < P2L_PU_PER_AUCNT) &&
            (gPlpStateInfo.areaP2LI[stream].auCnt > 0))
        {
            // 1.1 read Full Data and Part Data
            if (gPlpStateInfo.areaP2LD[stream].tag == PLP_TAG_P2LData)
            {
                Buffer_SporP2lDataRebuild(stream);
            }

            // 1.2 read Part Info
            Buffer_ReadFromNand(gPlpStateInfo.areaP2LI[stream].startPaa, gPlpStateInfo.miniSru,
                (uint64_t)gPlpP2lInfoBuff, 0, gPlpStateInfo.areaP2LI[stream].auCnt, false, stream);
            // Debug_Log(cLogSpor, cLogInfo, ("[SPOR Buf] ReadFromNand Info after!---------------------------\n"));
            // Buffer_DumpBuffer((uint32_t)gPlpP2lInfoBuff, 1); // gPlpStateInfo.areaP2LI[stream].auCnt

            MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]), (uint8_t*)(&gPlpP2lInfoBuff[0]),
                sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);

            gUpdateIdx[stream]   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
            gP2LFlushCnt[stream] = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Inside partInfo\n"));

            // 1.3 copy Part Data
            if ((gPlpStateInfo.areaP2LD[stream].tag == PLP_TAG_P2LData) &&
                ((gPlpStateInfo.areaP2LD[stream].auCnt - (gPlpP2LDCnt[stream] * P2L_PU_PER_AUCNT)) > 0))
            {
                offset = ((MAX_PL_PER_RU * gNfInfo.numProgUnit) * aduSize * gPlpP2LDCnt[stream]);
                gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                MEM_COPY((uint8_t*)(gP2LFlushAddr[stream]),
                    (uint8_t*)(&gPlpP2lDataBuff[offset]), PLMT_OPEN_STREAM_FMT_16K(stream) * (gNfInfo.numPlane * gNfInfo.numProgUnit)); // 96k;
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Inside partData\n"));
            }

            // 1.4 only for debug
            #if (SPOR_P2L_DEBUG_LOG == TRUE)
            lastTblDie = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
            totalCnt   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt;

            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gUpdateIdx  |%6d\n", gUpdateIdx[stream] ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: lastTblDie  |%6d\n", lastTblDie ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LFlushCnt|%6d\n", gP2LFlushCnt[stream] ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: totalCnt    |%6d\n", totalCnt ));
            for(uint8_t i = 0; i < gP2LFlushCnt[stream]; i++)
            {
                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LInfo[%2d]|%8x\n", i, gP2LInfo[P2L_INFO_ID(stream, i)] ));
            }

            for (uint32_t fullDataIdx = 0; fullDataIdx < gPlpP2LDCnt[stream]; fullDataIdx++)
            {
                Paa_t dataPba = (Paa_t)SYSINFO->d.MiscData.d.P2LDataPba[fullDataIdx + (stream * MAX_FULL_P2LD_CNT)];
                P2LPba4B_t chkPba = {0};
                chkPba.pageType = (dataPba.b.page % gNfInfo.numProgUnit);
                chkPba.plane    = dataPba.b.plane;
                chkPba.block    = dataPba.b.block;
                chkPba.wl       = (dataPba.b.page / gNfInfo.numProgUnit);
                chkPba.die      = LEH_TO_DIE(dataPba.b.lun, dataPba.b.ce, dataPba.b.ch);

                uint32_t flushCnt = (gP2LFlushCnt[stream] - gPlpP2LDCnt[stream] + fullDataIdx);
                P2LPba4B_t lastPba = gP2LInfo[P2L_INFO_ID(stream, flushCnt)].pba;

                if (chkPba.all32 != lastPba.all32)
                {
                    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: fullDataIdx|%2d ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                        fullDataIdx,
                        dataPba.b.ch,       dataPba.b.ce,       dataPba.b.lun,
                        dataPba.b.page,     dataPba.b.plane,    dataPba.b.block ));
                    Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: fullDataIdx|%2d die|%3d wl|%4d pT|%2d pL|%2d blk|%3d\n",
                        fullDataIdx, lastPba.die, lastPba.wl, lastPba.pageType, lastPba.plane, lastPba.block));
                    ASSERT(0);
                }
            }
            #endif
            #if (PLP_TRACELOG)
            traceLog.dw[0] = gUpdateIdx[stream];
            traceLog.dw[1] = lastTblDie;
            traceLog.dw[2] = gP2LFlushCnt[stream];
            traceLog.dw[3] = totalCnt;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LStatus, &traceLog, sizeof(uint32_t) * 4);
            #endif
        }
        // 2. across Sru
        else if ((gPlpStateInfo.areaP2LI[stream].auCnt >= P2L_PU_PER_AUCNT) &&
            (gPlpStateInfo.areaP2LI[stream].auCnt <= (P2L_PU_PER_AUCNT + MAX_SLC_AU_PER_DIE)))
        {
            // 2.1 read Full Data and Part Data
            if (gPlpStateInfo.areaP2LD[stream].tag == PLP_TAG_P2LData)
            {
                Buffer_SporP2lDataRebuild(stream); // include 1 sru p2l_data and 2 sru p2l_data
            }

            // 2.2 read Full Info and Part Info
            Buffer_ReadFromNand(gPlpStateInfo.areaP2LI[stream].startPaa, gPlpStateInfo.miniSru,
                (uint64_t)gPlpP2lInfoBuff, 0, gPlpStateInfo.areaP2LI[stream].auCnt, false, stream);
            // Debug_Log(cLogSpor, cLogInfo, ("[SPOR Buf] ReadFromNand after!---------------------------\n"));
            // Buffer_DumpBuffer((uint32_t)gPlpP2lInfoBuff, gPlpStateInfo.areaP2LI[stream].auCnt/16);

            uint32_t plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
            Paa_t    infoPba = (Paa_t)SYSINFO->d.MiscData.d.P2LInfoPba[stream];
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                infoPba.b.ch,       infoPba.b.ce,       infoPba.b.lun,
                infoPba.b.page,     infoPba.b.plane,    infoPba.b.block ));
            #if (PLP_TRACELOG)
            TracelogPlpCommon_t traceLog = {0};
            traceLog.dw[0] = infoPba.b.ch;
            traceLog.dw[1] = infoPba.b.ce;
            traceLog.dw[2] = infoPba.b.lun;
            traceLog.dw[3] = infoPba.b.page;
            traceLog.dw[4] = infoPba.b.plane;
            traceLog.dw[5] = infoPba.b.block;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LI, &traceLog, sizeof(uint32_t) * 6);
            #endif
            gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
            MEM_COPY((uint8_t*)gP2LFlushAddr[stream], (uint8_t*)(&gPlpP2lInfoBuff[0]),
                PLMT_OPEN_STREAM_FMT_16K(stream) * (gNfInfo.numPlane * gNfInfo.numProgUnit));

            P2L_SporRebuildFlush(&infoPba, stream, plmtID); // infoRebuild
            gP2LFlushAddr[stream] = DWORD_MASK;
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Across fullInfo\n"));

            #if (SPOR_P2L_SET_ERROR == TRUE)
            uint32_t sru = infoPba.b.block;
            SRU_NODE_ERR_ST(sru) = GC_ERROR_H;
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR] GC_ERROR_H Close: sru|%4x status|%2d-----------------------------\n",
                sru, SRU_NODE_ERR_ST(sru)));
            #endif

            // 2.3 only for debug
            #if (SPOR_P2L_DEBUG_LOG == TRUE)
            #if (VPINFO_ENABLE)
            uint32_t planeCnt, die;
            die      = LEH_TO_DIE(infoPba.b.lun, infoPba.b.ce, infoPba.b.ch);
            planeCnt = PU_RU_NODE_V_PLCNT(die, infoPba.b.block);
            offset   = (((planeCnt * gNfInfo.numProgUnit) - 1) * aduSize); // gNfInfo.numFrag = u32
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: SRU|%03x pu|%02x PC|%d\n", infoPba.b.block, die, planeCnt));
            #else
            offset = (((MAX_PL_PER_RU * gNfInfo.numProgUnit) - 1) * aduSize); // gNfInfo.numFrag = u32
            #endif
            MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]), (uint8_t*)(&gPlpP2lInfoBuff[offset]),
                sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);

            gUpdateIdx[stream]     = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
            lastTblDie             = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
            gP2LFlushCnt[stream]   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;
            totalCnt               = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt;

            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gUpdateIdx  |%6d\n", gUpdateIdx[stream] ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: lastTblDie  |%6d\n", lastTblDie ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LFlushCnt|%6d\n", gP2LFlushCnt[stream] ));
            Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: totalCnt    |%6d\n", totalCnt ));
            for(uint8_t i = 0; i < gP2LFlushCnt[stream]; i++)
            {
                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LInfo[%2d]|%8x\n", i, gP2LInfo[P2L_INFO_ID(stream, i)] ));
            }

            P2LPba4B_t chkPba = {0};
            chkPba.pageType = (infoPba.b.page % gNfInfo.numProgUnit);
            chkPba.plane    = infoPba.b.plane;
            chkPba.block    = infoPba.b.block;
            chkPba.wl       = (infoPba.b.page / gNfInfo.numProgUnit);
            chkPba.die      = LEH_TO_DIE(infoPba.b.lun, infoPba.b.ce, infoPba.b.ch);
            P2LPba4B_t lastPba = gP2LInfo[P2L_INFO_ID(stream, gP2LFlushCnt[stream] - 1)].pba;

            if (chkPba.all32 != lastPba.all32)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                    infoPba.b.ch,       infoPba.b.ce,       infoPba.b.lun,
                    infoPba.b.page,     infoPba.b.plane,    infoPba.b.block ));
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: die|%3d wl|%4d pT|%2d pL|%2d blk|%3d\n",
                    lastPba.die, lastPba.wl, lastPba.pageType, lastPba.plane, lastPba.block));
                ASSERT(0);
            }
            #endif //------------------------------------------------------------------------------------------
            #if (PLP_TRACELOG)
            traceLog.dw[0] = gUpdateIdx[stream];
            traceLog.dw[1] = lastTblDie;
            traceLog.dw[2] = gP2LFlushCnt[stream];
            traceLog.dw[3] = totalCnt;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LStatus, &traceLog, sizeof(uint32_t) * 4);
            #endif

            // 2.4 copy Part Info
            if ((gPlpStateInfo.areaP2LI[stream].tag == PLP_TAG_P2LINFO) &&
                ((gPlpStateInfo.areaP2LI[stream].auCnt - (gPlpP2LICnt[stream] * P2L_PU_PER_AUCNT)) > 0))
            {
                offset = ((MAX_PL_PER_RU * gNfInfo.numProgUnit) * aduSize);
                MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]), (uint8_t*)(&gPlpP2lInfoBuff[offset]),
                    sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);

                gUpdateIdx[stream]   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_PU)].all32;
                gP2LFlushCnt[stream] = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].infoIdx;
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Across partInfo\n"));
            }
            else
            {
                gUpdateIdx[stream] = gP2LFlushCnt[stream] = 0;
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Only One Full P2L \n"));
            }

            // 2.5 copy Part Data
            if ((gPlpStateInfo.areaP2LD[stream].tag == PLP_TAG_P2LData) &&
                ((gPlpStateInfo.areaP2LD[stream].auCnt - (gPlpP2LDCnt[stream] * P2L_PU_PER_AUCNT)) > 0))
            {
                offset = ((MAX_PL_PER_RU * gNfInfo.numProgUnit) * aduSize * gPlpP2LDCnt[stream]);
                gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
                MEM_COPY((uint8_t*)(gP2LFlushAddr[stream]),
                    (uint8_t*)(&gPlpP2lDataBuff[offset]), PLMT_OPEN_STREAM_FMT_16K(stream) * (gNfInfo.numPlane * gNfInfo.numProgUnit)); // 96k;
                Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: Across partData\n"));
            }

            // 2.6 only for debug
            #if (SPOR_P2L_DEBUG_LOG == TRUE)
            if ((gPlpStateInfo.areaP2LI[stream].tag == PLP_TAG_P2LINFO) &&
                ((gPlpStateInfo.areaP2LI[stream].auCnt - (gPlpP2LICnt[stream] * P2L_PU_PER_AUCNT)) > 0))
            {
                offset = ((MAX_PL_PER_RU * gNfInfo.numProgUnit) * aduSize);

                MEM_COPY((uint8_t*)(&gP2LInfo[P2L_INFO_ID(stream, 0)]), (uint8_t*)(&gPlpP2lInfoBuff[offset]),
                    sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM);

                lastTblDie = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_LAST_PU)].all32;
                totalCnt   = gP2LInfo[P2L_INFO_ID(stream, P2L_TLC_INFO_TOTAL_IDX)].totalCnt;

                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gUpdateIdx  |%6d\n", gUpdateIdx[stream] ));
                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: lastTblDie  |%6d\n", lastTblDie ));
                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LFlushCnt|%6d\n", gP2LFlushCnt[stream] ));
                Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: totalCnt    |%6d\n", totalCnt ));
                for(uint8_t i = 0; i < gP2LFlushCnt[stream]; i++)
                {
                    Debug_Log( cLogSpor, cLogInfo, ("[SPOR] P2L: gP2LInfo[%2d]|%8x\n", i, gP2LInfo[P2L_INFO_ID(stream, i)] ));
                }

                for (uint32_t fullDataIdx = 0; fullDataIdx < gPlpP2LDCnt[stream]; fullDataIdx++)
                {
                    Paa_t dataPba = (Paa_t)SYSINFO->d.MiscData.d.P2LDataPba[fullDataIdx + (stream * MAX_FULL_P2LD_CNT)];
                    P2LPba4B_t chkPba = {0};
                    chkPba.pageType = (dataPba.b.page % gNfInfo.numProgUnit);
                    chkPba.plane    = dataPba.b.plane;
                    chkPba.block    = dataPba.b.block;
                    chkPba.wl       = (dataPba.b.page / gNfInfo.numProgUnit);
                    chkPba.die      = LEH_TO_DIE(dataPba.b.lun, dataPba.b.ce, dataPba.b.ch);

                    uint32_t flushCnt = (gP2LFlushCnt[stream] - gPlpP2LDCnt[stream] + fullDataIdx);
                    P2LPba4B_t lastPba = gP2LInfo[P2L_INFO_ID(stream, flushCnt)].pba;

                    if (chkPba.all32 != lastPba.all32)
                    {
                        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: fullDataIdx|%2d ch|%2d ce|%2d lun|%2d page|%2d pL|%2d blk|%3d\n",
                            fullDataIdx,
                            dataPba.b.ch,       dataPba.b.ce,       dataPba.b.lun,
                            dataPba.b.page,     dataPba.b.plane,    dataPba.b.block ));
                        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] P2L: fullDataIdx|%2d die|%3d wl|%4d pT|%2d pL|%2d blk|%3d\n",
                            fullDataIdx, lastPba.die, lastPba.wl, lastPba.pageType, lastPba.plane, lastPba.block));
                        ASSERT(0);
                    }
                }
            }
            #endif
            #if (PLP_TRACELOG)
            traceLog.dw[0] = gUpdateIdx[stream];
            traceLog.dw[1] = lastTblDie;
            traceLog.dw[2] = gP2LFlushCnt[stream];
            traceLog.dw[3] = totalCnt;
            TRACELOG_RECORD_INFO(cTrBuffPlpP2LStatus, &traceLog, sizeof(uint32_t) * 4);
            #endif
        }
        else
        {
            ASSERT(0);
        }

        // check open Plmt's gP2LFlushAddr[stream] status
        if ((IS_CUR_PLMT_NEW(PLMTID(CURR_PLMT_PU_ID, stream)) == FALSE) && gP2LFlushAddr[stream] == DWORD_MASK)
        {
            Debug_Log( cLogSpor, cLogInfo, ("[P2L SPOR] Pop P2L Buff ST|%d\n", stream));
            gP2LFlushAddr[stream] = P2L_FLUSH_JOB_ADDR(P2L_PopJob());
        }

        #if (SPOR_P2L_SET_ERROR == TRUE)
        uint32_t plmtID = PLMTID(CURR_PLMT_PU_ID, stream);;
        PlacementMgr_t* plmtMgr = &PLMTMGR(plmtID);
        SRU_NODE_ERR_ST(plmtMgr->paaL.ru) = GC_ERROR_H;
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] GC_ERROR_H Open: sru|%4x status|%2d-----------------------------\n",
            plmtMgr->paaL.ru, SRU_NODE_ERR_ST(plmtMgr->paaL.ru)));
        #endif

        #if (PLP_TRACELOG)
        Plp_TraceLogRecordPlpP2L(stream, gUpdateIdx[stream], lastTblDie, gP2LFlushCnt[stream], totalCnt);
        #endif
    }
}

DRAM_CODE static uint32_t Buffer_ChkPlpHistoryCnt(Paa_t* history)
{
    uint32_t historyCnt = 0;
    uint16_t maxCnt = ((PLP_HISTORY_SIZE - sizeof(PlpNorTag_t)) / sizeof(Paa_t));
    PlpNorTag_t* tag = (PlpNorTag_t*)(history + maxCnt);

    if ((tag->validTag == PLP_TAG_PLP) && (tag->SN == smSDNorSN))
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] History Get\n"));
        while (history->all != DWORD_MASK && historyCnt < maxCnt)
        {
            historyCnt++;
            history++;
        }
    }
    else if (tag->validTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] History Get SN|%d CurSN|%d\n", tag->SN, smSDNorSN));
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = tag->SN;
        TRACELOG_RECORD_INFO(cTrBuffPlpHistoryWrongSn, &traceLog, sizeof(uint32_t) * 1);
        #endif
        MEM_SET((void*)history, 0xFF, PLP_HISTORY_SIZE);
    }
    return historyCnt;
}

DRAM_CODE static void Buffer_SetPlpHistory(void)
{
    Paa_t*   history1;
    Paa_t*   history2;
    uint32_t historyCnt1, historyCnt2;

    // Chk flush history
    history1 = gPlpInitBuffer;
    history2 = (Paa_t*)(((uint32_t)gPlpInitBuffer) + PLP_HISTORY_SIZE);

    historyCnt1 = Buffer_ChkPlpHistoryCnt(history1);
    historyCnt2 = Buffer_ChkPlpHistoryCnt(history2);
    Debug_Log(cLogSpor, cLogInfo, ("[PLP ] HC|%d.%d\n",historyCnt1, historyCnt2));
    if ((historyCnt1 != 0) || (historyCnt2 != 0)) Buffer_DumpBuffer((uint32_t)gPlpInitBuffer, 4);

    if (historyCnt1 > historyCnt2)
    {
        gPlpInitHistory       = history1;
        gPlpInitRecordNorAddr = smPlpInitRecordNorAddr = SFH_PLPINIT_BYTE + PLP_HISTORY_SIZE;

    }
    else
    {
        gPlpInitHistory       = history2;
        gPlpInitRecordNorAddr = smPlpInitRecordNorAddr = SFH_PLPINIT_BYTE;
    }
    #if (PLP_TRACELOG)
    TracelogPlpCommon_t traceLog = {0};
    traceLog.dw[0] = historyCnt1;
    traceLog.dw[1] = historyCnt2;
    TRACELOG_RECORD_INFO(cTrBuffPlpHistory, &traceLog, sizeof(uint32_t) * 2);
    #endif
}

DRAM_CODE static void Buffer_SetPlpHistoryTag(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    PlpNorTag_t tag = {0};
    uint32_t addr;
    uint32_t size;
    uint16_t maxCnt = ((PLP_HISTORY_SIZE - sizeof(PlpNorTag_t)) / sizeof(Paa_t));
    Error_t  errorSpi   = cEcNoError;

    tag.validTag = PLP_TAG_PLP;
    tag.SN       = smSDNorSN;
    size         = sizeof(Paa_t);
    addr         = gPlpInitRecordNorAddr + (maxCnt * size);
    errorSpi     = HalSflash_Program(deviceId, (void*)&tag, addr, sizeof(PlpNorTag_t), pSfDevices);
    if (errorSpi) ASSERT(0);
}

DRAM_CODE static void Buffer_PlpFilterFio(void)
{
    uint16_t pool;
    for (pool = FIO_REQ_POOL_WAIT_BE0_IPC; pool < FIO_REQ_POOL_HALT; pool++)
    {
        uint16_t reqCnt = gFioReqInfo->reqCnt[pool];
        while(reqCnt--)
        {
            FioReq_t* pReq;
            pReq = gFioReqInfo->head[pool];
            if (pReq->sq.css != BUFF2BE_P2LWRITE)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[PLP ] Error css|%d P|%d\n", pReq->sq.css, pool));
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = pReq->sq.css;
                traceLog.dw[1] = pool;
                TRACELOG_RECORD_INFO(cTrBuffPlpFilterFioFail, &traceLog, sizeof(uint32_t) * 2);
                #endif
                ASSERT(0);
            }
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] Get Req P|%d C|%d\n", pool, pReq->sq.css));
            // reset gFlushOrder if req in WAIT_BE pool
            if (pool >= FIO_REQ_POOL_WAIT_BE0_IPC && pool <= FIO_REQ_POOL_WAIT_BE2_IPC)
            {
                uint16_t die, orderOfst, servPu;
                uint8_t  stream;

                servPu    = pReq->plmtID / MAX_STREAM_NUM;
                stream    = pReq->plmtID - (servPu * MAX_STREAM_NUM);
                die       = pReq->reqHdr.die;
                orderOfst = die + (stream * gNfInfo.numDie);

                if (gFlushOrder[orderOfst] == 0)
                {
                    gFlushOrder[orderOfst] = gNfInfo.numPage - gNfInfo.numProgUnit;
                }
                else
                {
                    gFlushOrder[orderOfst] -= gNfInfo.numProgUnit;
                }
                // gFlushOrder[orderOfst] -= gNfInfo.numProgUnit;
                Debug_Log(cLogSpor, cLogInfo, ("[PLP ] Modify order D|%x of|%x or|%x\n", die, orderOfst, gFlushOrder[orderOfst]));
                #if (PLP_TRACELOG)
                TracelogPlpCommon_t traceLog = {0};
                traceLog.dw[0] = die;
                traceLog.dw[1] = orderOfst;
                traceLog.dw[2] = gFlushOrder[orderOfst];
                TRACELOG_RECORD_INFO(cTrBuffPlpOrderModify, &traceLog, sizeof(uint32_t) * 3);
                #endif
            }
            FIO_PopReq(pool, pReq);
            FIO_PushReq(FIO_REQ_POOL_SPOR_ORDER_HFLUSH, pReq);
        }
    }
}

DRAM_CODE static void Buffer_SporRebuild(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    PlpAreaInfo_t* areaInfo;
    uint32_t addr    = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * smSDNorSlot);
    Error_t  error   = cEcNoError;
    uint32_t size    = sizeof(PlpStateInfo_t);
    uint16_t retryCount = 3;

    gPlpRaidIssue = 0;
    smBufferRebuildDone = FALSE;

    gPlpP2lInfoBuff = (uint32_t*) DDR_AllocBuffer("gPlpP2lInfoBuff" ,  MAX_SLC_SIZE_PER_DIE_AUFMT * 4, 8); // 32k * 4 (most 1 TLC + 1 SLC (total 4 SLC) noflush P2L info per stream)
    gPlpP2lDataBuff = (uint32_t*) DDR_AllocBuffer("gPlpP2lDataBuff" ,  MAX_TLC_SIZE_PER_DIE_AUFMT * 3, 8); // 96k * 3 (most 3 noflush P2L data per stream)
    gPlpInitBuffer  = (Paa_t*)    DDR_AllocBuffer("gPlpInitHistory" ,  SFH_PLPINIT_COUNT * SFLASH_SIZE_SECTOR, 8);
    MEM_CLR(gPlpP2lInfoBuff, MAX_SLC_SIZE_PER_DIE_AUFMT * 4);
    MEM_CLR(gPlpP2lDataBuff, MAX_TLC_SIZE_PER_DIE_AUFMT * 3);
    MEM_CLR(gPlpInitBuffer, SFH_PLPINIT_COUNT * SFLASH_SIZE_SECTOR);
    MEM_SET(gPlpP2lInfoBuff, 0xFF, MAX_SLC_SIZE_PER_DIE_AUFMT * 4);
    MEM_SET(gPlpP2lDataBuff, 0xFF, MAX_TLC_SIZE_PER_DIE_AUFMT * 3);

    error = HalSflash_Read(deviceId, (void*)&gPlpStateInfo, addr, size, pSfDevices); // read plpState in NOR
    error = HalSflash_Read(deviceId, (void*)gPlpInitBuffer, SFH_PLPINIT_BYTE, SFH_PLPINIT_COUNT * SFLASH_SIZE_SECTOR, pSfDevices); // read plpInitHistory in NOR
    if(error)
    {
        #if (PLP_FAIL_FACTOR)
        DebugDump_Trigger(MAIN_STOP_TOC_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
        ASSERT(0);
    }
    #if (PLP_TRACELOG)
    Plp_TraceLogRecordPlpState();
    #endif
    // Set PLP init history
    Buffer_SetPlpHistory();
    ASSERT(gPlpInitRecordNorAddr != NULL);
    error |= HalSflash_EraseSector(deviceId, gPlpInitRecordNorAddr, PLP_HISTORY_SECTOR, retryCount, pSfDevices);
    if(error)ASSERT(0);
    Buffer_SetPlpHistoryTag();

    if(gPlpStateInfo.stateTag == PLP_TAG_PLP)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR BUFF] SPOR event detected, start to rebuild\n"));
        // ToDo: Implement rebuild flow
        Debug_Log(cLogSpor, cLogInfo,("[SPOR BUFF] stateTag|%x MiniSru|%x\n", gPlpStateInfo.stateTag, gPlpStateInfo.miniSru));
        areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
        for(uint8_t idx = 0; idx < (PLP_AREA_TOTAL_CNT); idx++)
        {
            if(areaInfo[idx].tag != DWORD_MASK)
            {
                #if (PLP_TRACELOG)
                Plp_TraceLogRecordPlpArea(idx, (PlpAreaInfo_t*)&areaInfo[idx]);
                #endif
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] Area[%02x] Tag|%x aucnt|%04x Paa|%x\n", idx, areaInfo[idx].tag,
                areaInfo[idx].auCnt,  areaInfo[idx].startPaa));
            }
        }

        //Get GC stream
        PlacementMgr_t* plmtMgr;
        uint32_t        plmtID, gcDestRu;
        plmtID   = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
        plmtMgr  = &PLMTMGR(plmtID);
        gcDestRu = plmtMgr->paaL.ru;
        if (gcDestRu != INVALID_RU)
        {
            gGcOpenRuStream = SRU_NODE_STRM(gcDestRu);
        }
        #if (PLP_TRACELOG)
        TracelogPlpCommon_t traceLog = {0};
        traceLog.dw[0] = gGcOpenRuStream;
        TRACELOG_RECORD_INFO(cTrBuffPlpGcOpenStream, &traceLog, sizeof(uint32_t) * 1);
        #endif
        // RAID rebuild
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        Buffer_RaidRebuild();
        #endif

        #if (LUT_RAID_ENABLE) /* OneBinOK */
        Buffer_FtlRaidRebuild(TRUE);
        #endif

        // Let P2L rebuild first, avoid P2L wl between host write wl and lead to orderFlush hang
        // P2L rebuild
        Buffer_SporP2lRebuild();

        // Clean All FIO pool
        if (gFioReqInfo->reqWaitBmap)
        {
            Buffer_PlpFilterFio();
        }
        ASSERT(gFioReqInfo->reqWaitBmap == 0);
        // Write BUFF rebuild
        Buffer_WriteBufferRebuild(); // host data and GC dummy

        // Handle P2L updateIdx if GC open block change head PU
        if (gPlpGcOfst)
        {
            ASSERT(gPlpGcOfst<=gUpdateIdx[GC_STREAM_ID]);
            gUpdateIdx[GC_STREAM_ID] -= gPlpGcOfst;
            Debug_Log( cLogSpor, cLogInfo, ("[P2L SPOR] New gUpdateIdx|%6d Gcofst|%6d\n", gUpdateIdx[GC_STREAM_ID], gPlpGcOfst));
        }
    }
    else
    {
       Debug_Log(cLogSpor, cLogInfo,("[SPOR BUFF] No SPOR event detected\n"));
    }
}

DRAM_CODE void Buffer_PlpTest(uint32_t* param)
{
    PlacementMgr_t *plmtMgr;
    PaaL_t   paaL, paaLSys;
    bool     NM;
    uint32_t emptyBMP[PU_BMP_SIZE_WL];
    uint32_t ofst, plmtID;
    uint16_t pu, puStream, bufIdx, sRu, sRuCur, sRuSys;
    uint8_t  stream;
    static uint8_t enableFwia = TRUE;

    if (param[0] == 0)
    {
        D_PRINTF("blk|%04x pa|%04x d|%04x p|%04x\n", gPlpSPORInfo.blk, gPlpSPORInfo.page, gPlpSPORInfo.die, gPlpSPORInfo.plane);
        D_PRINTF("miniSru|%04x pT|%02x RD|%02x RW|%04x\n", gPlpStateInfo.miniSru, gPlpStateInfo.plpType, gPlpStateInfo.plpLastRaidDie, gPlpStateInfo.plpLastRaidWl);
        D_PRINTF("PF H|%02x GC|%02x CD H|%x GC|%x\n", gPauseFlush[HOST_FLUSH_STREAM_ID], gPauseFlush[GC_FLUSH_STREAM_ID], gChkDie[HOST_FLUSH_STREAM_ID], gChkDie[GC_FLUSH_STREAM_ID]);
        PlpAreaInfo_t* areaInfo = (PlpAreaInfo_t*)(((uint32_t)&gPlpStateInfo) + PLP_HEADER_AREA_SIZE); // move to first areaInfo
        for(uint8_t idx = 0; idx < (2 + (MAX_STREAM_NUM * 3) + 6); idx++)
        {
            if(areaInfo[idx].tag != DWORD_MASK)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[BUFF] A[%02x] T|%x ac|%04x Pa|%x\n", idx, areaInfo[idx].tag,
                areaInfo[idx].auCnt,  areaInfo[idx].startPaa));
            }
        }
        D_PRINTF("sPSS|%3x sPDLD0|%1x sPDLD1|%1x\n", smPlpSporStage, smPlpData0L2PDone, smPlpData1L2PDone);
        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            D_PRINTF("i|%d BF|%d LF|%d PA|%d RR|%d BE|%d.%d\n", idx, smPlpBufFreCnt[idx], smPlpLutFreCnt[idx],
                smPlpBufParityCnt[idx], smPlpBufRRCnt[idx], gMediaReqCnt[idx], gPlpMediaReqCnt[idx]);
        }
        D_PRINTF("SPI CNT|%d\n", SFH_TOTALSECTOR_USED_COUNT);
        D_PRINTF("Mrk|%2x INFO|%2x INIT|%2x SN|%d\n", smMrkNorSlot, smSDNorSlot, smPlpInitNorSlot, smSDNorSN);
        D_PRINTF("GC STO|%d STC|%d\n", gGcOpenRuStream, gGcCloseRuStream);
        #if (PLP_SERVICE_LOOP_TEST)
        D_PRINTF("sSFP|%01x\n", smStopFakePlp);
        #endif
    }
    if (param[0] == 2)
    {
        gPlpLoop = gPlpLoop ? FALSE : TRUE;
        #if (PLP_SERVICE_LOOP_TEST)
        smStopFakePlp = !gPlpLoop;
        D_PRINTF("[Plp ] PL|%01x SF|%01x\n", gPlpLoop, smStopFakePlp);
        #endif
        fakePlpCnt = 0;
        return;
    }

    if (param[0] == 5)
    {
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Start Power Loss Test\n"));
        gPlpIrq = TRUE;
        smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
        smNormalSDCplt = FALSE;
        Debug_Log(cLogPlp, cLogInfo, ("[PLP ] Set Plp Discharge Flag\n"));
        return;
    }
    if (param[0] == 6)
    {
        uint32_t wrPointer;
        enableFwia = enableFwia ? FALSE : TRUE;
        HalNvme_FwiaEnable(enableFwia);
        return;
    }

    if (param[0] == 7)
    {
        Buffer_SporRebuild();
        return;
    }

    if (param[0] == 8) // stop BE & setting GPIO // plptest 8
    {
        gStopBe = gStopBe ? FALSE : TRUE;
        D_PRINTF("[Plp] StopBe|%01x\n", gStopBe);
        return;
    }
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (param[0] == 9)
    {
        // debug log
        for(uint8_t idx=0; idx<RAID_MAX_REQ_NUM; idx++)
        {
            Debug_Log(cLogSpor, cLogInfo,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x Pool|%02x poolIdx|%02x\n",
            idx, SYSINFO->d.MiscData.d.raidInfo[idx].wlIdx, SYSINFO->d.MiscData.d.raidInfo[idx].sRuIdx,
            SYSINFO->d.MiscData.d.raidInfo[idx].raidGroup, SYSINFO->d.MiscData.d.raidInfo[idx].reqDoneCnt,
            SYSINFO->d.MiscData.d.raidInfo[idx].nextIdx, SYSINFO->d.MiscData.d.raidInfo[idx].pool,
            SYSINFO->d.MiscData.d.raidInfo[idx].poolIdx));
            Debug_Log(cLogSpor, cLogInfo,("[BUFF] idx[%02x] wl|%04x sRu|%04x Group|%02x DCnt|%02x Next|%02x\n",
            idx, gRaidReqBuf[idx].wlIdx, gRaidReqBuf[idx].sRuIdx,
            gRaidReqBuf[idx].raidGroup, gRaidReqBuf[idx].reqDoneCnt,
            gRaidReqBuf[idx].next->raidGroup));
        }
        for(uint8_t pool=0; pool<RAID_REQ_POOL_COUNT; pool++)
        {
            Debug_Log(cLogSpor, cLogInfo,("[BUFF] pool[%02x] head|%04x tail|%04x Cnt|%02x\n",
            pool, gRaidReqInfo->head[pool]->raidGroup, gRaidReqInfo->tail[pool]->raidGroup,
            gRaidReqInfo->reqCnt[pool]));
        }
        return;
    }
    #endif
    if (param[0] == 0xA)
    {
        smFwCommitDownLoadPostpone = smFwCommitDownLoadPostpone ? FALSE : TRUE;
        D_PRINTF("[Plp] smFwCommitDownLoadPostpone|%01x\n", smFwCommitDownLoadPostpone);
        return;
    }
    if (param[0] == 0xE)
    {
        #if (PLP_FAIL_FACTOR)
        DebugDump_PrintPlpExDump(param[1]);
        #endif
        return;
    }

    if (param[0] == 0x66)
    {
        uint32_t srcRu = param[1];
        P2LInfo_t* P2LInfoRead;
        P2LInfoRead = &gP2LTlcInfo[(srcRu * MAX_P2L_TABLE_ALL_NUM)];
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L ] DRAM SRU|0x%4X\n", srcRu));
        for(uint8_t i = 0; i < MAX_P2L_TABLE_ALL_NUM; i++)
        {
            Debug_Log(cLogMediaFtlLut , cLogInfo, ("[P2L] Idx|%3d Pba|%8X wl|%3d pl|%1d blk|%4X die|%3X PT|%1d\n", i, P2LInfoRead[i].pba.all32,P2LInfoRead[i].pba.wl,
                                                P2LInfoRead[i].pba.plane,
                                                P2LInfoRead[i].pba.block,
                                                P2LInfoRead[i].pba.die,
                                                P2LInfoRead[i].pba.pageType));
        }
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X TotalCnt|%8X\n", P2L_TLC_INFO_TOTAL_IDX     , P2LInfoRead[P2L_TLC_INFO_TOTAL_IDX], gP2LCheck.totalCnt));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X\n"             , P2L_TLC_INFO_LAST_PU       , P2LInfoRead[P2L_TLC_INFO_LAST_PU] ));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] Idx[%3d]|%8X\n"             , P2L_TLC_INFO_TOTAL_IDX     , P2LInfoRead[P2L_TLC_INFO_TOTAL_IDX]));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[P2L] ---------------------------------------------------\n"));
    }

    if (param[0] == 0xFF)
    {
        #if (DEBUGDUMP_ENABLE == TRUE)
        DebugDump_Trigger(MAIN_STOP_TOC_READ_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
    }
}
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
DRAM_CODE static void Buffer_WorkLoadLog(BufferMsg_t* pMsg)
{
    WLL_t* pWLL      = (WLL_t*)(HW_DDR_R8WORKLOADLOG_ADDR + (pMsg->localParam[0] * WLL_ENTRY_SIZE));
    WLL_t* pWllPrev  = (WLL_t*)(HW_DDR_R8WLLPREV_ADDR);

    //WLL (Buffer)
    BEGIN_MULTI_CS(cSpinLockWorkLoadLog);

    pWLL->safeShutdownCnt                   = SYSINFO->d.FtlData.d.porCnt;
    pWLL->unexpectedShutdownCnt             = SYSINFO->d.FtlData.d.sporCnt;
    pWLL->bootCntAfterSafeShutdown          = SYSINFO->d.FtlData.d.porCnt;
    pWLL->bootCntAfterUnexpectedShutdown    = SYSINFO->d.FtlData.d.sporCnt;
    pWLL->grownLogicalBadBlkCnt             = gBadBlockCnt;
    pWLL->eraseCnt_Tlc_total                = gTotalEc;
    pWLL->eraseStatusFailCnt_Tlc            = gEraseFailCnt;
    pWLL->programStatusFailCnt_Tlc_Blk      = gWriteFailCnt;

    smWllRecordInfo.wllRecordBitmap |= BIT(_CPU_FUNC_);
    END_MULTI_CS(cSpinLockWorkLoadLog);

    Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL] Buf: SafeSD|%d UnexpectedSD|%d gListCnt|%d eraseTlcTotal|%d eraseFailCnt|%d writeFailCnt|%d\n",
        pWLL->bootCntAfterSafeShutdown,
        pWLL->bootCntAfterUnexpectedShutdown,
        pWLL->grownLogicalBadBlkCnt,
        pWLL->eraseCnt_Tlc_total,
        pWLL->eraseStatusFailCnt_Tlc,
        pWLL->programStatusFailCnt_Tlc_Blk));

    gWllBufMsgCnt++;
    Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Record Finsih CPU|%d\n", _CPU_FUNC_));
}
#endif
