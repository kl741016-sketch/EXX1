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
#include "Fio.h"

#include "BufferMsg.h"
#include "BufferMsgProc.h"

// #include "Taa.h"
#include "BufferProcessorIpc.h"
#include "BufferMain.h"
#include "CmdRel.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
#include "PlacementCtrl.h"

// #include "miniReclainUnitManager.h"
#include "Multichunk.h"
#include "NvmeFetchCmd.h"
#include "SharedVarsSoc.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "SerialFlash.h"

#include "BufMgr.h"
#include "Ftl.h"
#include "P2L.h"
#include "RMWrite.h"
#include "reclainUnitManager.h"
#include "HalNvmeController.h"
#include "Telemetry.h"
#include "RegPmu.h"
#include "WorkLoadLogRecord.h"
#include "SharedVarsApi.h"

#if (DEBUGDUMP_ENABLE)
#include "DebugDumpRecord.h"
#endif
#include "Plp.h"

#include "Cache.h"
#include "TraceLogRecord.h"
#include "Tcg.h"
#include "HalIrqGic.h"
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


//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
// Message process
static tBMSG_CMD_STATUS BufferMsg_NotSupport(BufferMsg_t* pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_ParseWrite(MsgRW_t* pWriteMsg);
extern ATTR_ALWAYS_INLINE tBMSG_CMD_STATUS PlmtCtrl_ParseWrite4k(MsgRW_t *pWriteMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_Flush(MsgRW_t* pWriteMsg);
static tBMSG_CMD_STATUS BufferMsg_trim(BufferMsg_t* pBufferMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_ReleaseBlock(IpcReleaseBlock_t* pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_PushBlockToCand(IpcPushCandBlock_t* pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_PushBlockDirectly(IpcPushCandBlock_t* pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_PushBlockFree(IpcPushCandBlock_t* pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_PushBlockToError(IpcPushErrorBlock_t *pMsg);
extern tBMSG_CMD_STATUS PlmtCtrl_ProcHoldBuf(IpcReleaseBuff_t *pMsg);
static tBMSG_CMD_STATUS Buffer_ShutDown(LutAdminCmdMsg_t* pMsg);
static tBMSG_CMD_STATUS Buffer_Reset(BufferReset_t* pMsg);
#if CO_SUPPORT_SANITIZE
static bool             Buffer_ProcSanitizeJob(uint16_t puId, uint16_t ruId, uint16_t page, bool overWrite);
static void             Buffer_SanitizeJobCmplt(FioReq_t* pReq);
static bool             Buffer_CloseCurrHeader(void);
static bool             Buffer_SanitizeProcessErase(bool overWrite);
static bool             Buffer_SanitizeProcessOverWrite(void);
static bool             Buffer_SanitizeDeallocate(void);
static bool             Buffer_SanitizeFillPattern(uint32_t oipbp, uint32_t overwritePattern);
static void             Buffer_SanitizeAfterTreatment(void);
static tBMSG_CMD_STATUS Buffer_Sanitize(BufferSanitize_t* pMsg);
#endif
extern tBMSG_CMD_STATUS PlmtCtrl_CloseOpenWL(IpcCloseWL_t* pMsg);
static tBMSG_CMD_STATUS Buffer_SetBadBlock(IpcSetBadBlock_t* pMsg);
static tBMSG_CMD_STATUS Buffer_VUC(IpcAdminCmdEntry_t* pMsg);
static tBMSG_CMD_STATUS Buffer_Telemetry(IpcAdminCmdEntry_t* pMsg);
// static tBMSG_CMD_STATUS Buffer_TelemetryCtrl(IpcAdminCmdEntry_t* pMsg);
static tBMSG_CMD_STATUS Buffer_FwCommit(BufferMsg_t* pMsg);
static tBMSG_CMD_STATUS Buffer_Misc(IpcAdminCmdEntry_t* pMsg);
static tBMSG_CMD_STATUS Buffer_Trim(MsgRW_t* pMsg);
static tBMSG_CMD_STATUS Buffer_Wunc(MsgRW_t *pMsg);
static tBMSG_CMD_STATUS Buffer_NsidRoot(MsgRW_t *pMsg);
static tBMSG_CMD_STATUS Buffer_PurgeMpPreformat(IpcAdminCmdEntry_t *pMsg);
static tBMSG_CMD_STATUS Buffer_Format(IPCCEx2Buffer_t *pMsg);
#if (TCG_ENABLE)
static tBMSG_CMD_STATUS Buffer_TcgWriteLaa(BufferMsg_t *pMsg);
#endif
#if (TRIM_UNALIGN_ENABLE == TRUE)
static tBMSG_CMD_STATUS Buffer_TrimMcod(MsgRW_t *pMsg);
static tBMSG_CMD_STATUS Buffer_TrimUnalign(MsgRW_t* pMsg);
#endif
#if CO_SUPPORT_PLACEMENT_DIRECTIVE
static tBMSG_CMD_STATUS Buffer_GetHDMInfo(BufferGetHDMInfo_t* pMsg);
#endif
#if SUPPORT_READ_ONLY_MODE
static tBMSG_CMD_STATUS Buffer_ReadOnly(BufferMsg_t* pMsg);
#endif

static tBMSG_CMD_STATUS Buffer_SmartAdd(BufferMsg_t* pMsg);

static void BufferReqDone_NotSupport(FioReq_t* pMsg);
// Request Done
static void Buffer_ReqDone_Exception(FioReq_t* pReq);
static void Buffer_ReqDone_SI(FioReq_t* pReq);
static void Buffer_ReqDone_SSLOG(FioReq_t* pReq);
static void Buffer_ReqDone_ProcSlcErase(FioReq_t* pReq);
// Request Error
static void Buffer_ReqError_Exception(FioReq_t* pReq);
static void Buffer_ReqError_SI(FioReq_t* pReq);
static void Buffer_ReqError_SSLOG(FioReq_t* pReq);
static void Buffer_ReqError_ProcSlcErase(FioReq_t* pReq);
void BufferTrimXferDone(MsgRW_t *pMsg);
ATTR_ALWAYS_INLINE void Buffer_L2pUpdateIpc(MsgRW_t *pMsg, uint32_t msbEnable);
uint32_t BufferTrimSendIpcc(MsgRW_t *pMsg);
// ------------Undef------------
#define CO_SUPPORT_OCP (0)
// -----------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const BufferMsgFucTbl_t gBufferProcMsgFuncTable[cBufferOpCount] =
{
    {(BufferMsgHandler_t)PlmtCtrl_ParseWrite           , NULL },  //  0:cBufferOpWrite
    {(BufferMsgHandler_t)PlmtCtrl_ParseWrite4k         , NULL },  //  1:cBufferOpWrite4k
    {(BufferMsgHandler_t)Buffer_Trim                   , NULL },  //  2:cBufferOpTrim
    {(BufferMsgHandler_t)Buffer_Wunc                   , NULL },  //  3:cBufferOpWunc
    {(BufferMsgHandler_t)PlmtCtrl_Flush                , NULL },  //  4:cBufferOpFlush
    {(BufferMsgHandler_t)PlmtCtrl_ReleaseBlock         , NULL },  //  5:cBufferOpReleaseBlock
    {(BufferMsgHandler_t)PlmtCtrl_ProcHoldBuf          , NULL },  //  6:cBufferOpReleaseBuff
    {(BufferMsgHandler_t)Buffer_ShutDown               , NULL },  //  7:cBufferOpShutdown
    {(BufferMsgHandler_t)Buffer_Reset                  , NULL },  //  8:cBufferOpReset
    {(BufferMsgHandler_t)PlmtCtrl_PushBlockToCand      , NULL },  //  9:cBufferOpPushBlock
    {(BufferMsgHandler_t)PlmtCtrl_PushBlockToError     , NULL },  //  10:cBufferOpPushError
#if CO_SUPPORT_SANITIZE
    {(BufferMsgHandler_t)Buffer_Sanitize               , NULL },  //  11:cBufferOpSanitize
#endif
    {(BufferMsgHandler_t)PlmtCtrl_CloseOpenWL          , NULL },  //  12:cBufferOpCloseWL
    {(BufferMsgHandler_t)Buffer_SetBadBlock            , NULL },  //  13:cBufferOpSetBadBlock
    {(BufferMsgHandler_t)Buffer_Telemetry              , NULL },  //  14:cBufferOpTelemetry
    {(BufferMsgHandler_t)Buffer_VUC                    , NULL },  //  15:cBufferOpVUC
    {(BufferMsgHandler_t)Buffer_FwCommit               , NULL },  //  16:cBufferOpFwCommit
    {(BufferMsgHandler_t)Buffer_Misc                   , NULL },  //  17:cBufferOpMisc
#if CO_SUPPORT_PLACEMENT_DIRECTIVE
    {(BufferMsgHandler_t)Buffer_GetHDMInfo             , NULL },  //  18:cBufferOpGetHDMInfo
#endif
#if SUPPORT_READ_ONLY_MODE
    {(BufferMsgHandler_t)Buffer_ReadOnly               , NULL },  // 18:cBufferOpReadOnly
#endif
    {(BufferMsgHandler_t)Buffer_NsidRoot               , NULL },  // 19:cBufferOpNsidCreate
    {(BufferMsgHandler_t)Buffer_PurgeMpPreformat       , NULL },  // 20:cBufferOpPurgeMp
    {(BufferMsgHandler_t)PlmtCtrl_PushBlockDirectly    , NULL },  // 21:cBufferOpBlkDirectPush
    {(BufferMsgHandler_t)PlmtCtrl_PushBlockFree        , NULL },  // 22:cBufferOpBlkToFree
    {(BufferMsgHandler_t)Buffer_SmartAdd               , NULL },  // 23:cBufferOpSmartAdd
#if (TRIM_UNALIGN_ENABLE == TRUE)
    {(BufferMsgHandler_t)Buffer_TrimMcod               , NULL },  // 24:cBufferOpTrimMcod
    {(BufferMsgHandler_t)Buffer_TrimUnalign            , NULL },  // 25:cBufferOpTrimUnalign
#endif
    {(BufferMsgHandler_t)Buffer_Format                 , NULL },  // 26:cBufferOpFormat
#if TCG_ENABLE
    {(BufferMsgHandler_t)Buffer_TcgWriteLaa            , NULL },  // 27:cBufferOpTcgWriteLaa
    {(BufferMsgHandler_t)PlmtCtrl_PushBlockFree        , NULL },  // 22:cBufferOpSanitizeToFree
#endif
};
COMPILE_ASSERT(sizeof(gBufferProcMsgFuncTable) == (sizeof(BufferMsgFucTbl_t) * cBufferOpCount), "gBufferProcMsgFuncTable size ERROR");

const BufferReqDoneHandler_t gBufferReqDoneFT[BUFF2BE_TYPE_COUNT] =
{
    PlmtCtrl_ProcWriteCmplt,            // BUFF2BE_WRITE
    PlmtCtrl_EraseReqDone,              // BUFF2BE_ERASE
    #if (PLP_SERVICE_TEST)
    PlmtCtrl_ProcPlpWriteCmplt,         // BUFF2BE_PLP
    PlmtCtrl_ProcSporCmplt,             // BUFF2BE_SPOR_W
    PlmtCtrl_ProcSporCmplt,             // BUFF2BE_SPOR_R
    PlmtCtrl_ProcSporCmplt,             // BUFF2BE_SLOG_R
    #endif
    GC_ProcReadCmplt,                   // BUFF2BE_GCREAD
    GC_ProcWriteCmplt,                  // BUFF2BE_GCWRITE
    P2L_ReqDone_Write,                  // BUFF2BE_P2LWRITE
    P2L_ReqDone_Read,                   // BUFF2BE_P2LREAD
    #if(RMW_ENABLE == TRUE)
    RMWrite_ProcReadCmplt,              // BUFF2BE_RMWREAD
    #endif
    #if(AUXREAD_ENABLE == TRUE)
    P2L_ReqDone_AUXRead,                // BUFF2BE_GCAUXREAD
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    PlmtCtrl_ProcParityCmplt,           // BUFF2BE_PARITYWRITE
    PlmtCtrl_ProcReqDoneXor,            // BUFF2BE_RAIDXOR
    PlmtCtrl_ProcReqDoneDataOut,        // BUFF2BE_RAIDDATAOUT
    #endif

    #if CO_SUPPORT_SANITIZE
    Buffer_SanitizeJobCmplt,            // BUFF2BE_SANITIZE
    #endif
};
COMPILE_ASSERT(sizeof(gBufferReqDoneFT) == (sizeof(BufferReqDoneHandler_t) * BUFF2BE_TYPE_COUNT), "gBufferReqDoneFT size ERROR");

const BufferReqDoneHandler_t gBufferReqErrorFT[BUFF2BE_TYPE_COUNT] =
{
    PlmtCtrl_ProcWriteError,            // BUFF2BE_WRITE
    PlmtCtrl_EraseReqError,             // BUFF2BE_ERASE
    #if (PLP_SERVICE_TEST)
    PlmtCtrl_ProcPlpWriteCmplt,         // BUFF2BE_PLP
    PlmtCtrl_ProcSporCmplt,             // BUFF2BE_SPOR_W
    PlmtCtrl_ProcSporError,             // BUFF2BE_SPOR_R
    PlmtCtrl_ProcSporCmplt,             // BUFF2BE_SLOG_R
    #endif
    GC_ProcReadError,                   // BUFF2BE_GCREAD
    GC_ProcWriteError,                  // BUFF2BE_GCWRITE
    P2L_ReqError_Write,                 // BUFF2BE_P2LWRITE
    P2L_ReqError_Read,                  // BUFF2BE_P2LREAD
    #if(RMW_ENABLE == TRUE)
    RMWrite_ProcReadReqError,           // BUFF2BE_RMWREAD
    #endif
    #if(AUXREAD_ENABLE == TRUE)
    P2L_ReqError_AUXRead,               // BUFF2BE_GCAUXREAD
    #endif

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    PlmtCtrl_ProcParityError,           // BUFF2BE_PARITYWRITE
    PlmtCtrl_ProcReqErrXor,             // BUFF2BE_RAIDXOR
    PlmtCtrl_ProcReqErrDataOut,         // BUFF2BE_RAIDDATAOUT
    #endif

    #if CO_SUPPORT_SANITIZE
    Buffer_SanitizeJobCmplt,            // BUFF2BE_SANITIZE
    #endif
};
COMPILE_ASSERT(sizeof(gBufferReqErrorFT) == (sizeof(BufferReqDoneHandler_t) * BUFF2BE_TYPE_COUNT), "gBufferReqErrorFT size ERROR");

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern Paa_t*   gFioPaaBuf;
extern NvmeDatmErrorMsg_t *gNvmeErrorCode;

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
// extern tBMSG_CMD_STATUS FTL_FlushAccessTable(uint32_t flushType , Paa_t* readPaa ,uint8_t opCode);
// extern tBMSG_CMD_STATUS FTL_PorHandleTable(uint8_t opCode);

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

DRAM_CODE static tBMSG_CMD_STATUS BufferMsg_NotSupport(BufferMsg_t* pMsg)
{
    Debug_Log(cLogMediaBuffer, cLogInfo, ("Buffer Not Support OP|%d\n", pMsg->hdr.b.opCode));
    ASSERT(FALSE);
    return BMSG_CMD_COMPLETE;
}

DRAM_CODE static void BufferReqDone_NotSupport(FioReq_t* pReq)
{
    Debug_Log(cLogMediaBuffer, cLogInfo, ("Buffer ReqDone Not Support OP|%d\n", pReq->sq.css));
    ASSERT(FALSE);
}

DRAM_CODE static void Buffer_ReqDone_Exception(FioReq_t* pReq)
{
    Debug_Log(cLogMediaBuffer, cLogInfo, ("LUT excetion req CSS|%d\n", pReq->sq.css));
    ASSERT(FALSE);
}

DRAM_CODE static void Buffer_ReqError_Exception(FioReq_t* pReq)
{
    Debug_Log(cLogMediaBuffer, cLogInfo, ("LUT Request Error excetion req CSS|%d\n", pReq->sq.css));
    ASSERT(FALSE);
}

IDS_CODE static tBMSG_CMD_STATUS Buffer_ShutDown(LutAdminCmdMsg_t* pMsg)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_POSTPONE;

	#if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogShutDownBuffStage_t traceLogShutDownBuffStage   = {0};
	#endif

    if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone) == 0) return cmdStatus;

#if (SPOR_TEST == TRUE)
    pMsg->xferEntry.lut.skipDone = TRUE;
    IpcAdminCmdEntry_t* pEntry = NULL;

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcAdminCmdEntry_t))) != NULL)
    {
        // pMsg->xferEntry.opCode = cLutOpShutDown;
        Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) pMsg);
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);

        cmdStatus = BMSG_CMD_COMPLETE;
        gShutdownInfo.timer = HalTimer_GetElapsedTimeMsec(gLastTickBuf);

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD ST|%d\n", pMsg->sts.shutdown.stage ));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD finish Time|%d\n", gShutdownInfo.timer));

        MEM_CLR(&gShutdownInfo, sizeof(ShutdownInfo_t));
        gShutdownInfo.oldPu = WORD_MASK;

        pMsg->sts.shutdown.stage    = 0;
        pMsg->sts.shutdown.stream = 0;
        pMsg->sts.shutdown.puId     = 0;
        pMsg->sts.shutdown.count    = 0;
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcAdminCmdEntry_t));
    }
    return cmdStatus;
#else
    if (pMsg->sts.shutdown.setTher == FALSE)
    {
        gLastTickBuf = HalTimer_ReadGlobalTimerTick();
        gLastTickBufAll = HalTimer_ReadGlobalTimerTick();
        // gShutdownInfo.timer = HalTimer_GetElapsedTimeMsec(gLastTickBuf);
        gShutdownInfo.shutDownTag = TRUE;
        smShutDownTag             = TRUE;
        smNormalSDCplt            = FALSE;

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("\n[BUFF] SD start ..\n"));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD smTrimTag|%x SD event:%d\n", smTrimTag, gShutDownEvent));


        //Tracelog 1
        #if (BUF_TRACELOG_ENABLE == TRUE)
        TraceLogShutDownBuffHead_t  traceLogShutDownBuffHead = {0};
        traceLogShutDownBuffHead.smTrimTag         = smTrimTag;
        traceLogShutDownBuffHead.shutDownEvent     = gShutDownEvent;
        TRACELOG_RECORD_INFO(cTrShutdownHead, &traceLogShutDownBuffHead, sizeof(TraceLogShutDownBuffHead_t));
        #endif

        SharedVarApi_ThermalThrottlingDisable(TRUE);
        pMsg->sts.shutdown.setTher = TRUE;
        gShutDownEvent = TRUE;
    }

    if ((HalTimer_GetElapsedTimeMsec(gLastTickBuf) >= 7000) && (pMsg->sts.shutdown.waitTag == FALSE)) //over 7s
    {
        if (pMsg->sts.shutdown.stage == cShutDownStage_Gc)
        {
            GC_DumpInfo(GC_DUMP_SHUTDOWN_STATUS, 0, 0, GC_DUMP_LEVEL_ALL);
            GC_DumpInfo(GC_DUMP_BUF, 0, 0, GC_DUMP_LEVEL_ALL);
            GC_DumpInfo(GC_DUMP_RW, 0, 0, GC_DUMP_LEVEL_ALL);
        }
        else
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Shutdown MsgC|%d gTaaCnt|%d UpdateVac|%d Wait|%d over 9s\n",
                gBufferMsgInfo.msgCnt[BMSG_POOL_FREE], gTaaCnt, gBufferCount[cBuffUpdateVac], pMsg->sts.shutdown.waitmsg));

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF]  reqCnt|%d FIO_MAX_REQ_NUM|%d acrUpdCnt|%d \n",
                gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE], FIO_MAX_REQ_NUM, gGcActInfo.acrUpdCnt));

            //Tracelog 2
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogShutDownBuffError_t traceLogShutDownBuffError = {0};
            traceLogShutDownBuffError.msgCntFree = gBufferMsgInfo.msgCnt[BMSG_POOL_FREE];
            traceLogShutDownBuffError.taaCnt     = gTaaCnt;
            traceLogShutDownBuffError.countVac   = gBufferCount[cBuffUpdateVac];
            traceLogShutDownBuffError.waitmsg    = pMsg->sts.shutdown.waitmsg;
            traceLogShutDownBuffError.reqCntFree = gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE];
            traceLogShutDownBuffError.fioMaxNum  = FIO_MAX_REQ_NUM;
            traceLogShutDownBuffError.acrUpdCnt  = gGcActInfo.acrUpdCnt;
            TRACELOG_RECORD_INFO(cTrShutdownError, &traceLogShutDownBuffError, sizeof(TraceLogShutDownBuffError_t));
            #endif

            BufferMsg_DumpInfo(0);
            // BufferMsg_DumpInfo(0xA);
        }

        FIO_DumpReqInfo(0);

        //-----------------------------------------------------------------------//
        pMsg->sts.shutdown.waitmsg = 0;
        pMsg->sts.shutdown.waitTag = TRUE;

        gShutDownDump   = TRUE;
    }

    if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] < (BUFMSG_CNT - 1))
    {
        if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] == (BUFMSG_CNT - 2))
        {
            if (gBufSanitizeMgr.acitve)
            {
                gBufSanitizeMgr.forceStop = TRUE;
            }
            else
            {
                return cmdStatus;
            }
        }
        else
        {
            return cmdStatus;
        }
    }

    switch(pMsg->sts.shutdown.stage)
    {
        case cShutDownStage_Start:
        {
            uint8_t skipHost;
            FirmwareConfig_t *pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
            InitBootMode_t bootMode = pFwCfg->bootMode;
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogShutDownBuffHead_t  traceLogShutDownBuffHead = {0};
            #endif

            if ((gShutDownType == cShutDownTypeSpor) || (gFakePlpEvent))
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Boot Mode = %1d SDT|%d FPlp|%d, Not skip\n", bootMode, gShutDownType, gFakePlpEvent));
                skipHost = FALSE;

                //Tracelog 3
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffHead.bootMode       = bootMode;
                traceLogShutDownBuffHead.shutDownType   = gShutDownType;
                traceLogShutDownBuffHead.fakePlpEvent   = gFakePlpEvent;
                TRACELOG_RECORD_INFO(cTrShutdownHead, &traceLogShutDownBuffHead, sizeof(TraceLogShutDownBuffHead_t));
                #endif
            }
            else
            {
                skipHost = PlmtCtrl_ShutDownSkip(HOST_STREAM_ID_START);
            }

            if (skipHost == TRUE) // smTrimTag
            {
                gShutDownSkip = TRUE;
            }
            else
            {
                gShutDownSkip = FALSE;
            }

            gForceStopGc = FALSE;       // for shutdown reset case
            pMsg->sts.shutdown.stage = cShutDownStage_Gc;

            gGcStateInfo.forceStopGc = (gShutDownSkip)? TRUE : FALSE;
            PlmtCtrl_CheckGcTrigger();

            if (gGcStateInfo.forceStopGc)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD GC PU|%3x bypass\n", SRU_PU_ID));

                //Tracelog 4
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffHead.sruPuId = SRU_PU_ID;
                TRACELOG_RECORD_INFO(cTrShutdownHead, &traceLogShutDownBuffHead, sizeof(TraceLogShutDownBuffHead_t));
                #endif
            }

            #if (TEST_GCW_FAIL_AT_SHUTDOWN)
            gGcForceFailPu = RANDOM((MAX_DIE_NUM + 1));

            if ((gGcForceFailPu < (gNfInfo.numDie / 4)))
            {
                gGcForceFailPu = SRU_PU_ID;
            }

            Debug_Log(cLogGc, cLogInfo, ("[GC  ] Test PU|%3x\n", gGcForceFailPu));
            #endif

            pMsg->sts.shutdown.waitTag = FALSE;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] BSkip|%1d LSkip|%1d Skip|%1d\n", skipHost, pMsg->xferEntry.lut.skipDone, gShutDownSkip));
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD STAGE|%d\n", pMsg->sts.shutdown.stage ));
            gLastTickBuf = HalTimer_ReadGlobalTimerTick();


            //Tracelog 5
            #if (BUF_TRACELOG_ENABLE == TRUE)
            traceLogShutDownBuffHead.skipBuff      = skipHost;
            traceLogShutDownBuffHead.skipLut       = pMsg->xferEntry.lut.skipDone;
            traceLogShutDownBuffHead.shutDownSkip  = gShutDownSkip;
            TRACELOG_RECORD_INFO(cTrShutdownHead, &traceLogShutDownBuffHead, sizeof(TraceLogShutDownBuffHead_t));
            #endif

            break;
        }
        case cShutDownStage_Gc:
        {
            if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) break;
            #if (ENABLE_GC == TRUE)
            if (GC_ProcShutDownOrProgError(TRUE, TRUE) == TRUE)
            {
                gShutdownInfo.status        = SHUTDOWN_HOST;

                pMsg->xferEntry.lut.skipDone = ((gShutDownSkip == TRUE) && (PlmtCtrl_ShutDownSkip(GC_STREAM_ID) == TRUE))? TRUE : FALSE;
                pMsg->sts.shutdown.stage    = (pMsg->xferEntry.lut.skipDone)? cShutDownStage_FioWaitDone : cShutDownStage_Flush;
                pMsg->sts.shutdown.waitTag  = FALSE;

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD GC Done|%d ms\n", (uint32_t)HalTimer_GetElapsedTimeMsec(gLastTickBuf)));
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD STAGE|%d\n", pMsg->sts.shutdown.stage ));


                //Tracelog 6
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffStage.gcDoneTime = (uint32_t)HalTimer_GetElapsedTimeMsec(gLastTickBuf);
                traceLogShutDownBuffStage.stage      = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownStage, &traceLogShutDownBuffStage, sizeof(TraceLogShutDownBuffStage_t));
                #endif


                gLastTickBuf                = HalTimer_ReadGlobalTimerTick();
                gShutDownDump               = FALSE;
                #if (TEST_GCW_FAIL_AT_SHUTDOWN)
                gGcForceFailPu              = WORD_MASK;
                #endif
            }
            #else
            pMsg->sts.shutdown.stage++;
            #endif

            break;
        }
        case cShutDownStage_Flush:
        {
            if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) break;
            if (PlmtCtrl_ShutDownFlush(pMsg, TRUE) == BMSG_CMD_COMPLETE)
            {
                pMsg->sts.shutdown.stage++;
                pMsg->sts.shutdown.waitTag  = FALSE;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD STAGE|%d\n", pMsg->sts.shutdown.stage ));

                //Tracelog 7
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffStage.stage = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownStage, &traceLogShutDownBuffStage, sizeof(TraceLogShutDownBuffStage_t));
                #endif

                gLastTickBuf = HalTimer_ReadGlobalTimerTick();
            }
            break;
        }
        case cShutDownStage_FioWaitDone:
        {
            if( (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM) && (gGcActInfo.acrUpdCnt == 0))
            {
                if (gEraseMgr.eraseDoneCnt != MAX_ERASE_DONE_CNT) break;

                if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
                {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] WAIT TAA\n"));
                    break;
                }

                pMsg->sts.shutdown.stage++;
                pMsg->sts.shutdown.waitTag  = FALSE;
                gLastTickBuf = HalTimer_ReadGlobalTimerTick();
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] SD STAGE|%d FIO all Done\n", pMsg->sts.shutdown.stage ));

                //Tracelog 8
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffStage.stage = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownStage, &traceLogShutDownBuffStage, sizeof(TraceLogShutDownBuffStage_t));
                #endif
            }
            break;
        }
        case cShutDownStage_End2Lut:
        {
            IpcAdminCmdEntry_t* pEntry = NULL;

            if (gBufferCount[cBuffUpdateVac])
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] WAIT dec vac\n"));
                break;
            }

            while (gBufferCount[cBuffReleaseSRU])
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Wait Release..\n"));
                PlmtCtrl_ProcReleaseSru();
            }

            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcAdminCmdEntry_t))) != NULL)
            {
                // pMsg->xferEntry.opCode = cLutOpShutDown;
                Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) pMsg);
                BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);

                cmdStatus = BMSG_CMD_COMPLETE;
                gShutdownInfo.timer = HalTimer_GetElapsedTimeMsec(gLastTickBufAll);

                PlmtCtrl_DumpPlmtMgr(0,TRUE);

                // uint32_t param[5] = {};
                // RU_DumpManager(&param[0]);

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Shutdown Done endTime|%d\n", gShutdownInfo.timer));

                //Tracelog 8
                #if (BUF_TRACELOG_ENABLE == TRUE)
                traceLogShutDownBuffStage.bufShutTime   = gShutdownInfo.timer;
                traceLogShutDownBuffStage.stage         = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownStage, &traceLogShutDownBuffStage, sizeof(TraceLogShutDownBuffStage_t));
                #endif

                // shutdown reset;
                MEM_CLR(&gShutdownInfo, sizeof(ShutdownInfo_t));
                gShutdownInfo.oldPu = WORD_MASK;

                pMsg->sts.shutdown.stage    = 0;
                pMsg->sts.shutdown.stream   = 0;
                pMsg->sts.shutdown.puId     = 0;
                pMsg->sts.shutdown.count    = 0;
                pMsg->sts.shutdown.waitmsg  = 0;
                pMsg->sts.shutdown.waitTag  = FALSE;

                // gForceStopGc                = FALSE;
                gShutdownInfo.sdRelBlk      = TRUE;
                gGcActInfo.sdDoneCnt        = 0;
                gCheck1sCnt                 = 0;
                gShutDownDump               = FALSE;
                gShutDownEvent              = FALSE;
                gShutDownSkip               = FALSE;
                gFakePlpEvent               = FALSE;
                gShutDownType               = FALSE;
                gGcNPDDummy[HOST_STREAM_ID_4K] = gGcNPDDummy[HOST_STREAM_ID_4K8] = gGcNPDDummy[HOST_STREAM_ID_4K64] = FALSE;
                gGcNPDDummy[GC_STREAM_ID]   = FALSE;

                SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw = (gBufferNandBytesWritten & SMART_ADD_MASK);
                SYSINFO->d.LogInfo.d.LogSmartAdd.gcCnt                = gGcSmartCnt;
                MEM_COPY(SYSINFO->d.LogInfo.d.LogSmartAdd.wearLevelingCount_raw, &gGcWllSmartInfo, sizeof(GcWearLevelingSmartInfo_t));

                HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcAdminCmdEntry_t));
            }
            break;
        }
        default:
            Debug_Log(cLogMediaFtlLut, cLogError, ("Buffer_ShutDown Undefined stage|%d\n", pMsg->sts.shutdown.stage));
            break;
    }
    return cmdStatus;
#endif
}

DRAM_CODE void Buffer_VucValidCnt(uint32_t* startAdr, uint32_t headTag)
{
    // sudo nvme admin-passthru /dev/nvme0 --opcode=0xfe --data-len=512 --cdw10=128 --cdw12=0x0116 --cdw13=0x0 --cdw14=0x1 --cdw15=0x4356544c -r

    if (headTag == 0x01) // head form
    {
        uint32_t maxValCnt = 0;
        uint32_t totalValCnt = 0;
        uint32_t minValCnt = DWORD_MASK;
        for (uint32_t sru = SI_SLC_RU_PER_PU; sru < MAX_RU_CNT_PER_PU; sru++)
        {
            if ((SRU_NODE_ST(sru) >= RU_STATE_CLOSE) && (SRU_NODE_ST(sru) < RU_STATE_DEFECT))
            {
                if (gSRUVac[sru] > maxValCnt)
                {
                    maxValCnt = gSRUVac[sru];
                }
                if (gSRUVac[sru] < minValCnt)
                {
                    minValCnt = gSRUVac[sru];
                }
                totalValCnt += gSRUVac[sru];
            }
        }
        startAdr[0] = (0x42544356); // 'VCTB'
        startAdr[4] = maxValCnt;
        startAdr[5] = (totalValCnt / (MAX_RU_CNT_PER_PU - SI_SLC_RU_PER_PU));
        startAdr[6] = minValCnt;
    }
    else if (headTag == 0x00) // payload form
    {
        for (uint32_t sru = SI_SLC_RU_PER_PU; sru < MAX_RU_CNT_PER_PU; sru++)
        {
            startAdr[sru - SI_SLC_RU_PER_PU] = gSRUVac[sru];
        }
    }
}

DRAM_CODE void Buffer_VucEraseCnt(uint32_t* startAdr)
{
    // sudo nvme admin-passthru /dev/nvme0 --opcode=0xfe --data-len=512 --cdw10=128 --cdw12=0x0016 --cdw13=0x0 --cdw14=0x1 --cdw15=0x4356544c -r

    uint32_t maxEc = 0;
    uint32_t totalEc = 0;
    uint32_t minEc = DWORD_MASK;
    for (uint32_t sru = SI_SLC_RU_PER_PU; sru < MAX_RU_CNT_PER_PU; sru++)
    {
        if(RU_STATE_LEAK == SRU_NODE_ST(sru) || RU_STATE_DEFECT == SRU_NODE_ST(sru)) continue;

        if (SRU_NODE_EC(sru) > maxEc)
        {
            maxEc = SRU_NODE_EC(sru);
        }
        if (SRU_NODE_EC(sru) < minEc)
        {
            minEc = SRU_NODE_EC(sru);
        }
        totalEc += SRU_NODE_EC(sru);
    }

    startAdr[0] = (0x42544345); // 'ECTB'
    startAdr[4] = maxEc;
    startAdr[5] = (totalEc / (MAX_RU_CNT_PER_PU - SI_SLC_RU_PER_PU));
    startAdr[6] = minEc;

    D_PRINTF("[VUC]avg %d max %d min %d total ecCnt|%d TLC ruCnt |%d\n"
    ,startAdr[5], maxEc , minEc , totalEc ,(MAX_RU_CNT_PER_PU - SI_SLC_RU_PER_PU) );

}

DRAM_CODE void Buffer_VucGlist(uint32_t* startAdr, uint32_t headTag)
{
    // sudo nvme admin-passthru /dev/nvme0 --opcode=0xfe --data-len=512 --cdw10=128 --cdw12=0x0216 --cdw13=0x0 --cdw14=0x1 --cdw15=0x4356544c -r

    if (headTag == 0x01) // head form
    {
        BadBlockHead_t badBlockInfo;
        MEM_CLR(&badBlockInfo, sizeof(badBlockInfo));

        for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
        {
            switch (gBadBlock[idx].errorType)
            {
                case cEraseError:
                    badBlockInfo.eraseFailCnt++;
                    break;
                case cProgramError:
                    badBlockInfo.progFailCnt++;
                    break;
                case cReadError:
                    badBlockInfo.readFailCnt++;
                    break;
                default:
                    break;
            }
        }

        startAdr[0] = (0x42544c47); // 'GLTB'
        startAdr[4] = badBlockInfo.eraseFailCnt;
        startAdr[5] = badBlockInfo.progFailCnt;
        startAdr[6] = badBlockInfo.readFailCnt;
    }
    else if (headTag == 0x00) // payload form
    {
        // PlmtCtrl_SetBadBlock(2, 40, 1, 90); // (uint8_t type, uint16_t pu, uint8_t plane, uint16_t block);
        MEM_COPY(startAdr, gBadBlock, BAD_BLOCK_CNT);
    }
}

DRAM_CODE static tBMSG_CMD_STATUS Buffer_VUC(IpcAdminCmdEntry_t* pMsg)
{
    void* pEntry = NULL;
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_POSTPONE;
    uint32_t* bufferAddr = (uint32_t*)(pMsg->internal.msg[2]);
    uint32_t headTag = pMsg->internal.msg[1];

    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BUFF] Buffer_Vuc: msg[2]|%x bufferAddr|%x msg[1]|%x\n",
        pMsg->internal.msg[2], bufferAddr, pMsg->internal.msg[1]));

    if (pMsg->internal.msg[0] == 0x00) // case VSC_TB_READ_ERASE_CNT
    {
        Buffer_VucEraseCnt(bufferAddr);
    }
    else if (pMsg->internal.msg[0] == 0x02) // case VSC_TB_READ_GLIST
    {
        Buffer_VucGlist(bufferAddr, headTag);
    }
    else if (pMsg->internal.msg[0] == 0x01) // case VSC_TB_READ_GLIST
    {
        Buffer_VucValidCnt(bufferAddr, headTag);
    }

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        MEM_COPY(pEntry, pMsg, sizeof(IpcAdminStatusEntry_t));
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));
        cmdStatus = BMSG_CMD_COMPLETE;
    }
    return cmdStatus;
}

#if (1)
DRAM_CODE static tBMSG_CMD_STATUS Buffer_Telemetry(IpcAdminCmdEntry_t* pVendorUniqueCmd)
{
    // IpcAdminStatusEntry_t IpcAdminMsg= {0};
    // BadBlockMgr_t* pSrsBuffer   = (BadBlockMgr_t*)pVendorUniqueCmd->internal.buffer;
    // uint32_t numDword           = pVendorUniqueCmd->internal.size;
    // uint32_t result, idx = 0;
    // uint16_t block, pu, miniSru = 0xFFFF;
    // uint8_t reqSubOpc           = pVendorUniqueCmd->internal.reqSubOpc;
    // uint8_t type, ch, ce, lun, plane;

    // Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Buf Vuc] hostCmdId|%d reqSubOpc|%d numDword|%d\n",
    //     pVendorUniqueCmd->hostCmdId, reqSubOpc, numDword));

    // // check gc stop
    // gGcStateInfo.forceStopGc = TRUE;

    // if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) ||
    // (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] != (BUFMSG_CNT - 1)) ||
    // (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT))
    // {
    //     BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pVendorUniqueCmd);
    //     return BMSG_CMD_COMPLETE;
    // }

    // if (HalIpcc_PeekProducerQueueEntry(gBufferIpccCqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    // {
    //     IpcAdminMsg.opcode     = pVendorUniqueCmd->opCode;
    //     IpcAdminMsg.hostCmdId  = pVendorUniqueCmd->hostCmdId;

    //     if (reqSubOpc == HOST2BUFF_SETBADBLOCK)
    //     {
    //         for (idx = 0; idx < numDword; idx++)
    //         {
    //             ch     = pSrsBuffer[idx].ch;
    //             ce     = pSrsBuffer[idx].ce;
    //             lun    = pSrsBuffer[idx].lun;
    //             pu     = LEH_TO_DIE(lun, ce, ch);
    //             block  = pSrsBuffer[idx].block;
    //             type   = pSrsBuffer[idx].errorType;
    //             plane  = pSrsBuffer[idx].plane;
    //             if ((PU_RU_NODE_BAD(pu, block) == FALSE) && (PU_RU_NODE_ST(pu, block) != RU_STATE_DEFECT))
    //             {
    //                 PU_RU_NODE_BAD(pu, block) = TRUE;
    //                 PlmtCtrl_SetBadBlock(type, pu, plane, block);
    //                 PU_RU_NODE_ST(pu,block) = RU_STATE_DEFECT;
    //             }
    //             else
    //             {
    //                 Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Buf Vuc] already bad block: pu|%d block|%d status|%d\n",
    //                     pu, block, PU_RU_NODE_ST(pu, block)));
    //             }
    //         }
    //     }

    //     result = BufferCore_SendReqMsg(cBufferAd_SqCpl, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));
    //     if(result != cEcNoError)
    //     {
    //         ASSERT(0);
    //     }
    //     BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pVendorUniqueCmd);
    // }
    // else
    // {
    //     BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t*)pVendorUniqueCmd);
    // }
    BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pVendorUniqueCmd);

    return BMSG_CMD_COMPLETE;
}
#endif

// DRAM_CODE static tBMSG_CMD_STATUS Buffer_TelemetryCtrl(IpcAdminCmdEntry_t* pMsg)
// {
//     void* pEntry = NULL;
//     tBMSG_CMD_STATUS cmdStatus   = BMSG_CMD_POSTPONE;
//     IpcAdminStatusEntry_t MsgTelemetry2Admin = {0};
//     #if (DEBUGDUMP_ENABLE)
//         DebugDumpRecord_FillMiniDumpBody(0, 0, pMsg->internal.teleBufferAdr);
//     #endif

//     MsgTelemetry2Admin.pCallBack  = pMsg->pCallBack;
//     MsgTelemetry2Admin.tel_Bitmap = Buff_CtrlBitmap;
//     MsgTelemetry2Admin.hostCmdId  = pMsg->hostCmdId;

//     if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
//     {
//         MEM_COPY(pEntry, &MsgTelemetry2Admin, sizeof(IpcAdminStatusEntry_t));

//         BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
//         HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));
//         cmdStatus = BMSG_CMD_COMPLETE;
//     }
//     return cmdStatus;
// }
uint32_t printTime = 0;
uint32_t rstStep0CheckTime = 0;
static tBMSG_CMD_STATUS Buffer_ResetPendingMsgCheck(BufferReset_t *pMsg)
{
     
    for (uint32_t pool = BMSG_POOL_WAIT_PROC; pool <= BMSG_POOL_WAIT_L2P_UPDATE; pool++)
    {
        uint32_t count = gBufferMsgInfo.msgCnt[pool];
        MsgRW_t *pTemp = (MsgRW_t *)gBufferMsgInfo.head[pool];
        for (uint32_t idx = 0; idx < count; idx++)
        {
            uint32_t cid = pTemp->xferEntry.hostCmdId;
            if ((pTemp->xferEntry.opCode <= cBufferOpWunc) &&
                (pMsg->fid == GET_IO_FID_FROM_INDEX(cid)) &&
                ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(cid))))
            {
                if(printTime % 200 == 0)
                {
                    D_PRINTF("[RST] Pending msg!! P|%d C|%d Msg[%d]|%x OP|%d FID|%d.%d CID|%d QID|%d, %d\n", pool, count,
                    GET_MSG_IDX_FROM_PTR(pTemp), pTemp, pTemp->xferEntry.opCode, pMsg->fid, GET_IO_FID_FROM_INDEX(cid), cid, GET_IO_SQID_FROM_INDEX(cid), pMsg->qid);

                    Debug_Log(cLogCommon, cLogInfo, ("[BRST] FREE|%d WP|%d.WL2P|%d.WIPCC|%d.WAB|%d\n",
                    gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT]));
                }
                return BMSG_CMD_HALT;
                //stepDone = FALSE;

            }
            pTemp = pTemp->next;
        }
    }
    return BMSG_CMD_COMPLETE;
}
static tBMSG_CMD_STATUS Buffer_Reset(BufferReset_t *pMsg)
{
    void* pEntry = NULL;
    uint32_t RstStep = 0, count;
    uint8_t  stepDone = TRUE;
    static bool dump = TRUE;

    switch (pMsg->rstStep)
    {
        case cBuffRstStepInit:
            pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
            Debug_Log(cLogCommon, cLogInfo, ("[RST] step 0 FID|%d  QID|%d\n" ,pMsg->fid , pMsg->qid));
            break;
        case cBuffRstStepChkMsg:
            // Release pending Message
            count = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC];
            if (count)
            {
                for (uint32_t idx = 0; idx < count; idx++)
                {
                    MsgRW_t *pTemp = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
                    uint32_t cid = pTemp->xferEntry.hostCmdId;
                    if ((pTemp->xferEntry.opCode <= cBufferOpWunc) &&
                        ((pMsg->fid == BYTE_MASK) || (pMsg->fid == GET_IO_FID_FROM_INDEX(cid))) &&
                        ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(cid))) &&
                        (pTemp->wr.srvdLaaCnt == 0))
                    {
                        Debug_Log(cLogCommon, cLogInfo, ("Abort [%3d] OP[%d] wdrCnt|%d NB|%2d LAA|%x SO|%d EO|%d Cmdid:%3d WX|%d\n",
                                    GET_MSG_IDX_FROM_PTR(pTemp),
                                    pTemp->xferEntry.opCode,
                                    pTemp->wr.wdrCnt,
                                    pTemp->xferEntry.nb,
                                    pTemp->xferEntry.laa,
                                    pTemp->xferEntry.ioWt.sLaaofst,
                                    pTemp->xferEntry.ioWt.eLaaofst,
                                    pTemp->xferEntry.hostCmdId,
                                    pTemp->xferEntry.ioWt.wXferWait));
                        pTemp->xferEntry.opCode = cLutOpSendCq;
                        pTemp->error = cEcNvmeFuncReset;
                        BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t *)pTemp);
                    }
                    else
                    {
                        if (pTemp->xferEntry.opCode != cBufferOpReset)
                        {
                            if(++printTime % 200 == 0 || pTemp->xferEntry.opCode > cBufferOpWunc)
                            {
                                Debug_Log(cLogCommon, cLogInfo, ("[%3d] OP[%d] wdrCnt|%d NB|%2d LAA|%x SO|%d EO|%d Cmdid:%3d WX|%d %d #%d.%d\n",
                                    GET_MSG_IDX_FROM_PTR(pTemp),
                                    pTemp->xferEntry.opCode,
                                    pTemp->wr.wdrCnt,
                                    pTemp->xferEntry.nb,
                                    pTemp->xferEntry.laa,
                                    pTemp->xferEntry.ioWt.sLaaofst,
                                    pTemp->xferEntry.ioWt.eLaaofst,
                                    pTemp->xferEntry.hostCmdId,
                                    pTemp->xferEntry.ioWt.wXferWait,
                                    pTemp->wr.srvdLaaCnt,
                                    GET_IO_FID_FROM_INDEX(cid),
                                    GET_IO_SQID_FROM_INDEX(cid)
                                    ));
                            }

                        }
                        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pTemp);
                    }
                }
            }

            if ((gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT] || gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC]) && (dump))
            {
                Debug_Log(cLogCommon, cLogInfo, ("[BRST] FREE|%d WP|%d.WL2P|%d.WIPCC|%d.WAB|%d\n",
                    gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
                    gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT]));

                dump = FALSE;
            }

            // for (uint32_t pool = BMSG_POOL_WAIT_PROC; pool <= BMSG_POOL_WAIT_L2P_UPDATE; pool++)
            // {
            //     count = gBufferMsgInfo.msgCnt[pool];
            //     MsgRW_t *pTemp = (MsgRW_t *)gBufferMsgInfo.head[pool];
            //     for (uint32_t idx = 0; idx < count; idx++)
            //     {
            //         uint32_t cid = pTemp->xferEntry.hostCmdId;
            //         if ((pTemp->xferEntry.opCode <= cBufferOpWunc) &&
            //             (pMsg->fid == GET_IO_FID_FROM_INDEX(cid)) &&
            //             ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(cid))))
            //         {
            //             if(printTime % 200 == 0)
            //             {
            //                 D_PRINTF("[RST] pending msg P|%d C|%d Msg[%d]|%x OP|%d FID|%d.%d CID|%d QID|%d, %d\n", pool, count,
            //                 GET_MSG_IDX_FROM_PTR(pTemp), pTemp, pTemp->xferEntry.opCode, pMsg->fid, GET_IO_FID_FROM_INDEX(cid), cid, GET_IO_SQID_FROM_INDEX(cid), pMsg->qid);

            //                 Debug_Log(cLogCommon, cLogInfo, ("[BRST] FREE|%d WP|%d.WL2P|%d.WIPCC|%d.WAB|%d\n",
            //                 gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
            //                 gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
            //                 gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
            //                 gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
            //                 gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT]));
            //             }
            //             stepDone = FALSE;
            //             break;
            //         }
            //         pTemp = pTemp->next;
            //     }
            // }
            // if (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] = BUFMSG_CNT)
            // {
            //     stepDone = FALSE;
            // }
            if(Buffer_ResetPendingMsgCheck(pMsg) != BMSG_CMD_COMPLETE)
            {
                stepDone = FALSE;
            }
            if(++rstStep0CheckTime >= 50000) //maybe lock in xfer
            {
                Debug_Log(cLogCommon, cLogInfo, ("[BRST] FREE|%d WP|%d.WL2P|%d.WIPCC|%d.WAB|%d\n",
                gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT]));
                D_PRINTF("[RST] wait proc done much Time maybe lock in Xfer go to xfer step\n");
                stepDone = TRUE;
                rstStep0CheckTime = 0;
            }
            if (stepDone)
            {
                pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
                dump = TRUE;
            }
            break;
        case cBuffRstStepChkRMW:
            // check RMW
            for (uint32_t idx = 0; idx < BUFMSG_CNT; idx++)
            {
                if (CHK_RMW_MGR_BMP(idx) != 0)
                {
                    stepDone = FALSE;
                }
            }
            break;
        case cBuffRstStepChkXfer:
        {
            for (uint32_t index = 0; index < NUMBER_OF_HW_IO_CMD; index++)
            {
                if ((gXferID2MsgID[index] != BMSG_INVALID_INDEX) &&
                    ((pMsg->fid == BYTE_MASK) || (pMsg->fid == GET_IO_FID_FROM_INDEX(index))) &&
                    ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(index))))
                {
                    if (HalTimer_GetElapsedTimeMsec(pMsg->rstTime) > 10000)
                    {
                        // MsgRW_t *pMsg = (MsgRW_t *)GET_MSG_PTR_FROM_IDX(gXferID2MsgID[index]);
                        Debug_Log(cLogCommon, cLogError, ("[RST] WrXfer TO|%d FWIA|%d\n", gBufferXferCnt, HalNvme_CheckFwiaSqEnable(cNvmeFwiaBufferFwllXferQueue)));
                        BufferMsg_DumpInfo(0xf);
                        ASSERT(0);
                    }
                    else
                    {
                        stepDone = FALSE;
                        break;
                    }
                    break;
                }
            }

            // NSSR
            if ((HalNvme_CheckFwiaSqEnable(cNvmeFwiaBufferFwllXferQueue) == FALSE) && (gBufferXferCnt != 0))
            {
                D_PRINTF("[Reset][BUFF][Xfer] FWIA EN|%d Xfer|%d\n", HalNvme_CheckFwiaSqEnable(cNvmeFwiaBufferFwllXferQueue), gBufferXferCnt);
                uint32_t fioMaxCnt = FIO_INTER_RSVD_CNT;

                // Start check Abort FWIA XferMessage
                uint32_t msbEnable = gFtlMsbEnable;
                for (uint32_t index = 0; index < gBufferXferCnt; index++)
                {
                    NvmeFwiaFwllXferEntry_t *pFwiaEntry = (NvmeFwiaFwllXferEntry_t*)HalNvme_FwiaAbortSqEntry(gFwiaBufferFwllSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));
                    uint32_t cmdidx = pFwiaEntry->dw1.cmdId;
                    if (gXferID2MsgID[cmdidx] != BMSG_INVALID_INDEX)
                    {
                        MsgRW_t *pXferMsg = (MsgRW_t *)GET_MSG_PTR_FROM_IDX(gXferID2MsgID[cmdidx]);
                        if (((pMsg->fid == BYTE_MASK) || (pMsg->fid == GET_IO_FID_FROM_INDEX(cmdidx))) &&
                            ((pMsg->qid == BYTE_MASK) || (pMsg->qid == GET_IO_SQID_FROM_INDEX(cmdidx))))
                        {
                            D_PRINTF("[Reset][BUFF][Xfer][%d] FWIA POP SQ cmd|%d\n", index, cmdidx, pMsg->fid, pMsg->qid, GET_IO_FID_FROM_INDEX(cmdidx), GET_IO_SQID_FROM_INDEX(cmdidx));
                        }
                        else
                        {
                            // SRIOV push wait re-fill fwia pool
                            D_PRINTF("[Reset][BUFF][Xfer][%d] CMD.%d,F.Q|%d.%d!=%d.%d Push Wait\n", index, cmdidx, GET_IO_FID_FROM_INDEX(cmdidx), GET_IO_SQID_FROM_INDEX(cmdidx), pMsg->fid, pMsg->qid);
                            gXferID2MsgID[cmdidx] = BMSG_INVALID_INDEX;
                            BufferMsg_PushTail(BMSG_POOL_WAIT_REXFER, (BufferMsg_t*)pXferMsg);
                            continue;
                        }

                        pXferMsg->xferEntry.ioWt.abortCMD = TRUE;
                        gXferID2MsgID[cmdidx] = BMSG_INVALID_INDEX;
                        if (pXferMsg->xferEntry.opCode != cBufferOpTrim)
                        {
                            uint32_t flushBmp = pXferMsg->wr.flushBmp, wdrCnt, rand4k = pXferMsg->xferEntry.rand4k;
                            // if (flushBmp) D_PRINTF("CID|%3d XferDDDD F.wdr.buf|%X.%d[%d][%d][%d][%d]\n", pMsg->xferEntry.hostCmdId, pMsg->wr.flushBmp, pMsg->wr.wdrCnt, pMsg->wr.bufIdx[0], pMsg->wr.bufIdx[1], pMsg->wr.bufIdx[2], pMsg->wr.bufIdx[3]);
                            uint32_t errFlag = ((gNvmeErrorCode[cmdidx].b.ERROR_CODE == 0x85) || (pXferMsg->xferEntry.ioWt.abortCMD)) ? TRUE : FALSE; // cDatmWeE2eDppAesErrors

                            if (rand4k)
                            {
                                uint32_t bufIdx = pXferMsg->wr.bufIdx[0];
                                gWrBufInfo[bufIdx].infRCnt--;
                                Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d D\n", bufIdx));
                            }
                            else
                            {
                                wdrCnt = pXferMsg->wr.wdrCnt;
                                for (uint8_t idx = 0; idx < wdrCnt; idx++)
                                {
                                    uint32_t bufIdx = pXferMsg->wr.bufIdx[idx];
                                    gWrBufInfo[bufIdx].infRCnt--;
                                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] DMAC Cmplt Buf|%3d \n", bufIdx));
                                }
                            }

                            while (flushBmp)
                            {
                                uint32_t idx = GET_FIRST_ACT_BIT_FROM_BMP(flushBmp);

                                uint32_t bufIdx = pXferMsg->wr.bufIdx[idx];

                                #if (WRITE_PERFORMANCE_MONITOR)
                                if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (fioMaxCnt))
                                    gWP9cnt++;
                                #endif

                                if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > (fioMaxCnt)) &&
                                    (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_FIO_JOB] == 0) &&
                                    (gWrBufInfo[bufIdx].infRCnt == 0))
                                {
                                    Pba_t *pba = NULL;
                                    uint32_t pu, stream = pXferMsg->xferEntry.ioWt.stream;

                                    pba = PBABUF(cmdidx, idx);
                                    pu = pba->puIdx;

                                    Buffer_ProcForceFlush(pba->paaL, pu, bufIdx, stream);
                                    SRU_NODE_AFTER_FORMAT(pba->paaL.ru) = TRUE;
                                    BIT_CLR(pXferMsg->wr.flushBmp, BIT(idx));
                                    pXferMsg->wr.bufIdx[idx] = BUF_NULL_START;
                                }
                                else
                                {
                                    D_PRINTF("[RESET] %d Wait Fio\n", cmdidx);
                                    break;
                                }
                                BIT_CLR(flushBmp, BIT(idx));
                            }

                            if(errFlag)
                            {
                                if (rand4k)
                                {
                                    wdrCnt = 1;
                                }
                                else
                                {
                                    wdrCnt = pXferMsg->wr.wdrCnt;
                                }
                                for(uint8_t wdrIndex = 0; wdrIndex < wdrCnt; wdrIndex++)
                                {
                                    Pba_t *pba = PBABUF(cmdidx, wdrIndex);
                                    SRU_NODE_AFTER_FORMAT(pba->paaL.ru) = TRUE;
                                }
                            }

                            #if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
                            if (pXferMsg->chunkInfo.multiChunk)
                            {
                            #if (BE_WRITE_DONE_EN == ENABLE)
                                TransferDataDoneHandleMultiChunk(cmdidx, pXferMsg, FALSE);
#else
                                TransferDataDoneHandleMultiChunk(cmdidx, pXferMsg, TRUE);
#endif
                            }
                            #endif

                            if (errFlag)
                            {
                                if (pXferMsg->wr.flushBmp)
                                {
                                    BufferMsg_PushTail(BMSG_POOL_WAIT_FIO_JOB, (BufferMsg_t *)pXferMsg);
                                    SET_MSG_STEP(pXferMsg, BMSG_STEP_WAIT_FIO);
                                }
                                else
                                {
                                    BufferMsg_PushTail(BMSG_POOL_WAIT_ABORT, (BufferMsg_t *)pXferMsg);
                                    SET_MSG_STEP(pXferMsg, BMSG_STEP_WAIT_SEND_CQ);
                                }
                            }
                            else
                            {
                                #if (RMW_ENABLE)
                                if (pXferMsg->wr.dmaCnt != 0)
                                {
                                    BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t *)pXferMsg);
                                }
                                else
                                #endif
                                {
                                    Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M|%d UPD\n", pXferMsg->xferEntry.hostCmdId));
                                    Buffer_L2pUpdateIpc(pXferMsg, msbEnable);
                                }
                            }

                            pXferMsg->xferEntry.ioWt.wXferWait = FALSE;
                        }
                        else
                        {
                            gCmdID2MsgID[cmdidx] = BMSG_INVALID_INDEX;

                            pXferMsg->xferEntry.opCode = cLutOpTrim;
                            pXferMsg->error = cEcError;
                            BufferTrimSendIpcc(pXferMsg);
                        }
                    }
                    else
                    {
                        D_PRINTF("ERR FWIA POP SQ cmd index %d invalid\n", cmdidx);
                        ASSERT(0);
                    }
                }
                HalNvme_FwiaAbortSqWritePointer(gFwiaBufferFwllSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t) * gBufferXferCnt);
                gBufferXferCnt = 0;
                stepDone = TRUE;
                uint32_t avaSizeCq = HalNvme_FwiaGetCqAvailableSize(gFwiaBufferFwllCqMgr);
                D_PRINTF("[Reset][BUFF][Xfer] FWIA CQ AVA|%d %s\n", avaSizeCq, (avaSizeCq == 0) ? "Pass": "Fail");
                
                // SRIOV re-fill xfer
                uint32_t wXferCnt = gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_REXFER];
                for (uint32_t index = 0; index < wXferCnt; index++)
                {
                    
                    MsgRW_t *pWriteMsg = (MsgRW_t *)BufferMsg_PopHead(BMSG_POOL_WAIT_REXFER);
                    gXferID2MsgID[pWriteMsg->xferEntry.hostCmdId] = GET_MSG_IDX_FROM_PTR(pWriteMsg);
                    pWriteMsg->flowCtrl = cXferFwll;

                #if (MULTI_CHUNK_ENABLE == TRUE)
                    if (pWriteMsg->xferEntry.totalNlb > ONE_CHUNK_WRITE_UNIT)
                        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, &pWriteMsg->chunkInfo);
                    else
                        TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
                #else
                    TransferOne(pWriteMsg, gFwiaBufferFwllSqMgr, NULL);
                #endif
                }
            }
            if(smBufferResetWaitMcod)
            {
                stepDone = FALSE;
            }
            if (stepDone)
            {
                pMsg->rstTime = HalTimer_ReadGlobalTimerTick();
            }
        }
        break;

        case cBuffRstStepCount:
            stepDone = FALSE;
        default:
            break;
    }
    if (stepDone)
    {
        Debug_Log(cLogCommon, cLogInfo, ("[BUFF][RST]============= Step|%d done! ================\n", pMsg->rstStep));
        pMsg->rstStep++;
    }
    if (pMsg->rstStep >= cBuffRstStepCount)
    {
        if(gBufferXferCnt != 0 || Buffer_ResetPendingMsgCheck(pMsg) != BMSG_CMD_COMPLETE)
        // gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC] > 0 ||
        // gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_DAMC] > 0 || 
        // gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE] > 0 ||
        // gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC] > 0
        // )
        {
            pMsg->rstStep = cBuffRstStepChkMsg;
            Debug_Log(cLogCommon, cLogInfo, ("[BRST] FIND FREE|%d.WP|%d.DMAC|%d/WL2P|%d.WIPCC|%d.WAB|%d.CPL#%d.%d#\n",
                gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_DAMC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT],
                pMsg->fid, pMsg->qid));
            Debug_Log(cLogCommon, cLogInfo, ("[BUFF][RST] Restart buffer reset flow %d %d\n", pMsg->rstStep , gBufferXferCnt));
        }
    }
    if (pMsg->rstStep >= cBuffRstStepCount)
    {
        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferHp_SqRstCpl], sizeof(MsgReset2Hp_t))) != NULL)
        {
            #if (SD_RESET_ENABLE) // GC reset;
            if (gShutdownInfo.sdRelBlk == TRUE)
            {
                Buffer_PorRelease(TRUE);
                gShutdownInfo.sdRelBlk = FALSE;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SD Rst chk1] done|%1d\n", gShutdownInfo.sdRelBlk));
            }
            #endif

            MEM_COPY(pEntry, (void*)pMsg, sizeof(MsgReset2Hp_t));
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferHp_SqRstCpl], sizeof(MsgReset2Hp_t));

            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[BF]CPL#%d.%d#\n", pMsg->fid, pMsg->qid));
            Debug_Log(cLogCommon, cLogInfo, ("[BRST] FREE|%d.WP|%d.DMAC|%d/WL2P|%d.WIPCC|%d.WAB|%d.CPL#%d.%d#\n",
                gBufferMsgInfo.msgCnt[BMSG_POOL_FREE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_DAMC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_L2P_UPDATE],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_IPCC],
                gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT],
                pMsg->fid, pMsg->qid));

            // if (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_ABORT] || (gBufferMsgInfo.msgCnt[BMSG_POOL_WAIT_PROC] > 1))
            // {
            //     BufferMsg_DumpInfo(0xF);
            // }

            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
            return BMSG_CMD_COMPLETE;
        }
    }
    return BMSG_CMD_POSTPONE;
}

#if CO_SUPPORT_SANITIZE
DRAM_CODE static bool Buffer_ProcSanitizeJob(uint16_t puId, uint16_t ruId, uint16_t page, bool overWrite)
{
    ASSERT(ruId < gNfInfo.numBlockLogical);
    FioReq_t* pReq;
    PaaL_t    paaL    = {0};
    uint32_t  limitCnt;
    bool      bStatus = FALSE;

    limitCnt = (overWrite == TRUE) ? FIO_MAX_REQ_NUM - 150 : FIO_INTER_RSVD_CNT; // Limit ReqCnt for PLP.

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > limitCnt)
    {
        paaL.ru = ruId;

        // issue erase req
        pReq                = PlmtCtrl_PopFioReq(cReqMediaErase, BUFF2BE_SANITIZE, 0, 0, BYTE_MASK);
        pReq->reqHdr.die    = puId;
        #if (VPINFO_ENABLE == TRUE)
        pReq->sq.plCnt      = PU_RU_NODE_V_PLCNT(puId, ruId);
        pReq->sq.plBmp      = PU_RU_NODE_V_PLBMP(puId, ruId);
        #else
        pReq->sq.plCnt      = gNfInfo.numPlane;
        #endif
        pReq->sq.paaL       = paaL;
        bStatus             = TRUE;

        if (overWrite == TRUE)
        {
            pReq->reqHdr.op    = cReqMediaWrite;
            pReq->sq.flushIdx  = page;
            pReq->sq.paaL.page = page;
            pReq->sq.bufAddr   = ((uint64_t)smSanitizeBuffer) >> SSD_ADDR_SHIFT;
            pReq->sq.auxAddr   = ((uint32_t)(gAuxBufAddr));

            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            pReq->sq.raidCmd = pReq->sq.raidGroup = RAID_CMD_NON;
            #endif

            // D_PRINTF("[SANITIZE] OverWrite Req Pu.Ru.Page|%4d.%4d.%4d\n", puId, ruId, page);
        }
        else
        {
            // D_PRINTF("[SANITIZE] Erase Req Pu.Ru|%4d.%4d\n", puId, ruId);
        }

        // Issue Job to media
        FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(puId), pReq);
    }
    else
    {
        // Debug_Log(cLogMediaFtlLut, cLogError, ("[SANITIZE] No FIO Req Pu.Ru.Page|%4d.%4d.%4d\n", puId, ruId, page));
    }

    return bStatus;
}

DRAM_CODE static void Buffer_SanitizeJobCmplt(FioReq_t* pReq)
{
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE static bool Buffer_CloseCurrHeader(void)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
    PlacementMgr_t*  plmtMgr;
    uint32_t         plmtID;

    for (uint8_t stream = 0; stream < NORMAL_STREAM_COUNT; stream++)
    {
        plmtID  = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr = &PLMTMGR(plmtID);

        while (plmtMgr->paaL.ru != INVALID_RU)
        {
            #if (_PLP_ != PLP_NONE)
            if (gPlpIrq)
            {
                return BMSG_CMD_POSTPONE;
            }
            #endif

            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            uint32_t raidBool = (gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] > RAID_REQ_RSVD_PLP);
            if ( (gWrBufCnt) &&
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT) && (gBufferCount[cBuffUpdateVac] < (QBUFFER_DEPTH - 1)) &&
                (raidBool) && (gP2LFlushJobCnt > P2L_RSVD_JOB_CNT))
            #else
            if ( (gWrBufCnt) &&
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] > FIO_INTER_RSVD_CNT) && (gBufferCount[cBuffUpdateVac] < (QBUFFER_DEPTH - 1)) &&
                (gP2LFlushJobCnt > P2L_RSVD_JOB_CNT))
            #endif
            {
                PlmtCtrl_DieDummy(stream);
            }
            else
            {
                cmdStatus = BMSG_CMD_POSTPONE;
                return cmdStatus;
            }
        }

        if (plmtMgr->paaL.ru == INVALID_RU)
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Close S|%d Header Done\n", stream));
        }
    }

    #if (TCG_ENABLE == DISABLE)
    gGcStateInfo.forceStopGc  = gForceStopGc = TRUE;
    #endif
    gBufSanitizeMgr.closeDone = SANITIZE_CLOSED;
    return cmdStatus;
}

DRAM_CODE static bool Buffer_SanitizeProcessErase(bool overWrite)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;

    while (gBufSanitizeMgr.processRu < MAX_RU_CNT_PER_PU)
    {
        while (gBufSanitizeMgr.processPu < MAX_DIE_NUM)
        {
            #if (_PLP_ != PLP_NONE)
            if (gPlpIrq)
            {
                return BMSG_CMD_POSTPONE;
            }
            #endif

            #if (TCG_ENABLE)
            if ((SRU_NODE_TCG(gBufSanitizeMgr.processRu) == cRuTcgUnused) &&
               (PU_RU_NODE_ST(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu) != RU_STATE_DEFECT))
            #else
            if (PU_RU_NODE_ST(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu) != RU_STATE_DEFECT)
            #endif
            {
                if (Buffer_ProcSanitizeJob(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu, 0, FALSE) == FALSE)
                {
                    cmdStatus = BMSG_CMD_POSTPONE;
                    return cmdStatus;
                }
            }
            gBufSanitizeMgr.processPu++;
        }
        if (overWrite == FALSE) gBufSanitizeMgr.processUnit++;

        gBufSanitizeMgr.processPu = 0;
        gBufSanitizeMgr.processRu++;
    }

    return cmdStatus;
}

DRAM_CODE static bool Buffer_SanitizeProcessOverWrite(void)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;

    while (gBufSanitizeMgr.processRu < SANITIZE_LAST_RU)
    {
        while (gBufSanitizeMgr.processPage < gNfInfo.numPage)
        {
            while (gBufSanitizeMgr.processPu < MAX_DIE_NUM)
            {
                #if (_PLP_ != PLP_NONE)
                if (gPlpIrq)
                {
                    return BMSG_CMD_POSTPONE;
                }
                #endif

                #if (TCG_ENABLE)
                if ((SRU_NODE_ST(gBufSanitizeMgr.processRu)                              != RU_STATE_ERASE_DONE) &&
                    (SRU_NODE_TCG(gBufSanitizeMgr.processRu)                             == cRuTcgUnused)        &&
                    (PU_RU_NODE_ST(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu) != RU_STATE_DEFECT))
                #else
                if ((SRU_NODE_ST(gBufSanitizeMgr.processRu)                              != RU_STATE_ERASE_DONE) &&
                    (PU_RU_NODE_ST(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu) != RU_STATE_DEFECT))
                #endif
                {
                    if (Buffer_ProcSanitizeJob(gBufSanitizeMgr.processPu, gBufSanitizeMgr.processRu, gBufSanitizeMgr.processPage, TRUE) == FALSE)
                    {
                        cmdStatus = BMSG_CMD_POSTPONE;
                        return cmdStatus;
                    }
                }
                gBufSanitizeMgr.processPu++;
            }
            gBufSanitizeMgr.processPu = 0;
            gBufSanitizeMgr.processPage += gNfInfo.numProgUnit;
        }
        if (gBufSanitizeMgr.processPage == gNfInfo.numPage) gBufSanitizeMgr.processUnit++;

        gBufSanitizeMgr.processPage = 0;
        gBufSanitizeMgr.processRu++;
    }

    return cmdStatus;
}

DRAM_CODE static bool Buffer_SanitizeDeallocate(void)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
    IpcSanitize_t*   pDeallocEntry;

    if (gBufSanitizeMgr.deallocDone == SANITIZE_NOT_DEALLOC)
    {
        if ((pDeallocEntry = (IpcSanitize_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        {
            pDeallocEntry->opCode  = cLutOpSanitizeDealloc;
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));

            gBufSanitizeMgr.deallocDone = SANITIZE_DEALLOC_SEND;
        }
        cmdStatus = BMSG_CMD_POSTPONE;
        return cmdStatus;
    }
    else if (gBufSanitizeMgr.deallocDone == SANITIZE_DEALLOC_SEND)
    {
        cmdStatus = BMSG_CMD_POSTPONE;
        return cmdStatus;
    }
    Buffer_SanitizeAfterTreatment();

    return cmdStatus;
}

DRAM_CODE static bool Buffer_SanitizeFillPattern(uint32_t oipbp, uint32_t overwritePattern)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
    IpcSanitize_t*   pPatternEntry;
    bool             inverse = FALSE;

    if (gBufSanitizeMgr.patternDone == SANITIZE_NOT_FILLED)
    {
        if (oipbp == 1)
        {
            if (gBufSanitizeMgr.owpass % 2 == 0)
            {
                if (gBufSanitizeMgr.currentPass % 2 == 0)
                {
                    overwritePattern = overwritePattern ^ DWORD_MASK;
                    inverse          = TRUE;
                }
            }
            else
            {
                if (gBufSanitizeMgr.currentPass % 2 == 1)
                {
                    overwritePattern = overwritePattern ^ DWORD_MASK;
                    inverse          = TRUE;
                }
            }
        }

        if ((gBufSanitizeMgr.processRu == SI_SLC_RU_PER_PU) && (gBufSanitizeMgr.processPu == 0) && (gBufSanitizeMgr.processPage == 0))
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] OverWrite %d/%d Passes, Pattern|%X\n", gBufSanitizeMgr.currentPass + 1, gBufSanitizeMgr.owpass, overwritePattern));
        }

        if ((pPatternEntry = (IpcSanitize_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t))) != NULL)
        {
            pPatternEntry->opCode  = cLutOpSanitizePattern;
            pPatternEntry->inverse = inverse;
            pPatternEntry->pattern = overwritePattern;
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));

            gBufSanitizeMgr.patternDone = SANITIZE_FILLCMD_SEND;
        }

        cmdStatus = BMSG_CMD_POSTPONE;
        return cmdStatus;
    }
    else if (gBufSanitizeMgr.patternDone == SANITIZE_FILLCMD_SEND)
    {
        cmdStatus = BMSG_CMD_POSTPONE;
        return cmdStatus;
    }

    return cmdStatus;
}

DRAM_CODE static void Buffer_SanitizeAfterTreatment(void)
{
    #if (TCG_ENABLE == DISABLE)
    uint16_t pu = SRU_PU_ID, ru, ruCnt, serPu, serRu;
    uint8_t  pool;

    // Push all block to FREE pool
    //for (pool = RU_STATE_ERASE_DONE; pool < RU_STATE_DEFECT; pool++)
    for (pool = RU_STATE_OPEN; pool < RU_STATE_DEFECT; pool++)
    {
        ruCnt = PU_POOL_CNT(pu, pool);
        if (ruCnt)
        {
            while (ruCnt--)
            {
                ru = PU_POOL_HEAD(pu, pool);
                // Debug_Log(cLogCommon, cLogInfo, ("[RUMI] P|%3d RU|0x%4x PU|%3X Cnt|%d\n", pool, ru, pu, ruCnt));
                //SRU_VAC(ru) = 0;

                RU_PopPushList(RU_STATE_FREE, ru, RU_SORT_EC);

                for (serPu = 0; serPu < MAX_DIE_NUM; serPu++)
                {
                    if (PU_RU_NODE_ST(serPu, ru) != RU_STATE_DEFECT)
                    {
                        PlmtCtrl_PushRu2Free(ru, serPu, ru, RU_STATE_FREE, RU_SORT_EC);
                    }
                }
            }
        }
    }
    #endif

    // Set variable for Pre-Erase
    //MEM_CLR(&gEraseMgr            , ALIGN_CEIL(sizeof(NMEraseMgr_t)                                                                   , 8));
    MEM_CLR(gPlmtMgr              , ALIGN_CEIL(sizeof(PlacementMgr_t) * MAX_PLACEMENT_ID_CNT                                          , 8));
    MEM_CLR(gFlushOrder           , ALIGN_CEIL(sizeof(uint16_t)       * MAX_DIE_NUM          * MAX_STREAM_NUM                         , 8));
    //MEM_SET(gCurrEraseBmp   , 0xFF, ALIGN_CEIL(sizeof(uint32_t)       * MAX_PU_GROUP         * (MAX_ERASE_DONE_CNT + 1)               , 8));
    MEM_SET(gBuffLaaTable   , 0xFF, sizeof(uint32_t)                  * WBUFFER_AU_COUNT);

    for (uint32_t streamId = 0; streamId < MAX_STREAM_NUM; streamId++)
    {
        while (gRaidReqInfo->reqCnt[streamId])
        {
            Raid_PushReq(RAID_REQ_POOL_FREE, Raid_PopReqHead(streamId));
        }
    }

    uint32_t gcStreamId = PLMTID(CURR_PLMT_PU_ID, GC_STREAM_ID);

    for (uint32_t plmtID = 0; plmtID < MAX_PLACEMENT_ID_CNT; plmtID++)
    {
        PMRU(plmtID) = INVALID_RU;

        if (plmtID != gcStreamId)
        {
            if (gPlmtBufMgr[plmtID].alocIdx != BUF_NULL_START)
            {
                gWrBufInfo[gPlmtBufMgr[plmtID].alocIdx].infRCnt = 0;
                Buffer_Delete(gPlmtBufMgr[plmtID].alocIdx);
                gPlmtBufMgr[plmtID].alocIdx = BUF_NULL_START;
            }
        }
        else
        {
            if (gPlmtBufMgr[plmtID].alocIdx != GC_BUF_UNALLOC_IDX)
            {
                bool releaseGc = TRUE;

                if (gPlmtBufMgr[plmtID].alocIdx == BUF_NULL_START)
                {
                    if (CountNumberOfOnesInArray(&gGcBufMgr.freeBmp[0], GC_IDX_GROUP_NUM) == gGcBufMgr.totalCnt)
                    {
                        releaseGc = FALSE;
                    }
                }

                if (releaseGc)
                {
                    uint32_t bufIdx = gPlmtBufMgr[plmtID].alocIdx, acrIdx = gGcBufInfo[bufIdx].acrIdx;

                    //Release gc open buffer
                    BuffMgr_FreeGcBuf(bufIdx);

                    //Release open acr
                    ACR_Release(acrIdx);
                }

                gPlmtBufMgr[plmtID].alocIdx = GC_BUF_UNALLOC_IDX;
            }
        }

        #if (VPINFO_ENABLE == TRUE)
        gPlmtMgr[plmtID].validPlInfo = (ValidPlaneInfo_t*)(gVpInfoAddr + (plmtID * PU_NUM_PER_SPU));
        #endif
    }

    //for (uint8_t group = 0; group < MAX_PU_GROUP; group++)
    //{
    //    gEraseMgr.issuebmp[group] = DWORD_MASK;
    //}

    // Reset all stream dummy vac
    for (uint32_t stream = 0; stream < MAX_STREAM_NUM; stream++)
    {
        gDummyVac[stream] = 0;
    }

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
    #endif

    GC_StateInfoInit(0);
    GC_InfMgrInit(0);

    MEM_CLR(&gP2LCheck, sizeof(P2lCheck_t));

    //PlmtCtrl_CheckEraseCnt();
}

DRAM_CODE static tBMSG_CMD_STATUS Buffer_Sanitize(BufferSanitize_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    tBMSG_CMD_STATUS      cmdStatus  = BMSG_CMD_POSTPONE;
    CSTR                  actType[4] = {"Exit Failure", "Erase", "OverWrite", "Crypto Erase"};

    uint32_t overwritePattern    = pMsg->xferEntry.internal.sanitizeReq.overwritePattern;
    uint32_t sanact              = pMsg->xferEntry.internal.sanitizeReq.sanact;
    uint32_t type                = pMsg->xferEntry.internal.sanitizeReq.type; // SANITIZE_TYPE_CMD (0) or SANITIZE_TYPE_LOG (1)
    uint32_t oipbp               = pMsg->xferEntry.internal.sanitizeReq.oipbp;
    uint32_t sanitizeProg        = 0;

    adminStsEntry.pCallBackState = pMsg->xferEntry.pCallBackState;
    adminStsEntry.hostCmdId      = pMsg->xferEntry.hostCmdId;
    adminStsEntry.isMiCmd        = pMsg->xferEntry.isMiCmd;
    adminStsEntry.state          = TRUE;
    void* pEntry                 = NULL;

    gBufSanitizeMgr.acitve = TRUE;

    if (gBufferXferCnt)
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Wait xfer all done\n"));
        return BMSG_CMD_POSTPONE;
    }

    if (type != 0)
    {
        if (pMsg->xferEntry.internal.sanitizeReq.logTask == SANITIZE_CMD)
        {
            if (gBufSanitizeMgr.forceStop) gBufSanitizeMgr.forceStop = FALSE;
        }

        if (gBufSanitizeMgr.processUnit != 0)
        {
            sanitizeProg = (gBufSanitizeMgr.processUnit * WORD_MASK / (SANITIZE_LAST_RU - SI_SLC_RU_PER_PU) / gBufSanitizeMgr.owpass);
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Act.OwPass.Stat.Pct|%d.%2d.%d.%4X\n", gBufSanitizeMgr.sanact, gBufSanitizeMgr.owpass, gBufSanitizeMgr.status, sanitizeProg));

            if ((gBufSanitizeMgr.status != SAN_STATUS_SUCCESS) && (sanitizeProg == WORD_MASK)) sanitizeProg -= 1;
        }

        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            adminStsEntry.sanitize_cpl_sts.sstatus      = gBufSanitizeMgr.status;
            adminStsEntry.sanitize_cpl_sts.number       = gBufSanitizeMgr.currentPass;
            adminStsEntry.sanitize_cpl_sts.gDataErase   = gBufSanitizeMgr.gDataErase;
            adminStsEntry.sanitize_cpl_sts.sanitizeProg = sanitizeProg;

            MEM_COPY(pEntry, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
            BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));
            cmdStatus = BMSG_CMD_COMPLETE;
        }
        else
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] %12s type|%d wait IPCC\n", actType[(sanact - 1)], type));
            return BMSG_CMD_POSTPONE;
        }
    }
    else
    {
        if (gBufSanitizeMgr.forceStop)
        {
            if (smSaniFlag)
            {
                smSaniFlag = FALSE;
                gBufSanitizeMgr.forceStop = FALSE;
            }
            else
            {
                return BMSG_CMD_POSTPONE;
            }
        }
        if (gBufSanitizeMgr.inProcess == FALSE)
        {
            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
            {
                Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] %12s Process\n", actType[(sanact - 1)]));

                if ((sanact == 0x2) || (sanact == 0x3) || (sanact == 0x4))
                {
                    gBufSanitizeMgr.inProcess   = TRUE;
                    gBufSanitizeMgr.status      = SAN_STATUS_OPERATION;
                    gBufSanitizeMgr.sanact      = sanact;
                    gBufSanitizeMgr.owpass      = ((gBufSanitizeMgr.sanact == 0x3) ? ((pMsg->xferEntry.internal.sanitizeReq.owpass == 0) ? 16 : pMsg->xferEntry.internal.sanitizeReq.owpass) : 1);
                    gBufSanitizeMgr.currentPass = 0;

                    adminStsEntry.sanitize_cpl_sts.sstatus = gBufSanitizeMgr.status;
                    pMsg->xferEntry.internal.sanitizeReq.firstSanitize = TRUE;
                }
                else
                {
                    Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] %12s Done\n", actType[(sanact - 1)]));
                    cmdStatus   = BMSG_CMD_FREE;
                }
                MEM_COPY(pEntry, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
                HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));
            }
            else
            {
                Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] %12s type|%d wait IPCC\n", actType[(sanact - 1)], type));
                return BMSG_CMD_POSTPONE;
            }
        }
        else
        {
            if (pMsg->xferEntry.internal.sanitizeReq.firstSanitize == TRUE)
            {
                switch (sanact)
                {
                    case 0x2: // Erase
                    {
                        if ((gBufSanitizeMgr.closeDone == SANITIZE_NOT_CLOSED) && (Buffer_CloseCurrHeader() != BMSG_CMD_COMPLETE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check gc stop
                        if ((GC_CHK_ACT() != FALSE) || (gGcStateInfo.fsm != GC_ST_IDLE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Close gc header
                        if (PlmtCtrl_CloseGcDestRu() == FALSE)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check all taa complete
                        if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM))
                        {
                            return BMSG_CMD_POSTPONE;
                        }
                        // else
                        // {
                        //     Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] All  fio finish\n"));
                        // }

                        //Release all p2l job
                        GC_ClrP2lAcrJob();

                        // Check acr all finish
                        if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if (Buffer_SanitizeProcessErase(FALSE) != BMSG_CMD_COMPLETE)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if (gBufSanitizeMgr.deallocDone == SANITIZE_NOT_DEALLOC)
                        {
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Erase Process Done\n"));
                        }

                        #if (TCG_ENABLE == DISABLE)
                        if (pMsg->xferEntry.internal.sanitizeReq.noDealllocate == FALSE)
                        {
                            if (Buffer_SanitizeDeallocate() != BMSG_CMD_COMPLETE)
                            {
                                return BMSG_CMD_POSTPONE;
                            }
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Erase Deallocate Done\n"));
                        }
                        #else
                        Buffer_SanitizeAfterTreatment();
                        #endif

                        gBufSanitizeMgr.inProcess   = FALSE;
                        gBufSanitizeMgr.processRu   = SI_SLC_RU_PER_PU;
                        gBufSanitizeMgr.processPu   = 0;
                        gBufSanitizeMgr.processUnit = 0;
                        gBufSanitizeMgr.deallocDone = SANITIZE_NOT_DEALLOC;
                        gBufSanitizeMgr.closeDone   = SANITIZE_NOT_CLOSED;
                        gBufSanitizeMgr.status      = SAN_STATUS_SUCCESS;
                        gBufSanitizeMgr.gDataErase  = TRUE;
                        break;
                    }
                    case 0x3: // OverWrite
                    {
                        if ((gBufSanitizeMgr.closeDone == SANITIZE_NOT_CLOSED) && (Buffer_CloseCurrHeader() != BMSG_CMD_COMPLETE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check gc stop
                        if ((GC_CHK_ACT() != FALSE) || (gGcStateInfo.fsm != GC_ST_IDLE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Close gc header
                        if (PlmtCtrl_CloseGcDestRu() == FALSE)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check all taa complete
                        if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM))
                        {
                            return BMSG_CMD_POSTPONE;
                        }
                        // else
                        // {
                        //     Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] All  fio finish\n"));
                        // }

                        //Release all p2l job
                        GC_ClrP2lAcrJob();

                        // Check acr all finish
                        if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if (PU_POOL_CNT(SRU_PU_ID, RU_STATE_ERASE_DONE) < MAX_ERASE_DONE_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        while (gBufSanitizeMgr.currentPass < gBufSanitizeMgr.owpass)
                        {
                            if (gBufSanitizeMgr.eraseDone == FALSE)
                            {
                                if (Buffer_SanitizeProcessErase(TRUE) != BMSG_CMD_COMPLETE)
                                {
                                    return BMSG_CMD_POSTPONE;
                                }

                                gBufSanitizeMgr.processRu = SI_SLC_RU_PER_PU;
                                gBufSanitizeMgr.processPu = 0;
                                gBufSanitizeMgr.eraseDone = TRUE;
                                Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] OverWrite %d/%d Passes, Erase Done\n", gBufSanitizeMgr.currentPass + 1, gBufSanitizeMgr.owpass));
                            }

                            if (Buffer_SanitizeFillPattern(oipbp, overwritePattern) != BMSG_CMD_COMPLETE)
                            {
                                return BMSG_CMD_POSTPONE;
                            }

                            if (Buffer_SanitizeProcessOverWrite() != BMSG_CMD_COMPLETE)
                            {
                                return BMSG_CMD_POSTPONE;
                            }

                            gBufSanitizeMgr.patternDone = SANITIZE_NOT_FILLED;
                            gBufSanitizeMgr.processRu   = SI_SLC_RU_PER_PU;
                            gBufSanitizeMgr.processPu   = 0;
                            gBufSanitizeMgr.processPage = 0;
                            gBufSanitizeMgr.eraseDone   = FALSE;
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] OverWrite %d/%d Passes Done\n", gBufSanitizeMgr.currentPass + 1, gBufSanitizeMgr.owpass));

                            gBufSanitizeMgr.currentPass++;
                        }

                        #if (TCG_ENABLE == DISABLE)
                        if (pMsg->xferEntry.internal.sanitizeReq.noDealllocate == FALSE)
                        {
                            if (Buffer_SanitizeDeallocate() != BMSG_CMD_COMPLETE)
                            {
                                return BMSG_CMD_POSTPONE;
                            }
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] OverWrite Deallocate Done\n"));
                        }
                        #else
                        Buffer_SanitizeAfterTreatment();
                        #endif

                        gBufSanitizeMgr.inProcess   = FALSE;
                        gBufSanitizeMgr.processUnit = 0;
                        gBufSanitizeMgr.deallocDone = SANITIZE_NOT_DEALLOC;
                        gBufSanitizeMgr.closeDone   = SANITIZE_NOT_CLOSED;
                        gBufSanitizeMgr.status      = SAN_STATUS_SUCCESS;
                        gBufSanitizeMgr.gDataErase  = TRUE;
                        break;
                    }
                    case 0x4: // Crypto Erase
                    {
                        if ((gBufSanitizeMgr.closeDone == SANITIZE_NOT_CLOSED) && (Buffer_CloseCurrHeader() != BMSG_CMD_COMPLETE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check gc stop
                        if ((GC_CHK_ACT() != FALSE) || (gGcStateInfo.fsm != GC_ST_IDLE))
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Close gc header
                        if (PlmtCtrl_CloseGcDestRu() == FALSE)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        // Check all taa complete
                        if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM))
                        {
                            return BMSG_CMD_POSTPONE;
                        }
                        // else
                        // {
                        //     Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] All  fio finish\n"));
                        // }

                        //Release all p2l job
                        GC_ClrP2lAcrJob();

                        // Check acr all finish
                        if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
                        {
                            return BMSG_CMD_POSTPONE;
                        }

                        if (gBufSanitizeMgr.deallocDone == SANITIZE_NOT_DEALLOC)
                        {
                            for (uint32_t nsId = 0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
                            {
                                PlmtCtrl_SetZeroBuffer(nsId, DWORD_MASK);
                            }
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Crypto Erase Process Done\n"));
                        }

                        #if (TCG_ENABLE == DISABLE)
                        if (pMsg->xferEntry.internal.sanitizeReq.noDealllocate == FALSE)
                        {
                            if (Buffer_SanitizeDeallocate() != BMSG_CMD_COMPLETE)
                            {
                                return BMSG_CMD_POSTPONE;
                            }
                            Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Crypto Erase Deallocate Done\n"));
                        }
                        #else
                        Buffer_SanitizeAfterTreatment();
                        #endif

                        gBufSanitizeMgr.inProcess   = FALSE;
                        gBufSanitizeMgr.processRu   = SI_SLC_RU_PER_PU;
                        gBufSanitizeMgr.processPu   = 0;
                        gBufSanitizeMgr.processUnit = 0;
                        gBufSanitizeMgr.deallocDone = SANITIZE_NOT_DEALLOC;
                        gBufSanitizeMgr.closeDone   = SANITIZE_NOT_CLOSED;
                        gBufSanitizeMgr.status      = SAN_STATUS_SUCCESS;
                        gBufSanitizeMgr.gDataErase  = TRUE;
                        break;
                    }
                    default:
                    {
                        Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] Reserved|%d\n", sanact));
                        break;
                    }
                }

                BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
                cmdStatus = BMSG_CMD_COMPLETE;
                gBufSanitizeMgr.acitve = FALSE;
            }
            else
            {
                if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
                {
                    adminStsEntry.sanitize_cpl_sts.sstatus = gBufSanitizeMgr.status;
                    MEM_COPY(pEntry, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
                    BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
                    HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));
                    cmdStatus = BMSG_CMD_COMPLETE;
                }

                Debug_Log(cLogMediaBuffer, cLogInfo, ("[SANITIZE] %12s Processing\n", actType[(gBufSanitizeMgr.sanact - 1)]));
            }
        }
    }

    return cmdStatus;
}
#endif

DRAM_CODE static tBMSG_CMD_STATUS Buffer_SetBadBlock(IpcSetBadBlock_t* pMsg)
{
    uint16_t ru   = pMsg->ru;
    uint8_t state = SRU_NODE_ST(ru);
    PlmtCtrl_SetBadBlock(cReadError,pMsg->puId, pMsg->plane, pMsg->ru);

    PU_RU_NODE_BAD(pMsg->puId,pMsg->ru) = TRUE;
    SRU_NODE_ERR_ST(ru) = GC_ERROR_H;
    if ((state >= RU_STATE_CLOSE) && (state < RU_STATE_GC))
    {
        PlmtCtrl_PushRu(ru, RU_STATE_ERROR_HIGH, RU_SORT_TAIL);
        PlmtCtrl_CheckGcTrigger();
    }
    return BMSG_CMD_COMPLETE;
}

DRAM_CODE static tBMSG_CMD_STATUS Buffer_FwCommit(BufferMsg_t* pMsg)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_POSTPONE;
    uint16_t pu;
    uint8_t stream, bootMode = pFwCfg->bootMode;

    switch (pMsg->localParam[0])
    {
        case cCommitActiveBuffStart :
        {
            if ((gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] == (BUFMSG_CNT - 1)) &&
                (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM) &&
                (gTaaCnt == TAA_SUBMISSION_QUEUE_PROC_CNT) &&
                (!gBufferCount[cBuffUpdateVac]))
            {
                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveBuffSkip :
        {
            PlacementMgr_t *plmtMgr;
            PlacementMgr_t plmtMgrOld;
            uint32_t plmtID;
            uint8_t skip = TRUE;

            if(bootMode == cInitBootFwUpdated)
            {
                for (stream = 0; stream < MAX_STREAM_NUM; stream++)
                {
                    plmtID = PLMTID(CURR_PLMT_PU_ID, stream);
                    if(IS_CUR_PLMT_NEW(plmtID))
                    {
                        continue;
                    }
                    plmtMgr = &PLMTMGR(plmtID);
                    MEM_COPY(&plmtMgrOld, &SYSINFO->d.PlmtMgr.all[sizeof(PlacementMgr_t) * plmtID],
                        sizeof(PlacementMgr_t));

                    if ((plmtMgr->paaL.all32 != plmtMgrOld.paaL.all32) ||
                        (plmtMgr->puIdx != plmtMgrOld.puIdx))
                    {
                        skip = FALSE;
                    }
                }
                if ((gShutDownType == cShutDownTypeSpor) || (gFakePlpEvent))
                {
                    Debug_Log(cLogFwImage, cLogInfo, ("[FwCommit] PLP Skip|%1d\n", skip));
                    skip = FALSE;
                }
                #if (LUT_TRACELOG_ENABLE == TRUE)
                TraceP2LAuxRead_t traceSsLog;
                traceSsLog.logId       = 0xAABBEE10;
                traceSsLog.sru         = stream;
                traceSsLog.param1      = plmtMgr->paaL.all32;
                traceSsLog.param2      = plmtMgr->puIdx;
                traceSsLog.param3      = gShutDownType;
                traceSsLog.param4      = skip;
                TRACELOG_RECORD_INFO(cTrBfSslog, &traceSsLog, sizeof(TraceP2LAuxRead_t));
                #endif
            }
            pMsg->localParam[0] = (skip)? cCommitActiveBuffWaitFio : cCommitActiveBuffGc;
            Debug_Log(cLogFwImage, cLogInfo, ("[FwCommit] Skip|%1d\n", skip));
            //gForceStopGc = TRUE;
            gGcStateInfo.forceStopGc = TRUE;
            break;
        }
        case cCommitActiveBuffGc :
        {
            if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) break;
            #if (ENABLE_GC == TRUE)
            if (GC_ProcShutDownOrProgError(TRUE, FALSE) == TRUE)
            {
                pMsg->localParam[0]++;
            }
            #else
            pMsg->localParam[0]++;
            #endif
            break;
        }
        case cCommitActiveBuffCloseWl :
        {
            if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) break;
            if (PlmtCtrl_ShutDownFlush((LutAdminCmdMsg_t*)pMsg, FALSE) == BMSG_CMD_COMPLETE)
            {
                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveBuffWaitFio :
        {
            if (gEraseMgr.eraseDoneCnt != MAX_ERASE_DONE_CNT) break;
            if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM) &&
                (gBufferMsgInfo.msgCnt[BMSG_POOL_FREE] == (BUFMSG_CNT - 1)) &&
                (gGcActInfo.acrUpdCnt == 0) &&
                (gTaaCnt == TAA_SUBMISSION_QUEUE_PROC_CNT))
            {
                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveBuffAckPlp :
        {
            gPlpIrq    = TRUE;
            smPlpTickPloss = HalTimer_ReadGlobalTimerTick();
            gCaFakePlp = TRUE;
            pMsg->localParam[0]++;
            Debug_Log(cLogCommon, cLogInfo, ("[BUFF] CA Ack Fake PLP\n"));
            break;
        }
        case cCommitActiveBuffSendLut :
        {
            IpcUpdtL2P_t*   pEntry = NULL;
            if((pEntry = (IpcUpdtL2P_t*)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcIOMsg_t))) != NULL)
            {
                pEntry->data.opCode = cLutOpFwCommit;
                smLutInitFlag = 0;
                HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcUpdtL2P_t));
                Debug_Log(cLogCommon, cLogInfo, ("[BUFF] CA to LUT\n"));
                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveBuffAckLut :
        {
            if(smLutInitFlag == SYNC_LUT_W_BUFF_FLAG)
            {
                if(bootMode == cInitBootFwUpdated)
                {
                    if (gAcrFreeCnt != ACR_MAX_UPD_JOB_CNT)
                    {
                        return cmdStatus;
                    }

                    Buffer_PorRelease(FALSE);
                }
                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveBuffStore :
        {
            cmdStatus = BMSG_CMD_COMPLETE;
            WarmBoot_StoreStaticArea(_CPU_FUNC_, (uint8_t)bootMode);
            smLutInitFlag = SYNC_BUFFER_W_LUT_FLAG;
            // Check PLP
            volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
            HalIrqGic_Disable(cIrqTimer4);
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
            break;
        }
        default:
            break;
    }
    return cmdStatus;
}

DRAM_CODE static tBMSG_CMD_STATUS Buffer_Misc(IpcAdminCmdEntry_t* pMsg)
{
    if (pMsg->internal.opc == cBufMiscOpThermalShutdown)
    {
        gPlpIrq = true;
        PLP_SET_STATUS(PLP_SPOR_FLUSH_SERVICE_CORE, PLP_DISCHARGE);
    }

    BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
    return BMSG_CMD_COMPLETE;
}

#if SUPPORT_READ_ONLY_MODE
DRAM_CODE static tBMSG_CMD_STATUS Buffer_ReadOnly(BufferMsg_t* pMsg)
{
    Buffer_EnterReadOnlyMode(FALSE);
    BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
    return BMSG_CMD_COMPLETE;
}
#endif

DRAM_CODE static tBMSG_CMD_STATUS Buffer_SmartAdd(BufferMsg_t* pMsg)
{
    MsgSmart_t* pSmartCmd        = (MsgSmart_t*)pMsg;
    MsgSmart2Admin   IpcAdminMsg = {0};
    tBMSG_CMD_STATUS cmdStatus   = BMSG_CMD_POSTPONE;

    Debug_Log(cLogCommon, cLogInfo, (" [SMART] BUFF SMART-ADD smart_option = %d\n", pSmartCmd->smart_option));

    IpcAdminMsg.opcode       = cAdminOpcSmart;
    IpcAdminMsg.smart_option = pSmartCmd->smart_option;
    IpcAdminMsg.RAE          = pSmartCmd->RAE;
    IpcAdminMsg.smart_Bitmap = CPU_FUNC_BUFF_MAIN;
    IpcAdminMsg.pCallBack    = pSmartCmd->pCallBack;

    void* pEntry                 = NULL;

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(MsgSmart2Admin))) != NULL)
    {
        // TODO Fill data to SYSINFO
        uint32_t eraseFailCnt = 0, writeFailCnt = 0, readFailCnt = 0;

        for (uint16_t idx = 0; idx < gBadBlockCnt; idx++)
        {
            switch (gBadBlock[idx].errorType)
            {
                case cEraseError:
                    eraseFailCnt++;
                    break;
                case cProgramError:
                    writeFailCnt++;
                    break;
                case cReadError:
                case cInternalReadError:
                    readFailCnt++;
                    break;
                default:
                    break;
            }
        }

        SYSINFO->d.LogInfo.d.LogSmartAdd.programFailCount_raw = writeFailCnt;
        SYSINFO->d.LogInfo.d.LogSmartAdd.eraseFailCount_raw   = eraseFailCnt;
        SYSINFO->d.LogInfo.d.LogSmartAdd.dieFailCnt           = eraseFailCnt + writeFailCnt + readFailCnt;
        SYSINFO->d.LogInfo.d.LogSmartAdd.nandBytesWritten_raw = (gBufferNandBytesWritten & SMART_ADD_MASK);
        SYSINFO->d.LogInfo.d.LogSmartAdd.gcCnt                = gGcSmartCnt;
        SYSINFO->d.LogInfo.d.LogSmartAdd.InflightWCmd         = gWCmdCnt;
        MEM_COPY(SYSINFO->d.LogInfo.d.LogSmartAdd.wearLevelingCount_raw, &gGcWllSmartInfo, sizeof(GcWearLevelingSmartInfo_t));

        MEM_COPY(pEntry, &IpcAdminMsg, sizeof(MsgSmart2Admin));
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(MsgSmart2Admin));
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[BUFF] SmartAdd IPCC\n"));
        cmdStatus = BMSG_CMD_COMPLETE;
    }
    else
    {
        Debug_Log(cLogMediaBuffer, cLogInfo, ("[BUFF] SmartAdd wait IPCC\n"));
        cmdStatus = BMSG_CMD_POSTPONE;
    }

    return cmdStatus;
}

ATTR_ALWAYS_INLINE Error_t HalNvme_TransferTrimCmdDataByFwia(uint16_t cmdIndex, uint32_t ssdIndex, HalFwQueueMgr_t *pQueueInfo)
{
    // CHECK_INPUT_PTR(pRequest, cEcInvalidParameter);
    // CHECK_INPUT_PTR(pQueueInfo, cEcInvalidParameter);

    // uint16_t cmdIndex = pRequest->attr.b.cmdId;

    gBufferXferCnt++;
    NvmeFwiaFwllXferEntry_t *pCmd = (NvmeFwiaFwllXferEntry_t *)HALNVME_FWIA_REQ_SQ_ENTRY(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));
    if (pCmd == NULL)
    {
        return cEcOutOfResources;
    }

    // Program cmd
    pCmd->dw1.cmdId = cmdIndex;
    // pCmd->dw1.data = (pRequest->bufDesc.ssdIndex) | (pRequest->bufDesc.ssdBlockOffset << 16) | (pRequest->bufDesc.segment << 24);
    // pCmd->dw1.data  = pRequest->bufDesc.dword1;
    pCmd->dw1.data = ((ssdIndex) | ((cmdIndex % SUPPORTED_WRITE_CHANNEL_NUM) << 24));

    // Active cmd
    pCmd->rcaWca.did = cWcaFifo;
    pCmd->rcaWca.cmdIdx = cmdIndex;
    HALNVME_FWIA_UPDT_SQ_WRPTR(pQueueInfo, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaFwllXferEntry_t));

    return cEcNoError;
}

#if (TRIM_UNALIGN_ENABLE == TRUE)
void Buffer_TrimProcNextEntry(MsgRW_t *pWriteMsg)
{
    if (pWriteMsg->wr.srvdLaaCnt < pWriteMsg->xferEntry.totalNlb)
    {
        pWriteMsg->xferEntry.ioWt.trimdiv = 0;
        pWriteMsg->xferEntry.ioWt.trimsrv = 0;
        pWriteMsg->xferEntry.ioWt.trimchk = FALSE;
        pWriteMsg->xferEntry.opCode = cBufferOpTrimMcod;
        pWriteMsg->wr.wdrCnt   = 0;
        pWriteMsg->wr.flushBmp = 0;
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] CID|%3d M.T|%3d Proc Next Entry|%d.%d\n", pWriteMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pWriteMsg), pWriteMsg->wr.srvdLaaCnt, pWriteMsg->xferEntry.totalNlb));
        BufferMsg_PushTail(BMSG_POOL_WAIT_PROC, (BufferMsg_t *)pWriteMsg);
    }
    else
    {
        gUATrimCnt --;
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pWriteMsg);
        SET_MSG_STEP(pWriteMsg, BMSG_STEP_FREE);
    }
}

void Buffer_TrimPushL2pUpdate(MsgRW_t *pMsg)
{
    for (uint8_t idx = 0; idx < pMsg->wr.wdrCnt; idx++)
    {
        uint32_t bufIdx = pMsg->wr.bufIdx[idx];
        gWrBufInfo[bufIdx].infRCnt--;
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d DMAC Cmplt Buf|%3d\n", GET_MSG_IDX_FROM_PTR(pMsg), bufIdx));
    }
    pMsg->xferEntry.ioWt.trimdiv   = 0;
    pMsg->xferEntry.ioWt.trimsrv   = 0;
    pMsg->xferEntry.ioWt.trimchk   = FALSE;
    pMsg->xferEntry.ioWt.wXferWait = FALSE;
    BufferMsg_PushTail(BMSG_POOL_WAIT_L2P_UPDATE, (BufferMsg_t*)pMsg);
}

static tBMSG_CMD_STATUS Buffer_TrimUnalign(MsgRW_t *pMsg)
{
    FioTrimFmt_t*   data;
    PlacementMgr_t* plmtMgr;
    PlmtBufMgr_t*   plmtBufMgr;
    Pba_t*          pPba;
    WrBuffInfo_t    buffInfo;
    uint32_t plmtID;
    uint32_t nsId     = pMsg->xferEntry.nsId;
    uint32_t stream   = pMsg->xferEntry.ioWt.stream;
    uint32_t msgIdx   = GET_MSG_IDX_FROM_PTR(pMsg);
    uint32_t entryIdx, plmPU, ssdIdx, leftCnt, wdrCnt, flushBmp, gcCheckPuAct, raidCnt, alocBufIdx, ru, puSize;
    #if (VPINFO_ENABLE == TRUE)
    uint32_t        vpInfo, vpCnt;
    #endif
    #if (BUF_TRACELOG_ENABLE == TRUE)
    TraceLogAllocRUInfo_t TraceLogAllocRUInfo = {0};
    TraceLogFillUpInfo_t  TraceLogFillUpInfo  = {0};
    #endif

    gcCheckPuAct = GC_CHK_ACT();
    raidCnt      = (gcCheckPuAct) ? RAID_REQ_RSVD_CNT : 2;

    if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= (FIO_INTER_RSVD_CNT * 2)) //for p2l
    {
        #if (WRITE_PERFORMANCE_MONITOR)
        gWP4cnt++;
        #endif
        return BMSG_CMD_HALT;
    }


    bool procFillup;
    plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
    plmtMgr    = &PLMTMGR(plmtID);
    plmtBufMgr = &PLMT_BUFFMGR(plmtID);
    data       = (FioTrimFmt_t*)((uint32_t)NvmeCmd_GetTrimBufferPointer(pMsg->xferEntry.hostCmdId));

    wdrCnt     = pMsg->wr.wdrCnt;
    entryIdx   = pMsg->wr.srvdLaaCnt;//entryIdx
    flushBmp   = pMsg->wr.flushBmp;
    pPba       = PBABUF(pMsg->xferEntry.hostCmdId, wdrCnt);
    plmPU      = plmtMgr->puIdx;

    puSize     = MAX_AU_CNT_PER_WL;

    PaaL_t tPlmtPaa = plmtMgr->paaL;
    uint32_t size  = gStreamSsdSize[stream];

    //Calculate the LAAS, LAAE, sLaaofst, eLaaofst
    uint64_t lbaStart   = data[entryIdx].lbaStart;
    uint64_t lbaLen     = data[entryIdx].lbaLen;
    uint32_t laaStart   = (uint32_t)(lbaStart >> 3);
    uint32_t sLaaofst   = lbaStart & 0x7;
    uint32_t lba_end    = (sLaaofst + lbaLen) & 7;
    uint32_t eLaaofst   = (lba_end == 0) ? 0 : (8 - lba_end);
    uint32_t nb         = ((lbaStart + lbaLen + 7) >> 3) - laaStart;
    uint32_t laaType;
    uint32_t laa;
    procFillup          = (sLaaofst || eLaaofst) ? TRUE : FALSE;

    if (wdrCnt == 0)
    {
        if (sLaaofst)
        {
            laa = laaStart;
            laaType = startLaa;
            if (nb == 1) eLaaofst = 0;
        }
        else
        {
            laa = laaStart + nb - 1;
            laaType = endLaa;
        }
    }
    else
    {
        if (sLaaofst) sLaaofst = 0;
        else if (eLaaofst == 0) ASSERT(0);

        laa = laaStart + nb - 1;
        laaType = endLaa;
    }

    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d Eidx.Ecnt|%d.%d laaS.sofst.eofst|%X.%d.%d nb|%d wdr|%d Proc RMW\n"
    , pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), entryIdx, pMsg->xferEntry.totalNlb
    , laaStart, sLaaofst, eLaaofst, nb, pMsg->wr.wdrCnt));

    #if(RMW_ENABLE == TRUE)
    if (procFillup)
    {
        if ((XOR_CQ_FREE_FASTPEEK() < BUFF_DMAC_RSVD_CNT) || (gTaaCnt < BUFF_TAA_RSVD_CNT))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP8cnt++;
            #endif

            // Debug_Log(cLogRMW, cLogDebug, ("[RMW ] M|%3d laa|%x S F|%1d NB|%d 8\n", msgIdx, laa, procFillup, nb));
            // D_PRINTF("return 0000\n");
            return BMSG_CMD_HALT;
        }
    }
    #endif

    if (gP2LFlushJobCnt < P2L_RSVD_JOB_CNT) return BMSG_CMD_HALT;

    while (sLaaofst || eLaaofst)
    {

        #if (ENABLE_GC == TRUE)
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
        if (gcCheckPuAct)
        {
            if (GC_CheckQos(QOS_HOST_CHECK) == FALSE)
            {
                #if (GC_PERF_MONITOR)
                gGcPerfMon.qosHostByPassCnt++;
                #endif

                #if (WRITE_PERFORMANCE_MONITOR)
                gWP1cnt++;
                #endif

                pMsg->wr.wdrCnt     = wdrCnt;
                pMsg->wr.flushBmp   = flushBmp;
                plmtMgr->paaL       = tPlmtPaa;
                // D_PRINTF("return 1111 CID|%3d M.T|%3d.%d div.wdr|%d.%d\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), laaType, pMsg->xferEntry.ioWt.trimdiv, pMsg->wr.wdrCnt);
                return BMSG_CMD_HALT;
            }
        }
        #endif

        if (tPlmtPaa.ru == INVALID_RU)
        {
            if (!gEraseMgr.eraseDoneCnt)
            {
                #if (WRITE_PERFORMANCE_MONITOR)
                gWP2cnt++;
                #endif

                pMsg->wr.wdrCnt     = wdrCnt;
                pMsg->wr.flushBmp   = flushBmp;
                plmtMgr->paaL       = tPlmtPaa;
                D_PRINTF("return 2222 CID|%3d M.T|%3d.%d div.wdr|%d.%d\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), laaType, pMsg->xferEntry.ioWt.trimdiv, pMsg->wr.wdrCnt);
                return BMSG_CMD_HALT;
            }

            plmtMgr->paaL.ru = PlmtCtrl_AllocateRU(plmtID, stream);
            tPlmtPaa         = plmtMgr->paaL;
            plmPU            = plmtMgr->puIdx;

            #if (VPINFO_ENABLE == TRUE)
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d FPC|%3d EC|%d\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, (gSRUFullPlaneCnt[tPlmtPaa.ru] - 1), SRU_NODE_EC(plmtMgr->paaL.ru)));
            #else
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X S|%1d A|%4d VPC|%3d EC|%d  !!!\n",
                tPlmtPaa.ru, stream, PU_AVAILABLE_RU_CNT(), gBadDieInfo[stream].maxDieCnt, SRU_NODE_EC(plmtMgr->paaL.ru)));
            #endif

            //Tracelog
            #if (BUF_TRACELOG_ENABLE == TRUE)
            TraceLogAllocRUInfo.paaLru   = tPlmtPaa.ru;
            TraceLogAllocRUInfo.DieCnt   = gBadDieInfo[stream].maxDieCnt;
            TraceLogAllocRUInfo.RuType   = stream;
            TraceLogAllocRUInfo.RuCnt    = PU_AVAILABLE_RU_CNT();
            TraceLogAllocRUInfo.eraseCnt = SRU_NODE_EC(plmtMgr->paaL.ru);

            TRACELOG_RECORD_INFO(cTrAllocRu, &TraceLogAllocRUInfo, sizeof(TraceLogAllocRUInfo_t));
            #endif

            #if (ENABLE_GC == TRUE)
            PlmtCtrl_CheckGcTrigger();
            #endif
        }

        #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        if ((gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= raidCnt))
        {
            #if (WRITE_PERFORMANCE_MONITOR)
            gWP6cnt++;
            #endif

            pMsg->wr.wdrCnt     = wdrCnt;
            pMsg->wr.flushBmp   = flushBmp;
            plmtMgr->paaL       = tPlmtPaa;
            return BMSG_CMD_HALT;
        }
        #endif
        alocBufIdx = plmtBufMgr->alocIdx;

        if ((alocBufIdx == BUF_NULL_START) && ((gFastWriteBufBmp == 0) || (gcCheckPuAct)) && (gWrBufCnt == 0))
        {
            PlmtCtrl_CheckHoldBuf(plmPU);
            pMsg->wr.wdrCnt     = wdrCnt;
            pMsg->wr.flushBmp   = flushBmp;
            plmtMgr->paaL       = tPlmtPaa;
            // D_PRINTF("return 3333 CID|%3d M.T|%3d.%d div.wdr|%d.%d\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), laaType, pMsg->xferEntry.ioWt.trimdiv, pMsg->wr.wdrCnt);
            return BMSG_CMD_HALT;
        }

        leftCnt = 1;
        ru      = tPlmtPaa.ru;

        #if (VPINFO_ENABLE == TRUE)
        vpInfo  = PLMT_STREAM_PU_VPINFO(plmtID, plmPU);
        vpCnt   = VPINFO_TO_PL_CNT(vpInfo);
        puSize  = vpCnt * TLC_VALID_ADU_PER_PL;
        #endif

        if (alocBufIdx == BUF_NULL_START)
        {
            alocBufIdx = BUFFER_ALLOC(plmtBufMgr, ((tPlmtPaa.page << RU_BITS) | ru), plmPU, gcCheckPuAct);
            #if (VPINFO_ENABLE == TRUE)
            gBufVpInfo[alocBufIdx].vpInfo = vpInfo;
            #endif
        }

        buffInfo.bufIdx   = alocBufIdx;
        buffInfo.ofst     = tPlmtPaa.ofst;
        pMsg->wr.bufIdx[wdrCnt] = buffInfo.bufIdx;
        if (wdrCnt == 0)
        {
            pMsg->wr.bufOfst  = tPlmtPaa.ofst;
        }
        pMsg->wr.wdrCnt++;

        // cross pu or not
        pPba->paaL        = tPlmtPaa;
        pPba->paaL.ru     = ru;
        #if (VPINFO_ENABLE == TRUE)
        pPba->paaL.plCnt  = vpCnt;
        pPba->plBmp       = VPINFO_TO_PL_BMP(vpInfo);
        #endif
        pPba->puIdx       = plmPU;

        Aux_t *pAuxBuf    = &gAuxDtcmBuff[AUXBUF_OFST(stream, tPlmtPaa.ofst)];
        pAuxBuf->wr.laa  = laa;
        pAuxBuf->wr.nsId = nsId;
        /////////////////////////////////////////
        if (nb == 1)
        {
            pMsg->xferEntry.nb = 1;
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d.%d laa|%X sru.pu.ofst|%X.%3d.%2d RMW 4kkkk Get4k\n"
                , pMsg->xferEntry.hostCmdId, msgIdx, laaType, laa, pPba->paaL.ru, pPba->puIdx, tPlmtPaa.ofst));
            RMW_MGR_SET(msgIdx, laaType);
            RMW_MGR_STRM(msgIdx, laaType) = stream;
            RMWrite_Get4k(msgIdx, laaType);
            sLaaofst = 0;
            eLaaofst = 0;
        }
        else
        {
            #if (MULTI_CHUNK_ENABLE == TRUE)
            pMsg->xferEntry.nb = BYTE_MASK;
            #else
            pMsg->xferEntry.nb = WORD_MASK;
            #endif
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d.%d laa|%X sru.pu.ofst|%X.%3d.%2d RMW Get4k\n"
                , pMsg->xferEntry.hostCmdId, msgIdx, laaType, laa, pPba->paaL.ru, pPba->puIdx, tPlmtPaa.ofst));
            RMW_MGR_SET(msgIdx, laaType);
            if (laaType == startLaa)
            {
                sLaaofst = 0;
            }
            else
            {
                RMW_MGR_BUFOFST(msgIdx, laaType) = tPlmtPaa.ofst;//re assign ofst
                eLaaofst = 0;
            }
            RMW_MGR_STRM(msgIdx, laaType) = stream;
            RMWrite_Get4k(msgIdx, laaType);
        }

        if ((1 + tPlmtPaa.ofst) >= puSize)
        {
            P2L_UpdatePba(plmtID, plmtMgr, ru, stream);
            // fill PBA
            buffInfo.cnt = puSize - tPlmtPaa.ofst;

            MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
            gBuffEntry[buffInfo.bufIdx].sts = BUF_STS_FLUSH;

            plmtBufMgr->alocIdx = BUF_NULL_START;
            plmtMgr->paaL.ofst  = 0;
            PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);
            tPlmtPaa = plmtMgr->paaL;
            plmPU = plmtMgr->puIdx;

            BIT_SET(flushBmp, BIT(wdrCnt));
        }
        else
        {
            buffInfo.cnt   = 1;
            tPlmtPaa.ofst += buffInfo.cnt;
        }
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d.%d Insert laa|%X cnt|%d buf.ofst|%3d.%d\n", pMsg->xferEntry.hostCmdId, msgIdx, laaType, laa, buffInfo.cnt, buffInfo.bufIdx, buffInfo.ofst));
        BUFFER_INSERT_LAA((buffInfo.bufIdx * CACHE_FLUSH_ONE_DIE_CNT + buffInfo.ofst), laa, buffInfo.cnt);
        if (eLaaofst)
        {
            laa = laaStart + nb -1;
            laaType = endLaa;
        }
        pPba->paaCnt = buffInfo.cnt;

        #if (MULTI_WRITE_CH_ENABLE == ENABLE)
        gWrBufInfo[buffInfo.bufIdx].infRCnt++;
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d Buf|%3d InfR+|%d\n", pMsg->xferEntry.hostCmdId, buffInfo.bufIdx, buffInfo.cnt));
        #endif
        wdrCnt++;
        pPba++;
        #if (ENABLE_GC == TRUE)
        if (gcCheckPuAct) GC_AddQosCnt(QOS_HOST_CHECK, buffInfo.cnt);
        #endif
    }

    plmtMgr->paaL            = tPlmtPaa;
    pMsg->xferEntry.ioWt.wXferWait  = TRUE;

    pMsg->wr.wdrCnt     = wdrCnt;
    pMsg->wr.flushBmp   = flushBmp;
    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d Eidx|%d wdr.srv|%d.%d flush|%X----End\n", pMsg->xferEntry.hostCmdId, entryIdx, pMsg->wr.wdrCnt, pMsg->wr.srvdLaaCnt, pMsg->wr.flushBmp));
    if (CHK_RMW_MGR_BMP(msgIdx))
    {
        pMsg->xferEntry.ioWt.noXfer = TRUE;
        // D_PRINTF("return 7777 M.T|%3d wDma|%d Pop Proc\n", msgIdx, pMsg->xferEntry.ioWt.waitDma);
        return ((pMsg->xferEntry.ioWt.waitDma)? BMSG_CMD_SPECIAL_CASE : BMSG_CMD_COMPLETE);
    }
    if (pMsg->xferEntry.ioWt.trimFree == TRUE)
    {
        BufferMsg_PopHead(BMSG_POOL_WAIT_PROC);
        Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] M.T|%3d.%d update 22\n", msgIdx, laaType));
        Buffer_TrimPushL2pUpdate(pMsg);
        return BMSG_CMD_HALT;
    }
    return BMSG_CMD_FREE;
}

static tBMSG_CMD_STATUS Buffer_TrimMcod(MsgRW_t *pMsg)
{
    FioTrimFmt_t*   data = (FioTrimFmt_t*)((uint32_t)NvmeCmd_GetTrimBufferPointer(pMsg->xferEntry.hostCmdId));
    uint32_t entryIdx   = pMsg->wr.srvdLaaCnt;
    uint64_t lbaStart   = data[entryIdx].lbaStart;
    uint64_t lbaLen     = data[entryIdx].lbaLen;
    uint32_t laaStart, sLaaofst, lba_end, eLaaofst, nb, laa, trimdiv;
    bool procFillup = FALSE;

    if (lbaLen)
    {
        laaStart   = (uint32_t)(lbaStart >> 3);
        sLaaofst   = lbaStart & 0x7;
        lba_end    = (sLaaofst + lbaLen) & 7;
        eLaaofst   = (lba_end == 0) ? 0 : (8 - lba_end);
        nb         = ((lbaStart + lbaLen + 7) >> 3) - laaStart;
        trimdiv    = pMsg->xferEntry.ioWt.trimdiv;
        laa        = laaStart;
        procFillup = (sLaaofst || eLaaofst) ? TRUE : FALSE;
    }
    if (procFillup == FALSE)
    {
        if (++ pMsg->wr.srvdLaaCnt >= pMsg->xferEntry.totalNlb)
        {
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d Eidx.Ecnt|%d.%d no unalign entry push free\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), entryIdx, pMsg->xferEntry.totalNlb));
            IpcTrimCmd_t *pEntry;
            if ((pEntry = (void *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t))) != NULL)
            {
                pEntry->dw[0] = BUFF2LUT_TRIM_DW0(cLutOpTrimUnalign, pMsg->xferEntry.hostCmdId, 0, 0, 0, 0, 0);
                HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t));
                Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d Send to Lut...\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg)));
                gUATrimCnt --;
                return BMSG_CMD_FREE;
            }
            else
            {
                pMsg->wr.srvdLaaCnt --;
                return BMSG_CMD_HALT;
            }
        }
        pMsg->xferEntry.ioWt.trimdiv = 0;
        return BMSG_CMD_HALT;
    }
    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d Eidx.Ecnt|%d.%d lbaS.len|%X%X.%X%X -> laaS.sofst.eofst|%X.%d.%d nb|%d ---Start\n"
    , pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg), entryIdx, pMsg->xferEntry.totalNlb
    , U64_TO_U32_H(lbaStart), U64_TO_U32_L(lbaStart), U64_TO_U32_H(lbaLen), U64_TO_U32_L(lbaLen), laaStart, sLaaofst, eLaaofst, nb));
    if (trimdiv == 0)
    {
        pMsg->xferEntry.nb = nb;
        pMsg->xferEntry.laa = laaStart;
        pMsg->xferEntry.ioWt.sLaaofst = sLaaofst;
        pMsg->xferEntry.ioWt.eLaaofst = eLaaofst;
        if (sLaaofst)
            laa = laaStart;
        else if (eLaaofst)
            laa = laaStart + nb - 1;
        else
            ASSERT(0);
    }
    else
    {
        // D_PRINTF("Reconti CID|%3d M.T|%3d\n", pMsg->xferEntry.hostCmdId, GET_MSG_IDX_FROM_PTR(pMsg));
        if ((sLaaofst) && (eLaaofst))
        {
            sLaaofst = 0;
            laa = laaStart + nb - 1;
        }
        else
            ASSERT(0);
    }

    while (sLaaofst || eLaaofst)
    {
        IpcIOMsg_t* pEntry;
        uint32_t qid = cBufferData0_SqIoCmd + (GET_MSG_IDX_FROM_PTR(pMsg) & 1);//by buffer msgidx
        if ((pEntry = (IpcIOMsg_t *)HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[qid], sizeof(IpcIOMsg_t))) != NULL)
        {
            pEntry->xferEntry.opCode    = cLutOpTrimUnalign;
            pEntry->xferEntry.hostCmdId = GET_MSG_IDX_FROM_PTR(pMsg);//buffer msgidx
            pEntry->xferEntry.totalNlb  = pMsg->xferEntry.hostCmdId;//CID
            pEntry->xferEntry.laa       = laa;
            pEntry->xferEntry.nsId      = pMsg->xferEntry.nsId;
            pEntry->xferEntry.direction = cXferH2d;
            if ((trimdiv == 0) && (sLaaofst))
            {
                sLaaofst = 0;
                if (eLaaofst)
                {
                    laa = laaStart + nb - 1;
                }
            }
            else if (eLaaofst)
            {
                eLaaofst = 0;
            }
            trimdiv ++;
            pMsg->xferEntry.ioWt.trimdiv = trimdiv;
            HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[qid], sizeof(IpcUpdtL2P_t));
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_B] UA CID|%3d M.T|%3d Eidx|%d Send to Data[%d] MCOD Insert LAA|%X S.E|%d.%d div|%d\n", pMsg->xferEntry.hostCmdId, pEntry->xferEntry.hostCmdId, entryIdx, (qid - cBufferData0_SqIoCmd), pEntry->xferEntry.laa, pMsg->xferEntry.ioWt.sLaaofst, pMsg->xferEntry.ioWt.eLaaofst, pMsg->xferEntry.ioWt.trimdiv));
            if (nb == 1) break;
        }
        else
        {
            pMsg->xferEntry.ioWt.trimdiv = trimdiv;
            return BMSG_CMD_HALT;
        }
    }
    pMsg->xferEntry.ioWt.trimchk = TRUE;
    return BMSG_CMD_COMPLETE;
}
#endif

static tBMSG_CMD_STATUS Buffer_Trim(MsgRW_t *pMsg)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
    uint16_t ssdIdx, cmdIndex, numberOfRanges;
    uint32_t transferSize;
    uint64_t startAddr, endAddr, wBufAddr;
    NvmeHwIoCmd_t *pHwIocmd;

    cmdIndex = pMsg->xferEntry.hostCmdId;
    pHwIocmd = (NvmeHwIoCmd_t *)&rNvmeHwIoCmd[cmdIndex];
    // 1. Get transfer size
    numberOfRanges = pMsg->xferEntry.nb + 1;
    // transferSize = ALIGN_CEIL_U64(numberOfRanges * sizeof(NvmeIoDsmRangeDefinition_t), 4096);
    transferSize = numberOfRanges * sizeof(NvmeIoDsmRangeDefinition_t);
    ssdIdx = GET_W_SSDIDX_FROM_CMDID(cmdIndex);

    pMsg->xferEntry.ioTrim.wunc = 0;
    pMsg->xferEntry.ioTrim.trimBufAddr = (uint32_t)NvmeCmd_GetTrimBufferPointer(cmdIndex);
    wBufAddr = pMsg->xferEntry.ioTrim.trimBufAddr;

    // Debug_Log(cLogCommon, cLogInfo, ("[Trim] CID|%3d BUF|0x%x Size|0x%x\n", cmdIndex, (uint32_t)wBufAddr, transferSize));
    // if ((rNvmeHwIoCmd[cmdIndex].PRP2_HI || rNvmeHwIoCmd[cmdIndex].PRP2_LO) || (rNvmeHwIoCmd[cmdIndex].PRP1_LO & 0x3FF))
    // {
    //     Debug_Log(cLogCommon, cLogInfo, ("[Trim](%d) PRP|%x.%x.%x.%x\n",
    //         cmdIndex,
    //         rNvmeHwIoCmd[cmdIndex].PRP1_HI, rNvmeHwIoCmd[cmdIndex].PRP1_LO,
    //         rNvmeHwIoCmd[cmdIndex].PRP2_HI, rNvmeHwIoCmd[cmdIndex].PRP2_LO));
    // }
    uint32_t hPgSizeMask = (1 << (12 + rNvmeController.controller[0].CC.b.MPS)) - 1; // vfId
    uint32_t cmdPrp1Low  = pHwIocmd->PRP1_LO;
    uint32_t prp1Offset  = cmdPrp1Low & hPgSizeMask;
    uint32_t bufferOffset = 0;

    if ((prp1Offset + transferSize) < hPgSizeMask)
    {
        // D_PRINTF("PRP1L %x -> %x\n", cmdPrp1Low, (cmdPrp1Low & (~hPgSizeMask)));
        pHwIocmd->PRP1_LO = cmdPrp1Low & (~hPgSizeMask);
        // bufferOffset = prp1Offset;
        pMsg->trim.buffOfst = prp1Offset;
    }

    startAddr = (wBufAddr >> 2);
    endAddr = (wBufAddr + ((hPgSizeMask + 1) >> 2) - 1);

    NvmeSsd_t tSsdTable =
        {
            .startAddress = U64_TO_U32_L(startAddr),
            .endAddress = U64_TO_U32_L(endAddr),
            .w3 = {
                .SUBSEG_STARTADDR1 = U64_TO_U32_H(startAddr),
                .SUBSEG_ENDADDR1 = U64_TO_U32_H(endAddr)}};
    // tSsdTable.startAddress = U64_TO_U32_L(startAddr);
    // tSsdTable.endAddress = U64_TO_U32_L(endAddr);
    // tSsdTable.w3.SUBSEG_STARTADDR1 = U64_TO_U32_H(startAddr);
    // tSsdTable.w3.SUBSEG_ENDADDR1 = U64_TO_U32_H(endAddr);


    // rNvmeHwIoCmd[cmdIndex].dw0.b.RM     = cXferFwll;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.RWMODE = cXferH2d;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.BWDONE = 0;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.CD     = 1;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.IT     = 0;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.MC     = 0;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.WM     = cXferFwll;
    // rNvmeHwIoCmd[cmdIndex].dw0.b.LBAF = cDeviceDataFormatHostTrim;
    // uint32_t tempVal = pHwIocmd->dw0.all;
    // D_PRINTF("rNvme ID|%d DW0|%d\n", cmdIndex, tempVal);
    // pHwIocmd->dw0.all = ((cXferH2d << 1) | (1 << 3) | (cXferFwll << 13) | (1 << 20) | (1 < 11));

    // pHwIocmd->dw0.all |= ((cXferH2d << 1) | (1 << 11) | (cXferFwll << 13) | (cDeviceDataFormatHostTrim << 16));
    // Make sure CD=0, WC=0
    NvmeHwIoCmdDw0_t hwIocmdDw0 =
    {
        .b = {
            .LBAF = cDeviceDataFormatHostTrim,
            .JU = 1,
            .RWMODE = 1}
    };

    pHwIocmd->dw0.all    = hwIocmdDw0.all;
    pHwIocmd->dw11.b.NRB = 1;

    MEM_COPY(&(gSsdTable[ssdIdx].word3_all16), &(tSsdTable.word3_all16), (sizeof(NvmeSsd_t) - sizeof(uint16_t)));

    gXferID2MsgID[cmdIndex] = GET_MSG_IDX_FROM_PTR(pMsg);
    HalNvme_TransferTrimCmdDataByFwia(cmdIndex, ssdIdx, gFwiaBufferFwllSqMgr);

    return cmdStatus;
}

static tBMSG_CMD_STATUS Buffer_Wunc(MsgRW_t *pMsg)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;

    pMsg->xferEntry.ioTrim.trimBufAddr = (uint32_t)NvmeCmd_GetTrimBufferPointer(pMsg->xferEntry.hostCmdId);
    pMsg->xferEntry.ioTrim.entryCnt = 1;
    pMsg->xferEntry.rand4k = 0;
    pMsg->xferEntry.ioTrim.reqCnt = 0;
    pMsg->xferEntry.ioTrim.wunc = 1;
    pMsg->xferEntry.opCode = cLutOpTrim;

    // Issue trim to LUT
    IpcTrimCmd_t *pEntry;
    if ((pEntry = (void *)HalIpcc_RequestProducerQueueEntry(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t))) != NULL)
    {
        pEntry->dw[0] = BUFF2LUT_TRIM_DW0(cLutOpTrim, pMsg->xferEntry.hostCmdId, 0, 1, 0, pMsg->xferEntry.nsId, 0);
        pEntry->dw[1] = BUFF2LUT_TRIM_DW1(pMsg->xferEntry.ioTrim.trimBufAddr);
        pEntry->dw[2] = BUFF2LUT_TRIM_DW2(1);
        pEntry->dw[3] = 0;
        // D_PRINTF("WUNC[%d]R4k[%d]Buf[%x]E[%d]\n", pMsg->xferEntry.hostCmdId, pMsgxferEntry.rand4k, pMsg->xferEntry.ioTrim.trimBufAddr, pMsg->xferEntry.ioTrim.entryCnt);
        HalIpcc_UpdateProducerQueueWrPtr(gBufferIpccSqMgr[cBufferLut_SqIoCmd], sizeof(IpcTrimCmd_t));
        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t *)pMsg);
    }
    else
    {
        BufferMsg_PushTail(BMSG_POOL_WAIT_IPCC, (BufferMsg_t *)pMsg);
    }

    return cmdStatus;
}

static tBMSG_CMD_STATUS Buffer_NsidRoot(MsgRW_t *pMsg)
{
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_COMPLETE;
    return cmdStatus;
}

#if TCG_ENABLE
static void Buffer_TcgClearLaa(uint32_t nsId, uint32_t laa, uint32_t len)
{
    uint64_t addr;
    uint64_t size;
    uint32_t fragId, fragEntry;
    uint32_t pattern = DWORD_MASK;

    fragEntry = FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT);
    fragId    = FTL_TCG_FRAG + (laa >> FTL_ENTRY_COUNT_BIT);
    addr      = FTL_PBA_ADDR(fragId, fragEntry);
    size      = len * sizeof(uint32_t);
    Buffer_ProcMemSet(addr, size, pattern);
}
DRAM_CODE static tBMSG_CMD_STATUS Buffer_TcgWriteLaa(BufferMsg_t *pMsg)
{
    PlmtBufMgr_t *plmtBufMgr;
    PlacementMgr_t *plmtMgr;
    WrBuffInfo_t buffInfo;
    FioReq_t *pReq;
    Pba_t pPba;
    TraceLogAllocRUInfo_t TraceLogAllocRUInfo = {0};
    uint32_t plmtID, gcCheckPuAct;
    uint32_t alocBufIdx, ru, plmPU, nsId = FTL_TCG_NSID;
    uint32_t stream, puSize, flushBmp, msgIdx;
    uint32_t laaS     = pMsg->ipcParam[1] & 0xFFFF;
    uint32_t laaCnt   = pMsg->ipcParam[1] >> 16;
    uint8_t* pBuffer  = (uint8_t*)pMsg->ipcParam[2];   // M7 DDR address
    uint32_t bitmap   = pMsg->ipcParam[3];
    uint32_t clearAll = pMsg->ipcParam[4];
    uint32_t* pWaitAllDone = &(pMsg->ipcParam[6]);
    uint32_t currLaa, finalLaa;
    uint32_t cnt;

    //D_PRINTF("[BUFF] TCG WRITE T|%8X LaaS|%4X Cnt|%4X BMP|%8X pBuffer|%8X\n", clearAll, laaS, laaCnt, bitmap, pBuffer);
    if (smTcgUpdate)
    {
        if(smTcgUpdate == cRuTcgComplete)
        {
            D_PRINTF("[BUFF] TCG WRITE CPL IDX|%3d\n", GET_MSG_IDX_FROM_PTR(pMsg));
            smTcgUpdate = cRuTcgIdle;
            MEM_CLR(gTcgWriteBuff, ALIGN_CEIL(sizeof(TcgUpdateInfo), 8));
            return BMSG_CMD_FREE;
        }
        return BMSG_CMD_HALT;
    }
    gcCheckPuAct = GC_CHK_ACT();
    // LUT Return
    // if(gFtlMsbEnable)
    // {
    //     if(gGcStateInfo.weight.gcByPass) return BMSG_CMD_HALT;
    //     if(gcCheckPuAct)
    //     {
    //         gGcStateInfo.weight.gcCnt = gGcStateInfo.weight.gcThresholdCnt;
    //     }
    //     if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) return BMSG_CMD_HALT;
    // }
    if (gcCheckPuAct)
    {
        if (GC_CheckQos(QOS_HOST_CHECK) == FALSE)
        {
            #if (GC_PERF_MONITOR)
            gGcPerfMon.qosHostByPassCnt++;
            #endif
            return BMSG_CMD_HALT;
        }
    }

    if (clearAll)
    {
        // todo: Clear
        // bit0: MBR      128MB
        // bit1: DS       10.125MB
        // bit2: temp MBR 128MB
        // bit3: temp DS  10.125MB


        //#define FTL_TCG_MBR_LAA             (0)
        //#define FTL_TCG_DS_LAA              (FTL_TCG_MBR_LAA + FTL_MBR_LAA_CNT)         //32768
        //#define FTL_TCG_TEMP_MBR_LAA        (FTL_TCG_DS_LAA + FTL_DS_LAA_CNT)           //32768 + 2592
        //#define FTL_TCG_TEMP_DS_LAA         (FTL_TCG_TEMP_MBR_LAA + FTL_MBR_LAA_CNT)    //32768 + 2592 + 32768
        //#define FTL_MBR_LAA_CNT             (32768)
        //#define FTL_DS_LAA_CNT              (2592)

        uint64_t addr;
        uint64_t size;
        uint32_t pattern = DWORD_MASK;


        if (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] == 0) return BMSG_CMD_HALT;

        if (bitmap & B_0)
        {
            Buffer_TcgClearLaa(nsId, FTL_TCG_MBR_LAA, FTL_MBR_LAA_CNT);
        }
        if (bitmap & B_1)
        {
            Buffer_TcgClearLaa(nsId, FTL_TCG_DS_LAA, FTL_DS_LAA_CNT);
        }
        if (bitmap & B_2)
        {
            Buffer_TcgClearLaa(nsId, FTL_TCG_TEMP_MBR_LAA, FTL_MBR_LAA_CNT);
        }
        if (bitmap & B_3)
        {
            Buffer_TcgClearLaa(nsId, FTL_TCG_TEMP_DS_LAA, FTL_DS_LAA_CNT);
        }
        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
        smTcgUpdate      = cRuTcgComplete;
        *pWaitAllDone    = FALSE;
        smTcgRdWrLaaDone = TRUE;
        return BMSG_CMD_HALT;
    }
    else
    {
        if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] <= FIO_INTER_RSVD_CNT) return BMSG_CMD_HALT;

        flushBmp   = pMsg->ipcParam[5];
        nsId       = FTL_TCG_NSID;
        stream     = HOST_STREAM_ID_4K;
        plmtID     = PLMTID(CURR_PLMT_PU_ID, stream);
        plmtMgr    = &PLMTMGR(plmtID);
        plmtBufMgr = &PLMT_BUFFMGR(plmtID);
        plmPU      = plmtMgr->puIdx;
        msgIdx     = GET_MSG_IDX_FROM_PTR(pMsg);

        if ((plmtBufMgr->alocIdx) && (gWrBufInfo[plmtBufMgr->alocIdx].infRCnt)) return BMSG_CMD_HALT;

        PaaL_t tPlmtPaa = plmtMgr->paaL;

        gTcgWriteBuff->totalCnt = laaCnt;
        laaS += gTcgWriteBuff->issueCnt;
        currLaa = laaS;
        bitmap = bitmap >> gTcgWriteBuff->issueCnt;

        // D_PRINTF("[TCGW] T|%8X LaaS|%4X Cnt|%4X BMP|%8X pBuffer|%8X \n", clearAll, laaS, laaCnt, bitmap, pBuffer);
        // D_PRINTF("[TCGW] Msg|%3d T.I.D|%2d.%2d.%2d\n", msgIdx, gTcgWriteBuff->totalCnt, gTcgWriteBuff->issueCnt, gTcgWriteBuff->doneCnt);

        while(gTcgWriteBuff->issueCnt < laaCnt)
        {
            if (tPlmtPaa.ru == INVALID_RU)
            {
                if (!gEraseMgr.eraseDoneCnt)
                {
                    plmtMgr->paaL     = tPlmtPaa;
                    pMsg->ipcParam[5] = flushBmp;
                    return BMSG_CMD_HALT;
                }

                plmtMgr->paaL.ru = PlmtCtrl_AllocateRU(plmtID, stream);
                tPlmtPaa         = plmtMgr->paaL;
                plmPU            = plmtMgr->puIdx;

                Debug_Log(cLogMediaBuffer, cLogInfo, ("[PLMT] SRU|0x%4X VPC|%3d %1s A|%4d EC|%d\n",
                    tPlmtPaa.ru, gBadDieInfo[stream].maxDieCnt, gRuType[stream], PU_AVAILABLE_RU_CNT(), SRU_NODE_EC(plmtMgr->paaL.ru)));

                //Tracelog
                #if (BUF_TRACELOG_ENABLE == TRUE)
                TraceLogAllocRUInfo.paaLru   = tPlmtPaa.ru;
                TraceLogAllocRUInfo.DieCnt   = gBadDieInfo[stream].maxDieCnt;
                if (strcmp(gRuType[stream], "H") == 0)   TraceLogAllocRUInfo.RuType = 0;
                else                                     TraceLogAllocRUInfo.RuType = 1;
                // TraceLogAllocRUInfo.RuType   = gRuType[stream] - ' ' + 32;
                TraceLogAllocRUInfo.RuCnt    = PU_AVAILABLE_RU_CNT();
                TraceLogAllocRUInfo.eraseCnt = SRU_NODE_EC(plmtMgr->paaL.ru);

                TRACELOG_RECORD_INFO(cTrAllocRu, &TraceLogAllocRUInfo, sizeof(TraceLogAllocRUInfo_t));
                #endif


                #if (ENABLE_GC == TRUE)
                PlmtCtrl_CheckGcTrigger();
                #endif
            }

            #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
            if ((gRaidReqInfo->reqCnt[RAID_REQ_POOL_FREE] <= 2))
            {
                plmtMgr->paaL     = tPlmtPaa;
                pMsg->ipcParam[5] = flushBmp;
                return BMSG_CMD_HALT;
            }
            #endif

            alocBufIdx = plmtBufMgr->alocIdx;

            if ((alocBufIdx == BUF_NULL_START) && (gFastWriteBufBmp == 0) && (gWrBufCnt == 0))
            {
                PlmtCtrl_CheckHoldBuf(plmPU);
                plmtMgr->paaL     = tPlmtPaa;
                pMsg->ipcParam[5] = flushBmp;
                return BMSG_CMD_HALT;
            }

            if ((XOR_CQ_FREE_FASTPEEK() < BUFF_DMAC_RSVD_CNT) || (gTaaCnt < BUFF_TAA_RSVD_CNT))
            {
                plmtMgr->paaL     = tPlmtPaa;
                pMsg->ipcParam[5] = flushBmp;
                return BMSG_CMD_HALT;
            }
            if (flushBmp)
            {
                plmtMgr->paaL     = tPlmtPaa;
                pMsg->ipcParam[5] = flushBmp;
                return BMSG_CMD_HALT;
            }

            ru      = tPlmtPaa.ru;
            #if (VPINFO_ENABLE == TRUE)
            puSize  = plmtMgr->validPlInfo[plmPU].cnt * TLC_VALID_ADU_PER_PL;
            #else
            puSize  = MAX_AU_CNT_PER_WL;
            #endif

            if (alocBufIdx == BUF_NULL_START)
            {
                alocBufIdx = BUFFER_ALLOC(plmtBufMgr, ((tPlmtPaa.page << RU_BITS) | ru), plmPU, gcCheckPuAct);
                #if (VPINFO_ENABLE == TRUE)
                gBufVpInfo[alocBufIdx].vpInfo = plmtMgr->validPlInfo[plmPU].vpInfo;
                #endif
            }

            buffInfo.bufIdx  = alocBufIdx;
            buffInfo.ofst    = tPlmtPaa.ofst;
            pPba.paaL        = tPlmtPaa;
            pPba.paaL.ru     = ru;
            #if (VPINFO_ENABLE == TRUE)
            pPba.paaL.plCnt  = plmtMgr->validPlInfo[plmPU].cnt;
            pPba.plBmp       = plmtMgr->validPlInfo[plmPU].bmp;
            #endif
            pPba.puIdx       = plmPU;
            pPba.paaCnt      = 1;

            Aux_t *pAuxBuf    = &gAuxDtcmBuff[AUXBUF_OFST(stream, tPlmtPaa.ofst)];
            Aux_t  auxTemp    = {0};

            // 1. job done, return ONE ipcc to admin with opcode cAdminOpTcgRdWrLaaDone
            finalLaa = currLaa + ((bitmap & 0x1) ? TCG_MBRDS_LAA_CNT : 0);
            if (gTcgWriteBuff->issueCnt == 0)
            {
                D_PRINTF("[TCGW] T|%8X LaaS|%4X Cnt|%4X BMP|%8X pBuffer|%8X \n", clearAll, laaS, laaCnt, bitmap, pBuffer);
                D_PRINTF("[BUFF] TCG BMP|%1d FLaa|%4X CLaa|%4X BufIdx|%d SRU|%4X P|%4X PU|%3X O|%2d\n",
                    (bitmap & 0x1), finalLaa, currLaa, alocBufIdx, ru, pPba.paaL.page, pPba.puIdx, tPlmtPaa.ofst);
            }
            bitmap   = bitmap >> 1;
            currLaa++;

            pAuxBuf->wr.laa   = finalLaa;
            auxTemp.wr.nsId   = nsId;
            pAuxBuf->all32[1] = auxTemp.all32[1];
            gTcgWriteBuff->laa[gTcgWriteBuff->issueCnt] = finalLaa;
            gTcgWriteBuff->pba[gTcgWriteBuff->issueCnt] = pPba;
            XorCQJobInfo_t* pXorJob = NULL;
            Error_t error = HalXor_ProcReq(cXorCopyCmd, (U64)(pBuffer + (4096 * gTcgWriteBuff->issueCnt)), 0, (U64)WBUFF_ADDR(buffInfo.bufIdx, buffInfo.ofst, stream), (U32)(4096), 1, 0, 0, 0, 0, cXorLinearAddressMode, 0, Buffer_ProcTcgWriteXorCb);

            pXorJob = xorTrkInfo.tail[XOR_CQ_POOL_WAIT];
            pXorJob->jobParam.callBackArg[0] = msgIdx;
            pXorJob->jobParam.callBackArg[1] = buffInfo.bufIdx;
            gTcgWriteBuff->issueCnt++;
            *pWaitAllDone = TRUE;

            SRU_NODE_TCG(ru) = cRuTcgInuse;

            if ((tPlmtPaa.ofst + 1) >= puSize)
            {
                P2L_UpdatePba(plmtID, plmtMgr, ru, stream);
                MEM_COPY(AUXBUF_ADDR(buffInfo.bufIdx, 0), &gAuxDtcmBuff[AUXBUF_OFST(stream, 0)], sizeof(Aux_t) * puSize);
                gBuffEntry[buffInfo.bufIdx].sts = BUF_STS_FLUSH;
                buffInfo.cnt = 1;
                plmtBufMgr->alocIdx = BUF_NULL_START;
                plmtMgr->paaL.ofst  = 0;
                PlmtCtrl_GetFreePage(plmtMgr, plmtID, stream, TRUE);
                tPlmtPaa = plmtMgr->paaL;
                plmPU    = plmtMgr->puIdx;
                flushBmp = gTcgWriteBuff->issueCnt;
            }
            else
            {
                buffInfo.cnt = 1;
                tPlmtPaa.ofst++;
            }

            //MCOD
            BUFFER_INSERT_LAA((buffInfo.bufIdx * CACHE_FLUSH_ONE_DIE_CNT + buffInfo.ofst), finalLaa, buffInfo.cnt);

            #if (ENABLE_GC == TRUE)
            if (gcCheckPuAct) GC_AddQosCnt(QOS_HOST_CHECK, buffInfo.cnt);
            #endif
        }
        plmtMgr->paaL     = tPlmtPaa;
        pMsg->ipcParam[5] = flushBmp;
    }
    smTcgUpdate++;
    return BMSG_CMD_HALT;
}
#endif

static tBMSG_CMD_STATUS Buffer_PurgeMpPreformat(IpcAdminCmdEntry_t *pMsg)
{
    void* pEntry = NULL;
    tBMSG_CMD_STATUS cmdStatus = BMSG_CMD_POSTPONE;
    IpcAdminStatusEntry_t buf2AdminMsg = {0};

    buf2AdminMsg.pCallBack  = pMsg->pCallBack;
    buf2AdminMsg.hostCmdId  = pMsg->hostCmdId;
    buf2AdminMsg.clusterId  = (_CLUSTER_);
    buf2AdminMsg.coreId     = (_CORE_);

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        // Clear FTL Data
        D_PRINTF("[BUFF] PurgeMpPreformat\n");
        BufMgr_VarInit(1);
        SYSINFO->d.FtlData.d.PorQbtTag  = FALSE;
        SYSINFO->d.FtlData.d.SporPbtTag = FALSE;
        RuManager_GlobalVarInit(1);
        PlmtCtrl_GlobalVarInit(1);
        P2l_GlobalVarInit(1);
        P2L_FlushJobInit();
        Raid_ReqInitNoAlloc();
        GC_GlobalVarInit(1);
        ACR_GlobalVarInit(1);
        GC_WlInit();
        gCurrFreeSru = PU_POOL_HEAD(SRU_PU_ID, RU_STATE_FREE);
        D_PRINTF("[BUFF] Clear FTL Data\n");

        MEM_COPY(pEntry, &buf2AdminMsg, sizeof(IpcAdminStatusEntry_t));
        HALIPCC_UPDT_PQ_WR_PTR(gBufferIpccSqMgr[cBufferAd_SqCpl], sizeof(IpcAdminStatusEntry_t));

        BufferMsg_PushTail(BMSG_POOL_FREE, (BufferMsg_t*)pMsg);
        cmdStatus = BMSG_CMD_COMPLETE;
    }

    return cmdStatus;
}

static tBMSG_CMD_STATUS Buffer_Format(IPCCEx2Buffer_t* pMsg)
{
    if (pMsg->nsId == DWORD_MASK)
    {
        for (uint32_t nsId = 0; nsId < SUP_NUM_OF_NAMESPACES; nsId++)
        {
            PlmtCtrl_SetZeroBuffer(nsId, pMsg->dw10);
        }
    }
    else
    {
        PlmtCtrl_SetZeroBuffer(pMsg->nsId, pMsg->dw10);
    }

    return BMSG_CMD_FREE;
}
