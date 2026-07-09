// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

//=============================================================================
//
//! @file MediaMain.c
//! @brief Source file for Media Main.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "KernelUser.h"
#include "HalCpu.h"
#include "HalIrqGic.h"
#include "SharedVarsSoc.h"
#include "Timer.h"
#include "RegPmu.h"
#include "SysInfo.h"
#include "MediaSsdMgr.h"
#include "Media.h"
#include "FirmwareConfig.h"
#include "Cache.h"
#include "TSB_RRT.h"
#include "Fcl.h"
#include "FclMgr.h"
#include "FclLibDsm.h"
#include "FclFio.h"
#include "Fio.h"
#include "CharIo.h"

#if (LOADER  == DISABLE)
#include "SyncAck.h"
#include "MediaIpc.h"
#include "MediaProcessorIpc.h"
#include "IdlePowerDown.h"

#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif

#if (MEDIA_DRR_ENABLE)
#include "DRR.h"
#endif

#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogRecord.h"
#endif
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
#include "Raid.h"
#endif

#if (MEDIA_READRETRY == TRUE)
#include "ReadRetry.h"
#endif

#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "TraceLogRecord.h"
#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
#include "FtlCommon.h"
#endif
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
const uint32_t gAuFmtSize[5] =
{   (CACHE_DEFAULT_SIZE),

    #if (METADATA_FUNC_SUPPORT == TRUE)
    (CACHE_DEFAULT_SIZE + META_SIZE_64B),
    #endif

    (CACHE_DEFAULT_SIZE),

    #if (METADATA_FUNC_SUPPORT == TRUE)
    (CACHE_DEFAULT_SIZE + META_SIZE_8B),
    (CACHE_DEFAULT_SIZE + META_SIZE_64B)
    #endif
};

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define DEBUG_NVME                              (false)
#define MED_CHECK_BUF_CSS(C) (gCheckBufCssBmp & BIT(C))
#define MED_CHECK_LUT_CSS(C) (gCheckLutCssBmp & BIT(C))
MEDIA_PERF_GLOBAL_VARIABLE
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static inline uint32_t  Media_CheckDsmSqSize(uint32_t opCode);
static inline void      Media_CompleteReq(void);
static inline void      Media_CheckCoreIdle(void);
static inline void      Media_ServiceLoop(void);
static inline void      MediaIssueAuxQueue(FclCmd_t *pFclCmd, FioJob_t *pJob);
static inline void      Media_InternalPollingReq(void);
static inline void      Media_InternalIpcSq(void);
static inline void      Media_InternalIpcCq(void);
static        void      ReadCmdCallback(FclCmd_t *pFclCmd);
static        void      WriteCmdCallback(FclCmd_t *pFclCmd);
static        void      EraseCmdCallback(FclCmd_t *pFclCmd);
static        void      MediaInitPuMgr(void);
              Error_t   Media_IssueJob(FioJob_t *pJob);
              void      Media_ManualOneTimeInit(void);

#if (CO_SUPPORT_SRS_KIOXIA_VUC)
void Media_ServiceLoopSRS(void);
#endif

#if (NAND_TEMPERATURE_DETECT == TRUE)
static void Media_UpdateNandTemperature(FioJob_t *pJob);
#endif

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
static inline uint32_t Media_GetFclStartRaidId(uint32_t raidGroup);
#endif

#if (NPD_FEATURE_ENABLE)
static void Media_ProcessNpdJob(void);
#endif

#if (XOR_CQ_ENABLE_CPU == TRUE)
static void Media_ProcXorCmplt(void);
#endif

#if (CHK_FW_TYPE(FW_MAF))
void MFG_OneTimeInit(void);
#endif

#if (PLP_SERVICE_TEST)
static void Media_PlpPollingReq(void);
#endif

#if (MEDIA_DRR_ENABLE == TRUE)
static bool Media_CheckDrrDomain(void);
static bool Media_CheckDrrQueue(void);
#endif

#if (MEDIA_DRR_ENABLE == FALSE)
ATTR_ALWAYS_INLINE Error_t Scheduler_IssueJob(FioJob_t *pJob);
#endif

#if (NAND_TEMPERATURE_DETECT)
static void Media_NandTemperatureDetect(void);
#endif

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
static void Media_ClearDDR(void);
#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static Paa_t gFastPaaBuf[FIO_MAX_PAA_PER_REQ];

Fcl_t       gFcl;
uint16_t    gFclCmdUsedCnt;
uint8_t     gActiveDie[FW_MAX_SUPPORTED_DIES];
uint32_t    gIdleCount;
bool        gIdleFlag;
uint32_t    gCmdShiftRd = 0;
uint32_t    gCheckBufCssBmp = 0;
uint32_t    gCheckLutCssBmp = 0;
uint32_t    gMediaNoIpccCnt = 0;
uint32_t    gMediaInterIpcCnt = 0;

#if (MEDIA_DRR_ENABLE == FALSE)
JobScheduler_t* gJobScheduler;
#endif

#if (XOR_DBGMODE == TRUE)
uint64_t   *gXorTestAddr0;
uint64_t   *gXorTestAddr1;
#endif
uint64_t   *gXorCopyTest;
uint64_t   *gXorCopyTestOutput;

#if (MEDIA_SUSPEND_DBG == ENABLE)
uint32_t    gRdCnt[FW_MAX_SUPPORTED_CHANNELS][2];
uint8_t     gSuspendCnt[FW_MAX_SUPPORTED_CHANNELS][2];
#endif

///< Global data used for performance measurement
MediaPerfData_t *gMediaWritePerfData = NULL;
MediaPerfData_t *gMediaReadPerfData = NULL;

MediaPerfCounter_t *gpMediaPerPerfCounter;

MediaAbortMgr_t gMediaAbortMgr;
NvmeSsd_t* gSsdTable;
NfInfo_t   gNfInfo;
uint8_t    gNandCap;

#if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
//uint32_t   gOpenRow[FW_MAX_SUPPORTED_DIES * FW_MAX_SUPPORTED_PLANES];
IDS_CLU_SHARED_DATA uint32_t *gOpenRow;
#endif

#if (LOADER == DISABLE)
ruMgrPuRuNode_t*        gRuNode      = NULL;
ruMgrSruNode_t*         gSRuNodeBuff = NULL;
parallelUintMgr_t*      gPuMgr       = NULL;
MediaNandAnalysisInfo_t *gNandAnalysis;
#endif

#if (MEDIA_TRACK_JOB_TIME)
MediaTime_t*            gMediaTime;
#endif

#if (NAND_TEMPERATURE_DETECT)
// Nand Temperature
uint8_t gNandTemperatureTbl[32];
NandTemperatureInfo_t gNandTemperatureInfo;
uint16_t gTempDieLimit;
#endif

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Media side initialization

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Media_ManualOneTimeInit(void)
{
    Debug_Log(cLogMedia, cLogInfo, ("[MEDI] Manual OneTimeInit\n"));
    gFclCmdUsedCnt = 0;
    MEM_CLR(&gActiveDie, sizeof(uint8_t) * FW_MAX_SUPPORTED_DIES);
#if (MEDIA_SUSPEND_DBG == ENABLE)
    MEM_CLR(&gSuspendCnt, sizeof(uint8_t) * FW_MAX_SUPPORTED_CHANNELS * 2);
    MEM_CLR(&gRdCnt, sizeof(uint32_t) * FW_MAX_SUPPORTED_CHANNELS * 2);
#endif

#if (LOADER == ENABLE)

    // TODO LOADER FW initial

    MEM_COPY((void *)&gNfInfo, (void *)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));
    gSsdTable = smSSDTable.pHostSsd;

    Fio_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaFIO);

    #if (MEDIA_READRETRY == TRUE)
    AplReadRetry_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaRdRetry);
    #endif

    // LOADER FW initial Done

#else

    // TODO MAIN FW initial

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    smMediaInitFlag = 0;
    #endif

    // Sync Update NfInfo_t
    MEM_COPY((void *)&gNfInfo, (void *)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));

    bool pTimeout = FALSE;
    Mrvl_WaitUntil(((smCoreInitBMP[CPU_FUNC_HOST_MAIN] & BIT(cInitBmpHostCache)) == BIT(cInitBmpHostCache)), 1000 * 1000 * 10, &pTimeout);
    if (pTimeout)
    {
        D_PRINTF("ERRRRRRRRRRRRRRR##########\n");
        ASSERT(0);
    }

    #if (MEDIA_TRACK_JOB_TIME)
    gMediaTime = (MediaTime_t*)MEM_AllocDtcm(sizeof(MediaTime_t) * FIO_MAX_JOB_NUM, 4);
    MEM_CLR(gMediaTime , sizeof(MediaTime_t)      * FIO_MAX_JOB_NUM);
    #endif

    #if 1 // Need to check
    // Sync SSD Table Start Addr
    // SYNC_GET_DATA(cSyncItemSsdIdx, (void*)&gSsdTable);
    gSsdTable = smSSDTable.pHostSsd;
    #endif

    #if (MEDIA_DRR_ENABLE)
    Drr_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaDRR);
    #endif

    Fio_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaFIO);

    #if (MEDIA_READRETRY == TRUE)
    AplReadRetry_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaRdRetry);
    #endif


    #if (XOR_CQ_ENABLE_CPU == TRUE)
    Xor_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaXOR);
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    Media_ClearDDR();
    MEDIA_ACK_LUT();
    #endif

    #if (MEDIA_OPENROW_ENABLE == TRUE) && (LOADER == DISABLE)
        // MEM_SET(gOpenRow, BYTE_MASK, sizeof(gOpenRow));
        #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
        // gOpenRow  = MEM_AllocSids((sizeof(uint32_t) * FW_MAX_SUPPORTED_DIES * FW_MAX_SUPPORTED_PLANES), 4);
        gOpenRow  = MEM_AllocDtcm((sizeof(uint32_t) * FW_MAX_SUPPORTED_DIES * FW_MAX_SUPPORTED_PLANES), 4);
        MEM_SET(&gOpenRow[0], BYTE_MASK, (sizeof(uint32_t) * FW_MAX_SUPPORTED_DIES * FW_MAX_SUPPORTED_PLANES));
        #endif
    #endif

    #if (NPD_FEATURE_ENABLE)
    Npd_OneTimeInit();
    SET_INIT_BMP(cInitBmpMediaNpd);
    #endif

    #if (MEDIA_DRR_ENABLE == FALSE)
    {
        uint32_t dieCnt = SCHEDULER_MAX_CNT;

        gJobScheduler = (JobScheduler_t*)MEM_AllocDtcm(sizeof(JobScheduler_t) * dieCnt, 32);
        MEM_CLR(gJobScheduler,  sizeof(JobScheduler_t) * dieCnt);
    }
    #endif

    #if (XOR_DBGMODE == TRUE) // For media RW flow testing.
    uint32_t size = 0;
    size = 64 * 1024 * 1024;
    gXorTestAddr0 = (uint64_t *)DDR_AllocBuffer("XorTestAddr0", size, 8);
    gXorTestAddr1 = (uint64_t *)DDR_AllocBuffer("XorTestAddr1", size, 8);
    MEM_CLR(gXorTestAddr0, ALIGN_CEIL(size, 8));
    MEM_CLR(gXorTestAddr1, ALIGN_CEIL(size, 8));
    D_PRINTF("[BE%d ] ADDR0|%x ADDR1|%x size|%x(B)\n", HalCpu_GetCoreId(), gXorTestAddr0, gXorTestAddr1, size);
    #endif
    gXorCopyTest = (uint64_t *)DDR_AllocBuffer("XorCopyTestAddr", 256, 8);
    gXorCopyTestOutput = (uint64_t *)DDR_AllocBuffer("gXorCopyTestOutput", 256, 8);

    gIdleCount = 0;
    gIdleFlag = TRUE;
    gCheckBufCssBmp = BIT(BUFF2BE_P2LWRITE);
    gCheckLutCssBmp = BIT(BE_REQ_SI) | BIT (BE_REQ_SSLOG) | BIT(BE_REQ_RAID);
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    gCheckBufCssBmp |= BIT(BUFF2BE_PARITYWRITE);
    #endif

    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogRecord_OneTimeInit();
    #endif

    // MAIN FW initial Done
#endif

    Debug_Log(cLogMedia, cLogInfo, ("Media Initial Done\n"));
}

//-----------------------------------------------------------------------------
/**
    Media -Build pFclCmd->pMediaCtx->u.l2p

    @param[in]    pJob, pFclCmd

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void MediaPaaToCtx(Paa_t paa, L2pFormat_t* pL2pAddr) // SLC, FIO_F_NANDDBG
{
    pL2pAddr->fields.offset = 0;
    pL2pAddr->fields.page   = paa.b.page;
    pL2pAddr->fields.plane  = paa.b.plane;
    pL2pAddr->fields.block  = paa.b.block;
    pL2pAddr->fields.channel= paa.b.ch;
    pL2pAddr->fields.ce     = paa.b.ce;
    pL2pAddr->fields.lun    = paa.b.lun;

    #if 0
        D_PRINTF("PaaToCtx[%2d.%d.%d.%d.%4X.%3X.%d]\n"
        , pL2pAddr->fields.channel
        , pL2pAddr->fields.ce
        , pL2pAddr->fields.lun
        , pL2pAddr->fields.plane
        , pL2pAddr->fields.block
        , pL2pAddr->fields.page
        , pL2pAddr->fields.offset);
    #endif
}

static inline void MediaJobToCtx(FioJob_t* pJob, L2pFormat_t* pL2pAddr) // write, erase
{
    uint32_t die = pJob->reqHdr.die;

    pL2pAddr->fields.page     = pJob->sq.paaL.page;
    pL2pAddr->fields.block    = pJob->sq.paaL.ru;
    pL2pAddr->fields.channel  = DIE_TO_CH(die);
    pL2pAddr->fields.ce       = DIE_TO_CE(die);
    pL2pAddr->fields.lun      = DIE_TO_LN(die);
    pL2pAddr->fields.plane    = FFS(pJob->sq.plBmp);    // Single plane get operate bit, Multi plane don't care
    pL2pAddr->fields.plBmp    = pJob->sq.plBmp;         // 8T/16T don't care
}

ATTR_ALWAYS_INLINE void MediaReadJobToCtx(uint32_t die, uint32_t paaAddr, L2pFormat_t* pL2pAddr) // read
{
    pL2pAddr->fields.offset  = (M_PAA_TO_FRAG(paaAddr));
    pL2pAddr->fields.plane   = (M_PAA_TO_PLANE(paaAddr));
    pL2pAddr->fields.block   = (M_PAA_TO_BLOCK(paaAddr));
    // pL2pAddr->fields.page    = (M_PAA_TO_WL(paaAddr) * NAND_SUBPAGES_PER_WL + M_PAA_TO_SUBPAGES(paaAddr));
    pL2pAddr->fields.page    = (((M_PAA_TO_WL(paaAddr) << 1) + M_PAA_TO_WL(paaAddr)) + M_PAA_TO_SUBPAGES(paaAddr));

    pL2pAddr->fields.channel = (DIE_TO_CH(die));
    pL2pAddr->fields.ce      = (DIE_TO_CE(die));
    pL2pAddr->fields.lun     = (DIE_TO_LN(die));

    //D_PRINTF("[RM] CH.CE.LN|%4X.%3X.%1X PL.BL.PA.FR|%2X.%5X.%5X.%2X\n", pL2pAddr->fields.channel, pL2pAddr->fields.ce, pL2pAddr->fields.lun, pL2pAddr->fields.plane, pL2pAddr->fields.block, pL2pAddr->fields.page, pL2pAddr->fields.offset);
}

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
//-----------------------------------------------------------------------------
/**
    @brief Media according to pJob raidGroup to get FCL startRaidId

    @param raidGroup
    @return uint32_t
**/
//-----------------------------------------------------------------------------
static inline uint32_t Media_GetFclStartRaidId(uint32_t raidGroup)
{
    uint32_t startRaidId;

    if (raidGroup < RAID_REQ_NUM_TLC)
    {
        // startRaidId = raidGroup * NAND_SUBPAGES_PER_WL * NAND_AUS_PER_PAGE * NAND_PLANES;
        startRaidId = (((raidGroup << 1) + raidGroup) << NAND_AUS_PER_PAGE_BITS) << NAND_PLANES_BITS;
    }
    else if (raidGroup < (RAID_REQ_NUM_TLC + RAID_REQ_NUM_SLC))
    {
        // startRaidId = RAID_SLC_FCL_START_RAIDID + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_AUS_PER_PAGE * NAND_PLANES);
        startRaidId = RAID_SLC_FCL_START_RAIDID + (((raidGroup - RAID_REQ_NUM_TLC) << NAND_AUS_PER_PAGE_BITS) << NAND_PLANES_BITS);
    }
    else
    {
        ASSERT(0);
    }

    return startRaidId;
}
#endif

//-----------------------------------------------------------------------------
/**
    Build Buffer for pFclCmd

     @param[in]    pFclCmd    FCL command pointer

     @return     None
**/
//-----------------------------------------------------------------------------
static inline void MediaBuildBuffer(FioJob_t* pJob, FclCmd_t* pFclCmd)
{
    uint64_t bufferAddr = NULL;

    bufferAddr = pJob->sq.bufAddr << 2;

    Fcl_FillBufferPendingList(bufferAddr, pFclCmd->pMediaCtx->auCount, pFclCmd);

    pFclCmd->pMediaCtx->pBuffer = (uint32_t*)&gFcl.buffList[pFclCmd->pMediaCtx->ioOpCode].startAddrBufferList;
}

#if (LOADER == DISABLE)
//-----------------------------------------------------------------------------
/**
    Media -Init Pu Manager

    @param[in]    pJob

    @return none
**/
//-----------------------------------------------------------------------------
static void MediaInitPuMgr(void)
{
    gRuNode                     = (ruMgrPuRuNode_t*)smRuNode;
    gSRuNodeBuff                = (ruMgrSruNode_t*)smSRuNodeBuff;
    gPuMgr                      = (parallelUintMgr_t*)smPuMgr;
    Debug_Log(cLogMedia, cLogInfo, ("[MEDA] gPuMgr Init Complete!! gPuMgr|%X \n",gPuMgr));
}
#endif

#if (NAND_TEMPERATURE_DETECT == TRUE)
//-----------------------------------------------------------------------------
/**
    Media -Buid Job to Read Nand Temperature

    @param[in]    pJob

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE static void Media_NandTemperatureDetect (void)
{
    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE] > 0)
    {
        if(gNandTemperatureInfo.currentDie < gTempDieLimit)  /// gNfInfo.numDie
        {
            FioJob_t *pJob = NULL;

            pJob = Fio_PopJob(FIO_JOB_POOL_NPD_FREE);
            ASSERT(pJob != NULL);
            FIO_JobInit(pJob);

            // CPU ID MEDA_CORE_ID
            pJob->reqHdr.cpuId        = MEDA_CORE_ID;
            pJob->reqHdr.op           = cReqMediaReadNandTemperature;
            pJob->reqHdr.die          = gNandTemperatureInfo.currentDie; /// MEDA_NUMBER
            pJob->sq.paaCnt           = 1;
            pJob->reqHdr.auFmt        = 0;
            pJob->reqHdr.readFlowCtrl = cXferFwll;
            pJob->sq.flag            |= FIO_F_NO_RR;
            pJob->sq.cmdIdx           = 0;
            pJob->sq.sAu              = 0;
            pJob->reqHdr.sqId         = 0;
            pJob->sq.paaAddr          = 0;
            gNandTemperatureInfo.issueCnt++;

            Debug_Log(cLogCommon, cLogDebug,("///>Media_NandTemperatureDetect<///\n"));

            #if (MEDIA_DRR_ENABLE)
            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            else if (Drr_JobClassify(pJob))
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #else
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            #endif

            gNandTemperatureInfo.currentDie += BE_CPU_NUM;
            if (gNandTemperatureInfo.currentDie >= gTempDieLimit) /// gNfInfo.numDie
            {
                smNandTemperatureIssueFlag = 0;
                gNandTemperatureInfo.currentDie = MEDA_NUMBER;

            }
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Media -Build Read NAND request

    @param[in]    pJob, pFclCmd

    @return none
**/
//-----------------------------------------------------------------------------
static inline void MediaBuildReadReq(FioJob_t* pJob, FclCmd_t* pFclCmd)
{
    uint32_t flag     = pJob->sq.flag;
    uint32_t opCode   = pJob->reqHdr.op;
    uint32_t flowCtrl = pJob->reqHdr.readFlowCtrl;
    uint32_t xlcMode  = (flag & FIO_F_SLC) ? cSlcMode : cNonSlcMode;

    pFclCmd->jobIdx           = (uint32_t)pJob;
    pFclCmd->pCmpHandler      = (void *)ReadCmdCallback;
    pFclCmd->pMediaCtx->dw[1] = FCL_CMD_MEDIA_CTX_DW1(cIoRead, pJob->sq.cmdIdx, pJob->reqHdr.auFmt, cMMHAuxDrop, xlcMode, 1, 0);
    pFclCmd->pMediaCtx->dw[2] = FCL_CMD_MEDIA_CTX_DW2(((pJob->sq.paaAddr == DWORD_MASK) ? 1 : 0), flowCtrl, pJob->sq.paaCnt, ((flowCtrl == cXferFwll) ? 0 : pJob->sq.sAu), ((flowCtrl == cXferFwll) ? 1 : 0));

    if ((flag & FIO_F_AUX) && (gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize != 0))
    {
        #if (RR_TLC_FSB == TRUE)
        if ((flowCtrl == cXferFwll) && (opCode == cReqMediaHSBReadRetry || opCode == cReqMediaFSBReadRetry))
        #else
        if ((flowCtrl == cXferFwll) && (opCode == cReqMediaHSBReadRetry))
        #endif
        {
            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
        }
        else
        {
            pFclCmd->pMediaCtx->MMH = cMMHAuxQueue;
        }
    }

    if (flag & FIO_F_ECCSCAN)
    {
        pFclCmd->pMediaCtx->dbugMode = DBG_MODE_ECC_SCAN;
        pFclCmd->pMediaCtx->notiQueueEnable = 1;
    }

    if (flag & FIO_F_MUTE)
    {
        pFclCmd->pMediaCtx->debugPrintDisable = 1;
    }

    #if (0)// TODO: skip retry
    pJob->sq.flag |= FIO_F_NO_RR;
    #endif

    #if (0)// TODO: Un-mute all command
    pJob->sq.flag &= ~FIO_F_MUTE;
    pFclCmd->pMediaCtx->debugPrintDisable = 0;
    #endif

    #if (MEDIA_SUSPEND == ENABLE)
    pFclCmd->attributes.bits.suspendEnable = (flag & FIO_F_SUSPEND_ENABLE) ? TRUE : FALSE;
    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (opCode == cReqMediaRead) pFclCmd->pMediaCtx->notiQueueEnable = 1;
    #endif
    #endif

    switch (opCode)
    {
        case cReqMediaRead:
        {
            pFclCmd->nandOp = (flowCtrl == cXferFwll) ? cSpFWLLTLCRead : cSpHWLLTLCRead;
            #if (NPD_FEATURE_READ_DISTURB_ENABLE)
            if ((pJob->sq.paaAddr != DWORD_MASK) && (Npd_ReadDisturbUpdateRdCntTable(pJob->reqHdr.die, M_PAA_TO_BLOCK(pJob->sq.paaAddr), M_PAA_TO_WL(pJob->sq.paaAddr))))
            {
                pJob->sq.flag |= FIO_F_RF_READ_DISTURB;
                pJob->reqHdr.refreshType = cNpdRfType_ReadDisturbLimit; // Read count limit set 1(low)
            }
            #endif
            break;
        }
        case cReqMediaReadSlc:
        {
            pFclCmd->nandOp = cSpSLCRead;
            pJob->sq.flag |= FIO_F_SLC;
            xlcMode = pFclCmd->pMediaCtx->xlcMode = cSlcMode;
            break;
        }
        #if (MEDIA_READRETRY == TRUE)
        case cReqMediaReadRetry:
        case cReqMediaReadRetryVthTrack:
        {
            pFclCmd->nandOp = cReadRetryAu;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage; /// pRRInfo->scanPaaSIdx[FIO_MAX_JOB_NUM]///
            break;
        }
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        case cReqMediaRaidRetry:
        {
            pFclCmd->nandOp = cReadRetryAu;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage; /// pRRInfo->scanPaaSIdx[FIO_MAX_JOB_NUM]///

            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
            pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, cDsmDescRaidXorXfer, Media_GetFclStartRaidId(pJob->sq.raidGroup));
            Debug_Log(cLogMedia, cLogDebug, ("[MEDIA] Raid Read Recovery-XOR retry raid cmd|%x id|%x\n", pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            break;
        }
        #endif
        #if (RR_VTH_TRACK == TRUE)
        case cReqMediaReadRetrySSR:
        case cReqMediaReadRetrySSR_F:
        {
            pFclCmd->nandOp = cReadRetrySSR;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[0].rr.voltage; ///gVTInfo[FIO_MAX_JOB_NUM].errPaa///reduce ddr:vth[gVTInfo[pJob->pRRData->VTInfofid].errPaa.fields.plane]
            break;
        }
        case cReqMediaReadRetryVthShift:
        {
            pFclCmd->nandOp = cReadRetryVthShift;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[0].rr.voltage; ///gVTInfo[FIO_MAX_JOB_NUM].errPaa///reduce ddr:vth[gVTInfo[pJob->pRRData->VTInfofid].errPaa.fields.plane]
            break;
        }
        #endif
        #if (RR_SOFT_DECODE == TRUE)
        case cReqMediaHSBReadRetry:
        {
            pFclCmd->nandOp = cHSBRead;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage;
            break;
        }
        #if (RR_TLC_FSB == TRUE)
        case cReqMediaFSBReadRetry:
        {
            pFclCmd->nandOp = cFSBRead;
            pFclCmd->pMediaCtx->retryCnt = pJob->pRRData->vth[pRRInfo->scanPaaSIdx[pJob->fid]].rr.voltage;
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
            if (pRRInfo->rrFlag[pJob->fid] & RR_F_XOR_RETRY)
            {
                pFclCmd->pMediaCtx->MMH = cMMHLinkList;
                pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, cDsmDescRaidXorXfer, Media_GetFclStartRaidId(pJob->sq.raidGroup));
                Debug_Log(cLogMedia, cLogDebug, ("[MEDIA] Raid Read Recovery-XOR FSB raid cmd|%x id|%x\n", pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            }
            #endif
            break;
        }
        #endif //#if (RR_TLC_FSB == TRUE)
        #endif //#if (RR_SOFT_DECODE == TRUE)
        #endif //#if (MEDIA_READRETRY == TRUE)
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        case cReqMediaRaidXOR:
        {
            pFclCmd->nandOp = (flag & FIO_F_SLC) ? cSpSLCRead : cSpFWLLTLCRead;
            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
            pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, cDsmDescRaidXorXfer, Media_GetFclStartRaidId(pJob->sq.raidGroup));
            Debug_Log(cLogMedia, cLogDebug, ("[MEDIA] Raid Read Recovery-XOR raid Group|%x cmd|%x id|%x\n", pJob->sq.raidGroup, pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            break;
        }
        case cReqMediaRaidDataOut:
        {
            pFclCmd->nandOp = (flowCtrl == cXferFwll) ? ((flag & FIO_F_SLC) ? cSpSLCRead : cSpFWLLTLCRead) : cSpHWLLTLCRead;
            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
            pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, cDsmDescRaidParityOutWithRelease, Media_GetFclStartRaidId(pJob->sq.raidGroup));
            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) && (PLP_SERVICE_TEST) /* OneBinOK */
            if ((pJob->reqHdr.cpuId == CPU_FUNC_LUT_MAIN  && pJob->sq.css == BE_REQ_POR_RAID && pJob->sq.cmdIdx == BE_REQ_POR_RAID) || \
                (pJob->reqHdr.cpuId == CPU_FUNC_BUFF_MAIN && pJob->sq.css == BUFF2BE_PLP))
            {
                Paa_t paa;
                paa.all = pJob->sq.paaAddr;
                pFclCmd->pMediaCtx->raidInfo.startRaidId += ((paa.b.page * NAND_PLANES) + paa.b.plane) * NAND_AUS_PER_PAGE;
                Debug_Log(cLogSpor, cLogDebug, ("RG|%x PL|%x Id|%d\n", pJob->sq.raidGroup, paa.b.plane, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            }
            #endif
            Debug_Log(cLogMedia, cLogDebug, ("[MEDIA] Raid Read Recovery-Parity out raid Group|%x cmd|%x id|%x\n", pJob->sq.raidGroup, pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            // break;
            return;
        }
        case cReqMediaRaidRelease:
        {
            pFclCmd->nandOp = cSpFWLLTLCRead;
            pFclCmd->pMediaCtx->ssdResourceLink = 0;
            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
            pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, cDsmDescRaidParityRelease, Media_GetFclStartRaidId(pJob->sq.raidGroup));
            Debug_Log(cLogMedia, cLogDebug, ("[MEDIA] Raid Read Recovery-Parity release raid Group|%x cmd|%x id|%x\n", pJob->sq.raidGroup, pFclCmd->pMediaCtx->raidInfo.raidCmd, pFclCmd->pMediaCtx->raidInfo.startRaidId));
            return;
            // break;
        }
        #endif
        #if (NPD_FEATURE_TOUCH_READ_ENABLE)
        case cReqMediaNpdTouchRead:
        {
            pFclCmd->nandOp = cSpSlcTouchRead;
            pFclCmd->pMediaCtx->ssdResourceLink = 0;
            break;
        }
        #endif
        #if (NAND_TEMPERATURE_DETECT == TRUE)
        case cReqMediaReadNandTemperature:
        {
            pFclCmd->nandOp = cTemperatureRead;
            pFclCmd->pMediaCtx->ssdResourceLink = 0;
            Debug_Log(cLogMedia, cLogDebug, ("MediaBuildReadReq \n"));
            break;
        }
        #endif
        default:
        {
            pFclCmd->nandOp = cSpFWLLTLCRead;
            break;
        }
    }

    if ((xlcMode == cNonSlcMode) && !(flag & FIO_F_NANDDBG))
    {
        MediaReadJobToCtx(pJob->reqHdr.die, pJob->sq.paaAddr, &pFclCmd->pMediaCtx->u.l2p);
    }
    else
    {
        // MEM_COPY((uint32_t*)(&gFastPaaBuf[0]), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t) * pJob->sq.paaCnt / 4);
        // MediaPaaToCtx(gFastPaaBuf[0], &pFclCmd->pMediaCtx->u.l2p);
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        MediaPaaToCtx(paa, &pFclCmd->pMediaCtx->u.l2p);
    }

    if (pJob->sq.paaAddr != DWORD_MASK)
    {
        if ((pFclCmd->pMediaCtx->u.l2p.fields.channel >= gNfInfo.numCh) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.ce >= gNfInfo.numCe) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.lun >= gNfInfo.numLun) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.plane >= NAND_PLANES) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.block >= NAND_BLOCKS_PER_PLANE) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.page >= NAND_PAGES_PER_BLOCK) ||
            (pFclCmd->pMediaCtx->u.l2p.fields.offset >= NAND_AUS_PER_PAGE))
        {
            D_PRINTF("MediaReadReq Invalid Cpu S.D[%d.%d] Fid|%d Tid|%4x OP[%d.%d] Paa[%x.%x][%2d.%d.%d.%d.%4X.%3X.%d] AU[%d.%d.%d] CSS|%d FC|%d\n",
                     pJob->reqHdr.cpuId,
                     HalCpu_GetCoreId(),
                     pJob->fid, pFclCmd->attributes.bits.trackId,
                     pJob->reqHdr.op, pFclCmd->nandOp,
                     pJob->reqHdr.die, pJob->sq.paaAddr,
                     pFclCmd->pMediaCtx->u.l2p.fields.channel,
                     pFclCmd->pMediaCtx->u.l2p.fields.ce,
                     pFclCmd->pMediaCtx->u.l2p.fields.lun,
                     pFclCmd->pMediaCtx->u.l2p.fields.plane,
                     pFclCmd->pMediaCtx->u.l2p.fields.block,
                     pFclCmd->pMediaCtx->u.l2p.fields.page,
                     pFclCmd->pMediaCtx->u.l2p.fields.offset,
                     pFclCmd->pMediaCtx->auIdx,
                     pFclCmd->pMediaCtx->auCount,
                     pJob->sq.sAu,
                     pJob->sq.css,
                     pJob->reqHdr.readFlowCtrl);

            #if (MEDIA_TRACELOG)
            Media_TraceLog_Invalid_Parameter(pJob);
            #endif

            #if (MEDIA_BYPASS_ASSERT == TRUE)
            pJob->error = cIoStateInvalid;
            pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            #else
            ASSERT(0);
            #endif
        }
    }
    #if 0
    D_PRINTF("[MEDI] [R] Req [%2d.%d.%d.%d.%4X.%3X.%d] cid|%d xlc|%d ZL|%d flowCtrl|%d NumPL|%d SSD.Cnt|%d.%d\n"
        , pFclCmd->pMediaCtx->u.l2p.fields.channel
        , pFclCmd->pMediaCtx->u.l2p.fields.ce
        , pFclCmd->pMediaCtx->u.l2p.fields.lun
        , pFclCmd->pMediaCtx->u.l2p.fields.plane
        , pFclCmd->pMediaCtx->u.l2p.fields.block
        , pFclCmd->pMediaCtx->u.l2p.fields.page
        , pFclCmd->pMediaCtx->u.l2p.fields.offset
        , pFclCmd->index
        , pFclCmd->pMediaCtx->xlcMode
        , pFclCmd->pMediaCtx->zlCmd
        , pFclCmd->pMediaCtx->flowCtrl
        , pFclCmd->pMediaCtx->planeCount
        , pFclCmd->pMediaCtx->cacheIdx);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Media -Build Write NAND request

    @param[in]    pJob, pFclCmd

    @return none
**/
//-----------------------------------------------------------------------------
static inline void MediaBuildWriteReq(FioJob_t* pJob, FclCmd_t* pFclCmd)
{
    uint32_t opCode = pJob->reqHdr.op;
    uint32_t planeCnt = 0;
    uint32_t xlcMode = (opCode == cReqMediaWriteSlc) ? cSlcMode : cNonSlcMode;

    pFclCmd->pMediaCtx->dw[1] = FCL_CMD_MEDIA_CTX_DW1(cIoWrite, 0, pJob->reqHdr.auFmt, cMMHAuxQueue, xlcMode, 0, 0);
    pFclCmd->jobIdx           = (uint32_t)pJob;
    pFclCmd->pCmpHandler      = (void *)WriteCmdCallback;

    // if Au FMT has Aux Data
    if (gFcl.flcEcuAuFmtInfo[pFclCmd->pMediaCtx->dataFormat].mediaMetadataSize != 0)
    {
        pFclCmd->pMediaCtx->MMH = cMMHAuxQueue;
    }
    else
    {
        pFclCmd->pMediaCtx->MMH = cMMHAuxDrop;
    }

    #if (LOADER == DISABLE && MEDIA_SUSPEND)
    pFclCmd->attributes.bits.suspendEnable = (opCode != cReqMediaWriteSlc) ? TRUE : FALSE;
    #if (MEDIA_SUSPEND_DBG == ENABLE)
    pFclCmd->pMediaCtx->notiQueueEnable = 1;
    #endif
    #endif

    if (pJob->sq.flag & FIO_F_MUTE)
    {
        pFclCmd->pMediaCtx->debugPrintDisable = 1;
    }

    if (xlcMode == cNonSlcMode)
    {
        #if ((MEDIA_READRETRY == TRUE) && ((RR_SOFT_DECODE == TRUE)) && (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED))
        if (opCode == cReqMediaRaidRestore)
        {
            pFclCmd->nandOp = cWriteXorAu;
            pFclCmd->pMediaCtx->planeCount = 1;
            pFclCmd->pMediaCtx->auCount = pJob->sq.paaCnt;
            pFclCmd->pMediaCtx->u.l2p.fields.offset = pJob->sq.paaL.ofst;
            MediaJobToCtx(pJob, &pFclCmd->pMediaCtx->u.l2p);
        }
        else
        #endif
        {
            planeCnt = pFclCmd->pMediaCtx->planeCount = pJob->sq.plCnt;

            // pFclCmd->pMediaCtx->auCount = planeCnt * NAND_SUBPAGES_PER_WL * NAND_AUS_PER_PAGE;
            pFclCmd->pMediaCtx->auCount = ((planeCnt << 1) + planeCnt) << NAND_AUS_PER_PAGE_BITS;
            pFclCmd->nandOp = (planeCnt == 1) ? cSpTlcWrite : cMpTlcWrite;

            if (pJob->sq.flag & FIO_F_NANDDBG)
            {
                MEM_COPY((uint32_t*)(&gFastPaaBuf[0]), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t) * pJob->sq.paaCnt / 4);
                MediaPaaToCtx(gFastPaaBuf[0], &pFclCmd->pMediaCtx->u.l2p);
            }
            else
            {
                MediaJobToCtx(pJob, &pFclCmd->pMediaCtx->u.l2p);
            }
        }
    }
    else
    {
        pFclCmd->pMediaCtx->auCount = pJob->sq.paaCnt;
        planeCnt = pFclCmd->pMediaCtx->planeCount = pJob->sq.paaCnt / NAND_AUS_PER_PAGE;

        MEM_COPY((uint32_t*)(&gFastPaaBuf[0]), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t) * pJob->sq.paaCnt / 4);
        MediaPaaToCtx(gFastPaaBuf[0], &pFclCmd->pMediaCtx->u.l2p);

        if (planeCnt == 1)
        {
            pFclCmd->nandOp = cSpSlcWrite;
        }
        else
        {
            pFclCmd->nandOp = cMpSlcWrite;
            pFclCmd->pMediaCtx->u.l2p.fields.blockP1 = gFastPaaBuf[1].b.block;
            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            pFclCmd->pMediaCtx->u.l2p.fields.blockP2 = gFastPaaBuf[2].b.block;
            pFclCmd->pMediaCtx->u.l2p.fields.blockP3 = gFastPaaBuf[3].b.block;
            #endif
        }
    }

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    uint32_t jobRaidCmd = pJob->sq.raidCmd;
    uint32_t nandRaidCmd;

    if (jobRaidCmd == RAID_CMD_XOR)
    {
        nandRaidCmd = cDsmDescRaidXorXfer;

        if (opCode == cReqMediaRaidRestore)
        {
            nandRaidCmd = cDsmDescRaidXorOnly;
            pFclCmd->pMediaCtx->MMH = cMMHLinkList;
        }
    }
    else if (jobRaidCmd == RAID_CMD_PARITYOUT)
    {
        nandRaidCmd = cDsmDescRaidParityOutWithRelease;
        pFclCmd->pMediaCtx->MMH = cMMHLinkList;
    }
    else if (jobRaidCmd == RAID_CMD_XORONLY)
    {
        nandRaidCmd = cDsmDescRaidXorOnly;
        pFclCmd->pMediaCtx->MMH = cMMHAuxQueue;
        if(planeCnt > gNfInfo.numPlane) // use for TLC plp raid parity recovery
        {
            pFclCmd->pMediaCtx->planeCount = gNfInfo.numPlane;
        }
    }

    if (jobRaidCmd != RAID_CMD_NON)
    {
        pFclCmd->pMediaCtx->raidInfo.dw = FCL_CMD_MEDIA_CTX_DW3(cDsmDescRaidIdContinueIncreMode, nandRaidCmd, Media_GetFclStartRaidId(pJob->sq.raidGroup));
    }
    #endif

    if ((pFclCmd->pMediaCtx->u.l2p.fields.channel >= gNfInfo.numCh) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.ce >= gNfInfo.numCe) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.lun >= gNfInfo.numLun) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.plane >= NAND_PLANES) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.block >= NAND_BLOCKS_PER_PLANE) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.page >= NAND_PAGES_PER_BLOCK) ||
        (pFclCmd->pMediaCtx->planeCount > NAND_PLANES))
    {
        D_PRINTF("MediaWriteReq Invalid C[%d] Fid|%d Tid|%4x OP[%d.%d] Paa[%x.%x][%2d.%d.%d.%d.%4X.%3X.%d] AU[%d.%d.%d] CSS|%d FC|%d\n",
                 HalCpu_GetCoreId(),
                 pJob->fid, pFclCmd->attributes.bits.trackId,
                 pJob->reqHdr.op, pFclCmd->nandOp,
                 pJob->reqHdr.die, pJob->sq.paaAddr,
                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                 pFclCmd->pMediaCtx->u.l2p.fields.offset,
                 pFclCmd->pMediaCtx->auIdx,
                 pFclCmd->pMediaCtx->auCount,
                 pJob->sq.sAu,
                 pJob->sq.css,
                 pJob->reqHdr.readFlowCtrl);

        #if (MEDIA_TRACELOG)
        Media_TraceLog_Invalid_Parameter(pJob);
        #endif

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        pJob->error = cIoStateInvalid;
        pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }
    #if 0
    D_PRINTF("[MEDI] [W] Req [%2d.%d.%d.%d.%4X.%3X.%d] xlc|%d ZL|%d flowCtrl|%d NumPL|%d SSDIDX.SSDCNT|%d.%d AUCNT|%d\n"
        , pFclCmd->pMediaCtx->u.l2p.fields.channel
        , pFclCmd->pMediaCtx->u.l2p.fields.ce
        , pFclCmd->pMediaCtx->u.l2p.fields.lun
        , pFclCmd->pMediaCtx->u.l2p.fields.plane
        , pFclCmd->pMediaCtx->u.l2p.fields.block
        , pFclCmd->pMediaCtx->u.l2p.fields.page
        , pFclCmd->pMediaCtx->u.l2p.fields.offset
        , pFclCmd->pMediaCtx->xlcMode
        , pFclCmd->pMediaCtx->zlCmd
        , pFclCmd->pMediaCtx->flowCtrl
        , pFclCmd->pMediaCtx->planeCount
        , cacheIdx
        , pFclCmd->pMediaCtx->ssdCnt
        , pFclCmd->pMediaCtx->auCount);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Media -Build Erase NAND request

    @param[in]    pJob, pFclCmd

    @return none
**/
//-----------------------------------------------------------------------------
static void MediaBuildEraseReq(FioJob_t* pJob, FclCmd_t* pFclCmd)
{
    uint32_t xlcMode = (pJob->reqHdr.op == cReqMediaEraseSlc) ? cSlcMode : cNonSlcMode;
    uint32_t planeCnt = 0;

    pFclCmd->jobIdx = (uint32_t)pJob;
    pFclCmd->pCmpHandler = (void *)EraseCmdCallback;

    #if (LOADER == DISABLE && MEDIA_SUSPEND)
    pFclCmd->attributes.bits.suspendEnable = TRUE;
    #if (MEDIA_SUSPEND_DBG == ENABLE)
    pFclCmd->pMediaCtx->notiQueueEnable = 1;
    #endif
    #endif

    if (xlcMode == cNonSlcMode)
    {
        planeCnt = pFclCmd->pMediaCtx->planeCount = pJob->sq.plCnt;

        pFclCmd->pMediaCtx->dw[1] = FCL_CMD_MEDIA_CTX_DW1(cErase, 0, 0, 0, xlcMode, planeCnt, 0);

        pFclCmd->nandOp = (planeCnt == 1) ? cSpTlcErase : cMpTlcErase;

        #if (NPD_FEATURE_READ_DISTURB_ENABLE)
        Npd_ReadDisturbClearRdCntTable(pJob->reqHdr.die, pJob->sq.paaL.ru);
        #endif

        if (pJob->sq.flag & FIO_F_NANDDBG)
        {
            MEM_COPY((uint32_t*)(&gFastPaaBuf[0]), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t) * pJob->sq.paaCnt);
            MediaPaaToCtx(gFastPaaBuf[0], &pFclCmd->pMediaCtx->u.l2p);
        }
        else
        {
            MediaJobToCtx(pJob, &pFclCmd->pMediaCtx->u.l2p);
        }
    }
    else
    {
        planeCnt = pFclCmd->pMediaCtx->planeCount = pJob->sq.paaCnt;

        pFclCmd->pMediaCtx->dw[1] = FCL_CMD_MEDIA_CTX_DW1(cErase, 0, 0, 0, xlcMode, planeCnt, 0);

        MEM_COPY((uint32_t*)(&gFastPaaBuf[0]), (uint32_t*)(pJob->sq.paaAddr), sizeof(Paa_t) * pJob->sq.paaCnt);
        MediaPaaToCtx(gFastPaaBuf[0], &pFclCmd->pMediaCtx->u.l2p);

        if (planeCnt == 1)
        {
            pFclCmd->nandOp = cSpSlcErase;
        }
        else
        {
            pFclCmd->nandOp = cMpSlcErase;
            pFclCmd->pMediaCtx->u.l2p.fields.blockP1 = gFastPaaBuf[1].b.block;
            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            pFclCmd->pMediaCtx->u.l2p.fields.blockP2 = gFastPaaBuf[2].b.block;
            pFclCmd->pMediaCtx->u.l2p.fields.blockP3 = gFastPaaBuf[3].b.block;
            #endif
        }
    }

    if (pJob->sq.flag & FIO_F_MUTE)
    {
        pFclCmd->pMediaCtx->debugPrintDisable = 1;
    }

    if ((pFclCmd->pMediaCtx->u.l2p.fields.channel >= gNfInfo.numCh) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.ce >= gNfInfo.numCe) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.lun >= gNfInfo.numLun) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.plane >= NAND_PLANES) ||
        (pFclCmd->pMediaCtx->u.l2p.fields.block >= NAND_BLOCKS_PER_PLANE) ||
        (pFclCmd->pMediaCtx->planeCount > NAND_PLANES))
    {
        D_PRINTF("MediaEraseReq Invalid C[%d] Fid|%d Tid|%4x OP[%d.%d] Paa[%x.%x][%2d.%d.%d.%d.%4X.%3X.%d] AU[%d.%d.%d] CSS|%d FC|%d\n",
                 HalCpu_GetCoreId(),
                 pJob->fid, pFclCmd->attributes.bits.trackId,
                 pJob->reqHdr.op, pFclCmd->nandOp,
                 pJob->reqHdr.die, pJob->sq.paaAddr,
                 pFclCmd->pMediaCtx->u.l2p.fields.channel,
                 pFclCmd->pMediaCtx->u.l2p.fields.ce,
                 pFclCmd->pMediaCtx->u.l2p.fields.lun,
                 pFclCmd->pMediaCtx->u.l2p.fields.plane,
                 pFclCmd->pMediaCtx->u.l2p.fields.block,
                 pFclCmd->pMediaCtx->u.l2p.fields.page,
                 pFclCmd->pMediaCtx->u.l2p.fields.offset,
                 pFclCmd->pMediaCtx->auIdx,
                 pFclCmd->pMediaCtx->auCount,
                 pJob->sq.sAu,
                 pJob->sq.css,
                 pJob->reqHdr.readFlowCtrl);

        #if (MEDIA_TRACELOG)
        Media_TraceLog_Invalid_Parameter(pJob);
        #endif

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        pJob->error = cIoStateInvalid;
        pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        #else
        ASSERT(0);
        #endif
    }
    #if 0
    D_PRINTF("[MEDI] [E] Req [%d.%d.%d.%d.%4X.%3X.%d] xlc|%d ZL|%d flowCtrl|%d NumPL|%d\n"
        , pFclCmd->pMediaCtx->u.l2p.fields.channel
        , pFclCmd->pMediaCtx->u.l2p.fields.ce
        , pFclCmd->pMediaCtx->u.l2p.fields.lun
        , pFclCmd->pMediaCtx->u.l2p.fields.plane
        , pFclCmd->pMediaCtx->u.l2p.fields.block
        , pFclCmd->pMediaCtx->u.l2p.fields.page
        , pFclCmd->pMediaCtx->u.l2p.fields.offset
        , pFclCmd->pMediaCtx->xlcMode
        , pFclCmd->pMediaCtx->zlCmd
        , pFclCmd->pMediaCtx->flowCtrl
        , pFclCmd->pMediaCtx->planeCount);
    #endif
}

//-----------------------------------------------------------------------------
/**
    Media -Issue Aux Data by Aux Queue

    @param[in] pFclCmd

    @return none
**/
//-----------------------------------------------------------------------------
static inline void MediaIssueAuxQueue(FclCmd_t* pFclCmd, FioJob_t* pJob)
{
    // Debug_Log(cLogAux, cLogInfo, ("AUX Buffer|0x%x.AUCNT|%d.DATA|%d\n", pJob->sq.auxAddr, pFclCmd->pMediaCtx->auCount, *(uint32_t*)(pJob->sq.auxAddr)));
    bool value = HalDsm_PushDataToExtSqOrAbortQueue(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue, (uint32_t*)pJob->sq.auxAddr, ((MEDIA_METADATA_SIZE / sizeof(uint32_t)) * pFclCmd->pMediaCtx->auCount));

    if (value == FALSE)
    {
        D_PRINTF("Aux Queue is fulled Buf|%d\n", value);
        ASSERT(value);
    }

    Error_t error = HalDsm_UpdateExtSqWrPtr(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue, ((MEDIA_METADATA_SIZE / sizeof(uint32_t)) * pFclCmd->pMediaCtx->auCount));

    if (error != cEcNoError) ASSERT(0);
}

//-----------------------------------------------------------------------------
/**
    Media Read completion handler

     @param[in]    pFclCmd    FCL command pointer

     @return     None
**/
//-----------------------------------------------------------------------------
static void ReadCmdCallback(FclCmd_t* pFclCmd)
{
    FioJob_t*   pJob = NULL;
    uint32_t    ioStatus, opCode;

    pJob     = (FioJob_t*)pFclCmd->jobIdx;
    ioStatus = pFclCmd->pMediaCtx->status;
    opCode   = pJob->reqHdr.op;

    if (ioStatus)
    {
        if      (ioStatus == cIoStatReadDecodeFail)    pJob->reqHdr.status |= FIO_S_UNC_ERR;
        else if (ioStatus == cIoStateReadOverLimit)    pJob->reqHdr.status |= FIO_S_OVER_LMT;
        else if (ioStatus == cIoStateReadEmpty)        pJob->reqHdr.status |= FIO_S_BLANK_ERR;
        else if (ioStatus == cIoStateReadMediaCRCFail) pJob->reqHdr.status |= FIO_S_MCRC_ERR;
        else
        {
            D_PRINTF("[R] FID%1d[%3d] Unexpected fail ioStatus|%x OP|%d CSS|%d\n", HalCpu_GetCoreId(), pJob->fid, ioStatus, pJob->reqHdr.op, pJob->sq.css);

            #if (MEDIA_TRACELOG == TRUE)
            Media_TraceLogRecordReadUnexpectedError(pJob, pFclCmd, 0x00);
            #endif
            // ASSERT(0);
        }

        #if ((LOADER == DISABLE) && (MEDIA_READRETRY == TRUE))
        pJob->error = FIO_GET_ERR_BMP(pJob->pRRData, 0);
        #else
        pJob->error = ioStatus;
        #endif

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        if (pFclCmd->pMediaCtx->abortStatus == cDsmAbortSttAcqErr)
        {
            pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            Fcl_ReleaseFclCmd(pFclCmd);
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            return;
        }
        #endif

        if (!(pJob->sq.flag & FIO_F_MUTE))
        {
            Debug_Log(cLogMedia, cLogInfo, ("[R] FID%1d[%3d] \033[7;31mFAIL\033[m CID:%3d I|%x ST|%d Err|0x%2x FMT[%d] [%4x.%2d.%d.%d.%d.%4X.%3X.%d] PAACNT[%d] OP[%d.%d] EM:0x%2x RC:%d AU[%d.%d] css%d\n",
                      HalCpu_GetCoreId(), pJob->fid,
                      pJob->sq.cmdIdx, pFclCmd->jobIdx,
                      ioStatus, pJob->error,
                      pJob->reqHdr.auFmt,
                      pJob->reqHdr.die,
                      pFclCmd->pMediaCtx->u.l2p.fields.channel,
                      pFclCmd->pMediaCtx->u.l2p.fields.ce,
                      pFclCmd->pMediaCtx->u.l2p.fields.lun,
                      pFclCmd->pMediaCtx->u.l2p.fields.plane,
                      pFclCmd->pMediaCtx->u.l2p.fields.block,
                      pFclCmd->pMediaCtx->u.l2p.fields.page,
                      pFclCmd->pMediaCtx->u.l2p.fields.offset,
                      pJob->sq.paaCnt, pJob->reqHdr.op, pFclCmd->nandOp,
                      #if (MEDIA_READRETRY == TRUE)
                      pJob->pRRData->errMap[0], pRRInfo->rrCount[pJob->fid],
                      #else
                      0,0,
                      #endif
                      pFclCmd->pMediaCtx->auIdx, pFclCmd->pMediaCtx->auCount,
                      pJob->sq.css));
        }
    }
    else
    {
        pJob->reqHdr.status = 0;
        pJob->error = 0;

        #if(NAND_TEMPERATURE_DETECT == TRUE)
        if(pJob->reqHdr.op == cReqMediaReadNandTemperature)
        {
            Media_UpdateNandTemperature(pJob);
        }
        #endif

    }

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    gRdCnt[DIE_TO_CH(pJob->reqHdr.die)][0]++;
    if (pFclCmd->pMediaCtx->notiQueueEnable)
    {
        if (pFclCmd->pMediaCtx->errBitCorCount)
            gRdCnt[DIE_TO_CH(pJob->reqHdr.die)][1]++;
    }
    #endif

    #if ((RR_SOFT_DECODE == TRUE) && (RR_TLC_FSB == TRUE))
    if (opCode == cReqMediaFSBReadRetry)
    {
        pJob->fclIdx = pFclCmd->index;
    }
    else
    #endif
    {
        Fcl_ReleaseFclCmd(pFclCmd);
    }

    if (pJob->fid < FIO_MAX_JOB_NUM)
    {
        #if (MEDIA_READRETRY == TRUE)
        if (pJob->reqHdr.status & (FIO_S_UNC_ERR | FIO_S_OVER_LMT | FIO_S_MCRC_ERR | FIO_S_BLANK_ERR))
        {   /// read err fiojob push RR_JOB_POOL_BUSY for rr
            AplReadRetry_PushJob(RR_JOB_POOL_BUSY, pJob, RR_JOB_POS_TAIL);
        }
        else if ((opCode >= cReqMediaReadRetryVthTrack) && (opCode <= cReqMediaRaidRetry))
        {   /// read ok rrjob push RR_JOB_POOL_BUSY & FIO_JOB_POOL_DONE in rr
            AplReadRetry_PushJob(RR_JOB_POOL_BUSY, pJob, RR_JOB_POS_HEAD);
        }
        else
        #endif
        {   /// read ok fiojob push FIO_JOB_POOL_DONE for Media_CompleteReq
            #if (LOADER != DISABLE)
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            #else
            // Send IPCC immediately
            uint32_t cpuId = pJob->reqHdr.cpuId, localQID = DWORD_MASK;
            if (cpuId == CPU_FUNC_DATA0_MAIN)
            {
                #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
                if (NPD_REFRESH_REQ_CHECK(pJob) == cEcNoError)
                #endif
                    localQID = cBeDa0_SqReqCmd;
            }
            else if (cpuId == CPU_FUNC_DATA1_MAIN)
            {
                #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
                if (NPD_REFRESH_REQ_CHECK(pJob) == cEcNoError)
                #endif
                    localQID = cBeDa1_SqReqCmd;
            }

            if (localQID != DWORD_MASK)
            {
                MsgReqCq_t *pEntry;
                if ((pEntry = (MsgReqCq_t *)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
                {
                    pEntry->reqHdr = pJob->reqHdr;
                    pEntry->error = pJob->error;

                    HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[localQID], sizeof(MsgReqCq_t));
                    Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
                }
                else
                {
                    Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
                }
            }
            else
            {
                Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            }
            #endif
        }
    }
    else
    {   /// read ok/err vthjob push RR_JOB_POOL_FREE for rr
        #if (MEDIA_READRETRY == TRUE)
        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
        if (opCode == cReqMediaRaidRelease)
        {
            pRRInfo->rrFlag[pJob->pRRData->VTInfofid] &= ~(RR_F_XOR_WAIT | RR_F_XOR_RETRY);
        }
        #endif
        MEM_CLR(pJob->pRRData,sizeof(FioRRData_t));
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pJob, RR_JOB_POS_TAIL);
        #endif
    }

}
//-----------------------------------------------------------------------------
/**
    Media Write completion handler

     @param[in]    pFclCmd    FCL command pointer

     @return     None
**/
//-----------------------------------------------------------------------------
static void WriteCmdCallback(FclCmd_t* pFclCmd)
{
    FioJob_t*   pJob = NULL;
    uint32_t    ioStatus, opCode;

    pJob = (FioJob_t*)pFclCmd->jobIdx;
    opCode = pJob->reqHdr.op;

    ioStatus = pFclCmd->pMediaCtx->status;

    if (ioStatus)
    {
        pJob->reqHdr.status |= FIO_S_PROG_ERR;
        pJob->error          = pFclCmd->pMediaCtx->planeStatus;  // Record Error Information

        #if (LOADER == DISABLE)
        if(!(pJob->sq.flag & FIO_F_MUTE))
        {
            D_PRINTF("[W] FID%1d[%3d] \033[7;31mFAIL\033[m CID:%3d I|%x ST|%x Err|%x OP|%d FMT[%d] [%4x.%2d.%d.%d.%d.%4X.%3X.%d] css%d\n",
                     HalCpu_GetCoreId(), pJob->fid,
                     pJob->sq.cmdIdx,
                     pFclCmd->jobIdx,
                     ioStatus,
                     pJob->error,
                     pJob->reqHdr.op,
                     pJob->reqHdr.auFmt,
                     pJob->reqHdr.die,
                     pFclCmd->pMediaCtx->u.l2p.fields.channel,
                     pFclCmd->pMediaCtx->u.l2p.fields.ce,
                     pFclCmd->pMediaCtx->u.l2p.fields.lun,
                     pFclCmd->pMediaCtx->u.l2p.fields.plane,
                     pFclCmd->pMediaCtx->u.l2p.fields.block,
                     pFclCmd->pMediaCtx->u.l2p.fields.page,
                     pFclCmd->pMediaCtx->u.l2p.fields.offset,
                     pJob->sq.css);
        }
        #endif

        #if (MEDIA_TRACELOG)
        Media_TraceLogRecordErasProgError(pFclCmd);
        #endif

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        if (pFclCmd->pMediaCtx->abortStatus == cDsmAbortSttAcqErr)
        {
            pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            Fcl_ReleaseFclCmd(pFclCmd);
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            return;
        }
        #endif
    }
    else
    {
        pJob->reqHdr.status = 0;
        pJob->error = 0;

        #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
        Npd_CheckCompleteLastWlReq(pJob, opCode);
        #endif
    }

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable)
    {
        if (pFclCmd->pMediaCtx->errBitCorCount > gSuspendCnt[DIE_TO_CH(pJob->reqHdr.die)][0])
            gSuspendCnt[DIE_TO_CH(pJob->reqHdr.die)][0] = (uint8_t)pFclCmd->pMediaCtx->errBitCorCount;
    }
    #endif

    Fcl_ReleaseFclCmd(pFclCmd);

    #if ((MEDIA_READRETRY == TRUE) && (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED))
    if (opCode == cReqMediaRaidRestore)
    {
        pRRInfo->rrFlag[pJob->pRRData->VTInfofid] &= ~RR_F_XOR_WAIT;
        MEM_CLR(pJob->pRRData,sizeof(FioRRData_t));
        AplReadRetry_PushJob(RR_JOB_POOL_FREE, pJob, RR_JOB_POS_TAIL);
    }
    else
    #endif
    {
        Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
    }
}
//-----------------------------------------------------------------------------
/**
    Media Erase completion handler

     @param[in]    pFclCmd    FCL command pointer

     @return     None
**/
//-----------------------------------------------------------------------------
static void EraseCmdCallback(FclCmd_t* pFclCmd)
{
    FioJob_t*   pJob = NULL;
    uint32_t    ioStatus;

    pJob = (FioJob_t*)pFclCmd->jobIdx;

    ioStatus = pFclCmd->pMediaCtx->status;

    if (ioStatus)
    {
        pJob->reqHdr.status = ioStatus;                         // Record Status
        pJob->error         = pFclCmd->pMediaCtx->planeStatus;  // Record Error Information

        // if(!(pJob->sq.flag & FIO_F_MUTE))
        // {
        //     D_PRINTF("[E] \033[7;31mFail\033[m I|%d ST|%X FclAddr|%X Err|%x [%2d.%d.%d.%d.%4X.%3X.%d]\n",
        //              pFclCmd->jobIdx,
        //              ioStatus,
        //              (uint32_t)pFclCmd,
        //              pJob->error,
        //              pFclCmd->pMediaCtx->u.l2p.fields.channel,
        //              pFclCmd->pMediaCtx->u.l2p.fields.ce,
        //              pFclCmd->pMediaCtx->u.l2p.fields.lun,
        //              pFclCmd->pMediaCtx->u.l2p.fields.plane,
        //              pFclCmd->pMediaCtx->u.l2p.fields.block,
        //              pFclCmd->pMediaCtx->u.l2p.fields.page,
        //              pFclCmd->pMediaCtx->u.l2p.fields.offset);
        // }

        #if (MEDIA_TRACELOG)
        if(pJob->sq.flag & FIO_F_NO_TRACELOG) // Sysinfo erase all to defect block no record traceLog
        {
            Debug_Log(cLogMedia, cLogDebug, ("[MEDA] NO Record Tracelog OP:0x%4x CSS:0x%4x\n", pJob->reqHdr.op, pJob->sq.css));
        }
        else
        {
            Media_TraceLogRecordErasProgError(pFclCmd);
        }
        #endif
    }
    else
    {
        pJob->reqHdr.status = 0;
        pJob->error = 0;
    }

    #if (MEDIA_SUSPEND_DBG == ENABLE)
    if (pFclCmd->pMediaCtx->notiQueueEnable)
    {
        if (pFclCmd->pMediaCtx->errBitCorCount > gSuspendCnt[DIE_TO_CH(pJob->reqHdr.die)][1])
            gSuspendCnt[DIE_TO_CH(pJob->reqHdr.die)][1] = (uint8_t)pFclCmd->pMediaCtx->errBitCorCount;
    }
    #endif

    Fcl_ReleaseFclCmd(pFclCmd);

    // Push Job to pool Done
    Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
}

#if (MEDIA_TRACELOG)
void Media_TraceLogRecordErasProgError(FclCmd_t* pFclCmd)
{
    DsmErrorEntry_t pError = {0};
    TraceLogErasProgErr_t traceLogErasProgErr = {0};
    FioJob_t *pJob = (FioJob_t *)pFclCmd->jobIdx;
    uint32_t errorPlane = pFclCmd->pMediaCtx->planeStatus;
    uint32_t die = LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel);
    uint32_t eraseCnt = 0;
    uint32_t page = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t jobOp = pJob->reqHdr.op;

    if ( jobOp >= cReqMediaWrite || jobOp <= cReqMediaCmdTypeEraseEnd)
    {
        // NOTE: eraseCnt just only for TLC, SLC need to use MINISRUNODE(not implement)
        #if (LOADER == DISABLE)
        if (gSRuNodeBuff != NULL)
        eraseCnt = SRU_NODE_EC(pFclCmd->pMediaCtx->u.l2p.fields.block);
        #endif
    }
    else
    {
        D_PRINTF("Media_TraceLogRecordErasProgError Invalid JobOp|%d\n", jobOp);
        ASSERT(0);
    }

    traceLogErasProgErr.jobInfo.jobAddr     = pFclCmd->jobIdx;
    traceLogErasProgErr.jobInfo.jobOp       = pJob->reqHdr.op;
    traceLogErasProgErr.jobInfo.css         = pJob->sq.css;
    traceLogErasProgErr.jobInfo.pool        = pJob->pool;
    traceLogErasProgErr.jobInfo.fid         = pJob->fid;
    traceLogErasProgErr.jobInfo.cmdIdx      = pJob->sq.cmdIdx;
    traceLogErasProgErr.jobInfo.rid         = pJob->reqHdr.rid;
    traceLogErasProgErr.jobInfo.eraseCnt    = eraseCnt;
    traceLogErasProgErr.jobInfo.auFmt       = pJob->reqHdr.auFmt;

    traceLogErasProgErr.die                 = die;
    traceLogErasProgErr.cpuId               = pJob->reqHdr.cpuId;
    traceLogErasProgErr.mca.xlc             = pFclCmd->pMediaCtx->xlcMode;
    traceLogErasProgErr.planSts             = errorPlane;

    while (errorPlane)
    {
        uint8_t errPL = FFS(errorPlane);
        traceLogErasProgErr.mca.plane = errPL;
        if (pFclCmd->pMediaCtx->xlcMode == cSlcMode)
        {
            if (errPL == 0)
                traceLogErasProgErr.mca.ru = pFclCmd->pMediaCtx->u.l2p.fields.block;
            else if (errPL == 1)
                traceLogErasProgErr.mca.ru = pFclCmd->pMediaCtx->u.l2p.fields.blockP1;
            #if (_NAND_TYPE_ == NAND_3DTLC_4PL)
            else if (errPL == 2)
                traceLogErasProgErr.mca.ru = pFclCmd->pMediaCtx->u.l2p.fields.blockP2;
            else if (errPL == 3)
                traceLogErasProgErr.mca.ru = pFclCmd->pMediaCtx->u.l2p.fields.blockP3;
            #endif

            if(jobOp == cReqMediaWriteSlc)
            {
                traceLogErasProgErr.mca.wl = page;
            }
        }
        else
        {
            traceLogErasProgErr.mca.ru = pFclCmd->pMediaCtx->u.l2p.fields.block;

            if(jobOp >= cReqMediaWrite && jobOp < cReqMediaErase)
            {
                traceLogErasProgErr.mca.wl = page / gNfInfo.numProgUnit;
            }
        }

        if(jobOp >= cReqMediaWrite && jobOp < cReqMediaErase)
        {
            Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] PROG jobOp|0x%2x Die|0x%2x cpuId|%1x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x JobAddr|%X planSts|0x%1X\n",
                                             traceLogErasProgErr.jobInfo.jobOp, traceLogErasProgErr.die, traceLogErasProgErr.cpuId, traceLogErasProgErr.mca.all, traceLogErasProgErr.mca.xlc,
                                             traceLogErasProgErr.mca.ru, traceLogErasProgErr.mca.wl, traceLogErasProgErr.mca.subpage, traceLogErasProgErr.mca.plane, traceLogErasProgErr.mca.auframe,
                                             traceLogErasProgErr.jobInfo.eraseCnt, (uint32_t)pJob,traceLogErasProgErr.planSts));

            #if(0)
            TRACELOG_RECORD_ERROR(cTrProgramError, &traceLogErasProgErr, sizeof(TraceLogErasProgErr_t)); ///< FW debug use (fake program error)
            #else
            for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
            {
                pError = pFclCmd->hwErrorContent[errCnt];
                traceLogErasProgErr.errorQueue.dw0 = pError.dw[0];
                traceLogErasProgErr.errorQueue.dw1 = pError.dw[1];
                traceLogErasProgErr.errorQueue.dw2 = pError.dw[2];
                traceLogErasProgErr.errorQueue.dw3 = pError.dw[3];
                traceLogErasProgErr.errorQueue.dw4 = pError.dw[4];
                traceLogErasProgErr.errorQueue.dw5 = pError.dw[5];

                TRACELOG_RECORD_ERROR(cTrProgramError, &traceLogErasProgErr, sizeof(TraceLogErasProgErr_t));
            }
            #endif
        }
        else
        {
            Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] ERASE jobOp|0x%2x Die|0x%2x cpuId|%1x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x planSts|0x%1X\n",
                                             traceLogErasProgErr.jobInfo.jobOp, traceLogErasProgErr.die, traceLogErasProgErr.cpuId, traceLogErasProgErr.mca.all, traceLogErasProgErr.mca.xlc,
                                             traceLogErasProgErr.mca.ru, traceLogErasProgErr.mca.wl, traceLogErasProgErr.mca.subpage, traceLogErasProgErr.mca.plane, traceLogErasProgErr.mca.auframe,
                                             traceLogErasProgErr.jobInfo.eraseCnt, traceLogErasProgErr.planSts));

            #if(0)
            TRACELOG_RECORD_ERROR(cTrEraseError, &traceLogErasProgErr, sizeof(TraceLogErasProgErr_t)); /// FW debug use (fake erase error)
            #else
            for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
            {
                pError = pFclCmd->hwErrorContent[errCnt];
                traceLogErasProgErr.errorQueue.dw0 = pError.dw[0];
                traceLogErasProgErr.errorQueue.dw1 = pError.dw[1];
                traceLogErasProgErr.errorQueue.dw2 = pError.dw[2];
                traceLogErasProgErr.errorQueue.dw3 = pError.dw[3];
                traceLogErasProgErr.errorQueue.dw4 = pError.dw[4];
                traceLogErasProgErr.errorQueue.dw5 = pError.dw[5];

                TRACELOG_RECORD_ERROR(cTrEraseError, &traceLogErasProgErr, sizeof(TraceLogErasProgErr_t));
            }
            #endif
        }

        BIT_CLR(errorPlane, BIT(errPL));
    }
}

void ReadRetry_TraceLogRecordReadUncError(FioJob_t *pJob)
{
    DsmErrorEntry_t* pError = NULL;
    TraceLogUNCReadErr_t traceLogReadUncErr = {0};
    #if (RR_VTH_TRACK == TRUE)
    VTInfo_t *pVTInfo;
    pVTInfo = &gVTInfo[pJob->fid];
    traceLogReadUncErr.shiftValue[0] = pVTInfo->shiftV[0];
    traceLogReadUncErr.shiftValue[1] = pVTInfo->shiftV[1];
    traceLogReadUncErr.shiftValue[2] = pVTInfo->shiftV[2];
    traceLogReadUncErr.shiftValue[3] = pVTInfo->shiftV[3];
    #endif

    traceLogReadUncErr.jobInfo.jobAddr  = (uint32_t)pJob;
    traceLogReadUncErr.jobInfo.jobOp    = pJob->reqHdr.op;
    traceLogReadUncErr.jobInfo.css      = pJob->sq.css;
    traceLogReadUncErr.jobInfo.pool     = pJob->pool;
    traceLogReadUncErr.jobInfo.fid      = pJob->fid;
    traceLogReadUncErr.jobInfo.cmdIdx   = pJob->sq.cmdIdx;
    traceLogReadUncErr.jobInfo.rid      = pJob->reqHdr.rid;
    traceLogReadUncErr.jobInfo.auFmt    = pJob->reqHdr.auFmt;

    traceLogReadUncErr.errorBmp = pJob->pRRData->errMap[0];
    traceLogReadUncErr.readAuFrameCnt = pJob->sq.paaCnt;
    traceLogReadUncErr.erasePage = (pJob->reqHdr.status & FIO_S_BLANK_ERR) ? TRUE : FALSE;
    traceLogReadUncErr.retryLevel = pRRInfo->rrCount[pJob->fid];
    traceLogReadUncErr.status = pJob->reqHdr.status;
    traceLogReadUncErr.cpuId  = pJob->reqHdr.cpuId;

    if (pJob->sq.flag&FIO_F_SLC)
    {
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        traceLogReadUncErr.mca.auframe = pJob->sq.sAu;
        traceLogReadUncErr.mca.plane = paa.b.plane;
        traceLogReadUncErr.mca.subpage = 0;
        traceLogReadUncErr.mca.wl = paa.b.page;
        traceLogReadUncErr.mca.ru = paa.b.block;
        traceLogReadUncErr.die = pJob->reqHdr.die;
        traceLogReadUncErr.mca.xlc = cSlcMode;
        // traceLogReadUncErr.eraseCnt = PU_RU_NODE_EC(pJob->reqHdr.die, paa.b.block); // Need Check MiniSRU Erase Cnt.
    }
    else
    {
        traceLogReadUncErr.mca.auframe = pJob->sq.sAu;
        traceLogReadUncErr.mca.plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        traceLogReadUncErr.mca.subpage = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        traceLogReadUncErr.mca.wl = M_PAA_TO_WL(pJob->sq.paaAddr);
        traceLogReadUncErr.mca.ru = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        traceLogReadUncErr.die = pJob->reqHdr.die;
        #if (LOADER == DISABLE)
        traceLogReadUncErr.jobInfo.eraseCnt = SRU_NODE_EC(M_PAA_TO_BLOCK(pJob->sq.paaAddr));
        #endif
        traceLogReadUncErr.mca.xlc = cNonSlcMode;
    }

    Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] READ UNC jobOp|0x%2x Die|0x%2x cpuId|%1x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x AUC|%1x BMP|%4x EP|%1x RL|%1x SV|%2x.%2x.%2x.%2x\n",
                                     traceLogReadUncErr.jobInfo.jobOp, traceLogReadUncErr.die, traceLogReadUncErr.cpuId, traceLogReadUncErr.mca.all, traceLogReadUncErr.mca.xlc,
                                     traceLogReadUncErr.mca.ru, traceLogReadUncErr.mca.wl, traceLogReadUncErr.mca.subpage, traceLogReadUncErr.mca.plane, traceLogReadUncErr.mca.auframe,
                                     traceLogReadUncErr.jobInfo.eraseCnt, traceLogReadUncErr.readAuFrameCnt, traceLogReadUncErr.errorBmp, traceLogReadUncErr.erasePage, traceLogReadUncErr.retryLevel,
                                     traceLogReadUncErr.shiftValue[0], traceLogReadUncErr.shiftValue[1], traceLogReadUncErr.shiftValue[2], traceLogReadUncErr.shiftValue[3]));

    TRACELOG_RECORD_ERROR(cTrCriticalUncReadError, &traceLogReadUncErr, sizeof(TraceLogUNCReadErr_t));
}

#if (RR_VTH_TRACK == TRUE)
void ReadRetry_TraceLogRecordReadVth(FioJob_t *pJob)
{
    uint32_t  idx,valleyNum;
    int32_t*  pDelta;
    VTInfo_t* pVTInfo = &gVTInfo[pJob->fid];
    TraceLogVthTracking_t TraceLogVth={0};

    TraceLogVth.jobInfo.jobAddr  = (uint32_t)pJob;
    TraceLogVth.jobInfo.jobOp    = pRRInfo->backup[pJob->fid].cmd;
    TraceLogVth.jobInfo.css      = pJob->sq.css;
    TraceLogVth.jobInfo.pool     = pJob->pool;
    TraceLogVth.jobInfo.fid      = pJob->fid;
    TraceLogVth.jobInfo.cmdIdx   = pJob->sq.cmdIdx;
    TraceLogVth.jobInfo.rid      = pJob->reqHdr.rid;
    TraceLogVth.jobInfo.auFmt    = pJob->reqHdr.auFmt;
    if (RR_SLC_JOB(pJob))
    {
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        TraceLogVth.mca.auframe = pJob->sq.sAu;
        TraceLogVth.mca.plane   = paa.b.plane;
        TraceLogVth.mca.subpage = 0;
        TraceLogVth.mca.wl      = paa.b.page;
        TraceLogVth.mca.ru      = paa.b.block;
        TraceLogVth.mca.xlc     = cSlcMode;
        TraceLogVth.die         = pJob->reqHdr.die;
        // TraceLogVth.eraseCnt    = PU_RU_NODE_EC(pRRJob->reqHdr.die, paa.b.block); // Need Check MiniSRU Erase Cnt.
    }
    else
    {
        TraceLogVth.mca.auframe      = pJob->sq.sAu;
        TraceLogVth.mca.plane        = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        TraceLogVth.mca.subpage      = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        TraceLogVth.mca.wl           = M_PAA_TO_WL(pJob->sq.paaAddr);
        TraceLogVth.mca.ru           = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        TraceLogVth.mca.xlc          = cNonSlcMode;
        TraceLogVth.die              = pJob->reqHdr.die;
        #if (LOADER == DISABLE)
        TraceLogVth.jobInfo.eraseCnt = SRU_NODE_EC(M_PAA_TO_BLOCK(pJob->sq.paaAddr));
        #endif
    }

    for (valleyNum=0; valleyNum<VT_VALLEY_NUM; valleyNum++)
    {
        for(idx=0; idx<(VT_SHIFTREAD_ROW-1); idx++)
        {
            pDelta=(&pVTInfo->deltaVal[valleyNum][0][0]+idx);
            TraceLogVth.DeltaValue[valleyNum][idx] = (uint16_t)*pDelta;
            Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] READ vth Valley%d idx%d pDelta:0x%x.0x%4x\n",valleyNum,idx,*pDelta,TraceLogVth.DeltaValue[valleyNum][idx]));
        }
    }

    TraceLogVth.errorBmp        = pJob->pRRData->errMap[0];
    TraceLogVth.readAuFrameCnt  = pJob->sq.paaCnt;
    TraceLogVth.subpage         = TraceLogVth.mca.subpage;
    TraceLogVth.shiftValue[0] = pVTInfo->shiftV[0];
    TraceLogVth.shiftValue[1] = pVTInfo->shiftV[1];
    TraceLogVth.shiftValue[2] = pVTInfo->shiftV[2];
    TraceLogVth.shiftValue[3] = pVTInfo->shiftV[3];

    Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] READ vth jobOp|0x%2x Die|0x%2x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x AUC|%1x BMP|%4x SV|%2x.%2x.%2x.%2x\n",
                                     TraceLogVth.jobInfo.jobOp, TraceLogVth.die, TraceLogVth.mca.all, TraceLogVth.mca.xlc,
                                     TraceLogVth.mca.ru, TraceLogVth.mca.wl, TraceLogVth.mca.subpage, TraceLogVth.mca.plane, TraceLogVth.mca.auframe,
                                     TraceLogVth.jobInfo.eraseCnt, TraceLogVth.readAuFrameCnt, TraceLogVth.errorBmp,
                                     TraceLogVth.shiftValue[0], TraceLogVth.shiftValue[1], TraceLogVth.shiftValue[2], TraceLogVth.shiftValue[3]));

    TRACELOG_RECORD_INFO(cTrVthTrackingExecuted, &TraceLogVth, sizeof(TraceLogVthTracking_t));
}
#endif

void ReadRetry_TraceLogRecordReadRSCorrection(FioJob_t *pJob, uint16_t status, uint16_t retryLevel)
{
    TraceLogRSCorrection_t traceLogRsCorrection = {0};

    traceLogRsCorrection.jobInfo.jobAddr = (uint32_t)pJob;
    traceLogRsCorrection.jobInfo.jobOp = pJob->reqHdr.op;
    traceLogRsCorrection.jobInfo.css = pJob->sq.css;
    traceLogRsCorrection.jobInfo.pool = pJob->pool;
    traceLogRsCorrection.jobInfo.fid = pJob->fid;
    traceLogRsCorrection.jobInfo.cmdIdx = pJob->sq.cmdIdx;
    traceLogRsCorrection.jobInfo.rid = pJob->reqHdr.rid;
    traceLogRsCorrection.jobInfo.auFmt = pJob->reqHdr.auFmt;

    traceLogRsCorrection.errorBmp = pJob->pRRData->errMap[0];
    traceLogRsCorrection.readAuFrameCnt = pJob->sq.paaCnt;
    traceLogRsCorrection.retryLevel = retryLevel;

    if (pJob->sq.flag&FIO_F_SLC)
    {
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        traceLogRsCorrection.mca.auframe = pJob->sq.sAu;
        traceLogRsCorrection.mca.plane = paa.b.plane;
        traceLogRsCorrection.mca.subpage = 0;
        traceLogRsCorrection.mca.wl = paa.b.page;
        traceLogRsCorrection.mca.ru = paa.b.block;
        traceLogRsCorrection.die = pJob->reqHdr.die;
        traceLogRsCorrection.mca.xlc = cSlcMode;
        // traceLogRsCorrection.eraseCnt = PU_RU_NODE_EC(pJob->reqHdr.die, paa.b.block); // Need Check MiniSRU Erase Cnt.
    }
    else
    {
        traceLogRsCorrection.mca.auframe = pJob->sq.sAu;
        traceLogRsCorrection.mca.plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        traceLogRsCorrection.mca.subpage = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        traceLogRsCorrection.mca.wl = M_PAA_TO_WL(pJob->sq.paaAddr);
        traceLogRsCorrection.mca.ru = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        traceLogRsCorrection.die = pJob->reqHdr.die;
        #if (LOADER == DISABLE)
        traceLogRsCorrection.jobInfo.eraseCnt = SRU_NODE_EC(M_PAA_TO_BLOCK(pJob->sq.paaAddr));
        #endif
        traceLogRsCorrection.mca.xlc = cNonSlcMode;
    }

    Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] READ RSC status|%1x jobOp|0x%2x Die|0x%2x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x AUC|%1x BMP|%4x RL|%1x\n",
                                     status, traceLogRsCorrection.jobInfo.jobOp, traceLogRsCorrection.die, traceLogRsCorrection.mca.all, traceLogRsCorrection.mca.xlc,
                                     traceLogRsCorrection.mca.ru, traceLogRsCorrection.mca.wl, traceLogRsCorrection.mca.subpage, traceLogRsCorrection.mca.plane, traceLogRsCorrection.mca.auframe,
                                     traceLogRsCorrection.jobInfo.eraseCnt, traceLogRsCorrection.readAuFrameCnt, traceLogRsCorrection.errorBmp, traceLogRsCorrection.retryLevel));

    if (status == cEcNoError)
        TRACELOG_RECORD_INFO(cTrRsCorrectionExecuted, &traceLogRsCorrection, sizeof(TraceLogRSCorrection_t));
    else
        TRACELOG_RECORD_ERROR(cTrReadRsCorrectionExeFail, &traceLogRsCorrection, sizeof(TraceLogRSCorrection_t));
}

void Media_TraceLogRecordReadUnexpectedError(FioJob_t *pJob, FclCmd_t* pFclCmd ,uint32_t id)
{
    DsmErrorEntry_t pError = {0};
    TraceLogUnexpectedReadError_t traceLogReadUnexpectedErr = {0};

    traceLogReadUnexpectedErr.jobInfo.jobAddr  = (uint32_t)pJob;
    traceLogReadUnexpectedErr.jobInfo.jobOp    = pJob->reqHdr.op;
    traceLogReadUnexpectedErr.jobInfo.css      = pJob->sq.css;
    traceLogReadUnexpectedErr.jobInfo.pool     = pJob->pool;
    traceLogReadUnexpectedErr.jobInfo.fid      = pJob->fid;
    traceLogReadUnexpectedErr.jobInfo.cmdIdx   = pJob->sq.cmdIdx;
    traceLogReadUnexpectedErr.jobInfo.rid      = pJob->reqHdr.rid;
    traceLogReadUnexpectedErr.jobInfo.auFmt    = pJob->reqHdr.auFmt;
    traceLogReadUnexpectedErr.id               = id;
    traceLogReadUnexpectedErr.cpuId            = pJob->reqHdr.cpuId;

    if (pJob->sq.flag & FIO_F_SLC)
    {
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        traceLogReadUnexpectedErr.mca.auframe = pJob->sq.sAu;
        traceLogReadUnexpectedErr.mca.plane = paa.b.plane;
        traceLogReadUnexpectedErr.mca.subpage = 0;
        traceLogReadUnexpectedErr.mca.wl = paa.b.page;
        traceLogReadUnexpectedErr.mca.ru = paa.b.block;
        traceLogReadUnexpectedErr.die = pJob->reqHdr.die;
        traceLogReadUnexpectedErr.mca.xlc = cSlcMode;
        // traceLogReadUnexpectedErr.eraseCnt = PU_RU_NODE_EC(pJob->reqHdr.die, paa.b.block); // Need Check MiniSRU Erase Cnt.
    }
    else
    {
        traceLogReadUnexpectedErr.mca.auframe = pJob->sq.sAu;
        traceLogReadUnexpectedErr.mca.plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        traceLogReadUnexpectedErr.mca.subpage = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        traceLogReadUnexpectedErr.mca.wl = M_PAA_TO_WL(pJob->sq.paaAddr);
        traceLogReadUnexpectedErr.mca.ru = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        traceLogReadUnexpectedErr.die = pJob->reqHdr.die;
        traceLogReadUnexpectedErr.mca.xlc = cNonSlcMode;
        #if (LOADER == DISABLE)
        traceLogReadUnexpectedErr.jobInfo.eraseCnt = SRU_NODE_EC(M_PAA_TO_BLOCK(pJob->sq.paaAddr));
        #endif
    }

    if(pFclCmd != NULL)
    {
        for (uint8_t errCnt = 0; errCnt < pFclCmd->hwErrorCount; errCnt++)
        {
            pError = pFclCmd->hwErrorContent[errCnt];
            traceLogReadUnexpectedErr.errorQueue.dw0 = pError.dw[0];
            traceLogReadUnexpectedErr.errorQueue.dw1 = pError.dw[1];
            traceLogReadUnexpectedErr.errorQueue.dw2 = pError.dw[2];
            traceLogReadUnexpectedErr.errorQueue.dw3 = pError.dw[3];
            traceLogReadUnexpectedErr.errorQueue.dw4 = pError.dw[4];
            traceLogReadUnexpectedErr.errorQueue.dw5 = pError.dw[5];

            TRACELOG_RECORD_ERROR(cTrReadUnexpectedError, &traceLogReadUnexpectedErr, sizeof(TraceLogUnexpectedReadError_t));
        }
    }
    else
    {
        TRACELOG_RECORD_ERROR(cTrReadUnexpectedError, &traceLogReadUnexpectedErr, sizeof(TraceLogUnexpectedReadError_t));
    }

    Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] READ Unexpected Addr|%X jobOp|0x%2x Die|0x%2x cpuId|%1x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x EraseCnt|%2x css|%2x cmdIdx|%2x rid|%3x FMT|%d id|%2x\n",
                                     traceLogReadUnexpectedErr.jobInfo.jobAddr, traceLogReadUnexpectedErr.jobInfo.jobOp, traceLogReadUnexpectedErr.die, traceLogReadUnexpectedErr.cpuId, traceLogReadUnexpectedErr.mca.all,traceLogReadUnexpectedErr.mca.xlc,
                                     traceLogReadUnexpectedErr.mca.ru, traceLogReadUnexpectedErr.mca.wl, traceLogReadUnexpectedErr.mca.subpage, traceLogReadUnexpectedErr.mca.plane, traceLogReadUnexpectedErr.mca.auframe,
                                     traceLogReadUnexpectedErr.jobInfo.eraseCnt, traceLogReadUnexpectedErr.jobInfo.css, traceLogReadUnexpectedErr.jobInfo.cmdIdx, traceLogReadUnexpectedErr.jobInfo.rid, traceLogReadUnexpectedErr.jobInfo.auFmt, traceLogReadUnexpectedErr.id));

}

void Media_TraceLog_Invalid_Parameter(FioJob_t *pJob)
{
    TraceLogInvalidParameter_t traceLogInvalidPara = {0};
    uint32_t opCode = pJob->reqHdr.op ;
    uint32_t idx = 0;

    traceLogInvalidPara.cpuId = pJob->reqHdr.cpuId;

    if (pJob->sq.flag & FIO_F_SLC)
    {
        Paa_t paa;
        paa.all = pJob->sq.paaAddr;
        traceLogInvalidPara.mca.auframe = pJob->sq.sAu;
        traceLogInvalidPara.mca.plane   = paa.b.plane;
        traceLogInvalidPara.mca.subpage = 0;
        traceLogInvalidPara.mca.wl      = paa.b.page;
        traceLogInvalidPara.mca.ru      = paa.b.block;
        traceLogInvalidPara.mca.xlc     = cSlcMode;
        traceLogInvalidPara.die         = pJob->reqHdr.die;
    }
    else
    {
        traceLogInvalidPara.mca.auframe = pJob->sq.sAu;
        traceLogInvalidPara.mca.plane   = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        traceLogInvalidPara.mca.subpage = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        traceLogInvalidPara.mca.wl      = M_PAA_TO_WL(pJob->sq.paaAddr);
        traceLogInvalidPara.mca.ru      = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        traceLogInvalidPara.mca.offset  = M_PAA_TO_FRAG(pJob->sq.paaAddr);
        traceLogInvalidPara.mca.xlc     = cNonSlcMode;
        traceLogInvalidPara.die         = pJob->reqHdr.die;
        #if (LOADER == DISABLE)
        traceLogInvalidPara.jobInfo.eraseCnt = SRU_NODE_EC(M_PAA_TO_BLOCK(pJob->sq.paaAddr));
        #endif
    }

    traceLogInvalidPara.jobInfo.jobAddr  = (uint32_t)pJob;
    traceLogInvalidPara.jobInfo.jobOp    = pJob->reqHdr.op;
    traceLogInvalidPara.jobInfo.css      = pJob->sq.css;
    traceLogInvalidPara.jobInfo.pool     = pJob->pool;
    traceLogInvalidPara.jobInfo.fid      = pJob->fid;
    traceLogInvalidPara.jobInfo.cmdIdx   = pJob->sq.cmdIdx;
    traceLogInvalidPara.jobInfo.rid      = pJob->reqHdr.rid;
    traceLogInvalidPara.jobInfo.auFmt    = pJob->reqHdr.auFmt;

    if (opCode <= cReqMediaCmdTypeReadEnd)
    {
        idx = cTrReadInvalidParameter;
    }
    else if (opCode <= cReqMediaCmdTypeWriteEnd)
    {
        idx = cTrProgramInvalidParameter;
    }
    else if (opCode <= cReqMediaCmdTypeEraseEnd)
    {
        idx = cTrEraseInvalidParameter;
    }
    else
    {
        idx = cTrOtherInvalidParameter;
        // D_PRINTF("[BE%d] Invalid OP code fid:%d op:%d\n", HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op);
        // ASSERT(FALSE);
    }

    TRACELOG_RECORD_ERROR(idx, &traceLogInvalidPara, sizeof(TraceLogInvalidParameter_t));
}

#if (NPD_FEATURE_ENABLE)
void ReadRetry_TraceLogRecordNPDReadError(FioJob_t *pJob)
{
    TraceLogRSCorrection_t traceLogNpdReadRetryErr = {0};

    traceLogNpdReadRetryErr.jobInfo.jobAddr  = (uint32_t)pJob;
    traceLogNpdReadRetryErr.jobInfo.jobOp    = pJob->reqHdr.op;
    traceLogNpdReadRetryErr.jobInfo.css      = pJob->sq.css;
    traceLogNpdReadRetryErr.jobInfo.pool     = pJob->pool;
    traceLogNpdReadRetryErr.jobInfo.fid      = pJob->fid;
    traceLogNpdReadRetryErr.jobInfo.cmdIdx   = pJob->sq.cmdIdx;
    traceLogNpdReadRetryErr.jobInfo.rid      = pJob->reqHdr.rid;
    traceLogNpdReadRetryErr.jobInfo.auFmt    = pJob->reqHdr.auFmt;

    traceLogNpdReadRetryErr.errorBmp = pJob->pRRData->errMap[0];
    traceLogNpdReadRetryErr.readAuFrameCnt = pJob->sq.paaCnt;

    traceLogNpdReadRetryErr.mca.auframe = pJob->sq.sAu;
    traceLogNpdReadRetryErr.mca.plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
    traceLogNpdReadRetryErr.mca.subpage = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
    traceLogNpdReadRetryErr.mca.wl = M_PAA_TO_WL(pJob->sq.paaAddr);
    traceLogNpdReadRetryErr.mca.ru = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
    traceLogNpdReadRetryErr.mca.xlc = cNonSlcMode;
    traceLogNpdReadRetryErr.die = pJob->reqHdr.die;

    #if (MEDIA_READRETRY)
    traceLogNpdReadRetryErr.retryLevel = pRRInfo->rrCount[pJob->fid];
    #endif

    Debug_Log(cLogMedia, cLogDebug, ("[MEDA] [TRACE] NPD READ Error FID%1d[%3d] jobOp|0x%2x Die|0x%2x MCA all|%8x xlc|%1x ru.wl.spage.pl.au|%4x.%4x.%1x.%1x.%1x AUC|%1x BMP|%4x RC|%1x\n",
                                     HalCpu_GetCoreId(), traceLogNpdReadRetryErr.jobInfo.fid, traceLogNpdReadRetryErr.jobInfo.jobOp, traceLogNpdReadRetryErr.die, traceLogNpdReadRetryErr.mca.all, traceLogNpdReadRetryErr.mca.xlc,
                                     traceLogNpdReadRetryErr.mca.ru, traceLogNpdReadRetryErr.mca.wl, traceLogNpdReadRetryErr.mca.subpage, traceLogNpdReadRetryErr.mca.plane, traceLogNpdReadRetryErr.mca.auframe,
                                     traceLogNpdReadRetryErr.readAuFrameCnt, traceLogNpdReadRetryErr.errorBmp, traceLogNpdReadRetryErr.retryLevel));

    TRACELOG_RECORD_ERROR(cTrNPDReadError, &traceLogNpdReadRetryErr, sizeof(TraceLogRSCorrection_t));
}

#endif

#endif

//-----------------------------------------------------------------------------
/**
    @brief Check DSM SQ Size

    @param opCode
    @return uint8_t
**/
//-----------------------------------------------------------------------------
static inline uint32_t Media_CheckDsmSqSize(uint32_t opCode)
{
    #if (LOADER == DISABLE)

    // pDescQueue
    if (opCode == cReqMediaRead || opCode == cReqMediaReadGc)
    {
        if (!HalDsm_CheckDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, MAX_DESC_QUEUE_DWS_PER_NORMAL_CMD)) // other 14 length
        {
            // Debug_Log(cLogMedia, cLogDebug, ("pDescQueue1 not enough Size|%x OP|%x\n", HalDsm_GetExtSqAvailableSize(gFclDsmQueueMgr.sqPacks[0].pDescQueue), opCode));
            return FALSE;
        }
    }
    else if (((opCode >= cReqMediaReadRetryVthTrack) && (opCode <= cReqMediaRaidRetry)) || (opCode == cReqMediaRaidRestore))
    {
        if (!HalDsm_CheckDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, MAX_DESC_QUEUE_DWS_PER_RETRY_CMD)) // read retry MAX (4 AU * 13 desc DW) length
        {
            // Debug_Log(cLogMedia, cLogDebug, ("pDescQueue2 not enough Size|%x OP|%x\n", HalDsm_GetExtSqAvailableSize(gFclDsmQueueMgr.sqPacks[0].pDescQueue), opCode));
            return FALSE;
        }
    }
    else
    {
        if (!HalDsm_CheckDescQueueBuffer(gFclDsmQueueMgr.sqPacks[0].pDescQueue, MAX_DESC_QUEUE_DWS_PER_NORMAL_CMD)) // other 14 length
        {
            // Debug_Log(cLogMedia, cLogDebug, ("pDescQueue3 not enough Size|%x OP|%x\n", HalDsm_GetExtSqAvailableSize(gFclDsmQueueMgr.sqPacks[0].pDescQueue), opCode));
            return FALSE;
        }
    }

    // pSqAuxDataQueue
    if (opCode >= cReqMediaWrite && opCode < cReqMediaCmdTypeWriteEnd) // no check cReqMediaRaidRestore
    {
        if (HalDsm_GetExtSqAvailableSize(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue) <= MAX_AUX_QUEUE_DWS_PER_WRITE) // write 48/24 AU count * 2 DW AUX
        {
            // Debug_Log(cLogMedia, cLogDebug, ("pSqAuxDataQueue not enough Size|%x OP|%x\n", HalDsm_GetExtSqAvailableSize(gFclDsmQueueMgr.sqPacks[0].pSqAuxDataQueue), opCode));
            return FALSE;
        }
    }

    // pHlbaQueue
    // pEcConfigQueue

    #endif

    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief Media side Process Job

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint8_t Media_ProcessJob(void)
{
    FioJob_t*    pJob = NULL;
    Paa_t        paa;
    uint16_t     idx;
    uint32_t     cacheSize;

    uint32_t byteCount, blockCnt;
    uint64_t copySrc, copyDest;
    bool     DmacGenBcrc;
    Error_t error = cEcNoError;

    pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);

    #if (LOADER == DISABLE)
    if (pJob->reqHdr.op == cReqMediaDmacZeroBuf)
    {
        if (XOR_CQ_FREE_FASTPEEK())
        {
            #if ((LOADER != DISABLE))
            //Fio_PopJob(FIO_JOB_POOL_WAIT);
            Fio_PopSpecificJob(pJob, FIO_JOB_POOL_WAIT);
            #endif

            uint32_t Xorcnt = DeviceDataFormat_GetHlbuTotalSize(pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux);
            uint32_t nsId = pJob->sq.nsId + 1;
            copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
            copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2)) + (pJob->sq.cbcnt * Xorcnt);

            cacheSize   = gAuFmtSize[pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux];
            byteCount   = (pJob->sq.paaCnt * cacheSize) - (pJob->sq.cbcnt * Xorcnt);
            blockCnt    = 1;
            DmacGenBcrc = FALSE;

            while(byteCount)
            {
                if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
                {
                    error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, Xorcnt, blockCnt, DmacGenBcrc, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, nsId);
                    if (error == cEcNoError)
                    {
                        copyDest += Xorcnt;
                        byteCount -= Xorcnt;

                        pJob->sq.cbcnt++;
                    }
                    HalXor_UpdateJobStatus(pXorQueueMgr);
                }
                else
                {
                    FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
                    return TRUE;
                }
            }
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            if (error)
                D_PRINTF("ZeroBuf XOR Errrrrrrrrrrrr\n");
        }
        else
        {
            FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
            return TRUE;
        }
    }
    else if (pJob->reqHdr.op == cReqMediaDmacWriteBuf)
    {
        if (XOR_CQ_FREE_FASTPEEK())
        {
            #if ((LOADER != DISABLE))
            //Fio_PopJob(FIO_JOB_POOL_WAIT);
            Fio_PopSpecificJob(pJob, FIO_JOB_POOL_WAIT);
            #endif
            copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
            copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2));
            cacheSize = gFcl.flcEcuAuFmtInfo[pJob->reqHdr.auFmt].ecuFmtHlbuSize;
            byteCount = (pJob->sq.paaCnt * cacheSize);
            error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, byteCount, 1, 0, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, 0);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            if (error)
                D_PRINTF("WBuf XOR Errrrrrrrrrrrr\n");
        }
        else
        {
            FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
            return TRUE;
        }
    }
    else
    #endif
    {
        if ((gFclCmdUsedCnt < MAX_NUM_OF_FCL_CMD) && (gActiveDie[pJob->reqHdr.die] < MAX_ACTIVE_DIE_CNT))
        {
            if (Media_IssueJob(pJob))
            {
                FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
                return TRUE;
            }
        }
        else
        {
            //D_PRINTF("[BE%d ] Insufficient Fcl, OP|0x%02x\n", HalCpu_GetCoreId(), pJob->reqHdr.op);
            FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
            return TRUE;
        }
    }

    return FALSE;
}

//-----------------------------------------------------------------------------
/**
    Media -Process Issue Job to FclCmd

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
Error_t Media_IssueJob(FioJob_t* pJob)
{
    Error_t   error          = cEcNoError;
    FclCmd_t* pFclCmd        = NULL;
    uint32_t  opCode         = pJob->reqHdr.op;
    uint32_t  die            = pJob->reqHdr.die;
    uint32_t  sqPendingDwCnt = 0;

    ///< TODO Get FclCmd
    if (Media_CheckDsmSqSize(opCode))
    {
        #if ((RR_SOFT_DECODE == TRUE) && (RR_TLC_FSB == TRUE))
        pFclCmd = ((opCode == cReqMediaFSBReadRetry) && (gDeepRetryNum != 0)) ? ((FclCmd_t*) &gFcl.fclCmd[pJob->fclIdx]) : Fcl_GetFclCmd();
        #else
        pFclCmd = Fcl_GetFclCmd();
        #endif

        if (!pFclCmd) return cEcOutOfResources;
    }
    else
    {
        return cEcOutOfResources;
    }

    ///< TODO Fill FclCmd
    if (opCode <= cReqMediaCmdTypeReadEnd)
    {
        MediaBuildReadReq(pJob, pFclCmd);

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        if (pJob->reqHdr.status & FIO_S_ASSERT_ERR)
        {
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            Fcl_ReleaseFclCmd(pFclCmd);
            Debug_Log(cLogMediaError, cLogInfo, (" Media_Detect_Invalid_para MEDIA_BYPASS_ASSERT \n"));
            return cEcNoError;
        }
        #endif

        if (pFclCmd->pMediaCtx->ssdResourceLink)
            MediaBuildBuffer(pJob, pFclCmd);

        #if (LOADER == DISABLE)
        #if (MEDIA_DRR_ENABLE == TRUE)
        if (opCode >= cReqMediaReadLowPriority)
            gInternalReadPushed[die / (SCHED_BE_CPU_NUM)]++;
        #else
        if (opCode >= cReqMediaReadLowPriority)
            gJobScheduler[die / (BE_CPU_NUM)].fctLowPriCnt++;
        #endif
        #endif

    }
    else if (opCode <= cReqMediaCmdTypeWriteEnd)
    {
        MediaBuildWriteReq(pJob, pFclCmd);

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        if (pJob->reqHdr.status & FIO_S_ASSERT_ERR)
        {
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            Fcl_ReleaseFclCmd(pFclCmd);
            Debug_Log(cLogMediaError, cLogInfo, (" Media_Detect_Invalid_para MEDIA_BYPASS_ASSERT \n"));
            return cEcNoError;
        }
        #endif

        MediaBuildBuffer(pJob, pFclCmd);

        #if (LOADER == DISABLE)
        #if (MEDIA_DRR_ENABLE == TRUE)
        gProgErasePushed[die / (SCHED_BE_CPU_NUM)]++;
        #else
        gJobScheduler[die / (BE_CPU_NUM)].fctWriteEraseCnt++;
        #endif
        #endif

        // Insert AUX Data by AUX Queue
        if (pFclCmd->pMediaCtx->MMH == cMMHAuxQueue)
        {
            MediaIssueAuxQueue(pFclCmd, pJob);
        }
    }
    else if (opCode <= cReqMediaCmdTypeEraseEnd)
    {
        MediaBuildEraseReq(pJob, pFclCmd);

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        if (pJob->reqHdr.status & FIO_S_ASSERT_ERR)
        {
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            Fcl_ReleaseFclCmd(pFclCmd);
            Debug_Log(cLogMediaError, cLogInfo, (" Media_Detect_Invalid_para MEDIA_BYPASS_ASSERT \n"));
            return cEcNoError;
        }
        #endif

        #if (LOADER == DISABLE)
        #if (MEDIA_DRR_ENABLE == TRUE)
        gProgErasePushed[die / (SCHED_BE_CPU_NUM)]++;
        #else
        gJobScheduler[die / (BE_CPU_NUM)].fctWriteEraseCnt++;
        #endif
        #endif

    }
    else
    {
        D_PRINTF("[BE%d] Invalid OP code fid:%d op:%d\n", HalCpu_GetCoreId(), pJob->fid, pJob->reqHdr.op);

        #if (MEDIA_TRACELOG)
        Media_TraceLogRecordReadUnexpectedError(pJob, NULL, 0x01);
        #endif
        #if (MEDIA_BYPASS_ASSERT == TRUE)
        pJob->error = cIoStateInvalid;
        pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
        Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
        Fcl_ReleaseFclCmd(pFclCmd);
        Debug_Log(cLogMediaError, cLogInfo, (" Media_Detect_Invalid_para MEDIA_BYPASS_ASSERT \n"));
        return cEcNoError;
        #else
        ASSERT(FALSE);
        #endif
    }

    #if ((LOADER == DISABLE) && (MEDIA_TRACK_JOB_TIME))
    gMediaTime[pJob->fid].op    = opCode;
    gMediaTime[pJob->fid].tick  = HalCpu_ReadPerformanceCounter();
    gMediaTime[pJob->fid].die   = pJob->reqHdr.die;
    gMediaTime[pJob->fid].time  = 0;
    #endif

    ///< TODO FILL DSM SQ
    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);

    #if (RR_TLC_FSB == TRUE)
    if ((opCode != cReqMediaHSBReadRetry) && (opCode != cReqMediaFSBReadRetry))
    #else
    if (opCode != cReqMediaHSBReadRetry)
    #endif
    {
        if (sqPendingDwCnt == 0)
        {
            #if (MEDIA_TRACELOG)
            Media_TraceLogRecordReadUnexpectedError(pJob, NULL, 0x02);
            #endif
            #if (MEDIA_BYPASS_ASSERT == TRUE)
            pJob->error = cIoStateInvalid;
            pJob->reqHdr.status |= FIO_S_ASSERT_ERR;
            Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
            Fcl_ReleaseFclCmd(pFclCmd);
            D_PRINTF("[BE%d ] Media_Detect_Invalid_para MEDIA_BYPASS_ASSERT OP|%d sqPendingDwCnt|%d\n", HalCpu_GetCoreId(), pFclCmd->nandOp, sqPendingDwCnt);
            return cEcNoError;
            #else
            ASSERT(0);
            #endif
        }

        ///< TODO Update DSM SQ
        error = HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);
        if (error != cEcNoError)
        {
            D_PRINTF("[BE%d ] error|%x OP|%d sqPendingDwCnt|%d\n", HalCpu_GetCoreId(), error, pFclCmd->nandOp, sqPendingDwCnt);
            ASSERT(0); // HW FATAL ERROR
        }
    }

    gFioJobInfo->jobIssueCnt++;
    gActiveDie[die]++;

    #if (MEDIA_DRR_ENABLE == FALSE)
    gJobScheduler[die / (BE_CPU_NUM)].fctTotalCnt++;
    #endif

    return cEcNoError;
}

#if (LOADER  == DISABLE)
//-----------------------------------------------------------------------------
/**
    Media -Process Send Back IPCC Msg when Sub Req Complete

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static inline void Media_CompleteReq(void)
{
    FioJob_t   *pJob;
    uint32_t    cpuId;
    MsgReqCq_t* pEntry = NULL;
    uint8_t     localQID;
    uint8_t     qCmdCmt[cBeIpcNumberOfSq] = {0};

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
    {
        pJob  = gFioJobInfo->head[FIO_JOB_POOL_DONE];

        #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
        if (NPD_REFRESH_REQ_CHECK(pJob))
            break;
        #endif

        cpuId = pJob->reqHdr.cpuId;
        if (cpuId == CPU_FUNC_DATA0_MAIN)
        {
            localQID = cBeDa0_SqReqCmd;
        }
        else if (cpuId == CPU_FUNC_DATA1_MAIN)
        {
            localQID = cBeDa1_SqReqCmd;
        }
        else if (cpuId == CPU_FUNC_LUT_MAIN)
        {
            localQID = cBeLut_SqReqCmd;
        }
        else if (cpuId == CPU_FUNC_BUFF_MAIN)
        {
            localQID = cBeBuffer_SqReqCmd;
        }
        else if (cpuId == MEDA_CORE_ID)
        {
            uint32_t opCode = pJob->reqHdr.op;
            #if (NAND_TEMPERATURE_DETECT == TRUE)
            if(opCode == cReqMediaReadNandTemperature)
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
                Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);
            }
            #endif
            #if (NPD_FEATURE_ENABLE)
            if (opCode >= cReqMediaNpdPatrolRead && opCode <= cReqMediaNpdTouchRead)
            {
                #if (MEDIA_BYPASS_ASSERT == TRUE)
                if (pJob->reqHdr.status & FIO_S_ASSERT_ERR)
                {
                    Npd_Invalid_ByPass2LUT(pJob);
                }
                else
                #endif
                {
                    gMediaNpdJobDone[opCode - cReqMediaNpdPatrolRead](pJob);
                }
            }
            #endif
            continue; // BE Job is not send back to IPC
        }
        else if (cpuId == CPU_FUNC_EXTRA_MAIN)
        {
            localQID = cBeEx_SqTraceLogNandAccess;

            MsgReqCq_t cMsg;
            Error_t error = cEcNoError;

            cMsg.reqHdr = pJob->reqHdr;
            cMsg.error  = pJob->reqHdr.status;
            cMsg.rsvd   = pJob->sq.cmdIdx;

            cMsg.reqHdr.cpuId = (_CPU_FUNC_);

            error = MediaIpc_SendReqTracelogMsg(localQID, (void *)&cMsg, sizeof(MsgReqCq_t));
            if (error != cEcNoError)
            {
                // D_PRINTF("[TRLOG]Media_CompleteReq Assert\n");
            }
            pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);

            // D_PRINTF("[TRLOG]Media_CompleteReq End cpuId %d\n",cMsg.reqHdr.cpuId);
            continue;
        }
        else
        {
            Debug_Log(cLogMedia, cLogError, ("[MEDA] wrong cpuId:%d op:%d\n", pJob->reqHdr.cpuId, pJob->reqHdr.op));
            ASSERT(0);
        }

        if ((pEntry = (MsgReqCq_t*)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
        {
            pEntry->reqHdr = pJob->reqHdr;
            pEntry->error  = pJob->error;

            qCmdCmt[localQID]++;

            pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
            Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
        }
        else
        {
            gMediaNoIpccCnt++;
            break;
        }

        pEntry = NULL;
    }

    for (uint8_t qIndex = 0; qIndex < cBeIpcNumberOfSq; qIndex++)
    {
        if (qCmdCmt[qIndex])
        {
            HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[qIndex], sizeof(MsgReqCq_t) * qCmdCmt[qIndex]);
        }
    }
}

#if (NPD_FEATURE_ENABLE)
//----------------------------------------------------------------------------
/**
    @brief Media side Process Npd Job

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void Media_ProcessNpdJob(void)
{
    if (gMedaNpdInfo.issCnt[gNpdOpIdx] < gMedaNpdInfo.weight[gNpdOpIdx])
    {
        gMediaNpdJobInit[gNpdOpIdx]();
    }

    #if((NPD_FEATURE_ENABLE) && (MEDIA_TRACELOG))
    if (gNpdFeatureState.update.status)
    {
        Npd_TraceLog_Update(cRunTimeSet);
    }
    #endif
}
#endif

#if (XOR_CQ_ENABLE_CPU == TRUE)
//-----------------------------------------------------------------------------
/**
    Media - Process Xor Command Queue completion

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void Media_ProcXorCmplt(void)
{
    if (XOR_CQ_ACT)
    {
        HalXor_UpdateJobStatus(pXorQueueMgr);
    }

    #if (XOR_DBGMODE == TRUE)   //Background test xor operation (fill/copy/compare)
    static  uint32_t addrestOfst = 0;
    Error_t error = cEcNoError;
    uint64_t testAddr0, testAddr1;
    uint32_t pattern = RANDOM(DWORD_MASK);
    uint32_t byteCount;
    static  bool     firstFillData = TRUE;
    static  uint8_t  round = 0;

    testAddr0  = (uint64_t)gXorTestAddr0;
    testAddr1  = (uint64_t)gXorTestAddr1;

    if (firstFillData == TRUE && XOR_CQ_FREE_FASTPEEK() >= 2)
    {
        byteCount  = 0x3F00000;
        HalXor_ProcReq(cXorPatternFillCmd, 0, 0, testAddr0, byteCount, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);
        HalXor_ProcReq(cXorPatternFillCmd, 0, 0, testAddr1, byteCount, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);
        firstFillData = FALSE;
    }
    else if (XOR_CQ_FREE_FASTPEEK())
    {
        byteCount    = 64;
        addrestOfst += byteCount;
        if (addrestOfst >= 0x3F00000) addrestOfst = 0;
        if (++round >= 3) round = 0;

        testAddr0 += addrestOfst;
        testAddr1 += addrestOfst;

        if (round % 3 == 0)
        {
            error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, testAddr0, byteCount, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);
        }
        else if (round % 3 == 1)
        {
            error = HalXor_ProcReq(cXorCopyCmd, testAddr0, 0, testAddr1, byteCount, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);
        }
        else
        {
            error = HalXor_ProcReq(cXorCompareCmd, testAddr0, testAddr1, 0, byteCount, 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);
        }

        if (error != cEcNoError)
        {
            D_PRINTF("[XOR ] Error Clu|%d Core|%d addr1|%x%x addr2|%x%x size|%x Pattern|%x\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()
                    , U64_TO_U32_H(testAddr0), U64_TO_U32_L(testAddr0)
                    , U64_TO_U32_H(testAddr1), U64_TO_U32_L(testAddr1)
                    , byteCount, pattern);
        }
    }
    #endif
}

void Media_ProcXorCb(void* argv)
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
            if (pXorJob->jobParam.error != cEcNoError)
            {
                Debug_Log(cLogXor, cLogInfo, ("[XOR ] Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern));
            }
            FioJob_t*  pJob = (FioJob_t*)pXorJob->jobParam.plocalMsg;
            uint32_t   result;
            uint8_t    localQID;
            MsgReqCq_t* pEntry;
            uint32_t Xorcnt = DeviceDataFormat_GetHlbuTotalSize(pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux);
            uint32_t cacheSize   = gAuFmtSize[pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux];
            pJob->reqHdr.status = 0;
            pJob->error = 0;

            if (pJob->reqHdr.op == cReqMediaDmacZeroBuf)
            {
                pJob->xordonecnt++;
            }

            if ((pJob->reqHdr.op != cReqMediaDmacZeroBuf) || ((pJob->reqHdr.op == cReqMediaDmacZeroBuf) && (pJob->sq.cbcnt == (pJob->sq.paaCnt * (cacheSize / Xorcnt))) && (pJob->xordonecnt == (pJob->sq.paaCnt * (cacheSize / Xorcnt)))))
            {
                if (pJob->reqHdr.cpuId == CPU_FUNC_DATA0_MAIN)
                {
                    localQID = cBeDa0_SqReqCmd;
                }
                else if(pJob->reqHdr.cpuId == CPU_FUNC_DATA1_MAIN)
                {
                    localQID = cBeDa1_SqReqCmd;
                }
                else if(pJob->reqHdr.cpuId == CPU_FUNC_LUT_MAIN)
                {
                    localQID = cBeLut_SqReqCmd;
                }
                else if(pJob->reqHdr.cpuId == CPU_FUNC_BUFF_MAIN)
                {
                    localQID = cBeBuffer_SqReqCmd;
                }
                else
                {
                    D_PRINTF("[MED] wrong cpuid:%d\n", pJob->reqHdr.cpuId);
                    ASSERT(0);
                }

                if ((pEntry = (MsgReqCq_t*)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[localQID], sizeof(MsgReqCq_t))) != NULL)
                {
                    // MEM_COPY((uint8_t*)(&((MsgReqSq_t*)pEntry)->error), (uint8_t*)(&(pJob->error)) , sizeof(Error_t));
                    // MEM_COPY((uint8_t*)(&((MsgReqSq_t*)pEntry)->reqHdr), (uint8_t*)(&(pJob->reqHdr)), sizeof(FioReqHeader_t));
                    pEntry->reqHdr = pJob->reqHdr;
                    pEntry->error  = pJob->error;
                    pJob->sq.cbcnt   = 0;
                    pJob->xordonecnt = 0;
                    HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[localQID], sizeof(MsgReqCq_t));
                    Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
                }
                else
                {
                    pJob->sq.cbcnt   = 0;
                    pJob->xordonecnt = 0;
                    Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
                }
            }
            break;
        }
        case cXorCompareCmd:
        {
            if (pXorJob->jobParam.error == cEcMisCompare)
            {
                D_PRINTF("[BE%d ] Xor Compare result is miscompare Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x\n",HalCpu_GetCoreId() ,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount);
            }
            else if (pXorJob->jobParam.error == cEcError)
            {
                D_PRINTF("[BE%d ] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      HalCpu_GetCoreId(), pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern);
            }
            else if (pXorJob->jobParam.error == cEcNoError)
            {
                D_PRINTF("[BE%d ] Xor Compare PASS Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x\n", HalCpu_GetCoreId(),
                         pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                         pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                         pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                         pXorJob->jobParam.byteCount);
            }
            break;
        }
        case cXorGeneralCmd:
        {
            //D_PRINTF("[BE%d ] Xor general Done\n",HalCpu_GetCoreId());
            break;
        }
        case cXorBitCountCmd:
        {
            if (pXorJob->jobParam.callBackArg[0] == INVALID_XOR_COUNT_NUM)
            {
                D_PRINTF("[BE%d ] Xor bit count Command fail\n",HalCpu_GetCoreId());
            }
            //D_PRINTF("[BE%d ] Xor bit count Command result is %d\n",HalCpu_GetCoreId(), pXorJob->jobParam.callBackArg[0]);
            break;
        }
        case cXorPatternFillCmd:
        {
            if (pXorJob->jobParam.error == cEcError)
            {
                D_PRINTF("[BE%d ] Xor Error handle pass OP|%d Src1|%2x%x Src2|%2x%x Dest|%2x%x size|%x Pattern|%x\n",
                      HalCpu_GetCoreId(), pXorJob->jobParam.cmdType,
                      pXorJob->jobParam.src1AddrH, pXorJob->jobParam.src1AddrL,
                      pXorJob->jobParam.src2AddrH, pXorJob->jobParam.src2AddrL,
                      pXorJob->jobParam.destAddrH, pXorJob->jobParam.destAddrL,
                      pXorJob->jobParam.byteCount, pXorJob->jobParam.pattern);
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

void Media_SendPlpMarker(uint8_t markerID)
{
    bool  success = FALSE;
    void* pEntry  = NULL;

     do
     {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[cBeHp_SqPlpMrk], sizeof(PlpMarkerInfo_t))) != NULL)
        {
            ((PlpMarkerInfo_t*)pEntry)->id        = markerID;
            ((PlpMarkerInfo_t*)pEntry)->timeDelta = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
            HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[cBeHp_SqPlpMrk], sizeof(PlpMarkerInfo_t));
            Debug_Log(cLogSpor, cLogDebug, ("[MRK ] Send marker|%d time|%d\n", ((PlpMarkerInfo_t*)pEntry)->id, ((PlpMarkerInfo_t*)pEntry)->timeDelta));
            success = TRUE;
        }
     } while (!success);
}

#if (MEDIA_DRR_ENABLE == TRUE)
static void Media_PlpFreezeDrrJob(void)
{
    uint16_t die, qIdx;
    uint8_t  domainIdx;
    for (die = 0; die < gDrrMaxDie; die++)
    {
        // domain 0 - 3
        for (domainIdx = 0; domainIdx < DRR_DOMAIN_COUNT; domainIdx++)
        {
            if (gpDrrDieDomainInfo[die].jobCnt[domainIdx])
            {
                // Debug_Log(cLogSpor, cLogInfo, ("[SPOR] dmn|%01x Cnt|%01x\n", domainIdx, gpDrrDieDomainInfo[die].jobCnt[domainIdx]));
            }

            while (gpDrrDieDomainInfo[die].jobCnt[domainIdx])
            {
                FioJob_t* pJob = Drr_DomainPopJob(die, domainIdx);
                Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
            }
        }
        // queue 128 - 0
        if (gpDrrDieQueueInfo[die].dieJobCnt)
        {
            // Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Die|%04x QueueCnt|%x\n", die, gpDrrDieQueueInfo[die].dieJobCnt));
            qIdx = (DRR_QUEUE_COUNT - 1);
            while (qIdx >= 0)
            {
                FioJob_t* pJob;
                uint32_t queueBmp;

                if (qIdx != DRR_WRITE_Q_IDX)
                {
                    while ((gpDieQueueBmp[die].queueBmp[qIdx >> 5u]) & (BIT(qIdx & 0x1F)))
                    {
                        FioJob_t* pJob = Drr_PopJob(die, qIdx);
                        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
                    }
                }
                else
                {
                    while ((gpDieQueueBmp[die].queueBmp[DRR_WRITE_Q_GROUP_IDX]) & (BIT(0u)))
                    {
                        FioJob_t* pJob = Drr_PopJob(die, qIdx);
                        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
                    }
                }
                if (qIdx == 0) break;
                qIdx--;
            }
        }
        ASSERT(gpDrrDieQueueInfo[die].dieJobCnt == 0);
    }
}
#else
static void Media_PlpFreezeSchJob(uint8_t queue)
{
    FioJob_t* pJob;
    uint16_t  die;
    for (die = 0; die < (SCHEDULER_MAX_CNT); die++)
    {
        while(gJobScheduler[die].queueInfo.queueCnt[queue])
        {
            pJob = Scheduler_PopJob(die, queue);
            Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
        }
    }
}
#endif

static void Media_PlpFreezeJob(void)
{
    // Clean urgent pool
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT])
    {
        FioJob_t* pJob;
        pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);
        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
    }

    // clean DRR or scheduler job
#if (MEDIA_DRR_ENABLE == TRUE)
    Media_PlpFreezeDrrJob();
#else
    Media_PlpFreezeSchJob(cReadHigh);
    Media_PlpFreezeSchJob(cWriteErase);
    Media_PlpFreezeSchJob(cReadLow);
#endif

    // clean wait pool
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        FioJob_t* pJob;
        pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
    }
#if (MEDIA_DRR_ENABLE == TRUE)
    // check all clean
    ASSERT(!(Media_CheckDrrDomain()));
    ASSERT(!(Media_CheckDrrQueue()));

    // Reset DRR LowerDomainIdx
    MEM_SET(gLowerDomainIdx, DRR_DOMAIN_COUNT, sizeof(uint8_t) * gDrrMaxDie);
#endif
}

static void Media_PlpFioProcRead()
{
    FioJob_t* pJob;
    uint32_t  reqCnt, destPool, popCnt = 0;

    // Release host read first
    reqCnt = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE];
    while (reqCnt--)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREEZE);
        destPool = FIO_JOB_POOL_FREEZE;
        if ((pJob->reqHdr.cpuId == CPU_FUNC_DATA0_MAIN || pJob->reqHdr.cpuId == CPU_FUNC_DATA1_MAIN) && \
            (pJob->reqHdr.readFlowCtrl == cXferFwll))
        {
            if (popCnt++ < FIO_PLP_JOB_RSVD)
            {
                Debug_Log(cLogSpor, cLogDebug, ("popCnt|%d OP|%d\n", popCnt, pJob->reqHdr.op));
                destPool = FIO_JOB_POOL_WAIT;
            }
        }
        Fio_PushJob(destPool, pJob);
    }

    // If no host read job, release GC read
    if (popCnt == 0)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[SPOR] Release GC Read\n"));
        reqCnt = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE];
        while (reqCnt--)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREEZE);
            destPool = FIO_JOB_POOL_FREEZE;
            if (pJob->reqHdr.cpuId == CPU_FUNC_BUFF_MAIN && pJob->sq.css == BUFF2BE_GCREAD)
            {
                if (popCnt++ < FIO_PLP_JOB_RSVD)
                {
                    Debug_Log(cLogSpor, cLogDebug, ("popCnt|%d OP|%d\n", popCnt, pJob->reqHdr.op));
                    destPool = FIO_JOB_POOL_WAIT;
                }
            }
            Fio_PushJob(destPool, pJob);
        }

    }
}

static void Media_PlpFreeFioChk(void)
{
    FioJob_t* pJob;

    ASSERT(gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT] == 0);

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] <= 0 || gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);

            #if (MEDIA_DRR_ENABLE)
            if (Drr_JobClassify(pJob))
            #else
            if (Scheduler_IssueJob(pJob))
            #endif
            {
                FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
                break;
            }
        }

        Media_ProcXorCmplt();
        while(Fcl_HandleIoCmdCompletion()){}
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])
        {
            Media_CompleteReq();
        }
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] == 0)
        {
            Media_PlpFioProcRead();
        }
    }
}

static void Media_PlpHandleIPCC(void)
{
    MsgReqSq_t* pMsg;
    FioJob_t*   pJob;
    uint8_t     idx;

    #if (PLP_PARTIAL_DEBUG)
    Debug_Log(cLogSpor, cLogInfo, ("[MEDA] Handle IPCC start\n"));
    #endif
    Media_SendPlpMarker(PlpMrkWaitIPCCStart);
    while ((pMsg = (MsgReqSq_t*)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cBufferBe_CqReqCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        Media_PlpFreeFioChk();
        pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
        FIO_JobInit(pJob);
        MEM_COPY((uint8_t*)(&(pJob->reqHdr)), (void*)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
        pJob->reqHdr.status = 0;

        // Debug_Log(cLogMedia, cLogInfo, ("[MED] Rid|%3d Op|%2d\n", pJob->reqHdr.rid, pJob->reqHdr.op));
        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);

        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cBufferBe_CqReqCmd], sizeof(MsgReqSq_t));
    }



    while ((pMsg = (MsgReqSq_t*)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqReqCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        Media_PlpFreeFioChk();
        pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
        FIO_JobInit(pJob);
        MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
        pJob->reqHdr.status = 0;

        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);

        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqReqCmd], sizeof(MsgReqSq_t));
    }

#if (NPD_FEATURE_ENABLE)
    if ((pMsg = (MsgReqSq_t *)HALIPCC_PEEK_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        if (pMsg->reqHdr.op == cReqMediaNpdPatrolRead)
        {
            // Debug_Log(cLogMedia, cLogDebug, ("[Media Patrol read Blk\n"));
            Npd_PatrolReadGetReqest(pMsg);
        }
        else if (pMsg->reqHdr.op == cReqMediaNpdSyncRefreshDone)
        {
            // D_PRINTF("[NPD] Media Sync Refresh Done\n");
            gNpdRefreshProc = FALSE;
        }
        #if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
        else if (pMsg->reqHdr.op == cReqMediaNpdPrPowerOnDone)
        {
            gNpdStartIdx = cNpdOp_ReadBack;

            Debug_Log(cLogMedia, cLogInfo, ("[NPD] PR PowerOn Completed\n"));
        }
        #endif
        HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t));
        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t));
    }
    #endif

    #if (PLP_PARTIAL_DEBUG)
    Debug_Log(cLogSpor, cLogInfo, ("[MEDA] Handle IPCC done\n"));
    #endif
    Media_SendPlpMarker(PlpMrkWaitIPCC);
}

#if (!((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
static void Media_PlpChkP2L(FioJob_t* pJob)
{
    FioJob_t* pJobChk;
    FioJob_t* pJobPop;
    uint16_t pu, ru, page, puChk, ruChk, pageChk, css, stream, streamChk;
    bool     pop = FALSE;

    pu     = pJob->reqHdr.die;
    ru     = pJob->sq.paaL.ru;
    page   = pJob->sq.paaL.page;
    css = (pJob->sq.gcP2l == TRUE) ? BUFF2BE_GCWRITE : BUFF2BE_WRITE;
    stream = (css == BUFF2BE_GCWRITE) ? GC_STREAM_ID : SRU_NODE_STRM(ru);
    D_PRINTF("P2L PU|%03x RU|%04x P|%04x css|%d st|%d\n", pu, ru, page, css, stream);
    pJobChk = gFioJobInfo->head[FIO_JOB_POOL_FREEZE]; // check from head
    // pJobChk = pJob->next;
    while (pJobChk != NULL)
    {
        puChk   = pJobChk->reqHdr.die;
        ruChk   = pJobChk->sq.paaL.ru;
        pageChk = pJobChk->sq.paaL.page;
        streamChk = (css == BUFF2BE_GCWRITE) ? GC_STREAM_ID : SRU_NODE_STRM(ruChk);
        pop = FALSE;
        if ((pJobChk->sq.css == css) && (puChk == pu) && (streamChk == stream))
        {
            if (ruChk == ru)
            {
                if (pageChk < page) pop = TRUE;
            }
            else
            {
                D_PRINTF("Across PU|%03x RU|%04x.%04x P|%04x.%04x\n", puChk, ruChk, ru, pageChk, page);
                if (pageChk > page)
                {
                    pop = TRUE;
                }
                else
                {
                    D_PRINTF("PU|%03x RU|%04x.%04x P|%04x.%04x\n", puChk, ruChk, ru, pageChk, page);
                }
            }
        }
        if (pop)
        {
            pJobPop = pJobChk;
            pJobChk = pJobChk->next;
            Fio_PopSpecificJob(pJobPop, FIO_JOB_POOL_FREEZE);
            Fio_PushJob(FIO_JOB_POOL_WAIT, pJobPop);
            D_PRINTF("POP PU|%03x RU|%04x P|%04x\n", puChk, ruChk, pageChk);
        }
        else
        {
            pJobChk = pJobChk->next;
        }
    }
}
#endif
static void Media_PlpFilterJob(void)
{
    FioJob_t* pJob;
    FioJob_t* pJobPop;

    // wait smGcLastBufIdx set
    while (smGcLastBufIdx == WORD_MASK){__nop();}
    #if (PLP_PARTIAL_DEBUG)
    D_PRINTF("[MED] smGcLastBufIdx|0x%x\n", smGcLastBufIdx);
    #endif

    pJob   = gFioJobInfo->head[FIO_JOB_POOL_FREEZE];
    while (pJob != NULL)
    {
        if (pJob->reqHdr.op == cReqMediaWriteSlc && MED_CHECK_LUT_CSS(pJob->sq.css))
        {
            pJobPop = pJob;
            pJob    = pJob->next;
            Fio_PopSpecificJob(pJobPop, FIO_JOB_POOL_FREEZE);
            Fio_PushJob(FIO_JOB_POOL_WAIT, pJobPop);
        }
        else if (pJob->reqHdr.op == cReqMediaWrite && MED_CHECK_BUF_CSS(pJob->sq.css))
        {
            #if (!((_NAND_TYPE_ == NAND_3DTLC_4PL) && (CHK_FW_TYPE(FW_AGING))))
            // if (pJob->sq.css == BUFF2BE_P2LWRITE && pJob->sq.gcP2l == TRUE)
            // {
            //     // if P2L write, flush before write
            //     Media_PlpChkGcP2L(pJob);
            // }
            if (pJob->sq.css == BUFF2BE_P2LWRITE)
            {
                // if P2L write, flush before write
                Media_PlpChkP2L(pJob);
            }
            #endif
            pJobPop = pJob;
            pJob    = pJob->next;
            Fio_PopSpecificJob(pJobPop, FIO_JOB_POOL_FREEZE);
            if (pJob->sq.css == BUFF2BE_PARITYWRITE)
            {
                Fio_PushJob(FIO_JOB_POOL_PARITY, pJobPop);
            }
            else
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT,   pJobPop);
            }
        }
        else if (pJob->reqHdr.op == cReqMediaReadGc && pJob->sq.gcBufIdx == smGcLastBufIdx)
        {
            pJobPop = pJob;
            pJob    = pJob->next;
            Fio_PopSpecificJob(pJobPop, FIO_JOB_POOL_FREEZE);
            Fio_PushJob(FIO_JOB_POOL_FREE, pJobPop);
            smPlpBufFreCnt[MEDA_NUMBER]++; // avoid gMediaReqCnt no match at wait BE done
            Debug_Log(cLogSpor, cLogDebug, ("MEDA id|%x CSS|%x buf|%x\n", pJobPop->reqHdr.rid, pJobPop->sq.css, pJobPop->sq.gcBufIdx));
        }
        else
        {
            pJob    = pJob->next;
        }
    }
    #if (PLP_PARTIAL_DEBUG)
    Debug_Log(cLogSpor, cLogInfo, ("[MEDA] PlpFilterJob done WAIT|%x Freeze|%x\n", gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT], gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE]));
    #endif
    Media_SendPlpMarker(PlpMrkFilterJob);
}
#if (MEDIA_DRR_ENABLE == TRUE)
static bool Media_CheckDrrQueue(void)
{
    uint16_t die, qIdx;
    uint8_t  domainIdx;

    for (die = 0; die < gDrrMaxDie; die++)
    {
        if (gpDrrDieQueueInfo[die].dieJobCnt)
        {
            return TRUE;
        }
    }
    return FALSE;
}

static bool Media_CheckDrrDomain(void)
{
    uint16_t die, qIdx;
    uint8_t  domainIdx;

    for (die = 0; die < gDrrMaxDie; die++)
    {
        for (domainIdx = 0; domainIdx < DRR_DOMAIN_COUNT; domainIdx++)
        {
            if (gpDrrDieDomainInfo[die].jobCnt[domainIdx])
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
#else
static bool Media_CheckSchQueue(void)
{
    for (uint8_t queue = cReadHigh; queue < cSchedulerQueueCnt; queue++)
    {
        for (uint16_t die = 0; die < (SCHEDULER_MAX_CNT); die++)
        {
            if (gJobScheduler[die].queueInfo.queueCnt[queue])
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
#endif

static void Media_FreezePoolCnt(void)
{
    FioJob_t* pJob;
    uint16_t reqCnt;
    uint32_t rrInFreezeCnt = 0;

    reqCnt = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE];
    while (reqCnt--)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREEZE);
        if (pJob->fid < FIO_MAX_JOB_NUM) // not RR jobs
        {
            if (pJob->reqHdr.cpuId == CPU_FUNC_LUT_MAIN)
            {
                smPlpLutFreCnt[MEDA_NUMBER]++;
            }
            else if (pJob->reqHdr.cpuId == CPU_FUNC_BUFF_MAIN)
            {
                smPlpBufFreCnt[MEDA_NUMBER]++;
            }
        }
        else
        {
            rrInFreezeCnt++;
        }
        Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
    }
    if (rrInFreezeCnt)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[MEDA] RR|%d in Freeze\n", rrInFreezeCnt));
    }
    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_PARITY])
    {
        smPlpBufParityCnt[MEDA_NUMBER] = gFioJobInfo->jobCnt[FIO_JOB_POOL_PARITY];
        Debug_Log(cLogSpor, cLogInfo, ("[MEDA] PC|%d\n", gFioJobInfo->jobCnt[FIO_JOB_POOL_PARITY]));
    }

    // Buffer RR check
    if (gRRJobCnt[RR_JOB_POOL_BUSY])
    {
        FioJob_t* pJob;
        pJob = pRRInfo->head[RR_JOB_POOL_BUSY];
        ASSERT(pJob != NULL);
        do
        {
            if (pJob->reqHdr.cpuId == CPU_FUNC_BUFF_MAIN)
            {
                smPlpBufRRCnt[MEDA_NUMBER]++;
            }
            pJob = pJob->next;
        } while (pJob != NULL);
        Debug_Log(cLogSpor, cLogInfo, ("[MEDA] RR|%d.%d\n", gRRJobCnt[RR_JOB_POOL_BUSY], smPlpBufRRCnt[MEDA_NUMBER]));
    }
}

static void Media_PlpProcParityFlush(void)
{
    FioJob_t* pJob;
    uint16_t reqCnt;

    reqCnt = gFioJobInfo->jobCnt[FIO_JOB_POOL_PARITY];
    while (reqCnt--)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_PARITY);
        Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
    }
}

static void Media_PlpWaitAllCmd(void)
{
    TimerTick_t waitDoneTick = HalTimer_ReadGlobalTimerTick();
    FioJob_t*   pJob;
    bool        enableDump = TRUE;
    uint8_t     beId, markCnt = 0;

    #if (PLP_PARTIAL_DEBUG)
    Debug_Log(cLogSpor, cLogInfo, ("[MEDA] jD|%x, jI|%x, CW|%02x, CD|%02x\n",
    gFioJobInfo->jobDoneCnt, gFioJobInfo->jobIssueCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT],
    gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE]));
    #endif

    Media_ProcXorCmplt();
    if ((gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] + gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE]) < FIO_PLP_JOB_RSVD)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[MEDA] Release Read|%d\n", gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE]));
        Media_SendPlpMarker(PlpMrkProcRead);
        Media_PlpFioProcRead();
    }

    do
    {
        if (HalTimer_GetElapsedTimeUsec(waitDoneTick) > 2000) // send marker every 2 ms
        {
            if (markCnt == 5 && enableDump) // 10ms timeout
            {
                Fio_DumpPlpFclInfo();
                enableDump = FALSE;
            }
            Media_SendPlpMarker(PlpMrkMediaWait);
            waitDoneTick = HalTimer_ReadGlobalTimerTick();
            markCnt++;

        }

        while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
            #if (MEDIA_DRR_ENABLE)
            if (Drr_JobClassify(pJob))
            #else
            if (Scheduler_IssueJob(pJob))
            #endif
            {
                FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
                break;
            }
        }

        Media_ProcXorCmplt();
        while(Fcl_HandleIoCmdCompletion()){}
        Media_CompleteReq();
    }
#if (MEDIA_DRR_ENABLE == TRUE)
	while ((gFioJobInfo->jobDoneCnt != gFioJobInfo->jobIssueCnt) || (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])\
    || (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE])|| (Media_CheckDrrQueue()) || (Media_CheckDrrDomain()));
#else
    while ((gFioJobInfo->jobDoneCnt != gFioJobInfo->jobIssueCnt) || (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    || (gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE]) || (Media_CheckSchQueue()));
#endif

    #if (PLP_PARTIAL_DEBUG)
    Debug_Log(cLogSpor, cLogInfo, ("[F C|%x\n", gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE]));
    #endif
    Debug_Log(cLogSpor, cLogInfo, ("[MEDA] Free|%d\n", gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE]));
    Media_SendPlpMarker(PlpMrkMediaWAD);
    // set Be Check flag
    Media_FreezePoolCnt();
    smPlpBeCheck[MEDA_NUMBER] = TRUE;
    while (!smBuffWaitDone){__nop();}
    Media_PlpProcParityFlush();
}

static void Media_ProcFakePlp(void)
{
    FioJob_t* pJob;

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE])
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREEZE);
        Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);

        #if 0
        #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
        D_PRINTF("op|%d FID|%4d JobAddr|%x E|%X Pool|%d r[%d]\n"
                            , pJob->reqHdr.op
                            , pJob->fid
                            , (uint32_t)pJob
                            , pJob->error
                            , pJob->pool
                            , pJob->reqHdr.rid
                            );
        D_PRINTF("ru.page.ofst|%4d.%4d.%2d die|%5d AuId|%2d CId|%3d\n"
                , pJob->sq.paaL.ru
                , pJob->sq.paaL.page
                , pJob->sq.paaL.ofst
                , pJob->reqHdr.die
                , pJob->sq.sAu
                , pJob->sq.cmdIdx
                );
        #endif
        #endif
    }
}

static void Media_PlpProcLutJob(void)
{
    FioJob_t* pJob;
    uint16_t  freezeCnt = 0;

    freezeCnt = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREEZE];
    while (freezeCnt--)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_FREEZE);
        if (pJob->reqHdr.cpuId == CPU_FUNC_LUT_MAIN)
        {
            D_PRINTF("css|%d op|%d\n", pJob->sq.css, pJob->reqHdr.op);
            Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
        }
        else
        {
            Fio_PushJob(FIO_JOB_POOL_FREEZE, pJob);
        }
    }
}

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
void Media_ServiceLoopPLP(void)
{
    #if (PLP_SERVICE_TEST)
    static bool dumpLog = TRUE;
    uint8_t     fakePlpTag = FALSE;
    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        smPlpCoreStat[_CPU_FUNC_] = TRUE;
        #if (_CORE_ == 0)
        Media_SendPlpMarker(PlpMrkStartBE0);
        #elif (_CORE_ == 1)
        Media_SendPlpMarker(PlpMrkStartBE1);
        #elif (_CORE_ == 3)
        Media_SendPlpMarker(PlpMrkStartBE2);
        #endif
        dumpLog = FALSE;
    }
    // SPOR init
    // #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    // uint8_t dmnIdx;
    // for (uint16_t die = 0; die < gDrrMaxDie; die++)
    // {
    //     Debug_Log(cLogDrr, cLogDebug, ("[Dmn] D|%d\n", die));
    //     for (dmnIdx = DRR_DOMAIN_0; dmnIdx < DRR_DOMAIN_COUNT; dmnIdx++)
    //     {
    //         Debug_Log(cLogDrr, cLogDebug, ("  D|%d v|0x%X l|0x%X j|%d\n", dmnIdx, gpDrrDieDomainInfo[die].vt[dmnIdx], gLowerDomainIdx[die], gpDrrDieDomainInfo[die].jobCnt[dmnIdx]));
    //     }

    //     Debug_Log(cLogDrr, cLogDebug, ("DieQueueBmp\n"));
    //     for (uint8_t idx = 0u; idx < DRR_GRP_CNT; idx++)
    //     {
    //         Debug_Log(cLogDrr, cLogDebug, ("  [%d] %X\n", idx, gpDieQueueBmp[die].queueBmp[idx]));
    //     }

    //      Debug_Log(cLogDrr, cLogDebug, ("jobCnt|%d\n", gpDrrDieQueueInfo[die].dieJobCnt));
    // }
    // #endif

    while(!(smPlpCoreStat[CPU_FUNC_BUFF_MAIN]) || !(smPlpCoreStat[CPU_FUNC_LUT_MAIN])){__nop();}

    // Step.0 freeze all pending job
    Media_PlpFreezeJob();
    // Step.1 clean all IPCC (FIO job enough??)
    Media_PlpHandleIPCC();
    // Step.2 freeze all pending job again
    Media_PlpFreezeJob();
    // Step.3 Filter jobs in WAIT_POOL
    Media_PlpFilterJob();
    // Step.3 wait all pFclCmd done
    Media_PlpWaitAllCmd();
    // Step.4 Rise BE done flag

    while (TRUE)
    {
        //TODO : plp service flow
        // Temp copy all media service loop
        Media_PlpPollingReq();

        // MediaIpc_PollingAdminIpcc();

        #if (!MEDIA_DRR_ENABLE)
        while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
        {
            if(Media_ProcessJob()) break;
        }
        #endif

        Media_ProcXorCmplt();

        while(Fcl_HandleIoCmdCompletion()){}

        // ToDo: Need to confirm with Haur

        // #if ((MEDIA_READRETRY == TRUE))
        // if (gRRJobCnt[RR_JOB_POOL_BUSY] > 0)//for Media_ServiceLoop faster//
        // {
        //     AplReadRetry_Entrance();
        // }
        // #endif

        Media_CompleteReq();

        //Fake plp
        if(PLP_CHECK_STATUS(PLP_CHARGE) && fakePlpTag == FALSE)
        {
            fakePlpTag = TRUE;
            dumpLog = TRUE;

            Media_PlpProcLutJob();
            // check all pool status
            #if (PLP_PARTIAL_DEBUG)
            for (uint8_t pool = FIO_JOB_POOL_WAIT; pool < FIO_JOB_POOL_COUNT; pool++)
            {
                if(gFioJobInfo->jobCnt[pool])
                {
                    Debug_Log(cLogSpor, cLogInfo, ("Pool|%x jobCnt|%x\n", pool, gFioJobInfo->jobCnt[pool]));
                }
            }
            #endif
        }
        if (fakePlpTag && (smPlpSporStage == (PlpSPOREnd))) // make sure LUT and BUFF finish handling fakePLP
        {
            xorTrkInfo.forceUpdCQ = FALSE;
            Media_ProcFakePlp(); // release all job to wait pool
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
            break;
        }
    }
    #else
    static bool dumpLog = TRUE;

    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        dumpLog = FALSE;
    }
    while (TRUE)
    {
        break;
    }
    #endif
}
#endif

static void Media_PlpPollingReq(void)
{
    MsgReqSq_t*   pMsg;
    FioJob_t*     pJob;

    //#if (MEDIA_DRR_ENABLE)
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT])
    {
        pJob = gFioJobInfo->head[FIO_JOB_POOL_URGENT];

        if (gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD)
        {
            break;
        }
        else if(gActiveDie[pJob->reqHdr.die] < MAX_ACTIVE_DIE_CNT)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);

            if (Media_IssueJob(pJob))
            {
                FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                break;
            }
        }
        else
        {
            break;
        }
    }

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);
        #if (MEDIA_DRR_ENABLE)
        if (Drr_JobClassify(pJob))
        #else
        if (Scheduler_IssueJob(pJob))
        #endif
        {
            FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
            break;
        }
    }
    //#endif

    // Don't deal with DATA jobs in PLP

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] > 0)
    {
        if ((pMsg = (MsgReqSq_t*)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cBufferBe_CqReqCmd], sizeof(MsgReqSq_t))) != NULL)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
            FIO_JobInit(pJob);
            MEM_COPY((uint8_t*)(&(pJob->reqHdr)), (void*)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
            pJob->reqHdr.status = 0;

            // Debug_Log(cLogMedia, cLogInfo, ("[MED] Rid|%3d Op|%2d\n", pJob->reqHdr.rid, pJob->reqHdr.op));
            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #if (MEDIA_DRR_ENABLE)
            else if (Drr_JobClassify(pJob))
            #else
            else if (Scheduler_IssueJob(pJob))
            #endif
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }

            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cBufferBe_CqReqCmd], sizeof(MsgReqSq_t));
        }
        else break;
    }

    if ((pMsg = (MsgReqSq_t *)HALIPCC_PEEK_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqReqCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] > 0)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
            FIO_JobInit(pJob);
            MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
            pJob->reqHdr.status = 0;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #if (MEDIA_DRR_ENABLE)
            else if (Drr_JobClassify(pJob))
            #else
            else if (Scheduler_IssueJob(pJob))
            #endif
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }

            HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqReqCmd], sizeof(MsgReqSq_t));
            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqReqCmd], sizeof(MsgReqSq_t));
        }
    }
    #if (NPD_FEATURE_ENABLE)
    if ((pMsg = (MsgReqSq_t *)HALIPCC_PEEK_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        if (pMsg->reqHdr.op == cReqMediaNpdPatrolRead)
        {
            // Debug_Log(cLogMedia, cLogDebug, ("[Media Patrol read Blk\n"));
            Npd_PatrolReadGetReqest(pMsg);
        }
        else if (pMsg->reqHdr.op == cReqMediaNpdSyncRefreshDone)
        {
            // D_PRINTF("[NPD] Media Sync Refresh Done\n");
            gNpdRefreshProc = FALSE;
        }
        #if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
        else if (pMsg->reqHdr.op == cReqMediaNpdPrPowerOnDone)
        {
            gNpdStartIdx = cNpdOp_ReadBack;

            Debug_Log(cLogMedia, cLogInfo, ("[NPD] PR PowerOn Completed\n"));
        }
        #endif
        HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t));
        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t));
    }
    #endif

    #if (TRACELOG_SPOR_ENABLE)
    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE])
    {
        if ((pMsg = (MsgReqSq_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cExBe_CqTraceLogNandAccess], sizeof(MsgReqSq_t))) != NULL)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
            FIO_JobInit(pJob);
            MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
            pJob->reqHdr.status = 0;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #if (MEDIA_DRR_ENABLE)
            else if (Drr_JobClassify(pJob))
            #else
            else if (Scheduler_IssueJob(pJob))
            #endif
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }

            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cExBe_CqTraceLogNandAccess], sizeof(MsgReqSq_t));

            // D_PRINTF("[TRLOG]Media_PollingReq Core %d op %d cpuId %d\n",_CORE_,pMsg->reqHdr.op,pMsg->reqHdr.cpuId);
        }
    }
    #endif
}

static inline void Media_PollingReq(void)
{
    MsgReqSq_t *pMsg;
    MsgMisc_t *pMisc;
    FioJob_t *pJob;
    uint32_t count;
    uint8_t idx = 0;
    uint8_t noIpc = 0;
    uint8_t qid;
    HalFwAvailBufAddr_t ipcBeInfo = {0};
    NvmeHwIoCmdDw0_t HwCmdDw0;
    uint32_t ipcByteCnt;
    uint32_t loopCount;

    //#if (MEDIA_DRR_ENABLE)
    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT])
    {
        pJob = gFioJobInfo->head[FIO_JOB_POOL_URGENT];

        if (gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD)
        {
            break;
        }
        else if (gActiveDie[pJob->reqHdr.die] < MAX_ACTIVE_DIE_CNT)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);

            if (Media_IssueJob(pJob))
            {
                FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                break;
            }
        }
        else
        {
            break;
        }
    }

    count = gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT];

    while (count--)
    {
        pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);

        #if (MEDIA_DRR_ENABLE)
        if (Drr_JobClassify(pJob))
        #else
        if (Scheduler_IssueJob(pJob))
        #endif
        {
            FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
            break;
        }
    }
    //#endif

    while (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE])
    {
        qid = cDa0Be_CqReqCmd + idx;
        if ((pMsg = (MsgReqSq_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[qid], sizeof(MsgReqSq_t))) != NULL)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
            FIO_JobInit(pJob);
            MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));

            #if (SOC_WORKAROUND_SWAP_APP_TAG_MASK_SSDD21648 == ENABLE)
            if (pJob->sq.cmdIdx < 512)
            {
                HwCmdDw0.all = rNvmeHwIoCmd[pJob->sq.cmdIdx].dw0.all;
                if (HwCmdDw0.b.PI)
                {
                    rNvmeHwIoCmd[pJob->sq.cmdIdx].ELBAT = Mrvl_SwapEndianness16Bit(rNvmeHwIoCmd[pJob->sq.cmdIdx].ELBAT);
                }
            }
            #endif

            pJob->reqHdr.status = 0;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #if (MEDIA_DRR_ENABLE)
            else if (Drr_JobClassify(pJob))
            #else
            else if (Scheduler_IssueJob(pJob))
            #endif
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }

            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[qid], sizeof(MsgReqSq_t));
        }
        else
        {
            //noIpc = true;
            noIpc |= (1 << idx);
        }
        idx = (idx + 1) & 0x1;

        if ((noIpc & 0x3) == 0x3)
            break;
    }

    count = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE];
    if (count)
    {
        ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gBeIpccCqMgr[cBufferBe_CqReqCmd], &ipcBeInfo, sizeof(MsgReqSq_t), sizeof(MsgReqSq_t) * count);
        if (ipcByteCnt)
        {
            pMsg = (MsgReqSq_t *)ipcBeInfo.pBufAddr0;
            loopCount = (ipcByteCnt / sizeof(MsgReqSq_t));

            while(loopCount--)
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                FIO_JobInit(pJob);
                MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
                pJob->reqHdr.status = 0;

                #if (LOADER == DISABLE)
                if (pJob->reqHdr.op == cReqMediaSyncPuMgr)
                {
                    MediaInitPuMgr();
                    Fio_PushJob(FIO_JOB_POOL_FREE, pJob);
                    continue;
                }
                #endif

                if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
                {
                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                }
                #if (MEDIA_DRR_ENABLE)
                else if (Drr_JobClassify(pJob))
                #else
                else if (Scheduler_IssueJob(pJob))
                #endif
                {
                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                }

                HALLIPCC_NEXT_ENTRY(ipcBeInfo, MsgReqSq_t, pMsg);
            }
            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cBufferBe_CqReqCmd], ipcByteCnt);
        }
    }

    count = gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE];
    if (count)
    {
        ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gBeIpccCqMgr[cLutBe_CqReqCmd], &ipcBeInfo, sizeof(MsgReqSq_t), sizeof(MsgReqSq_t) * count);
        if (ipcByteCnt)
        {
            pMsg = (MsgReqSq_t *)ipcBeInfo.pBufAddr0;
            loopCount = (ipcByteCnt / sizeof(MsgReqSq_t));

            while(loopCount--)
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
                FIO_JobInit(pJob);
                MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
                pJob->reqHdr.status = 0;

                if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
                {
                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                }
                #if (MEDIA_DRR_ENABLE)
                else if (Drr_JobClassify(pJob))
                #else
                else if (Scheduler_IssueJob(pJob))
                #endif
                {
                    Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
                }

                HALLIPCC_NEXT_ENTRY(ipcBeInfo, MsgReqSq_t, pMsg);
            }
            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqReqCmd], ipcByteCnt);
        }
    }

    #if (NPD_FEATURE_ENABLE)
    if ((pMsg = (MsgReqSq_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t))) != NULL)
    {
        if (pMsg->reqHdr.op == cReqMediaNpdPatrolRead)
        {
            // Debug_Log(cLogMedia, cLogDebug, ("[Media Patrol read Blk\n"));
            Npd_PatrolReadGetReqest(pMsg);
        }
        else if (pMsg->reqHdr.op == cReqMediaNpdSyncRefreshDone)
        {
            // D_PRINTF("[NPD] Media Sync Refresh Done\n");
            gNpdRefreshProc = FALSE;
        }
        #if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
        else if (pMsg->reqHdr.op == cReqMediaNpdPrPowerOnDone)
        {
            gNpdStartIdx = cNpdOp_ReadBack;

            Debug_Log(cLogMedia, cLogInfo, ("[NPD] PR PowerOn Completed\n"));
        }
        #endif
        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cLutBe_CqNpdCmd], sizeof(MsgReqSq_t));
    }
    #endif

    if ((pMisc = (MsgMisc_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cHpBe_Misc], sizeof(MsgMisc_t))) != NULL)
    {
        // pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
        // FIO_JobInit(pJob);
        // // MEM_COPY((uint8_t*)(&(pJob->reqHdr)), (uint8_t*)(&(pMsg->reqHdr)), (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
        // MEM_COPY((uint8_t*)(&(pJob->reqHdr)), (void*)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));

        if (pMisc->hdr.b.opCode == cReqMediaFwCommit)
        {
            Debug_Log(cLogFwImage, cLogDebug, ("[FwCommit]%x\n", rPmu.socRomSafemodeSetting[0]));
            // Check FIO ??
            // Check Drr ??
            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cHpBe_Misc], sizeof(MsgMisc_t));

            #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
            HalIrqGic_Disable(cIrqTimer1Int1);
            #elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0)
            HalIrqGic_Disable(cIrqTimer1Int2);
            #else
            HalIrqGic_Disable(cIrqTimer1Int3);
            #endif

            // HalCpu_WaitForFwUpdated(_CPU_FUNC_, &rPmu.socRomSafemodeSetting[0]);
            volatile uint32_t *otfStatus = &rPmu.socRomSafemodeSetting[0];
            // uint32_t* otfStatus = (uint32_t*)&(FirmwareConfig_GetFirmwareConfigPtr(FALSE)->otfStatus);
            HalIrqGic_Disable(cIrqTimer3);
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
        }
        else
        {
            Debug_Log(cLogFwImage, cLogError, ("[Misc] Invalid Op|0x%x\n", pMisc->hdr.b.opCode));
        }

        HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cHpBe_Misc], sizeof(MsgMisc_t));
    }

    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE])
    {
        if ((pMsg = (MsgReqSq_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[cExBe_CqTraceLogNandAccess], sizeof(MsgReqSq_t))) != NULL)
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_FREE);
            FIO_JobInit(pJob);
            MEM_COPY((uint8_t *)(&(pJob->reqHdr)), (void *)pMsg, (sizeof(FioReqHeader_t) + sizeof(FioReqSq_t)));
            pJob->reqHdr.status = 0;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }
            #if (MEDIA_DRR_ENABLE)
            else if (Drr_JobClassify(pJob))
            #else
            else if (Scheduler_IssueJob(pJob))
            #endif
            {
                Fio_PushJob(FIO_JOB_POOL_WAIT, pJob);
            }

            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[cExBe_CqTraceLogNandAccess], sizeof(MsgReqSq_t));

            // D_PRINTF("[TRLOG]Media_PollingReq Core %d op %d cpuId %d\n",_CORE_,pMsg->reqHdr.op,pMsg->reqHdr.cpuId);
        }
    }
}

static inline void Media_InternalPollingReq(void)
{
    Media_InternalIpcSq();
    Media_InternalIpcCq();
}

static inline void Media_InternalIpcSq(void)
{
    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

    #if ((MEDIA_READRETRY == TRUE) && (RR_TLC_FSB == TRUE))
    for (uint8_t idx = 0; idx < 2; idx++)
    {
        uint8_t localId = cBwBx_CqSyncCmd + idx;
        IpcAdminCmdEntry_t* pAdminCmd = (IpcAdminCmdEntry_t*)HalIpcc_PopConsumerQueueEntry(gBeIpccCqMgr[localId], sizeof(IpcAdminCmdEntry_t));
        FsbInfo_t value;

        if (pAdminCmd != NULL)
        {
            if (cIpcOpcBeSbFsbDecode == pAdminCmd->internal.opc)
            {
                value.op          = SB_DeepRetry_DECODE;
                value.cpuId       = pAdminCmd->internal.msg[0];
                value.fid         = pAdminCmd->internal.msg[1];
                value.entry       = pAdminCmd->internal.msg[2];
                value.llr         = pAdminCmd->internal.msg[3];
                value.peInterval  = pAdminCmd->internal.msg[4];
                value.llrtableCnt = 0;
                SB_FSB_PushLlr(value);

                Debug_Log(cLogMedia, cLogDebug, ("[DEC] FID|%d.Get BE%d Decode Msg\n", value.fid, value.cpuId));
            }
            else
            {
                Debug_Log(cLogMedia, cLogInfo, ("Wrong op|%d\n", value.op));
                ASSERT(FALSE);
            }

            HalIpcc_UpdateConsumerQueueRdPtr(gBeIpccCqMgr[localId], sizeof(IpcAdminCmdEntry_t));
        }
    }

    if (gFsbLlrProc)
    {
        FsbInfo_t data =  gFsbLlrUsed[gFsbLlrHeadIdx];
        EcuDecDeepRetryStatusEntry_t pDoneStt;
        EcuDeepRetryStatus_t pDrtStatus;

        HalEcu_GetDeepRetryDoneStatus(&pDoneStt, data.entry);

        if (pDoneStt.field.DEC_DONE)
        {
            EcuDeepRetryStatus_t pDrtStatus;

            HalEcu_GetDeepRetryDecodingStatus(data.entry, &pDrtStatus);

            if ((pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == FCT_ERC_DECODE_FAIL) && (pDrtStatus.field.statusMessage.successOrFail.RETRY_DEC_RESULT_CW0)) //Retry Deocde 0h: Correctable 1h: Uncorrectable
            {
                Debug_Log(cLogMedia, cLogDebug, ("[R] HW_DMCD_ID|%4X Uncorrect PAA|%2d.%d.%d\n", pDrtStatus.field.statusIdentify.others.HW_DCMD_ID, pDrtStatus.field.statusIdentify.others.CH_ID, pDrtStatus.field.statusIdentify.others.DEV_ID, pDrtStatus.field.statusIdentify.others.LUN_ID)); //[0] DEC [1] BIDX [4] HIST

                if (++(gFsbLlrUsed[gFsbLlrHeadIdx]).llrtableCnt >= MAX_LLRTABLE_CNT)
                {
                    if (data.cpuId == 2)
                    {
                        gDecodeDone = TRUE;
                        gDecodeFail = TRUE;
                    }
                    else
                    {
                        IpcAdminCmdEntry_t* pEntry = NULL;
                        uint32_t localId = (data.cpuId == 0) ? cBwBx_SqSyncCmd : cBwBy_SqSyncCmd;

                        if ((pEntry = (IpcAdminCmdEntry_t*)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[localId], sizeof(IpcAdminCmdEntry_t))) != NULL)
                        {
                            pEntry->internal.opc    = cIpcOpcBeSbFsbDecode;
                            pEntry->internal.msg[0] = TRUE;

                            HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[localId], sizeof(IpcAdminCmdEntry_t));
                        }
                        else
                        {
                            ASSERT(0);
                        }
                    }

                    SB_FSB_PopLlr();
                }
            }
            else if (pDrtStatus.field.generalInfo.successOrFail.STATUS_CODE == FCT_ERC_DECODE_FAIL)
            {
                Debug_Log(cLogMedia, cLogInfo, ("[R] Unexpected Error\n"));
                Debug_Log(cLogMedia, cLogInfo, ("[R] DW[0]2DW[4]|%x.%x.%x.%x.%x\n", pDrtStatus.DW[0], pDrtStatus.DW[1], pDrtStatus.DW[2], pDrtStatus.DW[3], pDrtStatus.DW[4]));

                ASSERT(0);
            }
            else
            {
                if (data.cpuId == 2)
                {
                    gDecodeDone = TRUE;
                    gDecodeFail = FALSE;
                }
                else
                {
                    IpcAdminCmdEntry_t* pEntry = NULL;
                    uint32_t localId = (data.cpuId == 0) ? cBwBx_SqSyncCmd : cBwBy_SqSyncCmd;

                    if ((pEntry = (IpcAdminCmdEntry_t*)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[localId], sizeof(IpcAdminCmdEntry_t))) != NULL)
                    {
                        pEntry->internal.opc    = cIpcOpcBeSbFsbDecode;
                        pEntry->internal.msg[0] = FALSE;

                        HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[localId], sizeof(IpcAdminCmdEntry_t));
                    }
                    else
                    {
                        ASSERT(0);
                    }
                }

                SB_FSB_PopLlr();
            }

            gFsbLlrProc = FALSE;
        }
    }
    else
    {
        if (gFsbLlrCnt)
        {
            FsbInfo_t data =  gFsbLlrUsed[gFsbLlrHeadIdx];

            ReadRetry_DeepRetryLLRLUT(data.llr, (data.peInterval * MAX_LLRTABLE_CNT + data.llrtableCnt), 7);

            if (data.op == SB_DeepRetry_DECODE)
                HalEcu_TriggerDeepRetryStart(data.entry, cEcuDrtStartDecoding);
            else
                ASSERT(0);

            gFsbLlrProc = TRUE;
        }
    }
    #endif ///(RR_TLC_FSB)

    #if ((NPD_FEATURE_ENABLE == TRUE) && (MEDIA_TRACELOG))
    if (gNpdFeatureState.update.bit.trigger)
    {
        IpcAdminCmdEntry_t* pEntry = NULL;

        if (gNpdFeatureState.update.bit.ipcBmp)
        {
            uint32_t qId = FFS(gNpdFeatureState.update.bit.ipcBmp) + cBwBx_SqSyncCmd;
            // Debug_Log(cLogMedia, cLogInfo, ("[MEDA] ipcBmp|%x FFS(ipcBmp)|%x qId|%x\n", gNpdFeatureState.update.bit.ipcBmp, FFS(gNpdFeatureState.update.bit.ipcBmp), qId));
            if ((pEntry = (IpcAdminCmdEntry_t *)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[qId], sizeof(IpcAdminCmdEntry_t))) != NULL)
            {
                pEntry->internal.opc    = cIpcOpcBeNpdTraceLogUpdate;
                pEntry->internal.msg[0] |= BIT(0)|BIT(1);

                // Update the write pointer
                HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[qId], sizeof(IpcAdminCmdEntry_t));

                BIT_CLR(gNpdFeatureState.update.bit.ipcBmp, BIT(qId - cBwBx_SqSyncCmd));
                // Debug_Log(cLogMedia, cLogInfo, ("[MEDA] DONE ipcBmp|%x\n", gNpdFeatureState.update.bit.ipcBmp));
            }
        }
        else
        {
            gNpdFeatureState.update.bit.trigger = DISABLE;
        }
    }
    #endif ///(MEDIA_TRACELOG)

    #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE))
    if (gNpdScInfo.scan.bit.trigger)
    {
        IpcAdminCmdEntry_t* pEntry = NULL;

        for (uint32_t qid = cBwBx_SqSyncCmd; qid <= cBwBy_SqSyncCmd; qid++)
        {
            do
            {
                pEntry = (IpcAdminCmdEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));

                if (pEntry != NULL)
                {
                    pEntry->internal.opc    = cIpcOpcBeNpdReadDisturbTest;
                    pEntry->internal.msg[0] |= BIT(0)|BIT(1);

                    // Update the write pointer
                    HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
                }
            } while (pEntry == NULL);
        }
        gNpdScInfo.scan.bit.trigger = DISABLE;
    }
    #endif ///(NPD_FEATURE_TEST)

    #endif
}

static inline void Media_InternalIpcCq(void)
{
    // for (uint32_t qid = cBwBx_CqSyncCmd; qid <= cBwBy_CqSyncCmd; qid++)
    // uint32_t qid = cBwBx_CqSyncCmd + ((++gMediaInterIpcCnt) % 2);
    uint32_t qid = cBwBx_CqSyncCmd + ((++gMediaInterIpcCnt) & 1);
    {
        IpcAdminCmdEntry_t *pAdminCmd = NULL;

        if ((pAdminCmd = (IpcAdminCmdEntry_t *)HALIPCC_POP_CQ_ENTRY(gBeIpccCqMgr[qid], sizeof(IpcAdminCmdEntry_t))) != NULL)
        {
            switch (pAdminCmd->internal.opc)
            {
                #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0)

                #if ((MEDIA_READRETRY == TRUE) && (RR_TLC_FSB == TRUE))
                case cIpcOpcBeSbFsbDecode:
                {
                    gDecodeDone = TRUE;
                    gDecodeFail = pAdminCmd->internal.msg[0];
                    break;
                }
                #endif

                #if (NPD_FEATURE_ENABLE) && (MEDIA_TRACELOG)
                case cIpcOpcBeNpdTraceLogUpdate:
                {
                    gNpdFeatureState.update.status = pAdminCmd->internal.msg[0];
                    // Debug_Log(cLogMedia, cLogInfo, ("[MEDA] recv status|%x\n", gNpdFeatureState.update.status));
                    break;
                }
                #endif

                #if ((NPD_FEATURE_ENABLE) && (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE))
                case cIpcOpcBeNpdReadDisturbTest:
                {
                    gNpdScInfo.scan.scanStatus = pAdminCmd->internal.msg[0];
                    break;
                }
                #endif

                #endif

                default:
                {
                    Debug_Log(cLogMedia, cLogError, ("Error Internal.Opc|%d\n", pAdminCmd->internal.opc));
                    ASSERT(FALSE);
                    break;
                }
            }

            HALIPCC_UPDT_CQ_RDPTR(gBeIpccCqMgr[qid], sizeof(IpcAdminCmdEntry_t));
        }
    }
}

#if (MEDIA_DRR_ENABLE == FALSE)
//-----------------------------------------------------------------------------
/**
    Pop fio job from specific scheduler queue

    @param[in]  die queue
    @return     pJob
**/
//-----------------------------------------------------------------------------
FioJob_t* Scheduler_PopJob(uint32_t die, uint32_t queue)
{
    uint32_t headJobIdx, tailJobIdx;
    FioJob_t* pJob, pHeadJob;

    ASSERT(gJobScheduler[die].queueInfo.queueCnt[queue]);

    headJobIdx = gJobScheduler[die].queueInfo.queue[queue].head;
    tailJobIdx = gJobScheduler[die].queueInfo.queue[queue].tail;

    pJob = (FioJob_t*)headJobIdx;

    if (headJobIdx == tailJobIdx)
    {
        headJobIdx = tailJobIdx = NULL;
    }
    else
    {
        headJobIdx = (uint32_t)pJob->next;
        pJob->next->prev = NULL;
    }

    pJob->next = pJob->prev = NULL;

    gJobScheduler[die].queueInfo.queue[queue].head = headJobIdx;
    gJobScheduler[die].queueInfo.queue[queue].tail = tailJobIdx;

    //pJob->pool = FIO_JOB_POOL_NULL;
    gJobScheduler[die].queueInfo.queueCnt[queue]--;

    return pJob;
}

//-----------------------------------------------------------------------------
/**
    Push fio job into specific scheduler queue

    @param[in]  die opCode pJob
    @param[in]  None
**/
//-----------------------------------------------------------------------------
void Scheduler_PushJob(uint32_t die, uint32_t queue, FioJob_t* pJob)
{
    uint32_t headJobIdx, tailJobIdx;
    FioJob_t* pTailJob;

    headJobIdx = gJobScheduler[die].queueInfo.queue[queue].head;
    tailJobIdx = gJobScheduler[die].queueInfo.queue[queue].tail;

    if (tailJobIdx == NULL)
    {
        headJobIdx = tailJobIdx = (uint32_t)pJob;
    }
    else
    {
        pTailJob = (FioJob_t*)tailJobIdx;
        pTailJob->next = pJob;
        pJob->prev = pTailJob;
        tailJobIdx = (uint32_t)pJob;
    }

    gJobScheduler[die].queueInfo.queue[queue].head = headJobIdx;
    gJobScheduler[die].queueInfo.queue[queue].tail = tailJobIdx;

    //pJob->pool = FIO_JOB_POOL_SCHEDULER;
    gJobScheduler[die].queueInfo.queueCnt[queue]++;
}

//-----------------------------------------------------------------------------
/**
    Push fio job into specific scheduler queue head

    @param[in]  die opCode pJob
    @param[in]  None
**/
//-----------------------------------------------------------------------------
void Scheduler_PushJobHead(uint32_t die, uint32_t queue, FioJob_t* pJob)
{
    uint32_t headJobIdx, tailJobIdx;
    FioJob_t* pHeadJob;

    headJobIdx = gJobScheduler[die].queueInfo.queue[queue].head;
    tailJobIdx = gJobScheduler[die].queueInfo.queue[queue].tail;

    if (tailJobIdx == NULL)
    {
        headJobIdx = tailJobIdx = (uint32_t)pJob;
    }
    else
    {
        pHeadJob = (FioJob_t*)headJobIdx;
        pHeadJob->prev = pJob;
        pJob->next = pHeadJob;
        headJobIdx = (uint32_t)pJob;
    }

    gJobScheduler[die].queueInfo.queue[queue].head = headJobIdx;
    gJobScheduler[die].queueInfo.queue[queue].tail = tailJobIdx;

    //pJob->pool = FIO_JOB_POOL_SCHEDULER;
    gJobScheduler[die].queueInfo.queueCnt[queue]++;
}


//-----------------------------------------------------------------------------
/**
    Issue Job after checking scheduler

    @param[in]  pJob
    @return     Error_t
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE Error_t Scheduler_IssueJob(FioJob_t* pJob)
{
    uint32_t die = pJob->reqHdr.die / (BE_CPU_NUM);
    uint32_t opCode = pJob->reqHdr.op;
    uint32_t queue;

    uint32_t cacheSize;

    uint32_t byteCount, blockCnt;
    uint64_t copySrc, copyDest;
    bool     DmacGenBcrc;
    Error_t  error = cEcNoError;

            if (opCode == cReqMediaDmacZeroBuf)
            {
                if (XOR_CQ_FREE_FASTPEEK())
                {
                    uint32_t Xorcnt = DeviceDataFormat_GetHlbuTotalSize(pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux);
                    uint32_t nsId = pJob->sq.nsId + 1;
                    copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
                    copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2)) + (pJob->sq.cbcnt * Xorcnt);

                    cacheSize   = gAuFmtSize[pJob->reqHdr.auFmt - cMediaAuFmtE2e512BAux];
                    byteCount   = (pJob->sq.paaCnt * cacheSize) - (pJob->sq.cbcnt * Xorcnt);
                    blockCnt    = 1;
                    DmacGenBcrc = FALSE;

                    while(byteCount)
                    {
                        if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
                        {
                            error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, Xorcnt, blockCnt, DmacGenBcrc, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, nsId);
                            if (error == cEcNoError)
                            {
                                copyDest += Xorcnt;
                                byteCount -= Xorcnt;

                                pJob->sq.cbcnt++;
                            }
                            HalXor_UpdateJobStatus(pXorQueueMgr);
                        }
                        else
                        {
                            return cEcOutOfResources;
                        }
                    }
                    // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
                    // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
                    if (error)
                        Debug_Log(cLogDrr, cLogDebug, ("ZeroBuf XOR Err\n"));
                    return cEcNoError;
                }
                else
                {
                    return cEcOutOfResources;
                }
            }

    if (opCode == cReqMediaDmacWriteBuf)
    {
        if (XOR_CQ_FREE_FASTPEEK())
        {
            copySrc   = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.bufAddr));
            copyDest  = HalCpu_GetAxiAddr((uint64_t)(pJob->sq.paaAddr << 2));
            cacheSize = gFcl.flcEcuAuFmtInfo[pJob->reqHdr.auFmt].ecuFmtHlbuSize;
            byteCount = (pJob->sq.paaCnt * cacheSize);
            error = HalXor_ProcCopyCmd(pXorQueueMgr, copySrc, copyDest, byteCount, 1, 0, 0, 0, 0, cXorLinearAddressMode, (uint64_t) smSSDTable.pHostSsd, pJob, Media_ProcXorCb, XOR_AES_DISABLE, 0);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * cacheSize), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            // error = HalXor_ProcReq(cXorCopyCmd, (pJob->sq.paaAddr), 0, (pJob->sq.bufAddr << 2), (pJob->sq.paaCnt * CACHE_DEFAULT_SIZE), 1, 0, 0, 0, 0, cXorLinearAddressMode, pJob, Media_ProcXorCb);
            if (error)
                Debug_Log(cLogDrr, cLogDebug, ("WBuf XOR Err\n"));
            return cEcNoError;
        }
        else
        {
            return cEcOutOfResources;
        }
    }

    if (opCode > cReqMediaCmdTypeReadEnd)
        queue = cWriteErase;
    else if (opCode >= cReqMediaReadLowPriority)
        queue = cReadLow;
    else
        queue = cReadHigh;

    #if (LOADER == DISABLE && MEDIA_SUSPEND)
    if (opCode == cReqMediaRead || opCode == cReqMediaReadGc || opCode == cReqMediaReadP2l)
    {
        if ((opCode == cReqMediaRead) || (gJobScheduler[die].queueInfo.queueCnt[cWriteErase] <= GC_STOP_SUSPEND_JOB_CNT))
        {
            pJob->sq.flag |= FIO_F_SUSPEND_ENABLE;
        }
        else
        {
            pJob->sq.flag &= ~FIO_F_SUSPEND_ENABLE;
        }
    }
    else
    {
        pJob->sq.flag &= ~FIO_F_SUSPEND_ENABLE;
    }
    #endif

    if (gJobScheduler[die].queueInfo.queueCnt[queue] == 0)
    {
        if (gFclCmdUsedCnt < MAX_NUM_OF_FCL_CMD)
        {
            if (gJobScheduler[die].fctTotalCnt == 0)
            {
                if (Media_IssueJob(pJob))
                {
                    Fio_PushJob(FIO_JOB_POOL_URGENT, pJob);
                }
                return cEcNoError;
            }
            else if (gJobScheduler[die].fctTotalCnt < MAX_ACTIVE_DIE_CNT)
            {
                if ((queue == cReadHigh) && (gJobScheduler[die].fctHighCompleteCnt < FCT_READ_HIGH_PRIORITY_CNT))
                {
                    if (Media_IssueJob(pJob) == cEcNoError)
                    {
                        return cEcNoError;
                    }
                }
                else if ((gJobScheduler[die].queueInfo.queueCnt[cReadHigh]) && (gJobScheduler[die].fctHighCompleteCnt < FCT_READ_HIGH_PRIORITY_CNT))
                {
                    FioJob_t* pJobExe;
                    pJobExe = Scheduler_PopJob(die, cReadHigh);
                    if (Media_IssueJob(pJobExe))
                    {
                        Scheduler_PushJobHead(die, cReadHigh, pJobExe);
                    }
                }
                else if (queue == cWriteErase)
                {
                    if (gJobScheduler[die].fctWriteEraseCnt < MAX_FCT_PROGRAM_ERASE_CNT)
                    {
                        if (Media_IssueJob(pJob) == cEcNoError)
                        {
                            return cEcNoError;
                        }
                    }
                }
                else
                {
                    if (gJobScheduler[die].fctLowPriCnt < MAX_FCT_INTERNAL_READ_CNT)
                    {
                        if (Media_IssueJob(pJob) == cEcNoError)
                        {
                            return cEcNoError;
                        }
                    }
                }
            }
            else
            {
                /* Empty statement, pJob will be pushed to queue */
            }
        }
        else
        {
            if (gJobScheduler[die].fctTotalCnt == 0)
            {
                Fio_PushJob(FIO_JOB_POOL_URGENT, pJob);
                return cEcNoError;
            }
        }
    }
    Scheduler_PushJob(die, queue, pJob);

    return cEcNoError;
}

void Scheduler_Dump(uint32_t para1)
{
    uint32_t die;

    D_PRINTF("\n === Scheduler Dump ===\n");

    //if (para1 == 0)
    {
        for (die = 0; die < SCHEDULER_MAX_CNT; die++)
        {
            // if (gJobScheduler[die].fctTotalCnt == 0)
            //     continue;

            D_PRINTF("  D[%2d] C: T[%d] L[%d] WE[%d] HC[%d]\n", die, gJobScheduler[die].fctTotalCnt, gJobScheduler[die].fctLowPriCnt, gJobScheduler[die].fctWriteEraseCnt, gJobScheduler[die].fctHighCompleteCnt);

            if (gJobScheduler[die].queueInfo.queueCnt[cReadHigh])
            D_PRINTF("          H[%d] h[%d] t[%d]\n", gJobScheduler[die].queueInfo.queueCnt[cReadHigh], gJobScheduler[die].queueInfo.queue[cReadHigh].head, gJobScheduler[die].queueInfo.queue[cReadHigh].tail);
            if (gJobScheduler[die].queueInfo.queueCnt[cReadLow])
            D_PRINTF("          L[%d] h[%d] t[%d]\n", gJobScheduler[die].queueInfo.queueCnt[cReadLow], gJobScheduler[die].queueInfo.queue[cReadLow].head, gJobScheduler[die].queueInfo.queue[cReadLow].tail);
            if (gJobScheduler[die].queueInfo.queueCnt[cWriteErase])
            D_PRINTF("         WE[%d] h[%d] t[%d]\n", gJobScheduler[die].queueInfo.queueCnt[cWriteErase], gJobScheduler[die].queueInfo.queue[cWriteErase].head, gJobScheduler[die].queueInfo.queue[cWriteErase].tail);
        }
    }
}
#endif

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
DRAM_CODE static void Media_ClearDDR(void)
{
    FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    InitBootMode_t initMode = pFwCfg->bootMode;
    uint64_t alocSize, ddrInitSize;
    uint64_t addr, size;

    alocSize    = ((uint64_t)FTL_FRAG_COUNT * FTL_ENTRY_COUNT * sizeof(uint32_t)) + ((uint64_t)FTL_FLUSH_OVERLIMIT);
    ddrInitSize = ((uint64_t)pFwCfg->ddrInfo.size * MBYTE) - alocSize;
    ddrInitSize = (ddrInitSize < (3 * GBYTE))? ddrInitSize : (3 * GBYTE);
    addr        = (ddrInitSize + FTL_TAA_START_CONVERT);
    size        = (Dram_GetSize() - ddrInitSize); //dram total size - dram direct memory size = L2P dram used size

    Debug_Log(cLogMedia, cLogInfo, ("[MEDIA] alocSize|%x.%x ddrInitSize|%x.%x \n",
        U64_TO_U32_H(alocSize), U64_TO_U32_L(alocSize), U64_TO_U32_H(ddrInitSize), U64_TO_U32_L(ddrInitSize) ));

    Debug_Log(cLogMedia, cLogInfo, ("[MEDIA] init free pool size|%x.%x addr|%x.%x \n",
        U64_TO_U32_H(size), U64_TO_U32_L(size), U64_TO_U32_H(addr), U64_TO_U32_L(addr) ));

    if ((initMode != cInitBootRecovery) && (initMode != cInitBootFwUpdated))
    {
        uint32_t pattern = 0;
        uint64_t maxLen = (1023 * MBYTE);

        while(size)
        {
            uint64_t len = MIN(size,maxLen);

            if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
            {
                Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, pattern, 0, 0, 0, cXorLinearAddressMode, 0, Media_ProcXorCb);

                if (error == cEcNoError)
                {
                    addr += len;
                    size-=len;
                }
            }
            HalXor_UpdateJobStatus(pXorQueueMgr);
        }
    }
}
#endif

//-----------------------------------------------------------------------------
/**
    Media - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static inline void Media_ServiceLoop(void)
{
    Debug_Log(cLogCommon, cLogInfo, ("[MEDA] ServiceLoop\n"));

    SET_INIT_BMP(CInitBmpMediaSrvLoop);

    while (TRUE)
    {
        BEGIN_MEDIA_PERF_COUNTER_MAIN();
        BEGIN_MEDIA_PERF_COUNTER();
        #if (_PLP_ != PLP_NONE)
        if (PLP_GET_STATUS(_CPU_FUNC_) == PLP_DISCHARGE)
        {
            Media_ServiceLoopPLP();
        }
        #endif
        STAGE_MEDIA_PERF_COUNTER(cMc_PollingPLP);

        BEGIN_MEDIA_PERF_COUNTER();
        Media_PollingReq();
        STAGE_MEDIA_PERF_COUNTER(cMc_PollingReq);

        BEGIN_MEDIA_PERF_COUNTER();
        MediaIpc_PollingAdminIpcc();
        STAGE_MEDIA_PERF_COUNTER(cMc_PollAdm);

        //#if (XOR_CQ_ENABLE_CPU == TRUE)
        BEGIN_MEDIA_PERF_COUNTER();
        Media_ProcXorCmplt();
        STAGE_MEDIA_PERF_COUNTER(cMc_DmacProc);
        //#endif

        BEGIN_MEDIA_PERF_COUNTER();
        while(Fcl_HandleIoCmdCompletion()){};
        STAGE_MEDIA_PERF_COUNTER(cMc_HandleIoCpl);

        #if (MEDIA_READRETRY == TRUE)
        BEGIN_MEDIA_PERF_COUNTER();
        if (gRRJobCnt[RR_JOB_POOL_BUSY])
        {
            AplReadRetry_Entrance();
        }
        STAGE_MEDIA_PERF_COUNTER(cMc_HandleRR);
        #endif

        BEGIN_MEDIA_PERF_COUNTER();
        Media_CompleteReq();
        STAGE_MEDIA_PERF_COUNTER(cMc_SendCpl);

        #if (NPD_FEATURE_ENABLE)
        BEGIN_MEDIA_PERF_COUNTER();
        Media_ProcessNpdJob();
        STAGE_MEDIA_PERF_COUNTER(cMc_HandleNpd);
        #endif

        BEGIN_MEDIA_PERF_COUNTER();
        #if (WORKLOADLOG_ENABLE == TRUE)
        if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WORKLOADLOG])
        {
            FioJob_t* pJob = Fio_PopJob(FIO_JOB_POOL_WORKLOADLOG);
            WorkLoadLogRecord_SaveEntry(pJob->sq.flag);
            gWllMediaMsgCnt++;
        }
        #endif
        STAGE_MEDIA_PERF_COUNTER(cMc_Wll);

        BEGIN_MEDIA_PERF_COUNTER();
        #if SUPPORT_POWER_DOWN
        Media_CheckCoreIdle();
        if(gIdleCount > IDLE_COUNT_TO_POWERDOWN)
        {
            PowerDown_CoreIdleEntry();
            gIdleCount = 0;
        }
        #endif
        STAGE_MEDIA_PERF_COUNTER(cMc_IdlePower);

        BEGIN_MEDIA_PERF_COUNTER();
        Media_InternalPollingReq();
        STAGE_MEDIA_PERF_COUNTER(cMc_InterPoll);

        #if(NAND_TEMPERATURE_DETECT)
        if ((smNandTemperatureIssueFlag) && (gNandTemperatureInfo.issueCnt < 4))
        {
            Media_NandTemperatureDetect();
        }
        #endif

        BEGIN_MEDIA_PERF_COUNTER();
        #if (CO_SUPPORT_SRS_KIOXIA_VUC)
        if (smSrsVucInfo.backEndState == cBE_Standby)
        {
            Media_ServiceLoopSRS();
        }
        #endif
        STAGE_MEDIA_PERF_COUNTER(cMc_SRS);

        STAGE_MEDIA_PERF_COUNTER_MAIN();
    }
}

#if (CO_SUPPORT_SRS_KIOXIA_VUC)
DRAM_CODE void Media_ServiceLoopSRS(void)
{
    #if (NPD_FEATURE_ENABLE)
    while (((gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] + gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE]) != FIO_MAX_JOB_NUM) || (gRRJobCnt[RR_JOB_POOL_BUSY]))
    #else
    while (((gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE]) != FIO_MAX_JOB_NUM) || (gRRJobCnt[RR_JOB_POOL_BUSY]))
    #endif
    {
        FioJob_t*     pJob;
        //#if (MEDIA_DRR_ENABLE)
        while (gFioJobInfo->jobCnt[FIO_JOB_POOL_URGENT])
        {
            pJob = gFioJobInfo->head[FIO_JOB_POOL_URGENT];

            if (gFclCmdUsedCnt >= MAX_NUM_OF_FCL_CMD)
            {
                break;
            }
            else if(gActiveDie[pJob->reqHdr.die] < MAX_ACTIVE_DIE_CNT)
            {
                pJob = Fio_PopJob(FIO_JOB_POOL_URGENT);

                if (Media_IssueJob(pJob))
                {
                    FIO_PushJobToHead(FIO_JOB_POOL_URGENT, pJob);
                    break;
                }
            }
            else
            {
                break;
            }
        }

        while (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
        {
            pJob = Fio_PopJob(FIO_JOB_POOL_WAIT);

            #if (MEDIA_DRR_ENABLE)
            if (Drr_JobClassify(pJob))
            #else
            if (Scheduler_IssueJob(pJob))
            #endif
            {
                FIO_PushJobToHead(FIO_JOB_POOL_WAIT, pJob);
                break;
            }
        }
        //#endif

        Media_ProcXorCmplt();

        while(Fcl_HandleIoCmdCompletion())
        {

        }

        if (gRRJobCnt[RR_JOB_POOL_BUSY])
        {
            AplReadRetry_Entrance();
        }

        Media_CompleteReq();

        Media_InternalPollingReq();
    }

    if(--smSrsVucInfo.backendBusyCnt == 0)
    {
        while (TRUE)
        {
            if(smSrsVucInfo.backEndState == cBE_Active)
            {
                Debug_Log(cLogCommon, cLogInfo, ("[MEDA] Change to Normal Service\n"));
                break;
            }
            MediaIpc_PollingAdminIpcc();
        }

    }
}
#endif
//-----------------------------------------------------------------------------
/**
    Media - Start Task

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Media_StartTask(void)
{
    //InitBootMode_t initMode = HalSys_GetInitBootMode();
    ///< Update CPU status
    //pSmCpuStatus[cCluster1].field.initialized = cCpuInitialized;

    Media_ManualOneTimeInit();
    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);
    #endif
    Media_ServiceLoop();
}

//-----------------------------------------------------------------------------
/**
    Media_CheckCoreIdle
**/
//-----------------------------------------------------------------------------
static inline void Media_CheckCoreIdle(void)
{
    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_FREE] >= FIO_JOB_NUM)
    {
        // if (gFioJobInfo->jobDoneCnt == gFioJobInfo->jobIssueCnt)
        // {
            if (gIdleFlag)
            {
                gIdleCount++;
                return;
            }
            else
            {
                gIdleFlag = TRUE;
            }
        // }
    }

    if (gIdleCount) gIdleCount = 0;
    if (smIdlePwrDnRdy[_CPU_FUNC_]) smIdlePwrDnRdy[_CPU_FUNC_] = false;
}

DRAM_CODE void Media_DumpPlp(void)
{
    Debug_Log(cLogSpor, cLogInfo, ("jobD|%x, jobI|%x, jobCnt[WAIT]|%02x, jobCnt[DONE]|%02x, DrrQueue=%01x, DrrDomain=%01x\n",
    gFioJobInfo->jobDoneCnt, gFioJobInfo->jobIssueCnt, gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT],
#if (MEDIA_DRR_ENABLE)
    gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE], Media_CheckDrrQueue(), Media_CheckDrrDomain()));
#else
    gFioJobInfo->jobCnt[FIO_JOB_POOL_DONE]));
#endif
}
#endif

#if (CHK_FW_TYPE(FW_MAF))
DRAM_CODE void MFG_OneTimeInit(void)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    smMstBuf.eccScanTbl = (uint16_t *)DDR_AllocBuffer("smMstBuf.eccScanTbl", (gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * sizeof(uint16_t)), 8);
    MEM_CLR((void *)smMstBuf.eccScanTbl, ALIGN_CEIL((gNfInfo.numDie * gNfInfo.numPlane * gNfInfo.numPage * gNfInfo.numFrag * sizeof(uint16_t)), 8));
}
#endif

#if (NAND_TEMPERATURE_DETECT == TRUE)
static void Media_UpdateNandTemperature (FioJob_t* pJob)
{
    uint16_t    ch, ce;
    DsmCqAdminDataEntry_t* pAdminData = NULL;
    pAdminData = ReadAdminComplQueue(50);
    gNandTemperatureTbl[pJob->reqHdr.die] = pAdminData->field.ADMIN_DATA[0] - NAND_TEMPERATURE_BASE_VALUE;

    #if(_BOARD_TYPE_ == PD1 || _BOARD_TYPE_ == PD2)
    {

        ch = DIE_TO_CH(pJob->reqHdr.die);
        ce = DIE_TO_CE(pJob->reqHdr.die);
        switch(ch)
        {
            case PD1_NAND_CH0_1:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU201 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU202 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH2_4:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU207 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU208 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH3_5:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU209 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU210 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH6_9:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU213 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU214 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH7_8:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU211 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU212 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH10_12:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU215 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU216 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH11_13:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU203 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU204 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            case PD1_NAND_CH14_15:
            {
                if (ce == 0)
                    smSyncNandTemperature2ExtraU205 = gNandTemperatureTbl[pJob->reqHdr.die];
                else if (ce == 1)
                    smSyncNandTemperature2ExtraU206 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            }
            default:
                break;
        }
    }
    #elif(_BOARD_TYPE_ == PS1 || _BOARD_TYPE_ == PS2)
    {
        switch(pJob->reqHdr.die)
        {
            case PS1_NAND_CH0_1:
                smSyncNandTemperature2ExtraU201 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH2_3:
                smSyncNandTemperature2ExtraU202 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH4_5:
                smSyncNandTemperature2ExtraU203 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH6_7:
                smSyncNandTemperature2ExtraU204 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH8_9:
                smSyncNandTemperature2ExtraU205 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH10_11:
                smSyncNandTemperature2ExtraU206 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH12_13:
                smSyncNandTemperature2ExtraU207 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            case PS1_NAND_CH14_15:
                smSyncNandTemperature2ExtraU208 = gNandTemperatureTbl[pJob->reqHdr.die];
                break;
            default:
                break;
        }
    }
    #endif

    gNandTemperatureInfo.issueCnt--;
}
#endif
