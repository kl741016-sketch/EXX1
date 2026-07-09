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
#include "SysTypes.h"
#include "AutoInit.h"
#include "FirmwareConfig.h"
#include "MemAlloc.h"
#include "Host.h"
#include "FiberScheduler.h"
#include "HalIpcc.h"
#include "MrvlGen.h"

#include "HostProtocol.h"
#include "ProtocolProcessorIpc.h"
#include "HostIpc.h"
#include "Mcod.h"
#include "Cache.h"

#include "HalFwQueueMgr.h"
#include "SharedVarsApi.h"
#include "SharedVarsSoc.h"
#include "HostCmd.h"
#include "HostMain.h"
#include "RegNvmeDatm.h"
#include "NvmeMrq.h"

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"

#include "HalNvmeBsrm.h"
#include "NvmeCmds.h"
#include "NvmeFwia.h"
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#include "HalIrqGic.h"
#include "NvmeStatusCodes.h"
#include "HalNvmeController.h"

#include "Debug.h"
#if (DEBUGDUMP_ENABLE == TRUE)
#include "DebugDump.h"
#endif
#include "Multichunk.h"
#include "IdlePowerDown.h"
#if (PLP_SERVICE_TEST)
#include "MonCmdHost.h"
#include "MonCmdMedia.h"
#include "MonCmdFtl.h"
#include "MonCmdBuffer.h"
#include "Wdt.h"
#include "SerialFlash.h"
#include "HalSflash.h"
#endif
#if (WORKLOADLOG_ENABLE == TRUE)
#include "WorkLoadLogRecord.h"
#endif

#include "TraceLogRecord.h"
#include "TraceLogWindow.h"
#include "UncTable.h"

#include "HostProtocol.h"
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
ATTR_ALWAYS_INLINE void ServiceLoop(void);
ATTR_ALWAYS_INLINE void Host_HandleIpcEvent(void);
ATTR_ALWAYS_INLINE void Host_McodDone(void);
#if (PLP_SERVICE_TEST)
                   void Host_HandlePlpMarkerSpiFlush(PlpMarkerInfo_t* plpMarker, uint32_t ofset, bool isHeader);
ATTR_ALWAYS_INLINE void Host_HandlePlpMarkerIpcEvent(uint32_t* mrkCnt);
ATTR_ALWAYS_INLINE void Host_HandleFakePlp(void);
static             void Host_PlpMarkerDump(void);
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void TrimLatencyMonitor(uint16_t cmdID);
void WriteLatencyMonitor(uint16_t cmdID);
void FlushLatencyMonitor(uint16_t cmdID);
void PLP_BackupLatencyMonitorHost(void);
#endif
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
HOST_PERF_GLOBAL_VARIABLE
uint32_t gIdleCount;
bool     gIdleFlag;
NvmeSsd_t* gSsdTable;
SrsVucInfo_t* gSrsVucInfo;
NfInfo_t gNfInfo;
uint32_t gMrkCnt = 0;
uint32_t gWdtAlarmTime = 0;
uint8_t  gWdtAlarmTag  = 0;
uint32_t gCurrIOcnt = 0;
uint32_t gNewIOcnt = 0;
uint32_t gHostBlinkPattern = 1;

bool     gSporMrkDone  = FALSE;
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
uint64_t     gWriteStartTimerms[NUMBER_OF_HW_IO_CMD];
uint64_t     gTrimStartTimerms[NUMBER_OF_HW_IO_CMD];
uint64_t     gFlushStartTimerms[NUMBER_OF_HW_IO_CMD];
uint64_t TrimLastTimeStamp[4] = {0};
uint64_t WriteLastTimeStamp[4] = {0};
uint64_t FlushLastTimeStamp[4] = {0};
uint64_t            LatencyMonTimer;
#endif

#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
bool gTrimQD1 = FALSE;
#endif

uint8_t gWriteMultiCnt;
#if (SUPPORT_READ_ONLY_MODE)
uint32_t            gReadOnlyMode;
#endif
#if(SUPPORT_NVMEQRWT_WORKAROUND)
uint32_t*           gCqIenBmp;  // Interrupt Enable Bitmap
uint32_t*           gSq2CqMap;
uint8_t             gIenChk;
#endif
#if (TCG_ENABLE)
uint8_t              gTcgStatus;
uint16_t             gTcgRdLckBmp, gTcgWrLckBmp;
sEnabledLockingTable gLockingRangeTable[9] = {0};
#endif
//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern uint32_t mcqInUseBitmap;
extern NvmeHostTeleIOLog_t gNvmeTeleIOlog;
extern NvmeIoCmdMgr_t sNvmeIoMgr;
extern uint64_t gHostWriteCnt;
extern uint64_t gHostReadCnt;
#if (CO_SUPPORT_SMART_ADD)
extern uint64_t guncerrSectorCnt;
#endif
//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------
extern uint16_t NvmeDataSetParsebuf(uint8_t* pSrcBuf, uint8_t* pDestBuf, HostCmd_t* pHostCmd);
extern uint16_t NvmeCmd_ReWriteParsebuf(uint8_t* pSrcBuf, uint8_t* pDestBuf, uint32_t entryCnt, HostCmd_t* pHostCmd, uint32_t nsId0);
extern void NvmeCmd_ReWriteFastBufRel(uint8_t idx);
//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    Host - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
/*
static void CreateTask(void)
{
    Kernel_CreateTask(Host_StartTask, HostTaskStack,  sizeof(HostTaskStack), 1, "Host");
}
*/

//-----------------------------------------------------------------------------
/**
    Media - Create task.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
void Host_StartTask(void)
{
    // Some more intialization
    Host_CmdInitQueue();

    MEM_COPY((void*)&gNfInfo, (void*)FirmwareConfig_GetNfinfoPtr(), sizeof(NfInfo_t));

    //Init Watch dog timer
    WdtInit(4, 2, 0, 0, 0);   //initvale: 40ms Compare value: 20ms AutoFeed: FALSE

    gSsdTable = smSSDTable.pHostSsd;
    #if (MULTI_WRITE_CH_ENABLE == DISABLE)
    rNvmeDatm.dataManagerConfigRegister2.b.WRITE_CMD_CH_ENABLE = 0x1;//Set use one write channel , fix DATM_Err when multichunk enable
    #endif
    gIdleCount = 0;
    gIdleFlag = TRUE;

    gWriteMultiCnt  =  ONE_CHUNK_WRITE_UNIT;

    #if (SUPPORT_READ_ONLY_MODE)
    bool bTimeout = false;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_LUT_MAIN), cInitBmpLutSysInfo)), 160000 * 1000, &bTimeout);

    MEM_COPY(&smReadOnly    , &SYSINFO->d.FtlData.d.readOnlyMode , (sizeof(uint32_t)));

    gReadOnlyMode           = smReadOnly;
    smHostReadOnlyAxiAddr   = (uint32_t)HalCpu_GetAxiAddr((uint64_t)&gReadOnlyMode);
    SET_INIT_BMP(cInitBmpHostRoInitDone);

    Debug_Log(cLogCommon, cLogInfo, ("[HOST] RO|%d AxiAddr|%x%x\n", gReadOnlyMode,
        U64_TO_U32_H(smHostReadOnlyAxiAddr), U64_TO_U32_L(smHostReadOnlyAxiAddr)));
    #endif

    #if (CO_SUPPORT_SANITIZE)
    sNvmeIoMgr.sstatus = SYSINFO->d.NVMeData.d.SanitizeMgr.sstatus;
    Debug_Log(cLogCommon, cLogInfo, ("[HOST] sstatus|%x\n", sNvmeIoMgr.sstatus));
    #endif

    #if (CO_SUPPORT_SMART_ADD)
    gHostReadCnt                           = SYSINFO->d.LogInfo.d.LogSmartAdd.hostReads_raw;
    gHostWriteCnt                          = SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw;
    guncerrSectorCnt                       = SYSINFO->d.LogInfo.d.LogSmartAdd.uncerrSectorCnt;
    gNvmeTeleIOlog.IOStat[0].piApptagFail = SYSINFO->d.LogInfo.d.LogSmartAdd.piAppTagFail;
    gNvmeTeleIOlog.IOStat[0].piGuardFail   = SYSINFO->d.LogInfo.d.LogSmartAdd.piGuardFail;
    gNvmeTeleIOlog.IOStat[0].piReftagFail = SYSINFO->d.LogInfo.d.LogSmartAdd.piReftagFail;
    #endif

    TeleInfo_OneTimeInit();

    ServiceLoop();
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
ITCM_CODE void ServiceLoopPLP(void)
{
    #if (PLP_SERVICE_TEST)
    TimerTick_t watchDogTick;
    static bool dumpLog = TRUE;
    bool plpStatCheck = TRUE;
    bool plpWDTCheck  = TRUE;
    bool stopWdt      = FALSE;
    uint64_t appTagFailCnt = 0, guardFailCnt = 0, reftagFailCnt = 0;
    gSporMrkDone = FALSE;
    smSporMrkDone= FALSE;
    gMrkCnt = 0;
    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        smPlpCoreStat[_CPU_FUNC_] = TRUE;
        Host_HandlePlpMarkerSpiFlush(NULL, gMrkCnt, TRUE);
        gMrkCnt++;
        dumpLog = FALSE;
    }

    #if CO_SUPPORT_LOGPAGE_SMART
    Host_SmartAttrOperation();
    SmartHostBackupFlag = TRUE;
    #endif
    #if (CO_SUPPORT_SMART_ADD)
    SYSINFO->d.LogInfo.d.LogSmartAdd.hostReads_raw        = (gHostReadCnt  & SMART_ADD_MASK);
    SYSINFO->d.LogInfo.d.LogSmartAdd.hostBytesWritten_raw = (gHostWriteCnt & SMART_ADD_MASK);
    SYSINFO->d.LogInfo.d.LogSmartAdd.uncerrSectorCnt      = (guncerrSectorCnt & SMART_ADD_MASK);
    for (uint8_t nsId = 0; nsId < NVME_NUM_OF_NAMESPACES; nsId++)
    {
        appTagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piApptagFail;
        guardFailCnt  += gNvmeTeleIOlog.IOStat[nsId].piGuardFail;
        reftagFailCnt += gNvmeTeleIOlog.IOStat[nsId].piReftagFail;
    }
    SYSINFO->d.LogInfo.d.LogSmartAdd.piAppTagFail = (uint16_t)(appTagFailCnt);
    SYSINFO->d.LogInfo.d.LogSmartAdd.piGuardFail  = (uint16_t)(guardFailCnt);
    SYSINFO->d.LogInfo.d.LogSmartAdd.piReftagFail = (uint16_t)(reftagFailCnt);
    #endif
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    PLP_BackupLatencyMonitorHost();
    #endif
    TeleInfo_Backup();
    // Start Watch Dog Timer
    // HalWdt_Enable(true);
    watchDogTick = HalTimer_ReadGlobalTimerTick();

    /*#if (UNC_TABLE_ENABLE)
    UncTbl_Sysinfo_store();  // Store Uncorrectable Table
    #endif*/

    while (TRUE)
    {
        //TODO : plp service flow
        // Host_PorcPendingQueue();

        if (plpWDTCheck && ((uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss) > HOST_PLP_CHECK_WDT))
        {
            plpWDTCheck = FALSE;
            HalWdt_Enable(true);
        }
        #if (MCOD_WRITE_ENABLE == TRUE)
        Host_McodDone();
        // HostCommandPendingFiber();
        #endif

        // Check CPU in PLP ServiceLoop (admin might in falling edge handler, pass)
        Host_HandlePlpMarkerIpcEvent(&gMrkCnt);
        if (plpStatCheck && ((uint32_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss) > HOST_PLP_CHECK_TIMEOUT))
        {
            plpStatCheck = FALSE;
            for (uint8_t cpuId = 0; cpuId <= CPU_FUNC_MEDIA_PARA1; cpuId++)
            {
                if (smPlpCoreStat[cpuId] != TRUE)
                {
                    Cstr_t   pCmdStr;
                    uint32_t argv[10] = {0};
                    uint32_t argc;

                    Debug_Log(cLogSpor, cLogInfo, ("[HOST] CPU|%02X Not in PLP ServiceLoop TAG|%02x\n", cpuId, PLP_GET_STATUS(cpuId)));
                    switch (cpuId)
                    {
                        case CPU_FUNC_DATA0_MAIN:
                        {
                            argv[0] = 0;
                            MonCmdHost_DumpPerfInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_BUFF_MAIN:
                        {
                            argv[0] = 3;
                            MonCmdBuffer_DumpInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_DATA1_MAIN:
                        {
                            argv[0] = 1;
                            MonCmdHost_DumpPerfInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_MEDIA_MAIN:
                        {
                            argv[0] = 0;
                            MonCmdMedia_DumpInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_MEDIA_PARA0:
                        {
                            argv[0] = 1;
                            MonCmdMedia_DumpInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_LUT_MAIN:
                        {
                            argv[0] = 1;
                            MonCmdLut_DumpInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        case CPU_FUNC_MEDIA_PARA1:
                        {
                            argv[0] = 3;
                            MonCmdMedia_DumpInfo(pCmdStr, argc, &argv[0]);
                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                }
            }
        }

        // Watch Dog handle
        if (smSporDoneFlag == TRUE && !stopWdt)
        {
            HalWdt_Enable(false);
            Debug_Log(cLogSpor, cLogInfo, ("[WDT ] Disable WDT\n"));
            stopWdt = TRUE;
        }
        // if ((uint32_t)HalTimer_GetElapsedTimeMsec(watchDogTick) >= 15)
        // {
        //     HalWdt_Feed(40);
        //     watchDogTick = HalTimer_ReadGlobalTimerTick();
        // }


        //Fake plp
        if(PLP_CHECK_STATUS(PLP_CHARGE))
        {
            dumpLog = TRUE;
            HalWdt_Enable(false);
            // Host_HandleFakePlp();
            Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m End PLP\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
            break;
        }
    }
    #else
    static bool dumpLog = TRUE;
    #if CO_SUPPORT_LOGPAGE_SMART
    static bool SmartBackup = TRUE;
    #endif
    if (dumpLog == TRUE)
    {
        Debug_Log(cLogSpor, cLogInfo, ("[PLP ] \033[7;31mC%dC%d\033[m\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));
        dumpLog = FALSE;
    }

    while (TRUE)
    {
        //TODO : plp service flow
        #if CO_SUPPORT_LOGPAGE_SMART
        if(SmartBackup){
            Host_SmartAttrOperation();
            SmartHostBackupFlag = TRUE;
            SmartBackup = FALSE;
        }
        #endif

        break;
    }
    #endif
}
#endif
uint32_t gHostCqQueue[cHcqTypeCount][NUMBER_OF_HW_IO_CMD];
uint16_t gHostCqHead[cHcqTypeCount], gHostCqTail[cHcqTypeCount], gHostCount[cHcqTypeCount];

ATTR_ALWAYS_INLINE uint32_t HOST_PopQueue(uint8_t qID)
{
    uint32_t value;

    gHostCount[qID]--;
    value = gHostCqQueue[qID][gHostCqHead[qID]];
    if(++gHostCqHead[qID] >= NUMBER_OF_HW_IO_CMD)  gHostCqHead[qID] = 0;
    return value;
}
ATTR_ALWAYS_INLINE void HOST_PushQueue(uint8_t qID, uint32_t value)
{
    gHostCqQueue[qID][gHostCqTail[qID]] = value;
    gHostCount[qID]++;
    if(++gHostCqTail[qID] >= NUMBER_OF_HW_IO_CMD)  gHostCqTail[qID] = 0;
}

ATTR_ALWAYS_INLINE void HOST_SendCq(uint8_t opCode, uint16_t cmdID)
{
    HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdID];

    HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);

    if (opCode == cLutOpFlush)
    {
        Debug_Log(cLogHostFlush, cLogInfo, ("[F] Flush Send Cq cmdID|%d\n", cmdID));
        FlushLatencyMonitor(cmdID);
    }

    NvmeSdb_t sdb = {0};
    // NvmeHwIoCmd_t *pHwIocmd = (NvmeHwIoCmd_t *)&rNvmeHwIoCmd[cmdID];
    // pHwIocmd->dw0.b.CD = 1;

    if(NvmeCmd_Complete(cmdID, &sdb, pHcmd->error, TRUE, FALSE) != cEcNoError) ASSERT(0);
    gHostProMgr.gHostIoCmd[cmdID].busy = cMsgReleased;
    if (gHostProMgr.hostProcReqCnt[cBuffCommand])
    {
        gHostProMgr.hostProcReqCnt[cBuffCommand]--;
    }
}

ATTR_ALWAYS_INLINE uint8_t Host_AutoCQ(uint16_t opCode, uint16_t cmdID)
{
    HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdID];
    uint32_t hostcmdid = pHcmd->cmdId;
    uint32_t func   = NVME_GET_FUNCTION_INDEX(hostcmdid);
    uint32_t queue  = NVME_GET_FUNCQUEUE_INDEX(hostcmdid);
    bool queueNotExist = !BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[func], queue) || BA_TESTB_U32_L2M(gHostProMgr.funcEnFlagBitmap, func);
    bool bTimeout = FALSE;

    if(queueNotExist)
    {
        #if (PLP_LOG_MUTE == FALSE)
        D_PRINTF("C|%d_%x F.Q|%d.%d OP|%d NULL\n", cmdID, hostcmdid, func, queue, pHcmd->xferEntry.opCode);
        #endif
        HalNvme_ReleaseCommand(TRUE, cmdID);
        pHcmd->busy  = cMsgReleased;
        pHcmd->error = cEcNoError;
        HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
        if (gHostProMgr.hostProcReqCnt[cBuffCommand])
        {
            gHostProMgr.hostProcReqCnt[cBuffCommand]--;
        }
        return cEcNoError;
    }

    #if (FWIA_EN)
    NvmeFwiaBeWrDoneEntry_t *pWrDone = (NvmeFwiaBeWrDoneEntry_t *)HALNVME_FWIA_REQ_SQ_ENTRY(gNvmeFwiaBeWrDoneSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t));
    if(pWrDone != NULL)
    {
        pWrDone->dw0.cmdId = cmdID;
        pWrDone->dw0.data |= BE_WRITE_DONE_BIT;
        HALNVME_FWIA_UPDT_SQ_WRPTR(gNvmeFwiaBeWrDoneSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t));
        pHcmd->busy  = cMsgReleased;
        pHcmd->error = cEcNoError;
        HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
        if (gHostProMgr.hostProcReqCnt[cBuffCommand])
        {
            gHostProMgr.hostProcReqCnt[cBuffCommand]--;
        }
        #if (HOST_FEATURE_MULTI_CHUNK == ENABLE)
        if (pHcmd->totalNlb > gWriteMultiCnt)
        {
             Mrvl_WaitUntil(!HalNvme_BsrmIsCabm1MskSet(cmdID), 100000, &bTimeout);
             if (bTimeout)
             {
                 Debug_Log(cLogHost, cLogError, ("HDM MultiChunk check1 Cabm1Mask ==0  timeouted cmdId=%d\n", cmdID));
             }
        }
        #endif

        #if(SUPPORT_NVMEQRWT_WORKAROUND)
        if(gIenChk)
        {
            uint32_t cqId = GET_SQCQ_MAPPING(NVME_GET_FUNCQUEUE_INDEX(hostcmdid));

            //D_PRINTF("[DBG] Send Cpl CQID:%d\n", cqId);
            if(BA_TESTB_U32_L2M(gCqIenBmp, cqId))
            {
                HalTimer_DelayMsec(1);
            }
        }
        #endif
        return cEcNoError;
    }
    else
    {
        Debug_Log(cLogHost, cLogError, ("Host_AutoCQ Error\n"));
        ASSERT(0);
    }
    return cEcError;
    #else
    rNvmeHwIoCmd[cmdID].dw0.b.BWDONE = 1;
    return cEcNoError;
    #endif
}

ATTR_ALWAYS_INLINE uint8_t Host_TrimAutoCQ(uint16_t opCode, uint16_t cmdID)
{
    HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdID];
    uint32_t hostcmdid = pHcmd->cmdId;
    uint32_t func = NVME_GET_FUNCTION_INDEX(hostcmdid);
    uint32_t queue = NVME_GET_FUNCQUEUE_INDEX(hostcmdid);
    bool queueNotExist = !BA_TESTB_U32_L2M(gHostProMgr.queueStatusBitmap[func], queue) || BA_TESTB_U32_L2M(gHostProMgr.funcEnFlagBitmap, func);
    bool bTimeout = FALSE;

    if (queueNotExist)
    {
        D_PRINTF("C|%d F.Q|%d.%d NULL\n", cmdID, func, queue);
        HalNvme_ReleaseCommand(TRUE, cmdID);
        pHcmd->busy = cMsgReleased;
        pHcmd->error = cEcNoError;
        HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
        if (gHostProMgr.hostProcReqCnt[cBuffCommand])
        {
            gHostProMgr.hostProcReqCnt[cBuffCommand]--;
        }
        return cEcNoError;
    }

#if (FWIA_EN)
    NvmeFwiaBeWrDoneEntry_t *pWrDone = (NvmeFwiaBeWrDoneEntry_t *)HALNVME_FWIA_REQ_SQ_ENTRY(gNvmeFwiaBeWrDoneSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t));
    if (pWrDone != NULL)
    {
        pWrDone->dw0.cmdId = cmdID;
        pWrDone->dw0.data |= BE_WRITE_DONE_BIT;
        HALNVME_FWIA_UPDT_SQ_WRPTR(gNvmeFwiaBeWrDoneSqMgr, NVME_FWIA_ENTRY_SIZE_IN_DW(NvmeFwiaBeWrDoneEntry_t));
        pHcmd->busy = cMsgReleased;
        pHcmd->error = cEcNoError;
        HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
        if (gHostProMgr.hostProcReqCnt[cBuffCommand])
        {
            gHostProMgr.hostProcReqCnt[cBuffCommand]--;
        }
        return cEcNoError;
    }
    else
    {
        Debug_Log(cLogHost, cLogError, ("Host_AutoCQ Error\n"));
        ASSERT(0);
    }
    return cEcError;
#else
    rNvmeHwIoCmd[cmdID].dw0.b.BWDONE = 1;
    return cEcNoError;
#endif
}

//-----------------------------------------------------------------------------
/**
    @ brief Host command Mcod pending fiber
            Check Mcod operation status.

    @param[in]  None

    @return None
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Host_McodDone(void)
{
    uint32_t cmdId;
    HalFwAvailBufAddr_t mcodAvailInfo = {0};

    BEGIN_HOST_PERF_COUNTER();

    uint32_t byteCount = HalMcod_PopCqEntries(gMcodCqMgr, MCOD_MAX_BYTE_COUNT_ONE_SHOT, &mcodAvailInfo);
    uint32_t entryCount = byteCount / sizeof(McodCqEntry_t);
    if(gHostCmdInfo.mcodCnt >= entryCount)
    {
        gHostCmdInfo.mcodCnt -= entryCount;
    }
    else
    {
        Debug_Log(cLogHost, cLogError, ("%s MCOD Cnt:0x%x EntryCnt:0x%x Error\n", __FUNCTION__, gHostCmdInfo.mcodCnt, entryCount));
        ASSERT(0);
    }

    IpcIOMsg_t IoMsg = {0};
    uint32_t cmdCount = gHostCmdInfo.mcodInsertCnt;
    HalFwAvailBufAddr_t ipcHostInfo = {0};
    uint32_t ipcByteCnt, totalCnt = 0, bufferCmdCnt = 0;
    IpcIOMsg_t *pIpccEntry = NULL;
    if (cmdCount)
    {
        ipcByteCnt = HalIpcc_RequestProducerQueueEntries(gPpIpccSqMgr[cHpBuffer_SqIoCmd], sizeof(IpcIOMsg_t) * cmdCount, sizeof(IpcIOMsg_t), &ipcHostInfo);
        if (ipcByteCnt)
        {
            totalCnt = (ipcByteCnt / sizeof(IpcIOMsg_t));
            pIpccEntry = (IpcIOMsg_t *)ipcHostInfo.pBufAddr0;
        }
    }


    while (entryCount > 0)
    {
        McodCqEntry_t *pEntry = (McodCqEntry_t *)mcodAvailInfo.pBufAddr0;
        McodCqInfo_t data = {.all32 = pEntry->dw[0]};
        if (data.STATUS != 0)
        {
            if (data.CMD == cMcodCmdDelete)
            {
                cmdId = ((data.CORE_ID << 8) | data.CMD_ID);
                HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdId];
                Debug_Log(cLogHost, cLogError, ("Mcod Delete status error = %X CID|%d ST|%d DIR|%d\n", pEntry->delOrUpdateStatus.STATUS, cmdId, HCMD_STATE(cmdId), pHcmd->xferEntry.direction));
            }
            else
            {
                cmdId = ((data.CORE_ID << 8) | data.CMD_ID);
                Debug_Log(cLogHost, cLogError, ("Mcod %d status error = %X CID|%d ST|%d\n", data.CMD, data.STATUS, cmdId, HCMD_STATE(cmdId)));
            }
            #if (DEBUGDUMP_ENABLE == TRUE)
                DebugDump_Trigger(MAIN_STOP_MEMORYERROR, 0, 0, __FILE__, __LINE__);
            #endif
        }
        else if (data.CMD != cMcodCmdDelete)
        {
            HostCmd_t* pHcmd = NULL;

            cmdId = ((data.CORE_ID << 8) | data.CMD_ID);

            if (data.CMD == cMcodCmdInsert)
            {
                gMcodCmdMap[cmdId]  = pEntry->insertStatus.IN_SLOT;
                gMcodCmdInfo[cmdId] = pEntry->insertStatus.SEQ_NUM;
            }

            pHcmd = &gHostProMgr.gHostIoCmd[cmdId];

            // Queue Delete Mcod Handle
            if (pHcmd->error)
            {
                uint32_t msg = MAKE_U32(cHcqDelMcodOpAbort, cmdId);
                // Abort Delet MCOD CQ flow, compensate Buffer count
                gHostProMgr.hostProcReqCnt[cBuffCommand]++;
                HOST_PushQueue(cHcqDeleteMCOD, msg);
                // D_PRINTF("Error|%x CID|%d\n", pHcmd->error, cmdId);
            }
            else
            {
                if (data.LBA_WOD || data.LBA_ROD)
                {
                    if(smResetWaitMcodCheckCnt)
                    {
                        smResetWaitMcodCheckCnt++;
                        if(smResetWaitMcodCheckCnt <= 100 || smResetWaitMcodCheckCnt % 100 == 0) 
                        {
                            Debug_Log(cLogHost, cLogError, ("[Mcod] Lock in Reset %d times!\n" ,smResetWaitMcodCheckCnt ));
                        }
                    }
                    HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_CHECK, pHcmd);
                }
                else
                {
                                        // RWMix Read command insert
                    #if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
                    if (pHcmd->xferEntry.direction == cXferD2h)
                    {
                        if (MCOD_DELETE(cmdId, gHostCmdInfo.mcodDeleteCnt, gHostCmdInfo.mcodCnt) == cEcNoError)
                        {
                            uint32_t reqDataNum = (cmdId & 1);
                            uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;
                            gHostProMgr.hostProcReqCnt[reqDataNum]++;
                            HostCmd_PushTail(pool, pHcmd);
                        }
                        else
                        {
                            uint32_t msg = MAKE_U32(cHcqDelMcodOpRead, cmdId);
                            HOST_PushQueue(cHcqDeleteMCOD, msg);

                            // HostCmd_PushTail(HCMD_POOL_WAIT_MCOD_DELETE, pHcmd);
                        }
                    }
                    else
                    #endif
                    {
                        if (bufferCmdCnt < totalCnt)
                        {
                            IoMsg.xferEntry = pHcmd->xferEntry;
                            HCMD_SET_STATE(pHcmd, cHcmdStateIpccToBuffer);
                            MEM_COPY((uint8_t *)pIpccEntry, (uint8_t *)&IoMsg, sizeof(IpcIOMsg_t));
                            HALLIPCC_NEXT_ENTRY(ipcHostInfo, IpcIOMsg_t, pIpccEntry);
                            bufferCmdCnt++;
                        }
                        else
                        {
                            HostCmd_PushTail(HCMD_POOL_WAIT_IPCC_IO_TO_BUFF, pHcmd);
                        }
                    }
                }
            }
        }

        mcodAvailInfo.bufLen0 -= sizeof(McodCqEntry_t);
        if (mcodAvailInfo.bufLen0 == 0)
        {
            mcodAvailInfo.pBufAddr0 = mcodAvailInfo.pBufAddr1;
        }
        else
        {
            mcodAvailInfo.pBufAddr0 += sizeof(McodCqEntry_t) / 4;
        }
        entryCount--;
    }

    if (bufferCmdCnt != totalCnt)
    {
        HalIpcc_RecallProducerQueueFwWrPtr(gPpIpccSqMgr[cHpBuffer_SqIoCmd], (totalCnt - bufferCmdCnt) * sizeof(IpcIOMsg_t));
    }
    if (bufferCmdCnt)
    {
        gHostProMgr.hostProcReqCnt[cBuffCommand] += bufferCmdCnt;
        HALIPCC_UPDT_PQ_WR_PTR(gPpIpccSqMgr[cHpBuffer_SqIoCmd], bufferCmdCnt * sizeof(IpcIOMsg_t));
    }
    if (byteCount > 0)
    {
        HalMcod_UpdateCqRdPtr(gMcodCqMgr, byteCount);
    }

    STAGE_HOST_PERF_COUNTER(cHc_HostCommandMcodFiber);
}

ATTR_ALWAYS_INLINE void HOST_TrimSendCq(HostCmd_t *pHcmdQ)
{
    NvmeSdb_t sdb = {0};

    uint16_t cmdID = pHcmdQ->xferEntry.hostCmdId;
    NvmeHwIoCmd_t *pHwIocmd = (NvmeHwIoCmd_t *)&rNvmeHwIoCmd[cmdID];

    HOST_TRIM_SET_QD1(FALSE);
    pHwIocmd->dw0.b.CD = 1;
    if(NvmeCmd_Complete(cmdID, &sdb, pHcmdQ->error, TRUE, FALSE) != cEcNoError) ASSERT(0);
    if (gHostProMgr.hostProcReqCnt[cBuffCommand])
    {
        gHostProMgr.hostProcReqCnt[cBuffCommand]--;
    }
    // if(HalNvme_BsrmIsCiabmSet(cmdID))
    // {
    //    #if (DEBUG_DSM_TIMING == ENABLE)
    //       Debug_Log(cLogCommon, cLogError, ("[TRIM] Trim ClrCIABM:%d\n", cmdID));
    //    #endif

    //    HalNvme_BsrmClrCiabm(cmdID);
    // }
    // D_PRINTF("[T]%d\n", cmdID);
    pHcmdQ->busy = cMsgReleased;
    pHcmdQ->error = cEcNoError;
    #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
    TrimLatencyMonitor(cmdID);
    #endif
}

ATTR_ALWAYS_INLINE void HOST_ReWriteSendCq(HostCmd_t *pHcmdQ)
{
    uint16_t cmdID;
    NvmeSdb_t sdb = {0};

    cmdID = pHcmdQ->xferEntry.hostCmdId;
    if(NvmeCmd_Complete(cmdID, &sdb, pHcmdQ->error, TRUE, FALSE) != cEcNoError) ASSERT(0);
    // if(HalNvme_BsrmIsCiabmSet(cmdID))
    // {
    //    #if (DEBUG_DSM_TIMING == ENABLE)
    //       Debug_Log(cLogCommon, cLogError, ("[HOST] ReWrite ClrCIABM:%d\n", cmdID));
    //    #endif

    //    HalNvme_BsrmClrCiabm(cmdID);
    // }
    // else
    // {
    //     Debug_Log(cLogCommon, cLogError, ("[HOST] ReWrite ClrCIABM ERR:%d\n", cmdID));
    //     ASSERT(0);
    // }

    gHostProMgr.gHostIoCmd[cmdID].busy = cMsgReleased;
    pHcmdQ->error                      = cEcNoError;
    if (gHostProMgr.hostProcReqCnt[cBuffCommand])
    {
        gHostProMgr.hostProcReqCnt[cBuffCommand]--;
    }
}

ATTR_ALWAYS_INLINE uint32_t Host_ProcIoComplete(uint16_t opcode, uint16_t cmdID)
{
    if (MCOD_DELETE(cmdID, gHostCmdInfo.mcodDeleteCnt, gHostCmdInfo.mcodCnt) == cEcNoError)
    {
#if (WRITE_MANUAL_CQ == TRUE)
        #if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
        if (opcode == cHcqDelMcodOpRead)
        {
            HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdID];
            uint32_t reqDataNum = (cmdID & 1);
            uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;
            gHostProMgr.hostProcReqCnt[reqDataNum]++;
            HostCmd_PushTail(pool, pHcmd);
        }
        else if (mcqInUseBitmap != U32_ALL_BIT_SET)
        #else
        if (mcqInUseBitmap != U32_ALL_BIT_SET)
        #endif
        {
            if (gHostCount[cHcqSendCQ])
            {
                HOST_PushQueue(cHcqSendCQ, msg);
                msg = HOST_PopQueue(cHcqSendCQ);
                opcode = HOST_QUEUE_MSG2OP(msg);
                cmdID = HOST_QUEUE_MSG2CID(msg);
            }
            HOST_SendCq(opcode, cmdID);
        }
        else
        {
            HOST_PushQueue(cHcqSendCQ, msg);
        }
#elif (BE_WRITE_DONE_EN == TRUE)
        if (opcode == cHcqDelMcodOpWrite)
        {
            Host_AutoCQ(opcode, cmdID);
        }
        else if (opcode == cHcqDelMcodOpRelCmd)
        {
            HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdID];

            #if (PLP_LOG_MUTE == FALSE)
            D_PRINTF("CID|%d OP|%d NULL\n", cmdID, opcode);
            #endif
            HalNvme_ReleaseCommand(TRUE, cmdID);
            pHcmd->busy = cMsgReleased;
            pHcmd->error = cEcNoError;
            HCMD_SET_STATE(pHcmd, cHcmdStatePostCQ);
            if (gHostProMgr.hostProcReqCnt[cBuffCommand])
            {
                gHostProMgr.hostProcReqCnt[cBuffCommand]--;
            }
        }
#if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
        else if (opcode == cHcqDelMcodOpRead)
        {
            HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdID];
            uint32_t reqDataNum = (cmdID & 1);
            uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;
            gHostProMgr.hostProcReqCnt[reqDataNum]++;
            HostCmd_PushTail(pool, pHcmd);
        }
#endif
        else
        {
            if (mcqInUseBitmap != U32_ALL_BIT_SET)
            {
                HOST_SendCq(opcode, cmdID);
            }
            else
            {
                HOST_PushQueue(cHcqSendCQ, HOST_QUEUE_MSG(opcode, cmdID));
            }
        }
#else
        if (opcode == cHcqDelMcodOpAbort)
        {
            HOST_SendCq(opcode, cmdID);
        }
        #if (HOST_DATASETMANAGEMENT_QD1 == TRUE)
        else if (opcode == cHcqDelMcodOpRead)
        {
            HostCmd_t* pHcmd = &gHostProMgr.gHostIoCmd[cmdID];
            uint32_t reqDataNum = (cmdID & 1);
            uint32_t pool = HCMD_POOL_WAIT_IPCC_ALLOC_BUF_DA0 + reqDataNum;
            gHostProMgr.hostProcReqCnt[reqDataNum]++;
            HostCmd_PushTail(pool, pHcmd);
        }
        #endif
        else
        {
            // AutoCQ CC FIFO
            gHostProMgr.gHostIoCmd[cmdID].busy = cMsgReleased;
            gHostProMgr.gHostIoCmd[cmdID].error = cEcNoError;
            if (gHostProMgr.hostProcReqCnt[cBuffCommand])
            {
                gHostProMgr.hostProcReqCnt[cBuffCommand]--;
            }
        }
#endif
#if CO_SUPPORT_OCP_LATENCYMON
        WriteLatencyMonitor(cmdID);
#endif
    }
    else
    {
        HOST_PushQueue(cHcqDeleteMCOD, HOST_QUEUE_MSG(opcode, cmdID));
        return cEcError;
    }
    return cEcNoError;
}

ATTR_ALWAYS_INLINE void Host_PorcPendingQueue(void)
{
    uint32_t count;
    BEGIN_HOST_PERF_COUNTER();

    count = gHostCount[cHcqSendCQ];
    while(count--)
    {
        if(mcqInUseBitmap != U32_ALL_BIT_SET)
        {
            uint32_t msg    = HOST_PopQueue(cHcqSendCQ);
            uint16_t opcode = HOST_QUEUE_MSG2OP(msg);
            uint16_t cmdID  = HOST_QUEUE_MSG2CID(msg);
            HOST_SendCq(opcode, cmdID);
        }
        else break;
    }

    count = gHostCount[cHcqDeleteMCOD];
    while(count--)
    {
        uint32_t msg    = HOST_PopQueue(cHcqDeleteMCOD);
        uint16_t opcode = HOST_QUEUE_MSG2OP(msg);
        uint16_t cmdID  = HOST_QUEUE_MSG2CID(msg);
        if (Host_ProcIoComplete(opcode, cmdID) != cEcNoError)
            break;
    }

    STAGE_HOST_PERF_COUNTER(cHc_HostServiceCpl);
}

//-----------------------------------------------------------------------------
/**
     Host Interface IPC Message Event
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void Host_HandleIpcEvent(void)
{
    HostCmd_t*    pHcmdQ;
    void*         pEntry;

    for (uint8_t idx = 0; idx < 2; idx++)
    {
        IPCCDa2Hp_t*  pDaMsg;
        uint8_t qID = cDa0Hp_CqIoCmd + idx;
        if((pDaMsg = (IPCCDa2Hp_t*) HALIPCC_POP_CQ_ENTRY(gPpIpccCqMgr[qID], sizeof(IPCCDa2Hp_t))) != NULL)
        {
            bool timeout;

            if (gIdleFlag) gIdleFlag = FALSE;
            if (pDaMsg->error == cEcNvmeFuncReset)
            {
            #if (RESET_DATA_DEGUG == TRUE)
                D_PRINTF("##CID|%3d    FuncReset HostGet!!!!\n", pDaMsg->xferEntry.hostCmdId);
            #endif
                HalNvme_ReleaseCommand(TRUE, pDaMsg->xferEntry.hostCmdId);
            }
            else if (pDaMsg->error == cEcMediaReadUnrecoverableError)
            {
                uint32_t cauShift = sNvmeIoMgr.nsInfo.ns[pDaMsg->xferEntry.nsId].cau_shift;
                #if (CO_SUPPORT_SMART_ADD)
                guncerrSectorCnt     += ((cauShift == 3) ? pDaMsg->xferEntry.ioRd.lbaNb : (pDaMsg->xferEntry.ioRd.lbaNb << 3));//(512 bytes unit)
                #endif
                pDaMsg->error = Nvme_MakeMediaErrorCode(cUnrecoveredReadError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                Debug_Log(cLogHost, cLogInfo, ("FWLL%d-RErr:%d\n", idx, pDaMsg->xferEntry.hostCmdId));

                //Todo: need input error status....
                Mrvl_WaitUntil((Host_CompleteCmd(pDaMsg->xferEntry.hostCmdId, pDaMsg->error) == cEcNoError), 10000, &timeout);
                if (timeout)
                {
                    Debug_Log(cLogHost, cLogWarning, ("ErCq%d:%d\n", idx, pDaMsg->xferEntry.hostCmdId));
                }

                #if (UNC_TABLE_ENABLE)
                HostCmd_t*    pHostCmd = HostProtocol_GetHostCmd(pDaMsg->xferEntry.hostCmdId);
                if(UNCT_CHECK_DO_INSERT(0, pHostCmd->xferEntry.laa, pHostCmd->xferEntry.totalNlb, sNvmeIoMgr.nsInfo.ns[pHostCmd->xferEntry.nsId].laa_start,
                   pHostCmd->xferEntry.nsId, pHostCmd->xferEntry.dataFormat, UNCT_NDTP_HOST) == UNCT_NO_ERROR)
                {
                    D_PRINTF("[UNCT] error 0\n");
                }
                else
                {
                    //TODO : WUNC error handle 1.no free entry case 2.align 4k case ....etc
                }
                #endif
            }
            else if (pDaMsg->error == cEcMediaReadIdsUnrecoverableError)
            {
                uint32_t cauShift = sNvmeIoMgr.nsInfo.ns[pDaMsg->xferEntry.nsId].cau_shift;
                uint32_t cmdidx   = pDaMsg->xferEntry.hostCmdId;
                #if (CO_SUPPORT_SMART_ADD)
                guncerrSectorCnt     += ((cauShift == 3) ? pDaMsg->xferEntry.ioRd.lbaNb : (pDaMsg->xferEntry.ioRd.lbaNb << 3));//Sector = 4K
                #endif
                //Todo: Need implement HWLL error return CQ.
                pDaMsg->error = Nvme_MakeMediaErrorCode(cUnrecoveredReadError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                Debug_Log(cLogHost, cLogInfo, ("HWLL%d R-Error:%d  errsts|%X\n", idx, cmdidx, pDaMsg->error));
                CleanUpHwll(cmdidx);
                Debug_Log(cLogHost, cLogInfo, ("HWLL%d R-Error:%d  CleanDone\n", idx, cmdidx));

                HostCmd_t* pHostCmd = HostProtocol_GetHostCmd(cmdidx);
                pHostCmd->error = pDaMsg->error;
                if (rNvmeHwIoCmd[cmdidx].dw11.b.CT == 0)
                {
                    pHostCmd->busy  = 0;
                    pHostCmd->error = cEcNoError;
                    Mrvl_WaitUntil((Host_CompleteCmd(cmdidx, pDaMsg->error) == cEcNoError), 10000, &timeout);
                    Debug_Log(cLogHost, cLogInfo, ("HWLL%d R-Error:%d   CPL\n", idx, cmdidx));
                    if (timeout)
                    {
                        Debug_Log(cLogHost, cLogWarning, ("ErCq%d:%d\n", idx, cmdidx));
                    }
                }
                else
                {
                    pHostCmd->busy  = cMsgCmdAbort;
                    pHostCmd->error = cEcRequestAborted;
                    bool isCommandActivated = HalNvme_BsrmIsCabmSet(cmdidx);
                    if (isCommandActivated)
                    {
                        // D_PRINTF("gCABMRecord set CID|%3d 0000 \n", cmdidx);
                        BA_WR1_U32_L2M(gCABMRecord, cmdidx);
                    }
                    HalNvme_AbortCommand(cmdidx, FALSE);
                }
                #if (UNC_TABLE_ENABLE)
                if(UNCT_CHECK_DO_INSERT(0, pHostCmd->xferEntry.laa, pHostCmd->xferEntry.totalNlb, sNvmeIoMgr.nsInfo.ns[pHostCmd->xferEntry.nsId].laa_start,
                   pHostCmd->xferEntry.nsId, pHostCmd->xferEntry.dataFormat, UNCT_NDTP_HOST) == UNCT_NO_ERROR)
                {
                    D_PRINTF("[UNCT] error 1\n");
                }
                else
                {
                    //TODO : WUNC error handle 1.no free entry case 2.align 4k case ....etc
                }
                #endif

            }
#if (CO_SUPPORT_VERIFY)
            else
            {
                //Verify Cmd Normal send cpl
                Mrvl_WaitUntil((Host_CompleteCmd(pDaMsg->xferEntry.hostCmdId, pDaMsg->error) == cEcNoError), 10000, &timeout);
                Debug_Log(cLogVerify, cLogDebug, ("%d Verify CMD:%d   CPL\n", idx, pDaMsg->xferEntry.hostCmdId));
                if (timeout)
                {
                    Debug_Log(cLogVerify, cLogDebug, ("Verify Cmd ErCq%d:%d\n", idx, pDaMsg->xferEntry.hostCmdId));
                }
                else
                {
                    if(HalNvme_BsrmIsCiabmSet(pDaMsg->xferEntry.hostCmdId))
                    {
                        Debug_Log(cLogVerify, cLogDebug, ("ClrCIABM%d:%d\n", idx, pDaMsg->xferEntry.hostCmdId));
                        HalNvme_BsrmClrCiabm(pDaMsg->xferEntry.hostCmdId);
                    }
                }
            }
#endif
            HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[qID], sizeof(IPCCDa2Hp_t));
        }
    }

    // #if (WRITE_MANUAL_CQ == TRUE)
    if(mcqInUseBitmap)
    {
        NvmeMrq_UpdateMcqIdexByFwia();
    }
    // #endif

    HalFwAvailBufAddr_t ipcHostInfo = {0};
    uint32_t count = gHostProMgr.hostProcReqCnt[cBuffCommand];
    if(count)
    {
        uint32_t ipcByteCnt = HalIpcc_PopConsumerQueueEntries(gPpIpccCqMgr[cLutHp_CqIoCmd], &ipcHostInfo, sizeof(uint32_t), sizeof(uint32_t) * count);
        if (ipcByteCnt)
        {
            uint32_t hostCmdCnt, loopCount;
            uint32_t *pEntry = (uint32_t *)ipcHostInfo.pBufAddr0;
            hostCmdCnt = loopCount = (ipcByteCnt / sizeof(uint32_t));

            while (loopCount--)
            {
                uint32_t msg = *pEntry;
                uint16_t opcode = HOST_QUEUE_MSG2OP(msg);
                uint16_t cmdID = HOST_QUEUE_MSG2CID(msg);

                switch (opcode)
                {
                    case cHcqDelMcodOpWrite:
                    {
                        Host_ProcIoComplete(opcode, cmdID);
                    }
                        break;

                    case cHcqWunc:
                    {
                        // D_PRINTF("[HostWunc] %d\n", cmdID);
                        HOST_SendCq(opcode, cmdID);
                    }
                        break;

                    case cHcqTrimCpl:
                    {
                        uint64_t TrimUnitData = 0;
                        // D_PRINTF("[HostTrim] %d\n", cmdID);
                        Host_TrimAutoCQ(opcode, cmdID);
                        HOST_TRIM_SET_QD1(FALSE);
                        pHcmdQ = (HostCmd_t *)&gHostProMgr.gHostIoCmd[cmdID];

                        // For WorkLoadLog
                        gNvmeTeleIOlog.hostTrimCommands++;
                        gNvmeTeleIOlog.nlbTrim += pHcmdQ->xferEntry.nb;
                    
                    }
                        break;

                    case cHcqDelMcodOpRelCmd:
                    {
                        HostCmd_t *pHcmd = &gHostProMgr.gHostIoCmd[cmdID];

                        if (pHcmd->xferEntry.opCode == cBufferOpTrim)
                        {
                            Host_TrimAutoCQ(opcode, cmdID);
                        }
                        else
                        {
                            Host_ProcIoComplete(opcode, cmdID);
                        }
                    }
                        break;

                    default:
                    {
                        if (mcqInUseBitmap != U32_ALL_BIT_SET)
                        {
                            HOST_SendCq(opcode, cmdID);
                        }
                        else
                        {
                            HOST_PushQueue(cHcqSendCQ, msg);
                        }
                    }
                        break;
                }

                HALLIPCC_NEXT_ENTRY(ipcHostInfo, uint32_t, pEntry);
            }
            HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[cLutHp_CqIoCmd], (sizeof(uint32_t) * hostCmdCnt));
        }
        // Trim Error
        if ((pEntry = HALIPCC_POP_CQ_ENTRY(gPpIpccCqMgr[cBufferHp_CqIoError], sizeof(uint64_t))) != NULL)
        {
            uint64_t value = *(uint64_t *)pEntry;
            uint16_t opCode = (uint16_t)((value >> 16) & WORD_MASK);
            uint16_t cmdID = (uint16_t)(value & WORD_MASK);
            pHcmdQ = (HostCmd_t *)&gHostProMgr.gHostIoCmd[cmdID];
            pHcmdQ->error = (uint32_t)(value >> 32);
            // D_PRINTF("[Trim]%d E|%x\n", cmdID, pHcmdQ->error);
            if (mcqInUseBitmap != U32_ALL_BIT_SET)
            {
                HOST_TrimSendCq(pHcmdQ);
            }
            else
            {
                HostCmd_PushTail(HCMD_POOL_WAIT_TRIM_DONE, pHcmdQ);
            }
            HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[cBufferHp_CqIoError], sizeof(uint64_t));
        }

        //Sysinfo Update Success
        /*if()
        {

            HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[cLutHp_CqUncTable], sizeof(uint32_t));
        }*/
    }


    // Reset Complete
    // if(gHostCmdInfo.resetEvent.reset)
    if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE] != HOST_MAX_MISC_CMD_NUM)
    {
        for (uint32_t qID = cDa0Hp_CqRstCpl; qID < (cBufferHp_CpReqCpl + 1); qID++)
        {
            MsgReset2Hp_t*  pRstMsg;
            if((pRstMsg = (MsgReset2Hp_t*) HALIPCC_POP_CQ_ENTRY(gPpIpccCqMgr[qID], sizeof(MsgReset2Hp_t))) != NULL)
            {
                HostMisc_t* pMiscCMD = (HostMisc_t*)pRstMsg->pHcmdMsg;

                if ((pMiscCMD != NULL) && (pMiscCMD->fid == pRstMsg->fid) && (pMiscCMD->qid == pRstMsg->qid))
                {
                    // D_PRINTF("Reset Misc|%x FID.QID|%d.%d BMP|%x state|%d Bit|%d\n",
                    //     pMiscCMD, pMiscCMD->fid, pMiscCMD->qid, pMiscCMD->delQ.rstBMP, pMiscCMD->state, (qID - cDa0Hp_CqRstCpl));
                    pMiscCMD->delQ.rstBMP |= BIT((qID - cDa0Hp_CqRstCpl + cHcReset2Data0)); // Bit 0, 1, 2
                }
                else
                {
                    D_PRINTF("Reset Misc|%x F.Q|%d.%d != %d.%d Bit|%d\n",
                            pMiscCMD, pMiscCMD->fid, pMiscCMD->qid, pRstMsg->fid, pRstMsg->qid, (qID - cDa0Hp_CqRstCpl));
                    ASSERT(0);
                }
                HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[qID], sizeof(IPCCDa2Hp_t));
            }
        }
    }
    #if (TCG_ENABLE)
    if ((pEntry = HalIpcc_PopConsumerQueueEntry(gPpIpccCqMgr[cExHp_CqTcgCmd], sizeof(uint32_t))) != NULL)
    {
        uint32_t gTcgHostOp = *((uint32_t*)pEntry);

        if (gTcgHostOp == cExtraSyncTcgStatus)
        {
            // Sync tcgSiShVar.mTcgStatus
            gTcgStatus    = tcgSiShVar.mTcgStatus;
            gTcgRdLckBmp  = tcgSiShVar.mReadLockedStatus;
            gTcgWrLckBmp  = tcgSiShVar.mWriteLockedStatus;
            MEM_COPY(gLockingRangeTable, (sEnabledLockingTable *)((uint32_t)tcgSiShVar.pLockingRangeTable - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR), sizeof(sEnabledLockingTable) * (LOCKING_RANGE_CNT + 1));
            Debug_Log(cLogTcg, cLogInfo, ("[TCG] TcgExHpOp|%x gTcgStatus|%x\n", gTcgHostOp, gTcgStatus));
        }

        HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[cExHp_CqTcgCmd], sizeof(uint32_t));
    }
    #endif
    STAGE_HOST_PERF_COUNTER(cHc_Host_HandleIpcEvent);
}

DRAM_CODE bool HOST_Check_IoReady(uint64_t *pIoTimeStamp)
{
    if (CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone) && CHK_INIT_BMP(CPU_FUNC_BUFF_MAIN, cInitBmpBuffInitDone))
    {
        Debug_Log(cLogHost, cLogInfo, ("[IoInit] Ready %d\n", (uint32_t)HalTimer_GetElapsedTimeMsec((*pIoTimeStamp))));

        SET_INIT_BMP(cInitBmpHostIoReady);

        return TRUE; // TraceLogNote
    }
    else
    {
        if (HalTimer_GetElapsedTimeMsec((*pIoTimeStamp)) > HOST_IO_INITIAL_TIMEOUT)
        {
            Debug_Log(cLogHost, cLogInfo, ("[IoInit] TO|%d\n", (uint32_t)HalTimer_GetElapsedTimeMsec((*pIoTimeStamp))));
            *pIoTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();

            #if (DEBUGDUMP_ENABLE == TRUE)
            // Enter Admin Mode
            uint32_t returnAddress, stackPtr;
            gStackPointer = __current_sp();

            __asm volatile(
                "MOV %[result],       lr    \n"
                "MOV %[stackPointer], sp    \n"
                : [result] "=&r"(returnAddress),
                  [stackPointer] "=&r"(stackPtr));
            DebugDump_Trigger(MAIN_STOP_ENTER_ADMIN_MOD, (uint32_t)returnAddress, stackPtr, __FILE__, __LINE__);
            #endif
            return TRUE;
        }
    }
    return FALSE;
}

static ATTR_ALWAYS_INLINE void Host_CheckCoreIdle(void)
{
    if (gHostProMgr.hostProcReqCnt[cBuffCommand] == 0)
    {
        if (gHostCmdInfo.mcodInsertCnt == gHostCmdInfo.mcodDeleteCnt)
        {
            if (gIdleFlag)
            {
                if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_WAIT_PROC] == 0)
                {
                    gIdleCount++;
                    return;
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

ITCM_CODE
//-----------------------------------------------------------------------------
/**
    Host - Service loop.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE void ServiceLoop(void)
{
    bool bTimeout = false;
    uint32_t cmdIdx;
    uint32_t idleSleepState = 0;
    bool bIoServiceReady = false;
    uint64_t bIoInitTimeStamp = (uint64_t)HalTimer_ReadGlobalTimerTick();
    //wait until IPCC is enabled
    do
    {
        Mrvl_WaitUntil((HalIpcc_IsEnabled()), 5000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("IPCC init Timeout\n"));
            SharedVarsSoc_Dump();
        }
    } while (bTimeout);

    MEM_CLR(gHostCqQueue, sizeof(uint16_t) * cHcqTypeCount * NUMBER_OF_HW_IO_CMD);
    MEM_CLR(gHostCqHead, sizeof(uint16_t) * cHcqTypeCount);
    MEM_CLR(gHostCqTail, sizeof(uint16_t) * cHcqTypeCount);
    MEM_CLR(gHostCount, sizeof(uint16_t) * cHcqTypeCount);
    gSrsVucInfo = &smSrsVucInfo;

    #if (WORKLOADLOG_ENABLE == TRUE)
        WorkLoadLogRecord_OneTimeInit();
    #endif

    // #if (_MODEL_TYPE_ != TYPE_E3S) // the singal of E3.S signal is opposite to U.2
    // SharedVarApi_SetLedPattern(cON);
    // gHostBlinkPattern = cON;
    // #else
    SharedVarApi_SetLedPattern(cOFF);
    gHostBlinkPattern = cOFF;
    // #endif

    Debug_Log(cLogHost, cLogAllLevels, ("[HOST SIDE MAIN LOOP RUNNING...][Cluster%d Core%d]\n", HalCpu_GetClusterId(), HalCpu_GetCoreId()));

    SET_INIT_BMP(cInitBmpHostSrvLoop);

    #if (DEBUGDUMP_ENABLE == TRUE)
        BOOT_FINISH(_CPU_FUNC_);
    #endif
    while (TRUE)
    {
        #if (_PLP_ != PLP_NONE)
        if (PLP_GET_STATUS(CPU_FUNC_HOST_MAIN) == PLP_DISCHARGE)
        {
            ServiceLoopPLP();
        }
        #endif

        if (bIoServiceReady)
        {
            NvmeCmd_ProcessCommands();
        }
        else
        {
            bIoServiceReady = HOST_Check_IoReady(&bIoInitTimeStamp);
        }

        Host_PorcPendingQueue();

        #if (MCOD_WRITE_ENABLE == TRUE)
        if (gHostCmdInfo.mcodCnt)
        {
            Host_McodDone();
        }
        HostCommandPendingFiber();
        #endif

        if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_FREE])
        {
            HostProtocolIpcFiber();
        }

        #if CO_SUPPORT_PCIE_EYE_SCAN
        if(gAdminWait == TRUE)
        {
            Host_AdminCmdWait();
        }
        #endif

        // Misc - Delete Queue Check
        if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_WAIT_PROC])
        {
            HostMiscEventHandle();
        }

        // FWK
        Host_HandleIpcEvent();

        HostPendingIOHandle();

        // Need to optimize (Milton)
        #if (WORKLOADLOG_ENABLE == TRUE)
        if (gHostCmdInfo.cmdCnt[HCMD_POOL_MISC_WORKLOADLOG])
        {
            HostMisc_t* pMiscCMD = (HostMisc_t*)HostCmd_PopHead(HCMD_POOL_MISC_WORKLOADLOG);
            WorkLoadLogRecord_SaveEntry(pMiscCMD->qid);
            gWllHostMsgCnt++;
        }
        #endif

        STAGE_HOST_PERF_COUNTER_MAIN();

        #if SUPPORT_PCIE_SIG //AMD Rlink issue Workaround
        HostHandleAMDRelinkIssue();
        #endif

        #if SUPPORT_POWER_DOWN
        Host_CheckCoreIdle();
        if(gIdleCount > IDLE_COUNT_TO_POWERDOWN)
        {
            PowerDown_CoreIdleEntry();
            gIdleCount = 0;
        }

        if (smIdleIsSleep)
        {
            if (!idleSleepState)
            {
                idleSleepState = TRUE;
                HalIrqGic_Disable(cIrqUartRx);
            }
        }
        else
        {
            if (idleSleepState)
            {
                idleSleepState = FALSE;
                HalIrqGic_Enable(cIrqUartRx);
            }
        }
        #endif
    }
}


#if (PLP_SERVICE_TEST)
//-----------------------------------------------------------------------------
/**
     Host Handle PLP Marker SPI Flush
**/
//-----------------------------------------------------------------------------
void Host_HandlePlpMarkerSpiFlush(PlpMarkerInfo_t* plpMarker, uint32_t ofset, bool isHeader)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t          errorSpi   = cEcNoError;
    uint32_t         addr = smPlpMrkWriteAddr;
    uint32_t         checkSum = 0;

    if (isHeader)
    {
        PlpMarkerHeader_t plpMarkerHeader = {0};

        plpMarkerHeader.timeStamp = (uint64_t)smPlpTickPloss;
        plpMarkerHeader.plpMrkVer = PLP_MARKER_VERSION;
        plpMarkerHeader.id        = PlpMrkStartHost;
        MEM_COPY((void*)&plpMarkerHeader.fwRevision[0], _SRC_REV_, 16);


        plpMarkerHeader.validTag = PLP_MRK_TAG;
        plpMarkerHeader.SN       = (smSDNorEraseDone) ? smSDNorSN : (smSDNorSN - 1);
        Debug_Log(cLogSpor, cLogInfo, ("[HEAD] Marker SN %d\n", plpMarkerHeader.SN));

        // for (uint8_t idx = 0; idx < sizeof(PlpMarkerHeader_t) / sizeof(uint32_t); idx++)
        // {
        //     checkSum += ((uint32_t*)&plpMarkerHeader)[idx];
        // }
        // *((uint32_t*)plpMarkerHeader.checkSum) = checkSum;
        errorSpi = HalSflash_Program(deviceId, (void*)&plpMarkerHeader, (addr), sizeof(PlpMarkerHeader_t), pSfDevices);
        Debug_Log(cLogSpor, cLogDebug, ("[HEAD] Marker Prog Complete %d\n", errorSpi));
    }
    else if (ofset < (SFH_PLPMRK0_COUNT * SFLASH_SIZE_SECTOR))
    {
        PlpMarkerEntry_t plpMarkerEntry = {0};

        plpMarkerEntry.id = plpMarker->id;
        *((uint32_t*)plpMarkerEntry.timeDelta) = plpMarker->timeDelta;
        for (uint8_t idx = 0; idx < sizeof(PlpMarkerEntry_t) / sizeof(uint32_t); idx++)
        {
            checkSum += ((uint32_t*)&plpMarkerEntry)[idx];
        }
        *((uint32_t*)plpMarkerEntry.checkSum) = checkSum;
        errorSpi = HalSflash_Program(deviceId, (void*)&plpMarkerEntry, (addr + ofset), sizeof(PlpMarkerEntry_t), pSfDevices);
        Debug_Log(cLogSpor, cLogDebug, ("[ENTR] Marker Prog Complete %d.%d.%d\n", errorSpi, plpMarker->id, plpMarker->timeDelta));
    }


}

ATTR_ALWAYS_INLINE void Host_HandlePlpMarkerIpcEvent(uint32_t* mrkCnt)
{
    void*         pEntry;
    bool          timeout;
    uint16_t      qId;
    uint8_t       cnt;

    if (gWdtAlarmTag)
    {
        PlpMarkerInfo_t plpMarker;
        uint32_t ofset;
        plpMarker.id        = PlpMrkTimeOut;
        plpMarker.timeDelta = gWdtAlarmTime;

        ofset = (*mrkCnt) * sizeof(PlpMarkerEntry_t);
        Host_HandlePlpMarkerSpiFlush(&plpMarker, ofset, FALSE);
        (*mrkCnt)++;
        gWdtAlarmTag = FALSE;
    }

    for (qId = cBufferHp_CqPlpMrk; qId <= cExHp_CqPlpMrk; qId++)
    {
        cnt = 2;
        while(cnt && ((pEntry = HALIPCC_POP_CQ_ENTRY(gPpIpccCqMgr[qId], sizeof(PlpMarkerInfo_t))) != NULL))
        {
            HalWdt_Feed(4);
            PlpMarkerInfo_t* plpMarker = (PlpMarkerInfo_t*)pEntry;
            uint32_t timeDelta = plpMarker->timeDelta, ofset;
            uint8_t  id        = plpMarker->id;

            if (plpMarker->id == PlpMrkPlpDone)
            {
                HalWdt_Enable(false);
                Debug_Log(cLogSpor, cLogInfo, ("[WDT ] WDT Done\n"));
            }
            if ((plpMarker->id > PlpMrkOnlyResetWDT) && (!gSporMrkDone))
            {
                ofset = (*mrkCnt) * sizeof(PlpMarkerEntry_t);
                Host_HandlePlpMarkerSpiFlush(plpMarker, ofset, FALSE);
                (*mrkCnt)++;
                Debug_Log(cLogPlp, cLogDebug, ("[MRK ] Get marker|%d time|%d QID|%d Cnt|%d\n",id, timeDelta, qId, *mrkCnt));
                if (plpMarker->id == PlpMrkPlpDone) gSporMrkDone = smSporMrkDone = TRUE;
            }
            HALIPCC_UPDT_CQ_RDPTR(gPpIpccCqMgr[qId], sizeof(PlpMarkerInfo_t));
            cnt--;
        }
    }
}
ATTR_ALWAYS_INLINE void Host_HandleFakePlp(void)
{
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    SfDeviceIndex_t            deviceId   = cSfDeviceIndex0;
    PlpMarkerEntry_t           plpMarkerEntry = {0};
    PlpMarkerHeader_t          plpMarkerHeader = {0};
    Error_t          errorSpi = cEcNoError;
    uint32_t         addr;
    uint32_t         checkSum = 0;
    uint16_t         retryCount = 3;
    uint16_t         ofst = 0, cnt = 0;
    // debug dump
    Host_PlpMarkerDump();

    ASSERT((smPlpMrkWriteAddr == SFH_PLPMRK0_BYTE) || (smPlpMrkWriteAddr == SFH_PLPMRK1_BYTE));
    smPlpMrkWriteAddr = (smPlpMrkWriteAddr == SFH_PLPMRK0_BYTE) ? SFH_PLPMRK1_BYTE : SFH_PLPMRK0_BYTE;
    addr              = smPlpMrkWriteAddr;
    errorSpi = HalSflash_EraseSector(deviceId, addr, SFH_PLPMRK0_COUNT, retryCount, pSfDevices);
    Debug_Log(cLogSpor, cLogInfo, ("[MRK ] Fake Plp HalSflash_Erase address=0x%X error=%X\n", addr, errorSpi));
}
static void Host_PlpMarkerDump(void)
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
    } while (TRUE);
    Debug_Log(cLogSpor, cLogInfo, ("[MRK ] Total count=%d\n", cnt));
}

static Error_t Host_FlushPlpExDump(void)
{
    #if (PLP_FAIL_FACTOR)
        SfDeviceIndex_t deviceId = cSfDeviceIndex0;
        SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
        uint32_t addr       = SFH_PLPEXD_BYTE;
        uint32_t srcAddr    = (uint32_t)PLPEXDUMP;
        uint32_t size;
        Error_t  errorSpi   = cEcNoError;

        size     = HW_DDR_PLPEXDUMP_SIZE;
        errorSpi = HalSflash_Program(deviceId, (void*)srcAddr, addr, size, pSfDevices);

        return errorSpi;
    #else
        return 0;
    #endif

}

void Host_HandlePlpExceptionDump(void)
{
    TimerTick_t tick, tickMeas;
    MsgMon_t    msg;
    Error_t     error;
    uint8_t     cpuId;

    tickMeas = HalTimer_ReadGlobalTimerTick();
    // Send IPCC to all cores
    smPlpExceptionDumpBmp = 0;
    MEM_CLR((void*)&msg, sizeof(msg));
    MSG_SET_HEADER(msg, 0, cIpcOpcAllPlpExceptionDump, 0, 0);
    for (cpuId = CPU_FUNC_DATA0_MAIN; cpuId <= CPU_FUNC_EXTRA_MAIN; cpuId++)
    {
        HostProtocol_SendIpcMonMsg(cpuId, (void*)&msg, sizeof(msg));
    }
    D_PRINTF("IPCC|%d.%d\n", HalTimer_GetElapsedTimeUsec(tickMeas));
    //Fill in plp exception dump
    #if (PLP_FAIL_FACTOR)
    DebugDump_PlpExDump();
    #endif
    BEGIN_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
    smPlpExceptionDumpBmp |= BIT(_CPU_FUNC_);
    END_MULTI_CS((uint32_t)cSpinLockPlpExceptionDump);
    D_PRINTF("FILL|%d.%d\n", HalTimer_GetElapsedTimeUsec(tickMeas));
    // Wait all core done
    tick = HalTimer_ReadGlobalTimerTick();
    while (smPlpExceptionDumpBmp != MASK(10))
    {
        if (HalTimer_GetElapsedTimeUsec(tick) > 250)
        {
            D_PRINTF("PlpED timeout|%04x\n", smPlpExceptionDumpBmp);
            break;
        }
    }
    D_PRINTF("DONE|%d.%d\n", HalTimer_GetElapsedTimeUsec(tickMeas));
    // Flush to NOR Flash
    error = Host_FlushPlpExDump();
    D_PRINTF("FLUSH|%d.%d\n", HalTimer_GetElapsedTimeUsec(tickMeas));
    D_PRINTF("Exception Dump Done|%d\n", (uint32_t)error);
}
#endif

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void TrimLatencyMonitor(uint16_t cmdID)
{
    uint64_t TrimLatencyMonitorLatency;
    uint64_t NowTimeStamp;
    uint64_t NowMonTimerms;
    uint64_t PassTime;
    if(HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable)
    {
        //NowGlobalTimeStamp = rCounterTimer.socGlobalCounterCurrentCountLow;
        NowMonTimerms = LatencyMonTimer;
        if(NowMonTimerms>=gTrimStartTimerms[cmdID])
        {
            TrimLatencyMonitorLatency = NowMonTimerms - gTrimStartTimerms[cmdID];
        }
        else
        {
            TrimLatencyMonitorLatency = U64_MAX + NowMonTimerms - gTrimStartTimerms[cmdID];
        }

        if(TrimLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdA+1)*5)
        {
            return;
        }
        else if(TrimLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdB+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter0++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(TrimLastTimeStamp[0]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > TrimLastTimeStamp[0])
                {
                    PassTime = NowTimeStamp-TrimLastTimeStamp[0];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - TrimLastTimeStamp[0] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfDeAllocTrimBucket0)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0<TrimLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(TrimLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = (uint16_t)TrimLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp0         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                            TrimLastTimeStamp[0]                                                    = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(TrimLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = (uint16_t)TrimLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp0         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerDeAllocTrimEnable0)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceDeAllocTrim0 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                              = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp0;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                           = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0;
                        HostLatencyMonitorLog.DebugLogStampUnits                                = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0;
                    }
                }
            }
        }
        else if(TrimLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdC+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter1++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(TrimLastTimeStamp[1]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > TrimLastTimeStamp[1])
                {
                    PassTime = NowTimeStamp-TrimLastTimeStamp[1];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - TrimLastTimeStamp[1] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfDeAllocTrimBucket1)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1<TrimLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(TrimLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = (uint16_t)TrimLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp1         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                            TrimLastTimeStamp[1]                                                    = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(TrimLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = (uint16_t)TrimLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp1         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerDeAllocTrimEnable1)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceDeAllocTrim1 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                              = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp1;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                           = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1;
                        HostLatencyMonitorLog.DebugLogStampUnits                                = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1;
                    }
                }
            }
        }
        else if(TrimLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdD+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter2++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(TrimLastTimeStamp[2]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > TrimLastTimeStamp[2])
                {
                    PassTime = NowTimeStamp-TrimLastTimeStamp[2];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - TrimLastTimeStamp[2] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfDeAllocTrimBucket2)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2<TrimLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(TrimLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = (uint16_t)TrimLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp2         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                            TrimLastTimeStamp[2]                                                    = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(TrimLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = (uint16_t)TrimLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp2         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerDeAllocTrimEnable2)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceDeAllocTrim2 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                              = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp2;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                           = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2;
                        HostLatencyMonitorLog.DebugLogStampUnits                                = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2;
                    }
                }
            }
        }
        else
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter3++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(TrimLastTimeStamp[3]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > TrimLastTimeStamp[3])
                {
                    PassTime = NowTimeStamp-TrimLastTimeStamp[3];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - TrimLastTimeStamp[3] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfDeAllocTrimBucket3)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3<TrimLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(TrimLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = (uint16_t)TrimLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp3         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                            TrimLastTimeStamp[3]                                                    = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(TrimLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = (uint16_t)TrimLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp3         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerDeAllocTrimEnable3)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceDeAllocTrim3 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                              = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp3;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                           = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3;
                        HostLatencyMonitorLog.DebugLogStampUnits                                = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3;
                    }
                }
            }
        }
    }
}

void WriteLatencyMonitor(uint16_t cmdID){
    uint64_t WriteLatencyMonitorLatency;
    uint64_t NowTimeStamp;
    uint64_t NowMonTimerms;
    uint64_t PassTime;
    if(HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable)
    {
        //NowGlobalTimeStamp = rCounterTimer.socGlobalCounterCurrentCountLow;
        NowMonTimerms = LatencyMonTimer;
        if(NowMonTimerms>=gWriteStartTimerms[cmdID])
        {
            WriteLatencyMonitorLatency = NowMonTimerms - gWriteStartTimerms[cmdID];
        }
        else
        {
            WriteLatencyMonitorLatency = U64_MAX + NowMonTimerms - gWriteStartTimerms[cmdID];
        }
        if(WriteLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdA+1)*5)
        {
            return;
        }
        else if(WriteLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdB+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter0++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(WriteLastTimeStamp[0]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > WriteLastTimeStamp[0])
                {
                    PassTime = NowTimeStamp-WriteLastTimeStamp[0];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - WriteLastTimeStamp[0] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket0)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0<WriteLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(WriteLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0 = (uint16_t)WriteLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp0         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                            WriteLastTimeStamp[0]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(WriteLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0 = (uint16_t)WriteLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp0         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable0)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceWrite0 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                        = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp0;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                     = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0;
                        HostLatencyMonitorLog.DebugLogStampUnits                          = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit0;
                    }
                }
            }
        }
        else if(WriteLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdC+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter1++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(WriteLastTimeStamp[1]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > WriteLastTimeStamp[1])
                {
                    PassTime = NowTimeStamp-WriteLastTimeStamp[1];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - WriteLastTimeStamp[1] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket1)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1<WriteLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(WriteLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1 = (uint16_t)WriteLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp1         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                            WriteLastTimeStamp[1]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(WriteLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1 = (uint16_t)WriteLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp1         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable1)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceWrite1 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                        = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp1;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                     = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1;
                        HostLatencyMonitorLog.DebugLogStampUnits                          = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit1;
                    }
                }
            }
        }
        else if(WriteLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdD+1)*5)
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter2++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(WriteLastTimeStamp[2]==0)
                    PassTime = U64_MAX;
                if (NowTimeStamp > WriteLastTimeStamp[2])
                {
                    PassTime = NowTimeStamp-WriteLastTimeStamp[2];
                }else
                    PassTime = 0xFFFFFFFFFFFF - WriteLastTimeStamp[2] + NowTimeStamp;
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket2)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2<WriteLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(WriteLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2 = (uint16_t)WriteLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp2         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                            WriteLastTimeStamp[2]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(WriteLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2 = (uint16_t)WriteLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp2         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable2)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceWrite2 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                        = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp2;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                     = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2;
                        HostLatencyMonitorLog.DebugLogStampUnits                          = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit2;
                    }
                }
            }
        }
        else
        {
            HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter3++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(WriteLastTimeStamp[3]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > WriteLastTimeStamp[3])
                {
                    PassTime = NowTimeStamp-WriteLastTimeStamp[3];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - WriteLastTimeStamp[3] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket3)
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3<WriteLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(WriteLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3 = (uint16_t)WriteLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3 = U16_MAX;
                            }
                            HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp3         = NowTimeStamp;
                            HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                            WriteLastTimeStamp[3]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(WriteLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3 = (uint16_t)WriteLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3 = U16_MAX;
                        }
                        HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp3         = NowTimeStamp;
                        HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable3)
                {
                    if(HostLatencyMonitorLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorLog.DebugSource.DebugCounterTriggerSourceWrite3 = 1;
                        HostLatencyMonitorLog.DebugLogLatencyStamp                        = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp3;
                        HostLatencyMonitorLog.DebugLogMeasuredLatency                     = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3;
                        HostLatencyMonitorLog.DebugLogStampUnits                          = HostLatencyMonitorLog.ActiveStampUnit.ActiveBucketWriteStampUnit3;
                    }
                }
            }
        }
    }
}

void FlushLatencyMonitor(uint16_t cmdID){
    uint64_t FlushLatencyMonitorLatency;
    uint64_t NowTimeStamp;
    uint64_t NowMonTimerms;
    uint64_t PassTime;
    if(HostLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable)
    {
        //NowGlobalTimeStamp = rCounterTimer.socGlobalCounterCurrentCountLow;
        NowMonTimerms = LatencyMonTimer;
        if(NowMonTimerms>=gFlushStartTimerms[cmdID])
        {
            FlushLatencyMonitorLatency = NowMonTimerms - gFlushStartTimerms[cmdID];
        }
        else
        {
            FlushLatencyMonitorLatency = U64_MAX + NowMonTimerms - gFlushStartTimerms[cmdID];
        }
        if(FlushLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdA+1)*5)
        {
            return;
        }
        else if(FlushLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdB+1)*5)
        {
            HostLatencyMonitorFlushLog.ActiveCounter.ActiveBucketFlushCounter0++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(FlushLastTimeStamp[0]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > FlushLastTimeStamp[0])
                {
                    PassTime = NowTimeStamp-FlushLastTimeStamp[0];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - FlushLastTimeStamp[0] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket0)
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0<FlushLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(FlushLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0 = (uint16_t)FlushLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0 = U16_MAX;
                            }
                            HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp0         = NowTimeStamp;
                            HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                            FlushLastTimeStamp[0]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(FlushLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0 = (uint16_t)FlushLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0 = U16_MAX;
                        }
                        HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp0         = NowTimeStamp;
                        HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit0 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable0)
                {
                    if(HostLatencyMonitorFlushLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorFlushLog.DebugSource.DebugCounterTriggerSourceFlush0 = 1;
                        HostLatencyMonitorFlushLog.DebugLogLatencyStamp                        = HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp0;
                        HostLatencyMonitorFlushLog.DebugLogMeasuredLatency                     = HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency0;
                        HostLatencyMonitorFlushLog.DebugLogStampUnits                          = HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit0;
                    }
                }
            }
        }
        else if(FlushLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdC+1)*5)
        {
            HostLatencyMonitorFlushLog.ActiveCounter.ActiveBucketFlushCounter1++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(FlushLastTimeStamp[1]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > FlushLastTimeStamp[1])
                {
                    PassTime = NowTimeStamp-FlushLastTimeStamp[1];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - FlushLastTimeStamp[1] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket1)
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1<FlushLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(FlushLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1 = (uint16_t)FlushLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1 = U16_MAX;
                            }
                            HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp1         = NowTimeStamp;
                            HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                            FlushLastTimeStamp[1]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(FlushLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1 = (uint16_t)FlushLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1 = U16_MAX;
                        }
                        HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp1         = NowTimeStamp;
                        HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit1 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable1)
                {
                    if(HostLatencyMonitorFlushLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorFlushLog.DebugSource.DebugCounterTriggerSourceFlush1 = 1;
                        HostLatencyMonitorFlushLog.DebugLogLatencyStamp                        = HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp1;
                        HostLatencyMonitorFlushLog.DebugLogMeasuredLatency                     = HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency1;
                        HostLatencyMonitorFlushLog.DebugLogStampUnits                          = HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit1;
                    }
                }
            }
        }
        else if(FlushLatencyMonitorLatency<(HostLatencyMonitor.ActiveThresholdD+1)*5)
        {
            HostLatencyMonitorFlushLog.ActiveCounter.ActiveBucketFlushCounter2++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(FlushLastTimeStamp[2]==0)
                    PassTime = U64_MAX;
                if (NowTimeStamp > FlushLastTimeStamp[2])
                {
                    PassTime = NowTimeStamp-FlushLastTimeStamp[2];
                }else
                    PassTime = 0xFFFFFFFFFFFF - FlushLastTimeStamp[2] + NowTimeStamp;
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket2)
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2<FlushLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(FlushLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2 = (uint16_t)FlushLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2 = U16_MAX;
                            }
                            HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp2         = NowTimeStamp;
                            HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                            FlushLastTimeStamp[2]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(FlushLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2 = (uint16_t)FlushLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2 = U16_MAX;
                        }
                        HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp2         = NowTimeStamp;
                        HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit2 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable2)
                {
                    if(HostLatencyMonitorFlushLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorFlushLog.DebugSource.DebugCounterTriggerSourceFlush2 = 1;
                        HostLatencyMonitorFlushLog.DebugLogLatencyStamp                        = HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp2;
                        HostLatencyMonitorFlushLog.DebugLogMeasuredLatency                     = HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency2;
                        HostLatencyMonitorFlushLog.DebugLogStampUnits                          = HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit2;
                    }
                }
            }
        }
        else
        {
            HostLatencyMonitorFlushLog.ActiveCounter.ActiveBucketFlushCounter3++;
            if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMeasured)
            {
                NowTimeStamp = smNvmeTimeStamp.field.time;
                if(FlushLastTimeStamp[3]==0)
                {
                    PassTime = U64_MAX;
                }
                if (NowTimeStamp > FlushLastTimeStamp[3])
                {
                    PassTime = NowTimeStamp-FlushLastTimeStamp[3];
                }else
                {
                    PassTime = 0xFFFFFFFFFFFF - FlushLastTimeStamp[3] + NowTimeStamp;
                }
                if(HostLatencyMonitor.LatencyMonitorStatus.ActiveLatencyMode1 && HostLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket3)
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3<FlushLatencyMonitorLatency)
                    {
                        if(PassTime> HostLatencyMonitor.ActiveLatencyMinimumWindow*100)
                        {
                            if(FlushLatencyMonitorLatency<U16_MAX)
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3 = (uint16_t)FlushLatencyMonitorLatency;
                            }
                            else
                            {
                                HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3 = U16_MAX;
                            }
                            HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp3         = NowTimeStamp;
                            HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                            FlushLastTimeStamp[3]                                             = NowTimeStamp;
                        }
                    }
                }
                else
                {
                    if(HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3 == 0)
                    {
                        NowTimeStamp = smNvmeTimeStamp.field.time;
                        if(FlushLatencyMonitorLatency<U16_MAX)
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3 = (uint16_t)FlushLatencyMonitorLatency;
                        }
                        else
                        {
                            HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3 = U16_MAX;
                        }
                        HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp3         = NowTimeStamp;
                        HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit3 = smNvmeTimeStamp.field.timeStampOrigin;
                    }
                }
                if(HostLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable3)
                {
                    if(HostLatencyMonitorFlushLog.DebugCounterTriggerSource == 0)
                    {
                        HostLatencyMonitorFlushLog.DebugSource.DebugCounterTriggerSourceFlush3 = 1;
                        HostLatencyMonitorFlushLog.DebugLogLatencyStamp                        = HostLatencyMonitorFlushLog.ActiveStamp.ActiveBucketFlushStamp3;
                        HostLatencyMonitorFlushLog.DebugLogMeasuredLatency                     = HostLatencyMonitorFlushLog.ActiveLatency.ActiveBucketFlushLatency3;
                        HostLatencyMonitorFlushLog.DebugLogStampUnits                          = HostLatencyMonitorFlushLog.ActiveStampUnit.ActiveBucketFlushStampUnit3;
                    }
                }
            }
        }
    }
}
void PLP_BackupLatencyMonitorHost(){
    /*SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter0 = HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter0       = HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter1 = HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter1       = HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter2 = HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter2       = HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketDeAllocTrimCounter3 = HostLatencyMonitorLog.ActiveCounter.ActiveBucketDeAllocTrimCounter3;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveCounter.ActiveBucketWriteCounter3       = HostLatencyMonitorLog.ActiveCounter.ActiveBucketWriteCounter3;

    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp0     = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp0           = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp1     = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp1           = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp2     = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp2           = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketDeAllocTrimStamp3     = HostLatencyMonitorLog.ActiveStamp.ActiveBucketDeAllocTrimStamp3;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveStamp.ActiveBucketWriteStamp3           = HostLatencyMonitorLog.ActiveStamp.ActiveBucketWriteStamp3;

    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketStampUnit                         |= HostLatencyMonitorLog.ActiveBucketStampUnit;

    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency0       = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency1       = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency2       = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = HostLatencyMonitorLog.ActiveLatency.ActiveBucketDeAllocTrimLatency3;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatency.ActiveBucketWriteLatency3       = HostLatencyMonitorLog.ActiveLatency.ActiveBucketWriteLatency3;
    if(HostLatencyMonitorLog.DebugCounterTriggerSource && HostLatencyMonitorLog.DebugLogLatencyStamp<SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogLatencyStamp){
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogMeasuredLatency                   = HostLatencyMonitorLog.DebugLogMeasuredLatency;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogLatencyStamp                      = HostLatencyMonitorLog.DebugLogLatencyStamp;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugCounterTriggerSource                 = HostLatencyMonitorLog.DebugCounterTriggerSource;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogStampUnits                        = HostLatencyMonitorLog.DebugLogStampUnits;
    }*/
    MEM_COPY(&SYSINFO->d.LogInfo.d.HostOPCLatencyMonitor, &HostLatencyMonitorLog, sizeof(HostOPCLatencyMon_LOG));
    MEM_COPY(&SYSINFO->d.LogInfo.d.HostOPCLatencyMonitorFlush, &HostLatencyMonitorFlushLog, sizeof(HostOPCLatencyMonFlush_LOG));

}
#endif
