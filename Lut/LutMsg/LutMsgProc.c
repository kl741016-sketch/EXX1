//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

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
#include "HalIrqGic.h"
#include "LutMsg.h"
#include "Fio.h"

#include "LutMsgProc.h"

#include "Taa.h"
#include "LutProcessorIpc.h"
#include "LutMain.h"
#include "Ftl.h"
#include "CmdRel.h"
#include "MemIo.h"
#include "FirmwareConfig.h"
// #include "PlacementCtrl.h"

#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "Multichunk.h"
#include "NvmeFetchCmd.h"
#include "SharedVarsSoc.h"
#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "SerialFlash.h"
#include "SharedVarsApi.h"

#include "BufMgr.h"
#include "miniReclainUnitManager.h"
#include "reclainUnitManager.h"
#include "Trim.h"

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    #include "Raid.h"
#endif
#include "DebugDumpFlush.h"
#include "Purge.h"
#include "SsLog.h"
#if (PLP_SERVICE_TEST)
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "HalNvmeController.h"
#endif

#if (NPD_FEATURE_ENABLE)
#include "Npd.h"
#endif
#include "WorkLoadLogFlush.h"
#include "Telemetry.h"
#include "RegPmu.h"

#if (ENABLE_GC == TRUE)
#include "Gc.h"
#endif
#include "Acr.h"
#include "TraceLogRecord.h"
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
static tFMSG_CMD_STATUS LutMsg_UpdateL2P(MsgUpdtL2P_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_NotSupport(LutMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_Trim(MsgTrim_t *pMsg);
#if (TRIM_UNALIGN_ENABLE == TRUE)
static tFMSG_CMD_STATUS LutMsg_TrimUnalign(MsgTrim_t *pMsg);
#endif
static tFMSG_CMD_STATUS LutMsg_SI(MsgSI_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_ShutDown(LutAdminCmdMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_Directive(LutDirectiveMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_Format(LutAdminCmdMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_LogPage(LutMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_NandBlockMgr(LutMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_PatrolCycleTime(LutMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_UpdateVac(MsgUpdtVac_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_SendCq(MsgSendCq_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_LogPagePU(IpcAdminCmdEntry_t* pMsg);
#if CO_SUPPORT_SANITIZE
static tFMSG_CMD_STATUS LutMsg_SanitizePattern(MsgSanitize_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_SanitizeDealloc(MsgSanitize_t* pMsg);
#endif
#if CO_SUPPORT_LOGPAGE_SMART
static tFMSG_CMD_STATUS LutMsg_SmartOp(MsgSmart_t* pSmartCmd);
#endif
static tFMSG_CMD_STATUS LutMsg_AbortCmd(MsgUpdtL2P_t* pMsg);
#if (NPD_FEATURE_ENABLE)
static tFMSG_CMD_STATUS LutMsg_NpdPatrolReadOp(NpdMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_NpdRefreshOp(NpdMsg_t* pMsg);
#endif

static tFMSG_CMD_STATUS LutMsg_telemetry(IpcAdminCmdEntry_t* pTelemetryCmd);
static tFMSG_CMD_STATUS LutMsg_VUC(IpcAdminCmdEntry_t* pVendorUniqueCmd);
static tFMSG_CMD_STATUS LutMsg_telemetryCtrl(IpcAdminCmdEntry_t* pTelemetryCmd);
#if (PLP_SERVICE_TEST)
static tFMSG_CMD_STATUS LutMsg_HostGetLbaStatus(MsgGetLba_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_HostGetLogLbaStatus(MsgLbaStatusInfo_t* pMsg);
#endif

#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
static tFMSG_CMD_STATUS LutMsg_DebugFeature(LutMsg_t* pMsg);
#endif
static tFMSG_CMD_STATUS LutMsg_FwCommit(LutMsg_t* pMsg);
static tFMSG_CMD_STATUS LutMsg_GcEmergencyCheck(LutMsg_t* pMsg);
#if (!(CHK_FW_TYPE(FW_AGING)))
static tFMSG_CMD_STATUS LutMsg_PurgeMpPreformat(IpcAdminCmdEntry_t* pTelemetryCmd);
#endif
#if (CO_SUPPORT_SMART_ADD)
static tFMSG_CMD_STATUS LutMsg_SmartAdd(IpcAdminCmdEntry_t* pAdminCmd);
#endif
#if TCG_ENABLE
static tFMSG_CMD_STATUS LutMsg_TcgUpdateL2P(MsgUpdtL2P_t* pMsg);
#endif

// Request Done
static void             Lut_ReqDone_Exception(FioReq_t* pReq);
static void             Lut_ReqDone_SI(FioReq_t* pReq);
static void             Lut_ReqDone_SSLOG(FioReq_t* pReq);
static void             Lut_ReqDone_Erase(FioReq_t* pReq);

static void             Lut_ReqDone_Shutdown(FioReq_t* pReq);
static void             Lut_ReqDone_POR(FioReq_t* pReq);
static void             Lut_ReqDone_Raid(FioReq_t* pReq);
static void             Lut_ReqDone_SPOR(FioReq_t* pReq);
#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
static void             Lut_ReqDone_FullDump(FioReq_t* pReq);
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
static void             Lut_ReqDone_WLL(FioReq_t* pReq);
#endif
static void Lut_ReqDone_PLPSI(FioReq_t* pReq);

// Request Error
static void             Lut_ReqError_Exception(FioReq_t* pReq);
static void             Lut_ReqError_SI(FioReq_t* pReq);
static void             Lut_ReqError_SSLOG(FioReq_t* pReq);
static void             Lut_ReqError_Erase(FioReq_t* pReq);

//static void Lut_ReqError_ProcSlcErase(FioReq_t* pReq);
static void             Lut_ReqError_Shutdown(FioReq_t* pReq);
static void             Lut_ReqError_POR(FioReq_t* pReq);
static void             Lut_ReqError_Raid(FioReq_t* pReq);
static void             Lut_ReqError_SPOR(FioReq_t* pReq);
#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
static void             Lut_ReqError_FullDump (FioReq_t* pReq);
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
static void             Lut_ReqError_WLL(FioReq_t* pReq);
#endif
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
       void             Lut_ReqDone_ProcReqDoneXor(FioReq_t* pReq);
       void             Lut_ReqDone_DataOut(FioReq_t* pReq);
       void             Lut_ReqDone_DataXorOnly(FioReq_t* pReq);

       void             Lut_ReqError_ProcReqDoneXor(FioReq_t* pReq);
       void             Lut_ReqError_DataOut(FioReq_t* pReq);
       void             Lut_ReqError_DataXorOnly(FioReq_t* pReq);
#endif
static void Lut_ReqError_PLPSI(FioReq_t* pReq);
static void Lut_ReqDone_PorRaid(FioReq_t* pReq);

// ------------Undef------------
#define CO_SUPPORT_OCP (0)
// -----------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
const LutMsgFucTbl_t gLutProcMsgFuncTable[cLutOpCount] =
{
    {(LutMsgHandler_t)LutMsg_UpdateL2P              , NULL },  // cLutOpWrite
    {(LutMsgHandler_t)LutMsg_Trim                   , NULL },  // cLutOpTrim
    {(LutMsgHandler_t)LutMsg_NotSupport             , NULL },  // cLutOpVendor
    {(LutMsgHandler_t)LutMsg_SI                     , NULL },  // cLutOpSI
    {(LutMsgHandler_t)LutMsg_Format                 , NULL },  // cLutOpFormat
    {(LutMsgHandler_t)LutMsg_LogPage                , NULL },  // cLutOpLogPage
    {(LutMsgHandler_t)LutMsg_SendCq                 , NULL },  // cLutOpFlush
    {(LutMsgHandler_t)LutMsg_ShutDown               , NULL },  // cLutOpShutDown
    {(LutMsgHandler_t)LutMsg_Directive              , NULL },  // cLutOpDirective
    {(LutMsgHandler_t)LutMsg_UpdateVac              , NULL },  // cLutOpUpdateVac
    {(LutMsgHandler_t)LutMsg_SendCq                 , NULL },  // cLutOpSendCq
    {(LutMsgHandler_t)LutMsg_LogPagePU              , NULL },  // cLutOpLogPagePU
#if CO_SUPPORT_SANITIZE
    {(LutMsgHandler_t)LutMsg_SanitizePattern        , NULL },  // cLutOpSanitizePattern
    {(LutMsgHandler_t)LutMsg_SanitizeDealloc        , NULL },  // cLutOpSanitizeDealloc
#endif
#if CO_SUPPORT_LOGPAGE_SMART
    {(LutMsgHandler_t)LutMsg_SmartOp                , NULL },  // cLutOpSmart
#endif
    {(LutMsgHandler_t)LutMsg_telemetry              , NULL },  // cLutTelemetry
    {(LutMsgHandler_t)LutMsg_VUC                    , NULL },  // cLutOpVuc
    {(LutMsgHandler_t)LutMsg_telemetryCtrl          , NULL },  // cLutTelemetryCtrl
#if (PLP_SERVICE_TEST)
    {(LutMsgHandler_t)LutMsg_HostGetLbaStatus       , NULL },  // cLutOpGetLbaStatus
    {(LutMsgHandler_t)LutMsg_HostGetLogLbaStatus    , NULL },  // cLutOpGetLogLbaStatus
#endif
    {(LutMsgHandler_t)LutMsg_NotSupport             , NULL },  // cLutUpdateNspc
#if (NPD_FEATURE_ENABLE)
    {(LutMsgHandler_t)LutMsg_NpdPatrolReadOp        , NULL },  // cLutOpNpdPr
    {(LutMsgHandler_t)LutMsg_NpdRefreshOp           , NULL },  // clutOpNpdRf
#endif
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
    {(LutMsgHandler_t)LutMsg_DebugFeature           , NULL },  // cLutOpDebugFeature
#endif
    {(LutMsgHandler_t)LutMsg_FwCommit               , NULL },  // cLutOpFwCommit
    // {(LutMsgHandler_t)LutMsg_NotSupport             , NULL }   // cLutOpReadUNC
#if (SRS_NANDVUC_BLKMGRINFO == TRUE)
    {(LutMsgHandler_t)LutMsg_NandBlockMgr           , NULL },  // cLutOpNandBlockMgr
#endif
#if (NPD_FEATURE_ENABLE)
    {(LutMsgHandler_t)LutMsg_PatrolCycleTime        , NULL },  // cLutOpPatrolCycle
#endif
    {(LutMsgHandler_t)LutMsg_NotSupport             , NULL },  // cLutOpUpdtMSB
    {(LutMsgHandler_t)LutMsg_GcEmergencyCheck       , NULL },  // cLutOpEmergency
#if (!(CHK_FW_TYPE(FW_AGING)))
    {(LutMsgHandler_t)LutMsg_PurgeMpPreformat       , NULL },  // cLutOpPurgeMp
#endif
#if (CO_SUPPORT_SMART_ADD)
    {(LutMsgHandler_t)LutMsg_SmartAdd               , NULL },   // cLutOpSmartAdd
#endif
#if (TRIM_UNALIGN_ENABLE == TRUE)
    {(LutMsgHandler_t)LutMsg_TrimUnalign            , NULL },   // cLutOpTrimUnalign
#endif
#if TCG_ENABLE
    {(LutMsgHandler_t)LutMsg_TcgUpdateL2P           , NULL },  // cLutOpTcgWrite
#endif
};
COMPILE_ASSERT(sizeof(gLutProcMsgFuncTable) == (sizeof(LutMsgFucTbl_t) * cLutOpCount), "gLutProcMsgFuncTable size ERROR");


const LutReqDoneHandler_t gLutReqDoneFT[BE_REQ_TYPE_COUNT] =
{
    Lut_ReqDone_SI,                     // BE_REQ_SI
    Lut_ReqDone_SSLOG,                  // BE_REQ_SSLOG
    Lut_ReqDone_Erase,                  // BE_REQ_SLCERASE
    Lut_ReqDone_Shutdown,               // BE_REQ_SHUTDOWN
    Lut_ReqDone_POR,                    // BE_REQ_POR
    Lut_ReqDone_Raid,                   // BE_REQ_RAID,
    Lut_ReqDone_SPOR,                   // BE_REQ_LASTLOG
    Lut_ReqDone_SPOR,                   // BE_REQ_SSLOG_READ
#if (NPD_FEATURE_ENABLE)
    NULL,                               // BE_REQ_NPD
#endif
#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
    Lut_ReqDone_FullDump,               // BE_REQ_FD
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
    Lut_ReqDone_WLL,                    // BE_REQ_WLL
#endif
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Lut_ReqDone_ProcReqDoneXor,         // BE_REQ_RAIDXOR
    Lut_ReqDone_DataOut,                // BE_REQ_DATAOUT
    Lut_ReqDone_DataXorOnly,            // BE_REQ_XORONLY
#endif
    Lut_ReqDone_PLPSI,                  // BE_REQ_PLPSI
    Lut_ReqDone_PorRaid                 // BE_REQ_POR_RAID
};
COMPILE_ASSERT(sizeof(gLutReqDoneFT) == (sizeof(LutReqDoneHandler_t) * BE_REQ_TYPE_COUNT), "gLutReqDoneFT size ERROR");

const LutReqDoneHandler_t gLutReqErrorFT[BE_REQ_TYPE_COUNT] =
{
    Lut_ReqError_SI,                    // BE_REQ_SI
    Lut_ReqError_SSLOG,                 // BE_REQ_SSLOG
    Lut_ReqError_Erase,                 // BE_REQ_SLCERASE
    Lut_ReqError_Shutdown,              // BE_REQ_SHUTDOWN
    Lut_ReqError_POR,                   // BE_REQ_POR
    Lut_ReqError_Raid,                  // BE_REQ_RAID,
    Lut_ReqError_SPOR,                  // BE_REQ_LASTLOG
    Lut_ReqError_SPOR,                  // BE_REQ_SSLOG_READ
#if (NPD_FEATURE_ENABLE)
    NULL,                               // BE_REQ_NPD
#endif
#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
    Lut_ReqError_FullDump,              // BE_REQ_FD
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
    Lut_ReqError_WLL,                   // BE_REQ_WLL
#endif
#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Lut_ReqError_ProcReqDoneXor,        // BE_REQ_RAIDXOR
    Lut_ReqError_DataOut,               // BE_REQ_DATAOUT
    Lut_ReqDone_DataXorOnly,            // BE_REQ_XORONLY
#endif
    Lut_ReqError_PLPSI,                 // BE_REQ_PLPSI
    Lut_ReqDone_PorRaid                 // BE_REQ_POR_RAID
};
COMPILE_ASSERT(sizeof(gLutReqErrorFT) == (sizeof(LutReqDoneHandler_t) * BE_REQ_TYPE_COUNT), "gLutReqErrorFT size ERROR");

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern Paa_t*   gFioPaaBuf;

#if CO_SUPPORT_LOGPAGE_SMART
extern NvmeSmartLutLog_t * gNvmeSmartLutlog;
extern NvmeSmartIOBackupLog_t * gNvmeSmartIOBackuplog;
#endif


//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
//extern tFMSG_CMD_STATUS FTL_FlushAccessTable(uint32_t flushType , Paa_t* readPaa ,uint8_t opCode);
extern tPLPSI_NAND_TBL_TAG gPLPSINANDTable[];
#if CO_SUPPORT_LOGPAGE_SMART
extern void Lut_SmartAttrOperation(void);
#endif
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
static tFMSG_CMD_STATUS LutMsg_ClearRootTable(uint8_t nsId, uint8_t trim)
{
    tFMSG_CMD_STATUS status = FMSG_CMD_HALT;
    uint32_t rootEntry = FTL_ROOT_START_ENTRY(nsId);
    uint32_t cnt = FTL_NODE_SIZE(nsId), pool, id;
    uint32_t maxCnt = (FTL_HOST_FRAG_COUNT >> FTL_TRIM_FREESHIFT);

    if (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt < 2) return status;

    if (trim)
    {
        pool = FTL_TRIM_TABLE_POOL;
        id = FTL_TABLE_ID_TRIM;

        Debug_Log(cLogFtl, cLogInfo, ("[FTL] Dealloc nsId|%2d.pool:%d, id:%d cnt|%X.nsCnt:%d tCnt%d fCnt|%d\n",
            nsId, pool, id, cnt, FTL_NSID_CNT, gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt, gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt));

        if (gFpiNext == DWORD_MASK)
        {
            gFpiMaxCnt = gFpiNext = cnt;
            smIdentifyFpi = 0;
        }

        while (cnt)
        {
            if (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt < 2)
            {
                return status;
            }

            if (PLP_CHECK_STATUS(PLP_CHARGE))
            {
                uint32_t fragId = gFtlTable[rootEntry];

                if ((pool == FTL_TRIM_TABLE_POOL) &&
                  (gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt >= maxCnt))
                {
                    pool = FTL_FREE_TABLE_POOL;
                    id = FTL_TABLE_ID_FREE;
                }

                if (fragId < FTL_HOST_FRAG_COUNT)
                {
                    FTL_PushQueue(pool, fragId);
                    FTL_UpdateLink(id, fragId, 0, nsId);  // Root to Trim

                    if (pool == FTL_TRIM_TABLE_POOL)
                    {
                        gTrimESN[fragId] = smMaxEsn;
                    }
                    else
                    {
                        uint64_t taaAddr;
                        taaAddr = FTL_PBA_ADDR(fragId, 0);
                        FTL_UPDATE_TRIM_LOG(fragId, FTL_LOG_TYPE_TRIM, 0,FTL_ENTRY_COUNT);
                        Lut_ProcMemSet(taaAddr, ALIGN_CEIL(sizeof(FtlFragPba4B_t) * FTL_ENTRY_COUNT, 8) , FTL_UNMAP);
                    }
                }

                gFtlTable[rootEntry] = FTL_UNMAP;
                rootEntry++;

                cnt--;
                if (gFpiNext > cnt)
                {
                    smIdentifyFpi = (gFpiMaxCnt - cnt) * 100 / gFpiMaxCnt;
                    gFpiNext = cnt;
                }
            }
            else
            {
                return status;
            }
        }

        while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);
        gNuse[nsId] = 0;
        status    = FMSG_CMD_COMPLETE;
        gFpiNext  = DWORD_MASK;
        smIdentifyFpi = 100;
    }
    else
    {
        uint32_t index, cleanType = gFormatCleanAll;
        pool = FTL_FREE_TABLE_POOL;

        switch (cleanType)
        {
            case cFmtClrNuse :
            {
                Debug_Log(cLogFtl, cLogInfo, ("[FTL] Clear Root nsCnt:%2d tCnt%d fCnt|%d\n",
                    FTL_NSID_CNT, gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt, gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt));

                smIdentifyFpi = 0;
                for (index = 0; index < FTL_NS_COUNT; index++)
                {
                    gNuse[index] = 0;
                }
                cleanType++;
                // break;
            }
            case cFmtClrFragId :
            {
                Lut_ProcMemSet((uint32_t)gFtlTable, FTL_TABLE_SIZE, DWORD_MASK);
                MEM_CLR(&gFtlQueueInfo , sizeof(FtlQueueInfo_t)* FTL_ROOT_TABLE_POOL);
                while (xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) HalXor_UpdateJobStatus(pXorQueueMgr);

                for (index = 0; index < FTL_HOST_FRAG_COUNT; index++)
                {
                    FTL_PushQueue(FTL_FREE_TABLE_POOL, index);
                    smIdentifyFpi = (index * 100) / FTL_FRAG_COUNT;

                    if (index % (FTL_HOST_FRAG_COUNT / 10) == 0) Debug_Log(cLogFtl, cLogInfo, ("[FTL] init free pool idx|%d.%d \n", index));
                }
                cleanType++;
                // break;
            }
            case cFmtClrSslogUpd :
            {
                FTL_InitLink();
                // TODO: update Log.
                FTL_UPDATE_FMT_LOG(0                    , SYSINFO->d.FtlData.d.formatClearAllCnt);
                FTL_UPDATE_FMT_LOG(SPOR_GROUP_L2P_COUNT , SYSINFO->d.FtlData.d.formatClearAllCnt);

                SYSINFO->d.FtlData.d.formatClearAllCnt++;

                D_PRINTF("[FMT] Update FMT Log %d \n" , SYSINFO->d.FtlData.d.formatClearAllCnt);
                FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_FMT_LOG(0) , SYSINFO->d.FtlData.d.formatClearAllCnt);
                cleanType++;
                // break;
            }
            case cFmtClrL2PTable :
            {
                uint64_t maxLen = 256 * KBYTE;
                uint64_t addr, size;

                addr = gFtlFragStartAddr;
                size = (uint64_t)sizeof(FtlFrag_t) * (uint64_t)FTL_HOST_FRAG_COUNT;

                D_PRINTF("[FMT] DMA CLR Table START\n");
                while ((size) && (PLP_CHECK_STATUS(PLP_CHARGE)))
                {
                    uint64_t len = MIN(size,maxLen);

                    if (XOR_CQ_FREE_FASTPEEK() && HalXor_GetAvailableQueueEntry(pXorQueueMgr))
                    {
                        Error_t error = HalXor_ProcReq(cXorPatternFillCmd, 0, 0, addr, len, 1, DWORD_MASK, 0, 0, 0, cXorLinearAddressMode, 0, Lut_ProcXorCb);

                        if (error == cEcNoError)
                        {
                            addr += len;
                            size-=len;
                        }
                    }

                    HalXor_UpdateJobStatus(pXorQueueMgr);
                }
                while ((xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE] != pXorQueueMgr->qDepth) && (PLP_CHECK_STATUS(PLP_CHARGE))) HalXor_UpdateJobStatus(pXorQueueMgr);

                if (size == 0)
                {
                    D_PRINTF("[FMT] DMA CLR Table CPL\n");
                    smIdentifyFpi = 100;
                    status    = FMSG_CMD_COMPLETE;
                    cleanType = 0;
                }
                break;
            }
            default:
                break;
        }
        gFormatCleanAll = cleanType;
    }
    return status;
}
static tFMSG_CMD_STATUS LutMsg_NotSupport(LutMsg_t* pMsg)
{
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("Lut Not Support OP|%d\n", pMsg->hdr.b.opCode));
    ASSERT(FALSE);
    return FMSG_CMD_COMPLETE;
}
#if TCG_ENABLE
static tFMSG_CMD_STATUS LutMsg_TcgUpdateL2P(MsgUpdtL2P_t* pMsg)
{
    TcgUpdateInfo* tcgWriteBuff;
    uint32_t totalCnt, cnt;

    tcgWriteBuff = (TcgUpdateInfo*)pMsg->xferEntry.dw[1];
    totalCnt = tcgWriteBuff->totalCnt;

    // Debug_Log(cLogMediaFtlLut, cLogInfo, ("LutMsg_TcgUpdateL2P tcgWriteBuff:%x totalCnt:%d\n", tcgWriteBuff, totalCnt));

    if ((gTaaCnt > totalCnt) && (gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt > 2) &&
      (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt > 2) &&
      (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) >= 1) &&
      (gLutCount[cLcqTaaIndex] > totalCnt))
    {
        for (cnt = 0; cnt < totalCnt; cnt++)
        {
            // set random write TAA.
            uint32_t nsId = FTL_TCG_NSID;
            uint32_t laa = tcgWriteBuff->laa[cnt];
            uint32_t fragId = FTL_TCG_FRAG + (laa >> FTL_ENTRY_COUNT_BIT);
            // Debug_Log( cLogFtl, cLogInfo, ("[FTL] TCG LAA|%8X NSID|%2d FragID|%X\n", laa, nsId, fragId));
            FTL_UpdateRandomL2P(pMsg, laa, fragId, &tcgWriteBuff->pba[cnt], cLut_UpdateTcgVac);
        }
        pMsg->taaCnt = totalCnt;
        // Debug_Log(cLogMediaFtlLut, cLogInfo, ("LutMsg_TcgUpdateL2P taaCnt:%x \n", pMsg->taaCnt));
        return FMSG_CMD_COMPLETE;
    }
    else
    {
        return FMSG_CMD_HALT;
    }
}
#endif

static tFMSG_CMD_STATUS LutMsg_UpdateL2P(MsgUpdtL2P_t* pMsg)
{
    #if (FTL_UPDATE_L2P == TRUE)
    uint16_t rsvdCnt = (gLutPlpEvent) ? 1 : MINISRU_ERASE_CNT;
    if ((gTaaCnt > 10) && (gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt > 2) && (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt > 2) && (MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE) >= rsvdCnt) && (gLutCount[cLcqTaaIndex] > 10))
    {
        FtlWriteEntry_t data = pMsg->xferEntry.data;
        uint32_t rootEntry, fragId;
        uint32_t nsId = data.nsId, laa = pMsg->xferEntry.laa;

        rootEntry  = FTL_ROOT_START_ENTRY(nsId) + (laa >> FTL_ENTRY_COUNT_BIT);
        fragId     = gFtlTable[rootEntry];

        if(fragId > FTL_HOST_FRAG_COUNT)
        {
            if (gFtlTable[rootEntry] == fragId)
            {
                fragId = FTL_PopQueue(FTL_FREE_TABLE_POOL);
                gFtlTable[rootEntry] = fragId;
                FTL_UpdateLink(nsId , fragId , laa, nsId);
            }
            else
            {
                fragId = gFtlTable[rootEntry];
            }
        }

        if(fragId > FTL_HOST_FRAG_COUNT)
        {
            Debug_Log( cLogFtl, cLogInfo, ("[FTL] LAA|%8X NSID|%2d FragID|%X\n", laa, nsId, fragId));
            ASSERT(0);
        }

        if (data.rand4k)
        {
            FTL_UpdateRandomL2P(pMsg, laa, fragId, FTL_PBABUF(data.hostCmdId, 0, 1), cLut_UpdateVac4K);
            // if (!msbEnable) Lut_SendCQ(pMsg);
        }
        else
        {
            uint32_t wdrCnt = 0, writeIdx = 0, maxWdrCnt = data.wdrCnt;
            uint32_t hostCmdId = data.hostCmdId;
            pMsg->taaCnt = 0;

            while (wdrCnt < maxWdrCnt)
            {
                FTL_UpdateL2P(pMsg, wdrCnt, &fragId, &writeIdx, hostCmdId, maxWdrCnt);
                wdrCnt++;
            }
            SET_MSG_STEP(pMsg, FMSG_STEP_TAA_ISSUE);
        }
    }
    else
    {
        //D_PRINTF("gTaaCnt|%d cLcqTaaIndex|%d FTL_FREE_TABLE_POOL|%d FTL_LOG_FLUSH_FREE_POOL|%d\n",
        //        gTaaCnt,
        //        gLutCount[cLcqTaaIndex],
        //        gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt,
        //        gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt);
        if (gStopBgTrim && (!gLutPlpEvent)) gStopBgTrim = FALSE;
        SET_MSG_STEP(pMsg, FMSG_STEP_WAIT_L2P);
        return FMSG_CMD_HALT;
    }

    #else
    Lut_SendCQ(pMsg);
    #endif

    return FMSG_CMD_COMPLETE;
}

static void LutMsg_AllocateFormatMsg(IpcAdminStatusEntry_t* pStsEntry, LutAdminCmdMsg_t* pAdMsg)
{
    //send the ssd table information to DP0. The start SSD block index is 0. the SSD block number is half
    pStsEntry->pCallBack = pAdMsg->xferEntry.pCallBack;
    pStsEntry->hostCmdId =  pAdMsg->xferEntry.hostCmdId;
    //pStsEntry->clusterId = HalCpu_GetClusterId();
    //pStsEntry->coreId = HalCpu_GetCoreId();
}

static tFMSG_CMD_STATUS LutMsg_Trim(MsgTrim_t *pMsg)
{
    #if (!CHK_FW_TYPE(FW_AGING))
    FioTrimFmt_t* data;
    FtlTrimEntry_t info;
    uint64_t laaS, laaE;
    uint32_t cnt, unc ,nsId, cmdEntry, uncCnt = 0, rand4K, uatrim;

    data = (FioTrimFmt_t*)pMsg->xferEntry.trimBufAddr;
    info.dw0 = pMsg->xferEntry.data.dw0;

    nsId   = info.nsId;
    unc    = info.wunc;
    rand4K = info.rand4k;
    uatrim = info.uatrim;
    if (unc) rand4K = FALSE;


    if (gStopBgTrim) gStopBgTrim = FALSE;
    if (smTrimTag == FALSE) smTrimTag = TRUE;

    //Debug_Log(cLogFtl, cLogInfo, ("[FTL ] nsId:%d. CID:%d.rand4k|%d entryCnt|%d free:%d\n", nsId, pMsg->xferEntry.data.hostCmdId, pMsg->xferEntry.data.rand4k, pMsg->xferEntry.entryCnt, gLutMsgInfo.msgCnt[FMSG_POOL_FREE]));
    if (rand4K)
    {
        if ((gTaaCnt < LUT_TAA_RSVD_CNT) || (gLutCount[cLcqTaaIndex] < LUT_TAA_RSVD_CNT)) return FMSG_CMD_HALT;
        uint32_t fragId, rootEntry;

        laaS      = pMsg->xferEntry.trimBufAddr;
        rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laaS >> FTL_ENTRY_COUNT_BIT);
        fragId    = gFtlTable[rootEntry];

        if (fragId < FTL_FRAG_COUNT)
        {
            Trim_ClearPba(pMsg, fragId, nsId, laaS, unc, rand4K);
        }
        else
        {
            // special case.
            if (((fragId == FTL_UNMAP) && (unc == 1)) || ((fragId == FTL_UNC) && (unc == 0)))
            {
                fragId = Trim_SetFragment(fragId, nsId, laaS);
                Trim_ClearPba(pMsg, fragId, nsId, laaS, unc, rand4K);
                D_PRINTF("[LUT] 4K TRIM Frag|%x NSID|%x LAA|%x%x Unc|%d\n", fragId, nsId, (U32)(laaS >> 32), (U32)(laaS), unc);
            }
            else
            {
                pMsg->xferEntry.data.opCode = (unc) ? cHcqWunc : cHcqTrimCpl;
                LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
                gLutMsgCount[cLcMsgCountTrim]--;
            }
        }
        if (unc) gUncInfo.write++;
        return FMSG_CMD_COMPLETE;
    }
    else
    {
        uint32_t pushFree = FALSE;
        while (pMsg->xferEntry.entryCnt)
        {

            cmdEntry = pMsg->xferEntry.entryCnt - 1;

            laaS = data[cmdEntry].laaStart;
            laaE = data[cmdEntry].laaEnd;
            cnt = (laaE > laaS) ? laaE - laaS : 0;

            if (unc) uncCnt = cnt;
            if (cnt == 0)
            {
            #if (TRIM_UNALIGN_ENABLE == TRUE)
                pMsg->xferEntry.entryCnt --;
                continue;
            #else
                Debug_Log(cLogFtl, cLogInfo, ("[FTL ] laaS:%x %x. laaE:%x %x. nsId:%d. CID:%3d.entryC|%x trimC:%d\n", FTL_DUMP64(laaS), FTL_DUMP64(laaE), nsId, info.hostCmdId, pMsg->xferEntry.entryCnt, LUT_GET_MSG_COUNT(cLcMsgCountTrim)));
            #endif
                // ASSERT(0);
            }

            while (cnt)
            {
                uint32_t len;
                uint32_t fragEntry = FTL_GET_2N_MOD(laaS, FTL_ENTRY_COUNT);

                if ((gTaaCnt < LUT_TAA_RSVD_CNT) || (gLutCount[cLcqTaaIndex] < LUT_TAA_RSVD_CNT) ||(gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt < 2))
                {
                    data[cmdEntry].laaStart = laaS;
                    return FMSG_CMD_HALT;
                }

                if((cnt >= FTL_ENTRY_COUNT) && (fragEntry == 0)) //middle
                {
                    pushFree = Trim_AddTrimTable(nsId, laaS, unc);
                    len = FTL_ENTRY_COUNT;
                    if(unc) gUncInfo.write += len;
                }
                else // head or tail
                {
                    uint32_t fragId, rootEntry;

                    rootEntry = FTL_ROOT_START_ENTRY(nsId) + (laaS >> FTL_ENTRY_COUNT_BIT);
                    fragId    = gFtlTable[rootEntry];

                    if (fragId < FTL_HOST_FRAG_COUNT)
                    {
                        len = MIN((FTL_ENTRY_COUNT - fragEntry), FTL_TAA_MAX_XFER_COUNT);
                        len = MIN(len, cnt);
                        Trim_ClearL2P(pMsg, fragId, nsId, laaS, len, unc);
                    }
                    else
                    {
                        //special case.
                        if(((fragId == FTL_UNMAP) && (unc == 1)) || ((fragId == FTL_UNC) && (unc == 0)))
                        {
                            Trim_SetFragment(fragId, nsId, laaS);
                            len = 0;
                        }
                        else
                        {
                            len = MIN((FTL_ENTRY_COUNT - fragEntry), cnt);
                        }
                    }
                }

                cnt -= len;
                laaS += len;
            }
            //if (pushFree) FTL_PushBlockToCandidateAfterRootClear();

            if (uncCnt) gUncInfo.write += uncCnt;
            pMsg->xferEntry.entryCnt--;
        }
        if (pushFree) FTL_PushBlockToCandidateAfterRootClear();
        if (!pMsg->xferEntry.reqCnt)
        {
            #if (TRIM_UNALIGN_ENABLE == TRUE)
            if ((unc) || (uatrim == FALSE))
            {
                pMsg->xferEntry.data.opCode = (unc) ? cHcqWunc : cHcqTrimCpl;
                LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
                gLutMsgCount[cLcMsgCountTrim]--;
            }
            else
            {
                uint32_t*        pEntry;
                uint32_t val = MAKE_PROCESS_UATRIM_DW0(pMsg->xferEntry.data.hostCmdId);
                if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
                {
                    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d align done send to Buff...\n", pMsg->xferEntry.data.hostCmdId));
                    *pEntry = val;
                    HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
                }
                else
                {
                    Lut_PushQueue(cLcqUaTrim, val);
                }
                LutMsg_PushTail(FMSG_POOL_WAIT_TRIM, (LutMsg_t *)pMsg);
            }
            #else
            pMsg->xferEntry.data.opCode = (unc) ? cHcqWunc : cHcqTrimCpl;
            LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t *)pMsg);
            gLutMsgCount[cLcMsgCountTrim]--;
			#endif
        }
    }
    #endif
    return FMSG_CMD_COMPLETE;
}

#if (TRIM_UNALIGN_ENABLE == TRUE)
static tFMSG_CMD_STATUS LutMsg_TrimUnalign(MsgTrim_t *pMsg)
{
    uint32_t cmdid   = pMsg->xferEntry.data.hostCmdId;
    uint32_t poolcnt = gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_TRIM];
    uint32_t getmsg  = FALSE;
    Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d poolcnt|%d check start...\n", cmdid, poolcnt));
    while (poolcnt)
    {
        MsgTrim_t* pTrimMsg = (MsgTrim_t *)LutMsg_PopHead(FMSG_POOL_WAIT_TRIM);
        if (pTrimMsg->xferEntry.data.hostCmdId == cmdid)
        {
            Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d return complete!!!\n", cmdid));
            pTrimMsg->xferEntry.data.opCode = cHcqTrimCpl;
            LutMsg_PushTail(FMSG_POOL_WAIT_SEND_CQ, (LutMsg_t*)pTrimMsg);
            gLutMsgCount[cLcMsgCountTrim]--;
            getmsg = TRUE;
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
            return FMSG_CMD_COMPLETE;
        }
        else
        {
            LutMsg_PushTail(FMSG_POOL_WAIT_TRIM, (LutMsg_t*)pTrimMsg);
        }
        poolcnt--;
    }
    // if (getmsg == FALSE)
    // {
    //     Debug_Log(cLogTrim, cLogDebug, ("[TRIM_L] UA CID|%3d not fuond...\n", cmdid));
    // }
    return FMSG_CMD_POSTPONE;
}
#endif

static tFMSG_CMD_STATUS LutMsg_SI(MsgSI_t* pMsg)
{
    //cMsgPosted
    if(pMsg->siReq.status == cMsgPosted)
    {
        uint8_t isLockWaitPool = FALSE;
        // Handle Nor opration first
        if (pMsg->siReq.area & SI_AREA_NOR)
        {
            SyIn_NorSynchronize(pMsg->siReq.op);
            BIT_CLR(pMsg->siReq.area, SI_AREA_NOR);
        }
        // Malform check
        // 1. cpl without cpu func id
        // 2. null area
        if(((pMsg->siReq.noCplEn == FALSE) && (pMsg->siReq.outCpuFunc == BYTE_MASK)) ||
           ((pMsg->siReq.area & SI_AREA_MASK_ALL) == 0) ||
           (pMsg->siReq.op >= SYSINFO_OP_CNT))
        {
            Debug_Log(cLogSysInfo, cLogWarning, ("[SI] Malform Msg op[%d]area[%08x]\n", pMsg->siReq.op, pMsg->siReq.area));
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
            return FMSG_CMD_COMPLETE;
        }

        if((pMsg->siReq.op == SYSINFO_DDR_LOCK) && (SyIn_DramLock(&pMsg->siReq, SI_DRAMLOCK_CHKWAITMSG) == SYSINFO_ERR_NON))
        {
            pMsg->siReq.status     = cMsgCompleted;
        }
        else if(pMsg->siReq.op == SYSINFO_DDR_UNLOCK)
        {
            if(SyIn_DramUnlock(pMsg->siReq.area, pMsg->siReq.identifier))
            {
                ASSERT(0);
            }
            pMsg->siReq.status = cMsgCompleted;
        }
        else if(pMsg->siReq.op == SYSINFO_WRITE_UNLOCK)
        {
            if(SyIn_DramUnlock(pMsg->siReq.area, pMsg->siReq.identifier) == SYSINFO_ERR_NON)
            {
                pMsg->siReq.op     = SYSINFO_WRITE;
                pMsg->siReq.area   = SyIn_GetNandLockArea(pMsg->siReq.area);
                pMsg->siReq.status = cMsgReceived;
            }
            else
            {
                ASSERT(0);
            }
        }
        else
        {
            pMsg->siReq.status = cMsgReceived;
            if(pMsg->siReq.op == SYSINFO_WRITE)
            {
                pMsg->siReq.area = SyIn_GetNandLockArea(pMsg->siReq.area);
            }
            else
            {
                LutMsg_PushTail(FMSG_POOL_WAIT_SI, (LutMsg_t*) pMsg);  // "SYSINFO_DDR_LOCK" fail or "SYSINFO_READ"
                return FMSG_CMD_COMPLETE;
            }
        }
    }

    if(pMsg->siReq.status == cMsgReceived)
    {
        if((pMsg->siReq.op == SYSINFO_DDR_LOCK) && (SyIn_DramLock(&pMsg->siReq, SI_DRAMLOCK_NORMAL) == SYSINFO_ERR_NON))
        {
            pMsg->siReq.status = cMsgCompleted;
        }
        else if((pMsg->siReq.op == SYSINFO_WRITE) && (SyIn_DramLock(&pMsg->siReq, SI_DRAMLOCK_NORMAL) == SYSINFO_ERR_NON))
        {
            SyIn_NandWriteInit(pMsg->siReq.area, FALSE, pMsg);
            pMsg->siReq.status           = cMsgExecuted;
        }
        else
        {
            if(pMsg->siReq.op == SYSINFO_WRITE)
            {   LutMsg_PushHead(FMSG_POOL_WAIT_SI, (LutMsg_t*) pMsg);}
            else
            {   LutMsg_PushTail(FMSG_POOL_WAIT_SI, (LutMsg_t*) pMsg);}
            return FMSG_CMD_COMPLETE;
        }
    }

    // if (gSysInfoMgr.status & SI_S_PLP_BUSY)
    // {
    //     if (gSysInfoMgr.doneJob != gSysInfoMgr.numJob - gSysInfoMgr.dataStep) return Core_HostMsgReturn((MsgHostIO_t*)pMsg);
    //     BIT_CLR(gSysInfoMgr.status, (SI_S_PLP_BUSY | SI_S_WRITE));
    // }

    // SyIn_NandWriteInit(pMsg->siReq.area, FALSE, pMsg);

    if(pMsg->siReq.status == cMsgExecuted)
    {
        if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE])
        {
            if (gSysInfoMgr.status & SI_S_WRITE_FAIL)
            {
                uint32_t area;
                if (gSysInfoMgr.doneJob != (gSysInfoMgr.numJob - gSysInfoMgr.dataStep)) return FMSG_CMD_POSTPONE;

                Debug_Log(cLogSysInfo, cLogInfo, ("WriteFail Ds|%d AreaNandIdx|%d\n", gSysInfoMgr.dataStep, gSysInfoMgr.areaNandIdx));
                if (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx)
                {
                    area = SI_AREA_MASK_MAIN;
                    SyIn_GetFreeBank(cSiTrunkMain);
                }
                else
                {
                    area = SI_AREA_MASK_ALL;
                    SyIn_GetFreeBank(cSiTrunkBody);
                }
                BIT_CLR(gSysInfoMgr.status, SI_S_WRITE_FAIL);
                SyIn_NandWriteInit(area, TRUE, pMsg);
            }

            if(BIT_COUNT(gSysInfoMgr.bitmapErase) < SI_ERASE_CNT && (gSysInfoMgr.status & SI_S_ERASE_DONE) && (PLP_CHECK_STATUS(PLP_CHARGE)))
            {
                SyIn_NandEraseInit(FALSE);
            }

            if (gSysInfoMgr.opAreaNand || gSysInfoMgr.dataStep)
            {
                if(gSysInfoMgr.status & SI_S_ERASE)
                {
                    SyIn_NandErase(gSysInfoMgr.eraseBank, FALSE);
                }
                else
                {
                    if (SyIn_NandPreWrite(gSysInfoMgr.opAreaNand))
                    {
                        SyIn_NandPageWrite(pMsg);
                    }
                }
            }
            else
            {
                if(gSysInfoMgr.doneJob == gSysInfoMgr.numJob)
                {
                    if ((gSysInfoMgr.status & SI_S_GC_ACTIVATE) && (PLP_CHECK_STATUS(PLP_CHARGE))) // TODO: Add PLP status check
                    {
                        BIT_CLR(gSysInfoMgr.status, SI_S_GC_ACTIVATE);
                        SyIn_NandWriteInit(SYSINFO->d.MiscData.d.InfoMgr.d.SIGcAreaMask, TRUE, pMsg);
                    }
                    else
                    {
                        BIT_CLR(gSysInfoMgr.status, SI_S_WRITE);
                        pMsg->siReq.status = cMsgCompleted;
                        if (gSysInfoMgr.shutdownStatus == SI_SHUTDOWN_WAIT)        gSysInfoMgr.shutdownStatus = SI_SHUTDOWN_CPL;
                        if (gSysInfoMgr.updateFwStatus == SYSINFO_FW_UPDATE_PROC)  gSysInfoMgr.updateFwStatus = SYSINFO_FW_UPDATE_DONE;

                        if (smMDownFwFlag == SYSINFO_DOWNFW_ACTIVE) smMDownFwFlag = SYSINFO_DOWNFW_COMPLETE;

                    #if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
                        smMsfFwUpdate = SYSINFO_FW_UPDATE_DONE;
                    #endif
                        // LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
                        // return FMSG_CMD_COMPLETE;
                    }
                }
            }
        }
    }

    // Cpl Msg
    if(pMsg->siReq.status == cMsgCompleted)
    {
        if(pMsg->siReq.noCplEn == FALSE)
        {
            // No Ipcc handler
            if(SyIn_PeekIpccHandler(pMsg) != SYSINFO_ERR_NON)
            {
                return FMSG_CMD_POSTPONE;
            }
        }
        if(pMsg->siReq.op == SYSINFO_WRITE)
        {
            if(SyIn_DramUnlock(pMsg->siReq.area, pMsg->siReq.identifier))
            {
                ASSERT(0);
            }
        }

        if(pMsg->siReq.noCplEn)
        {
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
        }
        else
        {
            // Send complete
            if(SyIn_SyncComplete(pMsg) == SYSINFO_ERR_NON)
            {
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
            }
        }

        if(LutMsg_FastPeek(FMSG_POOL_WAIT_SI))
        {
            LutMsg_t *pProcMsg;
            pProcMsg = (LutMsg_t*)LutMsg_PopHead(FMSG_POOL_WAIT_SI);
            LutMsg_PushHead(FMSG_POOL_WAIT_PROC, pProcMsg);
        }
        return FMSG_CMD_COMPLETE;
    }
    return FMSG_CMD_POSTPONE;
}

static tFMSG_CMD_STATUS LutMsg_ShutDown(LutAdminCmdMsg_t* pMsg)
{
    tFMSG_CMD_STATUS cmdStatus = FMSG_CMD_POSTPONE;
    IpcAdminStatusEntry_t* pEntry = NULL;
    static Paa_t miniPaa;
    uint8_t ESNCheckCnt = MAX_ERASE_DONE_CNT;
    SfDeviceIndex_t            deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

	#if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLogShutDownLutStage_t  traceLogShutDownLutStage    = {0};
	#endif

#if (SPOR_TEST == TRUE)
    // FTL_VacCheck();
    #if (!CHK_FW_TYPE(FW_AGING))
    //Trim_DumpTrimESN();
    #endif
    if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) pMsg);
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);

        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

        cmdStatus = FMSG_CMD_COMPLETE;
        gTimerLut = HalTimer_GetElapsedTimeMsec(gLastTickLut);
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] End: t|%d\n", gTimerLut ));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("LutMsg_ShutDown Complete\n"));

        pMsg->xferEntry.lut.skipDone    = FALSE;
        pMsg->sts.shutdown.stage        = 0;
        SYSINFO->d.FtlData.d.PorQbtTag  = FALSE;
        return cmdStatus;
    }
    return cmdStatus;
#else
    // Debug_Log(cLogMediaFtlLut, cLogDebug, ("LutMsg_ShutDown Stage|%d\n", pMsg->sts.shutdown.stage));

    #if (NPD_FEATURE_ENABLE)
    if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_NPD])
    {
        LutMsg_t *pNpdMsg = LutMsg_PopHead(FMSG_POOL_WAIT_NPD);
        LutMsg_PushTail(FMSG_POOL_FREE, pNpdMsg);

        // TODO clear lutNpdInfo && timerThreshold set MAX_VALUE
        Npd_LutPausePr();

        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT ] NPD Free FIO cnt|%d\n", gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]));
    }
    #endif
    if(gStopBgTrim == FALSE) gStopBgTrim = TRUE;
    if ( (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] < (NUMBER_OF_HW_IO_CMD - 1)) || (gLutRelCnt) ||
         (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT) )
    {
        if( (pMsg->sts.shutdown.waitTag == FALSE) && (++pMsg->sts.shutdown.waitmsg > 100) && (pMsg->sts.shutdown.stage != cShutDownStage_SysinfoWaitDone))
        {
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT ] Shutdown MsgC|%d gLutRelCnt|%d.gTaaCnt|%d Wait|%d\n",
                gLutMsgInfo.msgCnt[FMSG_POOL_FREE], gLutRelCnt,  gTaaCnt, pMsg->sts.shutdown.waitmsg));

            Debug_Log(cLogMediaFtlLut,cLogInfo, ("gTaaCnt|%d FreeCnt|%d TrimCnt|%d xorFree:%d. xorWait:%d trimC:%d Log:%d ED:%d\n", gTaaCnt,
                gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt,
                gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt,
                xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE],
                xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT],
                LUT_GET_MSG_COUNT(cLcMsgCountTrim),
                gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt,
                MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE)));

            //Tracelog 1
            #if (LUT_TRACELOG_ENABLE == TRUE)
            TraceLogShutDownLutError_t  traceLogShutDownLutError = {0};
            traceLogShutDownLutError.msgCntFree      = gLutMsgInfo.msgCnt[FMSG_POOL_FREE];
            traceLogShutDownLutError.relCnt          = gLutRelCnt;
            traceLogShutDownLutError.taaCnt          = gTaaCnt;
            traceLogShutDownLutError.waitmsg         = pMsg->sts.shutdown.waitmsg;
            traceLogShutDownLutError.queueInfoFree   = gFtlQueueInfo[FTL_FREE_TABLE_POOL].cnt;
            traceLogShutDownLutError.queueInfoTrim   = gFtlQueueInfo[FTL_TRIM_TABLE_POOL].cnt;
            traceLogShutDownLutError.jobCntFree      = xorTrkInfo.jobCnt[XOR_CQ_POOL_FREE];
            traceLogShutDownLutError.jobCntWait      = xorTrkInfo.jobCnt[XOR_CQ_POOL_WAIT];
            traceLogShutDownLutError.trimCnt         = LUT_GET_MSG_COUNT(cLcMsgCountTrim);
            traceLogShutDownLutError.logQueueFree    = gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt;
            traceLogShutDownLutError.eraseCnt        = MINI_SRU_POOL_CNT(MINIRU_STATE_ERASE);
            TRACELOG_RECORD_INFO(cTrShutdownLutError, &traceLogShutDownLutError, sizeof(TraceLogShutDownLutError_t));
            #endif

            LutMsg_DumpInfo(0);
            //-----------------------------------------------------------------------//
            pMsg->sts.shutdown.waitmsg = 0;
            pMsg->sts.shutdown.waitTag = TRUE;
        }

        return cmdStatus;
    }

    switch(pMsg->sts.shutdown.stage)
    {
        case cShutDownStage_LutStart:
        {
            gLastTickLut = HalTimer_ReadGlobalTimerTick();
            gTimerLut    = HalTimer_GetElapsedTimeMsec(gLastTickLut);
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] startTime|%d\n", gTimerLut ));
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] uartSD|%d lutSkipDone|%d\n", pMsg->xferEntry.lut.uartSD, pMsg->xferEntry.lut.skipDone ));

            gLutProcShutdown = TRUE;
            // gStopBgTrim      = TRUE;

            if ((pMsg->xferEntry.lut.skipDone == TRUE) && (smTrimTag == FALSE) && (gShutDownType != cShutDownTypeSpor) && (smPorSetbadBlock == FALSE))
            {
                pMsg->sts.shutdown.stage = cShutDownStage_ProcFtl;
            }
            else
            {
                FTL_ReleaseTableBlock(MINIRU_STATE_POR, FALSE);
                FTL_ReleaseTableBlock(MINIRU_STATE_POR_RAID, FALSE);
                if (gShutDownType == cShutDownTypeSpor)
                {
                    uint32_t miniSru = gFtlCurHdr[MINIRU_STATE_POR].blk;
                    if (miniSru != MINI_MASK)
                    {
                        MiniRU_PushTail(MINIRU_STATE_FREE, miniSru);
                        gFtlCurHdr[MINIRU_STATE_POR].blk = MINI_MASK;
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Release miniSru|%d\n", miniSru));
                    }
                    // Raid Req
                    while (gRaidReqInfo->reqCnt[MINIRU_STATE_POR])
                    {
                        RaidReq_t* pHeadReq = Raid_PopReqHead(MINIRU_STATE_POR);
                        Raid_PushReq(RAID_REQ_POOL_SLC_FREE, pHeadReq);
                        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Release RG|%d\n", pHeadReq->raidGroup));
                    }
                }
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));
            }

            //Tracelog 2
            #if (LUT_TRACELOG_ENABLE == TRUE)
            TraceLogShutDownLutHead_t   traceLogShutDownLutHead = {0};
            traceLogShutDownLutHead.uartSD         = pMsg->xferEntry.lut.uartSD;
            traceLogShutDownLutHead.lutSkipDone    = pMsg->xferEntry.lut.skipDone;
            traceLogShutDownLutHead.smTrimTag      = smTrimTag;
            traceLogShutDownLutHead.shutDownType   = gShutDownType;
            traceLogShutDownLutHead.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutHead, &traceLogShutDownLutHead, sizeof(TraceLogShutDownLutHead_t));
            #endif

            break;
        }
        case cShutDownStage_SaveSsLog:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            #if (!CHK_FW_TYPE(FW_AGING))
            SsLogSys_PLP(FALSE);
            SsLogSys_Shutdown();
            #endif
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 3
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_Ftl:
        {
            #if (FTL_ENABLE_POR == TRUE)
            if(FTL_ShutHandleTable() == FMSG_CMD_COMPLETE)
            {
                FTL_InitPorInfo();
                pMsg->sts.shutdown.count = 0;

                pMsg->sts.shutdown.stage++;

                D_PRINTF("[LUT] cShutDownStage_Ftl over: B|%2d die|%3d Pg|%3d Pl|%1d \n",
                    gFtlCurHdr[MINIRU_STATE_POR].blk,
                    gFtlCurHdr[MINIRU_STATE_POR].die,
                    gFtlCurHdr[MINIRU_STATE_POR].page,
                    gFtlCurHdr[MINIRU_STATE_POR].plane );

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

                //Tracelog 4
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.porBlk          = gFtlCurHdr[MINIRU_STATE_POR].blk;
                traceLogShutDownLutStage.porDie          = gFtlCurHdr[MINIRU_STATE_POR].die;
                traceLogShutDownLutStage.porPage         = gFtlCurHdr[MINIRU_STATE_POR].page;
                traceLogShutDownLutStage.porPlane        = gFtlCurHdr[MINIRU_STATE_POR].plane;
                traceLogShutDownLutStage.stage           = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif
            }
            #else
                pMsg->sts.shutdown.stage++;
                SYSINFO->d.FtlData.d.PorQbtTag = FALSE;
            #endif
                // pMsg->sts.shutdown.ru = SI_SLC_RU_PER_PU;
            break;
        }
        case cShutDownStage_Dummy:
        {
            if(FTL_ShutDummy(pMsg) == FMSG_CMD_COMPLETE)
            {
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));
            }

            //Tracelog 5
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_RestVac:
        {
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));
            break;
        }
        case cShutDownStage_Fio:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM)
            {
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d FIO all Done\n", pMsg->sts.shutdown.stage));

                //Tracelog 6
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif
            }
            break;
        }
        case cShutDownStage_SaveSDInfo:
        {
            for(uint8_t type = MINIRU_STATE_FREE; type < MINIRU_STATE_MAX; type++)
            {
                Debug_Log(cLogFtl, cLogInfo, ("[Lut SD] CurHdr[%1d] B|%4X Wl|%3d D|%2d P|%1d\n",
                    type, gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane));

                //Tracelog 7
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.type           = type;
                traceLogShutDownLutStage.porBlk         = gFtlCurHdr[type].blk;
                traceLogShutDownLutStage.porDie         = gFtlCurHdr[type].die;
                traceLogShutDownLutStage.porPage        = gFtlCurHdr[type].page;
                traceLogShutDownLutStage.porPlane       = gFtlCurHdr[type].plane;
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif
            }

            MEM_COPY((&SYSINFO->d.PlmtMgr)                                    , (gPlmtMgr)            , (sizeof(PlacementMgr_t)  * MAX_PLACEMENT_ID_CNT)); // 4T:5525B 8T:10965B
            FTL_CopyBuffer((uint32_t)(&SYSINFO->d.RuNodeList)                 , (uint32_t)(smRuNode)  , (sizeof(ruMgrPuRuNode_t) * MAX_DIE_NUM * MAX_RU_CNT_PER_PU)); //4T:~1.65MB 8T:~3.27MB 16T : 7MB
            FTL_CopyBuffer((uint32_t)(&SYSINFO->d.RuNodeList.all[NODE_OFFSET]), (uint32_t)gSRuNodeBuff, (sizeof(ruMgrSruNode_t)  * MAX_RU_CNT_PER_PU)); //~26KB
            MEM_COPY(&SYSINFO->d.FtlData.d.SmMaxEsn                           , &smMaxEsn             ,  sizeof(uint32_t));
            //MiniRU_DumpList();

            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 8
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_ReadFtlRaid:
        {
            // wait all FIO done
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            miniPaa.all = DWORD_MASK;
            miniPaa = FTL_ProcPorRaid(miniPaa, TRUE);
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 9
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_ReadFtlRaidSend:
        {
            // wait all FIO done
            if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] + gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_HALT]) != FIO_MAX_REQ_NUM) {break;}
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_POR_RAID_HALT])
            {
                FioReq_t* pReq;
                uint32_t  waitPool;
                pReq = FIO_PopReqHead(FIO_REQ_POOL_POR_RAID_HALT);
                waitPool = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pReq->reqHdr.die);
                FIO_PushReq(waitPool, pReq);
                Debug_Log(cLogFtl, cLogDebug, ("[LUT ] Read  RAID Group|%x\n", pReq->sq.raidGroup));

                //Tracelog 10
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.raidGroup      = pReq->sq.raidGroup;
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif

                break;
            }
            else
            {
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

                //Tracelog 11
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif

                break;
            }
        }
        case cShutDownStage_FlushFtlRaid:
        {
            // wait all FIO done
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            miniPaa = FTL_ProcPorRaid(miniPaa, FALSE);
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 12
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_CloseWlFtlRaid:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            FTL_ProcPorRaidCloseWl(miniPaa, MINIRU_STATE_POR_RAID);
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 13
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_ProcFtl:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            while (gRaidReqInfo->reqCnt[MINIRU_STATE_POR_RAID])
            {
                Raid_PushReq(RAID_REQ_POOL_SLC_FREE, Raid_PopReqHead(MINIRU_STATE_POR_RAID));
            }
            FTL_SaveShutdownInfo();
            // Lut_ProcSporSysinfo();
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 14
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_SetShutdownFlag:
        {
            if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_CLSMART)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] SRSVUC Clear Smart\n"));
            }
            else if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_NOCLSMART)
            {
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] SRSVUC No Clear Smart\n"));
            }
            else if (SYSINFO->d.FtlData.d.PorQbtTag == SI_TAG_RECOVERY)
            {
                Debug_Log(cLogSpor, cLogInfo, ("[Lut SD] SRSVUC Recovery\n"));
            }
            else if ((pMsg->xferEntry.lut.skipDone == FALSE) || (smMaxEsn != ESNCheckCnt))
            {
                SYSINFO->d.FtlData.d.PorQbtTag = SI_TAG_QBT;
            }
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 15
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_Sysinfo:
            if(SyIn_Synchronize(SI_PLP_AREA, SYSINFO_WRITE, SI_SYNC_BY_FTL, SI_REQUEST_DEFAULT_ID, NULL, TRUE) == SYSINFO_ERR_NON)
            {
                gSysInfoMgr.shutdownStatus = SI_SHUTDOWN_WAIT;
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

                //Tracelog 16
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif
            }
            break;
        case cShutDownStage_SysinfoWaitDone:
            // TODO: wait Sysinfo done
            if (gSysInfoMgr.shutdownStatus == SI_SHUTDOWN_CPL)
            {
                PlpNorTag_t tag;
                Error_t  error          = cEcNoError;
                uint32_t shutdownstatus = SI_NORMAL_SHUTDOWN;
                uint32_t norAddr        = SFH_PLPINFO_BYTE + (SFLASH_SIZE_SECTOR * smSDNorSlot) + sizeof(PlpStateInfo_t);
                uint32_t tagNorAddr;
                uint8_t  retryCount     = 3;

                tag.validTag = PLP_TAG_PLP;
                tag.SN       = smSDNorSN;
                tagNorAddr   = norAddr + sizeof(PlpSDInfo_t);
                if (smSDNorEraseDone)
                {
                    error |= HalSflash_Program(deviceId, (void*)&shutdownstatus, norAddr, sizeof(shutdownstatus), pSfDevices);
                    error |= HalSflash_Program(deviceId, (void*)&tag, tagNorAddr, sizeof(PlpNorTag_t), pSfDevices);
                    smSDNorEraseDone = FALSE;
                    smSDNorSN++;
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Program to NOR|0x%x SN|%d\n",norAddr, tag.SN));
                }
                tag.SN = smSDNorSN - 1;// for compare

                error |= HalSflash_Compare(deviceId, (void*)&shutdownstatus, norAddr, sizeof(shutdownstatus), pSfDevices);
                error |= HalSflash_Compare(deviceId, (void*)&tag, tagNorAddr, sizeof(PlpNorTag_t), pSfDevices);
                if (error == cEcNoError)
                {
                    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] SysInfo SD status save to NOR|0x%x|0x%x\n", shutdownstatus, norAddr));
                }
                else
                {
                    Debug_Log(cLogMediaFtlLut, cLogError, ("[Lut SD] SysInfo SD status save to NOR FAIL|%x\n", error));
                    ASSERT(0);
                }
                pMsg->sts.shutdown.stage++;
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

                //Tracelog 17
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif
            }
            break;
        case cShutDownStage_RecoverFtlRaid:
        {
            // wait all FIO done
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            if (!((pMsg->xferEntry.lut.skipDone == TRUE) && (smTrimTag == FALSE) && (gShutDownType != cShutDownTypeSpor)))
            {
                // FTL_ChangePorRaidGroup();
                FTL_ProcPorRaidRecover();
            }
            pMsg->sts.shutdown.stage++;
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] STAGE|%d\n", pMsg->sts.shutdown.stage));

            //Tracelog 18
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
            TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
            #endif

            break;
        }
        case cShutDownStage_End:
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            ASSERT(smSDFtlRaidReadBMP == 0);
            if (pMsg->xferEntry.lut.uartSD == TRUE)
            {
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);

                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] Uart Shutdown Done\n"));
                cmdStatus = FMSG_CMD_COMPLETE;
            }
            else if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
            {
                Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) pMsg);
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);

                cmdStatus = FMSG_CMD_COMPLETE;
                HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

                gTimerLut = HalTimer_GetElapsedTimeMsec(gLastTickLut);
                Debug_Log(cLogMediaFtlLut, cLogInfo, ("[Lut SD] endTime|%d Shutdown Done\n", gTimerLut));

                //Tracelog 19
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogShutDownLutStage.endTime        = gTimerLut;
                traceLogShutDownLutStage.stage          = pMsg->sts.shutdown.stage;
                TRACELOG_RECORD_INFO(cTrShutdownLutStage, &traceLogShutDownLutStage, sizeof(TraceLogShutDownLutStage_t));
                #endif

                // SD reset;

                pMsg->xferEntry.lut.skipDone = FALSE;
                pMsg->sts.shutdown.stage     = 0;

                SharedVarApi_ThermalThrottlingDisable(FALSE);
            }
            #if (NPD_FEATURE_ENABLE)
                Npd_LutRestorePr();
            #endif
            // SD complete tag (for PLP)

            smNormalSDCplt = TRUE;

            // SD reset;
            gLutProcShutdown            = FALSE;
            smTrimTag                   = FALSE;
            smShutDownTag               = FALSE;
            gShutDownType               = FALSE;
            // #if (PLP_SERVICE_TEST)
            // gLutNormalShutdown = TRUE;
            // #endif
            break;
        default:
            Debug_Log(cLogMediaFtlLut, cLogError, ("LutMsg_ShutDown Undefined stage|%d\n", pMsg->sts.shutdown.stage));
            break;
    }
    return cmdStatus;
#endif
}

//-----------------------------------------------------------------------------
/**
    Process Format Msg
**/
//-----------------------------------------------------------------------------

static tFMSG_CMD_STATUS LutMsg_Format(LutAdminCmdMsg_t* pMsg)
{
    IpcIOMsg_t* pIoMsg = (IpcIOMsg_t*) pMsg;
    uint32_t nsId = pMsg->xferEntry.internal.formatMsg.toLut.nsId0;

    #if (LUT_TRACELOG_ENABLE == TRUE)
    TraceLogFormat_t        traceLogFormat     = {0};
    TraceLogCreateSend_t    traceLogCreateSend = {0};
    #endif

    if (gStopBgTrim) gStopBgTrim = FALSE;
    if (smTrimTag == FALSE) smTrimTag = TRUE;


    if ((pMsg->xferEntry.internal.formatMsg.toLut.entryCnt) &&
        (pMsg->xferEntry.internal.formatMsg.toLut.type < PURGE_FORMAT_CRENAMESPACE))
    {
        // if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT) return FMSG_CMD_HALT;

        Debug_Log( cLogFtl,cLogInfo, ("[FMT ] CID|%3d T|%d N|%2d CNT |%d\n",
            pMsg->xferEntry.hostCmdId, pMsg->xferEntry.internal.formatMsg.toLut.type,
            nsId , pMsg->xferEntry.internal.formatMsg.toLut.entryCnt));

        //Tracelog 1
        #if (LUT_TRACELOG_ENABLE == TRUE)
        traceLogFormat.hostCmdId = pMsg->xferEntry.hostCmdId;
        traceLogFormat.type      = pMsg->xferEntry.internal.formatMsg.toLut.type;
        traceLogFormat.nsId      = nsId;
        TRACELOG_RECORD_INFO(cTrFormat, &traceLogFormat, sizeof(TraceLogFormat_t));
        #endif
        uint32_t trim = (FTL_NSID_CNT == 1) ? FALSE : TRUE;
        if (nsId == FTL_NS_COUNT)
        {
            Debug_Log( cLogFtl,cLogInfo, ("[FMT ] Clear All NS N|%2d\n", nsId));
            trim = FALSE;
        }

        if (LutMsg_ClearRootTable(nsId, trim) == FMSG_CMD_COMPLETE)
        {
            pMsg->xferEntry.internal.formatMsg.toLut.entryCnt = 0;
            //pMsg->waitCnt = 0;
            gLastTickLut = HalTimer_ReadGlobalTimerTick();
            #if (SUPPORT_READ_ONLY_MODE)
            if ((DEVICE_AVAILABLE_SPARE) && (smReadOnly))
            {
                smReadOnly          = FALSE;
                //*pHostReadOnlyMode  = FALSE;
                //*pBuffReadOnlyMode  = FALSE;

                if (smSrsVucInfo.operationMode != ADMIN_MODE) smSrsVucInfo.operationMode = RW_MODE;

                Debug_Log(cLogCommon, cLogInfo, ("[LUT ] Disable Read only mode\n"));
            }
            #endif

            // WorkLoadLog
            SYSINFO->d.FtlData.d.formatCnt++;

            //Push all close block from close pool to candidate pool
            smNvmeCreateCPU[cCoreBuffer] = cCoreService;
            if (trim == FALSE)
            {
                FTL_PushBlockToFree();
            }
            else
            {
                FTL_PushBlockToCandidateAfterRootClear();
            }
            #if (LUT_TRACELOG_ENABLE == TRUE)
            traceLogFormat.hostCmdId = 0xAABBEED0;
            traceLogFormat.type      = trim;
            traceLogFormat.nsId      = FTL_NSID_CNT;
            TRACELOG_RECORD_INFO(cTrFormat, &traceLogFormat, sizeof(TraceLogFormat_t));
            #endif
        }

        #if(UNC_TABLE_ENABLE)
        UNCT_Backend_Init(nsId);
        #endif

        return FMSG_CMD_HALT;
    }
    else if(pMsg->xferEntry.internal.formatMsg.toLut.type == PURGE_FORMAT_DELNAMESPACE)
    {
        void *pEntry = NULL;
        IpcAdminStatusEntry_t adStsMsg = {0};
        adStsMsg.hostCmdId = pMsg->xferEntry.hostCmdId;
        adStsMsg.isMiCmd   = pMsg->xferEntry.isMiCmd;
        adStsMsg.pCallBack = pMsg->xferEntry.pCallBack;
        adStsMsg.param0    = pMsg->xferEntry.internal.formatMsg.toLut.nsId0;

        if((FTL_NSID_CNT == 1) && (smNvmeCreateCPU[cCoreBuffer] != cCoreService)) return FMSG_CMD_HALT;

        if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            smFtlNsid = TRUE;
            FTL_NsidPop(nsId);
            Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) &adStsMsg);
            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
            Debug_Log( cLogFtl,cLogInfo, ("[FMT ] format nsId:%d. CID:%d. complete\n", nsId, pMsg->xferEntry.hostCmdId));

            // WorkLoadLog
            SYSINFO->d.FtlData.d.nvmeDeleteCnt++;

            return FMSG_CMD_COMPLETE;
        }
        else
        {
            return FMSG_CMD_HALT;
        }
    }
    else if(pMsg->xferEntry.internal.formatMsg.toLut.type == PURGE_FORMAT_CRENAMESPACE)
    {
        uint8_t deleteType = pMsg->xferEntry.internal.formatMsg.toLut.delType;

        switch (deleteType)
        {
            case cLutNsidHaltCore:
            {
                for (uint32_t core = cCoreData0; core < cCoreBuffer; core++)
                {
                    if(smNvmeCreateCPU[core] == cCoreService)  //runTime
                    {
                        IPCCLut2Da_t* pEntry;
                        uint32_t qId;
                        if (core == cCoreData0) qId = cLutDa0_SqIoCmd;
                        else qId = cLutDa1_SqIoCmd;

                        if((pEntry = (IPCCLut2Da_t*)HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[qId], sizeof(IPCCLut2Da_t))) != NULL)
                        {
                            pEntry->dw[0] = MAKE_FTL_NSID_IPCC_DW0();
                            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[qId], sizeof(IPCCLut2Da_t));
                            smNvmeCreateCPU[core] = cCoreWaitStop; //stop.
                            gLastTickLut = HalTimer_ReadGlobalTimerTick();
                        }
                        else
                        {
                            return FMSG_CMD_HALT;
                        }
                    }
                }
                if ((smNvmeCreateCPU[cCoreData0] == cCoreStop) &&
                  (smNvmeCreateCPU[cCoreData1] == cCoreStop) &&
                  (smNvmeCreateCPU[cCoreBuffer] == cCoreService))
                {
                    uint32_t* pEntry, qId = cLutBuffer_SqIoCmd;;

                    if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[qId], sizeof(uint32_t))) != NULL)
                    {
                        *pEntry = MAKE_FTL_NSID_IPCC_DW0();
                        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[qId], sizeof(uint32_t));
                        smNvmeCreateCPU[cCoreBuffer] = cCoreWaitStop; //stop.
                    }
                    else
                    {
                        return FMSG_CMD_HALT;
                    }
                }
                else
                {
                    return FMSG_CMD_HALT;
                }

                pMsg->xferEntry.internal.formatMsg.toLut.delType++;
                break;
            }
            case cLutNsidWait:
            {
                if(smNvmeCreateCPU[cCoreBuffer] == cCoreStop)
                {
                    pMsg->xferEntry.internal.formatMsg.toLut.delType++;
                }
                else
                {
                    gTimerLut = HalTimer_GetElapsedTimeMsec(gLastTickLut);
                    if (gTimerLut >= LUT_FORMAT_TIMEOUT)
                    {
                        Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Nvme Create Timeout 3sec\n"));
                        for (uint32_t core = cCoreData0; core < cCoreMaxCnt; core++)
                        {
                            smNvmeCreateCPU[core] = cCoreService;
                        }
                        pMsg->xferEntry.internal.formatMsg.toLut.delType = cLutNsidRootIdx;
                    }
                }
                break;
            }
            case cLutNsidRootIdx:
            {
                uint64_t laaS, laaE;
                uint32_t lbaf, rootSize, rootIdx;

                laaS     = ((uint64_t)pMsg->xferEntry.internal.formatMsg.toLut.laaS_U << 32) | pMsg->xferEntry.internal.formatMsg.toLut.laaS_L;
                laaE     = ((uint64_t)pMsg->xferEntry.internal.formatMsg.toLut.laaE_U << 32) | pMsg->xferEntry.internal.formatMsg.toLut.laaE_L;

                D_PRINTF("[FTL ][NS] laa:%X.SU\n", pMsg->xferEntry.internal.formatMsg.toLut.laaS_U);
                D_PRINTF("[FTL ][NS] laa:%X.SL\n", pMsg->xferEntry.internal.formatMsg.toLut.laaS_L);

                D_PRINTF("[FTL ][NS] laa:%X.EU\n", pMsg->xferEntry.internal.formatMsg.toLut.laaE_U);
                D_PRINTF("[FTL ][NS] laa:%X.EL\n", pMsg->xferEntry.internal.formatMsg.toLut.laaE_L);

                rootSize = (uint32_t)(laaE - laaS + 1);
                rootIdx  = rootSize >> FTL_ENTRY_COUNT_BIT;
                if((rootSize & (FTL_ENTRY_COUNT - 1)) || (rootSize == 0))
                {
                    rootIdx += 1;
                }

                D_PRINTF("[FTL ][NS]nsId %d laa:%X.%8X~%X.%8X root idx:%x cnt:%x\n"
                ,nsId,FTL_DUMP64(laaS),FTL_DUMP64(laaE) , rootIdx , rootSize);
                if(rootIdx >= FTL_HOST_FRAG_COUNT)
                {
                    ASSERT(0);
                }
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogFormat.hostCmdId = 0xAABEED1;
                traceLogFormat.type      = rootIdx;
                traceLogFormat.nsId      = nsId;
                TRACELOG_RECORD_INFO(cTrFormat, &traceLogFormat, sizeof(TraceLogFormat_t));
                #endif

                smFtlNsid = TRUE;
                FTL_NsidPushTail(nsId);
                FTL_NsidCreateRootAddr(nsId, rootIdx);

                for (uint32_t core = cCoreData0; core < cCoreMaxCnt; core++)
                {
                    smNvmeCreateCPU[core] = cCoreService;
                }
                pMsg->xferEntry.internal.formatMsg.toLut.delType++;
                break;
            }
            case cLutNsidSendCQ:
            {
                gTimerLut = HalTimer_GetElapsedTimeMsec(gLastTickLut);
                if (gTimerLut >= LUT_FORMAT_TIMEOUT)
                {
                    void *pEntry = NULL;
                    IpcAdminStatusEntry_t adStsMsg = {0};
                    adStsMsg.hostCmdId = pMsg->xferEntry.hostCmdId;
                    adStsMsg.isMiCmd   = pMsg->xferEntry.isMiCmd;
                    adStsMsg.pCallBack = pMsg->xferEntry.pCallBack;
                    adStsMsg.param0    = pMsg->xferEntry.internal.formatMsg.toLut.nsId0;

                    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
                    {
                        Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) &adStsMsg);
                        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
                        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
                        Debug_Log( cLogFtl,cLogInfo, ("[FMT ] format nsId:%d. CID:%d. complete\n", nsId, pMsg->xferEntry.hostCmdId)); //!!

                        // WorkLoadLog
                        SYSINFO->d.FtlData.d.nvmeCreateCnt++;

                        //Tracelog 3
                        #if (LUT_TRACELOG_ENABLE == TRUE)
                        traceLogCreateSend.nsId         = nsId;
                        traceLogCreateSend.hostCmdId      = pMsg->xferEntry.hostCmdId;
                        TRACELOG_RECORD_INFO(cTrCreateSend, &traceLogCreateSend, sizeof(TraceLogFormat_t));
                        #endif
                        return FMSG_CMD_COMPLETE;
                    }
                }
                break;
            }
            default:
                break;
        }
    }
    else
    {
        if((FTL_NSID_CNT == 1) && (smNvmeCreateCPU[cCoreBuffer] != cCoreService)) return FMSG_CMD_HALT;
        gTimerLut = HalTimer_GetElapsedTimeMsec(gLastTickLut);

        if ((gTimerLut >= LUT_FORMAT_TIMEOUT) ||(FTL_NSID_CNT == 1) || (nsId == FTL_NS_COUNT))
        {
            void *pEntry = NULL;
            IpcAdminStatusEntry_t adStsMsg = {0};
            adStsMsg.hostCmdId = pMsg->xferEntry.hostCmdId;
            adStsMsg.isMiCmd   = pMsg->xferEntry.isMiCmd;
            adStsMsg.pCallBack = pMsg->xferEntry.pCallBack;
            adStsMsg.param0    = pMsg->xferEntry.internal.formatMsg.toLut.nsId0;

            if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
            {
                Mrvl_MemCopy8U32((uint32_t*) pEntry, (uint32_t*) &adStsMsg);
                HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
                LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
                Debug_Log( cLogFtl,cLogInfo, ("[FMT ] format nsId:%d. CID:%d. complete T|%d msec\n", nsId, pMsg->xferEntry.hostCmdId, gTimerLut));
                //Tracelog 3
                #if (LUT_TRACELOG_ENABLE == TRUE)
                traceLogCreateSend.nsId         = nsId;
                traceLogCreateSend.hostCmdId      = pMsg->xferEntry.hostCmdId;
                TRACELOG_RECORD_INFO(cTrCreateSend, &traceLogCreateSend, sizeof(TraceLogFormat_t));
                #endif
                return FMSG_CMD_COMPLETE;
            }
        }
    }
    return FMSG_CMD_HALT;
}
static tFMSG_CMD_STATUS LutMsg_LogPage(LutMsg_t* pMsg)
{
    MsgL2P_t* msgL2P;
    MsgLUT_t* adminMsg;
    MsgLut2Admin lut2AdminMsg = {0};
    uint32_t lba;
    uint32_t nsId ,cnt;

    tFMSG_CMD_STATUS cmdStatus = FMSG_CMD_POSTPONE;
    //void *pEntry = NULL;
    IpcAdminStatusEntry_t * pEntry = NULL;

    adminMsg     = (MsgLUT_t*)pMsg;
    nsId         = adminMsg->NSID;
    lba          = (uint32_t)((((uint64_t)adminMsg->Offest_U << 32) + adminMsg->Offest_L) >> 2);
    cnt          = adminMsg->XferSize >> 2;

    if(adminMsg->debug)
    {
        FTL_UpdateAdminLogPageEntry(nsId,lba,cnt);
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
        return FMSG_CMD_COMPLETE;
    }

    gAdminLogPageBuffer = (FtlAdminLogPageEntry_t*) smAdminLogPageStartAddr;
    if(FTL_UpdateAdminLogPageEntry(nsId,lba,cnt) == FMSG_CMD_COMPLETE)
    {
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            pEntry->hostCmdId = adminMsg->hostCmdId;
            pEntry->pCallBack = adminMsg->pCallBack;

            MEM_COPY((uint8_t*)smAdminLogPageStartAddr, (uint8_t*)gAdminLogPageBuffer, adminMsg->XferSize);
            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

            cmdStatus = FMSG_CMD_COMPLETE;
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
        }
    }
    return cmdStatus;
}

//-----------------------------------------------------------------------------
/**
    Process Nand Block Management Info
**/
//-----------------------------------------------------------------------------
#if(SRS_NANDVUC_BLKMGRINFO == TRUE)
DRAM_CODE static tFMSG_CMD_STATUS LutMsg_NandBlockMgr(LutMsg_t* pMsg)
{
    MsgLUT_t* adminMsg;
    uint32_t lba, nsId, pbaCnt;
    tFMSG_CMD_STATUS cmdStatus = FMSG_CMD_POSTPONE;
    IpcAdminStatusEntry_t * pEntry = NULL;

    adminMsg     = (MsgLUT_t*)pMsg;
    nsId         = adminMsg->NSID;
    // lba          = (uint32_t)((((uint64_t)adminMsg->Offest_U << 32) + adminMsg->Offest_L)>> 4);
    lba          = (uint32_t)((((uint64_t)adminMsg->Offest_U << 32) + adminMsg->Offest_L));
    pbaCnt       = (adminMsg->XferSize >> 12) ;  ///< 4k /per one cnt

    /// Map to PRP Host Buffer
    gAdminNandBlockMgrBuffer =(NandBlockMgrInfo_t*) smAdminLogPageStartAddr;

    if(FTL_UpdateNandBlockMgrEntry(nsId,lba,pbaCnt) == FMSG_CMD_COMPLETE)
    {
        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            pEntry->hostCmdId = adminMsg->hostCmdId;
            pEntry->pCallBack = adminMsg->pCallBack;
            pEntry->opcode    = cLutOpNandBlockMgr;

            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

            cmdStatus = FMSG_CMD_COMPLETE;
            LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
        }
    }
    return cmdStatus;
}
#endif

//-----------------------------------------------------------------------------
/**
    Process Patrol Cycle Time
**/
//-----------------------------------------------------------------------------
#if (NPD_FEATURE_ENABLE)
static tFMSG_CMD_STATUS LutMsg_PatrolCycleTime(LutMsg_t* pMsg)
{
    MsgLUT_t* adminMsg;
    IpcAdminStatusEntry_t * pEntry = NULL;
    uint32_t para[2];

    adminMsg = (MsgLUT_t*)pMsg;

    if (adminMsg->debug == 0)
    {
        if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
        {
            para[0] = cNpdPrChange2RunTimeMode;
            para[1] = adminMsg->Offest_L;
            Npd_LutPatrolInfo(para);
            para[0] = cNpdPrSetPatrolCycle;
            Npd_LutPatrolInfo(para);
        }
        else
        {
            para[0] = cNpdPrSetPatrolCycle;
            para[1] = adminMsg->Offest_L;
            Npd_LutPatrolInfo(para);
        }
    }
    else if (adminMsg->debug == 1)
    {
        MEM_CLR((void *)smAdminLogPageStartAddr, 512);

        if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
            ((SRS_PR_CYCLE_t *)smAdminLogPageStartAddr)->Slot0 = NPD_PR_DEFAULT_PR_CYCLE;
        else
            ((SRS_PR_CYCLE_t *)smAdminLogPageStartAddr)->Slot0 = (gLutNpdInfo.lutPrInfo.timerThr / NPD_PR_CYCLE_PER_DAY);

        // D_PRINTF("LUT Buffer|%x.DATA|%d\n", smAdminLogPageStartAddr, ((SRS_PR_CYCLE_t *)smAdminLogPageStartAddr)->Slot0);

        if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
        {
            pEntry->hostCmdId = adminMsg->hostCmdId;
            pEntry->pCallBack = adminMsg->pCallBack;
            pEntry->opcode    = cLutOpPatrolCycle;

            HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
        }
        else
            return FMSG_CMD_POSTPONE;
    }
    else
        ASSERT(0);

    LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);

    return FMSG_CMD_COMPLETE;
}
#endif
//-----------------------------------------------------------------------------
/**
    Process Directive Msg
**/
//-----------------------------------------------------------------------------
DRAM_CODE static tFMSG_CMD_STATUS LutMsg_Directive(LutDirectiveMsg_t* pMsg)
{
    tFMSG_CMD_STATUS status = FMSG_CMD_POSTPONE;
    IpcAdminStatusEntry_t * pStsEntry = NULL;
    uint64_t srcAddr, dstAddr;
    uint32_t ruCnt[16] = {0}; // For XorCmd at least 64 Bytes

   if ((pStsEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
   {
       if (pMsg->xferEntry.internal.msg[0] == cDirectivePlacmentGetCapacity)
       {
            for (uint32_t puId = 0; puId < MAX_DIE_NUM; puId++)
            {
                ruCnt[(puId % 16)] = gNfInfo.numBlockLogical - PU_POOL_CNT(puId, RU_STATE_DEFECT);

                if (puId % 16 == 15)
                {
                    srcAddr = ((uint64_t)(&ruCnt[0]));
                    dstAddr = (pMsg->xferEntry.internal.msg[1] + (sizeof(uint32_t) * puId));
                    Lut_ProcMemCopy(srcAddr, dstAddr, sizeof(uint32_t) * 16);
                }
            }
       }

       pStsEntry->param2     = pMsg->xferEntry.internal.msg[0];
       pStsEntry->hostCmdId  = pMsg->xferEntry.hostCmdId;
       pStsEntry->pCallBack  = pMsg->xferEntry.pCallBack;
       HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

       status = FMSG_CMD_COMPLETE;
       LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
   }
   return status;
}

#if CO_SUPPORT_SANITIZE
static tFMSG_CMD_STATUS LutMsg_SanitizePattern(MsgSanitize_t* pMsg)
{
    tFMSG_CMD_STATUS status    = FMSG_CMD_POSTPONE;
    uint32_t         piPattern = (((IpcSanitize_t*)pMsg)->inverse == TRUE) ? 0 : DWORD_MASK;
    uint32_t         auCnt     = 0;
    uint32_t*        pEntry;

    if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
    {
        while (auCnt < CACHE_FLUSH_ONE_DIE_CNT)
        {
            Lut_ProcMemSet((uint32_t)smSanitizeBuffer + (DeviceDataFormat_GetHlbuTotalSize(cDeviceDataFormatHost4K) * auCnt), gNfInfo.sizeFrag, ((IpcSanitize_t*)pMsg)->pattern);
            auCnt++;
        }

        Debug_Log(cLogFtl, cLogInfo, ("[SANITIZE] OverWrite Pattern.PI|%X.%X Done\n", ((IpcSanitize_t*)pMsg)->pattern, piPattern));

        ((IpcSanitize_t*)pEntry)->opCode    = cBufferOpSanitize;
        ((IpcSanitize_t*)pEntry)->subopCode = cLutOpSanitizePattern;
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));

        status = FMSG_CMD_COMPLETE;
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    }
    return status;
}

#if (TCG_ENABLE)
static tFMSG_CMD_STATUS LutMsg_SanitizeDealloc(MsgSanitize_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    void* pEntry;

    if (LutMsg_ClearRootTable(FTL_NS_COUNT, FALSE) != FMSG_CMD_COMPLETE) return FMSG_CMD_HALT;
    else
    {
        //Push all close block from close pool to candidate pool
        smNvmeCreateCPU[cCoreBuffer] = cCoreService;
        FTL_SanitizePushBlockToFree();

        #if(UNC_TABLE_ENABLE)
        UNCT_Backend_Init(FTL_NS_COUNT);
        #endif
    }

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {
        adminStsEntry.pCallBackState = pMsg->xferEntry.pCallBackState;
        adminStsEntry.hostCmdId      = pMsg->xferEntry.hostCmdId;
        adminStsEntry.isMiCmd        = pMsg->xferEntry.isMiCmd;
        adminStsEntry.state          = TRUE;

        MEM_COPY(pEntry, &adminStsEntry, sizeof(IpcAdminStatusEntry_t));
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

        return FMSG_CMD_COMPLETE;
    }

    return FMSG_CMD_HALT;
}
#else
static tFMSG_CMD_STATUS LutMsg_SanitizeDealloc(MsgSanitize_t* pMsg)
{
    tFMSG_CMD_STATUS status = FMSG_CMD_HALT;
    uint32_t* pEntry;

    if (gStopBgTrim) gStopBgTrim = FALSE;
    if (smTrimTag == FALSE) smTrimTag = TRUE;

    if (LutMsg_ClearRootTable(0, FALSE) != FMSG_CMD_COMPLETE) return status;

    if((pEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
    {
        // Clear temp VAC variable - gFtlSRUVac
        MEM_CLR(gFtlSRUVac, sizeof(uint32_t) * FTL_BLOCK_NUM);

        ((IpcSanitize_t*)pEntry)->opCode    = cBufferOpSanitize;
        ((IpcSanitize_t*)pEntry)->subopCode = cLutOpSanitizeDealloc;
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));

        status = FMSG_CMD_COMPLETE;
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    }
    return status;
}
#endif
#endif

static tFMSG_CMD_STATUS LutMsg_UpdateVac(MsgUpdtVac_t* pMsg)
{
    InvIpccVac_t vac;
    uint16_t ru;

    MEM_COPY(&vac, &pMsg->xferEntry.value, sizeof(uint32_t));

    ru = vac.sru;

    if (SRU_NODE_ESN(ru) == MAX_ESN)
    {
        Debug_Log(cLogFtl ,cLogInfo,("[FTL ] SRU|0x%4x already release\n", ru));
        return FMSG_CMD_COMPLETE;
    }

    FTL_DecreaseVac(ru, vac.count, FTL_VAC_TYPE_IPC_MSG);

    return FMSG_CMD_COMPLETE;
}

static tFMSG_CMD_STATUS LutMsg_SendCq(MsgSendCq_t* pMsg)
{
    uint32_t* pEntry;

    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t))) != NULL)
    {
        //*pEntry = (((uint16_t)pMsg->xferEntry.hostOpCode) << 16) | ((uint16_t)pMsg->xferEntry.hostCmdId);
        if (pMsg->xferEntry.hostOpCode == cLutOpSendCq)
        {
            *pEntry = MAKE_U32(((uint16_t)cHcqDelMcodOpWrite), ((uint16_t)pMsg->xferEntry.hostCmdId));
            D_PRINTF("[LUT] CqIo|%d Op|%d\n", pMsg->xferEntry.hostCmdId);
        }
        else if(pMsg->xferEntry.hostOpCode == cHcqDelMcodOpAbort)
        {
            *pEntry = MAKE_U32(((uint16_t)cHcqDelMcodOpAbort), ((uint16_t)pMsg->xferEntry.hostCmdId));
            D_PRINTF("[LUT] RelIo|%d Op|%d\n", pMsg->xferEntry.hostCmdId);
        }
        else
            *pEntry = MAKE_U32(((uint16_t)pMsg->xferEntry.hostOpCode), ((uint16_t)pMsg->xferEntry.hostCmdId));
        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutHp_SqIoCmd], sizeof(uint32_t));
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t *)pMsg);
        SET_MSG_STEP(pMsg, FMSG_STEP_FREE);
        return FMSG_CMD_COMPLETE;
    }

    return FMSG_CMD_HALT;
}

//-----------------------------------------------------------------------------
/**
    Process Log Page PU Msg
**/
//-----------------------------------------------------------------------------
static tFMSG_CMD_STATUS LutMsg_LogPagePU(IpcAdminCmdEntry_t* pMsg)
{
    void *pEntry = NULL;
    tFMSG_CMD_STATUS status = FMSG_CMD_POSTPONE;
    IpcAdminStatusEntry_t * pStsEntry = NULL;

    if((pStsEntry = HalIpcc_RequestProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
    {

        pStsEntry->hostCmdId  = pMsg->hostCmdId;
        pStsEntry->pCallBack  = pMsg->pCallBack;
        HalIpcc_UpdateProducerQueueWrPtr(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));

        status = FMSG_CMD_COMPLETE;
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    }
    return status;
}

#if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
static void Lut_SetRaidFio(FioReq_t* pReq ,uint8_t error)
{
    FioReq_t*       pParityReq;
    RaidReq_t*      pHeadReq = NULL;

    if (pReq->sq.raidCmd == RAID_CMD_XOR)
    {
        uint32_t raidGroupIdx,raidPool;

        if(RAID_REQ_NUM_TLC > pReq->sq.raidGroup || pReq->miniState == 0)
        {
            D_PRINTF("%d %d\n",pReq->miniState , pReq->sq.raidGroup);
            ASSERT(0);
        }
        raidGroupIdx = pReq->sq.raidGroup - RAID_REQ_NUM_TLC;
        raidPool     = pReq->miniState;

        if(!error) gRaidReqBuf[raidGroupIdx].reqDoneCnt++;

        pHeadReq = gRaidReqInfo->head[raidPool];
        //D_PRINTF("[LUT ][RAID]SsLog Done grp|%d pool %d %8X doneCnt|%d. FreeFiqC:%d, pHeadReq:%x. doneCnt1:%x\n" , raidGroupIdx,raidPool , &gRaidReqBuf[raidGroupIdx],gRaidReqBuf[raidGroupIdx].reqDoneCnt, gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE], pHeadReq, pHeadReq->reqDoneCnt);

        while ((pHeadReq != NULL) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != 0))
        {
            // if (pHeadReq->reqDoneCnt == (MINISRU_PER_DIE - 1))
            if (pHeadReq->reqDoneCnt == gSlcBadBlk[pHeadReq->sRuIdx].remainCnt)
            {
                Paa_t paa;
                uint16_t waitPool, destPage = (pHeadReq->wlIdx);
                uint16_t paaIdx,sRu;

                pParityReq                = FIO_PopReqHead(FIO_REQ_POOL_FREE);
                pParityReq->reqHdr.op     = cReqMediaWriteSlc;
                pParityReq->reqHdr.cpuId  = (_CLUSTER_ * 4 + _CORE_);
                pParityReq->sq.css        = BE_REQ_RAID;
                pParityReq->reqHdr.die    = MINIRU_TO_DIE(pHeadReq->sRuIdx, gSlcBadBlk[pHeadReq->sRuIdx].raidPu); // MINIRU_TO_DIE(pHeadReq->sRuIdx, (MINISRU_PER_DIE - 1));

                #if (VPINFO_ENABLE == TRUE)
                pParityReq->sq.plCnt      = 4;
                pParityReq->sq.plBmp      = 0xF;
                #else
                pParityReq->sq.plCnt      = MAX_PL_PER_RU;
                #endif

                pParityReq->reqHdr.auFmt      = cMediaAuFmtE2e512BAux;
                pParityReq->sq.raidCmd        = RAID_CMD_PARITYOUT;
                pParityReq->sq.raidGroup      = pHeadReq->raidGroup;

                pParityReq->sq.paaAddr      = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid)];

                paaIdx     = 0;

                sRu        = MINIRU_TO_SRU(pHeadReq->sRuIdx);
                paa.b.page = pHeadReq->wlIdx;
                paa.b.lun  = DIE_TO_LN(pParityReq->reqHdr.die);
                paa.b.ce   = DIE_TO_CE(pParityReq->reqHdr.die);
                paa.b.ch   = DIE_TO_CH(pParityReq->reqHdr.die);
                for (uint8_t pl = 0; pl < gNfInfo.numPlane; pl++)
                {
                    paa.b.block = gRu2BlkTable->d.rList[SI_RU_2_BLOCK_IDX(pParityReq->reqHdr.die, sRu, pl)];
                    paa.b.plane = pl;
                    gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid) + paaIdx] = paa;
                    // for (uint8_t frag = 0; frag < gNfInfo.numFrag; frag++)
                    // {
                    //     paa.b.plane = pl;
                    //     paa.b.frag = frag;
                    //     gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid) + paaIdx] = paa;

                    //     Debug_Log(cLogFtl, cLogInfo, ("[FTL ] SRU|%2d DIE|%3d Paa|%8X\n",
                    //         sRu, pParityReq->reqHdr.die, gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid) + paaIdx].all));
                    //     paaIdx++;
                    // }
                    paaIdx++;
                    //Debug_Log(cLogFtl, cLogInfo, ("[FTL ] F SRU|%2d DIE|%3d CH.CE.LUN|%2d.%1d.%1d Wl|%3d Pl|%1d -> B|%4X\n",
                    //sRu, pParityReq->reqHdr.die, paa.b.ch, paa.b.ce, paa.b.lun, paa.b.page, pl, paa.b.block));
                }
                pParityReq->sRu         = sRu;
                pParityReq->sq.paaCnt   = paaIdx * gNfInfo.numFrag;
                #if (AUX_DEBUG)
                base = ((uint32_t)(gAuxBufAddr));
                pParityReq->sq.auxAddr   = base;
                #else
                pParityReq->sq.auxAddr   = ((uint32_t)gFtlAuxBufAddr);
                #endif

                waitPool   = FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(pParityReq->reqHdr.die);

                FIO_PushReq(waitPool, pParityReq);

                Raid_PopReqHead(raidPool);

                // D_PRINTF("[PaO] miniSRu.id|%3d %2d rDCnt|%2d sRu|%3d blk|%3d pg|%3d die|%2d pl|%2d\n",
                //     pHeadReq->sRuIdx, pHeadReq->raidGroup, pHeadReq->reqDoneCnt,
                //     sRu, paa.b.block, paa.b.page, pParityReq->reqHdr.die, paa.b.plane);

                //if(pHeadReq->wlIdx < 5)
                //{
                //    D_PRINTF("[W] ParityOut sRu.page. Rid|%d.%d %d pParityReq->reqHdr.die|%d\n", pHeadReq->sRuIdx, pHeadReq->wlIdx, pHeadReq->raidGroup, pParityReq->reqHdr.die);
                //}
            }
            else
            {
                //D_PRINTF("[W] ParityNotOut sRu.page.Cnt|%d.%d.%d\n", pHeadReq->sRuIdx, pHeadReq->wlIdx, pHeadReq->reqDoneCnt);
                break;
            }

            pHeadReq = gRaidReqInfo->head[raidPool];
        }
    }
    else
    {
        // #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
        // PlmtCtrl_PushRaidReq(RAID_REQ_POOL_FREE, &gRaidReqBuf[pReq->sq.raidGroup]);
        // FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        // #endif
        ASSERT(0);
    }
}

DRAM_CODE void LutMsg_SendDataOut(uint8_t raidGroup)
{
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(raidGroup - RAID_REQ_NUM_TLC)];
    FioReq_t* pParityReq;
    uint32_t die, bufAddr;

    bufAddr = ((uint32_t)smRaidSlcBuff + ((raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
    die     = MINIRU_TO_DIE(pRaidReq->sRuIdx, (MINISRU_PER_DIE - 1));

    pParityReq                      = FIO_PopReqHead(FIO_REQ_POOL_FREE);
    pParityReq->pMsgHost            = 0;
    pParityReq->reqHdr.op           = cReqMediaRaidDataOut;
    pParityReq->reqHdr.cpuId        = _CPU_FUNC_;
    pParityReq->reqHdr.die          = die;
    pParityReq->sq.css              = BE_REQ_DATAOUT;
    pParityReq->sq.flag             = FIO_F_NO_MKERR | FIO_F_SLC;
    pParityReq->sq.cmdIdx           = 0;
    pParityReq->sq.paaCnt           = FTL_PLANE_NUM * FTL_FRAG_NUM;
    pParityReq->sq.paaAddr          = 0;
    pParityReq->sq.raidCmd          = RAID_CMD_PARITYOUT;
    pParityReq->sq.raidGroup        = raidGroup;
    pParityReq->sq.bufAddr          = (bufAddr >> SSD_ADDR_SHIFT);
    pParityReq->sq.readRaidGroup    = (BYTE_MASK - 1);
    pParityReq->reqHdr.readFlowCtrl = cXferFwll;
    pParityReq->reqHdr.auFmt        = cMediaAuFmtE2e512BAux;
    FIO_PushReq(FIO_REQ_POOL_WAIT_BE0_IPC + BE_CORE_ID(die), pParityReq);
}

DRAM_CODE void Lut_ReqDone_ProcReqDoneXor(FioReq_t* pReq)
{
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)];
    FioReq_t*  pParityReq;
    uint32_t   die, raidBuf,dieStart;
    uint16_t   reqDoneCnt, miniSru;
    bool       isSpor = FALSE;
    FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;

    if (pErrReq->sq.css == BE_REQ_SPOR)
    {
        if (gPlpStateInfo.plpLastRaidWl == ((Paa_t)pErrReq->sq.paaAddr).b.page)
        {
            uint16_t badBlkBmp = 0;
            uint16_t  lastDie   = 0;

            dieStart   = MINISRU_GET_FIRST_DIE(pErrReq->reqHdr.die); // MiniSru 32 die
            lastDie    = gRaidRecoverDieIssueMax[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)] - dieStart;
            badBlkBmp  = ~(gSlcBadBlk[gPlpStateInfo.miniSru].bmp);
            badBlkBmp &= (BIT(lastDie) - 1);
            reqDoneCnt = CountNumberOfOnes((uint32_t)badBlkBmp) - 1;
            D_PRINTF("[SPOR] LUT reqDoneCnt|%d die|%d\n", pRaidReq->reqDoneCnt, pReq->reqHdr.die);
        }
        else
        {
            reqDoneCnt = (gSlcBadBlk[gPlpStateInfo.miniSru].remainCnt);
        }
        isSpor = TRUE;
    }
    else if(pErrReq->sq.css == BE_REQ_SSLOG_READ)
    {
        dieStart   = MINISRU_GET_FIRST_DIE(pErrReq->reqHdr.die);
        //reqDoneCnt = gRaidRecoverDieIssueMax[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)] - dieStart -1 ;//minus 1 for err pu

        reqDoneCnt          = FtlSpor_FindLastSsFlushPuCnt(pErrReq , FALSE);
        if(reqDoneCnt == MINISRU_PER_DIE) reqDoneCnt -= 1;//minus 1 for err pu
        Debug_Log(cLogMediaBuffer, cLogInfo,("[SPOR] LUT reqDoneCnt|%d %d start die|%d crtPU|%d rid|%d errRid |%d\n"
        , pRaidReq->reqDoneCnt,reqDoneCnt, dieStart , pRaidReq->procDie , pReq->reqHdr.rid ,pErrReq->reqHdr.rid ));
        FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_XOR_LOG(26) , pRaidReq->reqDoneCnt, reqDoneCnt, dieStart,pRaidReq->procDie,pReq->reqHdr.rid);
        isSpor = TRUE;
    }
    else if (pErrReq->sq.css == BE_REQ_POR)
    {
        miniSru = ((pErrReq->sRu - FTL_RU_START) * SRU_PER_MINI_CNT + (pErrReq->reqHdr.die / MINISRU_PER_DIE));
        reqDoneCnt = gSlcBadBlk[miniSru].remainCnt;
        isSpor = TRUE;
    }
    else
    {
        reqDoneCnt = (MINISRU_PER_DIE - 1);
        isSpor = TRUE;
    }

    //D_PRINTF("[RAID][XOR ] Done %d %d\n" , pRaidReq->reqDoneCnt  , reqDoneCnt   );


    if (++pRaidReq->reqDoneCnt == reqDoneCnt)
    {
        if (pRaidReq->raidErr == FALSE)
        {
            die         = pErrReq->reqHdr.die;
            // if(reqDoneCnt < (MINISRU_PER_DIE - 1) && pErrReq->sq.css == BE_REQ_SSLOG_READ)
            // {
            //     raidBuf     = ((uint32_t)smRaidSlcBuff +  ((smFtlRaidGroup[pErrReq->miniState - MINIRU_STATE_POR] - RAID_REQ_NUM_TLC)* NAND_PLANES * gNfInfo.sizeFullPage));// ((pReq->sq.raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
            //     pParityReq  =  (FioReq_t*)Raid_XorOnly(pReq, (uint32_t)raidBuf, BE_REQ_XORONLY);

            //     pParityReq->miniState          = pErrReq->miniState;
            //     pParityReq->sq.paaAddr         = (uint64_t)&gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid)];
            //     pParityReq->sq.auxAddr         = ((uint32_t)gFtlAuxBufAddr);
            //     gFioPaaBuf[FIO_GET_BUF_IDX(pParityReq->reqHdr.rid)].all = 0;

            //     Debug_Log(cLogSpor, cLogInfo, ("[RAID][XOR_ONLY] rGp|%d pool|%d sm|%d rid |%d errRid|%d\n"
            //     , pReq->sq.raidGroup ,pErrReq->miniState,smFtlRaidGroup[pErrReq->miniState - MINIRU_STATE_POR] , pParityReq->reqHdr.rid ,pErrReq->reqHdr.rid ));
            //     FTL_SPOR_TRACELOG6(SPOR_TRACE_ID_XOR_LOG(10) , pReq->sq.raidGroup, pErrReq->miniState, smFtlRaidGroup[pErrReq->miniState - MINIRU_STATE_POR],pParityReq->reqHdr.rid,pErrReq->reqHdr.rid);
            //     FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
            // }
            if (pErrReq->sq.css == BE_REQ_POR)
            {
                raidBuf     = ((uint32_t)smRaidSlcBuff + ((pReq->sq.raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
                pParityReq  = (FioReq_t*)Raid_ParityOut(pReq, (uint32_t)raidBuf, BE_REQ_DATAOUT, die, 0, isSpor, FALSE);
                FIO_PushReq(FIO_REQ_POOL_POR_RAID_RECOVERY, pParityReq);
            }
            else
            {
                raidBuf     = ((uint32_t)smRaidSlcBuff + ((pReq->sq.raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
                pParityReq  = (FioReq_t*)Raid_ParityOut(pReq, (uint32_t)raidBuf, BE_REQ_DATAOUT, die, 0, isSpor, FALSE);
                FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
                Debug_Log(cLogSpor, cLogInfo, ("[LUT] Send Parity Out %d rid | %d errRid |%d\n" , pRaidReq->reqDoneCnt , pParityReq->reqHdr.rid ,pErrReq->reqHdr.rid ));
                FTL_SPOR_TRACELOG5(SPOR_TRACE_ID_XOR_LOG(35) , pReq->sq.raidGroup, pErrReq->miniState,pParityReq->reqHdr.rid,pErrReq->reqHdr.rid);
            }
        }
        else if ((pRaidReq->raidErr == TRUE) && (pErrReq->sq.css == BE_REQ_POR))
        {
            Raid_PushReq(RAID_REQ_POOL_SLC_FREE, pRaidReq);
            FIO_PushReq(FIO_REQ_POOL_FREE, pErrReq);
        }
        else
        {
            Debug_Log(cLogMediaBuffer, cLogInfo,("[RAID] Read Fail\n"));
            Raid_PushReq(RAID_REQ_POOL_SLC_FREE, pRaidReq);
            gLutReqErrorFT[pErrReq->sq.css](pErrReq);
            #if (PLP_FAIL_FACTOR)
            DebugDump_Trigger(MAIN_STOP_NSID_LBA_READ_ERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }
    }
    if (pErrReq->sq.css == BE_REQ_SPOR)
    {
        gPlpRaidIssue--;
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

DRAM_CODE void Lut_ReqDone_DataOut(FioReq_t* pReq)
{
    if (pReq->sq.readRaidGroup == (BYTE_MASK - 1))
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FioReq_t*  pErrReq  = (FioReq_t*)pReq->pMsgHost;
        RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)];
        uint64_t readbuf, raidbuf, oldBufAdr, newBufAdr, offset, copySize;

        Raid_PushReq(RAID_REQ_POOL_SLC_FREE, pRaidReq);
        raidbuf  = (pReq->sq.bufAddr << SSD_ADDR_SHIFT);
        readbuf  = (pErrReq->sq.bufAddr << SSD_ADDR_SHIFT);
        offset   = (sizeof(Aux_t));
        copySize = gNfInfo.sizeFrag;

        #if (PLP_TEST_READ_FAIL)
        uint32_t size    = pErrReq->sq.paaCnt * 4096;
        uint8_t  plane   = ((Paa_t)(pErrReq->sq.paaAddr)).b.plane;
        uint32_t bufAddr = ((uint32_t)gPlpLutRaidTestBuf) + (pReq->sq.raidGroup * gNfInfo.numProgUnit * gNfInfo.sizeFullPage * NAND_PLANES) + (plane * gNfInfo.numProgUnit * gNfInfo.sizeFullPage);

        MEM_COPY((void*)bufAddr, (void*)(pErrReq->sq.bufAddr << SSD_ADDR_SHIFT), size);
        // Debug_Log(cLogData, cLogError, ("[SPOR] size|%4d GP|%02d Recover test\n", size, pReq->sq.raidGroup));
        #endif
        uint32_t hwDmaCnt = HalXor_GetAvailableQueueEntry(pXorQueueMgr);

        for (uint8_t idx = 0; idx < pErrReq->sq.paaCnt; idx++)
        {
            oldBufAdr = raidbuf + (idx * (copySize + sizeof(Aux_t))) + offset;
            newBufAdr = readbuf + (idx * copySize);
            #if (FTL_SPOR_READ_RAID_TEST == TRUE)
            Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT] old %4X.%8X new |%4X.%8X css |%d\n" , FTL_DUMP64(oldBufAdr) , FTL_DUMP64(newBufAdr) , pErrReq->sq.css));
            if(newBufAdr < 0xFFFFFFFF && oldBufAdr < 0xFFFFFFFF)
            {
                uint32_t* newData = (uint32_t*)newBufAdr;
                uint32_t* oldData = (uint32_t*)oldBufAdr;

                if(newData[0] != oldData[0] || newData[1] != oldData[1])
                {
                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[0] , newData[1]));
                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[2] , newData[3]));
                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] new %d 0x%8X 0x%8X\n", idx , newData[4] , newData[5]));\

                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[0] , oldData[1]));
                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[2] , oldData[3]));
                    Debug_Log(cLogMediaBuffer, cLogInfo,("[DATAOUT][SPOR] old %d 0x%8X 0x%8X\n", idx , oldData[4] , oldData[5]));
                    ASSERT(0);
                }
            }
            #endif
            if(XOR_CQ_FREE_FASTPEEK() > 1 || (hwDmaCnt > 1 && hwDmaCnt != 0xFFFFFFFF) )
            {
                FTL_IssueHalXorJob(cXorCopyCmd, newBufAdr, oldBufAdr, copySize, 1, 0, Lut_ProcXorCb);
            }
            else
            {
                ASSERT(0);
            }
            //MEM_COPY((void*)newBufAdr, (void*)oldBufAdr, copySize);
        }
        #if (PLP_TEST_READ_FAIL)
        if (MEM_CMP((void*)readbuf, (void*)bufAddr, (pErrReq->sq.paaCnt * copySize)))
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[RAID] Data Out Fail size%d.%d GP|%d Addr|%x.%x\n",
            pErrReq->sq.paaCnt, copySize, pReq->sq.raidGroup, (uint32_t)readbuf, (uint32_t)bufAddr));
            Debug_DumpMemU32((uint32_t)readbuf, 16);
            D_PRINTF("\n");
            Debug_DumpMemU32((uint32_t)bufAddr, 16);
        }
        else
        {
            Debug_Log(cLogMediaBuffer, cLogInfo, ("[RAID] Data Out Sucess size%d.%d\n", pErrReq->sq.paaCnt, copySize));
            pErrReq->reqHdr.status = cEcNoError;
        }
        #endif
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
        if (pErrReq->sq.css == BE_REQ_SPOR)
        {
            gPlpRaidIssue--;
            gPlpMediaIssue--;
            #if (PLP_SET_BAD_BLOCK)
            Debug_Log(cLogSpor, cLogInfo, ("[LUT ] Spor Set Bad Block|%01x\n", (pErrReq->reqHdr.die & (MINISRU_PER_DIE - 1))));
            smSporBadBlkBmp |= BIT((pErrReq->reqHdr.die & (MINISRU_PER_DIE - 1)));
            #endif
            FIO_PushReq(FIO_REQ_POOL_FREE, pErrReq);
        }
        else if (pErrReq->sq.css == BE_REQ_POR)
        {
            FIO_PushReq(FIO_REQ_POOL_FREE, pErrReq);
        }
        else
        {
            gLogRbBuffer.rbReadDoneCnt++;
            FIO_PushReq(FIO_REQ_POOL_FREE, pErrReq);
            FTL_SPOR_TRACELOG3(SPOR_TRACE_ID_XOR_LOG(50) , pReq->reqHdr.rid, pErrReq->reqHdr.rid);//, smFtlRaidGroup[pErrReq->miniState - MINIRU_STATE_POR],pParityReq->reqHdr.rid,pErrReq->reqHdr.rid);
            Debug_Log(cLogSpor, cLogInfo, ("[SPOR][RAID] Dataout Done  rid|%d errRid|%d\n" ,pReq->reqHdr.rid, pErrReq->reqHdr.rid));
            // gLutReqDoneFT[pErrReq->sq.css](pErrReq);
            // smSporBadBlkBmp |= BIT((pErrReq->reqHdr.die & (MINISRU_PER_DIE - 1)));
        }
    }

    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] DataOut CPL Group|%2d\n", pReq->sq.raidGroup));
}

DRAM_CODE void Lut_ReqDone_DataXorOnly(FioReq_t* pReq)
{
    D_PRINTF("Raid_XorOnly Done\n");
    RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)];
    FioReq_t*  pErrReq = (FioReq_t*)pReq->pMsgHost;

    if(pErrReq != NULL)
    {
        D_PRINTF("Send\n");
        if (pErrReq->sq.css == BE_REQ_SSLOG_READ)
        {
            if (pRaidReq->raidErr == FALSE)
            {
                uint32_t die          = pErrReq->reqHdr.die;
                uint32_t raidBuf      = ((uint32_t)smRaidSlcBuff + ((pReq->sq.raidGroup - RAID_REQ_NUM_TLC) * NAND_PLANES * gNfInfo.sizeFullPage));
                FioReq_t* pParityReq  = (FioReq_t*)Raid_ParityOut(pReq, (uint32_t)raidBuf, BE_REQ_DATAOUT, die, 0, true, FALSE);
                FIO_PushReq(FIO_REQ_POOL_SPOR_RAID_RECOVERY, pParityReq);
                D_PRINTF("[RAID]send Dataout \n");
                FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_XOR_LOG(18) , pReq->sq.raidGroup);

            }
            else
            {
                D_PRINTF("[RAID]xor only error! \n");
                FTL_SPOR_TRACELOG2(SPOR_TRACE_ID_XOR_LOG(19) , pReq->sq.raidGroup);
            }

        }
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] DataIn CPL Group|%2d\n", pReq->sq.raidGroup));
}
#endif
//-----------------------------------------------------------------------------
/**
    Process Debug Dump Msg
**/
//-----------------------------------------------------------------------------
#if (DEBUGDUMP_ENABLE == TRUE) || (WORKLOADLOG_ENABLE == TRUE)
DRAM_CODE static tFMSG_CMD_STATUS LutMsg_DebugFeature(LutMsg_t* pMsg)
{
    tFMSG_CMD_STATUS cmdStatus = FMSG_CMD_POSTPONE;

    if (pMsg->ipcParam[0] == cOpDebugDumpWrite)
    {
        #if (DEBUGDUMP_ENABLE == TRUE)
            if (!smDebugFeature.wrFinish)
            {
                DebugDumpFlush_ProcData(cDD_Write, (smDramC0FtlFragTblAddr & FD_PAE_64BIT_MASK), 0);
                smDebugFeature.wrFinish = true;
            }
            #if (CO_SUPPORT_ERROR_INJECTION == TRUE)
                if (MINIDUMP->header.symbol == MAIN_STOP_ENTER_ADMIN_MOD)
                {
                    void *pEntry = NULL;
                    if((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t))) != NULL)
                    {
                        ((IpcAdminStatusEntry_t *)pEntry)->hostCmdId = smDebugFeature.cmdId;
                        ((IpcAdminStatusEntry_t *)pEntry)->pCallBack = smDebugFeature.pCallBack;
                        HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t));
                    }
                    else return cmdStatus;
                }
            #endif
        #endif
    }
    else if (pMsg->ipcParam[0] == cOpWorkLoadLogRead)
    {
        #if (WORKLOADLOG_ENABLE == TRUE)
            WorkLoadLogFlush_TeleRead(pMsg->ipcParam[2], pMsg->ipcParam[1]);
        #endif
    }
    else if (pMsg->ipcParam[0] == cOpDebugDumpErase)
    {
        #if (DEBUGDUMP_ENABLE == TRUE)
            DebugDumpFlush_EraseDump();
        #endif
    }

    LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    cmdStatus = FMSG_CMD_COMPLETE;

    return cmdStatus;
}
#endif

DRAM_CODE static tFMSG_CMD_STATUS LutMsg_FwCommit(LutMsg_t* pMsg)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(TRUE);
    uint8_t bootMode = pFwCfg->bootMode;
    tFMSG_CMD_STATUS cmdStatus = FMSG_CMD_POSTPONE;

    if(gStopBgTrim == FALSE) gStopBgTrim = TRUE;

    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) ||
        (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] != (NUMBER_OF_HW_IO_CMD - 1)) ||
    #if (ENABLE_GC == TRUE)
        (gGcL2pMsgInfo.msgCnt[GC_MSG_POOL_FREE] != GC_MAX_L2P_MSG_CNT) ||
    #endif
        (gLutRelCnt != 0) || (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT))
    {
        return cmdStatus;
    }

    if(pMsg->localParam[0] == pMsg->localParam[1])
    {
        // Debug_Log(cLogFwImage, cLogInfo, ("[LUT ] FwCommit M|%8X Step|%X\n", rPmu.socRomSafemodeSetting[0], pMsg->localParam[0]));
        pMsg->localParam[1]++;
    }

    switch (pMsg->localParam[0])
    {
        case cCommitActiveLutLastLogCheck:
        {
            if (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) {break;}
            #if (!CHK_FW_TYPE(FW_AGING))
            SsLogSys_PLP(FALSE);
            SsLogSys_Shutdown();
            #endif
            pMsg->localParam[0]++;
            break;
        }
        case cCommitActiveLutWaitSsLog:
        {
            Debug_Log(cLogFtl, cLogInfo,("[CA][SLOG] wait sslog flush cnt%d\n" , gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt));
            if (gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt) break;

            pMsg->localParam[0]++;
            break;
        }
        case cCommitActiveLutDataOut :
        {
            if(bootMode == cInitBootFwUpdated || bootMode == cInitBootRecovery)
            {
                #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
                if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] < 6) break;
                RaidReq_t* pRaidReq;
                uint8_t    reqCnt;

                for (uint8_t type = MINIRU_STATE_POR; type < MINIRU_STATE_MAX; type++)
                {
                    reqCnt = 0;

                    ASSERT(gRaidReqInfo->reqCnt[type] <= 1);
                    pRaidReq = gRaidReqInfo->head[type];
                    while (pRaidReq)
                    {
                        if (pRaidReq->reqDoneCnt != 0)
                        {
                            ASSERT(pRaidReq != NULL);
                            ASSERT(reqCnt < 1);

                            Debug_Log(cLogFwImage, cLogInfo, ("[LUT ] Type|%2d Idx|%d B|%4X Wl|%3d D|%2d P|%1d G|%2d DC|%2d RU|0x%4x Wl|%3d\n",
                                type, (reqCnt + 1), gFtlCurHdr[type].blk, gFtlCurHdr[type].page, gFtlCurHdr[type].die, gFtlCurHdr[type].plane,
                                pRaidReq->raidGroup, pRaidReq->reqDoneCnt, pRaidReq->sRuIdx, pRaidReq->wlIdx));
                            LutMsg_SendDataOut(pRaidReq->raidGroup);
                        }
                        reqCnt++;
                        pRaidReq = pRaidReq->next;
                    }
                }
                pMsg->localParam[0]++;
                #else
                pMsg->localParam[0]++;
                #endif
            }
            else
            {
                pMsg->localParam[0] = cCommitActiveLutAckBuff;
                smLutInitFlag = SYNC_LUT_W_BUFF_FLAG;
            }
            #if (NPD_FEATURE_ENABLE)
            if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_NPD])
            {
                LutMsg_t *pNpdMsg = LutMsg_PopHead(FMSG_POOL_WAIT_NPD);
                LutMsg_PushTail(FMSG_POOL_FREE, pNpdMsg);
                Npd_LutPausePr();
            }
            #endif
            gLutProcShutdown = TRUE;
            pMsg->localParam[2] = SI_SLC_RU_PER_PU;
            break;
        }
        case cCommitActiveLutWaitFio :
        {

            if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] == FIO_MAX_REQ_NUM) &&
                (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] == (NUMBER_OF_HW_IO_CMD - 1)) &&
            #if (ENABLE_GC == TRUE)
                (gGcL2pMsgInfo.msgCnt[GC_MSG_POOL_FREE] == GC_MAX_L2P_MSG_CNT) &&
            #endif
                (gLutRelCnt == 0) && (gTaaCnt == TAA_SUBMISSION_QUEUE_PROC_CNT))
            {
                pMsg->localParam[0]++;
                smLutInitFlag = SYNC_LUT_W_BUFF_FLAG;
            }
            break;
        }
        case cCommitActiveLutAckBuff :
        {
            if(smLutInitFlag == SYNC_BUFFER_W_LUT_FLAG)
            {
                #if (LUT_TRACELOG_ENABLE == TRUE)
                TraceLogFormat_t       traceLogFormat     = {0};
                traceLogFormat.hostCmdId = 0xAABBEED2;
                traceLogFormat.type      = pMsg->localParam[0];
                traceLogFormat.nsId      = 0;
                TRACELOG_RECORD_INFO(cTrFormat, &traceLogFormat, sizeof(TraceLogFormat_t));
                #endif

                pMsg->localParam[0]++;
            }
            break;
        }
        case cCommitActiveLutStore :
        {
            gLutProcShutdown = FALSE;
            WarmBoot_StoreStaticArea(_CPU_FUNC_, bootMode);
            HalIpcc_UpdateConsumerQueueRdPtr(gLutIpccCqMgr[cHp2Lut_CqMonCmd], sizeof(MsgMon_t));
            HalIrqGic_Disable(cIrqB0TimerC1C2);
            volatile uint32_t* otfStatus = &rPmu.socRomSafemodeSetting[0];
            HalIrqGic_Disable(cIrqTimer3);
            HalIrqGic_Disable(cIrqTimer4);
            HalIrqGic_DistributorControl(DISABLE);
            HalIrqGic_CpuInterfaceControl(DISABLE);
            HalCpu_WaitForFwUpdated(_CPU_FUNC_, otfStatus);
            cmdStatus = FMSG_CMD_COMPLETE;
            break;
        }
        default:
            break;
    }
    return cmdStatus;
}

static tFMSG_CMD_STATUS LutMsg_GcEmergencyCheck(LutMsg_t* pMsg)
{
    //CHeck data -> lut ipcc is empty
    if ( (HalIpcc_PeekConsumerQueueEntry(gLutIpccCqMgr[cDa0Lut_CqL2pCmd], sizeof(IpcUpdtFrag_t)) == TRUE) || \
         (HalIpcc_PeekConsumerQueueEntry(gLutIpccCqMgr[cDa1Lut_CqL2pCmd], sizeof(IpcUpdtFrag_t)) == TRUE) )
    {
        D_PRINTF("[LUT ] Wait read cpu l2p req\n");
        return FMSG_CMD_POSTPONE;
    }
    else if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_MSB_UPDATE])
    {
        D_PRINTF("[LUT ] Wait msb done\n");
        return FMSG_CMD_POSTPONE;
    }
    else if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_SEND_CQ])
    {
        D_PRINTF("[LUT ] Wait send cq\n");
        return FMSG_CMD_POSTPONE;
    }
    else if (gLutMsgInfo.msgCnt[FMSG_POOL_WAIT_PROC])
    {
        D_PRINTF("[LUT ] Wait other msg done\n");
        return FMSG_CMD_POSTPONE;
    }
    // else if (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
    // {
    //     D_PRINTF("[LUT ] Wait Taa\n");
    //     return FMSG_CMD_POSTPONE;
    // }
    else
    {
        smEmergencyChkDone[2] = TRUE;

        //Tracelog
        uint32_t traceLogInfo = 0;

        traceLogInfo = 1;

        #if (DATA_TRACELOG_ENABLE)
        TRACELOG_RECORD_ERROR(cTrLutGcEmergencyCheckDone, &traceLogInfo, sizeof(uint32_t));
        #endif

        D_PRINTF("[LUT ] Emergency Check Done\n");
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);

        return FMSG_CMD_COMPLETE;
    }
}

//-----------------------------------------------------------------------------
/**
    Process Request Done
**/
//-----------------------------------------------------------------------------
static void Lut_ReqDone_Exception(FioReq_t* pReq)
{
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("LUT excetion req CSS|%d\n", pReq->sq.css));
    ASSERT(FALSE);
}

static void Lut_ReqDone_SI(FioReq_t* pReq)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();

    if (pReq->reqHdr.op == cReqMediaEraseSlc)
    {
        if (++gSysInfoMgr.eraseDone == (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))
        {
            if (gSysInfoMgr.status & SI_S_ERASE_FAIL)
            {
                gSysInfoMgr.badBankCnt++; // TraceLogNote Bank Info

                SYIN_TL_BANK_INFO(tLogSiOpMarkBadEr, BYTE_MASK, gSysInfoMgr.eraseBank);

                if ((gSysInfoMgr.status & SI_S_ESB) == FALSE) SyIn_NandEraseInit(FALSE);
                else                                          BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_FAIL);
            }
            else
            {
                gSysInfoMgr.ec[gSysInfoMgr.eraseBank]++;
                #if (CO_SUPPORT_OCP)
                SYSINFO->d.MiscData.d.InfoMgr.d.SIEraseCount[gSysInfoMgr.eraseBank]++;  //ocp getlog 0xc0
                #endif
                SI_SET_ERASEBMP(gSysInfoMgr.eraseBank);
                SYIN_TL_BANK_INFO(tLogSiOpErDone, BYTE_MASK, gSysInfoMgr.eraseBank);

                Debug_Log(cLogSysInfo, cLogDebug, ("[SI  ] Erase Done BankIdx|%d Die|%d EBM|0x%x\n", gSysInfoMgr.eraseBank, pReq->reqHdr.die, gSysInfoMgr.bitmapErase));
            }
        }
    }
    else if (pReq->reqHdr.op == cReqMediaWriteSlc)
    {
        gSysInfoMgr.doneJob++;
        if ((gSysInfoMgr.status & SI_S_WRITE_FAIL) == FALSE)
        {
            if ((gSysInfoMgr.doneJob == gSysInfoMgr.numJob) && (gSysInfoMgr.areaNandIdx == cSiNandAreaMainIdx))
            {
                #if SI_QUICKSEARCH == TRUE
                SyIn_NorQIwrite(gSysInfoMgr.readIdx[cSiTrunkMain], cSiTrunkMain, SFH_SECTOR(QUICK_IDX), SFH_SECTOR_CNT(QUICK_IDX), gSysInfoMgr.readDie[cSiTrunkMain], deviceId, pSfDevices);
                SI_PRINT_PAA(gSysInfoMgr.readIdx[cSiTrunkMain], gSysInfoMgr.readDie[cSiTrunkMain], "[SIHW] Main"); // TraceLogNote SysInfo Status

                SyInLogPara_t cLogPara = {0};
                cLogPara.dw[0] = cSiTrunkMain;
                cLogPara.dw[1] = gSysInfoMgr.readIdx[cSiTrunkMain].all;
                cLogPara.dw[2] = gSysInfoMgr.readDie[cSiTrunkMain];
                cLogPara.dw[3] = gSysInfoMgr.status;
                cLogPara.dw[4] = gSysInfoMgr.bitmapErase;
                SYIN_TL_COMMON_INFO(tLogSiComOpWrDone, 0, &cLogPara);
                #endif
            }
        }
    }
    else
    {
        // gSysInfoMgr.readBmpDone |= BIT(DIE_TO_CH(pReq->reqHdr.die));
        // Arthur check this, please
        SI_SET_READBMPDONE(DIE_TO_CH(pReq->reqHdr.die), gFioPaaBuf[FIO_GET_BUF_IDX(BIT(DIE_TO_CH(pReq->reqHdr.die)))].b.plane);
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#if (FTL_RANDOM_SSLOG_WRITE_FAILED == TRUE)
uint32_t gSsLogFailedCnt = 0;
uint32_t gSsLogFailedTotalCnt = 0;
#endif
#if (FTL_RANDOM_LASTLOG_WRITE_FAILED == TRUE)
uint32_t gLastLogFailedCnt = 0;
#endif
static void Lut_ReqDone_SSLOG(FioReq_t* pReq)
{
    #if (FTL_RANDOM_LASTLOG_WRITE_FAILED == TRUE)
    if(pReq->sq.flushIdx >= FTL_LAST_LOG_PLP_CMD_START)
    {
        if ((GetRandomNumber(1,10) % 2 == 0) && gLastLogFailedCnt < 3)
        {
            gLastLogFailedCnt++;
            D_PRINTF("[SLOG] Write Failed Trigger! in %d pu|%d sru|0x%2X %d\n" , pReq->sq.flushIdx,pReq->reqHdr.die,pReq->sRu , gLastLogFailedCnt);
            Lut_ReqError_SSLOG(pReq);
            return;
        }
    }
    #endif
    #if (FTL_RANDOM_SSLOG_WRITE_FAILED == TRUE)
    //if (GetRandomNumber(1,10) % 8 == 0)
    {
        if(++gSsLogFailedCnt>= 8000 && !SsLogError_IsFull())
        {
            //if(gFioPaaBuf[FIO_GET_BUF_IDX(pReq->reqHdr.rid)].b.page == 0)
            {
                D_PRINTF("[SLOG] Write Failed Trigger! in %d pu|%d sru|0x%2X\n" , pReq->sq.flushIdx,pReq->reqHdr.die,pReq->sRu );
                Lut_ReqError_SSLOG(pReq);
                gSsLogFailedCnt = 0;
                return;
            }

        }
    }

    #endif
    uint32_t jobIdx;

    gDbgSporMgr.dgFlushDone++;


    //----------Log Flush-----------

    if(pReq->sq.flushIdx >= FTL_LAST_LOG_PLP_CMD_START)
    {
        #if (PLP_LOG_MUTE == FALSE)
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SLOG] LLog %d FD!\n" ,pReq->sq.flushIdx));
        #endif
    }
    else if(pReq->sq.flushIdx >= FTL_LOG_FIO_CMD_START)
    {
        jobIdx   = FTL_FIO_SSLOG_JOB(pReq->sq.flushIdx);
        if(++gLogQueueMgr.logJob[jobIdx].doneCnt >= FTL_SSLOG_FLUSH_TIME)
        {
            SsLogQueue_PushLogFlushQueue(FTL_LOG_FLUSH_FREE_POOL , jobIdx);
        }
        gLogQueueMgr.issueCnt--;
    }

    #if FTL_LOG_FLUSH_DEBUG == TRUE
    if(gDebug)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive CPL IDX|%3d issue |%5d done |%5d fioCnt|%6d\n"
        , pReq->sq.flushIdx,gDbgSporMgr.dgFlushIssue,gDbgSporMgr.dgFlushDone,gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE]));

        for(int i = 0 ; i < BE_CPU_NUM;i++)
        {
            D_PRINTF("[FTL ]gMediaReqCnt [%d] %d", i ,gMediaReqCnt[i]);
        }
        D_PRINTF("\n");
        if(pReq->sq.flushIdx >= FTL_LOG_FIO_CMD_START)
        {
            D_PRINTF("[FTL ] flushDone job:%d cnt:%d\n",jobIdx , gLogQueueMgr.logJob[jobIdx].doneCnt );
            if(gLogQueueMgr.logJob[jobIdx].doneCnt >= FTL_SSLOG_FLUSH_TIME)
            {
                D_PRINTF("[FTL ]LogFlush Job %d completed! pool issueCnt|%d freeCnt|%d\n"
                    ,jobIdx, gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_ISSUE_POOL].cnt , gLogQueueMgr.queueInfo[FTL_LOG_FLUSH_FREE_POOL].cnt);
            }
        }
    }
    #endif
    //--------------------------------

    pReq->reqHdr.op   = cReqMediaOpStart;
    pReq->sq.flushIdx = 0;
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Lut_SetRaidFio(pReq , FALSE);
    #endif
}
static void Lut_ReqDone_Erase(FioReq_t* pReq)
{
    gMiniSruMgr->maxJob--;
    if(++gMiniSruMgr->doneCnt >= (gSlcBadBlk[pReq->sq.cmdIdx].remainCnt + 1))
    {
        //D_PRINTF("[ERR][DONE] doneCnt%d rmCnt %d\n" , gMiniSruMgr->doneCnt , gSlcBadBlk[pReq->sq.cmdIdx].remainCnt + 1);

        gMiniSruMgr->miniDie = gMiniSruMgr->issueCnt = gMiniSruMgr->doneCnt = 0;
        MINI_SRU_NODE_EC(pReq->sq.cmdIdx)++;
        MiniRU_PushTail(MINIRU_STATE_ERASE, MiniRU_PopHead(MINIRU_STATE_FREE));
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

static void Lut_ReqDone_Shutdown(FioReq_t* pReq)
{
    // Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive CPL PU|%3d\n", pReq->reqHdr.die));
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */

    //D_PRINTF("[L2P] DONE: group %d RaidCnt:%d\n", pReq->sq.raidGroup,  gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]);
    Lut_SetRaidFio(pReq , FALSE);
    #endif
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
static void Lut_ReqDone_POR(FioReq_t* pReq)
{
    // Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive CPL PU|%3d\n", pReq->reqHdr.die));
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
static void Lut_ReqDone_Raid(FioReq_t* pReq)
{
    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t* pRaidReq = &gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC];
    //D_PRINTF("[RAID] DONE: group %d RaidCnt:%d\n", pReq->sq.raidGroup, gRaidReqInfo->reqCnt[RAID_REQ_POOL_SLC_FREE]);
    Raid_PushReq(RAID_REQ_POOL_SLC_FREE, &gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC]);
    #endif
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
static void Lut_ReqDone_SPOR(FioReq_t* pReq)
{
    // Debug_Log(cLogFtl ,cLogInfo, ("[LUT ] SPOR  req done\n"));
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
static void Lut_ReqDone_FullDump(FioReq_t* pReq)
{
    if (pReq->reqHdr.op == cReqMediaEraseSlc)
    {
        if (++gFullDumpInfo.eraseDone != (SI_PARTITION_FULLDUMP_COUNT))
        {
            if (gFullDumpInfo.status & FD_S_ERASE_FAIL)
            {
                gFullDumpInfo.eraseFailCnt++;
                BIT_CLR(gFullDumpInfo.status, FD_S_ERASE_FAIL);
                Debug_Log(cLogDebugDump, cLogInfo, ("[FD] Erase Fail Cnt%d\n", gFullDumpInfo.eraseFailCnt));
            }
        }
    }
    else if (pReq->reqHdr.op == cReqMediaWriteSlc)
    {
        gFullDumpInfo.doneJob++;
        if ((gFullDumpInfo.status & FD_S_WRITE_FAIL) == FALSE)
        {
            if (gFullDumpInfo.doneJob == FD_TOTAL_JOB)
            {
                Debug_Log(cLogDebugDump, cLogInfo, ("[FD] Finish BlkIdx:%d Page:%d\n", gFullDumpInfo.endBlkIdx, gFullDumpInfo.endPaa.b.page));

                // Record Nand info in Debug dump info
                DebugDumpFlush_RecordNandInfo();
                Debug_Log(cLogDebugDump, cLogInfo, ("[FD] Fulldump info record\n"));
            }
        }

    }
    else
    {
        gFullDumpInfo.doneJob++;
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
static void Lut_ReqDone_WLL(FioReq_t* pReq)
{
    if (pReq->reqHdr.op == cReqMediaEraseSlc)
    {
        if (pReq->sq.cmdIdx != WLL_ERASE_ALL && pReq->sq.cmdIdx != WLL_ERASE_ALL_END)
        {
            gWLLInfo.eraseDoneBlkId++;
            gWLLInfo.eraseBmp |= BIT(gWLLInfo.wrDoneBlkCnt);
            BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
            SYSINFO->d.MiscData.d.wllInfo.eraseDoneBlkId = gWLLInfo.eraseDoneBlkId;
            SYSINFO->d.MiscData.d.wllInfo.eraseBmp       = gWLLInfo.eraseBmp;
            END_MULTI_CS(cSpinLockWorkLoadLog);
            WorkLoadLogFlush_NandWrite(gWLLInfo.wrPorcBuf, gWLLInfo.wrProcFlag);
        }
        else
        {
            if (pReq->sq.cmdIdx == WLL_ERASE_ALL_END)
            {
                gWLLInfo.eraseAllEnd = WLL_ERASE_ALL_END;
                Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Erase All Finish\n"));
            }
        }
    }
    else if (pReq->reqHdr.op == cReqMediaWriteSlc)
    {
        if (pReq->sq.cmdIdx == WLL_PP_WRITE)
        {
            gWLLInfo.close = false;
        }

        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Write Finish\n"));
    }
    else
    {
        gWLLInfo.rdDonePage++;
        gWLLInfo.rdComRqCnt++;
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#endif

static void Lut_ReqDone_PLPSI(FioReq_t* pReq)
{
    if (pReq->reqHdr.op == cReqMediaWriteSlc && pReq->sq.cmdIdx == 0)
    {
        gPlpSIInfo.doneJob++;
        #if (!(CHK_FW_TYPE(FW_AGING)))
        if (gPlpSIInfo.doneJob % PLP_MRK_SYS_CNT == 0) {Lut_SendPlpMarker(PlpMrkSyncSysinfoEvery48Jobs);}
        #endif
        if ((gPlpSIInfo.status & SI_S_WRITE_FAIL) == FALSE)
        {
            if (gPlpSIInfo.doneJob == gPlpSIInfo.numJob)
            {
                if (gPlpSIInfo.areaNandIdx == gPLPSINANDTable[gPlpSIInfo.areaIdx].area)
                {
                    if(gPlpSIInfo.areaIdx == cSiNandAreaMainIdx)
                    {
                        gPlpSIInfo.status |= SI_S_PLPSIWRITE_DONE;
                        gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].tag = gPLPSINANDTable[gPlpSIInfo.areaIdx].areatag;
                        Debug_Log(cLogSpor, cLogDebug, ("[LUT] SI TAG[%x] SPAA[%x] AUCNT[%x] area[%x] idx|%d\n", gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].tag, gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa, gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].auCnt, gPLPSINANDTable[gPlpSIInfo.areaIdx].area, gPlpSIInfo.areaIdx));
                        #if (PLP_LOG_MUTE == FALSE)
                        Debug_Log(cLogSpor, cLogInfo, ("[LUT]  PLPSI All Done|%x\n", gPlpSIInfo.status));
                        #endif
                    }
                    else
                    {
                        gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].tag = gPLPSINANDTable[gPlpSIInfo.areaIdx].areatag;
                        Debug_Log(cLogSpor, cLogDebug, ("[LUT] SI TAG[%x] SPAA[%x] AUCNT[%x] area[%x] idx|%d\n", gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].tag, gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].startPaa, gPlpStateInfo.areaPLPSI[gPlpSIInfo.areaIdx].auCnt, gPLPSINANDTable[gPlpSIInfo.areaIdx].area, gPlpSIInfo.areaIdx));
                    }
                }
                else
                {
                    Debug_Log(cLogSpor, cLogWarning, ("[LUT] Save SysInfo fail areaNandIdx|%d NandTableareaIdx|%d area|%d\n", gPlpSIInfo.areaNandIdx, gPlpSIInfo.areaIdx, gPLPSINANDTable[gPlpSIInfo.areaIdx].area));
                    ASSERT(0);
                }
                if (gPlpSIInfo.areaIdx > 0) gPlpSIInfo.areaIdx--;
            }
        }
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED)
    RaidReq_t* pHeadReq;
    if(pReq->sq.raidCmd == RAID_CMD_XOR)
    {
        gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC].reqDoneCnt++;
        pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_SLC_PLP];
        Debug_Log(cLogSpor, cLogDebug, ("Cmplt Cmd==0 Group|%d reqDoneCnt|%d pHeadReq->reqDoneCnt|%d\n", pReq->sq.raidGroup, gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC].reqDoneCnt, pHeadReq->reqDoneCnt));
        while (pHeadReq != NULL)
        {
            // if(pHeadReq->reqDoneCnt == (MINISRU_PER_DIE - 1))
            if(pHeadReq->reqDoneCnt == (gSlcBadBlk[pReq->sRu].remainCnt))
            {
                Debug_Log(cLogSpor, cLogDebug, ("Flush Full group|%d Wl|%d sRu|%d\n", pHeadReq->raidGroup, pHeadReq->wlIdx, pHeadReq->sRuIdx));
                SyIn_PlpRaidFlush(pHeadReq);
                Raid_PopReqHead(RAID_REQ_POOL_SLC_PLP);
                pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_SLC_PLP];
            }
            else
            {
                break;
            }
            pHeadReq = gRaidReqInfo->head[RAID_REQ_POOL_SLC_PLP];
        }
    }
    else if(pReq->sq.raidCmd == RAID_CMD_PARITYOUT)
    {
        pHeadReq = &gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC];
        Debug_Log(cLogSpor, cLogDebug, ("Free  Save SysInfo failFull group|%d Wl|%d sRu|%d\n", pReq->sq.raidGroup, gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC].wlIdx, gRaidReqBuf[pReq->sq.raidGroup - RAID_REQ_NUM_TLC].sRuIdx));
        Raid_PushReq(RAID_REQ_POOL_SLC_FREE, pHeadReq);
    }
    #endif

}

static void Lut_ReqDone_PorRaid(FioReq_t* pReq)
{
    if (pReq->reqHdr.status)
    {
        // To Do: raise Plp erro tag
        if (pReq->reqHdr.op == cReqMediaReadSlc)
        {
            Debug_Log(cLogFtl, cLogInfo, ("SD RAID read Fail\n"));
        }
        else
        {
            Debug_Log(cLogFtl, cLogInfo, ("SD RAID Flush Fail\n"));
        }

        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }
    else
    {
        FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
    }

    #if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    RaidReq_t* pHeadReq;
    if(pReq->reqHdr.op == cReqMediaRaidDataOut)
    {
        Paa_t    paa = {0};
        uint32_t bfrAddrTmp;
        uint32_t bfrAddr = (pReq->sq.bufAddr << SSD_ADDR_SHIFT);
        uint32_t subPageCount = 0;
        uint32_t auCount = 0, auSize, idx, oldBufAdr, newBufAdr, copySize;
        uint8_t  ofst;

        auSize   = gNfInfo.sizeFrag;
        auCount  = pReq->sq.paaCnt;
        ofst     = sizeof(Aux_t);
        copySize = gNfInfo.sizeFrag;
        // reorganize buffer (delete CRC)
        paa.all = pReq->sq.paaAddr;
        for (idx = 0; idx < auCount; idx++)
        {
            oldBufAdr = bfrAddr + (idx * (copySize + ofst)) + ofst;
            if (paa.b.plane == 1)
            {
                newBufAdr = bfrAddr + (idx * auSize) - (ofst * auCount);
            }
            else
            {
                newBufAdr = bfrAddr + (idx * auSize);
            }
            FTL_CopyBuffer(newBufAdr, oldBufAdr, auSize);
        }
        uint32_t crc32;
        if (paa.b.plane == 1)
        {
            crc32 = CalcCrc32((void*)((pReq->sq.bufAddr << SSD_ADDR_SHIFT) - (ofst * auCount)), pReq->sq.paaCnt * gNfInfo.sizeFrag);
        }
        else
        {
            crc32 = CalcCrc32((void*)(pReq->sq.bufAddr << SSD_ADDR_SHIFT), pReq->sq.paaCnt * gNfInfo.sizeFrag);
        }
        Debug_Log(cLogSpor, cLogInfo, ("[RAID] FT|%02x RG|%02x CRC32|%x\n", pReq->miniState, pReq->sq.raidGroup, crc32));
        ASSERT(pReq->miniState < 32);
        smSDFtlRaidReadBMP |= BIT(pReq->miniState); // Set BIT
        return;
    }
    // deal with plp raid flush
    if(pReq->sq.raidCmd == RAID_CMD_XOR)
    {
        Lut_SetRaidFio(pReq , FALSE);
    }
    else if (pReq->sq.raidCmd == RAID_CMD_XORONLY)
    {
        ASSERT((smSDFtlRaidReadBMP & BIT(pReq->miniState)));
        smSDFtlRaidReadBMP &= ~BIT(pReq->miniState); // Clear BIT
        Debug_Log(cLogFtl, cLogInfo, ("[LUT ] Recovery FT|%02x RG|%x parity\n", pReq->miniState, pReq->sq.raidGroup));
    }
    else
    {
        D_PRINTF("Raid cmd|%d\n", pReq->sq.raidCmd);
        ASSERT(0);
    }
    #endif
    pReq->sq.cmdIdx = 0; // clear cmdIdx
}

static void Lut_ReqError_Exception(FioReq_t* pReq)
{
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("LUT Request Error excetion req CSS|%d\n", pReq->sq.css));
    ASSERT(FALSE);
}

static void Lut_ReqError_SI(FioReq_t* pReq)
{

    if (pReq->reqHdr.op != cReqMediaReadSlc)
    {
        if (pReq->reqHdr.op == cReqMediaWriteSlc)
        {
            gSysInfoMgr.doneJob++;
            BIT_SET(gSysInfoMgr.status, SI_S_WRITE_FAIL); // TraceLogNote SysInfo Status

            SyInLogPara_t cLogPara = {0};
            cLogPara.dw[0] = pReq->sq.cmdIdx;
            cLogPara.dw[1] = gSysInfoMgr.BankIdx[pReq->sq.cmdIdx];
            cLogPara.dw[2] = pReq->reqHdr.die;
            cLogPara.dw[3] = gSysInfoMgr.status;
            cLogPara.dw[4] = gSysInfoMgr.bitmapErase;
            SYIN_TL_COMMON_INFO(tLogSiComOpWrFail, 0, &cLogPara);
            // BIT_SET(gSysInfoMgr.status, SI_S_MOVE); // mark to avoid bank move twice

            if (gSysInfoMgr.badBank[gSysInfoMgr.BankIdx[pReq->sq.cmdIdx]] != SYSINFO_NAND_BANK_BAD)
            {
                gSysInfoMgr.badBank[gSysInfoMgr.BankIdx[pReq->sq.cmdIdx]] = SYSINFO_NAND_BANK_BAD; //Mark BadBank
                gSysInfoMgr.badBankCnt++; // TraceLogNote Bank Info

                SYIN_TL_BANK_INFO(tLogSiOpMarkBadWr, pReq->sq.cmdIdx, gSysInfoMgr.BankIdx[pReq->sq.cmdIdx]);
                D_PRINTF("BAD Bank|%d Trunk|%d\n", gSysInfoMgr.BankIdx[pReq->sq.cmdIdx], pReq->sq.cmdIdx);
            }
        }
        else if (pReq->reqHdr.op == cReqMediaEraseSlc)
        {
            BIT_SET(gSysInfoMgr.status, SI_S_ERASE_FAIL); // TraceLogNote Sysinfo Status

            SyInLogPara_t cLogPara = {0};
            // cLogPara.dw[0] = 0;
            cLogPara.dw[1] = gSysInfoMgr.eraseBank;
            cLogPara.dw[2] = pReq->reqHdr.die;
            cLogPara.dw[3] = gSysInfoMgr.status;
            cLogPara.dw[4] = gSysInfoMgr.bitmapErase;
            SYIN_TL_COMMON_INFO(tLogSiComOpErFail, 0, &cLogPara);

            gSysInfoMgr.badBank[gSysInfoMgr.eraseBank] = SYSINFO_NAND_BANK_BAD;
            gSysInfoMgr.eraseDone++;
            D_PRINTF("Bad Bank|%d Done|%d\n", gSysInfoMgr.eraseBank, gSysInfoMgr.eraseDone);
            if (gSysInfoMgr.eraseDone == (SI_DPB * SYSINFO_NAND_COUNT_ACCUM))
            {
                gSysInfoMgr.badBankCnt++; // TraceLogNote Bank Info
                D_PRINTF("Bad Bank|%d\n", gSysInfoMgr.eraseBank);

                SYIN_TL_BANK_INFO(tLogSiOpMarkBadEr, 0xFF, gSysInfoMgr.eraseBank);

                if ((gSysInfoMgr.status & SI_S_ESB) == FALSE) SyIn_NandEraseInit(FALSE);
                else                                          BIT_CLR(gSysInfoMgr.status, SI_S_ERASE_FAIL);
            }
        }
        MEM_COPY(&SYSINFO->d.MiscData.d.InfoMgr.d.SIBadBank, &gSysInfoMgr.badBank, SI_NAND_MAX_BANK);
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

static void Lut_ReqError_SSLOG(FioReq_t* pReq)
{
    uint32_t jobIdx;
    if(pReq->sq.flushIdx >= FTL_LAST_LOG_PLP_CMD_START)
    {
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[SLOG] LLog %d FD!\n" ,pReq->sq.flushIdx));
    }
    // else if(pReq->sq.flushIdx >= FTL_LOG_FIO_CMD_START)
    // {
    //     jobIdx   = FTL_FIO_SSLOG_JOB(pReq->sq.flushIdx);
    //     if(++gLogQueueMgr.logJob[jobIdx].doneCnt >= FTL_SSLOG_FLUSH_TIME)
    //     {
    //         SsLogQueue_PushLogFlushQueue(FTL_LOG_FLUSH_FREE_POOL , jobIdx);
    //     }
    //     gLogQueueMgr.issueCnt--;
    // }
    gDbgSporMgr.dgFlushDone++;
    //#if FTL_LOG_FLUSH_DEBUG == TRUE
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive ERR PU|%3d\n", pReq->reqHdr.die));
    //#endif

    if(pReq->sq.flushIdx >= FTL_LAST_LOG_PLP_CMD_START)
    {
        #if (PLP_SERVICE_TEST && !CHK_FW_TYPE(FW_AGING))
        Lut_SendPlpMarker(PlpMrkSyncFtlLastLogError);
        //SSLogNand_LastLogFlushErrorNandJob(pReq);
        #endif
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* kk?   OneBinOK*/
        Lut_SetRaidFio(pReq , FALSE);
        #endif
    }
    else
    {
        #if(FTL_SPOR_WRITE_FAILED_INGORE == FALSE)
        FTL_SetBadBlock(pReq->sRu, pReq->reqHdr.die, pReq->reqHdr.op);
        #endif
        #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* kk?   OneBinOK*/
        Lut_SetRaidFio(pReq , TRUE);
        #endif
        SSLogNand_FlushErrorNandJob(pReq);
    }
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
/*
static void Lut_ReqError_ProcSlcErase(FioReq_t* pReq)
{
    // setbadblock
    FTL_SetBadBlock(pReq->sRu, pReq->reqHdr.die, pReq->reqHdr.op);

    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive ERR PU|%3d\n", pReq->reqHdr.die));
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
*/

static void Lut_ReqError_Raid(FioReq_t* pReq)
{
    if ((pReq->sq.css != BE_REQ_RAID) || (pReq->reqHdr.op != cReqMediaWriteSlc))
    {
        ASSERT(0);
    }
    FTL_SetBadBlock(pReq->sRu, pReq->reqHdr.die, pReq->reqHdr.op);
    FTL_InitPorInfo();

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Raid_PushReq(RAID_REQ_POOL_SLC_FREE, &gRaidReqBuf[pReq->sq.raidGroup- RAID_REQ_NUM_TLC]);
    #endif
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
static void Lut_ReqError_SPOR(FioReq_t* pReq)
{
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

#if CO_SUPPORT_LOGPAGE_SMART
void Lut_SmartAttrOperation(void)
{
    uint32_t endurancePer = 0;
    uint16_t blkIdx;
    uint32_t totalEraseCnt = 0;
    uint16_t totalsmBadPoolBlkCnt = 0, totalfreepoolcnt = 0,aveEc,percentageUsed ;
    uint64_t HostBlkCnt1 = 0;
    uint32_t HostBlkCnt = 0;
    uint64_t usercap = User_Capacity_OP7;


    //TODO: 128bit form two 64bit
    if(!gNvmeSmartLutlog)
    {
        Debug_Log(cLogCommon, cLogInfo,("[debug] gNvmeSmartLutlog is NULL\n"));
        return;
    }

    #if (SUPPORT_READ_ONLY_MODE == FALSE)
    //---------------------------availablespare--------------------------------------

    HostBlkCnt1 = (uint64_t)(JEDEC_GB_TO_LBA_4KB(usercap / GBYTE)) * HAU_SIZE / (gNfInfo.sizePage);
    HostBlkCnt =  (HostBlkCnt1) /
                  (gNfInfo.numCh *
                  gNfInfo.numCe *
                  gNfInfo.numLun *
                  gNfInfo.numPlane *
                  gNfInfo.numPage
                  );

    for(uint16_t pu = 0; pu < gNfInfo.numDie; pu++)
    {
        //freepoolcnt = PU_POOL_CNT(pu, RU_STATE_FREE);
        totalfreepoolcnt += PU_POOL_CNT(pu, RU_STATE_FREE);
    }
    gNvmeSmartLutlog->availableSpare = (totalfreepoolcnt / gNfInfo.numDie) - (HostBlkCnt * 103/100);

    //----------------------badpoolcnt----------------------------------
    for(uint16_t pu = 0; pu < gNfInfo.numDie; pu++)
    {
        //smBadPoolBlkCnt = PU_POOL_CNT(pu, RU_STATE_DEFECT);
        totalsmBadPoolBlkCnt += PU_POOL_CNT(pu, RU_STATE_DEFECT);
    }
    #if (_RAW_SIZE_13_OP_ == ENABLE)
    totalsmBadPoolBlkCnt = 0;
    #endif
    gNvmeSmartLutlog->badPoolBlkCnt = totalsmBadPoolBlkCnt;

    //-----------Percentage Used, WearLevelingCount (DELL), Wear Range Delta (WCS)--------------------
    for(blkIdx = 0; blkIdx < gNfInfo.numBlockPhysical; blkIdx++)
    {
        totalEraseCnt += gSRuNodeBuff[blkIdx].eraseCnt;
    }

    endurancePer = (totalEraseCnt * 100) / ( totalfreepoolcnt * SI_SMART_NAND_ENDURANCE);

    if (endurancePer > 0xFF)
    {
        gNvmeSmartLutlog->percentageUsed = 0xFF;
    }
    else
    {
        gNvmeSmartLutlog->percentageUsed = (uint8_t)endurancePer;
    }
    #else
    //uint32_t maxEcCnt;

    gNvmeSmartLutlog->availableSpare    = DEVICE_AVAILABLE_SPARE;
    gNvmeSmartLutlog->badPoolBlkCnt     = CURR_BAD_RU_CNT;

    //TODO : percent use flow

    //maxEcCnt = (uint32_t)(*((uint32_t*)(smCurMaxEc)));   //Temp Use max value, need to sync with statistic E70 Erase Count(Maximum/block)
    // gNvmeSmartLutlog->percentageUsed = 100 * maxEcCnt / SI_SMART_NAND_ENDURANCE;
    //gNvmeSmartLutlog->percentageUsed = ((100 * maxEcCnt) / SI_SMART_NAND_ENDURANCE);
    totalEraseCnt = 0;

    for(blkIdx = SI_SLC_RU_PER_PU; blkIdx < gNfInfo.numBlockLogical; blkIdx++)
    {
        totalEraseCnt += gSRuNodeBuff[blkIdx].eraseCnt;
    }
    aveEc = totalEraseCnt / gNfInfo.numBlockLogical;
    percentageUsed = ((100 * aveEc) / SI_SMART_NAND_ENDURANCE);

    if (percentageUsed > 100) percentageUsed = 100;

    gNvmeSmartLutlog->percentageUsed = percentageUsed;
    Debug_Log(cLogCommon, cLogDebug,("[LUT] percentageUsed:%d EC ave:%d. total:%d\n", percentageUsed, aveEc, totalEraseCnt));
    Debug_Log(cLogCommon, cLogDebug,("[LUT ] AVASPARE|%03d, PercntUse|%03d, Count -> Good|%d, Host|%d, BAD|%d maxEcCnt|%d\n", DEVICE_AVAILABLE_SPARE, gNvmeSmartLutlog->percentageUsed,
        CURR_OP_GOOD_RU_CNT, HOST_BLK_CNT, CURR_BAD_RU_CNT, maxEcCnt));
    #endif
}


static tFMSG_CMD_STATUS LutMsg_SmartOp(MsgSmart_t* pSmartCmd)
{

    MsgSmart2Admin IpcAdminMsg = {0};
    Error_t result             = cEcNoError;

    switch(pSmartCmd->smart_option)
    {
        case SMART_INIT_ADDR:
        {
            gNvmeSmartLutlog      = (NvmeSmartLutLog_t *)(pSmartCmd->log_address1);
            gNvmeSmartIOBackuplog = (NvmeSmartIOBackupLog_t *)(pSmartCmd->log_address2);
            LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t*)pSmartCmd);
            break;
        }
        #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
        case SMART_SNAPSHOT:
        #endif
        case SMART_CLEAR:
        case SMART_GETLOGE:
        case SMART_BACKUP:
        {
            Debug_Log(cLogCommon, cLogInfo, (" [SMART] Lut smart_option = %d\n", pSmartCmd->smart_option));
            Lut_SmartAttrOperation();

            if (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
            {
                IpcAdminMsg.opcode       = cAdminOpcSmart;
                IpcAdminMsg.smart_option = pSmartCmd->smart_option;
                IpcAdminMsg.RAE          = pSmartCmd->RAE;
                IpcAdminMsg.isMiCmd      = pSmartCmd->isMiCmd;
                IpcAdminMsg.smart_Bitmap = Lut_CtrlBitmap;
                IpcAdminMsg.pCallBack    = pSmartCmd->pCallBack;

                result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(MsgSmart2Admin));
                if(result != cEcNoError)
                {
                    ASSERT(0);
                }

                LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t *)pSmartCmd);
            }
            else
            {
                LutMsg_PushTail(FMSG_POOL_WAIT_PROC,(LutMsg_t *)pSmartCmd);
            }

            break;
        }
        default:
            Debug_Log(cLogCommon, cLogError, (" [SMART] No option|%d\n", pSmartCmd->smart_option));
            break;
    }

    return FMSG_CMD_COMPLETE;
}
#endif

DRAM_CODE static tFMSG_CMD_STATUS LutMsg_telemetry(IpcAdminCmdEntry_t* pTelemetryCmd)
{
    uint32_t result = cEcNoError;
    IpcAdminStatusEntry_t IpcAdminMsg= {0};

    if (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        //Smart
        Lut_SmartAttrOperation();

        //WLL
        WorkLoadLogFlush_TeleReadFirst((uint32_t)pTelemetryCmd->internal.teleBufferAdr);

        if (pTelemetryCmd->internal.pageOffset >= TELHI_WLL_NAND_OFFSET)
        {
            WorkLoadLogFlush_TeleRead(pTelemetryCmd->internal.pageOffset, (uint32_t)pTelemetryCmd->internal.teleBufferAdr);
        }

        IpcAdminMsg.tel_Bitmap = Lut_Bitmap;
        IpcAdminMsg.isMiCmd    = pTelemetryCmd->isMiCmd;
        IpcAdminMsg.pCallBack  = pTelemetryCmd->pCallBack;
        IpcAdminMsg.hostCmdId  = pTelemetryCmd->hostCmdId;

        Debug_Log(cLogCommon, cLogInfo,("[Lut Tele] Complete\n"));

        result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));

        if(result != cEcNoError)
        {
            ASSERT(0);
        }
        LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t*)pTelemetryCmd);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_PROC,(LutMsg_t*)pTelemetryCmd);
    }

    return FMSG_CMD_COMPLETE;
}

DRAM_CODE static tFMSG_CMD_STATUS LutMsg_telemetryCtrl(IpcAdminCmdEntry_t* pTelemetryCmd)
{
    uint32_t result;
    IpcAdminStatusEntry_t IpcAdminMsg = {0};

    #if (FULLDUMP_ENABLE)
    uint64_t bufAddr1 = (uint64_t)(pTelemetryCmd->internal.teleBufferAdr + TELCI_FULLDUMP_FIRST_OFFSET);
    uint64_t bufAddr2 = (uint64_t)(pTelemetryCmd->internal.teleBufferAdr + TELCI_COPY_BUF_OFFSET);
    uint32_t offset   = pTelemetryCmd->internal.pageOffset;
    #endif

    if (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        IpcAdminMsg.tel_Bitmap = Lut_CtrlBitmap;
        IpcAdminMsg.isMiCmd    = pTelemetryCmd->isMiCmd;
        IpcAdminMsg.pCallBack  = pTelemetryCmd->pCallBack;
        IpcAdminMsg.hostCmdId  = pTelemetryCmd->hostCmdId;

        // Full Dump
        #if (FULLDUMP_ENABLE)

        //Read Full Dump First 144K
        DebugDumpFlush_ProcData(cDD_Read, bufAddr1, TELCI_FULLDUMP_FIRST_OFFSET);

        if (offset >= TELCI_FULLDUMP_OFFSET)
        {
            DebugDumpFlush_ProcData(cDD_Read, bufAddr2, offset);

            uint8_t* src = (uint8_t *)bufAddr2 + ((offset - TELCI_FULLDUMP_OFFSET) % (gNfInfo.sizePage));
            uint8_t* dst = (uint8_t *)(pTelemetryCmd->internal.teleBufferAdr + TELCI_REMAIN_OFFSET);
            MEM_COPY(dst, src, TELCI_MAX_TRANSFER_SIZE);
            D_PRINTF("[DD] Full Dump Copy\n");
        }
        #endif

        result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));

        if(result != cEcNoError)
        {
            ASSERT(0);
        }
        LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t*)pTelemetryCmd);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_PROC,(LutMsg_t*)pTelemetryCmd);
        // Debug_Log(cLogCommon, cLogInfo,("[debug] cLutAd_SqAdCmd is full\n"));
    }

    return FMSG_CMD_COMPLETE;
}

DRAM_CODE static tFMSG_CMD_STATUS LutMsg_VUC(IpcAdminCmdEntry_t* pVendorUniqueCmd)
{
    IpcAdminStatusEntry_t IpcAdminMsg= {0};
    uint32_t* pSrsBuffer    = (uint32_t*)pVendorUniqueCmd->internal.buffer;
    uint32_t offset         = pVendorUniqueCmd->internal.offset;
    uint32_t numDword       = pVendorUniqueCmd->internal.size;
    uint32_t result, idx, start, len, end;
    uint16_t ru, pu, miniSru = 0xFFFF;
    uint8_t reqSubOpc       = pVendorUniqueCmd->internal.reqSubOpc;

    idx   = 0;
    len   = 255;
    start = (offset * len);
    end   = ((offset + 1) * len);

    if (!gStopBgTrim)
    {
        gStopBgTrim = TRUE;
    }

    if ((gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] != FIO_MAX_REQ_NUM) ||
        (gLutMsgInfo.msgCnt[FMSG_POOL_FREE] != (NUMBER_OF_HW_IO_CMD - 1)) ||
    #if (ENABLE_GC == TRUE)
        (gGcL2pMsgInfo.msgCnt[GC_MSG_POOL_FREE] != GC_MAX_L2P_MSG_CNT) ||
    #endif
        (gLutRelCnt != 0) || (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT))
    {
        // Debug_Log(cLogCommon, cLogInfo,("[Lut Vuc] gFioReqInfo|%d gLutMsgInfo|%d gGcL2pMsgInfo|%d gLutRelCnt|%d gTaaCnt|%d \n",
        //     gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE],
        //     gLutMsgInfo.msgCnt[FMSG_POOL_FREE],
        //     gGcL2pMsgInfo.msgCnt[GC_MSG_POOL_FREE],
        //     gLutRelCnt,
        //     gTaaCnt  ));

        LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*)pVendorUniqueCmd);
        return FMSG_CMD_COMPLETE;
    }

    if (HalIpcc_PeekProducerQueueEntry(gLutIpccCqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        IpcAdminMsg.opcode     = pVendorUniqueCmd->opCode;
        IpcAdminMsg.hostCmdId  = pVendorUniqueCmd->hostCmdId;

        Debug_Log(cLogCommon, cLogInfo,("[Lut Vuc] hostCmdId|%d reqSubOpc|%d\n",
            pVendorUniqueCmd->hostCmdId, reqSubOpc));
        ASSERT((reqSubOpc >= HOST2LUT_GETERASE) && (reqSubOpc <= HOST2LUT_SETBADBLOCK));

        if ((reqSubOpc == HOST2LUT_GETERASE) || (reqSubOpc == HOST2LUT_SETERASE))
        {
            // map is: 255ru * 256pu * 4B = 255 KB // offset = 0x0, 0x1, 0x2...0x7
            if (offset == 0)
            {
                for (ru = start; ru < SI_SLC_RU_PER_PU; ru++) // 0~31 // puId, ru
                {
                    for (pu = 0; pu < gNfInfo.numDie; pu++)
                    {
                        if (ru >= FTL_RU_START)
                        {
                            miniSru = (((ru - FTL_RU_START) * SRU_PER_MINI_CNT) + (pu / MINISRU_PER_DIE));
                            if (reqSubOpc == HOST2LUT_GETERASE)
                            {
                                pSrsBuffer[idx] = MINI_SRU_NODE_EC(miniSru);
                            }
                            else if (reqSubOpc == HOST2LUT_SETERASE)
                            {
                                MINI_SRU_NODE_EC(miniSru) = pSrsBuffer[idx];
                            }
                        }
                        else
                        {
                            if (reqSubOpc == HOST2LUT_GETERASE)
                            {
                                pSrsBuffer[idx] = 0;
                            }
                            else if (reqSubOpc == HOST2LUT_SETERASE)
                            {
                                MINI_SRU_NODE_EC(miniSru) = pSrsBuffer[idx];
                            }
                        }

                        Debug_Log(cLogCommon, cLogInfo,("[Lut Vuc] idx|%2d pu|0x%2x ru|0x%4x srsBuffer|0x%8x miniSru|0x%4x nodeEc|0x%8x\n",
                            idx, pu, ru, pSrsBuffer[idx], miniSru, MINI_SRU_NODE_EC(miniSru) ));

                        idx++;
                    }
                }
                start = SI_SLC_RU_PER_PU;
            }
            for (ru = start; ru < end; ru++) // puId, ru
            {
                for (pu = 0; pu < gNfInfo.numDie; pu++)
                {
                    if (reqSubOpc == HOST2LUT_GETERASE)
                    {
                        pSrsBuffer[idx] = SRU_NODE_EC(ru);
                    }
                    else if (reqSubOpc == HOST2LUT_SETERASE)
                    {
                        SRU_NODE_EC(ru) = pSrsBuffer[idx];
                    }

                    Debug_Log(cLogCommon, cLogInfo,("[Lut Vuc] idx|%2d pu|0x%2x ru|0x%4x srsBuffer|0x%8x nodeEc|0x%8x\n",
                        idx, pu, ru, pSrsBuffer[idx], SRU_NODE_EC(ru) ));

                    idx++;
                }
            }
        }
        // else if (reqSubOpc == HOST2LUT_SETBADBLOCK)
        // {
        //     Debug_Log(cLogCommon, cLogInfo,("[Lut Vuc] inside: reqSubOpc|%d\n", reqSubOpc));
        // }

        result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));
        if(result != cEcNoError)
        {
            ASSERT(0);
        }
        LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pVendorUniqueCmd);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_PROC, (LutMsg_t*)pVendorUniqueCmd);
        // Debug_Log(cLogCommon, cLogInfo,("[debug] cLutAd_SqAdCmd is full\n"));
    }

    return FMSG_CMD_COMPLETE;
}


#if (PLP_SERVICE_TEST)
uint32_t LutMsg_CheckL2P(uint8_t nsId, uint32_t laa, uint32_t fragId)
{
    TaaSqEntry_t* pTaaSq = NULL;
    TaaCqEntry_t* pTaaCq = NULL;
    CSTR op[2] = {"RandWrite", "RandRead"};
    uint32_t      pba    = DWORD_MASK;
    uint16_t      servRu;

    // clean all TAA jobs, need to confirm
    while (gTaaCnt != TAA_SUBMISSION_QUEUE_PROC_CNT)
    {
        #if (!CHK_FW_TYPE(FW_AGING)) // Workaround for aging
        FTL_ProcTaaReq();
        #endif
    }

    pTaaSq = (TaaSqEntry_t*)HALTAA_GET_SQ_ENTRY(gTaaQueueMgr.pNormalSq);
    ASSERT(pTaaSq != NULL);

    if (pTaaSq != NULL)
    {
        uint64_t taaAddr  = FTL_PBA_ADDR(fragId, FTL_GET_2N_MOD(laa, FTL_ENTRY_COUNT));
        taaAddr   = TAA_ADDR_CONVERT(taaAddr);

        pTaaSq->field.FUNCTION  = cTaaRandomRead;
        pTaaSq->field.CMD_ID    = 1;
        pTaaSq->field.ADDR_0    = U64_TO_U32_L(taaAddr);
        pTaaSq->field.ADDR_0_HI = U64_TO_U32_H(taaAddr);

        //D_PRINTF("[R] #1 ES.EE.TS.TE.ADD.CNT.LEN|%2d.%2d.%2d.%2d.%8X.%8X.%2d.%2d\n", LaaS, LaaE, fragIdS, fragIdE, HIGH32(taaAddr), LOW32(taaAddr), ssdCnt, pTaaSq->field.LIST_LEN);

        HALTAA_UPDT_SQ_TAIL_PTR(gTaaQueueMgr.pNormalSq, 1);
        pTaaCq = TaaQueueWaitCompletion();
        if (pTaaCq != NULL)
        {
            Debug_Log(cLogMedia, cLogDebug, ("TAA execute %s queue !! %s data:%X\n", op[cTaaRandomRead], (pTaaCq->field.ERR_CODE == 0) ? "Success" : "Fail", pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA));
            if (pTaaCq->field.ERR_CODE)
            {
                Debug_Log(cLogMedia, cLogInfo, ("TAA ERROR!!!\n"));
                pba = DWORD_MASK;
                return pba;
            }
            pba = pTaaCq->field.FUNCTION_STATUS_OR_RETURN_DATA;
        }
        else
        {
            Debug_Log(cLogMediaFtlLut , cLogInfo, ("[LUT ] pTaaCq = NULL\n"));
            pba = DWORD_MASK;
        }
    }
    else
    {
        Debug_Log(cLogMediaFtlLut , cLogInfo, ("[LUT ] pTaaSq = NULL\n"));
        ASSERT(0);
    }
    return pba;
}

void LutMsg_GetLbaStatus(MsgGetLba_t* pMsg)
{
    // no support at EJ5
    ASSERT(0);
    return;
}

void LutMsg_GetLogLbaStatus(MsgLbaStatusInfo_t* pMsg)
{
    // no support at EJ5
    ASSERT(0);
    return;
}
//-----------------------------------------------------------------------------
/**
    Process Get Lbas Status Command
**/
//-----------------------------------------------------------------------------
static tFMSG_CMD_STATUS LutMsg_HostGetLbaStatus(MsgGetLba_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    GetLbaList_t* pGetLbaList;

    D_PRINTF("[LUT] GetLba OP|%x, callback:%x\n", pMsg->hdr.b.opCode, (uint32_t)pMsg->pCallBack);

    MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    adminStsEntry.pCallBack = pMsg->pCallBack;
    adminStsEntry.param0    = 0;  //status
    adminStsEntry.param1    = (uint32_t)pMsg->ctxEntry;
    LutMsg_GetLbaStatus(pMsg);
    pGetLbaList = (GetLbaList_t*)pMsg->pBuffer;

    // Debug print
    D_PRINTF("NLSD|%x CMPC|%x\n", pGetLbaList->NLSD, pGetLbaList->CMPC);
    for(uint32_t idx=0; idx<pGetLbaList->NLSD; idx++)
    {
        D_PRINTF("Idx|%x DSLBA|%x NLB|%x status|%x\n", idx, pGetLbaList->Entry[idx].DSLBAL,
        pGetLbaList->Entry[idx].NLB, pGetLbaList->Entry[idx].Status);
    }

    LutCore_SendReqMsg(cLutAd_SqAdCmd, (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    // Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    return FMSG_CMD_COMPLETE;
}

//-----------------------------------------------------------------------------
/**
    Process Get Log Page Lbas Status Command
**/
//-----------------------------------------------------------------------------
static tFMSG_CMD_STATUS LutMsg_HostGetLogLbaStatus(MsgLbaStatusInfo_t* pMsg)
{
    IpcAdminStatusEntry_t adminStsEntry;
    LutLogPageLbaStatus_t* pLbaStatus;
    uint16_t rangeNum = 0;

    D_PRINTF("[LUT] LbaStatusInfo OP|%x, callback:%x\n", pMsg->hdr.b.opCode, pMsg->pCallBack);

    MEM_CLR((void *)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    adminStsEntry.isMiCmd   = pMsg->isMiCmd;
    adminStsEntry.pCallBack = pMsg->pCallBack;
    adminStsEntry.param0    = 0;  //status
    adminStsEntry.param1    = (uint32_t)pMsg->ctxEntry;
    LutMsg_GetLogLbaStatus(pMsg);
    pLbaStatus = (LutLogPageLbaStatus_t*)pMsg->pBuffer;

    #if 0
    // Debug print
    uint32_t length  = pLbaStatus->NLSLNE;
    uint32_t pBuffer = (uint32_t)pLbaStatus;
    for(uint32_t idx=0; idx<length; idx++)
    {

        if(idx==0)
        {
            D_PRINTF("LSLPLEN|%x NLSLNE|%x ESTULB|%x LSGC|%x\n",
            pLbaStatus->lbaStatusLength, pLbaStatus->NLSLNE, pLbaStatus->ESTULB, pLbaStatus->LSGC);
            pBuffer+=16;
        }
        LutLbaStatusLogNsElement* element = (LutLbaStatusLogNsElement*) pBuffer;
        D_PRINTF("Idx|%x NEID|%x NLRD|%x RATYPE|%x\n", idx, element->NEID,
        element->NLRD, element->RATYPE);
        if(element->NLRD!=DWORD_MASK)
        {
            for(uint32_t idxDes=0; idxDes<element->NLRD; idxDes++)
            {
                pBuffer+=16;
                LutLbaRangeDescript_t* des = (LutLbaRangeDescript_t*) pBuffer;
                D_PRINTF("Idx|%x RSLBA|%x RNLB|%x\n", idxDes, U64_TO_U32_L(des->RSLBAL), des->RNLB);
            }
        }
        pBuffer+=16;
    }
    #endif
    /*pLbaStatus->NEID = pMsg->nsid;
    pLbaStatus->NLRD = 0xFFFFFFFF;
    pLbaStatus->lbaStatusLength = 16 + 16 + (rangeNum * 16);
    */

    LutCore_SendReqMsg(cLutAd_SqAdCmd, (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    // Data_SendIpccReq(DATA_IPCC_SQMGR[cDa1Ad_SqAdCmd], (void*)&adminStsEntry, sizeof(IpcAdminStatusEntry_t));
    LutMsg_PushTail(FMSG_POOL_FREE, (LutMsg_t*)pMsg);
    return FMSG_CMD_COMPLETE;
}
#endif

#if (NPD_FEATURE_ENABLE)
static tFMSG_CMD_STATUS LutMsg_NpdPatrolReadOp(NpdMsg_t* pMsg)
{
    #if (!(NPD_FEATURE_RUNTIME_PR_ENABLE))
    if((gLutNpdInfo.lutPrInfo.powerOnDone))
    {
        if(gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= BE_CPU_NUM)
        {
            Npd_LutPatrolRead_SendPowerOnDone();
            return FMSG_CMD_COMPLETE;
        }
        else return FMSG_CMD_HALT;
    }
    #endif
    /// If FW check all die done, stop to record.
    if (!gLutNpdInfo.lutPrInfo.recDone)
        Npd_LutPRRecordDieInfo(gLutNpdInfo.lutPrInfo.currDie, pMsg->prInfo.currBlk);

    if ((gLutNpdInfo.lutPrInfo.medaIssue == 0) && (gFioReqInfo->reqCnt[FIO_REQ_POOL_FREE] >= BE_CPU_NUM) && (gLutNpdInfo.lutPrInfo.gpTableBit))
    {
        uint32_t die, groupNum;

        groupNum = FFS(gLutNpdInfo.lutPrInfo.gpTableBit);
        die      = groupNum * NPD_PR_PU_NUM_PER_GP;

        for (uint8_t idx = 0; idx < BE_CPU_NUM; idx++)
        {
            if (NPD_PR_PU_TABLE_CHK(NPD_PR_PU_OFST_PER_CPU(die), idx))
            {
                if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
                    Npd_LutPatrolRead_PowerOn(pMsg, die, idx);
                else
                    Npd_LutPatrolRead_Run_Time(pMsg, die, idx);
            }
        }

        BIT_CLR(gLutNpdInfo.lutPrInfo.gpTableBit, BIT(groupNum));
    }

    if ((gLutNpdInfo.lutPrInfo.recDone) && (!(gLutNpdInfo.lutPrInfo.gpTableBit)))
    {
        // D_PRINTF("COMPL BLK|0x%3x\n", pMsg->prInfo.currBlk);
        gLutNpdInfo.lutPrInfo.msgDone = 1;
        gLutNpdInfo.lutPrInfo.recDone = 0;

        if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
            NPD_PR_ORDER_POWER_ON(pMsg->prInfo.currBlk);
        else
            NPD_PR_ORDER_RUN_TIME(pMsg->prInfo.currBlk);

        if(gLutNpdInfo.lutPrInfo.powerOnDone) return FMSG_CMD_HALT;

        return FMSG_CMD_COMPLETE;
    }

    return FMSG_CMD_HALT;
}

static tFMSG_CMD_STATUS LutMsg_NpdRefreshOp(NpdMsg_t* pMsg)
{
    uint32_t* pEntry;
    uint32_t die, ru, pl, type, ruState, hLPool, markBad;

    die     = pMsg->rfInfo.die;
    ru      = pMsg->rfInfo.ru;
    pl      = pMsg->rfInfo.plane;
    type    = pMsg->rfInfo.type;
    hLPool  = cNpdGcErrPool_Low;
    markBad = 0;
    ruState = SRU_NODE_ST(ru);

    // NOTE send open and close block to do refresh
    if (((gLutProcShutdown == FALSE) && PLP_CHECK_STATUS(PLP_CHARGE)) && ((ruState < RU_STATE_GC) && (ruState >= RU_STATE_OPEN)))
    {
        if ((pEntry = HALIPCC_REQ_PQ_ENTRY(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t))) != NULL)
        {
            // NOTE GC priority pool: 0: high, 1: low
            switch (type & NPD_RF_TYPE_MASK)
            {
                case cNpdRfType_hostRead:
                {
                    gLutNpdInfo.lutRfInfo.rfRecord.numHostReadRefreshCnt++;
                    break;
                }
                case cNpdRfType_PatrolRead: // patrol read case
                {
                    gLutNpdInfo.lutRfInfo.rfRecord.numPatrolReadRefreshCnt++;
                    if (gLutNpdInfo.lutPrInfo.mode == cPrPowerOn)
                    {
                        // Patrol read power-on mode set high priority
                        hLPool = cNpdGcErrPool_High;
                    }
                    else
                    {
                        // Patrol read run-time mode set low priority
                        hLPool = cNpdGcErrPool_Low;
                    }
                    break;
                }
                case cNpdRfType_ReadBack:
                {
                    gLutNpdInfo.lutRfInfo.rfRecord.numReadBackRefreshCnt++;
                    break;
                }
                case cNpdRfType_ScanRead:
                {
                    gLutNpdInfo.lutRfInfo.rfRecord.numScanReadRefreshCnt++;
                    break;
                }
                case cNpdRfType_ReadDisturbLimit:
                {
                    gLutNpdInfo.lutRfInfo.rfRecord.numReadDisturbLimitRefreshCnt++;
                    break;
                }
                case cNpdRfType_Other:
                {
                    D_PRINTF("[NPD ] LutMsg Warning  TYPE|0x%1x\n", type);
                    break;
                }
                default:
                {
                    D_PRINTF("[NPD ] LutMsg Error    TYPE|0x%1x\n", type);
                    ASSERT(0);
                    break;
                }
            }

            if (type & cNpdRfType_MarkBad) // cNpdRfType_MarkBad, set high priority, mark bad
            {
                hLPool = cNpdGcErrPool_High;
                markBad = 1;
                #if NPD_NO_MARK_BAD_TEST_DEFINE
                markBad = 0;
                #endif
            }

            *pEntry = MAKE_PUSH_RU_TO_ERR_DW0(ru, die, pl, hLPool, markBad);
            Debug_Log(cLogMediaFtlLut, cLogInfo, ("[NPD ] LutMsg Refresh  TYPE|0x%1x.DIE|0x%3x.BLK|0x%4x.PL|0x%1x HLPOOL|%1x MK|%1x\n",
                      type,
                      die, ru, pl,
                      hLPool, markBad));

            #if (LUT_TRACELOG_ENABLE) && (NPD_FEATURE_ENABLE)
            Npd_LutTraceLogRecordRefresh(pMsg, hLPool, markBad);
            #endif

            HALIPCC_UPDT_PQ_WR_PTR(gLutIpccSqMgr[cLutBuffer_SqIoCmd], sizeof(uint32_t));
        }
        else
        {
            return FMSG_CMD_HALT;
        }
    }

    return FMSG_CMD_COMPLETE;
}
#endif

static void Lut_ReqError_Erase(FioReq_t* pReq)
{
    gMiniSruMgr->maxJob--;
    // setbadblock
    FTL_SetBadBlock(pReq->sRu, pReq->reqHdr.die, pReq->reqHdr.op);

    if(++gMiniSruMgr->doneCnt >= (gSlcBadBlk[pReq->sq.cmdIdx].remainCnt + 1))
    {
        gMiniSruMgr->miniDie = gMiniSruMgr->issueCnt = gMiniSruMgr->doneCnt = 0;

        MINI_SRU_NODE_EC(pReq->sq.cmdIdx)++;
        MiniRU_PushTail(MINIRU_STATE_ERASE, MiniRU_PopHead(MINIRU_STATE_FREE));
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}

static void Lut_ReqError_Shutdown(FioReq_t* pReq)
{
    // FTL_SetBadBlock(pReq->sRu, pReq->reqHdr.die, pReq->reqHdr.op);

    gFtlPorInfo.retryCnt++;
    // FTL_InitPorInfo();

    #if (LUT_RAID_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
    Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] SS Log Receive CPL PU|%3d\n", pReq->reqHdr.die));
    Lut_SetRaidFio(pReq , FALSE);
    #endif
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
static void Lut_ReqError_POR(FioReq_t* pReq)
{
    // Debug_Log(cLogSpor, cLogInfo, ("[LUT] POR Read error|%x\n", pReq->reqHdr.status));
    if (pReq->reqHdr.op == cReqMediaReadSlc)
    {
        // start recovery flow
        pReq->sq.readRaidGroup = BYTE_MASK;
        FIO_PushReq(FIO_REQ_POOL_SLC_RAID_RECOVERY, pReq);

        uint32_t miniDie = (pReq->reqHdr.die % MINISRU_PER_DIE);
        uint8_t type = (gPorRebuild == TRUE)? POR_FTL_TABLE : POR_LAST_LOG;

        uint32_t sru = pReq->sRu;
        uint32_t die = pReq->reqHdr.die;
        uint32_t miniSru = ((sru - FTL_RU_START) * SRU_PER_MINI_CNT + (die / MINISRU_PER_DIE));
        gPorReadBadRu[type] = miniSru;
        gPorReadBadDie[(miniDie + MINISRU_PER_DIE * type)] = TRUE;

        Paa_t paa = (Paa_t)pReq->sq.paaAddr;
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] ReqError_POR: type|%d miniDie|%d gPorReadBadDie|%d sru|%d die|%d\n",
            type, miniDie, gPorReadBadDie[(miniDie + MINISRU_PER_DIE * type)], sru, die ));
        Debug_Log(cLogMediaFtlLut, cLogInfo, ("[LUT] paa: page|%d plane|%d block|%d ch|%d ce|%d lun|%d\n",
            paa.b.page, paa.b.plane, paa.b.block, paa.b.ch, paa.b.ce, paa.b.lun ));
    }
}

static tFMSG_CMD_STATUS LutMsg_AbortCmd(MsgUpdtL2P_t* pMsg)
{
    Lut_SendCQ(pMsg);
    return FMSG_CMD_COMPLETE;
}

#if (DEBUGDUMP_ENABLE == TRUE) && (FULLDUMP_ENABLE == TRUE)
static void Lut_ReqError_FullDump (FioReq_t* pReq)
{
    if (pReq->reqHdr.op == cReqMediaWriteSlc)
    {
        gFullDumpInfo.doneJob++;
        BIT_SET(gFullDumpInfo.status, FD_S_WRITE_FAIL);
        if (gFullDumpInfo.badBlock[pReq->sq.cmdIdx] != FD_NAND_BAD_BLOCK)
        {
            gFullDumpInfo.badBlock[pReq->sq.cmdIdx] = FD_NAND_BAD_BLOCK;
            gFullDumpInfo.badBlockCnt++;
        }

        Debug_Log(cLogDebugDump, cLogError, ("[FD W]Bad Blk|%d Cnt|%d\n", pReq->sq.cmdIdx, gFullDumpInfo.badBlockCnt));
    }
    else if (pReq->reqHdr.op == cReqMediaEraseSlc)
    {
        BIT_SET(gFullDumpInfo.status, FD_S_ERASE_FAIL);
        gFullDumpInfo.eraseDone++;
        gFullDumpInfo.badBlock[pReq->sq.cmdIdx] = FD_NAND_BAD_BLOCK;
        gFullDumpInfo.badBlockCnt++;

        Debug_Log(cLogDebugDump, cLogError, ("[FD E]Bad Blk|%d Cnt|%d\n", pReq->sq.cmdIdx, gFullDumpInfo.badBlockCnt));
    }
    else
    {
        gFullDumpInfo.doneJob++;
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#endif

#if (WORKLOADLOG_ENABLE == TRUE)
static void Lut_ReqError_WLL(FioReq_t* pReq)
{
    if (pReq->reqHdr.op == cReqMediaEraseSlc)
    {
        if (pReq->sq.cmdIdx != WLL_ERASE_ALL && pReq->sq.cmdIdx != WLL_ERASE_ALL_END)
        {
            gWLLInfo.eraseDoneBlkId++;
            if (gWLLInfo.badBlk[pReq->sq.cmdIdx] != true)
            {
                gWLLInfo.badBlk[pReq->sq.cmdIdx]                      = true;
                BEGIN_MULTI_CS(cSpinLockWorkLoadLog);
                SYSINFO->d.MiscData.d.wllInfo.badBlk[pReq->sq.cmdIdx] = true;
                END_MULTI_CS(cSpinLockWorkLoadLog);
            }

            WorkLoadLogFlush_ProcNand(WLL_WRITE_START, gWLLInfo.wrPorcBuf, gWLLInfo.wrProcFlag, NULL);
            Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL E]Bad blk|%d\n", pReq->sq.cmdIdx));
        }
        else
        {
            if (pReq->sq.cmdIdx == WLL_ERASE_ALL_END)
            {
                gWLLInfo.eraseAllEnd = WLL_ERASE_ALL_END;
                Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL] Erase All Finish\n"));
            }
        }
    }
    else if (pReq->reqHdr.op == cReqMediaWriteSlc)
    {
        Debug_Log(cLogWorkLoadLog, cLogInfo, ("[WLL W]Bad page|%d\n", pReq->sq.cmdIdx));
    }
    else
    {
        gWLLInfo.rdComRqCnt++;
        Debug_Log(cLogWorkLoadLog, cLogDebug, ("[WLL R]Empty offset|%d\n", pReq->sq.cmdIdx));
    }

    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#endif

DRAM_CODE void Lut_ReqError_ProcReqDoneXor(FioReq_t* pReq)
{
    FioReq_t* pErrorReq = pReq->pMsgHost;
    if (pErrorReq->sq.css == BE_REQ_POR)
    {
        RaidReq_t* pRaidReq = (RaidReq_t*)&gRaidReqBuf[(pReq->sq.raidGroup - RAID_REQ_NUM_TLC)];
        pRaidReq->raidErr = TRUE;
        smPorReadFail = TRUE;
    }

    Lut_ReqDone_ProcReqDoneXor(pReq);
}

DRAM_CODE void Lut_ReqError_DataOut(FioReq_t* pReq)
{
    FioReq_t* pErrorReq = pReq->pMsgHost;
    if (pErrorReq->sq.css == BE_REQ_POR)
    {
        smPorReadFail = TRUE;
    }

    Lut_ReqDone_DataOut(pReq);
}

static void Lut_ReqError_PLPSI(FioReq_t* pReq)
{
    FIO_PushReq(FIO_REQ_POOL_FREE, pReq);
}
#if (!(CHK_FW_TYPE(FW_AGING)))
DRAM_CODE static tFMSG_CMD_STATUS LutMsg_PurgeMpPreformat(IpcAdminCmdEntry_t* pTelemetryCmd)
{
    uint32_t result = cEcNoError;
    IpcAdminStatusEntry_t IpcAdminMsg= {0};
    D_PRINTF("[LUT ] PurgeMpPreformat\n");

    if (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        // Clear FTL DATA
        MEM_CLR(gFtlSRUVac, sizeof(uint32_t) * FTL_BLOCK_NUM);
        MiniRU_PreFormatVarInit(1);
        Raid_ReqInitNoAlloc();
        FTL_PreFormat();
        GC_GlobalVarInit(1);
        ACR_GlobalVarInit(1);
        SsLog_GlobalVarInit(1);
        SYSINFO->d.FtlData.d.PorQbtTag  = FALSE;
        SYSINFO->d.FtlData.d.SporPbtTag = FALSE;
        SsLogSys_LoadSporInfo(1);
        MEM_SET(&gPlpSPORInfo,  0xFF, sizeof(PlpSPORInfo_t));
        Lut_GetNewMiniSru();
        D_PRINTF("[LUT ] Clear FTL Data\n");

        // Clear Error Data
        // Clear Debug Dump
        DebugDumpFlush_EraseDump();

        // Clear WLL NAND
        WorkLoadLogFlush_EraseAll();

        DebugDump_Recovery(TRUE);

        IpcAdminMsg.pCallBack = pTelemetryCmd->pCallBack;
        IpcAdminMsg.hostCmdId = pTelemetryCmd->hostCmdId;
        IpcAdminMsg.clusterId = (_CLUSTER_);
        IpcAdminMsg.coreId    = (_CORE_);

        result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));

        if(result != cEcNoError)
        {
            ASSERT(0);
        }
        LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t*)pTelemetryCmd);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_PROC,(LutMsg_t*)pTelemetryCmd);
    }

    return FMSG_CMD_COMPLETE;
}
#endif

#if (CO_SUPPORT_SMART_ADD)
DRAM_CODE static tFMSG_CMD_STATUS LutMsg_SmartAdd(IpcAdminCmdEntry_t* pAdminCmd)
{
    uint32_t result            = cEcNoError;
    MsgSmart_t* pSmartCmd      = (MsgSmart_t *)pAdminCmd;
    MsgSmart2Admin IpcAdminMsg = {0};

    if (HalIpcc_PeekProducerQueueEntry(gLutIpccSqMgr[cLutAd_SqAdCmd], sizeof(IpcAdminStatusEntry_t)) == TRUE)
    {
        Debug_Log(cLogCommon, cLogInfo, (" [SMART] LUT SMART-ADD smart_option = %d\n", pSmartCmd->smart_option));

        IpcAdminMsg.opcode       = cAdminOpcSmart;
        IpcAdminMsg.smart_option = pSmartCmd->smart_option;
        IpcAdminMsg.RAE          = pSmartCmd->RAE;
        IpcAdminMsg.smart_Bitmap = CPU_FUNC_LUT_MAIN;
        IpcAdminMsg.pCallBack    = pSmartCmd->pCallBack;

        #if (NPD_FEATURE_ENABLE)
        MEM_COPY(&SYSINFO->d.LogInfo.d.LogSmartAdd.npd, &gLutNpdInfo.lutRfInfo.rfRecord, sizeof(LutNpdRfRecordInfo_t));
        #endif

        result = LutCore_SendReqMsg(cLutAd_SqAdCmd, &IpcAdminMsg, sizeof(IpcAdminStatusEntry_t));

        if(result != cEcNoError)
        {
            ASSERT(0);
        }
        LutMsg_PushTail(FMSG_POOL_FREE,(LutMsg_t*)pAdminCmd);
    }
    else
    {
        LutMsg_PushTail(FMSG_POOL_WAIT_PROC,(LutMsg_t*)pAdminCmd);
    }

    return FMSG_CMD_COMPLETE;
}
#endif