//=============================================================================
/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//=============================================================================

//=============================================================================
//
//! @file  Npd.c
//! @brief
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemorySection.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "Fio.h"
#include "Print.h"
#include "MemoryMapShared.h"
#include "Npd.h"
#include "SysInfo.h"

#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
#include "DRR.h"
#include "RegNvmeControllerStandard.h"
#include "SharedVarsSoc.h"
#include "MediaProcessorIpc.h"
#include "MediaIpc.h"
#include "FclMgr.h"
#include "MediaTest.h"
#include "HalDsm.h"
#include "FclLibDsm.h"
#endif

#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
#include "LutMain.h"
#include "LutMsg.h"
#include "LutProcessorIpc.h"
#include "LutMsgProc.h"
#include "LutDbg.h"
#include "SharedVarsSoc.h"
#include "Ftl.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#endif
#if (NAND_TEMPERATURE_DETECT == TRUE)
#include "FirmwareConfig.h"
#endif
#include "TraceLogRecord.h"

#if (NPD_FEATURE_ENABLE)
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
//! @brief: LUT NPD Function
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
static  void        Npd_BuildReadReq(NpdMsg_t *pMsg);
        uint32_t    Npd_PopLutRefresh(void);
        void        Npd_PushLutRefresh(uint32_t value);
#endif

//! @brief: Media NPD Function
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
static void             Npd_PatrolRead_JobInit(void);
static void             Npd_ReadBack_JobInit(void);
static void             Npd_ScanRead_JobInit(void);
static void             Npd_TouchRead_JobInit(void);
static void             Npd_ProcRefreshReq(void);
static void             Npd_ProcRbPendingBlockBmp(void);
static void             Npd_TouchRead_UpdateOrder(TouchReadOdrUpdateType_t type);

static tMMSG_NPD_STATUS Npd_PatrolRead_ProcessJob(void);
static tMMSG_NPD_STATUS Npd_ScanRead_ProcessJob(FioJob_t* pJob);
static tMMSG_NPD_STATUS Npd_ReadBack_ProcessJob(FioJob_t* pJob);
static tMMSG_NPD_STATUS Npd_TouchRead_ProcessJob(FioJob_t* pJob);

static void             Npd_PatrolRead_JobDone(FioJob_t *pJob);
static void             Npd_ScanRead_JobDone(FioJob_t *pJob);
static void             Npd_ReadBack_JobDone(FioJob_t *pJob);
static void             Npd_TouchRead_JobDone(FioJob_t *pJob);

void (*gMediaNpdJobInit[cNpdOp_Count])(void) =
{
    Npd_PatrolRead_JobInit,
    Npd_ReadBack_JobInit,
    Npd_ScanRead_JobInit,
    Npd_TouchRead_JobInit,
    Npd_ProcRefreshReq,
    Npd_ProcRbPendingBlockBmp,
};

void (*gMediaNpdJobDone[cNpdOp_Count])(FioJob_t *pJob) =
{
    Npd_PatrolRead_JobDone,
    Npd_ReadBack_JobDone,
    Npd_ScanRead_JobDone,
    Npd_TouchRead_JobDone,
    NULL,
    NULL,
};

static void     Npd_ScanRead_BuildJobReq(FioJob_t *pJob, NpdPga_t pgaAddr);
static void     Npd_ReadBack_BuildJobReq(FioJob_t *pJob, NpdPga_t pgaAddr);

static uint32_t Npd_PeekBuffer(NpdBufInfo_t *bufInfo);
static void     Npd_PopBuffer(NpdBufInfo_t *bufInfo);
static uint32_t Npd_PushBuffer(NpdBufInfo_t *bufInfo, uint32_t data);

#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
LutNpdInfo_t         gLutNpdInfo;
volatile uint32_t    gLutCurPrTimeTick = 0;
uint32_t             gLutNpdCmdCnt = 0;
#endif

#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))
NpdOpCode_t         gNpdOpIdx = 0;

#if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
NpdOpCode_t         gNpdStartIdx = 0;
#endif

MediaNpdInfo_t      gMedaNpdInfo;

// Patrol
NpdPrInfo_t         gNpdPrInfo;

// Scan
NpdScInfo_t         gNpdScInfo;

// Touch
NpdTouchReadInfo_t  gNpdTouchReadInfo;
uint32_t            gCurrCpuMediaPeriodicTrTick;

// Read back
NpdRbInfo_t         gNpdRbInfo;
NpdRbPendingInfo_t  gNpdRbPdInfo;

// Refresh Criteria
uint32_t gNpdRefreshRu[FIO_MAX_JOB_NUM];
uint32_t gNpdRefreshProc;
uint32_t gNpdRefreshCnt;
uint32_t gNpdRefreshHeadIdx;
uint32_t gNpdRefreshTailIdx;

// test
#if (NPD_WEAKBLOCKBMP_TEST_DEFINE)
TimerTick_t gTick;
TimerTick_t gLoopTick;
#endif

#if (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE)
TimerTick_t gTick2;
TimerTick_t gLoopTick2;
#endif

#if NPD_FEATURE_ENABLE && MEDIA_TRACELOG
NpdFeatureInfo_t gNpdFeatureState = {0};
#endif

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

#if(NAND_TEMPERATURE_DETECT == TRUE)
uint32_t   gCurrCpuMediaPeriodicTempratureTick;
#endif

#if (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE)
volatile uint32_t   gCurrCpuMediaPeriodicScTestTick;
         uint32_t   gScanReadTestFlag;
#endif

uint32_t    gNpdTraceLogTimerTick;

#endif ///< (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)

#endif

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief NPD side initialization

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Npd_OneTimeInit(void)
{
    // TODO LUT INITIAL
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    MEM_CLR(&gLutNpdInfo, sizeof(LutNpdInfo_t));

    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
    gLutNpdInfo.lutRfInfo.rfCnt = 0;
    gLutNpdInfo.lutRfInfo.rfHeadIdx = 0;
    gLutNpdInfo.lutRfInfo.rfTailIdx = 0;
    gLutNpdInfo.lutRfInfo.rfQueue = (uint32_t*)DDR_AllocBuffer("NPD lut refresh request queue", NPD_MAX_RF_REQ_CNT * sizeof(uint32_t), 8);
    MEM_CLR(gLutNpdInfo.lutRfInfo.rfQueue, ALIGN_CEIL(NPD_MAX_RF_REQ_CNT * sizeof(uint32_t), 8));
    MEM_CLR(&gLutNpdInfo.lutRfInfo.rfRecord, sizeof(LutNpdRfRecordInfo_t));
    MEM_COPY(&gLutNpdInfo.lutRfInfo.rfRecord, &SYSINFO->d.LogInfo.d.LogSmartAdd.npd, sizeof(LutNpdRfRecordInfo_t));
    #endif

    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    gLutNpdInfo.lutPrInfo.msgDone = 1;
    gLutNpdInfo.lutPrInfo.powerOnDone = 0;
    gLutNpdInfo.lutPrInfo.prDieInfo = MEM_AllocDtcm(NPD_PR_PU_TABLE_SIZE, 4);
    MEM_CLR(gLutNpdInfo.lutPrInfo.prDieInfo, NPD_PR_PU_TABLE_SIZE);

    gLutNpdInfo.lutPrInfo.mode      = cPrPowerOn;
    gLutNpdInfo.lutPrInfo.targetBlk = SI_SLC_RU_PER_PU;
    gLutNpdInfo.lutPrInfo.currBlk   = SI_SLC_RU_PER_PU;
    gLutCurPrTimeTick               = 0;

    if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
    {
        gLutNpdInfo.lutPrInfo.timerThr  = NPD_PR_POWER_ON_PR_CYCLE * NPD_PR_POWER_ON_CYCLE_PER_HOUR;
        Debug_Log(cLogNpd, cLogInfo, ("[PR] POWER ON Patrol Cycle %d hrs.Timer threshlod|%d ms Uint|%d ms\n", NPD_PR_POWER_ON_PR_CYCLE, gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_POWER_ON_CYCLE_PER_HOUR));
    }
    else
    {
        gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_DEFAULT_PR_CYCLE * NPD_PR_CYCLE_PER_DAY;
        Debug_Log(cLogNpd, cLogInfo, ("[PR] Patrol Cycle %d days.Timer threshlod|0x%x ms Uint|%d ms\n", NPD_PR_DEFAULT_PR_CYCLE, gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_CYCLE_PER_DAY));
    }
    #if (LUT_TRACELOG_ENABLE)
    Npd_TraceLog_Update(cPowerOnSet);
    #endif
    #endif


    #if ((NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE))
        Npd_LutReadDisturbInfo (0,0,ENABLE);
    #endif


    // TODO MEDIA INITIAL
    #elif ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))

    MEM_CLR(&gMedaNpdInfo, sizeof(MediaNpdInfo_t));
    gMedaNpdInfo.weight[cNpdOp_PatrolRead]             = NPD_PR_MAX_JOB_CNT;
    gMedaNpdInfo.weight[cNpdOp_ReadBack]               = NPD_RB_MAX_JOB_CNT;
    gMedaNpdInfo.weight[cNpdOp_ScanRead]               = NPD_RD_MAX_JOB_CNT;
    gMedaNpdInfo.weight[cNpdOp_TouchRead]              = NPD_TR_MAX_JOB_CNT;
    gMedaNpdInfo.weight[cNpdOp_ProcRefresh]            = 1; // Default value
    gMedaNpdInfo.weight[cNpdOp_ProcRbPendingBlockBmp]  = 1; // Default value

    gNpdOpIdx = 0;

    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    MEM_CLR(&gNpdPrInfo, sizeof(NpdPrInfo_t));
    #if (MEDIA_TRACELOG)
    gNpdFeatureState.npdfunc.bit.patrol = ENABLE;
    #endif
    #endif

    #if (NPD_FEATURE_TOUCH_READ_ENABLE)
    #if (MEDIA_TRACELOG)
    gNpdFeatureState.npdfunc.bit.touchRead = ENABLE;
    #endif
    Debug_Log(cLogNpd, cLogInfo, ("NPD Touch Read Initial\n"));

    /// 1. power on Touch all block
    MEM_CLR(&gNpdTouchReadInfo, sizeof(NpdTouchReadInfo_t));
    gNpdTouchReadInfo.targetBlock  = SI_SLC_RU_PER_PU;
    gNpdTouchReadInfo.currentBlock = SI_SLC_RU_PER_PU;
    gNpdTouchReadInfo.mode = cTrPowerOn;
    Debug_Log(cLogNpd, cLogDebug, ("NPD Touch Read Power On Start !!! mode =%d TBLK|%d CBLK|%d\n", gNpdTouchReadInfo.mode, gNpdTouchReadInfo.targetBlock, gNpdTouchReadInfo.currentBlock));
    Npd_TouchRead_PowerOn();

    /// 2.Refresh info data
    MEM_CLR(&gNpdTouchReadInfo, sizeof(NpdTouchReadInfo_t));
    gNpdTouchReadInfo.mode = cTrPeriodic;
    gNpdTouchReadInfo.timerThreshold = NPD_TOUCHREAD_CYCLE_TIME / gNfInfo.numBlockLogical;
    gCurrCpuMediaPeriodicTrTick = 0;
    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    #if(NAND_TEMPERATURE_DETECT == TRUE)
    gCurrCpuMediaPeriodicTempratureTick = 0;
    #endif
    #endif
    gNpdTouchReadInfo.currentDie   = MEDA_NUMBER;
    gNpdTouchReadInfo.currentBlock = SI_SLC_RU_PER_PU;
    gNpdTouchReadInfo.targetBlock  = SI_SLC_RU_PER_PU;
    Debug_Log(cLogNpd, cLogInfo, ("NPD Touch Read Power On Done !!! mode =%d TBLK|%d CBLK|%d\n", gNpdTouchReadInfo.mode, gNpdTouchReadInfo.targetBlock, gNpdTouchReadInfo.currentBlock));
    #endif // NPD_FEATURE_TOUCH_READ_ENABLE

    #if (NPD_FEATURE_READ_DISTURB_ENABLE)
    #if (MEDIA_TRACELOG)
    gNpdFeatureState.npdfunc.bit.scanRead = ENABLE;
    #endif
    Debug_Log(cLogNpd, cLogInfo, ("NPD Read Disturb Initial\n"));
    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    // Read Count Table
    NpdRcTblInfo_t *rcTblInfo;
    // rcTblInfo = DDR_AllocBuffer("rcTblInfo", sizeof(rcTblInfo) * NPD_RD_READCNT_TBL_BITS, 8);
    // MEM_CLR(rcTblInfo, ALIGN_CEIL(sizeof(rcTblInfo) * NPD_RD_READCNT_TBL_BITS, 8));
    rcTblInfo = DDR_AllocBuffer("rcTblInfo", sizeof(NpdRcTblInfo_t) * (gNfInfo.numDie * gNfInfo.numBlockLogical * NPD_RD_GROUP_NUM), 8);
    MEM_CLR(rcTblInfo, ALIGN_CEIL(sizeof(NpdRcTblInfo_t) * (gNfInfo.numDie * gNfInfo.numBlockLogical * NPD_RD_GROUP_NUM), 8));
    smNpdRcTblInfo = (uint32_t)rcTblInfo;
    smNpdScanReadCnt = 0;
    Debug_Log(cLogNpd, cLogInfo, ("NPD Read Disturb init read count table Done\n"));
    #endif

    // Scan Read Buf
    NpdBufInfo_t *scBufInfo;
    scBufInfo = (NpdBufInfo_t *)MEM_AllocDtcm(sizeof(NpdBufInfo_t), 4);
    MEM_CLR(scBufInfo, sizeof(NpdBufInfo_t));

    uint32_t *scBuf;
    scBuf = (uint32_t *)DDR_AllocBuffer("scBuf", sizeof(uint32_t) * NPD_RD_SCAN_BUF_SIZE, 8);
    MEM_CLR(scBuf, ALIGN_CEIL(sizeof(uint32_t) * NPD_RD_SCAN_BUF_SIZE, 8));
    scBufInfo->buf = scBuf;
    scBufInfo->size = NPD_RD_SCAN_BUF_SIZE;
    gNpdScInfo.bufInfo = scBufInfo;

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1) && (NPD_FEATURE_READ_DISTURB_ENABLE) &&(NPD_READ_DISTURB_TEST_DEFINE)
    gCurrCpuMediaPeriodicScTestTick = 0;
    gScanReadTestFlag = TRUE;
    Npd_ScanRead_DumpBufInfo(cPowerOnSet);
    #endif

    #endif // NPD_FEATURE_READ_DISTURB_ENABLE

    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
    #if (MEDIA_TRACELOG)
    gNpdFeatureState.npdfunc.bit.refresh = ENABLE;
    #endif
    Debug_Log(cLogNpd, cLogInfo, ("NPD Refresh Criteria Initial\n"));
    MEM_CLR(gNpdRefreshRu, sizeof(uint32_t) * FIO_MAX_JOB_NUM);
    gNpdRefreshProc    = 0;
    gNpdRefreshCnt     = 0;
    gNpdRefreshHeadIdx = 0;
    gNpdRefreshTailIdx = 0;

    // Read Back Pending Info
    gNpdRbPdInfo.currPgaAddr.die = MEDA_NUMBER;

    // Read Back Buf
    NpdBufInfo_t *rbBufInfo;
    rbBufInfo = (NpdBufInfo_t *)MEM_AllocDtcm(sizeof(NpdBufInfo_t), 4);
    MEM_CLR(rbBufInfo, sizeof(NpdBufInfo_t));

    uint32_t *rbBuf;
    rbBuf = (uint32_t *)DDR_AllocBuffer("rbBuf", NPD_READBACK_BUF_SIZE * sizeof(uint32_t), 8);
    MEM_CLR(rbBuf, ALIGN_CEIL(NPD_READBACK_BUF_SIZE * sizeof(uint32_t), 8));
    rbBufInfo->buf = &rbBuf[0];
    rbBufInfo->size = NPD_READBACK_BUF_SIZE;
    gNpdRbInfo.bufInfo = rbBufInfo;

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    // Weak Block Bitmap
    uint32_t *npdWeakBlkBmp;
    npdWeakBlkBmp = DDR_AllocBuffer("npdWeakBlkBmp", gNfInfo.numDie * NPD_BLKBMP_TBLNUM * gNfInfo.numPlane * sizeof(uint32_t), 8);
    MEM_CLR(npdWeakBlkBmp, ALIGN_CEIL(gNfInfo.numDie * NPD_BLKBMP_TBLNUM * gNfInfo.numPlane * sizeof(uint32_t), 8));
    smNpdWeakBlkBmp = (uint32_t)npdWeakBlkBmp;

    // Read Back Pending Block Bitmap
    uint32_t *npdRbPendingBlkBmp;
    npdRbPendingBlkBmp = DDR_AllocBuffer("npdRbPendingBlkBmp", gNfInfo.numDie * NPD_BLKBMP_TBLNUM * gNfInfo.numPlane * sizeof(uint32_t), 8);
    MEM_CLR(npdRbPendingBlkBmp, ALIGN_CEIL(gNfInfo.numDie * NPD_BLKBMP_TBLNUM * gNfInfo.numPlane * sizeof(uint32_t), 8));
    smNpdRbPendingBlkBmp = (uint32_t)npdRbPendingBlkBmp;
    Debug_Log(cLogNpd, cLogInfo, ("NPD Refresh Criteria init weakBmp pendingBmp done\n"));

    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE) && (NPD_WEAKBLOCKBMP_TEST_DEFINE)
    Npd_DumpBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, 0, 0, 0)), cRebuildWeakBlkBitMap);
    #endif

    #endif // _CPU_FUNC_

    #endif // NPD_FEATURE_REFRESH_CRITERIA_ENABLE

    #if(NAND_TEMPERATURE_DETECT == TRUE)
    MEM_CLR(&gNandTemperatureInfo, sizeof(NandTemperatureInfo_t));
    gNandTemperatureInfo.currentDie = MEDA_NUMBER;
    gTempDieLimit = NAND_CHANNELS * NAND_CES / 2;
    #endif


    #if((NPD_FEATURE_ENABLE) && (MEDIA_TRACELOG))
    Npd_TraceLog_Update(cPowerOnSet);
    #endif


    #endif // _CPU_FUNC_

    Debug_Log(cLogNpd, cLogInfo, ("NPD InitDone\n"));
}

//-----------------------------------------------------------------------------
/******************************************************************************

    LUT CODE

******************************************************************************/
//-----------------------------------------------------------------------------
#if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
//-----------------------------------------------------------------------------
/**
    @brief NPD- Process NPD MSG in LUT

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutProcNpdReq(void)
{
    tFMSG_CMD_STATUS cmdStatus;

    LutMsg_t *pMsg = LutMsg_PopHead(FMSG_POOL_WAIT_NPD);
    ASSERT(pMsg != NULL);

    cmdStatus = gLutProcMsgFuncTable[pMsg->hdr.b.opCode].fptr((LutMsg_t*)pMsg);

    if (cmdStatus == FMSG_CMD_COMPLETE)
    {
        LutMsg_PushTail(FMSG_POOL_FREE, pMsg);
    }
    else if (cmdStatus == FMSG_CMD_HALT)
    {
        LutMsg_PushHead(FMSG_POOL_WAIT_NPD, pMsg);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_NPD, pMsg);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Create Refresh MSG in LUT

**/
//-----------------------------------------------------------------------------
void Npd_LutCreateRfMsg(void)
{
    // D_PRINTF("Create Refresh msg\n");

    // Step 1: Create Refresh req msg to buffer
    NpdMsg_t *pMsg;
    uint32_t dw0;
    pMsg = (NpdMsg_t *)LutMsg_PopHead(FMSG_POOL_FREE);
    ASSERT(pMsg != NULL);

    dw0 = Npd_PopLutRefresh();
    pMsg->hdr.b.opCode = cLutOpNpdRf;
    pMsg->rfInfo.die = dw0 & 0xFF;
    pMsg->rfInfo.plane = (dw0 >> NPD_PLANE_SHIFT) & NAND_PLANES_MASK;
    pMsg->rfInfo.ru = (dw0 >> NPD_BLK_SHIFT) & NAND_BLOCKS_PER_PLANE_MASK;
    pMsg->rfInfo.type = (dw0 >> NPD_TYPE_SHIFT) & NPD_TYPE_MASK;

    LutMsg_PushTail(FMSG_POOL_WAIT_NPD, (LutMsg_t *)pMsg);

    // Step 2: Create Refresh done msg to media
    NpdMsg_t msg = {0};
    msg.rfInfo.subOpCode = cReqMediaNpdSyncRefreshDone;
    msg.localParam[5] = dw0 & 0xFF; // use die to send back the original BE CPU
    Npd_BuildReadReq(&msg);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Create Patrol Read MSG in LUT

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutCreatePrMsg(void)
{
    NpdMsg_t *pMsg;
    pMsg = (NpdMsg_t *)LutMsg_PopHead(FMSG_POOL_FREE);
    // D_PRINTF("Create Patrol msg\n");

    ASSERT(pMsg != NULL);

    pMsg->hdr.b.opCode = cLutOpNpdPr;
    pMsg->prInfo.currBlk = gLutNpdInfo.lutPrInfo.currBlk;

    MEM_CLR(gLutNpdInfo.lutPrInfo.prDieInfo, NPD_PR_PU_TABLE_SIZE);

    LutMsg_PushTail(FMSG_POOL_WAIT_NPD, (LutMsg_t *)pMsg);

    gLutNpdInfo.lutPrInfo.msgDone = 0;

    if (++gLutNpdInfo.lutPrInfo.currBlk >= gNfInfo.numBlockLogical)
    {
        gLutNpdInfo.lutPrInfo.currBlk = SI_SLC_RU_PER_PU;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Pause patrol read and record current information when shutdown

**/
//-----------------------------------------------------------------------------
void Npd_LutPausePr(void)
{
    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    gLutNpdInfo.lutPrInfo.timerThr = 0xFFFFFFFF;
    gLutNpdInfo.lutPrInfo.targetBlk = gLutNpdInfo.lutPrInfo.currBlk;
    gLutNpdInfo.lutPrInfo.gpTableBit = 0;
    gLutNpdInfo.lutPrInfo.recDone = 0;
    gLutNpdInfo.lutPrInfo.msgDone = 1;
    MEM_CLR(gLutNpdInfo.lutPrInfo.prDieInfo, NPD_PR_PU_TABLE_SIZE);
    #endif
    Debug_Log(cLogNpd, cLogInfo, ("[PR] Pause Patrol Read\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief Restore patrol read information when reset

**/
//-----------------------------------------------------------------------------
void Npd_LutRestorePr(void)
{
    if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
    {
        gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_POWER_ON_PR_CYCLE * NPD_PR_POWER_ON_CYCLE_PER_HOUR;
        gLutCurPrTimeTick = 0;
        Debug_Log(cLogNpd, cLogInfo, ("[PR] Restore POWER ON Patrol Cycle %d hrs.Timer threshlod|%d ms Uint|%d ms\n", NPD_PR_POWER_ON_PR_CYCLE, gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_POWER_ON_CYCLE_PER_HOUR));
    }
    else
    {
        gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_DEFAULT_PR_CYCLE * NPD_PR_CYCLE_PER_DAY;
        gLutCurPrTimeTick = 0;
        Debug_Log(cLogNpd, cLogInfo, ("[PR] Restore Patrol Cycle %d days.Timer threshlod|0x%x ms Uint|%d ms\n", NPD_PR_DEFAULT_PR_CYCLE, gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_CYCLE_PER_DAY));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Build Read Request in LUT

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
static void Npd_BuildReadReq(NpdMsg_t *pMsg)
{
    FioReq_t *pReq = NULL;
    uint8_t issueReadCount;
    uint32_t waitPool;

    pReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pReq->sq                  = (FioReqSq_t){0};
    pReq->pMsgHost            = NULL;

    pReq->reqHdr.op           = pMsg->localParam[0];
    pReq->reqHdr.cpuId        = _CPU_FUNC_;
    pReq->reqHdr.readFlowCtrl = cXferFwll;

    pReq->sq.css              = BE_REQ_NPD;
    pReq->sq.flag             = FIO_F_MUTE;
    pReq->sq.paaCnt           = gNfInfo.numFrag;
    pReq->sq.sAu              = 0;

    //Fill Msg
    pReq->sq.paaAddr          = pMsg->localParam[1];
    pReq->sq.bufAddr          = (pMsg->localParam[2] >> SSD_ADDR_SHIFT);
    pReq->sq.dieInfoAddr      = pMsg->localParam[3];
    pReq->reqHdr.auFmt        = pMsg->localParam[4];
    pReq->reqHdr.die          = pMsg->localParam[5];

    if (pReq->reqHdr.op == cReqMediaNpdPatrolRead)
    {
        pReq->sq.flag |= (gLutNpdInfo.lutPrInfo.forceOrder) ? FIO_F_FORCE_ORDER : 0;
    }

    waitPool = FIO_REQ_POOL_WAIT_NPD_BE0_IPC + BE_CORE_ID(pMsg->localParam[5]);
    FIO_PushReq(waitPool, pReq);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Record Die Info and decide to issue req in LUT when SSD is power on.

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutPRRecordDieInfo(uint8_t PU, uint32_t blk)
{
    uint32_t state;
    uint8_t  cpuId = BE_CORE_ID(PU);
    uint32_t puOfst = NPD_PR_PU_OFST_PER_CPU(PU), stream, plmtID, plmtPU, orderOfst;

    /// Use SRU to check blk state
    plmtPU = SRU_PU_ID;
    state  = SRU_NODE_ST(blk);    // POOL

    if ((state >= RU_STATE_OPEN) && (state < RU_STATE_CLOSE))
    {
        stream = state - RU_STATE_OPEN; // Stream
        plmtID = PLMTID(CURR_PLMT_PU_ID, stream);

        if ((gLutNpdInfo.lutPrInfo.currWl + NPD_REMAIN_WL) < (gPlmtMgr[plmtID].paaL.page / gNfInfo.numProgUnit))
        {
            if (PU_RU_NODE_ST(PU, blk) != RU_STATE_DEFECT)
                NPD_PR_PU_TABLE_SET(puOfst, cpuId);
        }
    }
    else if ((state >= RU_STATE_CLOSE) && (state < RU_STATE_GC))
    {
        if (PU_RU_NODE_ST(PU, blk) != RU_STATE_DEFECT)
            NPD_PR_PU_TABLE_SET(puOfst, cpuId);
        /// Check AU FMT
    }

    /// 8 PU chain to 1 group, last group need to PU +3 to check whether over Max die,  and check die Info
    if (((PU % NPD_PR_PU_NUM_PER_GP) == NPD_PR_LAST_PU_PER_GP) || (PU == (gNfInfo.numDie - 1)))
    {
        if (NPD_PR_PU_TABLE_CHK(puOfst, 0) | NPD_PR_PU_TABLE_CHK(puOfst, 1) | NPD_PR_PU_TABLE_CHK(puOfst, 2))
            gLutNpdInfo.lutPrInfo.gpTableBit |= BIT(PU / NPD_PR_PU_NUM_PER_GP);

        // D_PRINTF("PU|%d.GP|0x%x.INFO|0x%x.0x%x.0x%x. IDX|%d.%d.%d\n", PU, gLutNpdInfo.lutPrInfo.gpTableBit
        //         , NPD_PR_PU_TABLE_CHK(puOfst, 0), NPD_PR_PU_TABLE_CHK(puOfst, 1), NPD_PR_PU_TABLE_CHK(puOfst, 2)
        //         , NPD_PR_PU_TABLE_IDX(puOfst,0), NPD_PR_PU_TABLE_IDX(puOfst,1), NPD_PR_PU_TABLE_IDX(puOfst,2));
    }

    if (++gLutNpdInfo.lutPrInfo.currDie >= gNfInfo.numDie)
    {
        gLutNpdInfo.lutPrInfo.currDie = 0;
        gLutNpdInfo.lutPrInfo.recDone = 1;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Handle Patrol Read MSG in LUT when SSD is power on.

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutPatrolRead_PowerOn(NpdMsg_t *pMsg, uint32_t die, uint8_t cpuId)
{
    uint32_t  currBlk, currWl, puOfst, PU;
    uint8_t   cpuOffst;
    FtlFragPba4B_t pba = {0};

    PU       = die + cpuId; // PU have to offset
    puOfst   = NPD_PR_PU_OFST_PER_CPU(PU);
    cpuOffst = cpuId;

    /// Fill target PAA
    currBlk = pMsg->prInfo.currBlk;
    currWl  = gLutNpdInfo.lutPrInfo.currWl; // Only to Change Wl Group

    pba.b.wl       = currWl;
    pba.b.block    = currBlk;
    pba.b.pageType = (currWl + gLutNpdInfo.lutPrInfo.prOrder.currPass) % gNfInfo.numProgUnit;
    gLutNpdInfo.lutPrInfo.forceOrder = 0;

    pMsg->prInfo.subOpCode = cReqMediaNpdPatrolRead;
    pMsg->prInfo.paaAddr   = pba.all32;
    // pMsg->prInfo.buffAddr  = (uint32_t) gPrReadBuff;
    pMsg->prInfo.puInfAddr = NPD_PR_PU_TABLE_CHK(puOfst, cpuOffst);
    pMsg->prInfo.auFmt = cMediaAuFmtNpdPr4KBAux + (gStreamAuFmt[SRU_NODE_STRM(currBlk)] - cMediaAuFmtE2e4KBAux);
    pMsg->prInfo.die       = PU;


    Npd_BuildReadReq(pMsg);

    gLutNpdInfo.lutPrInfo.medaIssue |= BIT(cpuOffst);

    // if ((cpuId == 0) && (die == 0) && (currBlk == 0))
    //     D_PRINTF("[TEST] Power_On CPU|%d.PU|%d.INFO|0x%x.IsueBit|0x%x.WL|%d\n", cpuOffst, PU, pMsg->prInfo.puInfAddr, gLutNpdInfo.lutPrInfo.medaIssue, currWl);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Handle Patrol Read MSG in LUT

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutPatrolRead_Run_Time(NpdMsg_t *pMsg, uint32_t die, uint8_t cpuId)
{
    uint32_t  currBlk, currWl, puOfst, PU;
    uint8_t   cpuOffst;
    FtlFragPba4B_t pba = {0};

    PU       = die + cpuId; // PU have to offset
    puOfst   = NPD_PR_PU_OFST_PER_CPU(PU);
    cpuOffst = cpuId;

    /// Fill target PAA
    currBlk = pMsg->prInfo.currBlk;
    currWl  = gLutNpdInfo.lutPrInfo.currWl;

    pba.b.wl = currWl;
    pba.b.block = currBlk;

    if (PR_CHECK_FORCE_ORDER(currWl / NPD_PR_STRING_NUM))
    {
        pba.b.pageType = 0;
        gLutNpdInfo.lutPrInfo.forceOrder = 1;
        // if (pMsg->prInfo.mediaId == 0)
        //     D_PRINTF("Hit force order|%d\n", currWl / NPD_PR_STRING_NUM);
    }
    else
    {
        pba.b.pageType = (currWl + gLutNpdInfo.lutPrInfo.prOrder.currPass) % gNfInfo.numProgUnit;
        gLutNpdInfo.lutPrInfo.forceOrder = 0;
    }

    pMsg->prInfo.subOpCode = cReqMediaNpdPatrolRead;
    pMsg->prInfo.paaAddr   = pba.all32;
    // pMsg->prInfo.buffAddr  = (uint32_t) gPrReadBuff;
    pMsg->prInfo.puInfAddr = NPD_PR_PU_TABLE_CHK(puOfst, cpuOffst);
    pMsg->prInfo.auFmt = cMediaAuFmtNpdPr4KBAux + (gStreamAuFmt[SRU_NODE_STRM(currBlk)] - cMediaAuFmtE2e4KBAux);
    pMsg->prInfo.die       = PU;

    Npd_BuildReadReq(pMsg);

    gLutNpdInfo.lutPrInfo.medaIssue |= BIT(cpuOffst);

    // if ((cpuId == 0) && (die == 0) && (currBlk % 500 == 0))
    //     D_PRINTF("[NPD_PR] Run TIme CPU|%d.PU|%d.INFO|0x%x.IsueBit|0x%x.WL|%d\n", cpuOffst, PU, pMsg->prInfo.puInfAddr, gLutNpdInfo.lutPrInfo.medaIssue, currWl);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Send Power On Done Msg

    @param cpuId
**/
//-----------------------------------------------------------------------------
void Npd_LutPatrolRead_SendPowerOnDone(void)
{
    FioReq_t *pReq = NULL;
    uint32_t waitPool;
    uint32_t cpuId;

    for (cpuId = 0; cpuId < BE_CPU_NUM; cpuId++)
    {
        pReq = FIO_PopReqHead(FIO_REQ_POOL_FREE);
        pReq->sq = (FioReqSq_t){0};
        pReq->reqHdr.op = cReqMediaNpdPrPowerOnDone;
        pReq->sq.css = BE_REQ_NPD;

        waitPool = FIO_REQ_POOL_WAIT_NPD_BE0_IPC + cpuId;
        FIO_PushReq(waitPool, pReq);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Patrol Read INFO

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_LutReqDone(MsgReqCq_t *pMsg)
{
    uint32_t opCode = pMsg->reqHdr.op;

    #if (MEDIA_BYPASS_ASSERT == TRUE)
    if (pMsg->reqHdr.status & FIO_S_ASSERT_ERR)
    {
        // Enter admin mode
        DebugDump_Trigger(MAIN_STOP_MEDIA_UNEXPECTED_ERROR, 0, 0, __FILE__, __LINE__);
    }
    #endif

    switch (opCode)
    {
        case cReqMediaNpdPatrolRead:
        {
            gLutNpdInfo.lutPrInfo.medaIssue &= ~BIT(BE_CORE_ID(pMsg->reqHdr.die));
            break;
        }

        #if (MEDIA_BYPASS_ASSERT == TRUE)
        case cReqMediaNpdReadBack:
        case cReqMediaNpdScanRead:
        case cReqMediaNpdTouchRead:
        {
            break;
        }
        #endif

        case cReqMediaNpdRefreshCriteria:
        {
            #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
            uint32_t dw0;
            uint16_t die, pl, ru, type;

            die = pMsg->reqHdr.die;
            pl = pMsg->error & NPD_PLANE_MASK;
            ru = (pMsg->error >> NPD_PLANE_BIT) & NAND_BLOCKS_PER_PLANE_MASK;
            type = pMsg->reqHdr.refreshType;
            dw0 = NPD_PUSH_RU_TO_REFRESH_DW0(die, pl, ru, type);

            Npd_PushLutRefresh(dw0);

            Debug_Log(cLogNpd, cLogInfo, ("[NPD ] LUT    Refresh  TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x DW0|0x%x RC|%d\n", type, die, ru, pl, dw0, gLutNpdInfo.lutRfInfo.rfCnt));

            #endif

            break;
        }

        default:
            D_PRINTF("Wrong Op Code\n");
            break;
    }
}

DRAM_CODE uint32_t Npd_PopLutRefresh(void)
{
    uint32_t value;

    ASSERT(gLutNpdInfo.lutRfInfo.rfCnt != 0);
    gLutNpdInfo.lutRfInfo.rfCnt--;
    value = gLutNpdInfo.lutRfInfo.rfQueue[gLutNpdInfo.lutRfInfo.rfHeadIdx];
    gLutNpdInfo.lutRfInfo.rfQueue[gLutNpdInfo.lutRfInfo.rfHeadIdx] = 0;
    if (++gLutNpdInfo.lutRfInfo.rfHeadIdx >= NPD_MAX_RF_REQ_CNT) gLutNpdInfo.lutRfInfo.rfHeadIdx = 0;
    return value;
}

DRAM_CODE void Npd_PushLutRefresh(uint32_t value)
{
    gLutNpdInfo.lutRfInfo.rfQueue[gLutNpdInfo.lutRfInfo.rfTailIdx] = value;
    gLutNpdInfo.lutRfInfo.rfCnt++;
    if (++gLutNpdInfo.lutRfInfo.rfTailIdx >= NPD_MAX_RF_REQ_CNT) gLutNpdInfo.lutRfInfo.rfTailIdx = 0;
}

DRAM_CODE void Npd_LutRefreshQueueInfo(void)
{
    uint8_t idx;

    Debug_Log(cLogNpd, cLogInfo, ("[RF] Dump LUT Refresh Queue Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RF] rfHeadIdx.rfTailIdx|%d.%d\n", gLutNpdInfo.lutRfInfo.rfHeadIdx, gLutNpdInfo.lutRfInfo.rfTailIdx));
    Debug_Log(cLogNpd, cLogInfo, ("[RF] rfCnt|%d\n", gLutNpdInfo.lutRfInfo.rfCnt));

    if (gLutNpdInfo.lutRfInfo.rfCnt)
    {
        for (idx = 0; idx < NPD_MAX_RF_REQ_CNT; idx++)
        {
            Debug_Log(cLogNpd, cLogInfo, ("[RF] LUT  Buf[%4d]: DW0|0x%x TYPE|%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x\n",
                                          idx, gLutNpdInfo.lutRfInfo.rfQueue[idx],
                                          (gLutNpdInfo.lutRfInfo.rfQueue[idx] >> NPD_TYPE_SHIFT) & NPD_TYPE_MASK,
                                          gLutNpdInfo.lutRfInfo.rfQueue[idx] & 0xFF,
                                          (gLutNpdInfo.lutRfInfo.rfQueue[idx] >> NPD_BLK_SHIFT) & NAND_BLOCKS_PER_PLANE_MASK,
                                          (gLutNpdInfo.lutRfInfo.rfQueue[idx] >> NPD_PLANE_BIT) & NPD_PLANE_MASK));

        }
    }
    Debug_Log(cLogNpd, cLogInfo, ("[RF] Dump LUT Refresh Record Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RF] Record HostR|%d PR|%d RB|%d SR|%d RDLimit|%d\n",
                                  gLutNpdInfo.lutRfInfo.rfRecord.numHostReadRefreshCnt,
                                  gLutNpdInfo.lutRfInfo.rfRecord.numPatrolReadRefreshCnt,
                                  gLutNpdInfo.lutRfInfo.rfRecord.numReadBackRefreshCnt,
                                  gLutNpdInfo.lutRfInfo.rfRecord.numScanReadRefreshCnt,
                                  gLutNpdInfo.lutRfInfo.rfRecord.numReadDisturbLimitRefreshCnt));
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Dump Read Disturb Info

    @param die
    @param block
    @return void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Npd_LutReadDisturbInfo(uint32_t die, uint32_t block, uint32_t testFlag)
{
    Debug_Log(cLogNpd, cLogInfo, ("[RD] Dump Read Disturb Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RD] NPD_RD_LAYER_PER_GROUP     %d\n", NPD_RD_LAYER_PER_GROUP));
    Debug_Log(cLogNpd, cLogInfo, ("[RD] NPD_RD_GROUP_NUM           %d\n", NPD_RD_GROUP_NUM));
    Debug_Log(cLogNpd, cLogInfo, ("[RD] NPD_RD_READCNT_THRESHOLD   %d\n", NPD_RD_READCNT_THRESHOLD));
    Debug_Log(cLogNpd, cLogInfo, ("[RD] NPD_RD_SCANREAD_LIMIT      %d\n", NPD_RD_SCANREAD_LIMIT));

    #if (NPD_READ_DISTURB_TEST_DEFINE)
    if (testFlag)
    {
        NpdRcTblInfo_t *rcTblInfo;
        rcTblInfo = (NpdRcTblInfo_t *)smNpdRcTblInfo;
        uint16_t i, j, k;

        for (i = 0; i < gNfInfo.numDie; i++)
        {
            for (j = 0; j < gNfInfo.numBlockLogical; j++)
            {
                for (k = 0; k < NPD_RD_GROUP_NUM; k++)
                {
                    rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(i, j, k)].readCnt = NPD_RD_READCNT_THRESHOLD - 10;
                    rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(i, j, k)].scanCnt = 0;
                }
            }
        }
    }
    #endif

    if (die != 0xFFFF && block != 0xFFFF)
    {
        NpdRcTblInfo_t *rcTblInfo;
        rcTblInfo = (NpdRcTblInfo_t *)smNpdRcTblInfo;
        uint16_t idx;
        NpdPga_t pgaAddr;

        Debug_Log(cLogNpd, cLogInfo, ("[RD] Dump Read Count Table\n"));
        Debug_Log(cLogNpd, cLogInfo, ("[RD] Die.Block|%4x.%4x\n", die, block));
        Debug_Log(cLogNpd, cLogInfo, ("[RD] Group|ReadCnt.ScanCnt\n"));
        for (idx = 0; idx < NPD_RD_GROUP_NUM; idx++)
        {
            Debug_Log(cLogNpd, cLogInfo, ("[RD]  %4x|%7d.%2d\n", idx, rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(die, block, idx)].readCnt, rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(die, block, idx)].scanCnt));
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Patrol Read INFO

    @param[in]  pMsg

    @return     void
**/
//-----------------------------------------------------------------------------
DRAM_CODE void Npd_LutPatrolInfo(uint32_t* param)
{
    uint16_t op;

    D_PRINTF("[NPD ] Patrol Read Information\n");

    op  = param[0];

    switch(op)
    {
        case cNpdPrDumpInfo:
        {
            Debug_Log(cLogNpd, cLogInfo, ("[PR] Dump Info\n"));
            Debug_Log(cLogNpd, cLogInfo, ("[PR] History group Info\n"));
            Debug_Log(cLogNpd, cLogInfo, ("[PR] STR|%d.WLGp|%d.LAYERPERGP|%d\n", NPD_PR_STRING_NUM, NPD_PR_WL_GROUP_NUM, NPD_PR_LAYER_NUM_PER_GROUP));

            Debug_Log(cLogNpd, cLogInfo, ("[PR] Current PAA Info\n"));
            Debug_Log(cLogNpd, cLogInfo, ("[PR] TargetBLK|0x%4x.CurrBLK|0x%4x.CurrWL|%d.STR|%d.WLGp|%d.Layer|%d.PASS|%d\n",
                      gLutNpdInfo.lutPrInfo.targetBlk, gLutNpdInfo.lutPrInfo.currBlk, gLutNpdInfo.lutPrInfo.currWl,
                      gLutNpdInfo.lutPrInfo.prOrder.currString, gLutNpdInfo.lutPrInfo.prOrder.currWlGroup, gLutNpdInfo.lutPrInfo.prOrder.currLayer, gLutNpdInfo.lutPrInfo.prOrder.currPass));

            Debug_Log(cLogNpd, cLogInfo, ("[PR] Default Power-On Patrol Cycle\n"));
            Debug_Log(cLogNpd, cLogInfo, ("[PR] %dhrs.Patrol Cycle Units|%d ms\n", NPD_PR_POWER_ON_PR_CYCLE, NPD_PR_POWER_ON_CYCLE_PER_HOUR));

            Debug_Log(cLogNpd, cLogInfo, ("[PR] Default Run-TIme Patrol Cycle\n"));
            Debug_Log(cLogNpd, cLogInfo, ("[PR] %ddays.Patrol Cycle Units|%d ms\n", NPD_PR_DEFAULT_PR_CYCLE, NPD_PR_CYCLE_PER_DAY));

            if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
            {
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Power-On New Patrol Cycle\n"));
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Patrol Cycle %d hrs.Timer threshlod|%d ms.Uint Tick Per hrs|%d ms\n", (gLutNpdInfo.lutPrInfo.timerThr / NPD_PR_POWER_ON_CYCLE_PER_HOUR), gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_POWER_ON_CYCLE_PER_HOUR));
            }
            else
            {
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Run-TIme New Patrol Cycle\n"));
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Patrol Cycle %d days.Timer threshlod|%d ms.Uint Tick Per Days|%d ms\n", (gLutNpdInfo.lutPrInfo.timerThr / NPD_PR_CYCLE_PER_DAY), gLutNpdInfo.lutPrInfo.timerThr, NPD_PR_CYCLE_PER_DAY));
            }

            Debug_Log(cLogNpd, cLogInfo, ("[PR] Current Timer Tick|%d ms\n", gLutCurPrTimeTick));
            break;
        }
        case cNpdPrSetPatrolCycle:
        {
            Debug_Log(cLogNpd, cLogInfo, ("[PR] Reset Patrol Cycle\n"));

            uint32_t patrolcycle;
            uint32_t updateThr;

            patrolcycle = param[1];

            if ((patrolcycle <= NPD_PR_SRS_CYCLE_TIME_UPB) && (patrolcycle >= NPD_PR_SRS_CYCLE_TIME_LPB))
            {
                if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
                {
                    updateThr = patrolcycle * (NPD_PR_POWER_ON_TIMER_UNIT / NPD_PR_SECOND_PER_HOUR) / NPD_PR_POWER_ON_TOTAL_INDX;
                    gLutNpdInfo.lutPrInfo.timerThr = updateThr;
                    Debug_Log(cLogNpd, cLogInfo, ("[PR] POWER ON Patrol Cycle %d second.Timer threshlod|%d ms\n", patrolcycle, gLutNpdInfo.lutPrInfo.timerThr));
                }
                else
                {
                    updateThr = patrolcycle * (NPD_PR_TIMER_UNIT / NPD_PR_SECOND_PER_DAY)  / NPD_PR_TOTAL_INDX;
                    gLutNpdInfo.lutPrInfo.timerThr = updateThr;
                    Debug_Log(cLogNpd, cLogInfo, ("[PR] Patrol Cycle %d second.Timer threshlod|%d ms\n", patrolcycle, gLutNpdInfo.lutPrInfo.timerThr));
                }

                gLutCurPrTimeTick = 0;
            }
            else
            {
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Update Patrol Read Cycle Time Fail, reset to Default timer threshlod\n"));
                gLutNpdInfo.lutPrInfo.targetBlk = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.currBlk   = SI_SLC_RU_PER_PU;
                gLutCurPrTimeTick = 0;
                if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
                {
                    gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_POWER_ON_PR_CYCLE * NPD_PR_POWER_ON_CYCLE_PER_HOUR;
                }
                else
                {
                    gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_DEFAULT_PR_CYCLE * NPD_PR_CYCLE_PER_DAY;
                }
                Debug_Log(cLogNpd, cLogInfo, ("[PR] Mode|%d TargetBLK|0x%4x.CurrBLK|0x%4x threshlod|%d ms\n", gLutNpdInfo.lutPrInfo.mode, gLutNpdInfo.lutPrInfo.targetBlk, gLutNpdInfo.lutPrInfo.currBlk, gLutNpdInfo.lutPrInfo.timerThr));
            }


            break;
        }
        case cNpdPrChange2RunTimeMode:
        {
            #if (NPD_FEATURE_RUNTIME_PR_ENABLE)
            if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
            {
                gLutNpdInfo.lutPrInfo.targetBlk           = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.currBlk             = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.prOrder.currString  = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currLayer   = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currPass    = 0;
                gLutNpdInfo.lutPrInfo.mode     = cPrRunTime;
                gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_DEFAULT_PR_CYCLE * NPD_PR_CYCLE_PER_DAY;
                gLutCurPrTimeTick              = 0;
                if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= BE_CPU_NUM)
                {
                    Npd_LutPatrolRead_SendPowerOnDone();
                }
                D_PRINTF("[NPD_PR] Change to run time mode[%d].Timer threshlod|%d ms\n", gLutNpdInfo.lutPrInfo.mode, gLutNpdInfo.lutPrInfo.timerThr);
            }
            #else
            if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
            {
                gLutNpdInfo.lutPrInfo.targetBlk           = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.currBlk             = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.prOrder.currString  = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currLayer   = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currPass    = 0;
                gLutNpdInfo.lutPrInfo.mode     = cPrRunTime;
                gLutNpdInfo.lutPrInfo.msgDone = 0;
                gLutNpdInfo.lutPrInfo.timerThr = 0xFFFFFFFF;
                gLutCurPrTimeTick              = 0;
                if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= BE_CPU_NUM)
                {
                    Npd_LutPatrolRead_SendPowerOnDone();
                }
                D_PRINTF("[NPD_PR] Change to run time mode[%d].Timer threshlod|%d ms\n", gLutNpdInfo.lutPrInfo.mode, gLutNpdInfo.lutPrInfo.timerThr);
            }
            #endif
            else
            {
                gLutNpdInfo.lutPrInfo.targetBlk           = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.currBlk             = SI_SLC_RU_PER_PU;
                gLutNpdInfo.lutPrInfo.prOrder.currString  = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currWlGroup = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currLayer   = 0;
                gLutNpdInfo.lutPrInfo.prOrder.currPass    = 0;
                gLutNpdInfo.lutPrInfo.mode     = cPrPowerOn;
                gLutNpdInfo.lutPrInfo.timerThr = NPD_PR_POWER_ON_PR_CYCLE * NPD_PR_POWER_ON_CYCLE_PER_HOUR;
                gLutCurPrTimeTick              = 0;
                // D_PRINTF("[NPD_PR] Change to power-on mode[%d].Timer threshlod|%d ms\n", gLutNpdInfo.lutPrInfo.mode, gLutNpdInfo.lutPrInfo.timerThr);
            }

            break;
        }
        default:
            Debug_Log(cLogNpd, cLogInfo, ("[PR] Unsupport dump op|%3d\n"));
        break;
    }
}

#if (LUT_TRACELOG_ENABLE)
void Npd_LutTraceLogRecordRefresh(NpdMsg_t* pMsg, uint8_t hLPool, uint8_t markBad)
{
    TraceLogRefresh_t traceLogRefresh = {0};
    traceLogRefresh.die = pMsg->rfInfo.die;
    traceLogRefresh.plane  = pMsg->rfInfo.plane;
    traceLogRefresh.block  = pMsg->rfInfo.ru;
    traceLogRefresh.type = pMsg->rfInfo.type;
    traceLogRefresh.ruState =  SRU_NODE_ST(pMsg->rfInfo.ru);
    traceLogRefresh.hLPool = hLPool;
    traceLogRefresh.markBad = markBad;

    Debug_Log(cLogMedia, cLogInfo, ("[NPD ] [TRACE] NPD Refresh die|%d pl|%d blk|%d type|%d state|%d hLPool|%d markBad|%d\n",
    traceLogRefresh.die, traceLogRefresh.plane, traceLogRefresh.block, traceLogRefresh.type, traceLogRefresh.ruState, traceLogRefresh.hLPool, traceLogRefresh.markBad));
    TRACELOG_RECORD_INFO(cTrNpdRefreshInfo, &traceLogRefresh, sizeof(TraceLogRefresh_t));
}
#endif
#endif


//-----------------------------------------------------------------------------
/******************************************************************************

    MEDIA CODE

******************************************************************************/
//-----------------------------------------------------------------------------
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))

//-----------------------------------------------------------------------------
/**
    @brief NPD - Patrol read check patrol read pool

**/
//-----------------------------------------------------------------------------
static void Npd_PatrolRead_JobInit(void)
{
    #if (NPD_FEATURE_PATROL_READ_ENABLE)
    if (gNpdPrInfo.request)
    {
        tMMSG_NPD_STATUS result;

        // TODO process job
        result = Npd_PatrolRead_ProcessJob();

        if (result == MMSG_NPD_COMPLETE)
        {
            gNpdPrInfo.request = FALSE;

            // TODO Send job to LUT
            Npd_PatrolReadReqestDone();
        }
    }
    #endif

    gNpdOpIdx++;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Read back check read back pool

**/
//-----------------------------------------------------------------------------
static void Npd_ReadBack_JobInit(void)
{
    #if (NPD_FEATURE_REFRESH_CRITERIA_ENABLE)
    #if (NPD_WEAKBLOCKBMP_TEST_DEFINE)
    if (gNpdRbInfo.issChkCnt == 0)
    {
        gTick = HalTimer_ReadGlobalTimerTick();
    }
    #endif

    if (++gNpdRbInfo.issChkCnt >= NPD_PD_CHECK(NPD_READBACK_WAIT_CNT))
    {
        #if (NPD_WEAKBLOCKBMP_TEST_DEFINE)
        gLoopTick = HalTimer_GetElapsedTimeUsec(gTick);
        #endif

        NpdPga_t pgaAddr;
        pgaAddr.all = Npd_PeekBuffer(gNpdRbInfo.bufInfo);
        if (pgaAddr.all != DWORD_MASK)
        {
            FioJob_t *pJob = NULL;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE] == 0)
            {
                Debug_Log(cLogNpd, cLogError, ("NPD Read Back Job resource lacks effective control\n"));
                return;
            }

            pJob = Fio_PopJob(FIO_JOB_POOL_NPD_FREE);
            ASSERT(pJob != NULL);
            FIO_JobInit(pJob);

            // TODO Build Job request
            Npd_ReadBack_BuildJobReq(pJob, pgaAddr);

            gMedaNpdInfo.issCnt[cNpdOp_ReadBack]++;

            Npd_ReadBack_ProcessJob(pJob);
        }

        gNpdRbInfo.issChkCnt = 0;
    }
    #endif

    gNpdOpIdx++;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Scan read check scan buffer

**/
//-----------------------------------------------------------------------------
static void Npd_ScanRead_JobInit(void)
{
    #if (NPD_FEATURE_READ_DISTURB_ENABLE)
    #if (NPD_READ_DISTURB_TEST_DEFINE)
    if (gNpdScInfo.issChkCnt == 0)
    {
        gTick2 = HalTimer_ReadGlobalTimerTick();
    }
    #endif

    if (++gNpdScInfo.issChkCnt >= NPD_PD_CHECK(NPD_RD_SCAN_WAIT_CNT))
    {
        #if (NPD_READ_DISTURB_TEST_DEFINE)
        gLoopTick2 = HalTimer_GetElapsedTimeUsec(gTick2);
        #endif

        NpdPga_t pgaAddr;
        pgaAddr.all = Npd_PeekBuffer(gNpdScInfo.bufInfo);
        if (pgaAddr.all != DWORD_MASK)
        {
            FioJob_t *pJob = NULL;

            if (gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE] == 0)
            {
                Debug_Log(cLogNpd, cLogError, ("NPD Scan Back Job resource lacks effective control\n"));
                return;
            }

            pJob = Fio_PopJob(FIO_JOB_POOL_NPD_FREE);
            ASSERT(pJob != NULL);
            FIO_JobInit(pJob);

            // TODO Build Job request
            Npd_ScanRead_BuildJobReq(pJob, pgaAddr);

            gMedaNpdInfo.issCnt[cNpdOp_ScanRead]++;

            Npd_ScanRead_ProcessJob(pJob);
        }

        gNpdScInfo.issChkCnt = 0;

    }
    #endif

    gNpdOpIdx++;
}


//-----------------------------------------------------------------------------
/**
    @brief NPD - Touch Read check targetBlock Periodic
           // Device 4TB for example
           // CPU0: 0 3 6 ...63 (Die)
           // CPU1: 1 4 7 ...61 (Die)
           // Cpu3: 2 5 8 ...62 (Die)
           // smTouchReadTargetBlk -> 120 ms refresh
**/
//-----------------------------------------------------------------------------
static void Npd_TouchRead_JobInit(void)
{
    #if (NPD_FEATURE_TOUCH_READ_ENABLE)
    if (gPuMgr == NULL)
    {
        gNpdOpIdx++;
        return;
    }

    if (gNpdTouchReadInfo.currentBlock != gNpdTouchReadInfo.targetBlock)
    {
        uint32_t state, plBmp;

        state = SRU_NODE_ST(gNpdTouchReadInfo.currentBlock);

        if ((state >= RU_STATE_OPEN) && (state < RU_STATE_GC))
        {
            plBmp = PU_RU_NODE_V_PLBMP(gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentBlock);

            if(plBmp & BIT(gNpdTouchReadInfo.currentPlane)) ///< Check Plane Bitmap
            {
                if (PU_RU_NODE_ST(gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentBlock) != RU_STATE_DEFECT)
                {
                    #if (0)
                    if ((gNpdTouchReadInfo.currentDie == MEDA_NUMBER) && (gNpdTouchReadInfo.currentBlock % 400  == 0) && (gNpdTouchReadInfo.currentPlane == 0))
                        Debug_Log(cLogNpd, cLogInfo, ("[SLCTOUCH] DIE|%d PL|%1xh BLK|%3xh\n", gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentPlane, gNpdTouchReadInfo.currentBlock));
                    #endif

                    FioJob_t *pJob = NULL;
                    pJob = Fio_PopJob(FIO_JOB_POOL_NPD_FREE);
                    ASSERT(pJob != NULL);
                    FIO_JobInit(pJob);
                    pJob->sq.paaAddr = (gNpdTouchReadInfo.currentPlane << M_PAA_PLANE_OFFSET) | (gNpdTouchReadInfo.currentBlock << M_PAA_BLOCK_OFFSET) | (NPD_TOUCHREAD_TARGET_WL << M_PAA_WL_OFFSET);
                    Npd_TouchRead_ProcessJob(pJob);
                    gMedaNpdInfo.issCnt[cNpdOp_TouchRead]++;

                    Npd_TouchRead_UpdateOrder(cSruContainValidData);
                }
                else
                {
                    Debug_Log(cLogNpd, cLogDebug, ("[SLCTOUCH] skip DEF DIE|%d PL|%1xh BLK|%3xh\n", gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentPlane, gNpdTouchReadInfo.currentBlock));

                    Npd_TouchRead_UpdateOrder(cSruContainValidData);
                }
            }
            else
            {
                Debug_Log(cLogNpd, cLogDebug, ("PlBmp|%2xh DIE|%d Blk|%3xh PL|%d -> SKIP\n",
                                                plBmp, gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentBlock, gNpdTouchReadInfo.currentPlane));
                Npd_TouchRead_UpdateOrder(cSruContainValidData);
            }
        }
        else /// no valid data
        {
            #if (0)
            if  (gNpdTouchReadInfo.currentBlock % 400  == 0)
                Debug_Log(cLogNpd, cLogDebug, ("[SLCTOUCH] skip No valid BLK|%3xh state|%d\n", gNpdTouchReadInfo.currentBlock,state));
            #endif

            Npd_TouchRead_UpdateOrder(cSruNoVailidData);
        }
    }
    #endif

    gNpdOpIdx++;
}

static void Npd_TouchRead_UpdateOrder(TouchReadOdrUpdateType_t type)
{
    // TODO change to next Die-plane-block
    if (type == cSruContainValidData)
    {
        gNpdTouchReadInfo.currentDie += BE_CPU_NUM;
        if (gNpdTouchReadInfo.currentDie >= gNfInfo.numDie)
        {
            gNpdTouchReadInfo.currentDie = MEDA_NUMBER;

            if (++gNpdTouchReadInfo.currentPlane == gNfInfo.numPlane)
            {
                gNpdTouchReadInfo.currentPlane = 0;

                if (++gNpdTouchReadInfo.currentBlock == gNfInfo.numBlockLogical)
                {
                    gNpdTouchReadInfo.currentBlock = SI_SLC_RU_PER_PU;
                }
            }
        }
    }
    else
    {
        if (++gNpdTouchReadInfo.currentBlock == gNfInfo.numBlockLogical)
        {
            gNpdTouchReadInfo.currentBlock = SI_SLC_RU_PER_PU;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Process Patrol Read Job in Media

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
tMMSG_NPD_STATUS Npd_PatrolRead_ProcessJob(void)
{
    FioJob_t* pdivJob = NULL;
    uint32_t  dieBitMap, die, plBmp;

    ///< Check Die Bitmap
    dieBitMap = FFS(gNpdPrInfo.puInfo);
    die = NPD_PR_BITMAP_TO_PU(dieBitMap, gNpdPrInfo.die);

    ///< Check Plane Bitmap
    #if (VPINFO_ENABLE == TRUE)
    plBmp = PU_RU_NODE_V_PLBMP(die, M_PAA_TO_BLOCK(gNpdPrInfo.paaAddr));
    while (!(plBmp & BIT(gNpdPrInfo.plNum)))
    {
        #if (_CORE_ == 1)
        {
            Debug_Log(cLogCommon, cLogDebug, ("DIEINFO|0x%x DIE|%d Issue DIE|%d PaaAddr|0x%x BLK|0x%3x PL|%d BMP|%1x -> SKIP\n",
                                              gNpdPrInfo.puInfo, gNpdPrInfo.die, die, gNpdPrInfo.paaAddr, M_PAA_TO_BLOCK(gNpdPrInfo.paaAddr), gNpdPrInfo.plNum, plBmp));
        }
        #endif

        /// plBmp == 0x0111
        if(++gNpdPrInfo.plNum >= gNfInfo.numPlane)
        {
            gNpdPrInfo.plNum = 0;
            BIT_CLR(gNpdPrInfo.puInfo, BIT(dieBitMap));
            return (gNpdPrInfo.puInfo & BYTE_MASK) == 0 ? MMSG_NPD_COMPLETE : MMSG_NPD_HALT;
        }
    }
    #endif

    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE] == 0) return MMSG_NPD_HALT;

    pdivJob = Fio_PopJob(FIO_JOB_POOL_NPD_FREE);
    if (pdivJob == NULL) ASSERT(0);

    FIO_JobInit(pdivJob);
    pdivJob->reqHdr.op           = cReqMediaNpdPatrolRead;
    pdivJob->reqHdr.sqId         = 0;
    pdivJob->reqHdr.die          = die;
    pdivJob->reqHdr.cpuId        = MEDA_CORE_ID;
    pdivJob->reqHdr.readFlowCtrl = cXferFwll;
    pdivJob->reqHdr.auFmt        = gNpdPrInfo.auFmt;
    pdivJob->sq.bufAddr          = gNpdPrInfo.bufAddr >> SSD_ADDR_SHIFT;
    pdivJob->sq.paaAddr          = (gNpdPrInfo.paaAddr | (gNpdPrInfo.plNum << M_PAA_PLANE_OFFSET));
    pdivJob->sq.flag             = gNpdPrInfo.flag | FIO_F_PATROL_READ;
    pdivJob->sq.cmdIdx           = 0;
    pdivJob->sq.css              = gNpdPrInfo.css;
    pdivJob->sq.sAu              = 0;
    pdivJob->sq.paaCnt           = 4;

    #if (MEDIA_BYPASS_ASSERT == TRUE)
    if (die >= gNfInfo.numDie)
    {
        #if (MEDIA_TRACELOG)
        Media_TraceLog_Invalid_Parameter(pdivJob);
        #endif
        pdivJob->error = cIoStateInvalid;
        pdivJob->reqHdr.status |= FIO_S_ASSERT_ERR;
    }
    #else
    ASSERT((die < gNfInfo.numDie));
    #endif

    #if (_CORE_ == 1)
    // if (gNpdPrInfo.plNum == 0)
    {
        Debug_Log(cLogCommon, cLogDebug, ("DIEINFO|0x%x DIE|%d Issue DIE|%d PaaAddr|0x%x BLK|0x%3x PL|%d BMP|%1x\n",
                                          gNpdPrInfo.puInfo, gNpdPrInfo.die, die, pdivJob->sq.paaAddr, M_PAA_TO_BLOCK(pdivJob->sq.paaAddr), M_PAA_TO_PLANE(pdivJob->sq.paaAddr), plBmp));
    }
    #endif

    if (gFioJobInfo->jobCnt[FIO_JOB_POOL_WAIT])
    {
        Fio_PushJob(FIO_JOB_POOL_WAIT, pdivJob);
    }
    #if (MEDIA_DRR_ENABLE)
    else if (Drr_JobClassify(pdivJob))
    #else
    else if (Scheduler_IssueJob(pdivJob))
    #endif
    {
        Fio_PushJob(FIO_JOB_POOL_WAIT, pdivJob);
    }

    gMedaNpdInfo.issCnt[cNpdOp_PatrolRead]++;

    /// plBmp != 0x0111
    if(++gNpdPrInfo.plNum >= gNfInfo.numPlane)
    {
        gNpdPrInfo.plNum = 0;
        BIT_CLR(gNpdPrInfo.puInfo, BIT(dieBitMap));
        if ((gNpdPrInfo.puInfo & BYTE_MASK) == 0) return MMSG_NPD_COMPLETE;
    }

    return MMSG_NPD_HALT;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Process Scan Read Job in Media

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
tMMSG_NPD_STATUS Npd_ScanRead_ProcessJob(FioJob_t* pJob)
{
    uint32_t die, block, plane, plBmp;
    die = pJob->reqHdr.die;
    block = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
    plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
    plBmp = PU_RU_NODE_V_PLBMP(die, block);

    if (plBmp & BIT(plane))
    {
        pJob->reqHdr.auFmt = gStreamAuFmt[SRU_NODE_STRM(block)];

        Debug_Log(cLogCommon, cLogDebug, ("[NPD ] Issue Scan Read die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
                  pJob->reqHdr.die,
                  DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
                  pJob->sq.paaAddr,
                  M_PAA_TO_PLANE(pJob->sq.paaAddr),
                  M_PAA_TO_BLOCK(pJob->sq.paaAddr),
                  M_PAA_TO_WL(pJob->sq.paaAddr),
                  M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
                  M_PAA_TO_WL(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)));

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
    }
    else
    {
        Debug_Log(cLogCommon, cLogDebug, ("[NPD ] Skip Scan Read die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
                  pJob->reqHdr.die,
                  DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
                  pJob->sq.paaAddr,
                  M_PAA_TO_PLANE(pJob->sq.paaAddr),
                  M_PAA_TO_BLOCK(pJob->sq.paaAddr),
                  M_PAA_TO_WL(pJob->sq.paaAddr),
                  M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
                  M_PAA_TO_WL(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)));

        Fio_PushJob(FIO_JOB_POOL_DONE, pJob);
    }

    return MMSG_NPD_WAIT;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Process Read Back Job in Media

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
tMMSG_NPD_STATUS Npd_ReadBack_ProcessJob(FioJob_t* pJob)
{

    pJob->reqHdr.auFmt = gStreamAuFmt[SRU_NODE_STRM(M_PAA_TO_BLOCK(pJob->sq.paaAddr))];

    Debug_Log(cLogNpd, cLogDebug, ("[NPD ] Issue Read Back die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
              pJob->reqHdr.die,
              DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
              pJob->sq.paaAddr,
              M_PAA_TO_PLANE(pJob->sq.paaAddr),
              M_PAA_TO_BLOCK(pJob->sq.paaAddr),
              M_PAA_TO_WL(pJob->sq.paaAddr),
              M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
              M_PAA_TO_WL(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)));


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

    return MMSG_NPD_WAIT;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Process Touch Read Job in Media

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
tMMSG_NPD_STATUS Npd_TouchRead_ProcessJob(FioJob_t* pJob)
{
    // CPU ID MEDA_CORE_ID
    pJob->reqHdr.cpuId        = MEDA_CORE_ID;
    pJob->reqHdr.op           = cReqMediaNpdTouchRead;
    pJob->reqHdr.die          = gNpdTouchReadInfo.currentDie;
    pJob->reqHdr.auFmt        = cMediaAuFmtLong;
    pJob->sq.paaCnt           = 0;
    pJob->reqHdr.readFlowCtrl = cXferFwll;
    pJob->sq.flag            |= FIO_F_NO_RR;
    pJob->sq.cmdIdx           = 0;
    pJob->sq.sAu              = 0;
    pJob->reqHdr.sqId         = 0;

    // Debug_Log(cLogCommon, cLogDebug,("[NPD ] Issue Touch Read CPU[%d] die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
    //         _CORE_,
    //         pJob->reqHdr.die,
    //         DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
    //         pJob->sq.paaAddr,
    //         M_PAA_TO_PLANE(pJob->sq.paaAddr),
    //         M_PAA_TO_BLOCK(pJob->sq.paaAddr),
    //         M_PAA_TO_PAGE(pJob->sq.paaAddr),
    //         M_PAA_TO_PAGETYPE(pJob->sq.paaAddr),
    //         M_PAA_TO_PAGE(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_PAGETYPE(pJob->sq.paaAddr)));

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

    /// Completed
    return MMSG_NPD_WAIT;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Patrol Read job done in Media

    @param pJob
**/
//-----------------------------------------------------------------------------
void Npd_PatrolRead_JobDone(FioJob_t *pJob)
{
    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);

    #if(NPD_FEATURE_RUNTIME_PR_ENABLE)
    if ((pJob->sq.flag & FIO_F_FORCE_ORDER) && (M_PAA_TO_SUBPAGES(pJob->sq.paaAddr) != (gNfInfo.numProgUnit - 1)))
    {
        uint8_t pageType = M_PAA_TO_SUBPAGES(pJob->sq.paaAddr);
        pageType++;

        BIT_CLR(pJob->sq.paaAddr, (NAND_SUBPAGES_PER_WL_MASK << M_PAA_SUBPAGES_OFFSET));
        BIT_SET(pJob->sq.paaAddr, (pageType << M_PAA_SUBPAGES_OFFSET));

        pJob->reqHdr.status = 0;
        pJob->error         = 0;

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
    }
    else
    #endif
    {
        Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);

        gMedaNpdInfo.issCnt[cNpdOp_PatrolRead]--;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Scan Read job done in Media

    @param pJob
**/
//-----------------------------------------------------------------------------
void Npd_ScanRead_JobDone(FioJob_t *pJob)
{
    // if (gNpdScInfo.currIssCnt % 2)
    if (gNpdScInfo.currIssCnt % NAND_PLANES == 1)
    {
        uint16_t nextWl;
        nextWl = M_PAA_TO_WL(pJob->sq.paaAddr) + 1; // NOTE switch to next wl
        BIT_CLR(pJob->sq.paaAddr, (NAND_WLS_PER_BLOCK_MASK << M_PAA_WL_OFFSET));
        BIT_SET(pJob->sq.paaAddr, (nextWl << M_PAA_WL_OFFSET));
    }

    gNpdScInfo.currIssCnt--;

    if (!(gNpdScInfo.currIssCnt) || (pJob->sq.flag & FIO_F_RF_CRITERIA) || (pJob->reqHdr.status & FIO_S_BLANK_ERR))
    {
        smNpdScanReadCnt++;
        gNpdScInfo.currIssCnt = 0;
        gNpdScInfo.currPaaAddr = 0;
        Npd_PopBuffer(gNpdScInfo.bufInfo);
    }
    else
    {
        BIT_CLR(pJob->sq.paaAddr, (NAND_PLANES_MASK << M_PAA_PLANE_OFFSET));
        // BIT_SET(pJob->sq.paaAddr, ((gNpdScInfo.currIssCnt % 2) << M_PAA_PLANE_OFFSET)); // NOTE switch 2 plane
        BIT_SET(pJob->sq.paaAddr, ((gNpdScInfo.currIssCnt % NAND_PLANES) << M_PAA_PLANE_OFFSET)); // NOTE switch multi-plane

        gNpdScInfo.currPaaAddr = pJob->sq.paaAddr;
    }

    // Debug_Log(cLogCommon, cLogInfo, ("[NPD ] Done Scan Read C|%d DIE|%d BLK|0x%3x WL|%d PLANE|%d\n", gNpdScInfo.currIssCnt,
    //           pJob->reqHdr.die, M_PAA_TO_BLOCK(pJob->sq.paaAddr), M_PAA_TO_WL(pJob->sq.paaAddr), M_PAA_TO_PLANE(pJob->sq.paaAddr)));

    gMedaNpdInfo.issCnt[cNpdOp_ScanRead]--;

    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);

}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Read back job done in Media

    @param pJob
**/
//-----------------------------------------------------------------------------
void Npd_ReadBack_JobDone(FioJob_t *pJob)
{
    gNpdRbInfo.currIssCnt--;

    if (pJob->reqHdr.status & FIO_S_BLANK_ERR)
    {
        // NOTE do not clear BMP

        gNpdRbInfo.currIssCnt = 0;
        gNpdRbInfo.currPaaAddr = 0;
        Npd_PopBuffer(gNpdRbInfo.bufInfo);
    }
    else if (!(gNpdRbInfo.currIssCnt) || (pJob->sq.flag & FIO_F_RF_CRITERIA))
    {
        // TODO clear Weak Block BMP
        Npd_ClearBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, M_PAA_TO_BLOCK(gNpdRbInfo.currPaaAddr), pJob->reqHdr.die, M_PAA_TO_PLANE(gNpdRbInfo.currPaaAddr))));

        // Debug_Log(cLogNpd, cLogInfo, ("CLR WKBMP D.B.P|%4x.%4x.%1x\n", pJob->reqHdr.die, M_PAA_TO_BLOCK(gNpdRbInfo.currPaaAddr), M_PAA_TO_PLANE(gNpdRbInfo.currPaaAddr)));

        gNpdRbInfo.currIssCnt = 0;
        gNpdRbInfo.currPaaAddr = 0;
        Npd_PopBuffer(gNpdRbInfo.bufInfo);
    }
    else
    {
        uint32_t paaAddr;
        uint16_t subPage, wl;
        paaAddr = gNpdRbInfo.currPaaAddr;
        subPage = M_PAA_TO_SUBPAGES(paaAddr);
        wl = M_PAA_TO_WL(paaAddr);
        if (subPage == 2) // upper page, switch to next WL
        {
            subPage = 0;
            wl++;
        }
        else // low, mid page, switch to next page
        {
            subPage++;
        }
        BIT_CLR(paaAddr, ((NAND_SUBPAGES_PER_WL_MASK << M_PAA_SUBPAGES_OFFSET) | (NAND_WLS_PER_BLOCK_MASK << M_PAA_WL_OFFSET)));
        BIT_SET(paaAddr, ((subPage << M_PAA_SUBPAGES_OFFSET) | (wl << M_PAA_WL_OFFSET)));
        gNpdRbInfo.currPaaAddr = paaAddr;
    }

    gMedaNpdInfo.issCnt[cNpdOp_ReadBack]--;

    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD- Touch Read job done in Media

    @param pJob
**/
//-----------------------------------------------------------------------------
void Npd_TouchRead_JobDone(FioJob_t *pJob)
{
    gMedaNpdInfo.issCnt[cNpdOp_TouchRead]--;
    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);
}

void Npd_PatrolReadGetReqest(MsgReqSq_t *pMsg)
{
    gNpdPrInfo.paaAddr = pMsg->sq.paaAddr;
    gNpdPrInfo.bufAddr = (uint32_t)smMediaWriteBuffAddr;
    gNpdPrInfo.auFmt = pMsg->reqHdr.auFmt;
    gNpdPrInfo.flag = pMsg->sq.flag;
    gNpdPrInfo.die = pMsg->reqHdr.die;
    gNpdPrInfo.plNum = 0;
    gNpdPrInfo.css = pMsg->sq.css;
    gNpdPrInfo.puInfo = pMsg->sq.dieInfoAddr;
    gNpdPrInfo.request = TRUE;
}

void Npd_PatrolReadReqestDone(void)
{
    MsgReqCq_t *pPrEntry = NULL;

    if ((pPrEntry = (MsgReqCq_t *)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t))) != NULL)
    {
        pPrEntry->reqHdr.op = cReqMediaNpdPatrolRead;
        pPrEntry->reqHdr.cpuId = CPU_FUNC_LUT_MAIN;
        pPrEntry->reqHdr.die = gNpdPrInfo.die;

        HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t));

        MEM_CLR(&gNpdPrInfo, sizeof(NpdPrInfo_t));
    }
}

void Npd_Invalid_ByPass2LUT(FioJob_t *pJob)
{
    MsgReqCq_t *pNpdEntry = NULL;
    uint32_t opCode = 0;

    opCode = pJob->reqHdr.op;

    switch (opCode)
    {
        case cReqMediaNpdPatrolRead:
        {
            gMedaNpdInfo.issCnt[cNpdOp_PatrolRead] = NPD_PR_MAX_JOB_CNT;
            MEM_CLR(&gNpdPrInfo, sizeof(NpdPrInfo_t));
            break;
        }
        case cReqMediaNpdReadBack:
        {
            gNpdRbInfo.currIssCnt--;
            gMedaNpdInfo.issCnt[cNpdOp_ReadBack] = NPD_RB_MAX_JOB_CNT;
            break;
        }
        case cReqMediaNpdScanRead:
        {
            gMedaNpdInfo.issCnt[cNpdOp_ScanRead] = NPD_RD_MAX_JOB_CNT;
            break;
        }
        case cReqMediaNpdTouchRead:
        {
            gMedaNpdInfo.issCnt[cNpdOp_TouchRead] = NPD_TR_MAX_JOB_CNT;
            break;
        }

        default:
            break;
    }

    if ((pNpdEntry = (MsgReqCq_t *)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t))) != NULL)
    {
        pNpdEntry->reqHdr.op = opCode;
        pNpdEntry->reqHdr.cpuId = CPU_FUNC_LUT_MAIN;
        pNpdEntry->reqHdr.die = pJob->reqHdr.die;
        pNpdEntry->reqHdr.status = pJob->reqHdr.status;
        // pNpdEntry->rsvd = pJob->sq.paaAddr;
        HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t));
    }

    pJob = Fio_PopJob(FIO_JOB_POOL_DONE);
    Fio_PushJob(FIO_JOB_POOL_NPD_FREE, pJob);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Read Disturb Update Read Count Table

    @param die
    @param block
    @param wl
    @return uint32_t refresh flag
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE uint32_t Npd_ReadDisturbUpdateRdCntTable(uint32_t die, uint32_t block, uint32_t wl)
{
    NpdPga_t pgaAddr;
    NpdRcTblInfo_t rcTblInfo;
    uint32_t refresh = FALSE;

    // pgaAddr.die = die;
    // pgaAddr.block = block;
    // pgaAddr.group = wl / gNfInfo.wlPerLayer / NPD_RD_LAYER_PER_GROUP; // wl / gNfInfo.wlPerLayer / NPD_RD_LAYER_PER_GROUP
    pgaAddr.all = NPD_PGA_GET_ADDRESS(NPD_RD_WL_TO_GROUP(wl), block, die, 0);

    // MEM_COPY(&rcTblInfo, &((NpdRcTblInfo_t *)smNpdRcTblInfo)[pgaAddr.all], sizeof(NpdRcTblInfo_t));
    // MEM_COPY(&rcTblInfo, &((NpdRcTblInfo_t *)smNpdRcTblInfo)[NPD_RD_READCNT_TBL_GETIDX(die, block, pgaAddr.group)], sizeof(NpdRcTblInfo_t));
    MEM_COPY(&rcTblInfo, &((NpdRcTblInfo_t *)smNpdRcTblInfo)[NPD_RD_READCNT_TBL_GETIDX_PGA(pgaAddr.all)], sizeof(NpdRcTblInfo_t));

    // Debug_Log(cLogNpd, cLogInfo, ("Update Table PgaAddr|%x Die.Blk.GP|%4x.%4x.%4x\n", pgaAddr.all, pgaAddr.die, pgaAddr.block, pgaAddr.group));
    // D_PRINTF("Update Table PgaAddr|%x Die.Blk.GP|%4x.%4x.%4x\n", pgaAddr.all, pgaAddr.die, pgaAddr.block, pgaAddr.group);
    // D_PRINTF("Table RC.SC|%7d.%2d SF.RF|%1x.%1x\n", rcTblInfo[pgaAddr.all].readCnt, rcTblInfo[pgaAddr.all].scanCnt, rcTblInfo[pgaAddr.all].scanFlag, rcTblInfo[pgaAddr.all].refreshFlag);

    rcTblInfo.readCnt++;

    #if (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE)
    if (gNpdScInfo.scan.scanStatus)
    {
        #if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0))
        gNpdScInfo.scan.bit.trigger = DISABLE;
        #endif
        gNpdScInfo.scan.bit.notDone = DISABLE;

        rcTblInfo.readCnt += NPD_RD_READCNT_THRESHOLD;

        #if (NPD_READ_DISTURB_LIMIT_TEST_DEFINE)
        if (rcTblInfo.readCnt % 2)
            rcTblInfo.scanCnt = NPD_RD_SCANREAD_LIMIT;
        #endif

        Debug_Log(cLogNpd, cLogDebug, ("Test Update Threshold PgaAddr|%x Die.Blk.GP|%4x.%4x.%4x rc.sc|%x.%x\n", pgaAddr.all, pgaAddr.die, pgaAddr.block, pgaAddr.group, rcTblInfo.readCnt, rcTblInfo.scanCnt));
    }
    #endif

    if (rcTblInfo.readCnt >= NPD_RD_READCNT_THRESHOLD)
    {
        // D_PRINTF("readCnt >= NPD_RD_READCNT_THRESHOLD\n");
        if (rcTblInfo.scanCnt == NPD_RD_SCANREAD_LIMIT)
        {
            // D_PRINTF("NPD_RD_SCANREAD_LIMIT\n"); // NOTE to do refresh
            rcTblInfo.readCnt = 0;
            rcTblInfo.scanCnt = 0;
            refresh = TRUE;
        }
        else
        {
            if (Npd_PushBuffer(gNpdScInfo.bufInfo, pgaAddr.all)) // NOTE scan buffer is not full
            {
                rcTblInfo.readCnt = 0;
                rcTblInfo.scanCnt++;
            }
        }
    }

    // ((NpdRcTblInfo_t *)smNpdRcTblInfo)[pgaAddr.all].all = rcTblInfo.all;
    // MEM_COPY(&((NpdRcTblInfo_t *)smNpdRcTblInfo)[pgaAddr.all], &rcTblInfo, sizeof(NpdRcTblInfo_t));
    // MEM_COPY(&((NpdRcTblInfo_t *)smNpdRcTblInfo)[NPD_RD_READCNT_TBL_GETIDX(die, block, pgaAddr.group)], &rcTblInfo, sizeof(NpdRcTblInfo_t));
    MEM_COPY(&((NpdRcTblInfo_t *)smNpdRcTblInfo)[NPD_RD_READCNT_TBL_GETIDX_PGA(pgaAddr.all)], &rcTblInfo, sizeof(NpdRcTblInfo_t));

    return refresh;
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Read Disturb Clear Read Count Table

    @param die
    @param block
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Npd_ReadDisturbClearRdCntTable(uint32_t die, uint32_t block)
{
    NpdRcTblInfo_t *rcTblInfo;
    rcTblInfo = (NpdRcTblInfo_t *)smNpdRcTblInfo;
    MEM_CLR(&rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(die, block, 0)], sizeof(NpdRcTblInfo_t) * NPD_RD_GROUP_NUM);
}

//-----------------------------------------------------------------------------
/**
    @brief NPD - Scan read build job request

    @param pJob
    @param pgaAddr
**/
//-----------------------------------------------------------------------------
void Npd_ScanRead_BuildJobReq(FioJob_t *pJob, NpdPga_t pgaAddr)
{
    // D_PRINTF("Npd_ScanRead_BuildJobReq\n");
    pJob->reqHdr.cpuId = MEDA_CORE_ID;
    pJob->reqHdr.op = cReqMediaNpdScanRead;
    pJob->sq.paaCnt = 4;
    pJob->reqHdr.readFlowCtrl = cXferFwll;
    pJob->sq.bufAddr = ((uint32_t)smMediaWriteBuffAddr) >> SSD_ADDR_SHIFT;
    pJob->sq.flag = FIO_F_MUTE | FIO_F_NO_VTH_TRACK;
    pJob->reqHdr.sqId = 0;
    pJob->reqHdr.die = pgaAddr.die;

    if (!(gNpdScInfo.currIssCnt))
    {
        pJob->sq.paaAddr = 0;
        BIT_SET(pJob->sq.paaAddr, (pgaAddr.block << M_PAA_BLOCK_OFFSET));
        BIT_SET(pJob->sq.paaAddr, (1 << M_PAA_SUBPAGES_OFFSET)); // middle page

        if (pgaAddr.group == 0)
        {
            gNpdScInfo.currIssCnt = (NPD_RD_LAYER_PER_GROUP + 1) * gNfInfo.numPlane * gNfInfo.wlPerLayer;
            // gNpdScInfo.currIssCnt = 40; // 40 read jobs
        }
        else if (pgaAddr.group == NPD_RD_GROUP_NUM - 1)
        {
            BIT_SET(pJob->sq.paaAddr, ((((pgaAddr.group * NPD_RD_LAYER_PER_GROUP) - 1) * gNfInfo.wlPerLayer) << M_PAA_WL_OFFSET));
            gNpdScInfo.currIssCnt = (NPD_RD_LAYER_PER_GROUP + 1) * gNfInfo.numPlane * gNfInfo.wlPerLayer;
            // gNpdScInfo.currIssCnt = 40; // 40 read jobs
        }
        else
        {
            BIT_SET(pJob->sq.paaAddr, ((((pgaAddr.group * NPD_RD_LAYER_PER_GROUP) - 1) * gNfInfo.wlPerLayer) << M_PAA_WL_OFFSET));
            gNpdScInfo.currIssCnt = (NPD_RD_LAYER_PER_GROUP + 2) * gNfInfo.numPlane * gNfInfo.wlPerLayer;
            // gNpdScInfo.currIssCnt = 48; // 48 read jobs
        }

        gNpdScInfo.currPaaAddr = pJob->sq.paaAddr;
        gNpdScInfo.lastPgaAddr = pgaAddr.all;

        // Debug_Log(cLogNpd, cLogInfo, ("Npd_ScanRead_BuildJobReq currIssCnt|%4d currPaaAddr|%x lastPgaAddr|%x\n", gNpdScInfo.currIssCnt, gNpdScInfo.currPaaAddr, gNpdScInfo.lastPgaAddr));
        // Debug_Log(cLogNpd, cLogInfo, ("Npd_ScanRead_BuildJobReq die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
        //           pJob->reqHdr.die,
        //           DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
        //           pJob->sq.paaAddr,
        //           M_PAA_TO_PLANE(pJob->sq.paaAddr),
        //           M_PAA_TO_BLOCK(pJob->sq.paaAddr),
        //           M_PAA_TO_WL(pJob->sq.paaAddr),
        //           M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
        //           M_PAA_TO_WL(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)));
    }
    else
    {
        pJob->sq.paaAddr = gNpdScInfo.currPaaAddr;
    }

}

void Npd_ReadBack_BuildJobReq(FioJob_t *pJob, NpdPga_t pgaAddr)
{
    // D_PRINTF("Npd_ReadBack_BuildJobReq\n");
    pJob->reqHdr.cpuId = MEDA_CORE_ID;
    pJob->reqHdr.op = cReqMediaNpdReadBack;
    pJob->reqHdr.readFlowCtrl = cXferFwll;
    pJob->reqHdr.sqId = 0;
    pJob->reqHdr.die = pgaAddr.die;
    pJob->sq.bufAddr = ((uint32_t)smMediaWriteBuffAddr) >> SSD_ADDR_SHIFT;
    pJob->sq.flag = FIO_F_MUTE | FIO_F_NO_VTH_TRACK;
    pJob->sq.paaCnt = 4;

    if (!(gNpdRbInfo.currIssCnt))
    {
        uint32_t paaAddr = 0;
        BIT_SET(paaAddr, (pgaAddr.block << M_PAA_BLOCK_OFFSET));
        BIT_SET(paaAddr, (pgaAddr.plane << M_PAA_PLANE_OFFSET));
        pJob->sq.paaAddr = paaAddr;
        gNpdRbInfo.currPaaAddr = paaAddr;
        gNpdRbInfo.currIssCnt = NAND_PAGES_PER_BLOCK;
        gNpdRbInfo.lastPgaAddr = pgaAddr.all;

        // Debug_Log(cLogNpd, cLogInfo, ("Npd_ReadBack_BuildJobReq currIssCnt|%4d currPaaAddr|%x lastPgaAddr|%x\n", gNpdRbInfo.currIssCnt, gNpdRbInfo.currPaaAddr, gNpdRbInfo.lastPgaAddr));
        // Debug_Log(cLogNpd, cLogInfo, ("Npd_ReadBack_BuildJobReq die.ch.ce.lun|%4x.%1x.%1x.%1x paaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
        //           pJob->reqHdr.die,
        //           DIE_TO_CH(pJob->reqHdr.die), DIE_TO_CE(pJob->reqHdr.die), DIE_TO_LN(pJob->reqHdr.die),
        //           pJob->sq.paaAddr,
        //           M_PAA_TO_PLANE(pJob->sq.paaAddr),
        //           M_PAA_TO_BLOCK(pJob->sq.paaAddr),
        //           M_PAA_TO_WL(pJob->sq.paaAddr),
        //           M_PAA_TO_SUBPAGES(pJob->sq.paaAddr),
        //           M_PAA_TO_WL(pJob->sq.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(pJob->sq.paaAddr)));
    }
    else
    {
        pJob->sq.paaAddr = gNpdRbInfo.currPaaAddr;
    }
}

uint32_t Npd_AvailBuffer(NpdBufInfo_t *bufInfo)
{
    if (bufInfo->bufCnt == bufInfo->size)
    {
        // Full
        return FALSE;
    }
    else
    {
        return TRUE;
    }
}

uint32_t Npd_PeekBuffer(NpdBufInfo_t *bufInfo)
{
    if (!(bufInfo->bufCnt)) // NOTE: bufCnt is 0, means empty
    {
        // Empty
        return DWORD_MASK;
    }
    else
    {
        return bufInfo->buf[(bufInfo->head + 1) % bufInfo->size];
        // return bufInfo->buf[(bufInfo->head + 1) & (bufInfo->size - 1)];
    }
}

void Npd_PopBuffer(NpdBufInfo_t *bufInfo)
{
    if (!(bufInfo->bufCnt)) // NOTE: bufCnt is 0, means empty
    {
        // Empty
        return;
    }
    else
    {
        bufInfo->head = (bufInfo->head + 1) % bufInfo->size;
        // bufInfo->head = (bufInfo->head + 1) & (bufInfo->size - 1);
        bufInfo->buf[bufInfo->head] = 0;
        bufInfo->bufCnt--;
    }
}

uint32_t Npd_PushBuffer(NpdBufInfo_t *bufInfo, uint32_t data)
{
    // if ((bufInfo->tail + 1) % bufInfo->size == bufInfo->head)
    // if (bufInfo->bufCnt == (bufInfo->size - 1))
    if (bufInfo->bufCnt == bufInfo->size)
    {
        // Full
        return FALSE;
    }
    else
    {
        bufInfo->bufCnt++;
        bufInfo->tail = (bufInfo->tail + 1) % bufInfo->size;
        // bufInfo->tail = (bufInfo->tail + 1) & (bufInfo->size - 1);
        bufInfo->buf[bufInfo->tail] = data;
        return TRUE;
    }
}

DRAM_CODE void Npd_PatrolRead_DumpBufInfo(void)
{
    // gNpdPrInfo
    Debug_Log(cLogNpd, cLogInfo, ("[PR] Dump Patrol Read Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[PR] Die|%4x ch.ce.lun|%2x.%1x.%1x PaaAddr|%x pl.blk.wl.sp.page|%1x.%4x.%4x.%4x.%4x\n",
                                    gNpdPrInfo.die,
                                    DIE_TO_CH(gNpdPrInfo.die), DIE_TO_CE(gNpdPrInfo.die), DIE_TO_LN(gNpdPrInfo.die),
                                    gNpdPrInfo.paaAddr,
                                    M_PAA_TO_PLANE(gNpdPrInfo.paaAddr),
                                    M_PAA_TO_BLOCK(gNpdPrInfo.paaAddr),
                                    M_PAA_TO_WL(gNpdPrInfo.paaAddr),
                                    M_PAA_TO_SUBPAGES(gNpdPrInfo.paaAddr),
                                    M_PAA_TO_WL(gNpdPrInfo.paaAddr) * gNfInfo.numProgUnit + M_PAA_TO_SUBPAGES(gNpdPrInfo.paaAddr)));
    Debug_Log(cLogNpd, cLogInfo, ("[PR] bufAddr|%x flag|%4x auFmt|%x CSS|%d puInfo|%x plNum|%2x\n", gNpdPrInfo.bufAddr, gNpdPrInfo.flag, gNpdPrInfo.auFmt, gNpdPrInfo.css, gNpdPrInfo.puInfo, gNpdPrInfo.plNum));
    Debug_Log(cLogNpd, cLogInfo, ("[PR] request|%d \n", gNpdPrInfo.request));
}

DRAM_CODE void Npd_ReadBack_DumpBufInfo(void)
{
    NpdBufInfo_t *bufInfo = gNpdRbInfo.bufInfo;

    Debug_Log(cLogNpd, cLogInfo, ("[RB] Dump Read Back buf Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] currIssCnt|%4d currPaaAddr|%x lastPgaAddr|%x\n", gNpdRbInfo.currIssCnt, gNpdRbInfo.currPaaAddr, gNpdRbInfo.lastPgaAddr));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] head   %d\n", bufInfo->head));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] tail   %d\n", bufInfo->tail));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] size   %d\n", bufInfo->size));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] bufCnt %d\n", bufInfo->bufCnt));

    #if (NPD_WEAKBLOCKBMP_TEST_DEFINE)
    Debug_Log(cLogNpd, cLogInfo, ("gLoopTick=%d%d(usec)\n", U64_TO_U32_H(gLoopTick), U64_TO_U32_L(gLoopTick)));
    #endif

    Debug_Log(cLogNpd, cLogInfo, ("gNpdRbPdInfo.pendingCnt  %d\n", gNpdRbPdInfo.pendingCnt));
    Debug_Log(cLogNpd, cLogInfo, ("gNpdRbPdInfo.currPgaAddr D.B.P|%4x.%4x.%1x\n", gNpdRbPdInfo.currPgaAddr.die, gNpdRbPdInfo.currPgaAddr.block, gNpdRbPdInfo.currPgaAddr.plane));


    if (bufInfo->bufCnt)
    {
        uint32_t i;
        for (i = 0; i < bufInfo->size; i++)
        {
            if (bufInfo->buf[i] != 0)
                D_PRINTF("[RB] Buf[%4d]: %x\n", i, bufInfo->buf[i]);
        }
    }

    ///< Read Back Trace Log Dump Info Ex
    Debug_Log(cLogNpd, cLogInfo, ("[RD] last PgaAddr|%x Die.Pl.Blk.GP|%4x.%2x.%4x.%4x\n",
                                  gNpdRbInfo.lastPgaAddr,
                                  ((NpdPga_t)gNpdRbInfo.lastPgaAddr).die,
                                  ((NpdPga_t)gNpdRbInfo.lastPgaAddr).plane,
                                  ((NpdPga_t)gNpdRbInfo.lastPgaAddr).block,
                                  ((NpdPga_t)gNpdRbInfo.lastPgaAddr).group));
}

DRAM_CODE void Npd_ScanRead_DumpBufInfo(NpdReadFeatureSet_t mode)
{
    uint16_t idx;
    NpdBufInfo_t *bufInfo = gNpdScInfo.bufInfo;

    Debug_Log(cLogNpd, cLogInfo, ("[RB] Dump Scan Read buf Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] currIssCnt|%4d currPaaAddr|%x lastPgaAddr|%x\n", gNpdScInfo.currIssCnt, gNpdScInfo.currPaaAddr, gNpdScInfo.lastPgaAddr));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] head   %d\n", bufInfo->head));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] tail   %d\n", bufInfo->tail));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] size   %d\n", bufInfo->size));
    Debug_Log(cLogNpd, cLogInfo, ("[RB] bufCnt %d\n", bufInfo->bufCnt));

    #if (NPD_READ_DISTURB_TEST_DEFINE)
    Debug_Log(cLogNpd, cLogInfo, ("gLoopTick2=%d%d(usec)\n", U64_TO_U32_H(gLoopTick2), U64_TO_U32_L(gLoopTick2)));
    #endif

    if (bufInfo->bufCnt)
    {
        for (idx = 0; idx < bufInfo->size; idx++)
        {
            if (bufInfo->buf[idx] != 0)
                Debug_Log(cLogNpd, cLogInfo, ("[RD] Buf[%4d]: %x\n", idx, bufInfo->buf[idx]));
        }
    }

    Debug_Log(cLogNpd, cLogInfo, ("[RD] last PgaAddr|%x Die.Blk.GP|%4x.%4x.%4x\n",
                                  gNpdScInfo.lastPgaAddr,
                                  ((NpdPga_t)gNpdScInfo.lastPgaAddr).die,
                                  ((NpdPga_t)gNpdScInfo.lastPgaAddr).block,
                                  ((NpdPga_t)gNpdScInfo.lastPgaAddr).group));

    Debug_Log(cLogNpd, cLogInfo, ("[RD] Device total scan done count|%x_%x\n", U64_TO_U32_H(smNpdScanReadCnt), U64_TO_U32_L(smNpdScanReadCnt)));

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1) && (NPD_READ_DISTURB_TEST_DEFINE)
    if(mode == cUartSet)
        gScanReadTestFlag = !gScanReadTestFlag;
    Debug_Log(cLogNpd, cLogInfo, ("gScanReadTestFlag %s\n", (gScanReadTestFlag ? "TRUE" : "FALSE")));
    #endif
}

void Npd_TouchRead_PowerOn(void)
{
    TimerTick_t tick                       = 0;
    TimerTick_t TouchRead_ioTransferTime   = 0;
    Error_t     error                      = cEcNoError;
    DsmTrackCompletionEntry_t* pCompletion = NULL;
    FclCmd_t*   pFclCmd                    = NULL;
    uint32_t    sqPendingDwCnt             = 0;
    uint32_t    fclCmdIdx;
    uint32_t    releaseDie;
    gNpdTouchReadInfo.currentDie           = MEDA_NUMBER;
    tick = HalTimer_ReadGlobalTimerTick();

    while (TRUE)
    {
        if(gFclCmdUsedCnt < MAX_NUM_OF_FCL_CMD && gActiveDie[gNpdTouchReadInfo.currentDie] < MAX_ACTIVE_DIE_CNT)
        {
            pFclCmd = Fcl_GetFclCmd();
            if (!pFclCmd) { ASSERT(0);}

            Npd_TouchRead_PowerOn_ProcessJob(pFclCmd,gNpdTouchReadInfo.currentDie,gNpdTouchReadInfo.currentPlane,gNpdTouchReadInfo.currentBlock);

            // TODO change to next Die-plane-block
            gNpdTouchReadInfo.currentDie += BE_CPU_NUM;
            if (gNpdTouchReadInfo.currentDie >= gNfInfo.numDie)
            {
                gNpdTouchReadInfo.currentDie = MEDA_NUMBER;

                if (++gNpdTouchReadInfo.currentPlane == gNfInfo.numPlane)
                {
                    gNpdTouchReadInfo.currentPlane = 0;

                    if (++gNpdTouchReadInfo.currentBlock == gNfInfo.numBlockLogical)
                    {
                        while (gMedaNpdInfo.issCnt[cNpdOp_TouchRead])
                        {
                            // check command completion
                            pCompletion = ReadTrkComplQueue(1000);
                            if (pCompletion != NULL)
                            {
                                fclCmdIdx  = pCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
                                pFclCmd    = &gFcl.fclCmd[fclCmdIdx];
                                releaseDie = LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel);
                                gActiveDie[releaseDie]--;

                                if ((pCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pCompletion->field.TRACK_ID != pFclCmd->attributes.bits.trackId))
                                {
                                    Debug_Log(cLogMedia, cLogInfo, ("NPD Touch Read Commnd Track Completion Queue Fail!, stt 0x%x\n TID 0x%x, trackId 0x%x", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
                                }
                                Fcl_ReleaseFclCmd(pFclCmd);
                                gMedaNpdInfo.issCnt[cNpdOp_TouchRead]--;
                            }
                        }

                        #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
                        TouchRead_ioTransferTime = HalTimer_GetElapsedTimeUsec(tick);
                        Debug_Log(cLogMedia, cLogInfo, ("NpdTouchRead_ioTransferTime = %d%d(usec)\n", U64_TO_U32_H(TouchRead_ioTransferTime), U64_TO_U32_L(TouchRead_ioTransferTime)));
                        #endif
                        Debug_Log(cLogMedia, cLogInfo, ("[TouchRd] Issue|%Xh\n ",gMedaNpdInfo.issCnt[cNpdOp_TouchRead]));
                        ASSERT(gMedaNpdInfo.issCnt[cNpdOp_TouchRead] == 0);
                        return;
                    }
                }
            }
        }

        // check command completion
        pCompletion = ReadTrkComplQueue(0);
        if (pCompletion != NULL)
        {
            fclCmdIdx  = pCompletion->field.TRACK_ID - (_CORE_ * MAX_NUM_OF_FCL_CMD);
            pFclCmd    = &gFcl.fclCmd[fclCmdIdx];
            releaseDie = LEH_TO_DIE(pFclCmd->pMediaCtx->u.l2p.fields.lun, pFclCmd->pMediaCtx->u.l2p.fields.ce, pFclCmd->pMediaCtx->u.l2p.fields.channel);
            gActiveDie[releaseDie]--;
            if ((pCompletion->field.TRK_STATUS != cDsmTrackSuccess) || (pCompletion->field.TRACK_ID != pFclCmd->attributes.bits.trackId))
            {
                Debug_Log(cLogMedia, cLogInfo, ("NPD Touch Read Commnd Track Completion Queue Fail!, stt 0x%x\n TID 0x%x, trackId 0x%x", pCompletion->field.TRK_STATUS, pCompletion->field.TRACK_ID, pFclCmd->attributes.bits.trackId));
            }
            Fcl_ReleaseFclCmd(pFclCmd);
            gMedaNpdInfo.issCnt[cNpdOp_TouchRead]--;
        }
    }
}

void Npd_TouchRead_PowerOn_ProcessJob(FclCmd_t* pFclCmd ,uint32_t currentDie,uint32_t currentPlane ,uint32_t currentBlock)
{
    Error_t   error                       = cEcNoError;
    uint32_t  sqPendingDwCnt              = 0;
    DsmTrackCompletionEntry_t* pCompletion = NULL;

    if ((currentDie == MEDA_NUMBER) && (currentBlock % 100  == 0) && (currentPlane == 0))
        Debug_Log(cLogMedia, cLogDebug, ("[NPD ] Npd_TouchRead_Periodic CPU[%d], die.ch.ce.lun.pl.blk|%4x.%2x.%2x.%2x.%2x.%4x\n", _CORE_, gNpdTouchReadInfo.currentDie, DIE_TO_CH(currentDie), DIE_TO_CE(currentDie), DIE_TO_LN(currentDie),currentPlane,currentBlock));

    ///< Fill Fcl Cmd
    pFclCmd->pMediaCtx->u.l2p.fields.channel = DIE_TO_CH(currentDie);
    pFclCmd->pMediaCtx->u.l2p.fields.ce      = DIE_TO_CE(currentDie);
    pFclCmd->pMediaCtx->u.l2p.fields.lun     = DIE_TO_LN(currentDie);
    pFclCmd->pMediaCtx->u.l2p.fields.plane   = currentPlane;
    pFclCmd->pMediaCtx->u.l2p.fields.block   = currentBlock;
    pFclCmd->pMediaCtx->u.l2p.fields.page    = NPD_TOUCHREAD_TARGET_WL * cTlcPage;
    pFclCmd->pMediaCtx->dataFormat           = cMediaAuFmtLong;
    pFclCmd->nandOp                          = cSpSlcTouchRead;

    sqPendingDwCnt = HandleNandPkgOperation(pFclCmd->nandOp, pFclCmd);
    error = HalDsm_UpdateDescQueueWrPtr(gFclDsmQueueMgr.sqPacks[0].pDescQueue, sqPendingDwCnt);

    if (error != cEcNoError || sqPendingDwCnt == 0)
    {
        D_PRINTF("[BE%d ] error|%x sqPendingDwCnt|%d\n", HalCpu_GetCoreId(), error, sqPendingDwCnt);
        ASSERT(0);
    }

    gActiveDie[currentDie]++;
    gMedaNpdInfo.issCnt[cNpdOp_TouchRead]++;
}

DRAM_CODE void Npd_TouchRead_DumpInfo(uint32_t maxJobCnt)
{
    uint32_t status;

    Debug_Log(cLogNpd, cLogInfo, (" [Npd Touch Read ] == Timer INFO  (staus = 0 (work) / 1E (unwork) / other value (unset))\n"));
    status = HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_);
    Debug_Log(cLogNpd, cLogInfo, (" Interrupt Satus|0x%X \n", status));
    Debug_Log(cLogNpd, cLogInfo, (" TimerTick = %d (ms)\n", gCurrCpuMediaPeriodicTrTick));
    D_PRINTF("======================== [Npd Touch Read] Current Source Info ========================\n");
    Debug_Log(cLogNpd, cLogInfo, (" Max Job CNT|%Xh Fio Free Pool CNT|%Xh TouchRead Issue Count|%Xh \n", gMedaNpdInfo.weight[cNpdOp_TouchRead],gFioJobInfo->jobCnt[FIO_JOB_POOL_NPD_FREE], gMedaNpdInfo.issCnt[cNpdOp_TouchRead]));
    Debug_Log(cLogNpd, cLogInfo, (" Die,PL,BL |%03Xh,%01Xh,%03Xh TargetBL|%Xh\n ", gNpdTouchReadInfo.currentDie, gNpdTouchReadInfo.currentPlane, gNpdTouchReadInfo.currentBlock, gNpdTouchReadInfo.targetBlock));

    if (maxJobCnt != 0)
    {
        gMedaNpdInfo.weight[cNpdOp_TouchRead] = maxJobCnt;
        Debug_Log(cLogNpd, cLogInfo, (" Change Touch Read Max Job Cnt to %Xh \n", gMedaNpdInfo.weight[cNpdOp_TouchRead]));
    }
}

DRAM_CODE uint32_t Npd_PopRefresh(void)
{
    uint32_t value;

    ASSERT(gNpdRefreshCnt != 0);
    gNpdRefreshCnt--;
    value = gNpdRefreshRu[gNpdRefreshHeadIdx];
    gNpdRefreshRu[gNpdRefreshHeadIdx] = 0;
    if (++gNpdRefreshHeadIdx >= FIO_MAX_JOB_NUM) gNpdRefreshHeadIdx = 0;
    return value;
}

DRAM_CODE void Npd_PushRefresh(uint32_t value)
{
    gNpdRefreshRu[gNpdRefreshTailIdx] = value;
    gNpdRefreshCnt++;
    if (++gNpdRefreshTailIdx >= FIO_MAX_JOB_NUM) gNpdRefreshTailIdx = 0;
}

DRAM_CODE void Npd_Refresh_DumpInfo(void)
{
    uint32_t idx;

    Debug_Log(cLogNpd, cLogInfo, ("[RF] Dump Refresh Info\n"));
    Debug_Log(cLogNpd, cLogInfo, ("[RF] gNpdRefreshHeadIdx.gNpdRefreshTailIdx|%d.%d\n", gNpdRefreshHeadIdx, gNpdRefreshTailIdx));
    Debug_Log(cLogNpd, cLogInfo, ("[RF] gNpdRefreshCnt|%d\n", gNpdRefreshCnt));

    if (gNpdRefreshCnt)
    {
        for (idx = 0; idx < FIO_MAX_JOB_NUM; idx++)
        {
            Debug_Log(cLogNpd, cLogInfo, ("[RF] MEDA Buf[%4d]: DW0|0x%x TYPE|%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x\n",
                                          idx, gNpdRefreshRu[idx],
                                          (gNpdRefreshRu[idx] >> NPD_TYPE_SHIFT) & NPD_TYPE_MASK,
                                          gNpdRefreshRu[idx] & 0xFF,
                                          (gNpdRefreshRu[idx] >> NPD_BLK_SHIFT) & NAND_BLOCKS_PER_PLANE_MASK,
                                          (gNpdRefreshRu[idx] >> NPD_PLANE_BIT) & NPD_PLANE_MASK));

        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Job done, check refresh & read back request

    @param pJob
    @return uint32_t
**/
//-----------------------------------------------------------------------------
uint32_t Npd_CheckCompleteRefreshReq(FioJob_t *pJob)
{
    if (gNpdRefreshCnt < FIO_MAX_JOB_NUM)
    {
        uint32_t die = pJob->reqHdr.die;
        uint32_t plane = M_PAA_TO_PLANE(pJob->sq.paaAddr);
        uint32_t blk = M_PAA_TO_BLOCK(pJob->sq.paaAddr);
        uint32_t dw0 = NPD_PUSH_RU_TO_REFRESH_DW0(die, plane, blk, pJob->reqHdr.refreshType);

        if (pJob->reqHdr.refreshType & cNpdRfType_MarkBad)
        {
            Debug_Log(cLogNpd, cLogInfo, ("[NPD ] CNT[%d] MARKBAD  TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x\n", gNpdRefreshCnt, pJob->reqHdr.refreshType, die, blk, plane));
            for (uint8_t pl = 0; pl < NAND_PLANES; pl++)
            {
                Npd_ClearBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, blk, die, pl)));
            }
        }
        else
        {
            if (pJob->sq.flag & FIO_F_RF_CRITERIA)
            {
                if (!(Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, blk, die, plane)))))
                {
                    Debug_Log(cLogNpd, cLogInfo, ("[NPD ] CNT[%d] CRITERIA TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x\n", gNpdRefreshCnt, pJob->reqHdr.refreshType, die, blk, plane));

                    Npd_MarkBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)(NPD_PGA_GET_ADDRESS(0, blk, die, plane))));
                }
            }
            else
            {
                Debug_Log(cLogNpd, cLogInfo, ("[NPD ] CNT[%d] DISTURB  TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x\n", gNpdRefreshCnt, pJob->reqHdr.refreshType, die, blk, plane));
            }
        }

        Npd_PushRefresh(dw0);
    }
    else
    {
        return cEcOutOfResources;
    }

    return cEcNoError;
}

void Npd_CheckCompleteLastWlReq(FioJob_t *pJob, uint32_t opCode)
{
    PaaL_t paaL = pJob->sq.paaL;
    if ((opCode == cReqMediaWrite) && (paaL.page == NAND_PAGES_PER_BLOCK - NAND_SUBPAGES_PER_WL)) // last wl's first page(0x53D)
    {
        uint32_t pl;
        uint32_t die = pJob->reqHdr.die;
        for (pl = 0; pl < NAND_PLANES; pl++)
        {
            if (Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, ((NpdPga_t)NPD_PGA_GET_ADDRESS(0, paaL.ru, die, pl))))
            {
                NpdPga_t pgaAddr;
                pgaAddr.all = 0;
                pgaAddr.die = die;
                pgaAddr.plane = pl;
                pgaAddr.block = paaL.ru;

                #if NPD_FEATURE_TEST
                /*
                 *  In NPD_FEATURE_TEST case, because of the weak block bmp data is random data,
                 *  so we need to check the block's plane is valid or not.
                 *
                 *  In Normal case, there is no need to check the block's plane is valid or not.
                */
                uint32_t plBmp = PU_RU_NODE_V_PLBMP(pgaAddr.die, pgaAddr.block);
                if (!(BIT(pgaAddr.plane) & plBmp))
                {
                    Debug_Log(cLogNpd, cLogInfo, ("[NPD ] Test Weak Block Bmp get original defect DIE|%3d BLK|0x%4x PLANE|%d -> SKIP\n", pgaAddr.die, pgaAddr.block, pgaAddr.plane));
                    Npd_ClearBlockBmp(cNpdBlkBmpType_Weak, pgaAddr);
                    continue;
                }
                #endif

                if (Npd_PushBuffer(gNpdRbInfo.bufInfo, pgaAddr.all))
                {
                    if (Npd_CheckBlockBmp(cNpdBlkBmpType_ReadBack, pgaAddr))
                    {
                        gNpdRbPdInfo.pendingCnt--;
                        Npd_ClearBlockBmp(cNpdBlkBmpType_ReadBack, pgaAddr);
                    }
                }
                else
                {
                    // NOTE Push fail, Buf resource is not enough
                    // Debug_Log(cLogNpd, cLogError, ("NPD Read Back Buf resource lacks effective control D.B.P|%4x.%4x.%1x\n", pgaAddr.die, pgaAddr.block, pgaAddr.plane));

                    if (!Npd_CheckBlockBmp(cNpdBlkBmpType_ReadBack, pgaAddr))
                    {
                        gNpdRbPdInfo.pendingCnt++;
                        Npd_MarkBlockBmp(cNpdBlkBmpType_ReadBack, pgaAddr);
                        // Debug_Log(cLogNpd, cLogInfo, ("Mark RBBMP D.B.P|%4x.%4x.%1x\n", pgaAddr.die, pgaAddr.block, pgaAddr.plane));
                    }
                }
            }
        }
    }
}

static void Npd_ProcRefreshReq(void)
{
    #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
    // TODO NPD have refresh request and refresh is not processed
    if (gNpdRefreshCnt && (!gNpdRefreshProc))
    {
        MsgReqCq_t *pRfEntry = NULL;

        if ((pRfEntry = (MsgReqCq_t *)HALIPCC_REQ_PQ_ENTRY(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t))) != NULL)
        {
            gNpdRefreshProc = TRUE;

            uint32_t dw0 = Npd_PopRefresh();

            pRfEntry->reqHdr.op           = cReqMediaNpdRefreshCriteria;
            pRfEntry->reqHdr.die          = dw0 & 0xFF;
            pRfEntry->reqHdr.refreshType  = (dw0 >> NPD_TYPE_SHIFT) & NPD_TYPE_MASK;
            pRfEntry->error               = (dw0 >> NPD_PLANE_SHIFT) & ((NAND_BLOCKS_PER_PLANE_MASK << NPD_PLANE_BIT) | NPD_PLANE_MASK);
            Debug_Log(cLogNpd, cLogInfo, ("[NPD ] MEDIA  Refresh  TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x DW0|0x%x\n",
                                          pRfEntry->reqHdr.refreshType,
                                          pRfEntry->reqHdr.die,
                                          ((pRfEntry->error >> NPD_PLANE_BIT) & NAND_BLOCKS_PER_PLANE_MASK),
                                          (pRfEntry->error & NPD_PLANE_MASK),
                                          dw0));

            HALIPCC_UPDT_PQ_WR_PTR(gBeIpccSqMgr[cBeLut_SqNpdCmd], sizeof(MsgReqCq_t));
        }
    }
    #endif
    gNpdOpIdx++;
}

static void Npd_ProcRbPendingBlockBmp(void)
{
    #if NPD_FEATURE_REFRESH_CRITERIA_ENABLE
    if (gNpdRbPdInfo.pendingCnt && Npd_AvailBuffer(gNpdRbInfo.bufInfo)) // Buffer not full && have pending push count
    {
        if (Npd_CheckBlockBmp(cNpdBlkBmpType_ReadBack, gNpdRbPdInfo.currPgaAddr))
        {
            if (Npd_CheckBlockBmp(cNpdBlkBmpType_Weak, gNpdRbPdInfo.currPgaAddr))
            {
                if (Npd_PushBuffer(gNpdRbInfo.bufInfo, gNpdRbPdInfo.currPgaAddr.all))
                {
                    gNpdRbPdInfo.pendingCnt--;
                    Npd_ClearBlockBmp(cNpdBlkBmpType_ReadBack, gNpdRbPdInfo.currPgaAddr);
                    // Debug_Log(cLogNpd, cLogInfo, ("CLR1 RBBMP D.B.P|%4x.%4x.%1x\n", gNpdRbPdInfo.currPgaAddr.die, gNpdRbPdInfo.currPgaAddr.block, gNpdRbPdInfo.currPgaAddr.plane));
                }
            }
            else
            {
                gNpdRbPdInfo.pendingCnt--;
                Npd_ClearBlockBmp(cNpdBlkBmpType_ReadBack, gNpdRbPdInfo.currPgaAddr);
                // Debug_Log(cLogNpd, cLogInfo, ("CLR2 RBBMP D.B.P|%4x.%4x.%1x\n", gNpdRbPdInfo.currPgaAddr.die, gNpdRbPdInfo.currPgaAddr.block, gNpdRbPdInfo.currPgaAddr.plane));
            }
        }
        else
        {
            gNpdRbPdInfo.currPgaAddr.die += BE_CPU_NUM;
            if (gNpdRbPdInfo.currPgaAddr.die >= gNfInfo.numDie)
            {
                gNpdRbPdInfo.currPgaAddr.die = MEDA_NUMBER;
                if (++gNpdRbPdInfo.currPgaAddr.block == gNfInfo.numBlockLogical)
                {
                    gNpdRbPdInfo.currPgaAddr.block = 0;
                    if (++gNpdRbPdInfo.currPgaAddr.plane == gNfInfo.numPlane)
                    {
                        gNpdRbPdInfo.currPgaAddr.plane = 0;
                    }
                }
            }
        }
    }
    #endif
    #if (NPD_FEATURE_RUNTIME_PR_ENABLE)
    gNpdOpIdx = 0;
    #else
    gNpdOpIdx = gNpdStartIdx;
    #endif

}

void Npd_MarkBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr)
{
    uint32_t *npdBlkBmp;

    if (bmpType == cNpdBlkBmpType_Weak)
    {
        npdBlkBmp = (uint32_t *)smNpdWeakBlkBmp;
        BIT_SET(npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)], BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
    else // cNpdBlkBmpType_ReadBack
    {
        npdBlkBmp = (uint32_t *)smNpdRbPendingBlkBmp;
        BIT_SET(npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)], BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
}

void Npd_ClearBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr)
{
    uint32_t *npdBlkBmp;

    if (bmpType == cNpdBlkBmpType_Weak)
    {
        npdBlkBmp = (uint32_t *)smNpdWeakBlkBmp;
        BIT_CLR(npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)], BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
    else // cNpdBlkBmpType_ReadBack
    {
        npdBlkBmp = (uint32_t *)smNpdRbPendingBlkBmp;
        BIT_CLR(npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)], BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
}

uint32_t Npd_CheckBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr)
{
    uint32_t *npdBlkBmp;

    if (bmpType == cNpdBlkBmpType_Weak)
    {
        npdBlkBmp = (uint32_t *)smNpdWeakBlkBmp;
        return (npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)] & BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
    else // cNpdBlkBmpType_ReadBack
    {
        npdBlkBmp = (uint32_t *)smNpdRbPendingBlkBmp;
        return (npdBlkBmp[NPD_GET_BMPIDX(pgaAddr.die, pgaAddr.plane, pgaAddr.block)] & BIT(NPD_GET_BMPPOS(pgaAddr.block)));
    }
}

DRAM_CODE void Npd_DumpBlockBmp(NpdBlockBmpType_t bmpType, NpdPga_t pgaAddr, NpdReadFeatureSet_t mode)
{
    uint8_t die = pgaAddr.die;
    uint8_t plane = pgaAddr.plane;
    uint16_t block = pgaAddr.block;
    uint32_t *npdBlkBmp;

    if (bmpType == cNpdBlkBmpType_Weak)
    {
        npdBlkBmp = (uint32_t *)smNpdWeakBlkBmp;
        D_PRINTF("Dump Weak Block BitMap Table\n");
    }
    else // cNpdBlkBmpType_ReadBack
    {
        npdBlkBmp = (uint32_t *)smNpdRbPendingBlkBmp;
        D_PRINTF("Dump Read Back Pending Block BitMap Table\n");
    }

    #if (NPD_WEAKBLOCKBMP_TEST_DEFINE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    if ((bmpType == cNpdBlkBmpType_Weak) && (mode == cRebuildWeakBlkBitMap))
    {
        for (int d = 0; d < gNfInfo.numDie; d++)
        {
            for (int i = 0; i < NPD_BLKBMP_TBLNUM * gNfInfo.numPlane; i++)
            {
                SRAND(HalTimer_ReadGlobalTimerTick());
                npdBlkBmp[NPD_GET_BLKBMP_TBLIDX(d) + i] = RAND();
            }
        }
    }
    #endif

    D_PRINTF("Die.DieIdx    |%4d.%d\n", die, NPD_GET_DIEIDX(die));
    D_PRINTF("Blk.Pl.TblIdx |%4d.%1d.%d\n", block, plane, NPD_GET_BLKBMP_TBLIDX(die));
    D_PRINTF("BmpOfst.BmpPos|%4d.%d\n", NPD_GET_BMPOFST(plane, block), NPD_GET_BMPPOS(block));
    D_PRINTF("BmpIdx.BmpVal |%4d.%x", NPD_GET_BMPIDX(die, plane, block), npdBlkBmp[NPD_GET_BMPIDX(die, plane, block)]);

    for (int i = 0; i < NPD_BLKBMP_TBLNUM * gNfInfo.numPlane; i++)
    {
        if (i % 4 == 0)
            D_PRINTF("\nBmpOfst %3d ~ %3d:", i, i + 3);
        D_PRINTF("%x ", npdBlkBmp[NPD_GET_BLKBMP_TBLIDX(die) + i]);
    }
    D_PRINTF("\n\n");
}

#endif // _CPU_FUNC_

#if(_CPU_FUNC_ == CPU_FUNC_LUT_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
//-----------------------------------------------------------------------------
/**
    @brief NPD- Process NPD MSG

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Npd_TimerHandlerPeriodic(void)
{
    //-------------------------------------------------------------------------
    /* Timer Handler in LUT */
    //-------------------------------------------------------------------------
    #if (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)
    #if ((NPD_FEATURE_PATROL_READ_ENABLE))
    if (++gLutCurPrTimeTick == gLutNpdInfo.lutPrInfo.timerThr)
    {
        gLutCurPrTimeTick = 0;

        if (++gLutNpdInfo.lutPrInfo.targetBlk >= gNfInfo.numBlockLogical)
        {
            gLutNpdInfo.lutPrInfo.targetBlk = SI_SLC_RU_PER_PU;
        }
    }
    // D_PRINTF("Target BLK|0x%3x\n", gLutNpdInfo.lutPrInfo.targetBlk);
    #endif
    #endif

    //-------------------------------------------------------------------------
    /* Timer Handler in Media */
    //-------------------------------------------------------------------------
    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    #if (NPD_FEATURE_TOUCH_READ_ENABLE)
    #if (CO_SUPPORT_SRS_KIOXIA_VUC)
    if(smSrsVucInfo.backEndState == cBE_Active)
    #endif
    {
        if(++gCurrCpuMediaPeriodicTrTick == gNpdTouchReadInfo.timerThreshold)
        {
            gCurrCpuMediaPeriodicTrTick = 0;

            if (++gNpdTouchReadInfo.targetBlock >= gNfInfo.numBlockLogical)
            {
                gNpdTouchReadInfo.targetBlock = SI_SLC_RU_PER_PU;
            }
        }
    }
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1) && (NPD_FEATURE_ENABLE == TRUE) && (MEDIA_TRACELOG)
    if(++gNpdTraceLogTimerTick >= NPD_TRACELOG_RECORD_PERIODIC_TIME)
    {
        gNpdTraceLogTimerTick = 0;
        gNpdFeatureState.update.status |= 0xF; // Set tigger, notDone ipcBmp
    }
    #endif

    #if(NAND_TEMPERATURE_DETECT == TRUE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    if(++gCurrCpuMediaPeriodicTempratureTick >= 1000) // 1sec
    {
        gCurrCpuMediaPeriodicTempratureTick = 0;
        smNandTemperatureIssueFlag = 1;
    }
    #endif

    #if (NPD_FEATURE_READ_DISTURB_ENABLE) && (NPD_READ_DISTURB_TEST_DEFINE) && (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1)
    if (gScanReadTestFlag)
    {
        gCurrCpuMediaPeriodicScTestTick++;
        if (gCurrCpuMediaPeriodicScTestTick >= 10000) // 10 sec
        {
            gCurrCpuMediaPeriodicScTestTick = 0;
            gNpdScInfo.scan.scanStatus |= BIT(0)|BIT(1);
        }
    }
    #endif

    #endif
}

#if  (LUT_TRACELOG_ENABLE) || (MEDIA_TRACELOG)
void Npd_TraceLog_Update(NpdReadFeatureSet_t mode)
{
    //-------------------------------------------------------------------------
    /* Record NPD Info in LUT */
    //-------------------------------------------------------------------------
    // #if (LUT_TRACELOG_ENABLE) && (_CPU_FUNC_ == CPU_FUNC_LUT_MAIN)

    // #endif



    //-------------------------------------------------------------------------
    /* Record NPD Info in Media */
    //-------------------------------------------------------------------------
    #if (MEDIA_TRACELOG) && ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA1))

    if (mode == cPowerOnSet)
    {
        TraceNpdFunction_t traceLogNpdInfo = {0};
        traceLogNpdInfo.npdinfo.npdfunc.func  = gNpdFeatureState.npdfunc.func;
        traceLogNpdInfo.npdinfo.timerStatus   = HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_);
        Debug_Log(cLogMedia, cLogInfo, ("[NPD ] [TRACE] TraceNpdFunction_t func|%02X timerSts|%02X \n", gNpdFeatureState.npdfunc.func, traceLogNpdInfo.npdinfo.timerStatus));
        TRACELOG_RECORD_INFO(cTrNpdFeatureExecuted, &traceLogNpdInfo, sizeof(TraceNpdFunction_t));
    }
    else
    {
        /*===========Patrol Read===========*/
        #if (NPD_FEATURE_PATROL_READ_ENABLE)
        TraceLogPatrolReadInfo_t traceLogPRInfo = {0};
        traceLogPRInfo.paaAddr = gNpdPrInfo.paaAddr;
        traceLogPRInfo.bufAddr = gNpdPrInfo.bufAddr;
        traceLogPRInfo.auFmt   = gNpdPrInfo.auFmt;
        traceLogPRInfo.flag    = gNpdPrInfo.flag;
        traceLogPRInfo.die     = gNpdPrInfo.die;
        traceLogPRInfo.plNum   = gNpdPrInfo.plNum;
        traceLogPRInfo.css     = gNpdPrInfo.css;
        traceLogPRInfo.puInfo  = gNpdPrInfo.puInfo;
        Debug_Log(cLogMedia, cLogDebug, ("[NPD ] [TRACE] TraceLogPatrolReadInfo_t paaAddr|%x bufAddr|%x auFmt|%d flag|%d die|%d plNum|%d css|%d puInfo|%d \n"
        , traceLogPRInfo.paaAddr, traceLogPRInfo.bufAddr, traceLogPRInfo.auFmt, traceLogPRInfo.flag, traceLogPRInfo.die, traceLogPRInfo.plNum, traceLogPRInfo.css, traceLogPRInfo.puInfo));

        TRACELOG_RECORD_INFO(cTrNpdPatrolReadInfo, &traceLogPRInfo, sizeof(TraceLogPatrolReadInfo_t));
        #endif

        /*===========Scan Read===========*/
        #if(NPD_FEATURE_READ_DISTURB_ENABLE)
        TraceNpdScanInfo_t traceLogScanReadInfo = {0};
        NpdRcTblInfo_t *rcTblInfo;
        uint32_t scDie, scBlock, scGroup;
        scDie     = ((NpdPga_t)gNpdScInfo.lastPgaAddr).die;
        scBlock   = ((NpdPga_t)gNpdScInfo.lastPgaAddr).block;
        scGroup   = ((NpdPga_t)gNpdScInfo.lastPgaAddr).group;

        rcTblInfo = (NpdRcTblInfo_t *)smNpdRcTblInfo;
        traceLogScanReadInfo.gp      = scGroup;
        traceLogScanReadInfo.block   = scBlock;
        traceLogScanReadInfo.die     = scDie;
        traceLogScanReadInfo.readCnt = rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(scDie, scBlock, scGroup)].readCnt;
        traceLogScanReadInfo.scanCnt = rcTblInfo[NPD_RD_READCNT_TBL_GETIDX(scDie, scBlock, scGroup)].scanCnt;
        Debug_Log(cLogMedia, cLogDebug, ("[NPD ] [TRACE] TraceNpdScanInfo_t last PgaAddr|%x Die.Blk.GP|%4x.%4x.%4x readCnt.scanCnt|%4x.%4X\n",
                                        gNpdScInfo.lastPgaAddr, traceLogScanReadInfo.die,
                                        traceLogScanReadInfo.block,traceLogScanReadInfo.gp,
                                        traceLogScanReadInfo.readCnt,traceLogScanReadInfo.scanCnt));
        TRACELOG_RECORD_INFO(cTrNpdScanReadInfo, &traceLogScanReadInfo, sizeof(TraceNpdScanInfo_t));
        #endif

        /*===========Touch Read===========*/
        #if (NPD_FEATURE_TOUCH_READ_ENABLE)
        TraceNpdTouchInfo_t traceLogTouchReadInfo = {0};
        traceLogTouchReadInfo.currentBlk    = gNpdTouchReadInfo.currentBlock;
        traceLogTouchReadInfo.targetBlk     = gNpdTouchReadInfo.targetBlock;
        traceLogTouchReadInfo.timerStatus   = HalTimer_GetInterruptStatus(_CLUSTER_, _CORE_);

        Debug_Log(cLogMedia, cLogDebug, ("[NPD ] [TRACE] TraceNpdTouchInfo_t CurrBlk.TarBlk.TimerSts|%4x.%4x.%4x\n",
                                traceLogTouchReadInfo.currentBlk,
                                traceLogTouchReadInfo.targetBlk,
                                traceLogTouchReadInfo.timerStatus));

        TRACELOG_RECORD_INFO(cTrNpdTouchReadInfo, &traceLogTouchReadInfo, sizeof(TraceNpdTouchInfo_t));
        #endif
        /*===========Read Back===========*/
        #if(NPD_FEATURE_READ_DISTURB_ENABLE)
        TraceNpdReadBackInfo_t traceLogReadBackInfo = {0};

        traceLogReadBackInfo.gp         = gNpdRbPdInfo.currPgaAddr.group;
        traceLogReadBackInfo.block      = gNpdRbPdInfo.currPgaAddr.block;
        traceLogReadBackInfo.plane      = gNpdRbPdInfo.currPgaAddr.plane;
        traceLogReadBackInfo.die        = gNpdRbPdInfo.currPgaAddr.die;
        traceLogReadBackInfo.pendingCnt = gNpdRbPdInfo.pendingCnt;

        Debug_Log(cLogMedia, cLogDebug, ("[NPD ] [TRACE] TraceNpdReadBackInfo_t Current Gp.Blk.Pl.Die.PendCnt|%02xh.%4xh,%2xh.%2xh,%8xh\n",
                        traceLogReadBackInfo.gp,traceLogReadBackInfo.block,
                        traceLogReadBackInfo.plane,traceLogReadBackInfo.die,
                        traceLogReadBackInfo.pendingCnt));

        TRACELOG_RECORD_INFO(cTrNpdReadBackInfo, &traceLogReadBackInfo, sizeof(TraceNpdReadBackInfo_t));
        #endif

        #if  ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (_CPU_FUNC_ == CPU_FUNC_MEDIA_PARA0))
        gNpdFeatureState.update.bit.trigger = DISABLE;
        #endif
        gNpdFeatureState.update.bit.notDone = DISABLE;
    }

    #endif
}
#endif /// (LUT_TRACELOG_ENABLE) || (MEDIA_TRACELOG)

#endif // _CPU_FUNC_

#endif // NPD_FEATURE_ENABLE endif
