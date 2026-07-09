/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/
//=============================================================================
//
//! Garbage Collection
//=============================================================================
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemIo.h"
#include "MemAlloc.h"
#include "SharedVarsSoc.h"
#include "SysInfoTypes.h"
#include "NandPkg.h"
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
#include "PlacementCtrl.h"
#include "P2L.h"
#include "BufMgr.h"
#include "BufferMain.h"
#include "BufferProcessorIpc.h"
#include "DebugDump.h"
#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
#include "Raid.h"
#endif
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "LutMain.h"
#include "LutProcessorIpc.h"
#elif (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
#include "ProtocolProcessorIpc.h"
#endif
#include "reclainUnitManager.h"
#include "Gc.h"
#include "Xor.h"
#include "TraceLogRecord.h"

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function prototype definitions:
//-----------------------------------------------------------------------------
                    static  void    GC_MsgInit(uint32_t initial);
                    static  void    GC_ActBmpInit(uint32_t initial);
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                    static  void    GC_Idle(void);
                    static  void    GC_SelSrcRU(void);
                    static  void    GC_ForceCloseDest(void);
                    static  void    GC_AlocInfBuf(void);
                    static  void    GC_AlocDestRU(void);
                    static  void    GC_AccessP2lL2p(void);
                    static  void    GC_CalHostWeight(void);
                    static  void    GC_WaitFtl(void);
                    static  void    GC_StartRead(void);
                    static  void    GC_AduCopyLoop(void);
                    static  void    GC_WaitRelBlk(void);
                    static  void    GC_WaitAcrAllFinish(void);
                    static  void    GC_Loop(void);
                    static  void    GC_InitInfInfo(const uint16_t srcRu);
                    static  void    GC_SetInfSrcDone(const uint16_t srcRu, uint8_t type);
                    static  void    GC_SetQos(void);
                    static  void    GC_WearLevelingCalc(uint32_t sRu);
                    static  void    (*gCbfGC_Service[GC_ST_CNT]) (void) =
                                    {
                                        GC_Idle,            // Deciding when to start garbage collection
                                        GC_SelSrcRU,        // Source ru selection
                                        GC_ForceCloseDest,  // Force close destination ru
                                        GC_AlocInfBuf,      // Allocate gc in-flight read buffer
                                        GC_AlocDestRU,      // Destination ru allocation
                                        GC_AccessP2lL2p,    // Issue P2L/L2P access request to ftl
                                        GC_CalHostWeight,   // Setting Qos according to source ru valid au count
                                        GC_WaitFtl,         // Wait ftl read p2l & l2p done
                                        GC_StartRead,       // Starting gc read & write
                                        GC_AduCopyLoop,     // ADU copy loop
                                        GC_WaitRelBlk,      // Release block directly
                                        GC_WaitAcrAllFinish,// Wait acr job all finish
                                        GC_Loop,            // End loop
                                    };
#endif
//-----------------------------------------------------------------------------
//  Imported function prototype without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
GcActInfo_t         gGcActInfo;
#if (GC_PERF_MONITOR)
GcPerfMonitor_t     gGcPerfMon;
#endif
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
GcStateInfo_t       gGcStateInfo;
GcErrorInfo_t       gGcErrorInfo;
GcShutDown_t        gGcShutInfo;
GcInfInfo_t*        gGcInfInfo;
GcInfMgr_t          gGcInfMgr;
uint32_t            gGcProgFailDummy;
uint32_t            gGcRelEsn;
GcStatistic_t       gGcStatistic;
GcBootInfo_t        gGcBootInfo;
GcQosInfo_t         gGcLastQosInfo;
uint32_t            gGcWlChkRuCnt;
uint16_t            gGcNormalStreamCnt;
bool                gGcRePickSrcRu = FALSE;
bool                gGcShutdownHandlePause = FALSE;
uint16_t            gGcThres = 2;
GcEmergency_t       gGcEmergencyInfo = {0};
uint32_t            gPreReadCnt = 0;
uint32_t            gPreReadThresCnt = GC_PRE_READ_CNT;
uint32_t            gGcFloatCnt = 0;
#if (TEST_GCW_FAIL_AT_SHUTDOWN)
uint16_t            gGcForceFailPu = WORD_MASK;
#endif
#if (PLP_SERVICE_TEST)
uint16_t            gGcSporRelBufIdx;
extern bool         gPlpEvent;
#endif
#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
GcStatistic_t*      gGcStatistic;
GcL2pMsgInfo_t      gGcL2pMsgInfo;
GcL2pMsg_t*         gGcL2pMsg;
uint8_t*            gGcMsgProcCnt;
uint16_t            gAcrMaxCnt = ACR_MAX_SERVICE_CNT_PER_POOL;
#endif
GcWearLevelingSmartInfo_t gGcWllSmartInfo = {0};
uint32_t gGcSmartCnt = 0;

GC_PERF_GLOBAL_VARIABLE
//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

MODULE_SECTION_CODE_DRAM
//-----------------------------------------------------------------------------
/**
    GC - One time initialization

    @param[in]  InitMode
**/
//-----------------------------------------------------------------------------
void GC_OneTimeInit(InitBootMode_t initMode)
{
#if (_MEDIA_ == MEDIA_NAND && ENABLE_GC == TRUE)
    GC_GlobalVarAlloc();
    GC_GlobalVarInit(GC_INIT_BOOT);
#endif
}

//-----------------------------------------------------------------------------
/**
    GC - Global variable allocation
**/
//-----------------------------------------------------------------------------
void GC_GlobalVarAlloc(void)
{
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    gGcInfInfo          = (GcInfInfo_t*)    MEM_AllocDtcm(sizeof(GcInfInfo_t)       * GC_MAX_INF_RU_CNT                                     ,  8);
    smGcStatistic       = HalCpu_GetAxiAddr((uint64_t)&gGcStatistic);
    #if (VPINFO_ENABLE == TRUE)
    gGcStateInfo.pSrcVpInfo  = (VPINFO_t*)  MEM_AllocDtcm(sizeof(VPINFO_t)          * MAX_DIE_NUM                                           ,  8);
    gGcStateInfo.pDestVpInfo = (VPINFO_t*)  MEM_AllocDtcm(sizeof(VPINFO_t)          * MAX_DIE_NUM                                           ,  8);
    #endif
#elif ((_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) && (!CHK_FW_TYPE(FW_AGING)))
    #if (GC_LUT_PERF_MONITOR)
    gGcL2pMsg           = (GcL2pMsg_t*)     MEM_AllocItcm(sizeof(GcL2pMsg_t)        * GC_MAX_L2P_MSG_CNT                                    ,  8);
    #else
    gGcL2pMsg           = (GcL2pMsg_t*)     MEM_AllocDtcm(sizeof(GcL2pMsg_t)        * GC_MAX_L2P_MSG_CNT                                    ,  8);
    #endif
    gGcMsgProcCnt       = (uint8_t*)        MEM_AllocDtcm(sizeof(uint8_t)           * GC_MAX_L2P_MSG_CNT                                    ,  8);
    gGcStatistic        = (GcStatistic_t*)  smGcStatistic;
#endif
}

//-----------------------------------------------------------------------------
/**
    GC - Global variable initialization

    @param[in]  Level
**/
//-----------------------------------------------------------------------------
void GC_GlobalVarInit(uint16_t level)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    #if (VPINFO_ENABLE == TRUE)
    MEM_CLR(&gGcStateInfo           ,       (sizeof(GcStateInfo_t) - (sizeof(uint32_t) * 2)));
    #else
    MEM_CLR(&gGcStateInfo           ,       sizeof(GcStateInfo_t));
    #endif
    MEM_CLR(&gGcInfMgr              ,       sizeof(GcInfMgr_t));
    MEM_CLR(gGcInfInfo              ,       sizeof(GcInfInfo_t)     * GC_MAX_INF_RU_CNT);
    #if (VPINFO_ENABLE == TRUE)
    MEM_CLR(gGcStateInfo.pSrcVpInfo ,       sizeof(VPINFO_t)        * MAX_DIE_NUM);
    MEM_CLR(gGcStateInfo.pDestVpInfo,       sizeof(VPINFO_t)        * MAX_DIE_NUM);
    MEM_SET(gGcStateInfo.pSrcVpInfo , 0xFF, sizeof(VPINFO_t)        * MAX_DIE_NUM);
    MEM_SET(gGcStateInfo.pDestVpInfo, 0xFF, sizeof(VPINFO_t)        * MAX_DIE_NUM);
    #endif

    MEM_CLR(&gGcShutInfo            ,       sizeof(GcShutDown_t));
    MEM_CLR(&gGcErrorInfo           ,       sizeof(GcErrorInfo_t));
    MEM_CLR(&gGcStatistic           ,       sizeof(GcStatistic_t));
    MEM_CLR(&gGcRelEsn              ,       sizeof(uint32_t));
    MEM_CLR(&gGcProgFailDummy       ,       sizeof(uint32_t));

    GC_StateInfoInit(level);
    GC_InfMgrInit(level);
    gGcNormalStreamCnt = NORMAL_STREAM_COUNT;
    #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MEM_CLR(&gGcL2pMsgInfo          ,       sizeof(GcL2pMsgInfo_t));
    MEM_CLR(gGcL2pMsg               ,       sizeof(GcL2pMsg_t)      * GC_MAX_L2P_MSG_CNT);
    MEM_CLR(gGcMsgProcCnt           ,       sizeof(uint8_t)         * GC_MAX_L2P_MSG_CNT);
    #endif
    GC_MsgInit(level);
    GC_ActBmpInit(level);
    #if (GC_PERF_MONITOR)
    MEM_CLR(&gGcPerfMon, sizeof(GcPerfMonitor_t));
    #endif
}

//-----------------------------------------------------------------------------
/**
    GC - Message initialization

    @param[in]  Initial
**/
//-----------------------------------------------------------------------------
static void GC_MsgInit(uint32_t initial)
{
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    for (uint16_t idx = 0; idx < GC_MAX_L2P_MSG_CNT; idx++)
    {
        GC_L2pMsgPushTail(GC_MSG_POOL_FREE, &gGcL2pMsg[idx]);
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    GC - Activate bitmap initialization

    @param[in]  Initial
**/
//-----------------------------------------------------------------------------
static void GC_ActBmpInit(uint32_t initial)
{
    MEM_CLR(&gGcActInfo, sizeof(GcActInfo_t));
}

#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
//-----------------------------------------------------------------------------
/**
    GC - Init check specific pu's ru count

    @param[in]  Pu
    @param[out] Force trigger gc ru count
**/
//-----------------------------------------------------------------------------
static uint16_t GC_BootRuCheck(uint16_t pu)  //TODO : remove this function
{
    uint64_t totalSize, blkSize, capSize, onePuMaxCnt;
    uint16_t forceCnt, pool, totalCnt = 0, calPoolCnt, calPu, userRuCnt = 0, totalPu, ratio;
    bool     endCal = FALSE;

    capSize = E2EDISK_CAP;
    ratio   = 30;

    #if (VPINFO_ENABLE == TRUE)
    uint16_t calRu;
    #endif

    totalSize  = capSize * (100 + ratio) / 100;
    forceCnt   = GC_FORCE_CNT;

    for (pool = RU_STATE_FREE; pool < RU_STATE_MAX; pool++)
    {
        //Need to check
        if (pool != RU_STATE_DEFECT)
        {
            totalCnt   += PU_POOL_CNT(pu, pool);
            calPoolCnt  = PU_POOL_CNT(pu, pool);
            calPu       = 0;
            #if (VPINFO_ENABLE == TRUE)
            calRu       = PU_POOL_HEAD(calPu, pool);
            #endif
            totalPu     = MAX_DIE_NUM;

            while (calPoolCnt-- && endCal ==  FALSE)
            {
                ++userRuCnt;

                #if (VPINFO_ENABLE == TRUE)
                calRu   = PU_POOL_HEAD(calPu, pool);
                blkSize = ((PU_RU_NODE_V_PLCNT(calPu,calRu) * gNfInfo.numFrag * gNfInfo.numPage) * CACHE_DEFAULT_SIZE);
                #else
                blkSize = ((gNfInfo.numPlane * gNfInfo.numFrag * gNfInfo.numPage) * CACHE_DEFAULT_SIZE);
                #endif
                while (totalPu--)
                {
                    if (totalSize >= blkSize) totalSize -= blkSize;
                    else
                    {
                        totalSize = 0;
                        break;
                    }
                }

                if (totalSize == 0)
                {
                    endCal = TRUE;
                    if (totalPu) --userRuCnt;
                    break;
                }
                #if (VPINFO_ENABLE == TRUE)
                calRu   = SRU_NODE_NEXT(pool);
                #endif
                totalPu = MAX_DIE_NUM;
            }
        }
    }

    if (userRuCnt >= totalCnt) userRuCnt = 1;

    // Debug_Log(cLogGc, cLogInfo, ("[GC  ] pu:%4x total ru cnt|%3d force Ru Cnt|%d userRuCnt|%d One Pu Max Cnt|%x\n", pu, totalCnt, (totalCnt - userRuCnt - 3), userRuCnt, gOnePuMaxCnt));
    return (totalCnt - userRuCnt - 2);
}

//-----------------------------------------------------------------------------
/**
    GC - State information initialization

    @param[in]  Initial
**/
//-----------------------------------------------------------------------------
void GC_StateInfoInit(uint32_t initial)
{
    #if (SMALL_SIZE_TEST == ENABLE)
    gGcStateInfo.weight.gcForceCnt  = GC_BootRuCheck(0);
    #endif
    gGcStateInfo.destRu             = GC_DEFAULT_RU;
    gGcStateInfo.srcRu              = GC_DEFAULT_RU;
    gGcStateInfo.stream             = GC_DEFAULT_STREAM;
    gGcStateInfo.pP2lJob            = NULL;
    gGcStateInfo.pickNewStream      = FALSE;
    gGcStateInfo.fsm                = GC_ST_IDLE;
    gGcStateInfo.srcDone            = FALSE;
    gGcShutInfo.all32               = 0;
    gGcErrorInfo.progFailDestRu     = GC_DEFAULT_RU;
    gGcErrorInfo.progChkDone        = TRUE;
    gGcBootInfo.initState           = BOOT_GC_START;

    MEM_CLR(&gGcEmergencyInfo, sizeof(GcEmergency_t));
}

//-----------------------------------------------------------------------------
/**
    GC - In-flight read count manager initialization

    @param[in]  Initial
**/
//-----------------------------------------------------------------------------
void GC_InfMgrInit(uint32_t initial)
{
    GcInfInfo_t* pInfRuInfo = NULL;
    uint16_t     pu, idx;

    for (pu = 0; pu < MAX_TOTAL_PU_NUM; pu++)
    {
        for (idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
        {
            gGcInfMgr.bmp |= BIT(idx);
            gGcInfMgr.cnt++;

            pInfRuInfo          = GC_GET_INF_PTR_FROM_IDX(idx);
            pInfRuInfo->readCnt = 0;
            pInfRuInfo->srcRu   = WORD_MASK;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Wear leveling parameter initialization
**/
//-----------------------------------------------------------------------------
void GC_WlInit(void)
{
    uint32_t     maxDefRuCnt = 0, chkDefRuCnt;
    uint16_t     pu, maxDefPu;

    gGcWlChkRuCnt = 0;

    for (pu = 0; pu < MAX_DIE_NUM; pu++)
    {
        chkDefRuCnt = PU_POOL_CNT(pu, RU_STATE_DEFECT);

        if (chkDefRuCnt > maxDefRuCnt)
        {
            maxDefRuCnt = chkDefRuCnt;
            maxDefPu    = pu;
        }

        gCapacityMgr.pRuCnt[pu] = (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU - chkDefRuCnt);
        // Debug_Log(cLogGc, cLogInfo, ("[GC  ] gCapacityMgr.pRuCnt[%3x]|%d\n",pu , gCapacityMgr.pRuCnt[pu]));
    }

    gCapacityMgr.minCnt = gGcWlChkRuCnt = (gNfInfo.numBlockLogical - SI_SLC_RU_PER_PU - maxDefRuCnt);

    uint32_t sRu;
    uint16_t validPuCnt; //Decrease raid die

    for(uint32_t sRu = SI_SLC_RU_PER_PU; sRu < MAX_RU_CNT_PER_PU; sRu++)
    {
        validPuCnt = SRU_NODE_VALID_PU_CNT(sRu);

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if (validPuCnt > 0) validPuCnt -= 1; //Decrease raid die
        #endif

        gSruValidPuCnt[sRu] = validPuCnt;
    }

    Debug_Log(cLogGc, cLogInfo, ("[GC  ] WL check Ru count|%x minCnt|%d\n", gGcWlChkRuCnt, gCapacityMgr.minCnt));
}

//-----------------------------------------------------------------------------
/**
    GC - Boot initialization
**/
//-----------------------------------------------------------------------------
void GC_BootInit(void)
{
    //TODO : Boot Gc flow (If necessary)

    switch (gGcBootInfo.initState)
    {
        case BOOT_GC_START:
        {
            gGcBootInfo.initState = BOOT_GC_END;
            break;
        }
        case BOOT_GC_END:
        {
            break;
        }
        default :
        {
            ASSERT(0);
        }
    }
}

MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    GC - Deciding when to start garbage collection
**/
//-----------------------------------------------------------------------------
static void GC_Idle(void)
{
    if (gGcStateInfo.forceStopGc)
    {
        gGcStateInfo.weight.forceCloseDest  = FALSE;
        gGcStateInfo.goOn                   = FALSE;
        GC_CLR_ACT();
        return;
    }

    if (gGcStateInfo.progError)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = 1;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcIdleProcError, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Proc prog error^\n"));

        gGcStateInfo.fsm                    = GC_ST_FORCE_CLOSE_DEST_RU;
        gGcStateInfo.weight.forceCloseDest  = FALSE;
        gGcStateInfo.goOn                   = TRUE;
        return;
    }

    gGcStateInfo.fsm        = (gGcStateInfo.weight.forceCloseDest)? GC_ST_FORCE_CLOSE_DEST_RU : GC_ST_SEL_SRC_RU;
    gGcStateInfo.goOn       = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_Idle);
}

//-----------------------------------------------------------------------------
/**
    GC - Source ru selection
**/
//-----------------------------------------------------------------------------
static void GC_SelSrcRU(void)
{
    uint32_t srcRu, oriSrcRu;
    uint8_t  stream;

    if (gGcStateInfo.forceStopGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fsm|%2d force stop gc\n", gGcStateInfo.fsm));

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }

    if ((gP2LCheck.b.taaCnt) || (gP2LCheck.b.mediaIssueCnt))
    {
        gGcStateInfo.waitTaa    = TRUE;
        gGcStateInfo.goOn       = FALSE;
        STAGE_GC_PERF_COUNTER(cGc_SrcRu);
        return;
    }
    else
    {
        gGcStateInfo.waitTaa    = FALSE;
    }

    gGcStateInfo.fsm = GC_ST_ALOC_INF_BUF;

    stream   = gGcStateInfo.stream;
    oriSrcRu = gGcStateInfo.srcRu;
    srcRu    = GC_GetSrcRu(&stream);
    srcRu   &= GC_DEFAULT_RU;

    if ((srcRu != GC_DEFAULT_RU) && (srcRu != gGcStateInfo.srcRu))
    {
        GcInfInfo_t* pInfBuf     = NULL;
        AcrP2lJob_t* pP2lAcrJob  = NULL;
        uint8_t      idx, validCnt;

        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x->|0x%4x\n", gGcStateInfo.srcRu, srcRu));
        #endif

        // while (gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL])
        // {
        //     pP2lAcrJob = ACR_PopP2lJobHead(ACR_OLD_INFO_GCR_POOL);
        //     validCnt   = CountNumberOfOnes(pP2lAcrJob->validBmp);

        //     if (validCnt) GC_DecReadCount(pP2lAcrJob->servRu, validCnt, GC_R_DEC_SRC_RU);
        //     ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, pP2lAcrJob);
        // }
        GC_ClrP2lAcrJob();
        gGcStateInfo.pP2lJob = NULL;

        if (GC_INF_BUF_FAST_PEEK() != GC_MAX_INF_RU_CNT)
        {
            for (idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
            {
                pInfBuf = GC_GET_INF_PTR_FROM_IDX(idx);
                if (pInfBuf->srcRu == gGcStateInfo.srcRu) GC_ChkReadCount(gGcStateInfo.srcRu);
            }
        }
        #if (GC_PERF_MONITOR)
        if (++gGcPerfMon.triggerCnt == 5)
        {
            GC_DumpInfo(GC_DUMP_PERF, 0, 0, GC_DUMP_LEVEL_PARTIAL);

            #if (WRITE_PERFORMANCE_MONITOR)
            Debug_Log(cLogCommon, cLogInfo, (" WPC 1:[%d] 2:[%d] 3:[%d] 4:[%d] 5:[%d] 6:[%d] 7:[%d] 8:[%d] 9:[%d] 10:[%d] 11:[%d]\n", gWP1cnt, gWP2cnt, gWP3cnt, gWP4cnt, gWP5cnt, gWP6cnt, gWP7cnt, gWP8cnt, gWP9cnt, gWP10cnt, gWP11cnt));
            Debug_Log(cLogCommon, cLogInfo, ("\n"));
            gWP1cnt = gWP2cnt = gWP3cnt = gWP4cnt = gWP5cnt = gWP6cnt = gWP7cnt = gWP8cnt = gWP9cnt = gWP10cnt = gWP11cnt = 0;
            #endif
        }
        #endif
        gP2LCheck.b.step = P2L_READ_INFO;
    }

    if (srcRu == GC_DEFAULT_RU)
    {
        uint16_t destRu;
        bool     activate = FALSE;

        destRu      = gGcStateInfo.destRu;

        if (destRu != GC_DEFAULT_RU)
        {
            stream  = gGcStateInfo.stream;
        }

        if ((destRu != GC_DEFAULT_RU) && (stream != GC_DEFAULT_STREAM))
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Force close start#\n", gGcStateInfo.destRu));
            //gP2LCheck.b.check = FALSE;
            gGcStateInfo.fsm = GC_ST_FORCE_CLOSE_DEST_RU;
        }
        else
        {
            GC_CLR_ACT();

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = 1;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_INFO(cTrGcNoSrcRu, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] No Ru\n"));

            // Check all acr job finish
            if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
            {
                activate = TRUE;
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Acr job not finished yet!\n"));
            }

            gGcActInfo.activate     = activate;
            gGcStateInfo.srcRu      = GC_DEFAULT_RU;
            gGcStateInfo.fsm        = GC_ST_IDLE;
        }
        gGcStateInfo.goOn           = FALSE;
    }
    else
    {
        GC_SrcRuDestCheck(stream, srcRu);

        if (srcRu != gGcStateInfo.srcRu)
        {
            gGcStateInfo.weight.waitSetQos  = TRUE;
            gGcStateInfo.srcDone            = FALSE;
            gGcStateInfo.srcAllInValid      = TRUE;
        }

        ASSERT(srcRu != 0);

        gGcStateInfo.stream     = stream;
        gGcStateInfo.srcRu      = srcRu;
        gGcStateInfo.goOn       = TRUE;

        if ((oriSrcRu == srcRu) && (gGcStateInfo.weight.waitSetQos))
        {
            if (ACR_FAST_PEEK_P2L_JOB(ACR_OLD_INFO_GCR_POOL))
            {
                gGcStateInfo.weight.waitSetQos = FALSE;

                //Tracelog
                TraceLogGcCommonInfo_t traceLogInfo = {0};

                traceLogInfo.dw[0] = srcRu;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_INFO(cTrGcSrcRuDontSetQos, &traceLogInfo, sizeof(uint32_t));
                #endif

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x don't set qos\n", srcRu));
            }
        }

        GC_DivideSruInfo(&gGcStateInfo, FALSE, gGcStateInfo.stream);

        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Src SRU|0x%4x\n", gGcStateInfo.srcRu));
        #endif
    }
    STAGE_GC_PERF_COUNTER(cGc_SrcRu);
}

//-----------------------------------------------------------------------------
/**
    GC - Force close destination ru
**/
//-----------------------------------------------------------------------------
static void GC_ForceCloseDest(void)
{
    uint16_t destRu;
    bool     forceStop = gGcStateInfo.forceStopGc, progError = gGcStateInfo.progError, forceClose = gGcStateInfo.weight.forceCloseDest, plpEvent = gPlpEvent;

    gGcStateInfo.goOn = FALSE;
    gP2LCheck.b.check = FALSE;

    if (plpEvent)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;
        traceLogInfo.dw[1] = progError;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcForceCloseStop, &traceLogInfo, (sizeof(uint32_t) * 2));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fsm|%2d ProgE|%1d force stop gc\n", gGcStateInfo.fsm, progError));

        gGcErrorInfo.p2lRestore     = FALSE;
        gP2LResetAddr[GC_STREAM_ID] = DWORD_MASK;
        gGcStateInfo.selDestPu      = FALSE;
        gGcStateInfo.fsm            = GC_ST_IDLE;
        gGcStateInfo.goOn           = FALSE;
        return;
    }

    if ((gP2LCheck.b.taaCnt) || (gP2LCheck.b.mediaIssueCnt))
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gP2LCheck.b.taaCnt;
        traceLogInfo.dw[1] = gP2LCheck.b.mediaIssueCnt;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcWaitP2lJobFinish, &traceLogInfo, (sizeof(uint32_t) * 2));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Wait P2L T|%d M|%d\n", gP2LCheck.b.taaCnt, gP2LCheck.b.mediaIssueCnt));
        return;
    }
    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) return;

    if (progError == TRUE)
    {
        PlacementMgr_t* plmtMgr;
        uint32_t        plmtID;
        uint16_t        progPu, orderOfst, startPu, endPu, chkPu = 0, pool;
        uint8_t         stream, fsm;
        bool            srcDone = FALSE;

        stream      = GC_STREAM_ID;
        plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr     = &PLMTMGR(plmtID);

        if (forceStop == TRUE)
        {
            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = gGcErrorInfo.progFailDestRu;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcRecShutDownDurningErrorHandle, &traceLogInfo, (sizeof(uint32_t)));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Shutdown received after prog error fill dummy case\n", gGcErrorInfo.progFailDestRu));
        }

        if (gGcErrorInfo.errorCmplt == FALSE)
        {
            if ( (gGcStateInfo.stream == GC_DEFAULT_STREAM) && (gGcStateInfo.destRu == gGcErrorInfo.progFailDestRu) )
            {
                gGcStateInfo.stream = SRU_NODE_STRM(gGcStateInfo.destRu);;
            }

            // if ((gGcStateInfo.destRu != gGcErrorInfo.progFailDestRu) && (gGcShutInfo.step == GC_SHUTDOWN_MOVE_EXTRA_DATA))
            if (gGcStateInfo.destRu != gGcErrorInfo.progFailDestRu)
            {
                if (gGcShutInfo.step == GC_SHUTDOWN_MOVE_EXTRA_DATA)
                {
                    gGcErrorInfo.progChkDone = TRUE;

                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = (gGcErrorInfo.progFailDestRu | (gGcShutInfo.step << 16));

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcSruAlreadyDurningErrorHandle, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x already close@\n", gGcErrorInfo.progFailDestRu));
                }
                else
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = (gGcErrorInfo.progFailDestRu | (gGcShutInfo.step << 16));

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcSruAlreadyDurningErrorHandle, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x already close#\n", gGcErrorInfo.progFailDestRu));
                }
            }

            if ( (gGcErrorInfo.progChkDone == FALSE) && \
                    (GC_ProcShutDownOrProgError(FALSE, TRUE) == FALSE) )
            {
                return;
            }

            // Push bad blk to error pool
            if ((gGcStateInfo.destRu != GC_DEFAULT_RU) && (gGcStateInfo.destRu != gGcErrorInfo.progFailDestRu))
            {
                Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x<->ERR SRU|0x%4x\n", gGcStateInfo.destRu, gGcErrorInfo.progFailDestRu));
                ASSERT(0);
            }

            pool = SRU_NODE_ST(gGcErrorInfo.progFailDestRu);

            #if (PUSH_RU_TO_DEFECT == TRUE)
            if (pool != RU_STATE_DEFECT)
            #else
            if (pool != RU_STATE_FREE)
            #endif
            {
                PlmtCtrl_PushRu(gGcErrorInfo.progFailDestRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
            }

            if (gGcErrorInfo.byPass == FALSE)
            {
                startPu = 0;
                endPu   = gNfInfo.numDie;

                // reset order flush
                for (progPu = startPu; progPu < endPu; progPu++)
                {
                    #if (GC_DEBUG_MSG == TRUE)
                    Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Reset order\n"));
                    #endif
                    orderOfst = (progPu + stream * gNfInfo.numDie);
                    gFlushOrder[orderOfst] = 0;
                }

                // reset plmtMgr
                destRu              = plmtMgr->paaL.ru;
                plmtMgr->paaL.ru    = INVALID_RU;
                plmtMgr->paaL.page  = plmtMgr->paaL.ofst = 0;

                gGcShutInfo.all32 = 0;
            }

            gGcErrorInfo.byPass = FALSE;

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = gGcErrorInfo.progFailDestRu;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcSruPFErrorHandleFinish, &traceLogInfo, (sizeof(uint32_t)));
            #endif

            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X force close Dest done\n", gGcErrorInfo.progFailDestRu));
        }

        gGcErrorInfo.errorCmplt         = TRUE;

        // Reset gc parameter
        gGcErrorInfo.waitParityFlush    = FALSE;
        gGcErrorInfo.progChkDone        = TRUE;
        gGcErrorInfo.errorCmplt         = FALSE;
        gGcStateInfo.destRu             = GC_DEFAULT_RU;
        gGcStateInfo.fsm                = GC_ST_ADU_COPY_LOOP;
        gGcStateInfo.goOn               = TRUE;

        if (gGcProgFailDummy)
        {
            gP2LInfo[P2L_INFO_ID(GC_STREAM_ID, P2L_TLC_INFO_TOTAL_IDX)].totalCnt -= gShutdownInfo.gcDummyVac;
            MEM_COPY(&gP2LTlcInfo[(destRu * MAX_P2L_TABLE_ALL_NUM)],
                    &gP2LInfo[P2L_INFO_ID(GC_STREAM_ID, 0)], (sizeof(P2LInfo_t) * MAX_P2L_TABLE_ALL_NUM));

            uint32_t updCnt, thresHoldCnt;
            uint16_t updatePu = SRU_PU_ID, wlCnt = 0;

            thresHoldCnt = (BIT(16)-1);

            while (gGcProgFailDummy)
            {
                if (gGcProgFailDummy >= thresHoldCnt)
                {
                    updCnt = thresHoldCnt;
                    gGcProgFailDummy -= updCnt;
                    PlmtCtrl_UpdateVac(destRu, wlCnt, updCnt);
                }
                else
                {
                    updCnt = gGcProgFailDummy;

                    PlmtCtrl_UpdateVac(destRu, wlCnt, updCnt);
                    gGcProgFailDummy = 0;
                }
            }
        }

        // reset P2L
        gUpdateIdx[GC_STREAM_ID]        = 0;
        gP2LFlushCnt[GC_STREAM_ID]      = 0;
        gP2LResetAddr[GC_STREAM_ID]     = DWORD_MASK;

        if (gGcErrorInfo.p2lRestore)
        {
            P2L_PushJob(P2L_FLUSH_JOB_IDX(gP2LFlushAddr[GC_STREAM_ID]));
            gGcErrorInfo.p2lRestore = FALSE;
        }

        AcrP2lJob_t* pP2lJob;

        pool = ACR_OLD_INFO_GCR_POOL;

        if (gAcrP2LJobInfo.msgCnt[pool])
        {
            pP2lJob = gAcrP2LJobInfo.head[pool];

            for (uint16_t j = 0; j < gAcrP2LJobInfo.msgCnt[pool]; j++)
            {
                if (pP2lJob->srcDone)
                {
                    srcDone = TRUE;

                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = pP2lJob->servRu;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcP2lSrcFinish, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x p2l src already check done\n", pP2lJob->servRu));
                }

                pP2lJob = pP2lJob->next;
            }
        }

        gGcStateInfo.srcDone        = srcDone;
        gShutdownInfo.oldPu         = WORD_MASK;
        gShutdownInfo.gcDummyVac    = 0;
    }
    else
    {
        bool destClose = FALSE;

        if (forceStop == TRUE)
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Shutdown force close Dest stop!\n"));

            gGcStateInfo.weight.forceCloseDest  = FALSE;
            gGcStateInfo.fsm                    = GC_ST_IDLE;
            return;
        }

        if (gGcStateInfo.destRu == GC_DEFAULT_RU)
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Already close\n", gGcStateInfo.destRu));
            destClose = TRUE;
        }

        if ((destClose) || (PlmtCtrl_CloseGcDestRu()))
        {
            gGcStateInfo.destRu     = GC_DEFAULT_RU;

            if (gGcStateInfo.weight.errorCase)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Error force close Dest done\n"));
                gGcStateInfo.fsm    = GC_ST_ALOC_INF_BUF;
            }
            else
            {
                gGcStateInfo.stream                 = GC_DEFAULT_STREAM;
                gGcStateInfo.weight.forceCloseDest  = FALSE;
                gGcStateInfo.fsm                    = GC_ST_IDLE;
                PlmtCtrl_CheckGcTrigger();
                //gGcStateInfo.fsm    = GC_ST_SEL_SRC_RU;
            }
        }
    }

    STAGE_GC_PERF_COUNTER(cGc_ForceClose);
}

//-----------------------------------------------------------------------------
/**
    GC - Allocate gc in-Flight read buffer
**/
//-----------------------------------------------------------------------------
static void GC_AlocInfBuf(void)
{
    if (gGcStateInfo.forceStopGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fsm|%2d force stop gc\n", gGcStateInfo.fsm));

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }

    if (GC_INF_BUF_FAST_PEEK() == 0 && (GC_FastChkInfBuf(gGcStateInfo.srcRu) == NULL))
    {
        gGcStateInfo.goOn = FALSE;
        STAGE_GC_PERF_COUNTER(cGc_Inf);
        return;
    }

    GC_InitInfInfo(gGcStateInfo.srcRu);

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    // add parity pu info
    GcInfInfo_t* pInfBuf  = GC_FastChkInfBuf(gGcStateInfo.srcRu);
    uint32_t     parityPu = RAID_DIE;

    while ((PU_RU_NODE_ST(parityPu, gGcStateInfo.srcRu) == RU_STATE_DEFECT) || ((PU_RU_NODE_V_PLCNT(parityPu, gGcStateInfo.srcRu)) != MAX_PL_PER_RU))
    {
        parityPu++;
    }

    pInfBuf->parityPu = parityPu;
    Debug_Log(cLogAux, cLogDebug, ("[GC  ] SRU|0x%4x parityPu|%3x\n", gGcStateInfo.srcRu, parityPu));
    #endif

    gGcStateInfo.fsm    = GC_ST_ALOC_DEST_RU;
    gGcStateInfo.goOn   = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_Inf);
}

//-----------------------------------------------------------------------------
/**
    GC - Destination ru allocation
**/
//-----------------------------------------------------------------------------
static void GC_AlocDestRU(void)
{
    if (gGcStateInfo.forceStopGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fsm|%2d force stop gc\n",gGcStateInfo.fsm));

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= GC_INTERNAL_RSVD_RAID_REQ)
    {
        gGcStateInfo.goOn = FALSE;
        return;
    }
    #endif

    //Step 1. Select destination pu
    if (gGcStateInfo.selDestPu == FALSE)
    {
        gGcStateInfo.selDestPu  = TRUE;
    }

    //Step 2. Check erase count
    if (gEraseMgr.eraseDoneCnt == 0)
    {
        if ((PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE) == 0) && (smSrsVucInfo.operationMode != ADMIN_MODE))
        {
            Debug_Log(cLogGc, cLogError, ("[GC  ] Enter admin mode\n"));
            DebugDump_Trigger(MAIN_ERROR_FREE_BLOCK_EXHAUSTED, 0, 0, __FILE__, __LINE__);
        }
        gGcStateInfo.goOn = FALSE;
        return;
    }

    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT)    // For P2L
    {
        gGcStateInfo.goOn = FALSE;
        return;
    }

    //Step 4. Get destination ru
    gGcStateInfo.destRu = PlmtCtrl_GetGcDestRu();

    ASSERT(gGcStateInfo.destRu < gNfInfo.numBlockLogical);

    GC_DivideSruInfo(&gGcStateInfo, TRUE, gGcStateInfo.stream);

    gGcStateInfo.fsm    = (gGcStateInfo.srcDone == TRUE)? GC_ST_CAL_WEIGHT : GC_ST_P2L_L2P;
    gGcStateInfo.goOn   = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_DestRu);
}

//-----------------------------------------------------------------------------
/**
    GC - Issue P2L/L2P access request to ftl
**/
//-----------------------------------------------------------------------------
static void GC_AccessP2lL2p(void)
{
    gP2LCheck.b.check   = TRUE;
    gGcStateInfo.fsm    = GC_ST_CAL_WEIGHT;
    gGcStateInfo.goOn   = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_AccessFtl);
}

//-----------------------------------------------------------------------------
/**
    GC - According source ru valid adu count to set Qos

    @param[in]  Source pu index
**/
//-----------------------------------------------------------------------------
static void GC_CalHostWeight(void)
{
    if (gGcStateInfo.forceStopGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;
        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        #endif

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }

    if (gGcStateInfo.weight.waitSetQos)
    {
        if (gP2LCheck.b.step < P2L_READ_PBA)
        {
            gGcStateInfo.goOn = FALSE;
            return;
        }

        GC_SetQos();
    }

    gGcStateInfo.weight.waitSetQos = FALSE;

    if ( (gGcStateInfo.shutdownGc)          || \
         (gGcStateInfo.weight.critical)     || \
         (gGcStateInfo.weight.ruNotEnough)  || \
         (gGcStateInfo.weight.errorCase) )
    {
        gGcStateInfo.weight.gcByPass    = TRUE;
        gGcStateInfo.weight.gcCnt       = 0;
    }
    else
    {
        if (gGcStateInfo.weight.gcByPass)
        {
            gGcStateInfo.weight.gcCnt   = 0;
        }

        gGcStateInfo.weight.gcByPass    = FALSE;
    }

    gGcStateInfo.fsm    = GC_ST_WAIT_FTL;
    gGcStateInfo.goOn   = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_CalWaf);
}

//-----------------------------------------------------------------------------
/**
    GC - Wait ftl read p2l & l2p done
**/
//-----------------------------------------------------------------------------
static void GC_WaitFtl(void)
{
    if (ACR_FAST_PEEK_P2L_JOB(ACR_OLD_INFO_GCR_POOL))
    {
        gGcStateInfo.pP2lJob = gAcrP2LJobInfo.head[ACR_OLD_INFO_GCR_POOL];

        if (gGcStateInfo.pP2lJob->servRu != gGcStateInfo.srcRu)
        {
            uint32_t validCnt = CountNumberOfOnes(gGcStateInfo.pP2lJob->validBmp);

            if (validCnt) GC_DecReadCount(gGcStateInfo.pP2lJob->servRu, validCnt, GC_R_DEC_WAIT_P2L);

            gGcStateInfo.pP2lJob = ACR_PopP2lJobHead(ACR_OLD_INFO_GCR_POOL);
            ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, gGcStateInfo.pP2lJob);
            gGcStateInfo.pP2lJob = NULL;
            return;
        }
    }
    else
    {
        #if (GC_PERF_MONITOR)
        gGcPerfMon.noP2lJob++;
        #endif

        if (gGcStateInfo.forceStopGc)
        {
            // //Tracelog
            // TraceLogGcCommonInfo_t traceLogInfo = {0};

            // traceLogInfo.dw[0] = gGcStateInfo.fsm;

            // #if (BUF_TRACELOG_ENABLE)
            // TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
            // #endif

            gGcStateInfo.selDestPu  = FALSE;
            gGcStateInfo.fsm        = GC_ST_IDLE;
            gGcStateInfo.goOn       = FALSE;
        }

        gGcStateInfo.goOn = FALSE;
        STAGE_GC_PERF_COUNTER(cGc_WaitFtl);
        return;
    }

    gGcStateInfo.fsm    = GC_ST_R;
    gGcStateInfo.goOn   = TRUE;
    STAGE_GC_PERF_COUNTER(cGc_WaitFtl);
}

//-----------------------------------------------------------------------------
/**
    GC - Start gc read
**/
//-----------------------------------------------------------------------------
static void GC_StartRead(void)
{
    bool cmdComplete = FALSE;

    if (gGcStateInfo.forceStopGc)
    {
        // //Tracelog
        // TraceLogGcCommonInfo_t traceLogInfo = {0};

        // traceLogInfo.dw[0] = gGcStateInfo.fsm;

        // #if (BUF_TRACELOG_ENABLE)
        // TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        // #endif

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }

    cmdComplete = GC_ProcReadReq(gGcStateInfo.pP2lJob);

    if (cmdComplete == TRUE) gGcStateInfo.fsm = GC_ST_ADU_COPY_LOOP;

    gGcStateInfo.goOn = (cmdComplete == TRUE)? TRUE : FALSE;
    STAGE_GC_PERF_COUNTER(cGc_Read);
}

//-----------------------------------------------------------------------------
/**
    GC - ADU copy loop
**/
//-----------------------------------------------------------------------------
static void GC_AduCopyLoop(void)
{
    AcrP2lJob_t*    pP2lJob;
    uint32_t        destPu, destPool, candPool, servCnt = gGcStateInfo.servCnt;
    bool            srcSet = FALSE, checkInf = TRUE, noSrcRu = FALSE;

    if (++servCnt <= gGcThres)
    {
        gGcStateInfo.goOn   = TRUE;
    }
    else
    {
        servCnt             = 0;
        gGcStateInfo.goOn   = FALSE;
    }

    pP2lJob = gGcStateInfo.pP2lJob;

    if ((gGcStateInfo.forceStopGc) && (pP2lJob != NULL))
    {
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.selDestPu  = FALSE;
    }
    else
    {
        gGcStateInfo.fsm        = GC_ST_WAIT_FTL;
    }

    if (gGcStateInfo.destRu == GC_DEFAULT_RU)
    {
        if (gGcStateInfo.srcRu == GC_DEFAULT_RU)
        {
            noSrcRu = TRUE;
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] No source sRu!\n"));
        }

        if (pP2lJob == NULL) //Prog error case
        {
            #if (GC_DEBUG_MSG == TRUE)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] pP2lJob == NULL SRU IN %d POOL\n",SRU_NODE_ST(gGcStateInfo.srcRu)));
            #endif

            if (noSrcRu == FALSE)
            {
                if (SRU_NODE_ST(gGcStateInfo.srcRu) == RU_STATE_GC)
                {
                    if (gGcStateInfo.weight.errorCase == GC_ERROR_NON)
                    {
                        candPool = (GC_CHK_SRU_AXI_VAC(gGcStateInfo.srcRu) < GC_THRESHOLD_LOW()) ? RU_STATE_GC_CANDIDATE_LOW : RU_STATE_GC_CANDIDATE_MID;
                        destPool = candPool + SRU_NODE_STRM(gGcStateInfo.srcRu);
                    }
                    else
                    {
                        destPool = RU_STATE_ERROR_HIGH + gGcStateInfo.weight.errorCase - 1;
                    }

                    PlmtCtrl_PushRu(gGcStateInfo.srcRu, destPool, RU_SORT_HEAD);

                    #if (GC_DEBUG_MSG == TRUE)
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] NULL Push Src SRU|0x%4x to can\n", gGcStateInfo.srcRu));
                    #endif
                }
                checkInf = (GC_FastChkInfBuf(gGcStateInfo.srcRu) != NULL)? TRUE : FALSE;
            }
        }
        else if ((pP2lJob->srcDone != TRUE) || (pP2lJob->gcProcDone != TRUE))
        {
            if (noSrcRu == FALSE) // fake plp case
            {
                // Push unfinish src ru to candidate/error pool
                if (gGcStateInfo.weight.errorCase == GC_ERROR_NON)
                {
                    candPool = (GC_CHK_SRU_AXI_VAC(gGcStateInfo.srcRu) < GC_THRESHOLD_LOW()) ? RU_STATE_GC_CANDIDATE_LOW : RU_STATE_GC_CANDIDATE_MID;
                    destPool = candPool + SRU_NODE_STRM(gGcStateInfo.srcRu);
                }
                else
                {
                    destPool = RU_STATE_ERROR_HIGH + gGcStateInfo.weight.errorCase - 1;
                }

                PlmtCtrl_PushRu(gGcStateInfo.srcRu, destPool, RU_SORT_HEAD);
                #if (GC_DEBUG_MSG == TRUE)
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Push SRU|0x%4x to can\n", gGcStateInfo.srcRu));
                #endif
            }
        }

        if ( (noSrcRu == FALSE) && (checkInf) )
        {
            GC_SetInfSrcDone(gGcStateInfo.srcRu, 1);
            GC_ChkReadCount(gGcStateInfo.srcRu);
            srcSet = TRUE;
        }

        servCnt = 0;

        gGcStateInfo.progError      = (gGcErrorInfo.progChkDone)? FALSE : TRUE;
        gGcStateInfo.pickNewStream  = TRUE;
        gGcStateInfo.fsm            = GC_ST_LOOP;
        gGcStateInfo.goOn           = TRUE;
    }

    if (pP2lJob != NULL)
    {
        if ((pP2lJob->srcDone == TRUE) && (pP2lJob->gcProcDone == TRUE))
        {
            //Tracelog
            TraceLogGcAduLoopInfo_t traceLogInfo = {0};

            gGcStateInfo.fsm        = GC_ST_LOOP;
            gGcStateInfo.srcDone    = FALSE;

            if ((noSrcRu == FALSE) && (srcSet == FALSE))
            {
                GC_SetInfSrcDone(gGcStateInfo.srcRu, 2);
                GC_ChkReadCount(gGcStateInfo.srcRu);
            }

            #if (GC_DEBUG_MSG == TRUE)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x full copy issue\n", gGcStateInfo.srcRu));
            #endif

            if ((noSrcRu == FALSE) && (SRU_NODE_ST(gGcStateInfo.srcRu) == RU_STATE_GC))
            {
                uint16_t ruCnt;
                bool     auxFail = SRU_NODE_AUXFAIL(gGcStateInfo.srcRu);

                destPool    = auxFail? RU_STATE_LEAK : RU_STATE_WFF;
                ruCnt       = PU_POOL_CNT(SRU_PU_ID,destPool);

                gGcSmartCnt++;

                #if (GC_DEBUG_MSG == TRUE)
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Push to WFF\n", gGcStateInfo.srcRu));
                #endif

                if (gGcStateInfo.srcAllInValid)
                {
                    traceLogInfo.srcRu      = gGcStateInfo.srcRu;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_INFO(cTrGcNoValid, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    Debug_Log(cLogFtl, cLogInfo, ("[GC  ] SRU|0x%4x No valid data!\n", traceLogInfo.srcRu));

                    gGcRelEsn           = SRU_NODE_ESN(gGcStateInfo.srcRu);
                    gGcStateInfo.fsm    = GC_ST_REL_BLK;
                    gGcStateInfo.goOn   = TRUE;
                }
                else if (SRU_NODE_AFTER_FORMAT(gGcStateInfo.srcRu) == TRUE)
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLog = {0};

                    traceLog.dw[0] = gGcStateInfo.srcRu;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcSrcRuDoneAfterFormat, &traceLog, sizeof(uint32_t));
                    #endif

                    Debug_Log(cLogFtl, cLogInfo, ("[GC  ] SRU|0x%4x gc done, wait acr all finish\n", gGcStateInfo.srcRu));

                    SRU_NODE_AFTER_FORMAT(gGcStateInfo.srcRu) = FALSE;

                    gGcStateInfo.fsm    = GC_ST_WAIT_ACR_FINISH;
                    gGcStateInfo.goOn   = TRUE;
                }

                PlmtCtrl_PushRu(gGcStateInfo.srcRu, destPool, RU_SORT_TAIL);

                if (destPool == RU_STATE_LEAK)
                {
                    traceLogInfo.srcRu      = gGcStateInfo.srcRu;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcPushBlkToLeak, &traceLogInfo, (sizeof(uint32_t)));
                    #endif

                    SRU_NODE_AUXFAIL(gGcStateInfo.srcRu) = FALSE;

                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Push to Leak pool\n", traceLogInfo.srcRu));
                }
                else if (destPool == RU_STATE_WFF)
                {
                    if (ruCnt > 2)
                    {
                        TraceLogGcWffInfo_t traceLogWffInfo = {0};
                        uint16_t wffRu = PU_POOL_HEAD(SRU_PU_ID, destPool);

                        while ((wffRu != WORD_MASK) && (ruCnt >= GC_PUSH_BACK_REFRESH_CNT))
                        {
                            traceLogWffInfo.srcRu   = wffRu;
                            traceLogWffInfo.vac     = GC_CHK_SRU_AXI_VAC(wffRu);

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_ERROR(cTrGcWffWarning, &traceLogWffInfo, (sizeof(traceLogWffInfo)));
                            #endif

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] \033[7;31mWarning Wff Pool SRU|0x%4x VAC|%8X\033[m\n",
                                traceLogWffInfo.srcRu, traceLogWffInfo.vac));
                            wffRu = SRU_NODE_NEXT(wffRu);
                        }

                        if (ruCnt >= GC_PUSH_BACK_REFRESH_CNT)
                        {
                            wffRu = PU_POOL_HEAD(SRU_PU_ID, destPool);

                            traceLogWffInfo.srcRu   = wffRu;

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_ERROR(cTrGcPushBackToRefresh, &traceLogWffInfo, (sizeof(uint32_t)));
                            #endif

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Push back to refresh pool\n", traceLogWffInfo.srcRu));
                            PlmtCtrl_PushRu(wffRu, RU_STATE_ERROR_HIGH, RU_SORT_HEAD);
                        }
                    }

                    if (gGcStateInfo.weight.wearLeveling)
                    {
                        SRU_NODE_WEAR_LEVELING(gGcStateInfo.srcRu) = FALSE;
                        GC_WearLevelingCalc(gGcStateInfo.srcRu); // TODO Record wear leveling to SMART
                    }
                }

                servCnt = 0;

                if (gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL] != 1)
                {
                    ASSERT(0);
                }
            }

            gGcStateInfo.srcAllInValid      = TRUE;
            gGcStateInfo.weight.waitSetQos  = TRUE;
        }

        if (pP2lJob->gcProcDone == TRUE)
        {
            ACR_PopP2lJobHead(ACR_OLD_INFO_GCR_POOL);
            ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, pP2lJob);
            gGcStateInfo.pP2lJob = NULL;
        }
    }

    gGcStateInfo.servCnt = servCnt;

    STAGE_GC_PERF_COUNTER(cGc_AduLoop);
}

//-----------------------------------------------------------------------------
/**
    GC - Release block directly
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void GC_WaitRelBlk(void)
{
    GcIpccMsg_t*    pEntry      = NULL;
    GcIpccMsg_t     ipcMsg      = {0};
    uint32_t        currPool, currEsn;
    uint32_t        srcRu   = gGcStateInfo.srcRu;

    gGcStateInfo.goOn   = FALSE;

    currPool    = SRU_NODE_ST(srcRu);
    currEsn     = SRU_NODE_ESN(srcRu);

    if ((currPool != RU_STATE_WFR) && (currPool != RU_STATE_FREE) && (currEsn == gGcRelEsn))
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t))) != NULL)
        {
            ipcMsg.op           = GC_IPCC_REL_BLK;
            ipcMsg.upd.srcRu    = srcRu;
            SRU_NODE_ESN(srcRu) = MAX_ESN;

            *pEntry = ipcMsg;
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t));
        }
        else    return;
    }

    gGcStateInfo.fsm    = GC_ST_LOOP;
    STAGE_GC_PERF_COUNTER(cGc_RelBlk);
}

//-----------------------------------------------------------------------------
/**
    GC - Wait acr job all finish
**/
//-----------------------------------------------------------------------------
static void GC_WaitAcrAllFinish(void)
{
    if (gGcStateInfo.forceStopGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.fsm;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcForceStopFsmCheck, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Fsm|%2d force stop gc\n", gGcStateInfo.fsm));

        gGcStateInfo.selDestPu  = FALSE;
        gGcStateInfo.fsm        = GC_ST_IDLE;
        gGcStateInfo.goOn       = FALSE;
        return;
    }
    gGcStateInfo.goOn   = FALSE;

    if (gAcrFreeCnt == ACR_MAX_UPD_JOB_CNT)
    {
        uint32_t srcRu = gGcStateInfo.srcRu;

        if (GC_CHK_SRU_AXI_VAC(srcRu) != 0)
        {
            PlmtCtrl_PushRu(gGcStateInfo.srcRu, RU_STATE_ERROR_HIGH, RU_SORT_HEAD);

            //Tracelog
            TraceLogGcCommonInfo_t traceLog = {0};

            traceLog.dw[0] = gGcStateInfo.srcRu;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcSrcRuDoAgain, &traceLog, sizeof(uint32_t));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x do gc again!\n", gGcStateInfo.srcRu));

            gGcStateInfo.weight.waitSetQos  = TRUE;
            gGcStateInfo.srcDone            = FALSE;
            gGcStateInfo.srcAllInValid      = TRUE;
            gP2LCheck.b.step                = P2L_READ_INFO;
        }

        gGcStateInfo.fsm    = GC_ST_LOOP;
    }
}

//-----------------------------------------------------------------------------
/**
    GC - End loop
**/
//-----------------------------------------------------------------------------
static void GC_Loop(void)
{
    bool resetStream = FALSE;

    gGcStateInfo.fsm = GC_ST_IDLE;

    if (gGcStateInfo.waitTaa == FALSE)
    {
        PlmtCtrl_CheckGcTrigger();
    }
    else
    {
        if ((gP2LCheck.b.taaCnt) || (gP2LCheck.b.mediaIssueCnt))
        {
            gGcStateInfo.fsm = GC_ST_LOOP;
            return;
        }
        else
        {
            PlmtCtrl_CheckGcTrigger();
            gGcStateInfo.waitTaa    = FALSE;
        }
    }

    if (gGcStateInfo.pickNewStream == TRUE)
    {
        gP2LCheck.b.check           = FALSE;
        gGcStateInfo.pickNewStream  = FALSE;
        resetStream = TRUE;
    }

    //Reset gc state info
    if (GC_CHK_ACT() == FALSE)
    {
        resetStream                     = TRUE;
        gGcStateInfo.srcDone            = FALSE;
        gGcStateInfo.srcAllInValid      = TRUE;
        gGcStateInfo.weight.waitSetQos  = TRUE;
        gP2LCheck.b.step                = P2L_READ_INFO;
        gGcStateInfo.srcRu              = GC_DEFAULT_RU;
        GC_CheckQos(QOS_COUNT_CLR);

        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = 1;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcStop, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] GC stop\n"));
    }

    if (resetStream)
    {
        gGcStateInfo.stream = GC_DEFAULT_STREAM;
    }

    gGcStateInfo.weight.errorCase   = GC_ERROR_NON;
    gGcStateInfo.selDestPu          = FALSE;
    gGcStateInfo.goOn               = FALSE;

    STAGE_GC_PERF_COUNTER(cGc_Loop);
}

//-----------------------------------------------------------------------------
/**
    GC - Get specific stream total valid count, Need to consider 4 plane case...

    @param[in]  Stream Index
    @param[in]  Pointer to one source ru
    @param[out] Specific stream total valid count
**/
//-----------------------------------------------------------------------------
uint64_t GC_CheckStreamVac(const uint16_t stream, uint32_t* destSrcRu)
{
    uint32_t vacSum = 0, chkVac, tempVac[2], vac = 0, lowerVac = DWORD_MASK, srcRuCnt, minVac[GC_CHK_STREAM_VAC_RU_CNT] = {DWORD_MASK, DWORD_MASK, DWORD_MASK};
    uint32_t currRu, closeCnt, candMCnt, candLCnt, minRu[GC_CHK_STREAM_VAC_RU_CNT], tempRu[2], validPuCnt;
    uint32_t overCnt = 0, idx = 0, pickCnt = 0, validRuCnt = 0, srcPool = RU_STATE_GC_CANDIDATE_LOW, minPickCnt, vpBmp, vpCnt, chkOtherRuCnt;
    bool     byPass = FALSE, onlyOneStream = TRUE;

    closeCnt    = PU_POOL_CNT(SRU_PU_ID, RU_STATE_CLOSE + stream);
    candMCnt    = PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC_CANDIDATE_MID + stream);
    candLCnt    = PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC_CANDIDATE_LOW + stream);
    srcRuCnt    = closeCnt + candMCnt + candLCnt;

    #if (SMALL_SIZE_TEST == ENABLE)
    minPickCnt  = 2;
    #else
    minPickCnt  = GC_CHK_STREAM_VAC_RU_CNT;
    #endif

    if (srcRuCnt < minPickCnt)
    {
        vacSum = DWORD_MASK;
    }
    #if (SMALL_SIZE_TEST == DISABLE)
    else if ((srcRuCnt == minPickCnt) && (closeCnt >= minPickCnt - 1))
    {
        #if (GC_DEBUG_MSG)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] Stream S|%d CL|%d CM|%d CLO|%d\n",
                    stream, candLCnt, candMCnt, closeCnt));
        #endif
        vacSum = DWORD_MASK;
    }
    #endif
    else
    {
        currRu      = PU_POOL_HEAD(SRU_PU_ID, (srcPool + stream));

        while ((pickCnt != minPickCnt) && (srcPool != RU_STATE_FREE))
        {
            if (currRu == WORD_MASK)
            {
                srcPool = (srcPool == RU_STATE_GC_CANDIDATE_LOW)? RU_STATE_GC_CANDIDATE_MID : (srcPool == RU_STATE_GC_CANDIDATE_MID)? RU_STATE_CLOSE : RU_STATE_FREE;
                currRu  = PU_POOL_HEAD(SRU_PU_ID, (srcPool + stream));
            }
            else if (srcPool != RU_STATE_CLOSE)
            {
                vac         = GC_CHK_SRU_AXI_VAC(currRu);
                validPuCnt  = gSruValidPuCnt[currRu];

                if (lowerVac > vac)
                {
                    lowerVac    = vac;
                    *destSrcRu  = currRu;
                }

                vacSum += vac;
                currRu  = SRU_NODE_NEXT(currRu);
                pickCnt++;
                validRuCnt++;
            }
            else
            {
                uint32_t maxDieCnt = MAX_DIE_NUM;

                #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                maxDieCnt -= 1;
                #endif

                #if (VPINFO_ENABLE == TRUE)
                uint32_t vpCnt, maxRuCnt, maxCurRuCnt;
                #endif

                while (closeCnt--)
                {
                    vac         = GC_CHK_SRU_AXI_VAC(currRu);
                    validPuCnt  = gSruValidPuCnt[currRu];

                    #if (VPINFO_ENABLE == TRUE)
                    vpCnt       = gSRUFullPlaneCnt[currRu];
                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    vpCnt      -= 1;
                    #endif
                    ASSERT(vpCnt != 0);

                    maxRuCnt    = maxDieCnt * gNfInfo.numPlane;
                    maxCurRuCnt = vpCnt     * gNfInfo.numPlane + (validPuCnt - vpCnt) * (gNfInfo.numPlane - 1);

                    vac         = ((uint64_t)vac * maxRuCnt / maxCurRuCnt);
                    #endif
                    vac         = ((uint64_t)vac * maxDieCnt / validPuCnt);

                    if (vac < minVac[2])
                    {
                        if (vac < minVac[1])
                        {
                            if (vac < minVac[0])
                            {
                                tempVac[0]      = minVac[0];
                                minVac[0]       = vac;
                                minRu[0]        = currRu;

                                if (lowerVac > vac)
                                {
                                    lowerVac    = vac;
                                    *destSrcRu  = currRu;
                                }

                                if (tempVac[0] < minVac[1])
                                {
                                    tempVac[1]      = minVac[1];
                                    tempRu[1]       = minRu[1];
                                    minVac[1]       = tempVac[0];
                                    minRu[1]        = tempRu[0];

                                    if (tempVac[1] < minVac[2])
                                    {
                                        minVac[2]   = tempVac[1];
                                        minRu[2]    = tempRu[1];
                                    }
                                }
                                else if (tempVac[0] < minVac[2])
                                {
                                    minVac[2]   = tempVac[0];
                                    minRu[2]    = tempRu[0];
                                }
                            }
                            else
                            {
                                tempVac[1]      = minVac[1];
                                tempRu[1]       = minRu[1];
                                minVac[1]       = vac;
                                minRu[1]        = currRu;

                                if (tempVac[1] < minVac[2])
                                {
                                    minVac[2]   = tempVac[1];
                                    minRu[2]    = tempRu[1];
                                }
                            }
                        }
                        else
                        {
                            minVac[2]   = vac;
                            minRu[2]    = currRu;
                        }
                    }

                    currRu  = SRU_NODE_NEXT(currRu);
                }

                for (uint8_t chkCnt = 0; chkCnt < minPickCnt; chkCnt++)
                {
                    //TODO : check 4 plane
                    chkVac = gNfInfo.numDie * MAX_AU_CNT_PER_RU * GC_SRC_RU_MIN_RATIO / 100;

                    if (minVac[chkCnt] <= chkVac)
                    {
                        validRuCnt++;
                    }
                }

                if ((validRuCnt < 2) && (gGcRePickSrcRu == FALSE))
                {
                    for (uint16_t chkStream = 0; chkStream < NORMAL_STREAM_COUNT; chkStream++)
                    {
                        if (chkStream == stream) continue;

                        chkOtherRuCnt = PU_POOL_CNT(SRU_PU_ID, RU_STATE_CLOSE + chkStream) +\
                                        PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC_CANDIDATE_MID + chkStream) +\
                                        PU_POOL_CNT(SRU_PU_ID, RU_STATE_GC_CANDIDATE_LOW + chkStream);

                        if (chkOtherRuCnt > minPickCnt)
                        {
                            onlyOneStream = FALSE;
                        }
                    }

                    if (onlyOneStream == FALSE)
                    {
                        Debug_Log(cLogGc, cLogDebug, ("[GC  ] SRU|0x%4x Stream S|%d VAC|%8x CHKVAC|%8x Over!\n",
                                    minRu[chkCnt], stream, minVac[chkCnt], chkVac));

                        vacSum  = DWORD_MASK;
                        byPass  = TRUE;
                    }
                }

                if (byPass == FALSE)
                {
                    while (pickCnt != minPickCnt)
                    {
                        vacSum += minVac[idx];
                        pickCnt++;
                        idx++;
                    }
                }

                break;
            }
        }
    }

    return vacSum;
}

//-----------------------------------------------------------------------------
/**
    GC - Get source ru

    @param[in]  Stream Id Pointer
    @param[out] RU
**/
//-----------------------------------------------------------------------------
uint16_t GC_GetSrcRu(uint8_t* stream)
{
    uint64_t minEsn = QWORD_MASK, vacSum = 0, minVac = QWORD_MASK;
    uint32_t ruCnt  = 0;
    uint32_t ru     = WORD_MASK, destSrcRu = WORD_MASK, destPool = RU_STATE_FREE, pu = SRU_PU_ID, validPuCnt;
    uint8_t  idx;
    bool     pickRu = FALSE;

    gGcStateInfo.weight.wearLeveling    = FALSE;
    gGcStateInfo.weight.errorCase       = GC_ERROR_NON;

    //Step1. Choose one ru to do gc

    //Choose ru from error pool
    for (uint8_t pool = RU_STATE_ERROR_HIGH; pool <= RU_STATE_ERROR_MIDDLELOW; pool++)
    {
        if (PU_POOL_CNT(pu, pool))
        {
            gGcStateInfo.weight.errorCase = (pool == RU_STATE_ERROR_HIGH)? GC_ERROR_H : GC_ERROR_ML;
            destSrcRu   = PU_POOL_HEAD(pu, pool);
            *stream     = SRU_NODE_STRM(destSrcRu);

            SRU_NODE_PROG_ERROR(destSrcRu) = FALSE;

            gGcStateInfo.weight.wearLeveling = SRU_NODE_WEAR_LEVELING(destSrcRu);

            if (SRU_NODE_STRM(destSrcRu)  == BYTE_MASK)
            {
                ASSERT(0);
            }
            break;
        }
    }

    pickSourceRu :

    //Choose one minimum vac sum stream to do gc
    if (GC_DEFAULT_STREAM == *stream)
    {
        for (idx = 0; idx < NORMAL_STREAM_COUNT; idx++)
        {
            vacSum = GC_CheckStreamVac(idx, &ru);

            if (minVac > vacSum)
            {
                minVac      = vacSum;
                destSrcRu   = ru;
                *stream     = idx;
            }
        }

        if (*stream == GC_DEFAULT_STREAM)
        {
            if (gGcRePickSrcRu)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Stream S|%d RePick|%1d\n", destSrcRu, *stream, gGcRePickSrcRu));
                ASSERT(0);
            }
            else
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] RePick source ru...\n", pu));
                gGcRePickSrcRu = TRUE;

                goto pickSourceRu;
            }
        }

        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x New Stream S|%d\n", destSrcRu, *stream));
        #endif

        ASSERT(destSrcRu != WORD_MASK);
    }
    else if (gGcStateInfo.weight.errorCase == GC_ERROR_NON)
    {
        destSrcRu   = PU_POOL_HEAD(pu, (RU_STATE_GC_CANDIDATE_LOW + *stream));

        if (destSrcRu == WORD_MASK)
        {
            destSrcRu   = PU_POOL_HEAD(pu, (RU_STATE_GC_CANDIDATE_MID + *stream));
        }

        if (destSrcRu == WORD_MASK)
        {
            ru      = PU_POOL_HEAD(pu, (RU_STATE_CLOSE + *stream));
            ruCnt   = PU_POOL_CNT(pu, (RU_STATE_CLOSE + *stream));

            while (ruCnt--)
            {
                vacSum      = GC_CHK_SRU_AXI_VAC(ru);
                validPuCnt  = gSruValidPuCnt[ru];
                vacSum      = (vacSum / validPuCnt) * MAX_DIE_NUM;

                if (minVac > vacSum)
                {
                    minVac      = vacSum;
                    destSrcRu   = ru;
                }

                ru  = SRU_NODE_NEXT(ru);
            }
        }

        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Same Stream S|%d pool|%d\n", destSrcRu, *stream, PU_RU_NODE_ST(pu, destSrcRu)));
        #endif
    }

    //Step2. Push this ru to gc pool
    if (destSrcRu != WORD_MASK)
    {
        PlmtCtrl_PushRu(destSrcRu, RU_STATE_GC, RU_SORT_TAIL);
    }

    gGcRePickSrcRu = FALSE;

    return destSrcRu;
}

//-----------------------------------------------------------------------------
/**
    GC - Qos Setting
**/
//-----------------------------------------------------------------------------
void GC_SetQos(void)
{
    uint32_t validVac, totalCnt, thresholdCnt, inc = 0, dec, ratioIncCnt = 0, extraCount = 0, depTime;
    uint32_t count, gcRatio, puNum, wlTh, stream, gcForceCnt, avaCnt, hostPuCnt, gcPuCnt, hostRu, gcRu, hostValidPuCnt, gcValidPuCnt, wffCnt, floatValue, openRuCnt = 0, gcFloat;
    bool     overTh = FALSE, critical = FALSE, setQos = gGcStateInfo.weight.waitSetQos;

    if (setQos)
    {
        validVac    = gGcStateInfo.weight.validVac = GC_CHK_SRU_AXI_VAC(gGcStateInfo.srcRu);
    }
    else
    {
        validVac    = gGcStateInfo.weight.validVac;
    }

    totalCnt        = gP2LCheck.totalCnt;
    gcRatio         = (validVac * 100 / totalCnt);
    floatValue      = (((uint64_t)validVac * 10000 / totalCnt) % 100);
    // thresholdCnt    = GC_QOS_THRES_MAX_CNK_ROUND * gNfInfo.numFrag * gNfInfo.numProgUnit * 2;
    thresholdCnt    = GC_QOS_THRES_MAX_CNK_ROUND * gNfInfo.numFrag * gNfInfo.numProgUnit * GC_QOS_THRES_MAX_PLANE_CNT;

#if (SMALL_SIZE_TEST == ENABLE)
    gcForceCnt      = gGcStateInfo.weight.gcForceCnt;
#else
    gcForceCnt      = GC_FORCE_CNT;
#endif
    avaCnt          = PU_AVAILABLE_RU_CNT();
    wffCnt          = (PU_POOL_CNT(SRU_PU_ID, RU_STATE_WFF));

    if (wffCnt == 1) avaCnt += wffCnt;

    for (uint32_t chkStream = 0; chkStream < NORMAL_STREAM_COUNT; chkStream++)
    {
        if (PU_POOL_CNT(SRU_PU_ID, (RU_STATE_OPEN + chkStream)))
        {
            PlacementMgr_t* plmtMgr;
            uint32_t        plmtID = PLMTID(CURR_PLMT_PU_ID, chkStream);

            plmtMgr = &PLMTMGR(plmtID);

            openRuCnt += PU_POOL_CNT(SRU_PU_ID, (RU_STATE_OPEN + chkStream));

            if (plmtMgr->paaL.ru != PU_POOL_HEAD(SRU_PU_ID, (RU_STATE_OPEN + chkStream)))
            {
                openRuCnt--;
            }
        }
    }

    if ((avaCnt >= openRuCnt) && (openRuCnt > 1))
    {
        avaCnt -= (openRuCnt - 1);
    }

    critical = gGcStateInfo.weight.critical;

    if ((critical) && (avaCnt > (GC_EMR_CNT + 1)))
    {
        if (gFtlMsbEnable)
        {
            gGcEmergencyInfo.check          = TRUE;
            gGcEmergencyInfo.step           = GC_EMERGENCY_WAIT_GC_FINISH;
        }
        else
        {
            depTime = (uint32_t)HalTimer_GetElapsedTimeMsec(gGcStatistic.depStartTime);
            gGcStatistic.depMaxTime         = MAX(depTime, gGcStatistic.depMaxTime);

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = depTime;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcStopEmergency, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] \033[7;Emergency gc end   -> Time|%d (ms)\033[m\n", depTime));

            gGcStateInfo.weight.critical    = FALSE;
        }
    }

    if (gcForceCnt >= avaCnt)
    {
        ratioIncCnt = GC_ChkGapCnt(gcForceCnt, avaCnt);
        inc         = GC_QOS_MODIFY_THRES_CNT(ratioIncCnt, thresholdCnt);
    }
    else
    {
        overTh      = TRUE;
        ratioIncCnt = (avaCnt - gcForceCnt);
        ratioIncCnt = MIN(GC_QOS_MAX_HOST_INC_CNT, ratioIncCnt);
        extraCount  = (GC_QOS_MODIFY_THRES_CNT(ratioIncCnt, thresholdCnt));
    }

    gGcLastQosInfo  = gGcStateInfo.weight;

    MEM_COPY(&gGcLastQosInfo, &gGcStateInfo.weight, sizeof(GcQosInfo_t));

    if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_OPEN))
    {
        hostRu          = PU_POOL_TAIL(SRU_PU_ID, RU_STATE_OPEN);
        hostValidPuCnt  = (SRU_NODE_VALID_PU_CNT(hostRu));
    }
    else
    {
        hostValidPuCnt  = MAX_DIE_NUM;
    }

    if (PU_POOL_CNT(SRU_PU_ID, (RU_STATE_OPEN + NORMAL_STREAM_COUNT)))
    {
        gcRu            = PU_POOL_TAIL(SRU_PU_ID, (RU_STATE_OPEN + NORMAL_STREAM_COUNT));
        gcValidPuCnt    = (SRU_NODE_VALID_PU_CNT(gcRu));
    }
    else
    {
        gcValidPuCnt    = MAX_DIE_NUM;
    }

    //QoS setting   -------------------v-------------------

    //Source ru/
    gGcStateInfo.weight.gcThresholdCnt      = ((uint64_t)validVac * thresholdCnt / totalCnt);
    gcFloat                                 = ((uint64_t)validVac * thresholdCnt * 10 / totalCnt) % 10;

    gGcFloatCnt += gcFloat;

    if (gGcFloatCnt >= 10)
    {
        gGcStateInfo.weight.gcThresholdCnt++;
        gGcFloatCnt -= 10;
    }

    gGcStateInfo.weight.hostThresholdCnt    = thresholdCnt - gGcStateInfo.weight.gcThresholdCnt;

    //Free pool ru count
    gGcStateInfo.weight.ruNotEnough         = ((overTh == FALSE) && (ratioIncCnt >= GC_QOS_MIN_GAP_CNT))? TRUE : FALSE;
    // gGcStateInfo.weight.hostThresholdCnt   += extraCount;
    gGcStateInfo.weight.gcThresholdCnt     += inc;

    if (gGcStateInfo.weight.gcThresholdCnt >= extraCount)
    {
        gGcStateInfo.weight.gcThresholdCnt -= extraCount;
    }

    if (gGcStateInfo.weight.hostThresholdCnt < 1) gGcStateInfo.weight.hostThresholdCnt  = 1;
    if (gGcStateInfo.weight.gcThresholdCnt < 1)   gGcStateInfo.weight.gcThresholdCnt    = 1;

    GC_CheckQos(QOS_COUNT_RESET);

    //QoS setting   -------------------^-------------------

    if (validVac == 0)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcStateInfo.srcRu;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGcSrcVacIsZero, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x Vac = 0!!\n", gGcStateInfo.srcRu));
    }

    gGcStateInfo.weight.currChkRatio = 1;

    if (setQos)
    {
        //Tracelog
        TraceLogGcInfo_t    traceLogGcInfo = {0};

        traceLogGcInfo.srcRu        = gGcStateInfo.srcRu;
        traceLogGcInfo.validPuCnt   = (SRU_NODE_VALID_PU_CNT(gGcStateInfo.srcRu) -  1);
        traceLogGcInfo.hostThCnt    = gGcStateInfo.weight.hostThresholdCnt;
        traceLogGcInfo.gcThCnt      = gGcStateInfo.weight.gcThresholdCnt;
        traceLogGcInfo.overTh       = overTh;
        traceLogGcInfo.ratioIncCnt  = ratioIncCnt;
        traceLogGcInfo.errorCase    = gGcStateInfo.weight.errorCase;
        traceLogGcInfo.gcRatio      = gcRatio;
        traceLogGcInfo.stream       = SRU_NODE_STRM(traceLogGcInfo.srcRu);

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_INFO(cTrGc, &traceLogGcInfo, sizeof(TraceLogGcInfo_t));
        #endif

        #if (VPINFO_ENABLE == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x S|%1d VPC|%3d FPC|%3d Hth|%5d Gth|%5d O|%d GapC|%4d E|%1d R|%02d.%02d(%%)\n",
                    traceLogGcInfo.srcRu,
                    traceLogGcInfo.stream,
                    traceLogGcInfo.validPuCnt,
                    (gSRUFullPlaneCnt[traceLogGcInfo.srcRu] - 1),
                    traceLogGcInfo.hostThCnt,
                    traceLogGcInfo.gcThCnt,
                    overTh,
                    ratioIncCnt,
                    traceLogGcInfo.errorCase,
                    gcRatio,
                    floatValue));
        #else
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x S|%1d VPC|%3d Hth|%5d Gth|%5d O|%d GapC|%4d E|%1d R|%02d.%02d(%%)\n",
                    traceLogGcInfo.srcRu,
                    traceLogGcInfo.stream,
                    traceLogGcInfo.validPuCnt,
                    traceLogGcInfo.hostThCnt,
                    traceLogGcInfo.gcThCnt,
                    overTh,
                    ratioIncCnt,
                    traceLogGcInfo.errorCase,
                    gcRatio,
                    floatValue));
        #endif
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Qos Check (Write Halt or GC Halt)

    @param[in]  QoS type
    @param[out] True/false (can isssue write or not)
**/
//-----------------------------------------------------------------------------
bool GC_CheckQos(const tGC_QOS_TYPE type)
{
    uint32_t currChkRatio = gGcStateInfo.weight.currChkRatio, hostThresCnt = gGcStateInfo.weight.hostThresholdCnt, gcThresCnt = gGcStateInfo.weight.gcThresholdCnt, chkHostCnt = hostThresCnt, chkGcCnt = gcThresCnt, maxRound = GC_QOS_THRES_MAX_CNK_ROUND;
    bool     lastRound    = FALSE;

    if (maxRound != currChkRatio)
    {
        if (maxRound <= hostThresCnt)
        {
            chkHostCnt  = hostThresCnt * currChkRatio / maxRound;

            if (chkHostCnt == 0) chkHostCnt = 1;

            chkGcCnt = gcThresCnt * currChkRatio / maxRound;

            if (chkGcCnt == 0) chkGcCnt = 1;
        }
    }
    else
    {
        lastRound = TRUE;
    }

    switch (type)
    {
        case QOS_HOST_CHECK:
        {
            if ((gGcStateInfo.forceStopGc) || (gShutDownEvent)) //Need to consider this case
            {
                return TRUE;
            }
            else if (gGcStateInfo.weight.critical)
            {
                return FALSE;
            }
            else if (gGcStateInfo.weight.hostCnt >= chkHostCnt)
            {
                if (gGcStateInfo.weight.gcCnt    >= chkGcCnt)
                {
                    if (lastRound)
                    {
                        gGcStateInfo.weight.hostCnt  -= gGcStateInfo.weight.hostThresholdCnt;

                        if (gGcStateInfo.weight.gcByPass)
                        {
                            gGcStateInfo.weight.gcCnt = 0;
                        }
                        else
                        {
                            gGcStateInfo.weight.gcCnt -= gGcStateInfo.weight.gcThresholdCnt;
                        }

                        gGcStateInfo.weight.currChkRatio = 1;
                    }
                    else
                    {
                        gGcStateInfo.weight.currChkRatio++;
                    }

                    gPreReadCnt = 0;

                    chkHostCnt = hostThresCnt * gGcStateInfo.weight.currChkRatio / maxRound;

                    if (gGcStateInfo.weight.hostCnt >= chkHostCnt) return FALSE; //Need to consider this case
                }
                else return FALSE;
            }
            break;
        }
        case QOS_GC_CHECK:
        {
            bool     readOnlyMode   = FALSE;

            #if (SUPPORT_READ_ONLY_MODE)
            readOnlyMode = gReadOnlyMode;
            #endif

            if (gGcStateInfo.weight.gcByPass || readOnlyMode) return TRUE;
            else if (gGcStateInfo.weight.gcCnt   >= chkGcCnt)
            {
                if (gGcStateInfo.weight.hostCnt  >= chkHostCnt)
                {
                    if (lastRound)
                    {
                        gGcStateInfo.weight.hostCnt     -= gGcStateInfo.weight.hostThresholdCnt;
                        gGcStateInfo.weight.gcCnt       -= gGcStateInfo.weight.gcThresholdCnt;
                        gGcStateInfo.weight.currChkRatio = 1;
                    }
                    else
                    {
                        gGcStateInfo.weight.currChkRatio++;
                    }

                    chkGcCnt = gcThresCnt * gGcStateInfo.weight.currChkRatio / maxRound;

                    gPreReadCnt = 0;

                    if (gGcStateInfo.weight.gcCnt >= chkGcCnt) return FALSE; //Need to consider this case
                }
                else return FALSE;
            }
            break;
        }
        case QOS_COUNT_RESET:
        {
            GcQosInfo_t lastQosInfo = gGcLastQosInfo;
            uint32_t    hostCurrTh, gcCurrTh, hostCurrCnt = 0, gcCurrCnt = 0, hostLastRatio, gcLastRatio;

            if (lastQosInfo.hostThresholdCnt != 0)
            {
                hostLastRatio   = lastQosInfo.hostCnt * 100 / lastQosInfo.hostThresholdCnt;  // uint(%)
                gcLastRatio     = lastQosInfo.gcCnt   * 100 / lastQosInfo.gcThresholdCnt;    // uint(%)
                hostCurrTh      = gGcStateInfo.weight.hostThresholdCnt;
                gcCurrTh        = gGcStateInfo.weight.gcThresholdCnt;
                hostCurrCnt     = hostLastRatio * hostCurrTh / 100;
                // gcCurrCnt       = (lastQosInfo.critical == FALSE)? gcLastRatio * gcCurrTh / 100 : 0;
                gcCurrCnt       = (lastQosInfo.gcByPass == FALSE)? gcLastRatio * gcCurrTh / 100 : 0;
            }

            gGcStateInfo.weight.hostCnt  = hostCurrCnt;
            gGcStateInfo.weight.gcCnt    = gcCurrCnt;

            #if (GC_DEBUG_MSG == TRUE)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ]        HOST LAST T|%6x, GC LAST T|%6x\n", lastQosInfo.hostThresholdCnt, lastQosInfo.gcThresholdCnt));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ]             LAST C|%6x,    LAST C|%6x\n", lastQosInfo.hostCnt, lastQosInfo.gcCnt));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ]             LAST R|%6x,    LAST R|%6x\n", hostLastRatio, gcLastRatio));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ]             CURR T|%6x,    CURR T|%6x\n", gGcStateInfo.weight.hostThresholdCnt, gGcStateInfo.weight.gcThresholdCnt));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ]             CURR C|%6x,    CURR C|%6x\n", hostCurrCnt, gcCurrCnt));
            #endif
            break;
        }
        case QOS_COUNT_CLR:
        {
            gGcStateInfo.weight.hostCnt          = 0;
            gGcStateInfo.weight.gcCnt            = 0;
            // gGcStateInfo.weight.hostThresholdCnt = MAX_AU_CNT_PER_WL;
            // gGcStateInfo.weight.gcThresholdCnt   = MAX_AU_CNT_PER_WL;
            break;
        }
        default:
            ASSERT(0);
    }

    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    GC - Qos Count Add

    @param[in]  QoS type
    @param[in]  Au count
**/
//-----------------------------------------------------------------------------
void GC_AddQosCnt(const tGC_QOS_TYPE type, const uint32_t count)
{
    if (type == QOS_HOST_CHECK)
    {
        gGcStateInfo.weight.hostCnt  += count;
    }
    else
    {
        gGcStateInfo.weight.gcCnt    += count;
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Divide sru info, Normal mode only!

    @param[in]  Pointer to gc state
    @param[in]  Divide type ->  0 : source      ru
                                1 : destination ru
    @param[in]  Stream id
**/
//-----------------------------------------------------------------------------
void GC_DivideSruInfo(const GcStateInfo_t* pGcStateInfo, bool destRu, const uint8_t stream)
{
    #if (VPINFO_ENABLE == TRUE)
    uint32_t sru;

    for (uint32_t die = 0; die < MAX_DIE_NUM; die++)
    {
        if (destRu == FALSE)
        {
            sru = pGcStateInfo->srcRu;
            gGcStateInfo.pSrcVpInfo[die].vpInfo     = PU_RU_NODE_V_PLINFO(die, sru);
        }
        else
        {
            sru = pGcStateInfo->destRu;
            gGcStateInfo.pDestVpInfo[die].vpInfo    = PU_RU_NODE_V_PLINFO(die, sru);
        }
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    GC - Check read sequentially

    @param[in]  First  physical block address
    @param[in]  Second physical block address
    @param[in]  First  upper wl
    @param[in]  Second upper wl
    @param[in]  Sequential adu count
    @param[out] True/false (read sequentially or not)
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE bool GC_CheckReadSeq(const FtlFragPba4B_t oldPba1, const FtlFragPba4B_t oldPba2, const uint8_t upWl1, const uint8_t upWl2, uint32_t* seqCnt)
{
    uint32_t cnt = *seqCnt;

    if ((upWl1 == upWl2) && \
        ((oldPba1.all32 & PBA_ClST_MASK) == (oldPba2.all32 & PBA_ClST_MASK)) && \
        ((oldPba1.b.clst + 1) == oldPba2.b.clst))
    {
         *seqCnt = ++cnt;
         return (TRUE);
    }
    else
    {
         return (FALSE);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - In-flight read buffer allocate

    @param[in]  Pu index
    @param[out] Pointer to in-flight read buffer
**/
//-----------------------------------------------------------------------------
GcInfInfo_t* GC_InfBufAloc(void)
{
    uint32_t    infBmp  = gGcInfMgr.bmp;
    uint32_t    idx     = BYTE_MASK;

    ASSERT(infBmp != 0);

    idx = GET_FIRST_ACT_BIT_FROM_BMP(infBmp);
    gGcInfMgr.bmp &= ~(BIT(idx));
    gGcInfMgr.cnt--;

    return (GC_GET_INF_PTR_FROM_IDX(idx));
}

//-----------------------------------------------------------------------------
/**
    GC - In-flight read buffer release

    @param[in]  In-flight buffer index
**/
//-----------------------------------------------------------------------------
void GC_InfBufRel(GcInfInfo_t* pInfBuf)
{
    uint32_t idx;

    pInfBuf->srcRu      = WORD_MASK;
    pInfBuf->srcDone    = FALSE;
    idx                 = GC_GET_INF_IDX_FROM_PTR(pInfBuf);

    gGcInfMgr.bmp |= (BIT(idx));
    gGcInfMgr.cnt++;
}

//-----------------------------------------------------------------------------
/**
    GC - Check specific pu&ru have in-flight read buffer ot not

    @param[in]  Source pu index
    @param[in]  Source ru
    @param[out] Pointer to in-flight read buffer
**/
//-----------------------------------------------------------------------------
GcInfInfo_t* GC_FastChkInfBuf(uint16_t srcRu)
{
    GcInfInfo_t* pInfBuf = NULL;
    uint8_t      idx;
    bool         check = FALSE;

    for (idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
    {
        pInfBuf = GC_GET_INF_PTR_FROM_IDX(idx);
        if (pInfBuf->srcRu == srcRu)
        {
            check = TRUE;
            break;
        }
    }

    if (check == FALSE) pInfBuf = NULL;

    return pInfBuf;
}

//-----------------------------------------------------------------------------
/**
    GC - Init in-flight read buffer information

    @param[in]  Source ru
    @param[in]  Partial init
**/
//-----------------------------------------------------------------------------
static void GC_InitInfInfo(const uint16_t srcRu)
{
    GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(srcRu);
    bool         check;

    check = (pInfBuf != NULL)? TRUE : FALSE;

    if (check == FALSE)
    {
        pInfBuf = GC_InfBufAloc();
        pInfBuf->readCnt = 0;
        pInfBuf->srcRu   = srcRu;
        #if (PLP_PARTIAL_DEBUG)
        DDebug_Log(cLogGc, cLogInfo, ("[INIF] Check|%01x SRU|0x%04x\n",check, pu, srcRu));
        #endif
    }

    pInfBuf->srcDone = FALSE;
}

//-----------------------------------------------------------------------------
/**
    GC - Set specific ru's in-flight read buffer src done

    @param[in]  Source ru
**/
//-----------------------------------------------------------------------------
static void GC_SetInfSrcDone(const uint16_t srcRu, uint8_t type)
{
    GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(srcRu);
    bool         check;

    check = (pInfBuf != NULL)? TRUE : FALSE;

    if (check == TRUE)
    {
        pInfBuf->srcDone = TRUE;
    }
    else
    {
        Debug_Log(cLogGc, cLogError, ("[GC  ] Read SI NO FIND SRU|0x%4x type|%d\n", srcRu, type));
        GC_DumpInfo(GC_DUMP_INF_RU, 0, 0, 0);
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Check in-flight read buffer can release or not

    @param[in]  Pointer to in-flight read buffer
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_ChkInfBufRel(GcInfInfo_t* pInfBuf)
{
    uint32_t srcRu = pInfBuf->srcRu;

    if ((pInfBuf->readCnt == 0) && (pInfBuf->srcDone))
    {
        if (SRU_NODE_ST(srcRu) == RU_STATE_WFR)
        {
            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogGcCommonInfo_t traceLogInfo = {0};
            traceLogInfo.dw[0] = srcRu;
            TRACELOG_RECORD_INFO(cTrGcSrcRuInfChk, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogFtl, cLogInfo, ("[GC  ] SRU|0x%4X read all finish\n", srcRu));

            if (PlmtCtrl_PushRu(srcRu, RU_STATE_FREE, RU_SORT_EC) == FALSE)
            {
                //Tracelog
                #if (BUF_TRACELOG_ENABLE == TRUE)
                TraceLogRelSRUInfo_t traceLogRelSRUInfo = {0};


                traceLogRelSRUInfo.sru          = srcRu;
                traceLogRelSRUInfo.RuCnt        = PU_AVAILABLE_RU_CNT();
                traceLogRelSRUInfo.FreeRuCnt    = PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE);

                TRACELOG_RECORD_INFO(cTrReleaseSRu, &traceLogRelSRUInfo, sizeof(TraceLogRelSRUInfo_t));
                #endif

                Debug_Log(cLogFtl, cLogInfo, ("[PLMT] SRU|0x%4X REL A|%4d F|%4d\n", srcRu, PU_AVAILABLE_RU_CNT(), PU_POOL_CNT(SRU_PU_ID, RU_STATE_FREE)));
            }
        }

        GC_InfBufRel(pInfBuf);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Check specific ru in-flight read count

    @param[in]  Source ru
    @param[out] Read count
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t GC_ChkReadCount(const uint16_t srcRu)
{
    GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(srcRu);
    bool         check;

    check = (pInfBuf != NULL)? TRUE : FALSE;

    if (check == TRUE)
    {
        GC_ChkInfBufRel(pInfBuf);
    }
    else
    {
        Debug_Log(cLogGc, cLogError, ("[GC  ] Read CC NO FIND SRU|0x%4x\n", srcRu));
        GC_DumpInfo(GC_DUMP_INF_RU, 0, 0, 0);
        ASSERT(0);
    }

    return (pInfBuf->readCnt);
}

//-----------------------------------------------------------------------------
/**
    GC - Increase in-flight read count

    @param[in]  Source ru
    @param[in]  Read count
    @param[in]  Increase type
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_IncReadCount(const uint16_t srcRu, const uint32_t count, tGC_R_INC_TYPE type)
{
    GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(srcRu);
    uint32_t     readCnt;
    bool         check;

    check = (pInfBuf != NULL)? TRUE : FALSE;

    if (check == TRUE)
    {
        readCnt          = pInfBuf->readCnt;
        readCnt         += count;
        pInfBuf->readCnt = readCnt;
    }
    else
    {
        Debug_Log(cLogGc, cLogError, ("[GC  ] Read IC NO FIND SRU|0x%4x Cnt|%d T|%2d\n", srcRu, count, type));
        GC_DumpInfo(GC_DUMP_INF_RU, 0, 0, 0);
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Decrease in-flight read count

    @param[in]  Source ru
    @param[in]  Read count
    @param[in]  Decrease type
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_DecReadCount(const uint16_t srcRu, const uint32_t count, tGC_R_DEC_TYPE type)
{
    GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(srcRu);
    uint32_t     readCnt;
    bool         check;

    check = (pInfBuf != NULL)? TRUE : FALSE;

    if (check == TRUE)
    {
        readCnt = pInfBuf->readCnt;

        if (readCnt >= count)
        {
            readCnt          -= count;
            pInfBuf->readCnt  = readCnt;
            GC_ChkInfBufRel(pInfBuf);
        }
        else
        {
            Debug_Log(cLogGc, cLogError, ("[GC  ] Read C Error SRU|0x%4x CC|%d UC|%d Type|%d\n", srcRu, pInfBuf->readCnt, count, type));
            GC_DumpInfo(GC_DUMP_INF_RU, 0, 0, 0);
            ASSERT(0);
        }
    }
    else
    {
        Debug_Log(cLogGc, cLogError, ("[GC  ] Read DC NO FIND SRU|0x%4x UC|%d P2L|%d\n", srcRu, count, type));
        GC_DumpInfo(GC_DUMP_INF_RU, 0, 0, 0);
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Check ru count between force count & current available count

    @param[in]  Force count
    @param[in]  Current available count
**/
//-----------------------------------------------------------------------------
uint16_t GC_ChkGapCnt(const uint16_t forceCnt, const uint16_t avaCnt)
{
    // PlacementMgr_t* plmtMgr;
    // uint32_t        plmtID;
    // uint32_t        freeAuCnt = 0;
    // uint16_t        gapCount, ru, validPuCnt, avaBlkCnt = 0, maxPuCnt;
    // uint8_t         raidDieCnt = 0, stream, maxChkStreamCnt = gGcNormalStreamCnt;

    // gapCount = forceCnt - avaCnt;

    // for (stream = 0; stream < maxChkStreamCnt; stream++)
    // {
    //     if (PU_POOL_CNT(SRU_PU_ID, (RU_STATE_OPEN + stream)))
    //     {
    //         plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    //         plmtMgr     = &PLMTMGR(plmtID);
    //         ru          = plmtMgr->paaL.ru;
    //         validPuCnt  = SRU_NODE_VALID_PU_CNT(ru);
    //         freeAuCnt  += (((gNfInfo.numPage - plmtMgr->paaL.page) * gNfInfo.numPlane * gNfInfo.numFrag) * validPuCnt);

    //         ASSERT(validPuCnt != 0);
    //     }

    //     #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    //     raidDieCnt  = 1;
    //     #endif
    //     maxPuCnt    = (gNfInfo.numDie - raidDieCnt);
    //     avaBlkCnt   = freeAuCnt / (MAX_AU_CNT_PER_RU * maxPuCnt);
    // }

    // return ((gapCount >= avaBlkCnt)? (gapCount - avaBlkCnt) : 0);
    // return ((avaCnt >= forceCnt)? 0 : (forceCnt - avaCnt));
    return (forceCnt - avaCnt);
}

//-----------------------------------------------------------------------------
/**
    GC - Prepare gc read fio msg & assign write physical address & allocate buffer

    @param[in]  Pointer to acr job info
    @param[out] True/false (finish read req from p2l acr job or not)
**/
//-----------------------------------------------------------------------------
bool GC_ProcReadReq(AcrP2lJob_t* pAcrJob)
{
#if (ENABLE_GC == TRUE)
    PlacementMgr_t* plmtMgr;
    AcrOldPba*      pOldAcr;
    FioReq_t*       pReq;
    Aux_t*          pAuxBuf;
    void*           pEntry;
    FtlFragPba4B_t  readPba = {0}, nextPba = {0};
    uint32_t        bufAddr, updIdx, updPu, bufIdx, acrIdx, plmtID, readBmp, laa, nsId, readIdx, nextIdx, upPage = 0, servIdx, seqCnt = 1;
    uint32_t        localQID, srcRu;
    uint32_t        waitPool, stream, destStream, errorCase, maxCnt;
    bool            noDest = FALSE, noBuf = FALSE, postPone = FALSE, nextBuf = FALSE, beIpccPending[BE_CPU_NUM] = {0}, beQID, noAcr = FALSE, msbEnable = gFtlMsbEnable, preRead = FALSE;

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    if (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= GC_INTERNAL_RSVD_RAID_REQ)
    {
        #if (GC_PERF_MONITOR)
        gGcPerfMon.noRaidReq++;
        #endif
        return (FALSE);
    }
    #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
    else if (gRaidReqInfo->reqCnt[GC_STREAM_ID] >= gMaxDieFlushThres)
    {
        #if (GC_PERF_MONITOR)
        gGcPerfMon.flushPendCnt++;
        #endif
        return (FALSE);
    }
    #endif
    #endif

    servIdx = pAcrJob->currReadIdx;
    readBmp = pAcrJob->validBmp;
    upPage  = pAcrJob->upPage;
    stream  = GC_STREAM_ID;
    srcRu   = gGcStateInfo.srcRu;

    if (readBmp == 0)
    {
        goto srcDoneCheck;
    }
    else
    {
        if (gGcStateInfo.srcAllInValid) gGcStateInfo.srcAllInValid = FALSE;
    }

    /* __________________________________ *\
       |     ____       ____      _____   |
       |    / __ \     / __ \    /  ___|  |
       |   / /  \ \   / /  \ \   | (___   |
       |   | |  | |   | |  | |   \___  \  |
       |   \ \__/ \   \ \__/ /    ___) |  |
       |    \____\ \   \____/    |_____/  |
       |          \_\                     |
       |__________________________________|
    \*                                    */
    if (GC_CheckQos(QOS_GC_CHECK) == FALSE)
    {
        if ((!msbEnable) || (gPreReadCnt >= gPreReadThresCnt) || (gWCmdCnt <= 1))
        {
            #if (GC_PERF_MONITOR)
            gGcPerfMon.qosGcByPassCnt++;
            #endif
            return (FALSE);
        }
        else
        {
            preRead = TRUE; // 16T need to do this operate or performance may be down
        }
    }

    plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr = &PLMTMGR(plmtID);

    if (plmtMgr->paaL.ru == INVALID_RU)
    {
        gGcStateInfo.destRu = GC_DEFAULT_RU;
        if (readBmp == 0) pAcrJob->gcProcDone = TRUE;
        return (TRUE);
    }

    #if (GC_TAA_UPDATE_ACR == TRUE)
    if (gTaaCnt < (ACR_MAX_TAA_WRITE_CNT * CountNumberOfOnes(readBmp)))
    {
        return (FALSE);
    }
    #endif

    destStream = gGcStateInfo.stream;

    if (destStream >= NORMAL_STREAM_COUNT) // Could not be happened
    {
        Debug_Printf("[GC  ] SRU|0x%4x Error stream|%d\n", srcRu, destStream);

        if (srcRu < gNfInfo.numBlockLogical)
        {
            Debug_Printf("[GC  ] Reset src stream to %d\n", SRU_NODE_STRM(srcRu));
            gGcStateInfo.stream = destStream = SRU_NODE_STRM(srcRu);
        }
    }

    errorCase = gGcStateInfo.weight.errorCase;
    noBuf     = ((GC_BUF_CNT_QUICK_CHECK < 2) && (gFastWriteBufBmp == 0))? TRUE : FALSE;
    noAcr     = (ACR_FAST_PEEK_FREE_CNT() < 2)? TRUE : FALSE;

    if (readBmp)
    {
        if (    (noBuf == TRUE)                                                                 || \
                (noAcr == TRUE)                                                                 || \
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT)                   || \
                (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) )
        {
            #if (GC_PERF_MONITOR)
            if (noAcr == TRUE)
            {
                gGcPerfMon.noAcrCnt++;
            }
            if (noBuf)
            {
                gGcPerfMon.noGCBufCnt++;
            }
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT)
            {
                gGcPerfMon.noFio++;
            }
            #endif

            return (FALSE);
        }
    }

    //Read old acr address at dtcm to send gc read
    while (readBmp && noDest == FALSE)
    {
        plmtID               = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr              = &PLMTMGR(plmtID);
        bufIdx               = BUFIDX_OF_PLID(plmtID);
        noBuf                = (bufIdx == GC_BUF_UNALLOC_IDX)? TRUE : FALSE;
        nextIdx              = GET_FIRST_ACT_BIT_FROM_BMP(readBmp);
        readPba = nextPba    = ACR_GetOldPba(pAcrJob->oldPba, nextIdx);
        pReq                 = PlmtCtrl_PopFioReq(cReqMediaReadGc, BUFF2BE_GCREAD, 0, plmtID, destStream);
        pReq->reqHdr.sqId    = plmtMgr->paaL.ofst;

        if (msbEnable)
        {
            pReq->reqHdr.die = LEH_TO_DIE(readPba.msb.lun, readPba.msb.ce, readPba.msb.ch);
            pReq->sq.paaAddr = FTL_FillFioPaaAddr(readPba, pAcrJob->upPage);
        }
        else
        {
            pReq->reqHdr.die = LEH_TO_DIE(readPba.b.lun, readPba.b.ce, readPba.b.ch);
            pReq->sq.paaAddr = readPba.all32;
        }

        pReq->sq.bufAddr     = 0;
        pReq->sRu            = srcRu;

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        pReq->sq.raidCmd     = RAID_CMD_XOR;
        pReq->sq.raidGroup   = gRaidReqInfo->tail[stream]->raidGroup;
        #endif

        ASSERT(readPba.b.block < gNfInfo.numBlockPhysical);

        updIdx   = plmtMgr->paaL.ofst;
        updPu    = plmtMgr->puIdx;
        #if (VPINFO_ENABLE == TRUE)
        uint32_t destPlaneCnt = gGcStateInfo.pDestVpInfo[updPu].cnt;

        maxCnt   = (destPlaneCnt * gNfInfo.numFrag * gNfInfo.numProgUnit);
        #else
        maxCnt   = (MAX_AU_CNT_PER_WL);
        #endif

        //Fill gc read pba & assign new pba
        do
        {
            readIdx  = nextIdx;
            readBmp &= ~(BIT(nextIdx));
            laa      = pAcrJob->lbaInfo[servIdx].laa;
            nsId     = pAcrJob->lbaInfo[servIdx].nsId;

            if (seqCnt == 1 && noBuf == FALSE)
            {
                pReq->sq.gcBufIdx   = bufIdx;
                bufAddr             = (GC_BUF_ADDR(bufIdx, updIdx, destStream)) >> 2;
                pReq->sq.bufAddr    = bufAddr;
            }

            //-------Assign New Pba
            BEGIN_GC_PERF_COUNTER();
            PlmtCtrl_AssignGcPba(plmtID, laa, nsId);
            STAGE_GC_PERF_COUNTER(cGc_AssPba);

            if (seqCnt == 1 && pReq->sq.bufAddr == 0)
            {
                pReq->sq.gcBufIdx   = bufIdx    = BUFIDX_OF_PLID(plmtID);
                bufAddr             = (GC_BUF_ADDR(bufIdx, updIdx, destStream)) >> 2;
                pReq->sq.bufAddr    = bufAddr;
            }

            acrIdx  = gGcBufInfo[bufIdx].acrIdx;
            pOldAcr = ACR_GET_OLD_PTR(acrIdx);

            //-------Write old pba information to ddr
            BEGIN_GC_PERF_COUNTER();
            ACR_UpdateOldInfo(pOldAcr, updIdx, laa, nsId, upPage, nextPba, maxCnt);
            STAGE_GC_PERF_COUNTER(cGc_UpdAcr);

            updIdx++;

            if (BUFIDX_OF_PLID(plmtID) == GC_BUF_UNALLOC_IDX)
            {
                nextBuf = TRUE;
                updPu   = plmtMgr->puIdx;
                updIdx  = 0;
            }

            if (plmtMgr->paaL.ru == INVALID_RU)
            {
                #if (GC_DEBUG_MSG == TRUE)
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Need to allocate next dest!!\n"));
                #endif
                gGcStateInfo.destRu = GC_DEFAULT_RU;
                noDest = TRUE;
            }

            if (readBmp)
            {
                nextIdx = GET_FIRST_ACT_BIT_FROM_BMP(readBmp);
                nextPba = ACR_GetOldPba(pAcrJob->oldPba, nextIdx);
            }

            servIdx++;
            //16T device can bypass check upper wl
        } while ( (nextBuf == FALSE) && (readBmp) && (++readIdx == nextIdx) && (GC_CheckReadSeq(ACR_GetOldPba(pAcrJob->oldPba, (readIdx - 1)), nextPba, 0, 0, &seqCnt) == TRUE) );

        /* __________________________________ *\
          |     ____       ____      _____   |
          |    / __ \     / __ \    /  ___|  |
          |   / /  \ \   / /  \ \   | (___   |
          |   | |  | |   | |  | |   \___  \  |
          |   \ \__/ \   \ \__/ /    ___) |  |
          |    \____\ \   \____/    |_____/  |
          |          \_\                     |
          |__________________________________|
        \*                                    */
        GC_AddQosCnt(QOS_GC_CHECK, seqCnt);

        if ((errorCase) && (gGcStateInfo.weight.wearLeveling == FALSE))
        {
            gGcStatistic.refreshedSectors += seqCnt;
        }

        pReq->sq.paaCnt             = seqCnt;
        pReq->reqHdr.readFlowCtrl   = cXferFwll;
        waitPool                    = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
        localQID                    = cBufferB0_SqIoCmd + waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;
        seqCnt                      = 1;
        nextBuf                     = FALSE;
        pAcrJob->currReadIdx        = servIdx;
        pAcrJob->validBmp           = readBmp;
        beQID                       = waitPool - FIO_REQ_POOL_WAIT_BE0_IPC;
        beIpccPending[beQID]        = gFioReqInfo->reqCnt[waitPool]? TRUE : FALSE;
        postPone                    = beIpccPending[beQID]? TRUE : FALSE;

        #if (TEST_GC_NO_READ == FALSE)
        if ((postPone == FALSE) && ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t))) != NULL))
        {
            MEM_COPY((void*)pEntry, (void*)&(pReq->reqHdr), sizeof(MsgReqSq_t));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[localQID], sizeof(MsgReqSq_t));
            gMediaReqCnt[(localQID - cBufferB0_SqIoCmd)]++;
            #if (BUFF_PERF_MEDIA_CHK)
            gFioTimeMonitor[pReq->reqHdr.rid].tick = (uint64_t)HalTimer_ReadGlobalTimerTick();
            #endif

            // gDieReadCnt[pReq->reqHdr.die]++;
        }
        else
        {
            if (beIpccPending[beQID] == FALSE) beIpccPending[beQID] = TRUE;
            FIO_PushReq(waitPool, pReq);
        }
        #else
        GC_ProcReadCmplt(pReq);
        #endif
    }

    if (preRead)
    {
        gPreReadCnt++;
    }

    if (noDest == FALSE)
    {
        ASSERT(readBmp == 0);
    }
    else
    {
        if (readBmp == 0)
        {
            pAcrJob->gcProcDone = TRUE;
        }
        return (TRUE);
    }

    // ASSERT(servIdx <= ACR_MAX_AU_CNT_PER_OLD_CMD);

    srcDoneCheck:

    if (pAcrJob->srcDone == TRUE) //force close one wl
    {
        if (PlmtCtrl_CheckGcForceFlush() == FALSE) return (FALSE);
    }

    pAcrJob->gcProcDone = TRUE;
#endif
    return (TRUE);
}

//-----------------------------------------------------------------------------
/**
    GC - Prepare gc write fio msg

    @param[in]  Pointer to fio request
**/
//-----------------------------------------------------------------------------
void GC_ProcWriteReq(FioReq_t* pReq)
{
    GcBufInfo_t gcBufInfo;
    uint32_t    auxAddr, page, gcBufIdx, progRu, progWl, progPu, bufAddr, stream, auFmt = pReq->reqHdr.auFmt;

    gcBufIdx            = pReq->sq.gcBufIdx;
    progRu              = gGcBufInfo[gcBufIdx].destRu;
    progWl              = gGcBufInfo[gcBufIdx].progWl;
    progPu              = gGcBufInfo[gcBufIdx].progPu;
    page                = (progWl * gNfInfo.numProgUnit);
    stream              = auFmt - cMediaAuFmtE2e4KBAux;
    bufAddr             = (GC_BUF_ADDR(gcBufIdx, 0, stream)) >> 2;
    pReq->reqHdr.op     = cReqMediaWrite;
    pReq->sq.paaL.ru    = progRu;
    pReq->sq.paaL.page  = page;
    pReq->sq.css        = BUFF2BE_GCWRITE;
    pReq->sq.bufAddr    = bufAddr;
    pReq->reqHdr.die    = progPu;
    #if (METADATA_FUNC_SUPPORT == TRUE)
    pReq->reqHdr.auFmt  = auFmt;
    #else
    pReq->reqHdr.auFmt  = cMediaAuFmtE2e512BAux; //cMediaAuFmtE2e4KBAux
    #endif

    #if (VPINFO_ENABLE == TRUE)
    pReq->sq.plInfo     = gGcBufInfo[gcBufIdx].vpInfo.all8;
    #else
    pReq->sq.plCnt      = MAX_PL_PER_RU;
    #endif

    pReq->sq.auxAddr    = ((uint32_t)gGCAuxBuffer + \
                          ((uint32_t)((gcBufIdx * CACHE_FLUSH_ONE_DIE_CNT)) * sizeof(Aux_t)));

    ASSERT(progWl < gNfInfo.numWl);

    Buffer_OrderFlushReq(pReq, GC_STREAM_ID);
}

//-----------------------------------------------------------------------------
/**
    GC - Process gc read complete from backend

    @param[in]  Pointer to fio job
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_ProcReadCmplt(FioReq_t* pReq)
{
    uint32_t bufIdx = pReq->sq.gcBufIdx, servRu = pReq->sRu;
    uint32_t paaCnt = pReq->sq.paaCnt;

    GC_DecReadCount(servRu, paaCnt, GC_R_DEC_DATA);

    gGcBufInfo[bufIdx].readDoneCnt += paaCnt;

    if (gGcBufInfo[bufIdx].readDoneCnt == gGcBufInfo[bufIdx].minWriteCnt)
    {
        GC_ProcWriteReq(pReq);
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Process gc write complete from backend

    @param[in]  Pointer to fio job
**/
//-----------------------------------------------------------------------------
void GC_ProcWriteCmplt(FioReq_t* pReq)
{
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    PlmtCtrl_RaidFioFill(pReq->sq.raidGroup, GC_STREAM_ID, pReq->plmtID, pReq);
    #endif

    if (gGcStateInfo.shutdownGc)
    {
        uint32_t progAuCnt;
        bool     p2lReadFail = FALSE;

        #if (VPINFO_ENABLE == TRUE)
        progAuCnt = (gNfInfo.numProgUnit * gNfInfo.numFrag * pReq->sq.plCnt);
        #else
        progAuCnt = MAX_AU_CNT_PER_WL;
        #endif

        if ((gP2LCheck.b.count != gP2LCheck.totalCnt) && \
            ((gP2LCheck.b.p2lstatus == P2L_INFO_FAIL) || (gP2LCheck.b.p2lstatus == P2L_FAIL)))
        {
            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = gGcStateInfo.srcRu;
            traceLogInfo.dw[1] = gP2LCheck.b.p2lstatus;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcStopShutdownGcWhenP2lFail, &traceLogInfo, (sizeof(uint32_t) * 2));
            #endif

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|%4x P2l fail|%d stop shutdown gc\n", gGcStateInfo.srcRu, gP2LCheck.b.p2lstatus));
            p2lReadFail = TRUE;
        }

        if ((gGcShutInfo.shutdownGc.extraMoveAuCnt  < progAuCnt) || (p2lReadFail))
        {
            gGcShutInfo.shutdownGc.extraMoveAuCnt   = 0;
            gGcShutInfo.shutdownGc.procDone         = TRUE;
        }
        else
        {
            gGcShutInfo.shutdownGc.extraMoveAuCnt  -= progAuCnt;
        }
    }

    uint32_t bufIdx = pReq->sq.gcBufIdx;
    pReq->sq.acrIdx = gGcBufInfo[bufIdx].acrIdx;
    BuffMgr_FreeGcBuf(bufIdx);

    FIO_PushReq(FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD, pReq);
}

//-----------------------------------------------------------------------------
/**
    GC - Process gc read error from backend

    @param[in]  Pointer to fio job
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_ProcReadError(FioReq_t* pReq)
{
    AcrOldPba*      pOldPbaBuf  = NULL;
    PlacementMgr_t* plmtMgr;
    FtlFragPba4B_t  readPba;
    uint32_t        destPu, bufIdx = pReq->sq.gcBufIdx, ru = pReq->sRu, acrIdx, ofst, count = pReq->sq.paaCnt, plmtID;
    bool            flushReq = FALSE;

    readPba.all32 = pReq->sq.paaAddr;

    GC_DecReadCount(ru, count, GC_R_DEC_DATA_ERR);

    ofst    = pReq->reqHdr.sqId;
    acrIdx  = gGcBufInfo[bufIdx].acrIdx;
    destPu  = gGcBufInfo[bufIdx].progPu;


    gGcBufInfo[bufIdx].readDoneCnt += count;

    flushReq = (gGcBufInfo[bufIdx].readDoneCnt == gGcBufInfo[bufIdx].minWriteCnt)? TRUE : FALSE;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr = &PLMTMGR(plmtID);

    if ((plmtMgr->puIdx      == gGcBufInfo[bufIdx].progPu)  && \
        (plmtMgr->paaL.ru    == gGcBufInfo[bufIdx].destRu)  && \
        (plmtMgr->paaL.page  == (gGcBufInfo[bufIdx].progWl * gNfInfo.numProgUnit)))
    {
        ASSERT(plmtMgr->paaL.ofst != 0);
        pOldPbaBuf = &gFastOldAcrBuf;

        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = 1;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcReadErrorHitOpenBuffer, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[ACR ] Hit open buffer!\n"));
    }
    else
    {
        pOldPbaBuf = ACR_GET_OLD_PTR(acrIdx);
    }

    while (count--)
    {
        #if (GC_DEBUG_MSG == TRUE)
        Debug_Log(cLogGc, cLogInfo, ("[ACR ] ACR|%d Old PU|%3x  RU|0x%4x WL|%3x PT|%d PL|%d CLST|%d NS|%2d LAA|%x need to insert unc\n",
                        acrIdx,
                        pReq->reqHdr.die,
                        pOldPbaBuf->oldPba[ofst].b.block,
                        pOldPbaBuf->oldPba[ofst].b.wl,
                        pOldPbaBuf->oldPba[ofst].b.pageType,
                        pOldPbaBuf->oldPba[ofst].b.plane,
                        pOldPbaBuf->oldPba[ofst].b.clst,
                        pOldPbaBuf->nsId[ofst],
                        pOldPbaBuf->laa[ofst]));
        #else

        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = pOldPbaBuf->nsId[ofst];
        traceLogInfo.dw[1] = pOldPbaBuf->laa[ofst];

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcReadErrorNsIdAndLaa, &traceLogInfo, (sizeof(uint32_t) * 2));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[ACR ] Idx|%3d NS|%2d LAA|%x ofst|%2d unc\n", acrIdx, traceLogInfo.dw[0], traceLogInfo.dw[1], ofst));
        #endif

        #if (GC_SET_UNC)
        uint32_t uncGroup = ofst / ACR_MAX_TAA_OPERATE_CNT, index = ofst % ACR_MAX_TAA_OPERATE_CNT;

        pOldPbaBuf->uncBmp[uncGroup] |= BIT(index);
        #endif

        
        #if (UNC_TABLE_ENABLE)
        if(UNCT_CHECK_DO_INSERT(0,
                                pOldPbaBuf->laa[ofst],
                                1,
                                0,
                                pOldPbaBuf->nsId[ofst],
                                cDeviceDataFormatHost4K,
                                UNCT_NDTP_GC
                                ) == UNCT_NO_ERROR);
        else
        {
            //TODO Error handle for Resitering UNC Table
        }
        #endif
        ofst++;
    }

    if (flushReq)
    {
        GC_ProcWriteReq(pReq);
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Process gc write error from backend

    @param[in]  Pointer to fio job
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_ProcWriteError(FioReq_t* pReq)
{
    PlacementMgr_t* plmtMgr;
    uint32_t        plmtID;
    uint16_t        ru, pu, bufIdx, acrIdx = WORD_MASK;
    bool            destRuMatch = TRUE;

    gGcStatistic.programFailAduCnt += (FTL_PLANE_NUM * FTL_FRAG_NUM * FTL_PAGE_TYPE_NUM);
    pu  = SRU_PU_ID;
    ru  = pReq->sq.paaL.ru;

    //Tracelog
    TraceLogGcCommonInfo_t traceLogInfo = {0};

    traceLogInfo.dw[0] = ru;
    traceLogInfo.dw[1] = pReq->reqHdr.die;
    traceLogInfo.dw[2] = pReq->sq.paaL.ru;
    traceLogInfo.dw[3] = pReq->sq.paaL.page;

    #if (BUF_TRACELOG_ENABLE)
    TRACELOG_RECORD_ERROR(cTrGcOpebBlockPF, &traceLogInfo, (sizeof(uint32_t) * 4));
    #endif

    Debug_Log(cLogMediaFtlLut, cLogError, ("[GC  ] SRU|0x%4X DIE|%3x RU|0x%4x page|%3x write error\n",
        traceLogInfo.dw[0],
        traceLogInfo.dw[1],
        traceLogInfo.dw[2],
        traceLogInfo.dw[3]));

    PU_RU_NODE_BAD(pReq->reqHdr.die,pReq->sq.paaL.ru) = TRUE;
    SRU_NODE_ERR_ST(ru) = GC_ERROR_H;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
    plmtMgr = &PLMTMGR(plmtID);

    if ((ru != plmtMgr->paaL.ru) || (gGcStateInfo.forceStopGc == TRUE))
    {
        uint16_t pool = SRU_NODE_ST(ru);

        // Push this ru to error pool directly
        if ( (pool != RU_STATE_ERROR_HIGH) && (pool != RU_STATE_GC) )
        {
            PlmtCtrl_PushRu(ru, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
            PlmtCtrl_CheckGcTrigger();

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = ru;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcPFPushToErrorPool, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x gc prog error push to error pool\n", ru));
        }

        destRuMatch = FALSE;
    }

    GC_ProcPuProgError(ru, acrIdx, destRuMatch);

    if (gGcStateInfo.shutdownGc)
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = 1;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcShutDownGcPauseWhenPF, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Shutdown gc pause\n"));
        gGcShutInfo.all32 = 0;
    }

    if (pReq->sq.css == BUFF2BE_GCWRITE)
    {
        GC_ProcWriteCmplt(pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Process write error

    @param[in]  Prog error Ru
    @param[in]  Acr index
    @param[in]  Dest Ru match
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_ProcPuProgError(const uint16_t progRu, const uint16_t acrIdx, const bool destRuMatch)
{
    AcrOldPba*      pOldPbaBuf  = NULL;
    FtlFragPba4B_t  oldPba = {0};
    uint32_t        destPu, chkPuCnt, chkCnt = 0, pool, chkPu = 0, lastPu = WORD_MASK, lastRu = WORD_MASK;
    uint32_t        fsm;
    bool            waitParity, pending = FALSE;

    chkPuCnt    = 1;
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    waitParity  = TRUE;
    #else
    waitParity  = FALSE;
    #endif

    // push to write fail pool
    pool = SRU_NODE_ST(progRu);

    if ( (pool != RU_STATE_ERROR_HIGH) && (pool != RU_STATE_GC) )
    {
        PlmtCtrl_PushRu(progRu, RU_STATE_WFAIL, RU_SORT_TAIL);

        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = progRu;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcPFPushToWriteFailPool, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4x gc prog error push to wfail pool\n", progRu));
    }

    while (chkCnt < chkPuCnt) //Check all src pu state
    {
        if (destRuMatch)
        {
            fsm     = gGcStateInfo.fsm;

            //Tracelog
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = fsm;

            #if (BUF_TRACELOG_ENABLE)
            TRACELOG_RECORD_ERROR(cTrGcPFCheckFsm, &traceLogInfo, sizeof(uint32_t));
            #endif

            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Curr fsm|%2d\n", fsm));

            if ((fsm != GC_ST_REL_BLK) && \
                ((fsm != GC_ST_FORCE_CLOSE_DEST_RU) || \
                ((fsm == GC_ST_FORCE_CLOSE_DEST_RU) && (gGcStateInfo.weight.forceCloseDest))))
            {
                bool forceClose = gGcStateInfo.weight.forceCloseDest;

                gGcStateInfo.progError               = TRUE;
                gGcErrorInfo.progFailDestRu          = progRu;
                gGcErrorInfo.waitParityFlush         = waitParity;
                gGcErrorInfo.progChkDone             = FALSE;
                gGcStateInfo.weight.forceCloseDest   = FALSE;
                gP2LCheck.b.check                    = FALSE;    //Disable p2l operate

                gGcStateInfo.fsm = GC_ST_FORCE_CLOSE_DEST_RU;

                //Tracelog
                traceLogInfo.dw[0] = fsm;
                traceLogInfo.dw[1] = gGcStateInfo.forceStopGc;
                traceLogInfo.dw[2] = forceClose;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrGcPFCheckStatus, &traceLogInfo, (sizeof(uint32_t) * 3));
                #endif

                Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] Curr fsm|%2d FS|%d FC|%d@\n",
                    traceLogInfo.dw[0],
                    traceLogInfo.dw[1],
                    traceLogInfo.dw[2]));
            }

            if (GC_CHK_ACT() == FALSE)
            {
                PlmtCtrl_CheckGcTrigger();
            }
        }

        chkCnt++;
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Send update l2p request to LUT
**/
//-----------------------------------------------------------------------------
void GC_ProcL2pUpdIssue(void)
{
    uint32_t updReqCnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD], updCnt = 0;

    while (updReqCnt && GC_L2P_MSG_FAST_PEEK())   //Update L2p
    // if (updReqCnt && GC_L2P_MSG_FAST_PEEK())   //Update L2p
    {
        GcIpccMsg_t*    pEntry      = NULL;
        GcIpccMsg_t     ipcMsg      = {0};
        BuffEntry_t     entry;
        uint32_t        vpCnt, progUnit;

        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t))) != NULL)
        {
            FioReq_t* pReq = FIO_PopReqHead(FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD);

            #if (VPINFO_ENABLE == TRUE)
            vpCnt = pReq->sq.plCnt;
            #else
            vpCnt = gNfInfo.numPlane;
            #endif

            progUnit                 = gNfInfo.numProgUnit;
            ipcMsg.op                = GC_IPCC_UPD_L2P;
            ipcMsg.upd.updPu         = pReq->reqHdr.die;
            ipcMsg.upd.destRu        = pReq->sq.paaL.ru;
            ipcMsg.upd.updWl         = pReq->sq.paaL.page / progUnit;
            #if (VPINFO_ENABLE == TRUE)
            ipcMsg.upd.newVpInfo.all8= pReq->sq.plInfo;
            #endif
            ipcMsg.upd.acrIdx        = pReq->sq.acrIdx;
            ipcMsg.upd.updCnt        = vpCnt * gNfInfo.numFrag * progUnit;
            ipcMsg.upd.srcRu         = pReq->sRu;

            *pEntry = ipcMsg;
            // HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t));
            FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
            updReqCnt--;

            if (++updCnt >= GC_MAX_ISSUE_CNT) break;
        }
        else break;
    }

    if (updCnt)
    {
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], (sizeof(GcIpccMsg_t) * updCnt));
        gGcActInfo.acrUpdCnt += updCnt;
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Fetch update l2p done ipcc msg from lut core
**/
//-----------------------------------------------------------------------------
void GC_ProcL2pUpdDone(void)
{
    if (gGcActInfo.acrUpdCnt == 0) return;

    HalFwAvailBufAddr_t ipcBufInfo = {0};
    uint32_t            ipcByteCnt, loopCount, buffCmdCnt, cnt = gGcActInfo.acrUpdCnt;
    uint32_t            acrIdx, updDoneCnt = 0;

    ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gBufferIpccCqMgr[cLutBuffer_CqGcReq], &ipcBufInfo, sizeof(uint32_t), sizeof(uint32_t) * cnt);

    if (ipcByteCnt)
    {
        uint32_t *pIpcEntry = (uint32_t *)ipcBufInfo.pBufAddr0;
        buffCmdCnt = loopCount = (ipcByteCnt / sizeof(uint32_t));

        while (loopCount--)
        {
            acrIdx  = *pIpcEntry;
            ACR_Release(acrIdx);
            HALLIPCC_NEXT_ENTRY(ipcBufInfo, uint32_t, pIpcEntry);
            updDoneCnt++;
        }

        gGcActInfo.acrUpdCnt -= updDoneCnt;

        HALIPCC_UPDT_CQ_RDPTR(gBufferIpccCqMgr[cLutBuffer_CqGcReq], sizeof(uint32_t) * buffCmdCnt);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Check specific pu wear leveling

    @param[out] trigger gc
**/
//-----------------------------------------------------------------------------
bool GC_CheckWearLeveling()
{
    uint64_t minEsn      = QWORD_MASK, currEsn, chkEsn;
    uint32_t chkRu, wlRu = WORD_MASK, streamRuCnt, chkRuCnt, sRuPuId = SRU_PU_ID;
    uint32_t stream, streamChkCnt;
    bool     triggerGc   = FALSE;

    // 1. Check close pool ru count
    streamChkCnt    = gGcNormalStreamCnt;

    for (stream = 0; stream < streamChkCnt; stream++)
    {
        streamRuCnt = PU_POOL_CNT(sRuPuId, (RU_STATE_CLOSE + stream));
        chkRuCnt    = MIN(streamRuCnt, GC_WL_CHK_RU_MIN_CNT);
        chkRu       = PU_POOL_HEAD(sRuPuId, (RU_STATE_CLOSE + stream));

        while (chkRuCnt--)
        {
            chkEsn      = SRU_NODE_ESN(chkRu);

            if (chkEsn < minEsn)
            {
                wlRu    = chkRu;
                minEsn  = chkEsn;
            }

            chkRu = SRU_NODE_NEXT(chkRu);
        }
    }

    if (wlRu == WORD_MASK)  // Check GC candidate pool
    {
        uint32_t gcCandPool = RU_STATE_GC_CANDIDATE_MID;

        minEsn = QWORD_MASK;

        for (uint32_t gcCnadPool = RU_STATE_GC_CANDIDATE_MID; gcCnadPool < RU_STATE_GC; gcCnadPool++)
        {
            streamRuCnt = PU_POOL_CNT(sRuPuId, gcCnadPool);

            if (streamRuCnt == 0) continue;

            chkRu       = PU_POOL_HEAD(sRuPuId, gcCnadPool);
            chkEsn      = SRU_NODE_ESN(chkRu);

            if (chkEsn < minEsn)
            {
                wlRu    = chkRu;
                minEsn  = chkEsn;
            }
        }
    }

    if (wlRu != WORD_MASK)
    {
        currEsn = smMaxEsn;

        // 2. Check esn
        if (((currEsn - minEsn) / gGcWlChkRuCnt) >= GC_WL_CHK_RU_CYCLE)
        {
            uint32_t freeRuEc, wlRuEc, currFreeRu = PU_POOL_HEAD(sRuPuId, RU_STATE_FREE);

            if (currFreeRu != WORD_MASK)
            {
                freeRuEc    = SRU_NODE_EC(currFreeRu);
                wlRuEc      = SRU_NODE_EC(wlRu);

                // 3. Check ec
                if ((freeRuEc > wlRuEc) && (GC_WL_CHK_EC(freeRuEc, wlRuEc)))
                {
                    PlmtCtrl_PushRu(wlRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
                    SRU_NODE_WEAR_LEVELING(wlRu) = TRUE;

                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = wlRu;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcWearLeveling, &traceLogInfo, sizeof(uint32_t));
                    #endif

                    Debug_Log(cLogFtl ,cLogInfo,("[GC  ] SRU|0x%4x wear leveling\n", wlRu));
                    triggerGc = TRUE;
                }
            }
        }
    }

    return triggerGc;
}

static void GC_WearLevelingCalc(uint32_t sRu)
{
    uint32_t currEcCnt = SRU_NODE_EC(sRu);

    // 1. Check min ec count
    if (gGcWllSmartInfo.minEcCnt == 0)
    {
        gGcWllSmartInfo.minEcCnt = currEcCnt;
    }
    else
    {
        if (gGcWllSmartInfo.minEcCnt > currEcCnt)
        {
            gGcWllSmartInfo.minEcCnt = currEcCnt;
        }
    }

    // 2. Check max ec count
    if (gGcWllSmartInfo.maxEcCnt == 0)
    {
        gGcWllSmartInfo.maxEcCnt = currEcCnt;
    }
    else
    {
        if (gGcWllSmartInfo.maxEcCnt < currEcCnt)
        {
            gGcWllSmartInfo.maxEcCnt = currEcCnt;
        }
    }

    // 3. Calc average ec count
    gGcWllSmartInfo.wllCnt++;
    gGcWllSmartInfo.totEcCnt += currEcCnt;
    gGcWllSmartInfo.avgEcCnt = gGcWllSmartInfo.totEcCnt / gGcWllSmartInfo.wllCnt;

    Debug_Log(cLogGc ,cLogDebug, ("[GC  ] SRU|0x%4x WLL CNT|%d EC CUR|%d TOT.MIN.MAX.AVG|%d.%d.%d.%d\n",
                                  sRu, gGcWllSmartInfo.wllCnt, currEcCnt,
                                  gGcWllSmartInfo.totEcCnt, gGcWllSmartInfo.minEcCnt, gGcWllSmartInfo.maxEcCnt, gGcWllSmartInfo.avgEcCnt));
}

//-----------------------------------------------------------------------------
/**
    GC - Src ru dest check stream
**/
//-----------------------------------------------------------------------------
void GC_SrcRuDestCheck(const uint8_t stream , const uint16_t srcRu)
{
    if (gGcStateInfo.weight.errorCase)
    {
        if (srcRu != GC_DEFAULT_RU && gGcStateInfo.stream != stream && gGcStateInfo.stream != GC_DEFAULT_STREAM)
        {
            gGcStateInfo.fsm                  = GC_ST_FORCE_CLOSE_DEST_RU;

            Debug_Log(cLogGc ,cLogInfo,("[GC  ] SRU|0x%4x S|%2d<->NewS|%2d force closed\n", gGcStateInfo.destRu, gGcStateInfo.stream, stream));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Process emergency, MSB ENABLE only!
**/
//-----------------------------------------------------------------------------
bool GC_ProcEmergency(void)
{
    uint32_t step = gGcEmergencyInfo.step;
    bool     finish = FALSE;

    switch (step)
    {
        case GC_EMERGENCY_WAIT_XFER:
        {
            if (gBufferXferCnt)
            {
                if (gGcEmergencyInfo.record == FALSE)
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = 1;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcEmergencyWaitXfer, &traceLogInfo, sizeof(uint32_t));
                    #endif

                    gGcEmergencyInfo.record = TRUE;

                    D_PRINTF("[BUFF] Wait xfer done \n");
                }
            }
            else
            {
                gGcEmergencyInfo.record     = FALSE;
                gGcEmergencyInfo.step   = GC_EMERGENCY_WAIT_IPCC;
            }

            break;
        }
        case GC_EMERGENCY_WAIT_IPCC:
        {
            if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE])
            {
                if (gGcEmergencyInfo.record == FALSE)
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = 1;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcEmergencyWaitL2pIssue, &traceLogInfo, sizeof(uint32_t));
                    #endif

                    gGcEmergencyInfo.record = TRUE;
                    D_PRINTF("[BUFF] Wait l2p issue done \n");
                }
            }
            else
            {
                gGcEmergencyInfo.sendIpcc[0] = gGcEmergencyInfo.sendIpcc[1] = gGcEmergencyInfo.sendIpcc[2] = TRUE;
                gGcEmergencyInfo.record     = FALSE;
                gGcEmergencyInfo.step   = GC_EMERGENCY_SNED_DATA_IPCC;
            }

            break;
        }
        case GC_EMERGENCY_SNED_DATA_IPCC:
        {
            //Send ipcc to data 0, data 1
            IpcUpdtL2P_t* pEntry;
            uint32_t      ipccPool;

            for (uint32_t idx = 0; idx < 2; idx++)
            {
                if (gGcEmergencyInfo.sendIpcc[idx])
                {
                    uint32_t qid;

                    if (idx == 0)
                    {
                        qid = cBufferData0_SqIoCmd;
                    }
                    else if (idx == 1)
                    {
                        qid = cBufferData1_SqIoCmd;
                    }

                    if ((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[qid], sizeof(IpcIOMsg_t))) != NULL)
                    {
                        pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpEmergency, 0, 1, 0, 0, 0, 0);

                        //Tracelog
                        TraceLogGcCommonInfo_t traceLogInfo = {0};

                        traceLogInfo.dw[0] = idx;

                        #if (BUF_TRACELOG_ENABLE)
                        TRACELOG_RECORD_ERROR(cTrGcEmergencySendIpccToData, &traceLogInfo, sizeof(uint32_t));
                        #endif

                        D_PRINTF("[BUFF] IPCC 2 DATA|%d\n", idx);

                        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[qid], sizeof(IpcUpdtL2P_t));

                        gGcEmergencyInfo.sendIpcc[idx] = FALSE;
                    }
                }
            }

            if (CountNumberOfOnesInArray(&gGcEmergencyInfo.sendIpcc[0], 2) == 0)
            {
                gGcEmergencyInfo.step = GC_EMERGENCY_SNED_LUT_IPCC;
            }

            break;
        }
        case GC_EMERGENCY_SNED_LUT_IPCC:
        {
            if (CountNumberOfOnesInArray(&smEmergencyChkDone[0], 2) == 2) //wait data 0/1 finish
            {
                D_PRINTF("[BUFF] all data check finish\n");

                //Send ipcc to lut
                IpcUpdtL2P_t* pEntry;
                uint32_t      ipccPool;

                if (gGcEmergencyInfo.sendIpcc[2])
                {
                    uint32_t qid = cBufferLut_SqIoCmd;

                    if ((pEntry = (IpcUpdtL2P_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[qid], sizeof(IpcIOMsg_t))) != NULL)
                    {
                        pEntry->dw[0] = BUFF2LUT_IPCC_DW0(cLutOpEmergency, 0, 1, 0, 0, 0, 0);

                        //Tracelog
                        TraceLogGcCommonInfo_t traceLogInfo = {0};

                        traceLogInfo.dw[0] = 1;

                        #if (BUF_TRACELOG_ENABLE)
                        TRACELOG_RECORD_ERROR(cTrGcEmergencySendIpccToLut, &traceLogInfo, sizeof(uint32_t));
                        #endif

                        D_PRINTF("[BUFF] IPCC 2 LUT\n");

                        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[qid], sizeof(IpcUpdtL2P_t));

                        gGcEmergencyInfo.sendIpcc[2] = FALSE;
                    }
                }

                if (CountNumberOfOnesInArray(&gGcEmergencyInfo.sendIpcc[2], 1) == 0)
                {
                    gGcEmergencyInfo.step = GC_EMERGENCY_WAIT_WRITE_STOP;
                }
            }

        }
        case GC_EMERGENCY_WAIT_WRITE_STOP:
        {
            if (CountNumberOfOnesInArray(&smEmergencyChkDone[0], 3) == 3) //Check 3 cpu, data0, data1, lut
            {
                smEmergencyChkDone[0] = smEmergencyChkDone[1] = smEmergencyChkDone[2] = 0;

                //Tracelog
                TraceLogGcCommonInfo_t traceLogInfo = {0};

                traceLogInfo.dw[0] = 1;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrGcEmergencyAllcpuCheckDone, &traceLogInfo, sizeof(uint32_t));
                #endif

                D_PRINTF("[BUFF] all cpu check finish\n");
                gGcEmergencyInfo.step = GC_EMERGENCY_START;
            }

            break;
        }
        case GC_EMERGENCY_START:
        {
            GcIpccMsg_t* pEntry = NULL;

            if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t))) != NULL)
            {
                pEntry->op = GC_IPCC_ENABLE_EMERGENCY;

                //Tracelog
                TraceLogGcCommonInfo_t traceLogInfo = {0};

                traceLogInfo.dw[0] = 1;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrGcEmergencySendToLut, &traceLogInfo, sizeof(uint32_t));
                #endif

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Send enable emergency to lut\n"));

                HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t));

                MEM_CLR(&gGcEmergencyInfo, sizeof(GcEmergency_t));
            }
            break;
        }
        case GC_EMERGENCY_WAIT_GC_FINISH:
        {
            PlacementMgr_t* plmtMgr;
            uint32_t        notReadyJobCnt = 0, plmtID;

            plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
            plmtMgr = &PLMTMGR(plmtID);

            if ((plmtMgr->paaL.ru != INVALID_RU) && (plmtMgr->paaL.ofst))
            {
                notReadyJobCnt = 1;
            }

            if ((gAcrFreeCnt + notReadyJobCnt) == ACR_MAX_UPD_JOB_CNT)
            {
                gGcEmergencyInfo.record     = FALSE;
                gGcEmergencyInfo.step   = GC_EMERGENCY_FINISH;
            }
            else
            {
                if (gGcEmergencyInfo.record == FALSE)
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = 1;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcEmergencyWaitAllL2pDone, &traceLogInfo, sizeof(uint32_t));
                    #endif
                    gGcEmergencyInfo.record = TRUE;

                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Wait all l2p job done\n"));
                }
            }
            break;
        }
        case GC_EMERGENCY_FINISH:
        {
            GcIpccMsg_t* pEntry = NULL;

            if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t))) != NULL)
            {
                pEntry->op = GC_IPCC_DISABLE_EMERGENCY;

                //Tracelog
                TraceLogGcCommonInfo_t traceLogInfo = {0};

                traceLogInfo.dw[0] = 1;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrGcEmergencyLutDisable, &traceLogInfo, sizeof(uint32_t));
                #endif

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Send disable emergency to lut\n"));

                HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqGcReq], sizeof(GcIpccMsg_t));

                MEM_CLR(&gGcEmergencyInfo, sizeof(GcEmergency_t));

                uint32_t depTime = (uint32_t)HalTimer_GetElapsedTimeMsec(gGcStatistic.depStartTime);
                gGcStatistic.depMaxTime = MAX(depTime, gGcStatistic.depMaxTime);

                //Tracelog
                traceLogInfo.dw[0] = depTime;

                #if (BUF_TRACELOG_ENABLE)
                TRACELOG_RECORD_ERROR(cTrGcStopEmergency, &traceLogInfo, sizeof(uint32_t));
                #endif

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] \033[7;Emergency gc end   -> Time|%d (ms)\033[m\n", depTime));

                gGcStateInfo.weight.critical    = FALSE;
            }
            break;
        }
        default:
        {
            ASSERT(0);
        }
    }

    return finish;
}

//-----------------------------------------------------------------------------
/**
    GC - Process 1. host shutdown
                 2. gc prog error

    @param[in]  Is shotdown command or not
    @param[out] True/false (complete all step or not)
**/
//-----------------------------------------------------------------------------
bool GC_ProcShutDownOrProgError(const bool isShutDown, const bool type)
{
    PlacementMgr_t  *plmtMgr;
    uint32_t         plmtID;
    uint16_t         currWl, endCnt , destPool, extraWlCnt = 0, avaPuCnt;
    uint8_t          stream;
    bool             complt = FALSE, cmdPass = FALSE, dumpLop = gShutDownDump;

    stream  = GC_STREAM_ID;
    plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr = &PLMTMGR(plmtID);

    if ((isShutDown == TRUE) && (gGcStateInfo.progError == TRUE))
    {
        //Tracelog
        TraceLogGcCommonInfo_t traceLogInfo = {0};

        traceLogInfo.dw[0] = gGcShutInfo.step;

        #if (BUF_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrGcShutdownPostPone, &traceLogInfo, sizeof(uint32_t));
        #endif

        Debug_Log(cLogGc, cLogInfo, ("[GC  ] shutdown postpone step|%d\n", gGcShutInfo.step));
        return complt;
    }

    #if (GC_LIMIT_SHUTDOWN_GC_TIME == TRUE)
    if ((isShutDown == TRUE) && (gGcShutInfo.step ==  GC_SHUTDOWN_MOVE_EXTRA_DATA) && (HalTimer_GetElapsedTimeMsec(gLastTickBuf) >= GC_SHUTDOWN_MAX_TIME) && (gGcShutdownHandlePause == FALSE))
    {
        gGcShutdownHandlePause = TRUE;
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] over 500 ms stop shutdown gc\n"));
    }
    #endif

    switch (gGcShutInfo.step)
    {
        case GC_SHUTDOWN_MOVE_EXTRA_DATA:
        {
            if ((isShutDown) && (type) && (GC_CHK_ACT()) && (gGcShutdownHandlePause == FALSE) && \
                (gShutDownSkip == FALSE))
            {
                if (gGcShutInfo.shutdownGc.procDone == FALSE)
                {
                    if (gGcShutInfo.shutdownGc.calMoveAu == FALSE)
                    {
                        PlacementMgr_t *chkPlmtMgr;
                        uint32_t        chkPlmtID;
                        uint16_t        sRu, extraCnt, openPu, openRu, checkDie, endDie, currWl, goalWl;
                        uint8_t         openStream, vpCnt, ofst;

                        if (dumpLop)
                        {
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                        }

                        for (openStream = 0; openStream < (gGcNormalStreamCnt + 1); openStream++)
                        {
                            chkPlmtID       = PLMTID(CURR_PLMT_PU_ID, openStream);
                            chkPlmtMgr      = &PLMTMGR(chkPlmtID);

                            if (IS_CUR_PLMT_NEW(chkPlmtID) == FALSE)
                            {
                                sRu         = chkPlmtMgr->paaL.ru;
                                checkDie    = chkPlmtMgr->puIdx;
                                endDie      = MAX_DIE_NUM;
                                ofst        = chkPlmtMgr->paaL.ofst;
                                currWl      = (chkPlmtMgr->paaL.page / gNfInfo.numProgUnit);
                                goalWl      = MIN((currWl + (NUM_FLUSH_EXTRA_WL - 1)), NAND_LAST_WL);

                                if (dumpLop)
                                {
                                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Stream|%2d currWl|%3x goalWl|%3x checkDie|%3x endDie|%3x\n", openStream, currWl, goalWl, checkDie, endDie));
                                }

                                do
                                {
                                    while (checkDie != endDie)
                                    {
                                        openRu = sRu;

                                        if ((openRu != WORD_MASK) && (PU_RU_NODE_ST(checkDie,openRu) != RU_STATE_DEFECT))
                                        {
                                            vpCnt = PU_RU_NODE_V_PLCNT(checkDie, openRu);
                                        }
                                        else
                                        {
                                            vpCnt = 0;
                                        }

                                        gGcShutInfo.shutdownGc.extraMoveAuCnt     += (vpCnt * gNfInfo.numProgUnit * gNfInfo.numFrag);

                                        if (ofst != 0)
                                        {
                                            gGcShutInfo.shutdownGc.extraMoveAuCnt -= ofst;
                                            ofst = 0;
                                        }

                                        checkDie++;
                                    }

                                    checkDie    = 0;
                                    endDie      = MAX_DIE_NUM;

                                } while(++currWl <= goalWl);
                            }
                        }

                        if (dumpLop)
                        {
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] ExtraCnt|%x\n", gGcShutInfo.shutdownGc.extraMoveAuCnt));
                        }

                        if ( (gGcShutInfo.shutdownGc.extraMoveAuCnt == 0) || \
                             ((gP2LCheck.b.p2lstatus == P2L_INFO_FAIL) || (gP2LCheck.b.p2lstatus == P2L_FAIL)) )
                        {
                            if (((gP2LCheck.b.p2lstatus == P2L_INFO_FAIL) || (gP2LCheck.b.p2lstatus == P2L_FAIL)) && (gGcShutInfo.shutdownGc.extraMoveAuCnt))
                            {
                                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x stop shutdown gc immediate\n", plmtMgr->paaL.ru));
                            }

                            gGcStateInfo.shutdownGc             = FALSE;
                            gGcShutInfo.shutdownGc.procDone     = TRUE;
                        }
                        else
                        {
                            if (dumpLop)
                            {
                                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x WL|%3x Start\n", plmtMgr->paaL.ru, (plmtMgr->paaL.page / gNfInfo.numProgUnit)));
                            }

                            gGcStateInfo.shutdownGc             = TRUE;
                            gGcStateInfo.weight.gcByPass        = TRUE;
                            gGcShutInfo.shutdownGc.calMoveAu    = TRUE;
                            gGcShutInfo.shutdownGc.procDone     = FALSE;
                        }
                    }

                    break;
                }
            }

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x WL|%3x Finish\n", plmtMgr->paaL.ru, (plmtMgr->paaL.page / gNfInfo.numProgUnit)));
                }

                //gGcStateInfo.weight.gcByPass = FALSE;
                gShutdownInfo.status        = SHUTDOWN_GC;
                gGcStateInfo.forceStopGc    = TRUE;
            }

            gGcStateInfo.shutdownGc         = FALSE;
            gGcShutInfo.all32               = 0;
            gGcShutInfo.step                = GC_SHUTDOWN_FORCE_FLUSH;
            break;
        }
        case GC_SHUTDOWN_FORCE_FLUSH:
        {
            gGcShutInfo.padding.status = SHUTDOWN_GC;

            if ((gGcStateInfo.fsm != GC_ST_IDLE) && (isShutDown == TRUE)) break;
            else if ((gGcStateInfo.destRu == GC_DEFAULT_RU) || \
                     ((IS_CUR_PLMT_NEW(plmtID) == FALSE) && (plmtMgr->paaL.page == 0) && (plmtMgr->paaL.ofst == 0) && (plmtMgr->puIdx == gBadDieInfo[GC_STREAM_ID].firstDataDie)))
            {
                if (isShutDown == FALSE)
                {
                    ASSERT(0);
                }
                else
                {
                    gGcShutInfo.step = GC_SHUTDOWN_WAIT_INF;
                    break;
                }
            }
            else if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < FIO_INTER_RSVD_CNT) break;

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                }
            }

            if (IS_CUR_PLMT_NEW(plmtID) == FALSE)
            {
                if ((dumpLop) || (isShutDown == FALSE))
                {
                    Debug_Log(cLogGc, cLogInfo, ("[PLMT] DIE|%3x  RU|0x%4x PAGE|%3x OFST|%d @\n", plmtMgr->puIdx, plmtMgr->paaL.ru, plmtMgr->paaL.page, plmtMgr->paaL.ofst));
                }

                if (isShutDown)
                {
                    gGcStateInfo.destRu = plmtMgr->paaL.ru;
                    GC_DivideSruInfo(&gGcStateInfo, TRUE, SRU_NODE_STRM(plmtMgr->paaL.ru));
                }

                if (PlmtCtrl_CheckGcForceFlush() == FALSE)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] pending.. P2l|%d ACR|%d Raid|%d Fio|%d B|%d FBBMP|%x\n", gP2LFlushJobCnt, ACR_FAST_PEEK_FREE_CNT(), gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE], gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE],
                        GC_BUF_CNT_QUICK_CHECK, gFastWriteBufBmp));
                    break;
                }

                if ((dumpLop) || (isShutDown == FALSE))
                {
                    Debug_Log(cLogGc, cLogInfo, ("[PLMT] DIE|%3x  RU|0x%4x PAGE|%3x OFST|%d #\n", plmtMgr->puIdx, plmtMgr->paaL.ru, plmtMgr->paaL.page, plmtMgr->paaL.ofst));
                }
            }

            gGcShutInfo.step = GC_SHUTDOWN_RU_HANDLE;

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                }
            }

            break;
        }
        case GC_SHUTDOWN_RU_HANDLE:
        {
            //Check all buffer complete
            uint32_t fastWriteBufCnt = CountNumberOfOnes(gFastWriteBufBmp);

            if (GC_BUF_CNT_QUICK_CHECK != GC_BUF_MAX_IDX)   break;
            if ((fastWriteBufCnt != W_FAST_BUF_CNT) && (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)) break;

            if (gGcStateInfo.srcRu != GC_DEFAULT_RU)
            {
                if (isShutDown == TRUE)
                {
                    uint16_t pool = SRU_NODE_ST(gGcStateInfo.srcRu);

                    gP2LCheck.b.check = FALSE;

                    if (pool == RU_STATE_GC)
                    {
                        ASSERT(gGcStateInfo.stream != GC_DEFAULT_STREAM);

                        if (gGcStateInfo.weight.errorCase)
                        {
                            destPool = RU_STATE_ERROR_HIGH + gGcStateInfo.weight.errorCase - 1;
                        }
                        else
                        {
                            destPool  = ((GC_CHK_SRU_AXI_VAC(gGcStateInfo.srcRu) <= GC_THRESHOLD_LOW())? RU_STATE_GC_CANDIDATE_LOW : RU_STATE_GC_CANDIDATE_MID);
                            destPool += SRU_NODE_STRM(gGcStateInfo.srcRu);
                        }

                        PlmtCtrl_PushRu(gGcStateInfo.srcRu, destPool, RU_SORT_TAIL);

                        if (dumpLop)
                        {
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x S|%2d shutdown push 2 Pool|%3d\n", gGcStateInfo.srcRu, gGcStateInfo.stream, destPool));
                        }
                    }

                    if ((pool == RU_STATE_GC) || (pool == RU_STATE_WFR))
                    {
                        GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(gGcStateInfo.srcRu);
                        bool         check;

                        check = (pInfBuf != NULL)? TRUE : FALSE;

                        //Tracelog
                        TraceLogGcCommonInfo_t traceLogInfo = {0};

                        if (check == TRUE)
                        {
                            pInfBuf->srcDone = TRUE;
                        }
                        else
                        {
                            traceLogInfo.dw[0] = gGcStateInfo.srcRu;
                            traceLogInfo.dw[1] = gGcStateInfo.stream;
                            traceLogInfo.dw[2] = destPool;

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_INFO(cTrGcShutdownPushToPool, &traceLogInfo, (sizeof(uint32_t) * 3));
                            #endif

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x S|%2d shutdown push 2 Pool|%3d\n",
                                gGcStateInfo.srcRu,
                                gGcStateInfo.stream,
                                destPool));
                        }

                        if ((dumpLop) || (pool == RU_STATE_WFR))
                        {
                            traceLogInfo.dw[0] = gGcStateInfo.srcRu;
                            traceLogInfo.dw[1] = gGcStateInfo.stream;

                            #if (BUF_TRACELOG_ENABLE)
                            TRACELOG_RECORD_INFO(cTrGcShutdownWFR, &traceLogInfo, (sizeof(uint32_t) * 2));
                            #endif

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x S|%2d shutdown WFR\n",
                                gGcStateInfo.srcRu,
                                gGcStateInfo.stream));
                        }
                    }
                }

                if (GC_INF_BUF_FAST_PEEK() != GC_MAX_INF_RU_CNT)
                {
                    GcInfInfo_t* pInfBuf = NULL;
                    uint8_t      idx;

                    for (idx = 0; idx < GC_MAX_INF_RU_CNT; idx++)
                    {
                        pInfBuf = GC_GET_INF_PTR_FROM_IDX(idx);
                        if (pInfBuf->srcRu != WORD_MASK) GC_ChkReadCount(pInfBuf->srcRu);
                    }
                }
            }

            if ( (plmtMgr->puIdx == 0) && (plmtMgr->paaL.page == 0) && (plmtMgr->paaL.ofst == 0) )
            {
                gGcShutInfo.step = GC_SHUTDOWN_WAIT_FIO;
            }
            else
            {
                gGcShutInfo.step = GC_SHUTDOWN_DECIDE_WL;
            }

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                }
            }
            break;
        }
        case GC_SHUTDOWN_DECIDE_WL:
        {
            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                }
            }

            if (IS_CUR_PLMT_NEW(plmtID))
            {
                gGcShutInfo.step = GC_SHUTDOWN_WAIT_FIO;
            }
            else
            {
                uint8_t wlDummy = (type == 1)? NUM_FLUSH_EXTRA_WL : 2;

                if (isShutDown == FALSE)
                {
                    uint16_t checkPu;
                    bool     noRu = FALSE;

                    avaPuCnt = gNfInfo.numDie - plmtMgr->puIdx;

                    for (checkPu = plmtMgr->puIdx; checkPu < gNfInfo.numDie; checkPu++)
                    {
                        if (CHK_PU_VALID(checkPu, GC_STREAM_ID) == FALSE)
                        {
                            avaPuCnt--;
                        }
                    }

                    if (gBadDieInfo[GC_STREAM_ID].raidDie    >= plmtMgr->puIdx)
                    {
                        if (avaPuCnt) avaPuCnt--;
                    }

                    if (avaPuCnt < NM_P2L_SHUTDOWN_MAX_PU_CNT) extraWlCnt = 1;
                }

                currWl = (plmtMgr->paaL.page / gNfInfo.numProgUnit) + \
                            ((isShutDown)? (wlDummy - 1) : (DEST_ERRFLUSH_EXTRA_WL - 1 + extraWlCnt));

                gGcShutInfo.padding.goalWl = MIN(currWl, NAND_LAST_WL);

                if (gGcShutInfo.padding.goalWl == NAND_LAST_WL)
                {
                    gGcShutInfo.padding.status             = SHUTDOWN_GC_CLOSE;
                    gGcShutInfo.padding.p2lWl              = NAND_LAST_WL;
                    gGcShutInfo.padding.goalWl = 0;

                }
                else
                {
                    gGcShutInfo.padding.status = SHUTDOWN_GC_HALF;
                    gGcShutInfo.padding.p2lWl  = gGcShutInfo.padding.goalWl;
                    gGcShutInfo.padding.goalWl++;
                }
                gGcShutInfo.step = GC_SHUTDOWN_CLOSE_WL;
            }

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] goalWl|%d status|%d p2lWl|%d\n",
                        gGcShutInfo.padding.goalWl, gGcShutInfo.padding.status, gGcShutInfo.padding.p2lWl));
                }
            }
            break;
        }
        case GC_SHUTDOWN_CLOSE_WL:
        {
            cmdPass = PlmtCtrl_CloseGcDestWl(isShutDown);

            if (cmdPass == TRUE)
            {
                if ((dumpLop) || (isShutDown == FALSE))
                {
                    Debug_Log(cLogGc, cLogInfo, ("[PLMT] DIE|%3x  RU|0x%4x PAGE|%3x OFST|%d !\n", plmtMgr->puIdx, plmtMgr->paaL.ru, plmtMgr->paaL.page, plmtMgr->paaL.ofst));
                }
                gGcShutInfo.step = GC_SHUTDOWN_WAIT_FIO;
            }
            break;
        }
        case GC_SHUTDOWN_WAIT_FIO:
        {
            //Check all buffer complt
            uint32_t fastWriteBufCnt = CountNumberOfOnes(gFastWriteBufBmp);

            if (GC_BUF_CNT_QUICK_CHECK != GC_BUF_MAX_IDX)   break;
            if ((fastWriteBufCnt != W_FAST_BUF_CNT) && (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)) break;

            if ((isShutDown) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM))
            {
                break;
            }

            if ((isShutDown) && (type))
            {
                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d\n", gGcShutInfo.step));
                }
            }
            gGcShutInfo.step = GC_SHUTDOWN_WAIT_INF;
            break;
        }
        case GC_SHUTDOWN_WAIT_INF:
        {
            // NM wait parity flush done
            if (isShutDown == FALSE)
            {
                RaidReq_t* pRaidReq     = gRaidReqInfo->head[GC_STREAM_ID];
                bool       waitParity   = FALSE;

                while (pRaidReq != NULL)
                {
                    if (pRaidReq->sRuIdx == gGcErrorInfo.progFailDestRu)
                    {
                        waitParity  = TRUE;
                        break;
                    }

                    pRaidReq = pRaidReq->next;
                }

                gGcErrorInfo.waitParityFlush = waitParity;

                if (gGcErrorInfo.waitParityFlush == TRUE)
                {
                    if (dumpLop)
                    {
                        Debug_Log(cLogFtl, cLogInfo, ("[GC  ] SRU|0x%4X Wait PARITY FLUSH DONE\n", gGcStateInfo.destRu));
                    }
                    break;
                }
            }

            gGcShutInfo.step = GC_SHUTDOWN_WAIT_ACR;
            break;
        }
        case GC_SHUTDOWN_WAIT_ACR:
        {
            if (gAcrFreeCnt == ACR_MAX_UPD_JOB_CNT)
            {
                gGcShutInfo.step = GC_SHUTDOWN_UPD_SYS;
            }
            else if (dumpLop)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Wait acr update done\n"));
            }
            break;
        }
        case GC_SHUTDOWN_UPD_SYS:
        {
            if (isShutDown == TRUE)
            {
                PlacementMgr_t* plmtMgr;
                uint32_t        plmtID, updCnt, thresHoldCnt, dummyVac;
                uint16_t        orderOfst, updatePu, wlCnt = 0, currWl, chkRu, raidDieCnt = 0, maxDieCnt;

                // reset parameter if sd encounter wfail
                plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
                plmtMgr = &PLMTMGR(plmtID);
                chkRu   = plmtMgr->paaL.ru;

                if ((chkRu != INVALID_RU) && (SRU_NODE_PROG_ERROR(chkRu)))
                {
                    //Tracelog
                    TraceLogGcCommonInfo_t traceLogInfo = {0};

                    traceLogInfo.dw[0] = plmtMgr->paaL.ru;
                    traceLogInfo.dw[1] = plmtMgr->paaL.page / gNfInfo.numProgUnit;

                    #if (BUF_TRACELOG_ENABLE)
                    TRACELOG_RECORD_ERROR(cTrGcShutdownPFHandle, &traceLogInfo, (sizeof(uint32_t) * 2));
                    #endif

                    Debug_Log(cLogCommon, cLogInfo, ("[GC  ] SRU|0x%4x WL|%4d BAD RESET\n",
                        traceLogInfo.dw[0],
                        traceLogInfo.dw[1]));

                    if (SRU_NODE_ST(chkRu) != RU_STATE_ERROR_HIGH)
                    {
                        traceLogInfo.dw[0] = chkRu;
                        traceLogInfo.dw[1] = SRU_NODE_ST(chkRu);

                        #if (BUF_TRACELOG_ENABLE)
                        TRACELOG_RECORD_ERROR(cTrGcShutdownSRUNotType1, &traceLogInfo, (sizeof(uint32_t) * 2));
                        #endif

                        Debug_Log(cLogCommon, cLogInfo, ("[GC  ] SRU|0x%4x POOL|%d @@\n",
                            traceLogInfo.dw[0],
                            traceLogInfo.dw[1]));

                        PlmtCtrl_PushRu(chkRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
                    }

                    updatePu        = SRU_PU_ID;
                    thresHoldCnt    = (BIT(16) - 1);
                    currWl          = (plmtMgr->paaL.page / gNfInfo.numProgUnit);

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    raidDieCnt  = 1;
                    #endif

                    maxDieCnt   = gBadDieInfo[GC_STREAM_ID].maxDieCnt;

                    ASSERT(maxDieCnt == gSruValidPuCnt[chkRu]);

                    #if (VPINFO_ENABLE == TRUE)
                    uint32_t p3Cnt, fullPlaneCnt = gSRUFullPlaneCnt[chkRu];

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    fullPlaneCnt -= 1;
                    #endif

                    p3Cnt = maxDieCnt - fullPlaneCnt;

                    dummyVac    = ((gNfInfo.numWl - currWl) * ((fullPlaneCnt * MAX_AU_CNT_PER_WL) + (p3Cnt * (gNfInfo.numPlane - 1) * gNfInfo.numFrag * gNfInfo.numProgUnit)));
                    #else
                    dummyVac    = ((gNfInfo.numWl - currWl) * MAX_AU_CNT_PER_WL * maxDieCnt);
                    #endif

                    Debug_Log(cLogCommon, cLogInfo, ("[GC  ] SRU|0x%4x WL|%4d DUMMY VAC|%d\n", plmtMgr->paaL.ru, plmtMgr->paaL.page / gNfInfo.numProgUnit, dummyVac));

                    while (dummyVac)
                    {
                        if (dummyVac >= thresHoldCnt)
                        {
                            updCnt      = thresHoldCnt;
                            dummyVac   -= updCnt;

                            PlmtCtrl_UpdateVac(chkRu, wlCnt, updCnt);
                        }
                        else
                        {
                            updCnt = dummyVac;

                            PlmtCtrl_UpdateVac(chkRu, wlCnt, updCnt);
                            dummyVac = 0;
                        }
                    }

                    gP2LTlcInfo[(chkRu * MAX_P2L_TABLE_ALL_NUM)].pba.all32 = DWORD_MASK;    // reset p2l table
                    gUpdateIdx[GC_STREAM_ID]    = 0;
                    gP2LFlushCnt[GC_STREAM_ID]  = 0;

                    // reset order flush
                    for (uint16_t progPu = 0 ; progPu < MAX_DIE_NUM; progPu++)
                    {
                        #if (GC_DEBUG_MSG == TRUE)
                        Debug_Log(cLogGc, cLogInfo, ("[PLMT] PU|%3x reset order\n", progPu));
                        #endif
                        orderOfst = (progPu + stream * gNfInfo.numDie);
                        gFlushOrder[orderOfst] = 0;
                    }

                    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                    RaidReq_t* pHeadReq = gRaidReqInfo->head[GC_STREAM_ID];
                    uint16_t   destPage, waitPool, ru, raidDie;

                    if (pHeadReq != NULL)
                    {
                        Raid_PopReqHead(GC_STREAM_ID);
                        Raid_PushReq(RAID_REQ_POOL_FREE, pHeadReq);

                        ASSERT(gRaidReqInfo->reqCnt[GC_STREAM_ID] == 0);
                    }
                    else
                    {
                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] No raid\n"));
                    }
                    #endif

                    // reset plmtMgr
                    plmtMgr->paaL.ru    = INVALID_RU;
                    plmtMgr->paaL.page  = plmtMgr->paaL.ofst = 0;
                }

                if (gGcShutInfo.padding.status != SHUTDOWN_GC)
                {
                    if (dumpLop)
                    {
                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutdownStatus|%2d\n", gGcShutInfo.padding.status));
                    }
                }

                gGcActInfo.sdDoneCnt++;

                if (gP2LResetAddr[GC_STREAM_ID] != DWORD_MASK)
                {
                    Debug_Log(cLogGc, cLogInfo, ("Clear Reset Addr|0x.%x\n", gP2LResetAddr[GC_STREAM_ID]));
                    gP2LResetAddr[GC_STREAM_ID] = DWORD_MASK;
                }

                if (dumpLop)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ShutDown Step|%d sdDoneCnt|%d\n", gGcShutInfo.step, gGcActInfo.sdDoneCnt));
                }
            }

            gGcShutInfo.step = GC_SHUTDOWN_COMPLETE;
            break;
        }
        case GC_SHUTDOWN_COMPLETE:
        {
            break;
        }
        default :
        {
            ASSERT(0);
        }
    }

    endCnt = (1);

    if (!isShutDown)
    {
        if (gGcShutInfo.step == GC_SHUTDOWN_COMPLETE)
        {
            complt = TRUE;
        }
    }
    else if (gGcActInfo.sdDoneCnt == endCnt)
    {
        gGcShutInfo.all32 = 0;
        gGcShutdownHandlePause  = FALSE;
        gForceStopGc            = TRUE;
        complt                  = TRUE;
        ASSERT(gGcStateInfo.forceStopGc == TRUE);
    }

    return complt;
}

#if (PLP_SERVICE_TEST)
//-----------------------------------------------------------------------------
/**
    GC - Check pu fsm
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_PlpCheckWFailPool(void)
{
    uint16_t pu = SRU_PU_ID, currRu;

    while(PU_POOL_CNT(pu, RU_STATE_WFAIL))
    {
        currRu = PU_POOL_HEAD(pu, RU_STATE_WFAIL);
        PlmtCtrl_PushRu(currRu, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
        Debug_Log(cLogSpor, cLogInfo, ("[GC  ] Detect WFail SRU|0x%4x\n", currRu));
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Force Fill GC info after PLP to prevent P2L data info missing
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_PlpFillInfo(void)
{
    PlacementMgr_t *plmtMgr;
    uint32_t plmtID;
    uint16_t pu = SRU_PU_ID;

    plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);

    if(!IS_CUR_PLMT_NEW(plmtID))
    {
        plmtMgr = &PLMTMGR(plmtID);
        gGcStateInfo.destRu = plmtMgr->paaL.ru;

        GC_DivideSruInfo(&gGcStateInfo, TRUE, SRU_NODE_STRM(plmtMgr->paaL.ru));

        Debug_Log(cLogSpor, cLogInfo, ("[GC  ] Fill dest SRU|0x%4x\n", plmtMgr->paaL.ru));
    }
}
//-----------------------------------------------------------------------------
/**
    GC - Check pu fsm
**/
//-----------------------------------------------------------------------------
IDS_CODE bool GC_PlpCheckFsm(void)
{
    if (gGcStateInfo.fsm != GC_ST_IDLE)
    {
        if (gGcStateInfo.fsm <= GC_ST_CAL_WEIGHT)
        {
            if (gGcStateInfo.fsm == GC_ST_SEL_SRC_RU)
            {
                gGcStateInfo.fsm = GC_ST_IDLE;
            }
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Check fsm|%d\n", gGcStateInfo.fsm));
        }
        return TRUE;
    }

    // check GC ACT BMP
    if (GC_CHK_ACT()) return TRUE;

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    GC - Set smGcLastBufIdx
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_PlpSetGcLastBufIdx(void)
{
    PlacementMgr_t  *plmtMgr;
    uint32_t         plmtID;
    uint16_t         pu;
    uint8_t          stream;

    // GC_SPOR_ALIGN_ofst
    pu          = SRU_PU_ID;
    stream      = GC_STREAM_ID;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);
    if (IS_CUR_PLMT_NEW(plmtID) == FALSE)
    {
        if (plmtMgr->paaL.ofst)
        {
            smGcLastBufIdx = BUFIDX_OF_PLID(plmtID);
            ASSERT(smGcLastBufIdx != GC_BUF_UNALLOC_IDX);
        }
        else
        {
            smGcLastBufIdx = GC_PLP_DUMMY_MASK;
        }
    }
    else
    {
        smGcLastBufIdx = GC_PLP_DUMMY_MASK;
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Abandon all wait ACR update job in pool
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_SporAbandonWaitAcrUpd(void)
{
    FioReq_t* pReq;
    uint32_t  updJobcnt, idx;
    uint16_t  bufIdx, updPu, stream, destRu, acrIdx;
    uint8_t   vacCnt, vpCnt;

    updJobcnt = gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD];
    for (idx = 0; idx < updJobcnt; idx++)
    {
        pReq = FIO_PopReqHead(FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD);
        if (pReq->sq.css == BUFF2BE_GCWRITE) // Won't Abandon ReWrite cmd
        {
            // Issue Step
            #if (VPINFO_ENABLE == TRUE)
            vpCnt = pReq->sq.plCnt;
            #else
            vpCnt = gNfInfo.numPlane;
            #endif

            // bufIdx = pReq->sq.gcBufIdx;
            updPu  = pReq->reqHdr.die;
            // BuffMgr_FreeGcBuf(bufIdx);

            // UpdDone Step
            acrIdx = pReq->sq.acrIdx;
            ACR_Release(acrIdx);

            // Substract VAC
            vacCnt = vpCnt * gNfInfo.numFrag * gNfInfo.numProgUnit;
            destRu = pReq->sq.paaL.ru;
            PlmtCtrl_UpdateVac(destRu, 0, vacCnt);
            if (gBufferCount[cBuffUpdateVac] >= QBUFFER_DEPTH)
            {
                Buffer_SendUpdateVac();
            }
            FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        }
        else
        {
            FIO_PushReq(FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD, pReq);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Process Spor shutdown
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_ProcSporShutDown(void)
{
    PlacementMgr_t  *plmtMgr;
    TimerTick_t      gcTick;
    bool             cmdPass = FALSE;
    uint32_t         plmtID;
    uint16_t         pu, currWl, bufIdx , destPool;
    uint8_t          complt = FALSE, stream, desStream, ofst, cnt = 8;

    // clean FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[GC  ]  SC ACR UPD|%04x.%04x.%d\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD], gGcActInfo.acrUpdCnt, gTaaCnt));
    #endif
    pu = SRU_PU_ID;
    gcTick = HalTimer_ReadGlobalTimerTick();
    while (gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD] || gGcActInfo.acrUpdCnt != 0 || \
           GC_PlpCheckFsm() || gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
    {
        if (HalTimer_GetElapsedTimeUsec(gcTick) > 1500 && cnt) // 1.5ms, max 8 round (12ms)
        {
            Buffer_SendPlpMarker(PlpMrkProcGcAcr);
            gcTick = HalTimer_ReadGlobalTimerTick();
            cnt--;
        }
        FTL_ProcBufferTaaReq();
        GC_ProcL2pUpdIssue();
        GC_ProcL2pUpdDone();
        GC_Main();
    }
    #if (PLP_LOG_MUTE == FALSE)
    Debug_Log(cLogSpor, cLogInfo, ("[GC  ] End ACR UPD|%04x.%04x.%d\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_WAIT_ISSUE_ACR_UPD], gGcActInfo.acrUpdCnt, gTaaCnt));
    #endif
    // GC_SPOR_RU_HANDLE

    stream      = GC_STREAM_ID;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);

    if (gGcStateInfo.srcRu != GC_DEFAULT_RU)
    {
        if (SRU_NODE_ST(gGcStateInfo.srcRu) == RU_STATE_GC)
        {
            desStream = SRU_NODE_STRM(gGcStateInfo.srcRu);
            ASSERT(gGcStateInfo.stream != GC_DEFAULT_STREAM);
            destPool = (gGcStateInfo.weight.errorCase == GC_ERROR_NON)? (RU_STATE_GC_CANDIDATE_LOW + desStream) : RU_STATE_ERROR_HIGH + gGcStateInfo.weight.errorCase - 1;
            PlmtCtrl_PushRu(gGcStateInfo.srcRu, destPool, RU_SORT_TAIL);
            Debug_Log(cLogSpor, cLogDebug, ("[GC  ] SRU|0x%4x S|%d spor push 2 CAND\n", gGcStateInfo.srcRu, desStream));

            if (gP2LCheck.b.check == FALSE)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[P2LC] fsm|%04x SRU|0x%04x\n",gGcStateInfo.fsm, gGcStateInfo.srcRu));
            }

            gP2LCheck.b.check = FALSE;

            GcInfInfo_t* pInfBuf = GC_FastChkInfBuf(gGcStateInfo.srcRu);
            bool         check;

            check = (pInfBuf != NULL)? TRUE : FALSE;

            if (check == TRUE)
            {
                pInfBuf->srcDone = TRUE;
                GC_ChkReadCount(gGcStateInfo.srcRu);
            }
        }
        else if (SRU_NODE_ST(gGcStateInfo.srcRu) == RU_STATE_WFR)
        {
            desStream = SRU_NODE_STRM(gGcStateInfo.srcRu);
            Debug_Log(cLogSpor, cLogInfo, ("[GC  ] ShutDown SRU|0x%4x S|%d WFR\n", gGcStateInfo.srcRu, desStream));
            gP2LCheck.b.check = FALSE;
            GC_SetInfSrcDone(gGcStateInfo.srcRu, 6);
            GC_ChkReadCount(gGcStateInfo.srcRu);
        }
        else
        {
            if (gP2LCheck.b.check == TRUE)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[P2LT] fsm|%04x SRU|0x%04x\n",gGcStateInfo.fsm, gGcStateInfo.srcRu));
                gP2LCheck.b.check = FALSE;
            }
        }
    }
    Debug_Log(cLogSpor, cLogDebug, ("[GC  ] Spor ShutDown Step 0\n"));

    // GC_SPOR_ALIGN_ofst
    stream      = GC_STREAM_ID;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);

    if (IS_CUR_PLMT_NEW(plmtID) == FALSE)
    {
        ofst   = plmtMgr->paaL.ofst;
        if (ofst)
        {
            bufIdx = BUFIDX_OF_PLID(plmtID);
            ASSERT(bufIdx!=GC_BUF_UNALLOC_IDX);
            ASSERT(smGcLastBufIdx == bufIdx);
            // align ofst
            plmtMgr->paaL.ofst  = 0;
            BUFIDX_OF_PLID(plmtID) = GC_BUF_UNALLOC_IDX;
            // gGcBufInfo[bufIdx].startBufIdx = bufIdx * CACHE_FLUSH_ONE_DIE_CNT;
            ASSERT(gGcSporRelBufIdx==GC_BUF_UNALLOC_IDX);
            gGcSporRelBufIdx = bufIdx; // ToDo: Add HDM

            // release buffer
            BuffMgr_FreeGcBuf(bufIdx);
            ACR_Release(gGcBufInfo[bufIdx].acrIdx);
            Debug_Log(cLogSpor, cLogInfo, ("[GC  ] pu|%03x pP|%03x aId|%02x\n", plmtMgr->puIdx, gGcBufInfo[bufIdx].progPu, gGcBufInfo[bufIdx].acrIdx));

            Debug_Log(cLogSpor, cLogDebug, ("[GC  ] bufIdx%02x.%02x Spor ShutDown Step 1\n", bufIdx, BUFIDX_OF_PLID(plmtID)));
        }
        // ASSERT(BUFIDX_OF_PLID(plmtID) == GC_BUF_UNALLOC_IDX);
        // ASSERT(plmtMgr->paaL.ofst == 0);
    }

    // GC_SPOR_UPD_SYS
    uint8_t  progUnit = gNfInfo.numProgUnit;
    stream      = GC_STREAM_ID;
    plmtID      = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr     = &PLMTMGR(plmtID);

    SYSINFO->d.FtlData.d.gcInfo.stream = gGcStateInfo.stream;
    if (IS_CUR_PLMT_NEW(plmtID) == TRUE) // close gc dest sru / gc just open;
    {
        SYSINFO->d.FtlData.d.gcInfo.stream = GC_DEFAULT_STREAM;
    }

    Debug_Log(cLogSpor, cLogDebug, ("[GC  ] Stream|%2d ShutdownStatus|%1d\n",
        SYSINFO->d.FtlData.d.gcInfo.stream, gShutdownInfo.status));
    Debug_Log(cLogSpor, cLogDebug, ("[GC  ] SRU|0x%4x pu|%2d pg|%4d ofst|%2d \n",
            plmtMgr->paaL.ru, plmtMgr->puIdx, plmtMgr->paaL.page, plmtMgr->paaL.ofst));

    Debug_Log(cLogSpor, cLogDebug, ("[GC  ] ShutDown Step 2\n"));
}

//-----------------------------------------------------------------------------
/**
    GC - Handle P2L Acr Job at fakePlp
**/
//-----------------------------------------------------------------------------
IDS_CODE void GC_ClrP2lAcrJob(void)
{
    AcrP2lJob_t* pAcrJob;
    uint32_t     validCnt;
    #if (BUF_TRACELOG_ENABLE)
    TraceLogGcCommonInfo_t traceLogInfo = {0};
    traceLogInfo.dw[0] = 0x10C00;
    traceLogInfo.dw[1] = gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL];
    traceLogInfo.dw[2] = gP2LPendJobCount[cP2lWaitAcrJob];
    TRACELOG_RECORD_ERROR(cTrBfSslog, &traceLogInfo, (sizeof(uint32_t) * 6));
    #endif
    Debug_Log(cLogGc, cLogInfo, ("[GC  ] ACR POOL CNT |%d waitAcrCnt | %d\n" , gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL] , traceLogInfo.dw[2] ));
    while (gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL])
    {
        pAcrJob  = ACR_PopP2lJobHead(ACR_OLD_INFO_GCR_POOL);
        validCnt = CountNumberOfOnes(pAcrJob->validBmp);
        if (validCnt) GC_DecReadCount(pAcrJob->servRu, validCnt, GC_R_DEC_P2L_RST);
        ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, pAcrJob);
        #if (BUF_TRACELOG_ENABLE)
        TraceLogGcCommonInfo_t traceAcrLogInfo = {0};
        Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x VAL_CNT|%4d\n", pAcrJob->servRu, validCnt));
        traceAcrLogInfo.dw[0] = 0x10C01;
        traceAcrLogInfo.dw[1] = pAcrJob->servRu;
        traceAcrLogInfo.dw[2] = validCnt;
        TRACELOG_RECORD_ERROR(cTrBfSslog, &traceAcrLogInfo, (sizeof(uint32_t) * 6));
        #endif
    }

    while (gP2LPendJobCount[cP2lWaitAcrJob])
    {
        FtlFragPba4B_t  oldPba;
        uint32_t        status;
        uint8_t         checkBufIdx;

        checkBufIdx = P2L_FastPeekQueue();
        status      = gP2LTaaCheck[checkBufIdx].checkL2p.status;
        oldPba      = gP2LTaaCheck[checkBufIdx].oldPba[0];
        gP2LCheck.b.chkPendCnt--;

        P2L_TaaCheckCmplt(status, gP2LTaaCheck[checkBufIdx].checkL2p.p2lCnt, checkBufIdx);
        P2L_PopPendQueue();

        #if (BUF_TRACELOG_ENABLE)
        TraceLogGcCommonInfo_t traceAcrDoneLogInfo = {0};
        Debug_Log(cLogGc, cLogInfo, ("[GC  ][CLR] status | %8X oldpaa |0x%8X pendCnt |%d RU |0x%4X\n", 
        status , oldPba , gP2LCheck.b.chkPendCnt , gP2LTaaCheck[checkBufIdx].servRu));
        traceAcrDoneLogInfo.dw[0] = 0x10C02;
        traceAcrDoneLogInfo.dw[1] = status;
        traceAcrDoneLogInfo.dw[2] = oldPba.all32;
        traceAcrDoneLogInfo.dw[3] = gP2LCheck.b.chkPendCnt;
        traceAcrDoneLogInfo.dw[4] = gP2LTaaCheck[checkBufIdx].servRu;
        TRACELOG_RECORD_ERROR(cTrBfSslog, &traceAcrDoneLogInfo, (sizeof(uint32_t) * 6));
        #endif
        while (gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_GCR_POOL])
        {
            pAcrJob  = ACR_PopP2lJobHead(ACR_OLD_INFO_GCR_POOL);
            validCnt = CountNumberOfOnes(pAcrJob->validBmp);
            if (validCnt) GC_DecReadCount(pAcrJob->servRu, validCnt, GC_R_DEC_P2L_RST);
            ACR_PushP2lJobTail(ACR_OLD_INFO_FREE_POOL, pAcrJob);
            #if (BUF_TRACELOG_ENABLE)
            TraceLogGcCommonInfo_t traceAcrLogInfo = {0};
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x VAL_CNT|%4d\n", pAcrJob->servRu, validCnt));
            traceAcrLogInfo.dw[0] = 0x10C01;
            traceAcrLogInfo.dw[1] = pAcrJob->servRu;
            traceAcrLogInfo.dw[2] = validCnt;
            TRACELOG_RECORD_ERROR(cTrBfSslog, &traceAcrLogInfo, (sizeof(uint32_t) * 6));
            #endif
        }
    }
}
#endif
//-----------------------------------------------------------------------------
/**
    GC - Entrance function
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_Main(void)
{
    if (gGcActInfo.activate)
    {
        #if (GC_PERF_TUNE_ENABLE == TRUE)
        uint8_t fsm = BYTE_MASK;
        #endif

        //Process GC emergency
        if ((gFtlMsbEnable) && (gGcEmergencyInfo.check) && (gPlpEvent == FALSE))
        {
            bool finish = GC_ProcEmergency();

            if (finish == FALSE) return;
        }

        if (GC_CHK_ACT() == FALSE)
        {
            return;
        }

        do
        {
            #if (GC_PERF_TUNE_ENABLE == TRUE)
            if (fsm != gGcStateInfo.fsm)
            {
                BEGIN_GC_PERF_COUNTER();
                fsm = gGcStateInfo.fsm;
            }
            #endif

            gCbfGC_Service[gGcStateInfo.fsm]();
        } while (gGcStateInfo.goOn == TRUE);

        BEGIN_GC_PERF_COUNTER();
        P2L_ProcGcReq();
        STAGE_GC_PERF_COUNTER(cGc_ProcP2l);
    }

    if (gP2LPendJobCount[cP2lWaitAcrJob])
    {
        FtlFragPba4B_t  oldPba;
        uint32_t        status;
        uint32_t        checkBufIdx, jobCnt = gP2LPendJobCount[cP2lWaitAcrJob];
        uint32_t        msbEnable = gFtlMsbEnable;

        while (jobCnt)
        {
            checkBufIdx = P2L_FastPeekQueue();
            status      = gP2LTaaCheck[checkBufIdx].checkL2p.status;
            oldPba      = gP2LTaaCheck[checkBufIdx].oldPba[0];
            gP2LCheck.b.chkPendCnt--;

            if (P2L_TaaCheckCmplt(status, gP2LTaaCheck[checkBufIdx].checkL2p.p2lCnt, checkBufIdx) == TRUE)
            {
                P2L_PopPendQueue();
                jobCnt--;
            }
            else
            {
                gP2LCheck.b.chkPendCnt++;
                break;
            }
        }
    }

    #if (GC_PERF_TUNE_ENABLE == TRUE)
    static uint32_t counter = 0;

    if (++counter == 87)
    {
        counter = 0;
        CLR_GC_PERF_COUNTER();
    }
    #endif
}


#elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
MODULE_SECTION_ITCM
//-----------------------------------------------------------------------------
/**
    GC - Release block directly

    @param[in]  sRu
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_RelBlk(const uint16_t sRu)
{
    uint32_t currVac, currEsn;

    currEsn = SRU_NODE_ESN(sRu);

    if (currEsn == MAX_ESN)
    {
        currVac = gFtlSRUVac[sRu];

        if (currVac != 0)
        {
            TraceLogGcCommonInfo_t traceLogInfo = {0};

            traceLogInfo.dw[0] = sRu;
            traceLogInfo.dw[1] = currVac;

            #if (LUT_TRACELOG_ENABLE)
            TRACELOG_RECORD_INFO(cTrGcRelBlkDirectly, &traceLogInfo, (sizeof(uint32_t) * 2));
            #endif

            Debug_Log(cLogFtl, cLogInfo, ("[FTL ] SRU|0x%4x VAC|%x Release Directly!\n", sRu, currVac));
            FTL_DecreaseVac(sRu, currVac, FTL_VAC_TYPE_IPC_GCREL);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    GC - L2p update request
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_ProcUpdReq(void)
{
    HalFwAvailBufAddr_t ipcLutInfo = {0};
    uint32_t ipcByteCnt, loopCount, buffCmdCnt, cnt = GC_L2P_MSG_FAST_PEEK(GC_MSG_POOL_FREE);

    cnt = MIN(cnt, GC_MAX_FETCH_CNT);
    ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gLutIpccCqMgr[cBuffer2Lut_CqGcReq], &ipcLutInfo, sizeof(GcIpccMsg_t), sizeof(GcIpccMsg_t) * cnt);

    if (ipcByteCnt)
    {
        GcIpccMsg_t* pIpcEntry = (GcIpccMsg_t *)ipcLutInfo.pBufAddr0;
        GcL2pMsg_t*  pGcMsg;
        uint32_t     op;

        buffCmdCnt = loopCount = (ipcByteCnt / sizeof(GcIpccMsg_t));

        while (loopCount--)
        {
            op = pIpcEntry->op;

            switch (op)
            {
                case GC_IPCC_UPD_L2P:
                {
                    pGcMsg = (GcL2pMsg_t*) GC_GetMsg();
                    MEM_COPY_INLINE(&pGcMsg->param[0], &pIpcEntry->ipccMsg[0], sizeof(uint32_t) * 3);

                    #if (MCOD_WRITE_ENABLE == TRUE)
                    GC_L2pMsgPushTail(GC_MSG_POOL_MCOD_INSERT, pGcMsg);
                    #else
                    GC_L2pMsgPushTail(GC_MSG_POOL_L2P_UPDATE_ISSUE, pGcMsg);
                    #endif
                    gGcActInfo.acrUpdCnt++;

                    #if (GC_LUT_PERF_MONITOR)
                    pGcMsg->tick = pGcMsg->startTick = HalTimer_ReadGlobalTimerTick();
                    #endif
                    break;
                }
                case GC_IPCC_REL_BLK:
                {
                    GC_RelBlk(pIpcEntry->upd.srcRu);
                    break;
                }
                case GC_IPCC_ENABLE_EMERGENCY:
                {
                    //TODO : Add tracelog
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Enter emergency\n"));
                    gGcActInfo.emergency = TRUE;
                    break;
                }
                case GC_IPCC_DISABLE_EMERGENCY:
                {
                    //TODO : Add tracelog
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Leave emergency\n"));
                    gGcActInfo.emergency = FALSE;
                    break;
                }
                default :
                {
                    ASSERT(0);
                }
            }

            HALLIPCC_NEXT_ENTRY(ipcLutInfo, GcIpccMsg_t, pIpcEntry);
        }

        HALIPCC_UPDT_CQ_RDPTR(gLutIpccCqMgr[cBuffer2Lut_CqGcReq], sizeof(GcIpccMsg_t) * buffCmdCnt);
    }
}

//-----------------------------------------------------------------------------
/**
    GC - Pop gc l2p msg from specific pool

    @param[in]  Message pool
    @param[in]  Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_L2pMsgPop(const tGC_MSG_POOL pool, GcL2pMsg_t* pGcMsg)
{
    ASSERT(pool == pGcMsg->step);
    ASSERT(gGcL2pMsgInfo.msgCnt[pool]);

    if ((pGcMsg == gGcL2pMsgInfo.head[pool]) && (pGcMsg == gGcL2pMsgInfo.tail[pool]))
    {
        gGcL2pMsgInfo.head[pool] = gGcL2pMsgInfo.tail[pool] = NULL;
    }
    else if (pGcMsg == gGcL2pMsgInfo.head[pool])
    {
        gGcL2pMsgInfo.head[pool]        = pGcMsg->next;
        gGcL2pMsgInfo.head[pool]->prev  = NULL;
    }
    else if (pGcMsg == gGcL2pMsgInfo.tail[pool])
    {
        gGcL2pMsgInfo.tail[pool]        = pGcMsg->prev;
        gGcL2pMsgInfo.tail[pool]->next  = NULL;
    }
    else
    {
        pGcMsg->prev->next = pGcMsg->next;
        pGcMsg->next->prev = pGcMsg->prev;
    }

    pGcMsg->next = pGcMsg->prev = NULL;
    gGcL2pMsgInfo.msgCnt[pool]--;
}

//-----------------------------------------------------------------------------
/**
    GC - Pop gc l2p msg from head

    @param[in]  Message pool
    @param[out] Pointer to gc l2p message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE GcL2pMsg_t* GC_L2pMsgPopHead(const tGC_MSG_POOL pool)
{
    GcL2pMsg_t* pGcMsg = NULL;

    ASSERT(gGcL2pMsgInfo.msgCnt[pool]);

    if (gGcL2pMsgInfo.msgCnt[pool])
    {
        pGcMsg = gGcL2pMsgInfo.head[pool];

        if (pGcMsg == gGcL2pMsgInfo.tail[pool])
        {
            gGcL2pMsgInfo.head[pool] = gGcL2pMsgInfo.tail[pool] = NULL;
        }
        else
        {
            gGcL2pMsgInfo.head[pool]        = pGcMsg->next;
            gGcL2pMsgInfo.head[pool]->prev  = NULL;
        }

        pGcMsg->next = pGcMsg->prev = NULL;

        gGcL2pMsgInfo.msgCnt[pool]--;
    }

    ASSERT(pGcMsg != NULL);
    return pGcMsg;
}

//-----------------------------------------------------------------------------
/**
    GC - Push gc L2p msg to specific pool tail

    @param[in]  Message pool
    @param[in]  Pointer to gc l2p msg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_L2pMsgPushTail(const tGC_MSG_POOL pool, GcL2pMsg_t* pGcMsg)
{
    if (pGcMsg == NULL)
    {
        Debug_Log(cLogGc, cLogError, ("[GC  ] P|%d NULL MSG T\n", pool));
        ASSERT(0);
    }

    if (gGcL2pMsgInfo.tail[pool] == NULL)
    {
        gGcL2pMsgInfo.head[pool] = gGcL2pMsgInfo.tail[pool] = pGcMsg;
    }
    else
    {
        gGcL2pMsgInfo.tail[pool]->next = pGcMsg;
        pGcMsg->prev                   = gGcL2pMsgInfo.tail[pool];
        gGcL2pMsgInfo.tail[pool]       = pGcMsg;
    }

    pGcMsg->step = pool;
    gGcL2pMsgInfo.msgCnt[pool]++;
}

//-----------------------------------------------------------------------------
/**
    GC - Pop gc l2p msg from specific pool head & push to specific pool tail

    @param[in]  Source      pool
    @param[in]  Destination pool
    @param[in]  Pointer to gc l2p msg
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void GC_L2pMsgPopPush(const tGC_MSG_POOL srcPool, const tGC_MSG_POOL destPool, GcL2pMsg_t* pGcMsg)
{
    ASSERT(pGcMsg != NULL);
    GC_L2pMsgPop(srcPool, pGcMsg);
    GC_L2pMsgPushTail(destPool, pGcMsg);
}
#endif

//-----------------------------------------------------------------------------
/**
    GC - Get one message (lut core -> l2p message)

    @param[out] Pointer to gc message
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void* GC_GetMsg(void)
{
    void* pGcMsg = NULL;

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    if (GC_L2P_MSG_FAST_PEEK(GC_MSG_POOL_FREE))
    {
        pGcMsg = GC_L2pMsgPopHead(GC_MSG_POOL_FREE);
        MEM_CLR(pGcMsg, sizeof(GcL2pMsg_t));
    }
#endif

    return pGcMsg;
}
#if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
//-----------------------------------------------------------------------------
/**
    GC - Dump Statistic Info
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_DumpStatisticInfo()
{
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   Gc Write Page Cnt:        0x%8X . 0x%8X\n", U64_TO_U32_H(gGcStatistic.gcWritePageCnt),U64_TO_U32_L(gGcStatistic.gcWritePageCnt)));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   Null Panding Cluster Cnt: 0x%8X . 0x%8X\n", U64_TO_U32_H(gGcStatistic.maskAduCnt),U64_TO_U32_L(gGcStatistic.maskAduCnt)));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   patrolReadErrorCnt:       0x%8X . 0x%8X\n", U64_TO_U32_H(gGcStatistic.patrolReadErrorCnt),U64_TO_U32_H(gGcStatistic.patrolReadErrorCnt)));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   mark unc count            0x%8X . 0x%8X\n", U64_TO_U32_H(gGcStatistic.gcMarkUncCnt), U64_TO_U32_L(gGcStatistic.gcMarkUncCnt)));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   compactionReadErrorCnt    0x%8X . 0x%8X\n", U64_TO_U32_H(gGcStatistic.compactionReadErrorCnt), U64_TO_U32_L(gGcStatistic.compactionReadErrorCnt)));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   rsCorrectionReqCnt        0x%8X\n", gGcStatistic.rsCorrectionReqCnt));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   rsCorrectionFailCnt       0x%8X\n", gGcStatistic.rsCorrectionFailCnt));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   programFailAduCnt         0x%8X\n", gGcStatistic.programFailAduCnt));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   refresh adu count         0x%8X\n", gGcStatistic.refreshedSectors));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   Depletion Num             0x%8X\n", gGcStatistic.depNum));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   Depletion Max Time        0x%8X\n", gGcStatistic.depMaxTime));
    Debug_Log(cLogGc, cLogInfo, ("[GC  ]   n"));
}
#endif
//-----------------------------------------------------------------------------
/**
    GC - Dump Information

    @param[in]  Dump operation
    @param[in]  Pu index
    @param[in]  Check index
    @param[in]  Dump level
**/
//-----------------------------------------------------------------------------
DRAM_CODE void GC_DumpInfo(uint32_t op, uint32_t pu, uint32_t checkIdx, uint32_t dumpLevel)
{
    CSTR     str[GC_ST_CNT]  = {"IDLE", "CHOSRC", "FCLOSE", "ALINF", "ALDEST", "ISSFTL", "CALWAF", "WAITFTL", "COPY", "ADULOOP", "RELBLK", "ENDLOOP"};
    CSTR     actStr[2]       = {"IDLE", "ACT"};
    uint32_t actBmp;
    uint16_t idx, startPu, endPu;

    Debug_Log(cLogGc, cLogInfo, ("\n\n"));

    #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
    if (op == 0x87)
    {
        gPreReadThresCnt = pu;
    }
    #endif

    if (op != GC_DUMP_ACT_BMP) pu = SRU_PU_ID;

    switch (op)
    {
        case GC_DUMP_HELP:
        {
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
                CSTR    dumpStr[GC_DUMP_NULL] = {"DEF", "MSG", "ACR", "ACT", "PERF", "BUF", "P2L", "INF", "SHUT", "RW", "STAT", "FDT", "WLL"};
            #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
                CSTR    dumpStr[GC_DUMP_NULL] = {"DEF", "MSG", "ACR", "ACT", "PERF", "MCOD"};
            #else
                CSTR    dumpStr[GC_DUMP_NULL] = {" "};
            #endif
            for (idx = GC_DUMP_DEFAULT; idx < GC_DUMP_NULL; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Dump Op : %2x -> %4s \n", idx, dumpStr[idx]));
            }
            break;
        }
        case GC_DUMP_MSG:
        {
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] TAA CHK Cnt|%d total Taa Cnt|%d P2L PendCnt|%3d\n", gP2lTaaChkMgr.checkCnt, gTaaCnt, gP2LPendJobCount[cP2lWaitAcrJob]));

            for (idx = 0; idx < P2L_CHK_TAA_BMP_CNT; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] %2d BMP|%x\n", idx, gP2lTaaChkMgr.checkBmp[idx]));
            }

            for (idx = 0; idx < P2L_CHK_TAA_BUFFER_CNT; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : SRU|0x%4x P2L FRAG CHK Cnt|%3d DON Cnt|%3d status|%x p2lCnt|%2d\n", idx,
                   gP2LTaaCheck[idx].servRu, gP2LTaaCheck[idx].readFrag.fragRIssueCnt, gP2LTaaCheck[idx].readFrag.fragRDoneCnt, gP2LTaaCheck[idx].checkL2p.status, gP2LTaaCheck[idx].checkL2p.p2lCnt));
                if (dumpLevel == GC_DUMP_LEVEL_ALL)
                {
                    for (uint16_t i = 0; i < ACR_MAX_TAA_OPERATE_CNT; i++)
                    {
                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : LAA|%x, PBA|%x Target|%x%x\n", i,
                            gP2LTaaCheck[idx].data[i].laa, gP2LTaaCheck[idx].oldPba[i].all32, U64_TO_U32_H(gP2LTaaCheck[idx].target[i]), U64_TO_U32_L(gP2LTaaCheck[idx].target[i])));
                    }
                }
            }

            Debug_Log(cLogGc, cLogInfo, ("\n"));

            #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            GcL2pMsg_t* pGcMsg  = NULL;
            uint32_t    validBmp;
            uint16_t    msgCnt  = 0, prevIdx, nextIdx, ii;

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] TAA UPD  BMP|%x Cnt|%d\n", gAcrTaaBufMgr.listBmp,  gAcrTaaBufMgr.listCnt));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] FAST OLD BMP|%x\n", gFastOldAcrBmp));

            #if (ACR_TAA_ACCESS_ROOT)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] TAA ROOT BMP|%x Cnt|%d\n", gAcrTaaRootBufMgr.rootBufBmp,  gAcrTaaRootBufMgr.rootBufCnt));

            if (dumpLevel >= GC_DUMP_LEVEL_PARTIAL)
            {
                if (dumpLevel == GC_DUMP_LEVEL_PARTIAL)
                {
                    validBmp  = ~(gAcrTaaRootBufMgr.rootBufBmp);
                    validBmp &= ((1 << ACR_MAX_TAA_ROOT_BUF_CNT) - 1);
                }
                else
                {
                    validBmp = (1 << ACR_MAX_TAA_ROOT_BUF_CNT) - 1;
                }

                while (validBmp)
                {
                    idx = GET_FIRST_ACT_BIT_FROM_BMP(validBmp);
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : GC msgIdx|%3d max|%2d done|%2d\n", idx, gAcrTaaRootBuf[idx].gcMsgIdx, gAcrTaaRootBuf[idx].maxCnt, gAcrTaaRootBuf[idx].doneCnt));

                    if (dumpLevel == GC_DUMP_LEVEL_ALL)
                    {
                        for (uint16_t i = 0; i < ACR_MAX_TAA_OPERATE_CNT; i++)
                        {
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : Frag|%x\n", i,
                                gAcrTaaRootBuf[idx].fragId[i]));
                        }
                    }

                    validBmp &= ~(1 << idx);
                }
            }

            #endif

            for (idx = GC_MSG_POOL_FREE; idx < GC_MSG_POOL_COUNT; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] L2P MSG Pool|%d Cnt|%3d\n", idx, gGcL2pMsgInfo.msgCnt[idx]));
                if (dumpLevel)
                {
                    if (gGcL2pMsgInfo.msgCnt[idx])
                    {
                        pGcMsg = gGcL2pMsgInfo.head[idx];
                        while (pGcMsg != NULL)
                        {
                            prevIdx = (pGcMsg->prev == NULL)? BYTE_MASK : GC_GET_IDX_FROM_L2P_MSG(pGcMsg->prev);
                            nextIdx = (pGcMsg->next == NULL)? BYTE_MASK : GC_GET_IDX_FROM_L2P_MSG(pGcMsg->next);

                            Debug_Log(cLogGc, cLogInfo, ("             %3d <- %3d -> %3d\n", prevIdx, GC_GET_IDX_FROM_L2P_MSG(pGcMsg), nextIdx));

                            Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : MCOD: McIssCnt|%d McDelCnt|%d McDumCnt|%d McDonCnt|%d UPD|%x ISS|%x CHK|%x UpdPU|%3x SrcRU|%4x AcrIdx|%d AC|%d S|%d\n",
                                    msgCnt,
                                    pGcMsg->mcodIssueCnt,
                                    pGcMsg->mcodDelCnt,
                                    pGcMsg->mcodDummyCnt,
                                    pGcMsg->mcodDoneCnt,
                                    pGcMsg->updAuBmp,
                                    pGcMsg->issueIdxBmp,
                                    pGcMsg->checkAuBmp,
                                    pGcMsg->updPu,
                                    pGcMsg->srcRu,
                                    pGcMsg->acrIdx,
                                    pGcMsg->acrCopy,
                                    pGcMsg->step));

                            #if (GC_LUT_PERF_MONITOR)
                            Debug_Log(cLogGc, cLogInfo, ("[GC  ]     : Time [0 : %d] [1 : %d] [2 : %d] [3 : %d] [4 : %d] [5 : %d] [6 : %d] [7 : %d] us\n",
                                    pGcMsg->time[0],
                                    pGcMsg->time[1],
                                    pGcMsg->time[2],
                                    pGcMsg->time[3],
                                    pGcMsg->time[4],
                                    pGcMsg->time[5],
                                    pGcMsg->time[6],
                                    pGcMsg->time[7]));
                            #endif

                            if (gAcrUseMcod)
                            {
                                if (idx != GC_MSG_POOL_FREE && (dumpLevel == GC_DUMP_LEVEL_ALL))
                                {
                                    for (ii = 0; ii < ACR_MAX_TAA_OPERATE_CNT; ii++)
                                    {
                                        Debug_Log(cLogGc, cLogInfo, ("             Index: %2d -> %3d\n", ii,
                                                pGcMsg->mcodIdx[ii]));
                                    }
                                }
                            }

                            Debug_Log(cLogGc, cLogInfo, ("\n"));
                            Debug_Log(cLogGc, cLogInfo, ("            L2P : next upd idx|%6d currUpd cnt|%d Step|%d UPDI|%d UPDD|%d DESTRU|%4x\n",
                                    pGcMsg->nextUpdIdx,
                                    pGcMsg->currUpdCnt,
                                    pGcMsg->step,
                                    pGcMsg->updIssue,
                                    pGcMsg->updDone,
                                    pGcMsg->destRu));

                            Debug_Log(cLogGc, cLogInfo, ("            UPD : total cnt|%d done Cnt|%d\n",
                                    pGcMsg->currUpdCnt,
                                    pGcMsg->updDoneCnt));
                            pGcMsg = pGcMsg->next;
                            msgCnt++;
                        }
                    }
                    msgCnt = 0;
                }
            }
            #endif
            break;
        }
        case GC_DUMP_ACR:
        {
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            AcrOldPba* pOldAcr;
            uint32_t   ofst, freeBmp, actBmp;
            uint16_t   acrIdx;
            uint8_t    actBit, checkCnt, chkIdx = 0;

            Debug_Log(cLogGc, cLogInfo, ("    Acr Free Cnt|%d: \n", gAcrFreeCnt));

            for (idx = 0; idx < ACR_MAX_UPD_JOB_GROUP; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("    Group|%2d: \n", idx));
                Debug_Log(cLogGc, cLogInfo, ("    Acr : current free bmp|%x\n", gAcrFreeBmp[idx]));

                if (dumpLevel >= GC_DUMP_LEVEL_PARTIAL)
                {
                    freeBmp  = gAcrFreeBmp[idx];
                    actBmp   = (dumpLevel == GC_DUMP_LEVEL_PARTIAL)? (~(freeBmp)) : freeBmp;

                    while (actBmp)
                    {
                        actBit      = GET_FIRST_ACT_BIT_FROM_BMP(actBmp);
                        acrIdx      = 32 * idx + actBit;
                        pOldAcr     = ACR_GET_OLD_PTR(acrIdx);
                        checkCnt    = MAX_AU_CNT_PER_WL;

                        Debug_Log(cLogGc, cLogInfo, ("        : Idx|%2d\n", actBit));

                        while (checkCnt)
                        {
                            uint16_t wlIdx;
                            uint16_t die;
                            if (gFtlMsbEnable)
                            {
                                die   = LEH_TO_DIE(pOldAcr->oldPba[chkIdx].msb.lun, pOldAcr->oldPba[chkIdx].msb.ce, pOldAcr->oldPba[chkIdx].msb.ch);
                                wlIdx = pOldAcr->oldPba[chkIdx].msb.wl;
                            }
                            else
                            {
                                die   = LEH_TO_DIE(pOldAcr->oldPba[chkIdx].b.lun, pOldAcr->oldPba[chkIdx].b.ce, pOldAcr->oldPba[chkIdx].b.ch);
                                wlIdx = pOldAcr->oldPba[chkIdx].b.wl;
                            }
                            Debug_Log(cLogGc, cLogInfo, ("        : PU|%3x  RU|0x%4x Pl|%2d Wl|%3x PT|%2d CLST|%d UP|%3d LAA|%x NS|%2d\n",
                                                        die,
                                                        pOldAcr->oldPba[chkIdx].b.block,
                                                        pOldAcr->oldPba[chkIdx].b.plane,
                                                        wlIdx,
                                                        pOldAcr->oldPba[chkIdx].b.pageType,
                                                        pOldAcr->oldPba[chkIdx].b.clst,
                                                        pOldAcr->oldMsb,
                                                        pOldAcr->laa,
                                                        pOldAcr->nsId));
                            //pOldAcr++;
                            chkIdx++;
                            checkCnt--;
                        }
                        actBmp &= ~(BIT(actBit));
                        chkIdx  = 0;
                    }
                }
                Debug_Log(cLogGc, cLogInfo, ("\n"));
            }

            if (gGcStateInfo.pP2lJob != NULL)
            {
                Debug_Log(cLogGc, cLogInfo, ("    Acr Job       : current serv SRU|0x%4x AU idx|%2d validBmp|%x validCnt|%2d srcD|%d\n",
                                                                gGcStateInfo.pP2lJob->servRu,
                                                                gGcStateInfo.pP2lJob->currReadIdx,
                                                                gGcStateInfo.pP2lJob->validBmp,
                                                                CountNumberOfOnes(gGcStateInfo.pP2lJob->validBmp),
                                                                gGcStateInfo.pP2lJob->srcDone));
            }

            Debug_Log(cLogGc, cLogInfo, ("    Acr P2l Job Free Cnt|%d\n", gAcrP2LJobInfo.msgCnt[ACR_OLD_INFO_FREE_POOL]));
            Debug_Log(cLogGc, cLogInfo, ("\n"));
            Debug_Log(cLogGc, cLogInfo, ("\n"));
            #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            uint8_t actBit;

            if (dumpLevel == GC_DUMP_LEVEL_ALL)
            {
                actBmp  = (BIT(ACR_MAX_TAA_UPD_BUF_CNT) - 1);
            }
            else if (dumpLevel == GC_DUMP_LEVEL_PARTIAL)
            {
                actBmp  = ((~(gAcrTaaBufMgr.listBmp)) & (BIT(ACR_MAX_TAA_UPD_BUF_CNT) - 1));
            }
            else
            {
                actBmp  = 0;
            }

            while (actBmp)
            {
                actBit = GET_FIRST_ACT_BIT_FROM_BMP(actBmp);
                Debug_Log(cLogGc, cLogInfo, ("    Acr Upd Idx|%d\n", actBit));
                for (idx = 0; idx < ACR_MAX_TAA_OPERATE_CNT; idx++)
                {
                    uint16_t wlOldIdx, wlNewIdx;
                    uint16_t puOldIdx, puNewIdx;

                    if (gFtlMsbEnable)
                    {
                        wlOldIdx = gAcrTaaUpdBuf[actBit].oldPba[idx].msb.wl;
                        wlNewIdx = gAcrTaaUpdBuf[actBit].newPba[idx].msb.wl;
                        puOldIdx = LEH_TO_DIE(gAcrTaaUpdBuf[actBit].oldPba[idx].msb.lun, gAcrTaaUpdBuf[actBit].oldPba[idx].msb.ce, gAcrTaaUpdBuf[actBit].oldPba[idx].msb.ch);
                        puNewIdx = LEH_TO_DIE(gAcrTaaUpdBuf[actBit].newPba[idx].msb.lun, gAcrTaaUpdBuf[actBit].newPba[idx].msb.ce, gAcrTaaUpdBuf[actBit].newPba[idx].msb.ch);
                    }
                    else
                    {
                        wlOldIdx = gAcrTaaUpdBuf[actBit].oldPba[idx].b.wl;
                        wlNewIdx = gAcrTaaUpdBuf[actBit].newPba[idx].b.wl;
                        puOldIdx = LEH_TO_DIE(gAcrTaaUpdBuf[actBit].oldPba[idx].b.lun, gAcrTaaUpdBuf[actBit].oldPba[idx].b.ce, gAcrTaaUpdBuf[actBit].oldPba[idx].b.ch);
                        puNewIdx = LEH_TO_DIE(gAcrTaaUpdBuf[actBit].newPba[idx].b.lun, gAcrTaaUpdBuf[actBit].newPba[idx].b.ce, gAcrTaaUpdBuf[actBit].newPba[idx].b.ch);
                    }
                    Debug_Log(cLogGc, cLogInfo, ("    %2d : Addr|%x%x Old PU|%3x  RU|0x%4x Pl|%2d Wl|%3x PT|%2d CLST|%d UP|%d\n",
                        idx,
                        U64_TO_U32_H(gAcrTaaUpdBuf[actBit].taaAdr[idx]),
                        U64_TO_U32_L(gAcrTaaUpdBuf[actBit].taaAdr[idx]),
                        puOldIdx,
                        gAcrTaaUpdBuf[actBit].oldPba[idx].b.block,
                        gAcrTaaUpdBuf[actBit].oldPba[idx].b.plane,
                        wlOldIdx,
                        gAcrTaaUpdBuf[actBit].oldPba[idx].b.pageType,
                        gAcrTaaUpdBuf[actBit].oldPba[idx].b.clst,
                        gAcrTaaUpdBuf[actBit].oldMsb[idx]));

                    Debug_Log(cLogGc, cLogInfo, ("                               New PU|%3x  RU|0x%4x Pl|%2d Wl|%3x PT|%2d CLST|%d UP|%d\n",
                        puNewIdx,
                        gAcrTaaUpdBuf[actBit].newPba[idx].b.block,
                        gAcrTaaUpdBuf[actBit].newPba[idx].b.plane,
                        wlNewIdx,
                        gAcrTaaUpdBuf[actBit].newPba[idx].b.pageType,
                        gAcrTaaUpdBuf[actBit].newPba[idx].b.clst,
                        gAcrTaaUpdBuf[actBit].newMsb[idx]));
                }
                Debug_Log(cLogGc, cLogInfo, ("\n"));
                actBmp &= ~(BIT(actBit));
            }
            #endif

            break;
        }
        case GC_DUMP_ACT_BMP:
        {
            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] INIT|%d Force Stop GC|%d TotWlRU|%x\n", gGcBootInfo.initState, gForceStopGc, gGcWlChkRuCnt));
            Debug_Log(cLogGc, cLogInfo, ("\n"));
            Debug_Log(cLogGc, cLogInfo, ("       Gc Activate|%d Trigger|%d Acr Upd Cnt|%d SD Done Cnt|%3d\n", gGcActInfo.activate, gGcActInfo.trigger, gGcActInfo.acrUpdCnt, gGcActInfo.sdDoneCnt));
            Debug_Log(cLogGc, cLogInfo, ("       Gc Emergency Check|%d Step|%d IPCC 0|%1d IPCC 1|%1d IPCC 2|%1d\n", gGcEmergencyInfo.check, gGcEmergencyInfo.step, gGcEmergencyInfo.sendIpcc[0], gGcEmergencyInfo.sendIpcc[1], gGcEmergencyInfo.sendIpcc[2]));

            Debug_Log(cLogGc, cLogInfo, ("\n"));
            #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

            if (dumpLevel)
            {
                // gAcrMaxCnt = checkIdx;
                gAcrMaxServiceCnt[pu] = checkIdx;
            }

            Debug_Log(cLogGc, cLogInfo, ("       Acr Upd Cnt|%d Pool|%d Max|%d Emergency|%d\n", gGcActInfo.acrUpdCnt, pu, gAcrMaxServiceCnt[pu], gGcActInfo.emergency));
            #endif
            Debug_Log(cLogGc, cLogInfo, ("\n"));

            break;
        }
        case GC_DUMP_PERF:
        {
            DUMP_GC_PERF_COUNTER();
            uint64_t overProvision, adminModeThresHold = ADMIN_MODE_THRESHOLD, floatNum;

            #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
            #if (GC_PERF_MONITOR)
            uint32_t noGCBufCnt = 0;
            uint32_t noAcrCnt   = 0;

            noGCBufCnt  = gGcPerfMon.noGCBufCnt,
            noAcrCnt    = gGcPerfMon.noAcrCnt;

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Perf mon : Gqos|%d Hqos|%d TaaBuf|%d| TaaCnt|%d| AcrJob|%d| Fio|%d Acr|%d Buf|%d P2L|%d OR|%d Raid|%d FPend|%d\n",
                    gGcPerfMon.qosGcByPassCnt, gGcPerfMon.qosHostByPassCnt, gGcPerfMon.noTaaBuf, gGcPerfMon.noTaaCnt, gGcPerfMon.noAcrJob, gGcPerfMon.noFio, noAcrCnt, noGCBufCnt, gGcPerfMon.noP2lJob, gGcPerfMon.orderFlush, gGcPerfMon.noRaidReq, gGcPerfMon.flushPendCnt));
            Debug_Log(cLogGc, cLogInfo, ("\n\n"));

            MEM_CLR(&gGcPerfMon, sizeof(GcPerfMonitor_t));

            if (dumpLevel == GC_DUMP_LEVEL_PARTIAL) break;
            #endif
            PlmtCtrl_DumpEraseInfo();

            if (dumpLevel)
            {
                gMaxDieFlushThres   = checkIdx;
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] PU Die TH|%d\n", gMaxDieFlushThres));
            }

            for (uint32_t pu = 0; pu < MAX_DIE_NUM; pu++)
            {
                Debug_Log(cLogGc, cLogInfo, ("       PU|%3X GOOD RU CNT|%d\n", pu, gCapacityMgr.pRuCnt[pu]));
            }

            Debug_Log(cLogGc, cLogInfo, ("       Cap minCnt|%d thres|%d\n", gCapacityMgr.minCnt, gErrorSruThres));

            overProvision   = (((smNandCapSize - smHostCapSize) * 100) / smHostCapSize);
            floatNum        = ((((smNandCapSize - smHostCapSize) * 1000) / smHostCapSize) % 10);

            Debug_Log(cLogCommon, cLogInfo, ("       HOST CAP|%x%x NAND CAP|%x%x ADMIN THRES|%x%x OP|%d.%d(%%)\n",
                    U64_TO_U32_H(smHostCapSize), U64_TO_U32_L(smHostCapSize),
                    U64_TO_U32_H(smNandCapSize), U64_TO_U32_L(smNandCapSize),
                    U64_TO_U32_H(adminModeThresHold), U64_TO_U32_L(adminModeThresHold),
                    (uint32_t)overProvision,
                    (uint32_t)floatNum));

            #if (SUPPORT_READ_ONLY_MODE)
            Debug_Log(cLogGc, cLogInfo, ("       NM  RU init Cnt|%d curr Cnt|%d bad Cnt|%d host Cnt|%d ava spare|%d(%%)\n", smNmInitGoodRuCnt, CURR_OP_GOOD_RU_CNT, CURR_BAD_RU_CNT, HOST_BLK_CNT, DEVICE_AVAILABLE_SPARE));
            #endif
            #elif (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
            #if (GC_PERF_MONITOR)
            if (dumpLevel >= GC_DUMP_LEVEL_PARTIAL)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Perf mon : FastB|%d McodSq|%d McodIdx|%d| TaaList|%d| TaaCnt|%d| Log|%d\n",
                        gGcPerfMon.noFastBmp, gGcPerfMon.noMcodSqCnt, gGcPerfMon.noMcodIdxCnt, gGcPerfMon.noTaaListCnt, gGcPerfMon.noTaaCnt, gGcPerfMon.noLogCnt));
                Debug_Log(cLogGc, cLogInfo, ("\n\n"));

                MEM_CLR(&gGcPerfMon, sizeof(GcPerfMonitor_t));
            }
            #endif
            #endif
            break;
        }
        #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
        case GC_DUMP_MCOD:
        {
            uint32_t mcodIdxGroup, freeBmp, useBmp, useIdx;

            for (mcodIdxGroup = 0; mcodIdxGroup < MAX_MCOD_INTERNAL_GROUP_CNT; mcodIdxGroup++)
            {
                freeBmp = gMcodFreeBmp[mcodIdxGroup];
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] MCOD GR:%d FreeBmp|%x\n", mcodIdxGroup, freeBmp));
            }

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] MCOD free count:%d activeCnt|%3d\n", gMcodFreeCnt, gMcodCnt));
            Debug_Log(cLogGc, cLogInfo, ("\n"));

            if (CountNumberOfOnesInArray(&gMcodFreeBmp[0], MAX_MCOD_INTERNAL_GROUP_CNT) != gMcodFreeCnt)
            {
                Debug_Log(cLogGc, cLogError, ("[GC  ] Error!!! Mcod ->  actal free count|%d\n", CountNumberOfOnesInArray(&gMcodFreeBmp[0], MAX_MCOD_INTERNAL_GROUP_CNT)));
            }

            if (dumpLevel == GC_DUMP_LEVEL_ALL)
            {
                for (mcodIdxGroup = 0; mcodIdxGroup < MAX_MCOD_INTERNAL_GROUP_CNT; mcodIdxGroup++)
                {
                    freeBmp = gMcodFreeBmp[mcodIdxGroup];
                    useBmp  = ~(freeBmp);

                    while (useBmp)
                    {
                        useIdx  = GET_FIRST_ACT_BIT_FROM_BMP(useBmp);
                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] MCOD use Idx|%3d\n", useIdx));
                        useBmp &= ~(BIT(useIdx));
                    }
                }

                for (idx = 0; idx < MAX_MCOD_REQ_LUT_CNT; idx++)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] MCOD Backup %3d: Idx|%3d AU|%2d OP|%d\n",
                                                    idx,
                                                    gMcodGcInfo[idx].b.mcodIdx,
                                                    gMcodGcInfo[idx].b.servAu,
                                                    gMcodGcInfo[idx].b.opMode));
                }

                for (idx = 0; idx < MAX_MCOD_FW_CMD_ID; idx++)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] MCOD Idx|%3d: SEQ|%x Slot(row+col)|%4x\n",
                                                    idx,
                                                    gMcodCmdInfo[idx],
                                                    gMcodCmdMap[idx]));
                }
            }
            break;
        }
        #elif (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        case GC_DUMP_BUF:  //Gc Buffer Info
        {
            Debug_Log(cLogGc, cLogInfo, ("\nDump Gc Buf Mgr :\n"));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Buffer Can Allocate->%d\n", (GC_BUF_CNT_QUICK_CHECK > 1)));
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Buffer -> free idx Cnt|%5d\n", gGcBufMgr.totalCnt));

            if (CountNumberOfOnesInArray(&gGcBufMgr.freeBmp[0], GC_IDX_GROUP_NUM) != gGcBufMgr.totalCnt)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] Error!!! Buffer ->  actal free Buf count|%d\n", CountNumberOfOnesInArray(&gGcBufMgr.freeBmp[0], GC_IDX_GROUP_NUM)));
            }

            for (idx = 0; idx < GC_IDX_GROUP_NUM; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] IDX Group:%3d free Bmp|%x\n", idx, gGcBufMgr.freeBmp[idx]));
            }

            startPu = 0;
            endPu   = MAX_DIE_NUM;

            if (dumpLevel == GC_DUMP_LEVEL_ALL)
            {
                Debug_Log(cLogGc, cLogInfo, ("\n"));
                Debug_Log(cLogGc, cLogInfo, ("\nDump Gc Buf Info :\n"));

                for (idx = 0; idx < GC_BUF_MAX_IDX; idx++)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : RD|%2d TOT|%2d acr|%d Prog-> PU|%3x  RU|0x%4x WL|%3x\n", idx,
                                                  gGcBufInfo[idx].readDoneCnt,
                                                  gGcBufInfo[idx].minWriteCnt,
                                                  gGcBufInfo[idx].acrIdx,
                                                  gGcBufInfo[idx].progPu,
                                                  gGcBufInfo[idx].destRu,
                                                  gGcBufInfo[idx].progWl));
                }
            }
            else if (dumpLevel == GC_DUMP_LEVEL_PARTIAL)
            {
                uint32_t actBmp, bufIdx;
                uint8_t  actIdx;

                for (idx = 0; idx < GC_IDX_GROUP_NUM; idx++)
                {
                    actBmp = ~(gGcBufMgr.freeBmp[idx]);
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] IDX Group:%3d Act  Bmp|%x\n", idx, actBmp));

                    while (actBmp)
                    {
                        actIdx  = GET_FIRST_ACT_BIT_FROM_BMP(actBmp);
                        bufIdx  = idx * 32 + actIdx;

                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : Activate RD|%2d TOT|%2d acr|%2d Prog-> PU|%3x  RU|0x%4x WL|%3x \n",
                                                                 bufIdx,
                                                      gGcBufInfo[bufIdx].readDoneCnt,
                                                      gGcBufInfo[bufIdx].minWriteCnt,
                                                      gGcBufInfo[bufIdx].acrIdx,
                                                      gGcBufInfo[bufIdx].progPu,
                                                      gGcBufInfo[bufIdx].destRu,
                                                      gGcBufInfo[bufIdx].progWl));
                        actBmp &= ~(BIT(actIdx));
                    }
                }
            }

            break;
        }
        case GC_DUMP_P2L_STATUS:
        {
            AcrP2lJob_t* pAcrJob = NULL;

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] P2L C|%8X S|%d C|%1d Tol|%8X SD|%d FD|%d MC|%d TaaC|%d AUX Idx|%d DCnt|%d Sts|%d index|%3d tblCnt|%d Pend|%d\n",
                                            gP2LCheck.b.count, gP2LCheck.b.step,
                                            gP2LCheck.b.check, gP2LCheck.totalCnt, gP2LCheck.b.srcDone,
                                            gP2LCheck.b.forceDone, gP2LCheck.b.mediaIssueCnt, gP2LCheck.b.taaCnt, gP2LCheck.b.auxIssueIdx,
                                            gP2LCheck.b.auxDoneCnt, gP2LCheck.b.p2lstatus, gP2LCheck.b.index,
                                            gP2LCheck.b.tblCnt, gP2LCheck.b.chkPendCnt));

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] P2L CurrBuf|%3d Next chk Buf|%3d iss Buf|%3d ErrBmp|%x DoneBmp|%x\n", gP2LCheck.b.currBufIdx, gP2LCheck.b.nextChkBufIdx, gP2LCheck.b.nextIssBufIdx, gP2LCheck.errorBmp , gP2LCheck.b.mediaDoneBmp));

            for (idx = 0; idx < ACR_OLD_INFO_MAX_POOL_CNT; idx++)
            {
                if (gAcrP2LJobInfo.msgCnt[idx])
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] P2L Pool|%2d : Cnt|%3d\n", idx, gAcrP2LJobInfo.msgCnt[idx]));
                    pAcrJob = gAcrP2LJobInfo.head[idx];

                    for (uint8_t j = 0; j < gAcrP2LJobInfo.msgCnt[idx]; j++)
                    {
                        Debug_Log(cLogGc, cLogInfo, ("[GC  ] %3d : P2L -> Serv SRU|0x%4x RIdx|%2d Bmp|%x SrcD|%d ProcD|%d\n", j, pAcrJob->servRu, pAcrJob->currReadIdx, pAcrJob->validBmp, pAcrJob->srcDone, pAcrJob->gcProcDone));

                        if (dumpLevel >= GC_DUMP_LEVEL_PARTIAL)
                        {
                            uint8_t z = 0, maxServCnt;

                            if (dumpLevel == GC_DUMP_LEVEL_PARTIAL)
                            {
                                z           = pAcrJob->currReadIdx;
                                maxServCnt  = z + CountNumberOfOnes(pAcrJob->validBmp);
                            }
                            else
                            {
                                z           = 0;
                                maxServCnt  = ACR_MAX_AU_CNT_PER_OLD_CMD;
                            }

                            for ( ; z < maxServCnt; z++)
                            {
                                Debug_Log(cLogGc, cLogInfo, ("[GC  ] %2d : LAA|%x NSID|%2d\n",
                                    z, pAcrJob->lbaInfo[z].laa, pAcrJob->lbaInfo[z].nsId));
                            }
                        }

                        pAcrJob = pAcrJob->next;
                    }
                }
            }
            break;
        }
        case GC_DUMP_INF_RU:
        {
            GcInfInfo_t* pInfBuf = NULL;
            uint8_t      num = 0;

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] INF BMP|%x Cnt|%d\n", gGcInfMgr.bmp, gGcInfMgr.cnt));

            if ((gGcInfMgr.cnt != GC_MAX_INF_RU_CNT) || (dumpLevel == GC_DUMP_LEVEL_ALL))
            {
                for (num = 0; num < GC_MAX_INF_RU_CNT; num++)
                {
                    pInfBuf = GC_GET_INF_PTR_FROM_IDX(num);
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRC|%4x RC|%d SRD|%d ParityDie|%3x\n", pInfBuf->srcRu, pInfBuf->readCnt, pInfBuf->srcDone, pInfBuf->parityPu));
                }
            }

            Debug_Log(cLogGc, cLogInfo, ("\n"));
            break;
        }
        case GC_DUMP_SHUTDOWN_STATUS:
        {
            startPu = SRU_PU_ID;
            endPu   = (SRU_PU_ID + 1);

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Pause|%d\n", gGcShutdownHandlePause));

            for (idx = startPu; idx < endPu; idx++)
            {
                Debug_Log(cLogGc, cLogInfo, ("[GC  ] PU|%3x ShutDownGc|%d Step|%d\n", idx, gGcStateInfo.shutdownGc, gGcShutInfo.step));

                if (gGcShutInfo.step == GC_SHUTDOWN_MOVE_EXTRA_DATA)
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Cal|%d ProcDone|%d Extra Au|%6x\n", gGcShutInfo.shutdownGc.calMoveAu, gGcShutInfo.shutdownGc.procDone, gGcShutInfo.shutdownGc.extraMoveAuCnt));
                }
                else
                {
                    Debug_Log(cLogGc, cLogInfo, ("[GC  ] Goal WL|%4x P2l WL|%d St|%d\n", gGcShutInfo.padding.goalWl, gGcShutInfo.padding.p2lWl, gGcShutInfo.padding.status));
                }

                Debug_Log(cLogGc, cLogInfo, ("\n"));
            }
            break;
        }
        case GC_DUMP_RW:
        {
            uint32_t plmtId;
            bool     activate = 0;

            Debug_Log(cLogGc, cLogInfo, ("\nGc State : \n"));

            activate = (GC_CHK_ACT() != FALSE)? TRUE : FALSE;

            Debug_Log(cLogGc, cLogInfo, ("    --------------------------------------------------------------------------\n"));
            Debug_Log(cLogGc, cLogInfo, ("    goOn|%1d Force Stop|%1d.%1d\n", gGcStateInfo.goOn, gGcStateInfo.forceStopGc, gForceStopGc));
            Debug_Log(cLogGc, cLogInfo, ("    Gc %6s\n", actStr[activate]));
            Debug_Log(cLogGc, cLogInfo, ("    Gc force trigger cnt|%d -> Curr free cnt|%d\n", GC_QOS_RU_CNT_FORCE(), PU_AVAILABLE_RU_CNT()));
            Debug_Log(cLogGc, cLogInfo, ("    Wait set Qos|%d\n", gGcStateInfo.weight.waitSetQos));
            Debug_Log(cLogGc, cLogInfo, ("    Host TH.W Cnt|%d.%d GC TH.W Cnt|%d.%d Critical|%d Err|%1d SetQoS|%1d NoRU|%1d GcByPass|%1d\n", gGcStateInfo.weight.hostThresholdCnt, gGcStateInfo.weight.hostCnt, gGcStateInfo.weight.gcThresholdCnt, gGcStateInfo.weight.gcCnt, gGcStateInfo.weight.critical
                                                , gGcStateInfo.weight.errorCase
                                                , gGcStateInfo.weight.waitSetQos, gGcStateInfo.weight.ruNotEnough, gGcStateInfo.weight.gcByPass));
            Debug_Log(cLogGc, cLogInfo, ("\n"));

            Debug_Log(cLogGc, cLogInfo, ("    SRC       : SRU|0x%4x WTaa|%d Strm|%d Inv|%d SrcD|%d Wl|%d\n",
                                        gGcStateInfo.srcRu, gGcStateInfo.waitTaa, gGcStateInfo.stream, gGcStateInfo.srcAllInValid, gGcStateInfo.srcDone, gGcStateInfo.weight.wearLeveling));
            Debug_Log(cLogGc, cLogInfo, ("    DEST      : SRU|0x%4x SelD|%d ForceClose|%d\n",
                                        gGcStateInfo.destRu, gGcStateInfo.selDestPu, gGcStateInfo.weight.forceCloseDest));
            Debug_Log(cLogGc, cLogInfo, ("    ERR ST    : ProgEr|%1d Fail RU|0x%4x WaitParityD|%1d FailChkDone|%1d P2L Restore|%1d\n", gGcStateInfo.progError, gGcErrorInfo.progFailDestRu, gGcErrorInfo.waitParityFlush, gGcErrorInfo.progChkDone, gGcErrorInfo.p2lRestore));

            #if (VPINFO_ENABLE == TRUE)
            if (dumpLevel == GC_DUMP_LEVEL_ALL)
            {
                for (uint32_t chkDie = 0; chkDie < MAX_DIE_NUM; chkDie++)
                {
                    Debug_Log(cLogGc, cLogInfo, ("    DIE|%3x : Src Vp Bmp|%4x DEST Vp Bmp|%4x\n", chkDie, gGcStateInfo.pSrcVpInfo[chkDie].bmp, gGcStateInfo.pDestVpInfo[chkDie].bmp));
                }
            }
            #endif

            if (gGcStateInfo.destRu != GC_DEFAULT_RU)
            {
                plmtId = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
                PlmtCtrl_DumpPlmtMgr(plmtId, FALSE);
            }

            Debug_Log(cLogGc, cLogInfo, ("    Job State : current job state|%6s\n", str[gGcStateInfo.fsm]));
            Debug_Log(cLogGc, cLogInfo, ("\n\n"));

            break;
        }
        #if (_CPU_FUNC_ == CPU_FUNC_BUFF_MAIN)
        case GC_DUMP_STATISTIC: // dbgc A
        {
            if (dumpLevel == 0)
            {
                gGcThres = checkIdx;
                Debug_Log(cLogGc, cLogInfo, ("    gGcThres|%d\n", gGcThres));
                break;
            }
            GC_DumpStatisticInfo();
            break;
        }
        case GC_FLUSH_TEST: // dbgc B
        {
            if ((dumpLevel != GC_DUMMY_FORCE_MULTI_WL) && (dumpLevel <= GC_DUMMY_FORCE_RU))
            {
                PlacementMgr_t* plmtMgr;
                uint32_t        plmtID;

                plmtID  = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);
                plmtMgr = &PLMTMGR(plmtID);

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x DIE|%3x WL|%4x ofst|%3d\n",
                                            plmtMgr->paaL.ru,
                                            plmtMgr->puIdx,
                                            (plmtMgr->paaL.page / gNfInfo.numProgUnit),
                                            plmtMgr->paaL.ofst));

                PlmtCtrl_ProcGcDummyFlush(dumpLevel);

                Debug_Log(cLogGc, cLogInfo, ("[GC  ] SRU|0x%4x DIE|%3x WL|%4x ofst|%3d\n",
                                            plmtMgr->paaL.ru,
                                            plmtMgr->puIdx,
                                            (plmtMgr->paaL.page / gNfInfo.numProgUnit),
                                            plmtMgr->paaL.ofst));
            }

            break;
        }
        case GC_DUMP_WLL: // dbgc C
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Dump WearLeveling Info.\n"));
            Debug_Log(cLogGc ,cLogInfo, ("[GC  ] WLL CNT|%d EC TOT.MIN.MAX.AVG|%d.%d.%d.%d\n",
                                         gGcWllSmartInfo.wllCnt,
                                         gGcWllSmartInfo.totEcCnt, gGcWllSmartInfo.minEcCnt, gGcWllSmartInfo.maxEcCnt, gGcWllSmartInfo.avgEcCnt));

            break;
        }
        #endif
        default:
        {
            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Invalid dump op|%d\n", op));
            break;
        }
        #endif
    }
}
