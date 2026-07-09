//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2017 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "FirmwareRevision.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
#include "MemIo.h"
#include "NvmeAdminCommands.h"
#include "NvmeCmds.h"
#include "NvmeGetLogPage.h"
#include "NvmeIdentify.h"
#include "NvmeStatusCodes.h"
#include "NvmeMrq.h"
#include <string.h>
#include <stddef.h>

#include "AdminProcessorIpc.h"
#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "FirmwareConfig.h"

#include "HalSflash.h"
#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "FirmwareImage.h"
#include "HalNvmeCent.h"
#include "HalNvmeDatm.h"
#include "SharedVarsSoc.h"
#include "NvmeSRSVendorCmd.h"
#include "NvmeGetLbaStatus.h"
#include "NvmeAsynchronousEventRequest.h"
#include "NvmeSrsHostIF.h"
#include "LutMain.h"
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
#include "PersistentEventLog.h"
#endif
#include "ErrorInformationLog.h"
#if CO_SUPPORT_SANITIZE
#include "NvmeSanitize.h"
#endif

#include "HostAdminVar.h"
#include "RegPcie.h"
#include "HalPcieDump.h"
#include "Telemetry.h"
#if CO_SUPPORT_DEVICE_SELF_TEST
#include "NvmeDeviceSelfTest.h"
#endif
#include "NvmeFeatures.h"
#include "NvmeMi.h"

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
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
Error_t GetLogPageLatencyMonitor(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMon_LOG* pLogPage, uint64_t xferCnt);
Error_t GetLogPageLatencyMonitorFlush(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMonFlush_LOG* pLogPage, uint64_t xferCnt);

void Core_OPCLatencyMonitorOneTimeInit(void);
#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
DRAM_DATA tOPCLatencyMon_LOG gAdminOPCLatencyMonitorlog = {0};
DRAM_DATA tOPCLatencyMonFlush_LOG gAdminOPCLatencyMonitorFlushlog = {0};
DRAM_DATA TimerTick_t LatencyMonTime = 0;
DRAM_DATA TimerTick_t LatencyMonTime_Remainder = 0;
DRAM_DATA TimerTick_t LatencyMonStartTick = 0;
DRAM_DATA TimerTick_t LatencyMonFlushTime = 0;
DRAM_DATA TimerTick_t LatencyMonFlushTime_Remainder = 0;
DRAM_DATA TimerTick_t LatencyMonFlushStartTick = 0;
#endif

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern AdminLatMonInform_t gLatencyMonitorInform;
#endif

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Update_LatencyMonTimer()
{
    if(gAdminOPCLatencyMonitorlog.LatencyMonitorStatus.LatencyMonitorFeatureEnable && gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold!=0)
    {
        LatencyMonTime = HalTimer_GetElapsedTimeMsec(LatencyMonStartTick);
        if(LatencyMonTime+LatencyMonTime_Remainder>OCP_LATENCY_MONITOR_TIMEOUT)
        {
            gAdminOPCLatencyMonitorlog.ActiveBucketTimer+=(uint16_t)((LatencyMonTime+LatencyMonTime_Remainder)/OCP_LATENCY_MONITOR_TIMEOUT);
            LatencyMonTime_Remainder = LatencyMonTime%OCP_LATENCY_MONITOR_TIMEOUT;
            LatencyMonStartTick = HalTimer_ReadGlobalTimerTick();
            if(gAdminOPCLatencyMonitorlog.ActiveBucketTimer>=gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold*2)
            {
                SendLatencyMonIpcc(LATENCYMON_IDLEPOWERTIMEOUT);
                gAdminOPCLatencyMonitorlog.ActiveBucketTimer = gAdminOPCLatencyMonitorlog.ActiveBucketTimer%gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold;
            }
            else if(gAdminOPCLatencyMonitorlog.ActiveBucketTimer>=gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold)
            {
                SendLatencyMonIpcc(LATENCYMON_TIMEOUT);
                gAdminOPCLatencyMonitorlog.ActiveBucketTimer = gAdminOPCLatencyMonitorlog.ActiveBucketTimer%gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold;
            }
        }
    }

    if(gAdminOPCLatencyMonitorFlushlog.LatencyMonitorStatus.LatencyMonitorFeatureEnable && gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold!=0)
    {
        LatencyMonFlushTime = HalTimer_GetElapsedTimeMsec(LatencyMonFlushStartTick);
        if(LatencyMonFlushTime+LatencyMonFlushTime_Remainder>OCP_LATENCY_MONITOR_TIMEOUT)
        {
            gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer+=(uint16_t)((LatencyMonFlushTime+LatencyMonFlushTime_Remainder)/OCP_LATENCY_MONITOR_TIMEOUT);
            LatencyMonFlushTime_Remainder = LatencyMonFlushTime%OCP_LATENCY_MONITOR_TIMEOUT;
            LatencyMonFlushStartTick = HalTimer_ReadGlobalTimerTick();
            if(gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer>=gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold*2)
            {
                SendLatencyMonIpcc(LATENCYMONFLUSH_IDLEPOWERTIMEOUT);
                gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer = gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer%gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold;
            }
            else if(gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer>=gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold)
            {
                SendLatencyMonIpcc(LATENCYMONFLUSH_TIMEOUT);
                gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer = gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer%gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold;
            }
        }
    }
}
Error_t SendLatencyMonIpcc(uint8_t LatencyMonOption)
{
    MsgLatencyMon2Host pHostMsg = {0};
    MsgLatencyMon2Data pDataMsg = {0};
    uint32_t Ipc_status;
    Error_t result = cEcNoError;
    pDataMsg.opCode           = cMcLatencyMon;
    pHostMsg.opCode           = cIpcOpcLatencyMon;
    pDataMsg.LatencyMonOption = LatencyMonOption;
    pHostMsg.LatencyMonOption = LatencyMonOption;
    pHostMsg.internalOnly     = 1;
    switch(LatencyMonOption)
    {
        case LATENCYMON_SETFEATURE_SETANDCLEARDEBUGLOG:
        case LATENCYMON_SETFEATURE_SET:
            pHostMsg.ActiveThresholdA = pDataMsg.ActiveThresholdA = gAdminOPCLatencyMonitorlog.ActiveThresholdA;
            pHostMsg.ActiveThresholdB = pDataMsg.ActiveThresholdB = gAdminOPCLatencyMonitorlog.ActiveThresholdB;
            pHostMsg.ActiveThresholdC = pDataMsg.ActiveThresholdC = gAdminOPCLatencyMonitorlog.ActiveThresholdC;
            pHostMsg.ActiveThresholdD = pDataMsg.ActiveThresholdD = gAdminOPCLatencyMonitorlog.ActiveThresholdD;
            pHostMsg.ActiveLatencyConfig = pDataMsg.ActiveLatencyConfig = gAdminOPCLatencyMonitorlog.ActiveLatencyConfig;
            pHostMsg.ActiveLatencyMinimumWindow = pDataMsg.ActiveLatencyMinimumWindow  = gAdminOPCLatencyMonitorlog.ActiveLatencyMinimumWindow;
            pHostMsg.DebugLogTriggerEnable = pDataMsg.DebugLogTriggerEnable = gAdminOPCLatencyMonitorlog.DebugLogTriggerEnable;
            pHostMsg.LatencyMonitorFeatureEnable = pDataMsg.LatencyMonitorFeatureEnable = gAdminOPCLatencyMonitorlog.LatencyMonitorStatus.LatencyMonitorFeatureEnable;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError){
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            break;
        case LATENCYMON_SETFEATURE_CLEARDEBUGLOG:
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            break;

        case LATENCYMON_GETLOG:
            Update_LatencyMonTimer();
            gAdminOPCLatencyMonitorlog.ActiveBucketStampUnit                  = 0;
            gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter0 = 0;
            gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter1 = 0;
            gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter2 = 0;
            gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter3 = 0;
            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency0 = 0;
            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency1 = 0;
            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency2 = 0;
            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency3 = 0;
            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp0     = U64_MAX;
            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp1     = U64_MAX;
            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp2     = U64_MAX;
            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp3     = U64_MAX;
            if(gLatencyMonitorInform.Ctx_address == NULL || gLatencyMonitorInform.xferSize == 0)
            {
                return cEcError;
            }
            gLatencyMonitorInform.getlog_core_bmap = BIT(cHpAd_CqLatMonStatus)|BIT(cDa1Ad_CqLatMonStatus)|BIT(cDa0Ad_CqLatMonStatus);
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            break;
        case LATENCYMON_TIMEOUT:
        case LATENCYMON_IDLEPOWERTIMEOUT:
            gLatencyMonitorInform.timeout_core_bmap = BIT(cHpAd_CqLatMonStatus)|BIT(cDa1Ad_CqLatMonStatus)|BIT(cDa0Ad_CqLatMonStatus);
            gAdminOPCLatencyMonitorlog.StaticBucketStampUnit                  = 0;
            gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter0 = 0;
            gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter1 = 0;
            gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter2 = 0;
            gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter3 = 0;
            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency0 = 0;
            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency1 = 0;
            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency2 = 0;
            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency3 = 0;
            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp0     = U64_MAX;
            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp1     = U64_MAX;
            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp2     = U64_MAX;
            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp3     = U64_MAX;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa0_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            result = HostAdmin_SendIpcMessage(cAdDa1_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pDataMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Da1 Error result:%d\n", result));
                return result;
            }
            break;
        case LATENCYMONFLUSH_GETLOG:
            Update_LatencyMonTimer();
            gAdminOPCLatencyMonitorFlushlog.ActiveBucketStampUnit                  = 0;
            if(gLatencyMonitorInform.Ctx_address == NULL || gLatencyMonitorInform.xferSize == 0)
            {
                return cEcError;
            }
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            break;
        case LATENCYMONFLUSH_TIMEOUT:
        case LATENCYMONFLUSH_IDLEPOWERTIMEOUT:
            gAdminOPCLatencyMonitorFlushlog.StaticBucketStampUnit                  = 0;
            result = HostAdmin_SendIpcMessage(cAdHp_SqAdminStatus,  (IpcAdminCmdEntry_t *)&pHostMsg);
            if(result != cEcNoError)
            {
                //Debug_Log(cLogHost, cLogAllLevels, ("LatencyMon Host Error result:%d\n", result));
                return result;
            }
            break;

    }
    return result;
}
void NvmeCmd_LatencyMonitorDoneMsg(void* pHcmdMsg ,uint32_t qid)
{
    uint8_t Option;
    HostOPCLatencyMon_LOG *HostLog;
    DataOPCLatencyMon_LOG *DataLog;
    HostOPCLatencyMonFlush_LOG *HostFlushLog;
    void* pLogPage;
    HostAdminCmdCtx_t* pHostCmd;
    uint64_t    transferSize;
    //Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor Done qid:%d\n",qid));
    /*if(gLatencyMonitorInform.timeout_core_bmap == (BIT(cHpAd_CqLatMonStatus)|BIT(cDa1Ad_CqLatMonStatus))){
        gAdminOPCLatencyMonitorlog.StaticBucketStampUnit = 0;
    }
    if(gLatencyMonitorInform.getlog_core_bmap == (BIT(cHpAd_CqLatMonStatus)|BIT(cDa1Ad_CqLatMonStatus))){
        gAdminOPCLatencyMonitorlog.ActiveBucketStampUnit = 0;
    }*/
    Option = ((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->LatMonOption;
    HostLog = (HostOPCLatencyMon_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
    switch(qid){
        case cHpAd_CqLatMonStatus:
            Option = ((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->LatMonOption;
            switch(Option){
                case LATENCYMON_TIMEOUT:
                    HostLog = (HostOPCLatencyMon_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketDeAllocTrimCounter0     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter0;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketWriteCounter0           = HostLog->ActiveCounter.ActiveBucketWriteCounter0;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketDeAllocTrimCounter1     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter1;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketWriteCounter1           = HostLog->ActiveCounter.ActiveBucketWriteCounter1;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketDeAllocTrimCounter2     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter2;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketWriteCounter2           = HostLog->ActiveCounter.ActiveBucketWriteCounter2;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketDeAllocTrimCounter3     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter3;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketWriteCounter3           = HostLog->ActiveCounter.ActiveBucketWriteCounter3;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketDeAllocTrimStamp0         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp0;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketDeAllocTrimStampUnit0 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketWriteStamp0               = HostLog->ActiveStamp.ActiveBucketWriteStamp0;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketWriteStampUnit0       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit0;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketDeAllocTrimStamp1         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp1;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketDeAllocTrimStampUnit1 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketWriteStamp1               = HostLog->ActiveStamp.ActiveBucketWriteStamp1;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketWriteStampUnit1       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit1;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketDeAllocTrimStamp2         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp2;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketDeAllocTrimStampUnit2 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketWriteStamp2               = HostLog->ActiveStamp.ActiveBucketWriteStamp2;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketWriteStampUnit2       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit2;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketDeAllocTrimStamp3         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp3;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketDeAllocTrimStampUnit3 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3;
                    gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketWriteStamp3               = HostLog->ActiveStamp.ActiveBucketWriteStamp3;
                    gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketWriteStampUnit3       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit3;

                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketDeAllocTrimLatency0 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency0;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketWriteLatency0       = HostLog->ActiveLatency.ActiveBucketWriteLatency0;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketDeAllocTrimLatency1 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency1;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketWriteLatency1       = HostLog->ActiveLatency.ActiveBucketWriteLatency1;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketDeAllocTrimLatency2 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency2;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketWriteLatency2       = HostLog->ActiveLatency.ActiveBucketWriteLatency2;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketDeAllocTrimLatency3 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency3;
                    gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketWriteLatency3       = HostLog->ActiveLatency.ActiveBucketWriteLatency3;
                    if(HostLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (HostLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = HostLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = HostLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = HostLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = HostLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = HostLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.timeout_core_bmap &= ~BIT(qid);
                    break;
                case LATENCYMON_IDLEPOWERTIMEOUT:
                    HostLog = (HostOPCLatencyMon_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    if(HostLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (HostLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = HostLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = HostLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = HostLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = HostLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = HostLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.timeout_core_bmap &= ~BIT(qid);
                    break;
                case LATENCYMON_GETLOG:
                    HostLog = (HostOPCLatencyMon_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketDeAllocTrimCounter0     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter0;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketWriteCounter0           = HostLog->ActiveCounter.ActiveBucketWriteCounter0;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketDeAllocTrimCounter1     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter1;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketWriteCounter1           = HostLog->ActiveCounter.ActiveBucketWriteCounter1;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketDeAllocTrimCounter2     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter2;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketWriteCounter2           = HostLog->ActiveCounter.ActiveBucketWriteCounter2;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketDeAllocTrimCounter3     = HostLog->ActiveCounter.ActiveBucketDeAllocTrimCounter3;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketWriteCounter3           = HostLog->ActiveCounter.ActiveBucketWriteCounter3;

                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketDeAllocTrimStamp0         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp0;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit0;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketWriteStamp0               = HostLog->ActiveStamp.ActiveBucketWriteStamp0;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketWriteStampUnit0       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit0;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketDeAllocTrimStamp1         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp1;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit1;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketWriteStamp1               = HostLog->ActiveStamp.ActiveBucketWriteStamp1;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketWriteStampUnit1       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit1;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketDeAllocTrimStamp2         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp2;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit2;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketWriteStamp2               = HostLog->ActiveStamp.ActiveBucketWriteStamp2 = HostLog->ActiveStamp.ActiveBucketWriteStamp2;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketWriteStampUnit2       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit2;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketDeAllocTrimStamp3         = HostLog->ActiveStamp.ActiveBucketDeAllocTrimStamp3;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3 = HostLog->ActiveStampUnit.ActiveBucketDeAllocTrimStampUnit3;
                    gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketWriteStamp3               = HostLog->ActiveStamp.ActiveBucketWriteStamp3;
                    gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketWriteStampUnit3       = HostLog->ActiveStampUnit.ActiveBucketWriteStampUnit3;

                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketDeAllocTrimLatency0 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency0;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketWriteLatency0       = HostLog->ActiveLatency.ActiveBucketWriteLatency0;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketDeAllocTrimLatency1 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency1;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketWriteLatency1       = HostLog->ActiveLatency.ActiveBucketWriteLatency1;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketDeAllocTrimLatency2 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency2;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketWriteLatency2       = HostLog->ActiveLatency.ActiveBucketWriteLatency2;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketDeAllocTrimLatency3 = HostLog->ActiveLatency.ActiveBucketDeAllocTrimLatency3;
                    gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketWriteLatency3       = HostLog->ActiveLatency.ActiveBucketWriteLatency3;
                    if(HostLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (HostLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = HostLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = HostLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = HostLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = HostLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.getlog_core_bmap &= ~BIT(qid);
                    break;
                case LATENCYMONFLUSH_TIMEOUT:
                    HostFlushLog = (HostOPCLatencyMonFlush_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    gAdminOPCLatencyMonitorFlushlog.StaticCounter.StaticBucketFlushCounter0     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter0;
                    gAdminOPCLatencyMonitorFlushlog.StaticCounter.StaticBucketFlushCounter1     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter1;
                    gAdminOPCLatencyMonitorFlushlog.StaticCounter.StaticBucketFlushCounter2     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter2;
                    gAdminOPCLatencyMonitorFlushlog.StaticCounter.StaticBucketFlushCounter3     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter3;
                    gAdminOPCLatencyMonitorFlushlog.StaticStamp.StaticBucketFlushStamp0         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp0;
                    gAdminOPCLatencyMonitorFlushlog.StaticStampUnit.StaticBucketFlushStampUnit0 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit0;
                    gAdminOPCLatencyMonitorFlushlog.StaticStamp.StaticBucketFlushStamp1         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp1;
                    gAdminOPCLatencyMonitorFlushlog.StaticStampUnit.StaticBucketFlushStampUnit1 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit1;
                    gAdminOPCLatencyMonitorFlushlog.StaticStamp.StaticBucketFlushStamp2         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp2;
                    gAdminOPCLatencyMonitorFlushlog.StaticStampUnit.StaticBucketFlushStampUnit2 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit2;
                    gAdminOPCLatencyMonitorFlushlog.StaticStamp.StaticBucketFlushStamp3         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp3;
                    gAdminOPCLatencyMonitorFlushlog.StaticStampUnit.StaticBucketFlushStampUnit3 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit3;

                    gAdminOPCLatencyMonitorFlushlog.StaticLatency.StaticBucketFlushLatency0 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency0;
                    gAdminOPCLatencyMonitorFlushlog.StaticLatency.StaticBucketFlushLatency1 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency1;
                    gAdminOPCLatencyMonitorFlushlog.StaticLatency.StaticBucketFlushLatency2 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency2;
                    gAdminOPCLatencyMonitorFlushlog.StaticLatency.StaticBucketFlushLatency3 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency3;
                    if(HostFlushLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource ||
                    (HostFlushLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency   = HostFlushLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = HostFlushLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource = HostFlushLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = HostFlushLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits        = HostFlushLog->DebugLogStampUnits;
                    }
                    break;
                case LATENCYMONFLUSH_IDLEPOWERTIMEOUT:
                    HostFlushLog = (HostOPCLatencyMonFlush_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    if(HostFlushLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource ||
                    (HostFlushLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency   = HostFlushLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = HostFlushLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource = HostFlushLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = HostFlushLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits        = HostFlushLog->DebugLogStampUnits;
                    }
                    break;
                case LATENCYMONFLUSH_GETLOG:
                    HostFlushLog = (HostOPCLatencyMonFlush_LOG *)(((IpcHostOPCLatencyMon_MSG*)pHcmdMsg)->HostLatMonLog);
                    gAdminOPCLatencyMonitorFlushlog.ActiveCounter.ActiveBucketFlushCounter0     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter0;
                    gAdminOPCLatencyMonitorFlushlog.ActiveCounter.ActiveBucketFlushCounter1     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter1;
                    gAdminOPCLatencyMonitorFlushlog.ActiveCounter.ActiveBucketFlushCounter2     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter2;
                    gAdminOPCLatencyMonitorFlushlog.ActiveCounter.ActiveBucketFlushCounter3     = HostFlushLog->ActiveCounter.ActiveBucketFlushCounter3;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStamp.ActiveBucketFlushStamp0         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp0;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStampUnit.ActiveBucketFlushStampUnit0 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit0;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStamp.ActiveBucketFlushStamp1         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp1;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStampUnit.ActiveBucketFlushStampUnit1 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit1;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStamp.ActiveBucketFlushStamp2         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp2;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStampUnit.ActiveBucketFlushStampUnit2 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit2;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStamp.ActiveBucketFlushStamp3         = HostFlushLog->ActiveStamp.ActiveBucketFlushStamp3;
                    gAdminOPCLatencyMonitorFlushlog.ActiveStampUnit.ActiveBucketFlushStampUnit3 = HostFlushLog->ActiveStampUnit.ActiveBucketFlushStampUnit3;


                    gAdminOPCLatencyMonitorFlushlog.ActiveLatency.ActiveBucketFlushLatency0 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency0;
                    gAdminOPCLatencyMonitorFlushlog.ActiveLatency.ActiveBucketFlushLatency1 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency1;
                    gAdminOPCLatencyMonitorFlushlog.ActiveLatency.ActiveBucketFlushLatency2 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency2;
                    gAdminOPCLatencyMonitorFlushlog.ActiveLatency.ActiveBucketFlushLatency3 = HostFlushLog->ActiveLatency.ActiveBucketFlushLatency3;

                    if(HostFlushLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource ||
                    (HostFlushLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp))){
                        gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency   = HostFlushLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource = HostFlushLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = HostFlushLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits        = HostFlushLog->DebugLogStampUnits;
                    }
                    break;
                default:
                    //Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor Option error qid:%d Option:%d\n",qid,Option));
                    break;
            }
            break;
        case cDa0Ad_CqLatMonStatus:
        case cDa1Ad_CqLatMonStatus:
            Option = ((IpcDataOPCLatencyMon_MSG*)pHcmdMsg)->LatMonOption;
            DataLog = &(((IpcDataOPCLatencyMon_MSG*)pHcmdMsg)->DataLatMonLog);
            switch(Option){
                case LATENCYMON_TIMEOUT:
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter0     += DataLog->ActiveCounter.ActiveBucketReadCounter0;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter1     += DataLog->ActiveCounter.ActiveBucketReadCounter1;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter2     += DataLog->ActiveCounter.ActiveBucketReadCounter2;
                    gAdminOPCLatencyMonitorlog.StaticCounter.StaticBucketReadCounter3     += DataLog->ActiveCounter.ActiveBucketReadCounter3;
                    if(gAdminOPCLatencyMonitorlog.LatencyMonitorStatus.ActiveLatencyMode1)
                    {
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency0>gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency0) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency0 == gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency0 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp0 < gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp0))
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency0     = DataLog->ActiveLatency.ActiveBucketReadLatency0;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp0         = DataLog->ActiveStamp.ActiveBucketReadStamp0;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit0 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit0;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency1>gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency1) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency1 == gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency1 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp1 < gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp1))
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency1     = DataLog->ActiveLatency.ActiveBucketReadLatency1;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp1         = DataLog->ActiveStamp.ActiveBucketReadStamp1;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit1 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit1;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency2>gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency2) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency2 == gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency2 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp2 < gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp2))
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency2     = DataLog->ActiveLatency.ActiveBucketReadLatency2;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp2         = DataLog->ActiveStamp.ActiveBucketReadStamp2;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit2 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit2;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency3>gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency3) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency3 == gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency3 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp3 < gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp3))
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency3     = DataLog->ActiveLatency.ActiveBucketReadLatency3;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp3         = DataLog->ActiveStamp.ActiveBucketReadStamp3;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit3 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit3;
                        }
                    }else
                    {
                        if(gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp0 > DataLog->ActiveStamp.ActiveBucketReadStamp0)
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency0     = DataLog->ActiveLatency.ActiveBucketReadLatency0;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp0         = DataLog->ActiveStamp.ActiveBucketReadStamp0;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit0 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit0;
                        }
                        if(gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp1 > DataLog->ActiveStamp.ActiveBucketReadStamp1)
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency1     = DataLog->ActiveLatency.ActiveBucketReadLatency1;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp1         = DataLog->ActiveStamp.ActiveBucketReadStamp1;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit1 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit1;
                        }
                        if(gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp2 > DataLog->ActiveStamp.ActiveBucketReadStamp2)
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency2     = DataLog->ActiveLatency.ActiveBucketReadLatency2;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp2         = DataLog->ActiveStamp.ActiveBucketReadStamp2;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit2 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit2;
                        }
                        if(gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp3 > DataLog->ActiveStamp.ActiveBucketReadStamp3)
                        {
                            gAdminOPCLatencyMonitorlog.StaticLatency.StaticBucketReadLatency3     = DataLog->ActiveLatency.ActiveBucketReadLatency3;
                            gAdminOPCLatencyMonitorlog.StaticStamp.StaticBucketReadStamp3         = DataLog->ActiveStamp.ActiveBucketReadStamp3;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit3 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit3;
                        }
                    }
                    if(DataLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (DataLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp)))
                    {
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = DataLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = DataLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = DataLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = DataLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.timeout_core_bmap &= ~BIT(qid);
                    break;
                case LATENCYMON_IDLEPOWERTIMEOUT:
                    if(DataLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (DataLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp)))
                    {
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = DataLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = DataLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = DataLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = DataLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.timeout_core_bmap &= ~BIT(qid);
                    break;
                case LATENCYMON_GETLOG:
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter0     += DataLog->ActiveCounter.ActiveBucketReadCounter0;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter1     += DataLog->ActiveCounter.ActiveBucketReadCounter1;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter2     += DataLog->ActiveCounter.ActiveBucketReadCounter2;
                    gAdminOPCLatencyMonitorlog.ActiveCounter.ActiveBucketReadCounter3     += DataLog->ActiveCounter.ActiveBucketReadCounter3;

                    if(gAdminOPCLatencyMonitorlog.LatencyMonitorStatus.ActiveLatencyMode1)
                    {
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency0>gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency0) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency0 == gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency0 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp0 < gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp0))
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency0     = DataLog->ActiveLatency.ActiveBucketReadLatency0;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp0         = DataLog->ActiveStamp.ActiveBucketReadStamp0;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit0 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit0;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency1>gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency1) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency1 == gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency1 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp1 < gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp1))
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency1     = DataLog->ActiveLatency.ActiveBucketReadLatency1;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp1         = DataLog->ActiveStamp.ActiveBucketReadStamp1;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit1 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit1;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency2>gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency2) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency2 == gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency2 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp2 < gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp2))
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency2     = DataLog->ActiveLatency.ActiveBucketReadLatency2;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp2         = DataLog->ActiveStamp.ActiveBucketReadStamp2;
                            gAdminOPCLatencyMonitorlog.StaticStampUnit.StaticBucketReadStampUnit2 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit2;
                        }
                        if((DataLog->ActiveLatency.ActiveBucketReadLatency3>gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency3) ||
                        (DataLog->ActiveLatency.ActiveBucketReadLatency3 == gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency3 &&
                        DataLog->ActiveStamp.ActiveBucketReadStamp3 < gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp3))
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency3     = DataLog->ActiveLatency.ActiveBucketReadLatency3;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp3         = DataLog->ActiveStamp.ActiveBucketReadStamp3;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit3 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit3;
                        }


                    }else
                    {
                        if(gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp0 > DataLog->ActiveStamp.ActiveBucketReadStamp0)
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency0     = DataLog->ActiveLatency.ActiveBucketReadLatency0;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp0         = DataLog->ActiveStamp.ActiveBucketReadStamp0;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit0 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit0;
                        }
                        if(gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp1 > DataLog->ActiveStamp.ActiveBucketReadStamp1)
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency1     = DataLog->ActiveLatency.ActiveBucketReadLatency1;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp1         = DataLog->ActiveStamp.ActiveBucketReadStamp1;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit1 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit1;
                        }
                        if(gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp2 > DataLog->ActiveStamp.ActiveBucketReadStamp2)
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency2     = DataLog->ActiveLatency.ActiveBucketReadLatency2;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp2         = DataLog->ActiveStamp.ActiveBucketReadStamp2;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit2 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit2;
                        }
                        if(gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp3 > DataLog->ActiveStamp.ActiveBucketReadStamp3)
                        {
                            gAdminOPCLatencyMonitorlog.ActiveLatency.ActiveBucketReadLatency3     = DataLog->ActiveLatency.ActiveBucketReadLatency3;
                            gAdminOPCLatencyMonitorlog.ActiveStamp.ActiveBucketReadStamp3         = DataLog->ActiveStamp.ActiveBucketReadStamp3;
                            gAdminOPCLatencyMonitorlog.ActiveStampUnit.ActiveBucketReadStampUnit3 = DataLog->ActiveStampUnit.ActiveBucketReadStampUnit3;
                        }
                    }

                    if(DataLog->DebugCounterTriggerSource && (!gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource ||
                    (DataLog->DebugLogLatencyStamp<gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp)))
                    {
                        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = DataLog->DebugLogMeasuredLatency;
                        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = DataLog->DebugCounterTriggerSource;
                        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = DataLog->DebugLogLatencyStamp;
                        gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = DataLog->DebugLogStampUnits;
                    }
                    gLatencyMonitorInform.getlog_core_bmap &= ~BIT(qid);
                    break;
                default:
                    //Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor Option error qid:%d Option:%d\n",qid,Option));
                    break;
            }
            break;
        default:
            //Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor qid error , qid:%d\n",qid));
            break;
    }
    if(Option == LATENCYMON_GETLOG && gLatencyMonitorInform.getlog_core_bmap == 0){
        pHostCmd = (HostAdminCmdCtx_t*) gLatencyMonitorInform.Ctx_address;
        pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
        transferSize = (uint64_t)gLatencyMonitorInform.xferSize;
        MEM_COPY(pLogPage, &gAdminOPCLatencyMonitorlog+gLatencyMonitorInform.logPageOffset,sizeof(tOPCLatencyMon_LOG)-gLatencyMonitorInform.logPageOffset);
        HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
        pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
        ADMIN_OVERLAP_DONE();
        gLatencyMonitorInform.Ctx_address = NULL;
        gLatencyMonitorInform.xferSize = 0;
        gLatencyMonitorInform.logPageOffset = 0;
        Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor Done\n"));
    }else if(Option == LATENCYMONFLUSH_GETLOG)
    {
        pHostCmd = (HostAdminCmdCtx_t*) gLatencyMonitorInform.Ctx_address;
        pLogPage  = (void*)gAdminCmdResMgr.pAdminXferBuff;
        transferSize = (uint64_t)gLatencyMonitorInform.xferSize;
        MEM_COPY(pLogPage, &gAdminOPCLatencyMonitorFlushlog+gLatencyMonitorInform.logPageOffset,sizeof(tOPCLatencyMonFlush_LOG)-gLatencyMonitorInform.logPageOffset);
        HostProtocol_TransferAdminData(pHostCmd, pLogPage, (uint32_t)transferSize, cNoAutoFreeBuffer, NULL);
        pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
        ADMIN_OVERLAP_DONE();
        gLatencyMonitorInform.Ctx_address = NULL;
        gLatencyMonitorInform.xferSize = 0;
        gLatencyMonitorInform.logPageOffset = 0;
        Debug_Log(cLogCommon, cLogInfo,("[GTLG] Latency Monitor (Flush) Done\n"));
    }
}
#endif

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Core_OPCLatencyMonitorOneTimeInit()
{
    if(!SYSINFO->d.LogInfo.d.AfterFirtBoot)
    {
        //feature
        gAdminOPCLatencyMonitorlog.LatencyMonitorFeatureStatus = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LatencyMonitorFeatureStatus = 0x07;
        gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketTimerThreshold = defaultFeatureValue.OPCLatencyMonitor.ActiveBucketTimerThreshold;
        gAdminOPCLatencyMonitorlog.ActiveThresholdA = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdA = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdA;
        gAdminOPCLatencyMonitorlog.ActiveThresholdB = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdB = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdB;
        gAdminOPCLatencyMonitorlog.ActiveThresholdC = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdC = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdC;
        gAdminOPCLatencyMonitorlog.ActiveThresholdD = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdD = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdD;
        gAdminOPCLatencyMonitorlog.ActiveLatencyConfig = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyConfig = defaultFeatureValue.OPCLatencyMonitor.ActiveLatencyConfig;
        gAdminOPCLatencyMonitorlog.ActiveLatencyMinimumWindow = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyMinimumWindow = defaultFeatureValue.OPCLatencyMonitor.ActiveLatencyMinimumWindow;
        gAdminOPCLatencyMonitorlog.DebugLogTriggerEnable = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogTriggerEnable = defaultFeatureValue.OPCLatencyMonitor.DebugLogTriggerEnable;
        gAdminOPCLatencyMonitorlog.LogPageVersion = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LogPageVersion = 0x1;
        gAdminOPCLatencyMonitorlog.LogPageGUID[0] = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LogPageGUID[0] = 0x9C6C84D08CC07A92;
        gAdminOPCLatencyMonitorlog.LogPageGUID[1] = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LogPageGUID[1] = 0x85D45E58D4E64370;
        SYSINFO->d.NVMeData.d.Feature.ActiveBucketTimerThreshold = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketTimerThreshold;
        SYSINFO->d.NVMeData.d.Feature.ActiveThresholdA = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdA;
        SYSINFO->d.NVMeData.d.Feature.ActiveThresholdB = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdB;
        SYSINFO->d.NVMeData.d.Feature.ActiveThresholdC = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdC;
        SYSINFO->d.NVMeData.d.Feature.ActiveThresholdD = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdD;
        SYSINFO->d.NVMeData.d.Feature.ActiveLatencyConfig = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyConfig;
        SYSINFO->d.NVMeData.d.Feature.ActiveLatencyMinimumWindow = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyMinimumWindow;
        SYSINFO->d.NVMeData.d.Feature.DebugLogTriggerEnable = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogTriggerEnable;
        SYSINFO->d.NVMeData.d.Feature.LatencyMonitorFeatureEnable = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable;
        //log
        memset(gAdminOPCLatencyMonitorlog.ActiveBucketStamp,U8_MAX,sizeof(uint64_t)*12);
        memset(gAdminOPCLatencyMonitorlog.StaticBucketStamp,U8_MAX,sizeof(uint64_t)*12);
        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp = U64_MAX;

        //Flush feature
        gAdminOPCLatencyMonitorFlushlog.LatencyMonitorFeatureStatus = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.LatencyMonitorFeatureStatus = 0x07;
        gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveBucketTimerThreshold = defaultFeatureValue.OPCLatencyMonitor.ActiveBucketTimerThreshold;
        gAdminOPCLatencyMonitorFlushlog.ActiveThresholdA = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdA = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdA;
        gAdminOPCLatencyMonitorFlushlog.ActiveThresholdB = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdB = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdB;
        gAdminOPCLatencyMonitorFlushlog.ActiveThresholdC = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdC = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdC;
        gAdminOPCLatencyMonitorFlushlog.ActiveThresholdD = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdD = defaultFeatureValue.OPCLatencyMonitor.ActiveThresholdD;
        gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket0 = defaultFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket0;
        gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket1 = defaultFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket1;
        gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket2 = defaultFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket2;
        gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket3 = defaultFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket3;
        gAdminOPCLatencyMonitorFlushlog.ActiveLatencyMinimumWindow = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveLatencyMinimumWindow = defaultFeatureValue.OPCLatencyMonitor.ActiveLatencyMinimumWindow;
        gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable0 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable0 = defaultFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable0;
        gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable1 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable1 = defaultFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable1;
        gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable2 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable2 = defaultFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable2;
        gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable3 = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable3 = defaultFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable3;
        gAdminOPCLatencyMonitorFlushlog.LogPageVersion = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.LogPageVersion = 0x1;
        gAdminOPCLatencyMonitorFlushlog.LogPageGUID[0] = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.LogPageGUID[0] = 0x9C6C84D08CC07A92;
        gAdminOPCLatencyMonitorFlushlog.LogPageGUID[1] = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.LogPageGUID[1] = 0x85D45E58D4E64370;

        memset(&gAdminOPCLatencyMonitorFlushlog.ActiveBucketStamp[8],U8_MAX,sizeof(uint64_t)*4);
        memset(&gAdminOPCLatencyMonitorFlushlog.StaticBucketStamp[8],U8_MAX,sizeof(uint64_t)*4);
        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp = U64_MAX;
    }
    else
    {
        MEM_COPY(&gAdminOPCLatencyMonitorlog,&SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor,sizeof(tOPCLatencyMon_LOG)); //?
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugCounterTriggerSource = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogStampUnits        = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogMeasuredLatency   = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogLatencyStamp      = U64_MAX;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketStampUnit     = 0;

        MEM_COPY(&gAdminOPCLatencyMonitorFlushlog,&SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush,sizeof(tOPCLatencyMonFlush_LOG)); //?
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugCounterTriggerSource = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogStampUnits        = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogMeasuredLatency   = 0;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugLogLatencyStamp      = U64_MAX;
        SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveBucketStampUnit     = 0;
    }
}
#endif


#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
Error_t GetLogPageLatencyMonitor(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMon_LOG* pLogPage, uint64_t xferCnt)
{
    Error_t result = cEcNoError;
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
    {
        result = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
    }
    else
    {
        if (pHostCmd->miFlag)
        {
            gMiAdminXferType = pHostCmd->miXferType;
            gMiAdminInfo[gMiAdminXferType].miBufIndex   = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
            pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
        }
        else
            pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageCommand_t*, NvmeCmd_GetAdminCmdPointer());

        gLatencyMonitorInform.Ctx_address   = pHostCmd;
        gLatencyMonitorInform.xferSize      = (uint64_t)xferCnt;
        gLatencyMonitorInform.logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
        if((result = SendLatencyMonIpcc(LATENCYMON_GETLOG)) == cEcNoError)
            ADMIN_OVERLAP_REQ();
    }
    return result;

}
Error_t GetLogPageLatencyMonitorFlush(HostAdminCmdCtx_t* pHostCmd, tOPCLatencyMonFlush_LOG* pLogPage, uint64_t xferCnt)
{
    Error_t result = cEcNoError;
    NvmeAdminGetLogPageCommand_t* pNvmeAdminCmd;
    if (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION)
    {
        result = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
    }
    else
    {
        if (pHostCmd->miFlag)
        {
            pNvmeAdminCmd = (NvmeAdminGetLogPageCommand_t *)&smMiAdmin64Byte[gMiAdminInfo[gMiAdminXferType].miBufIndex];
        }
        else
        {
            pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminGetLogPageCommand_t*, NvmeCmd_GetAdminCmdPointer());
        }
        gLatencyMonitorInform.Ctx_address   = pHostCmd;
        gLatencyMonitorInform.xferSize      = (uint64_t)xferCnt;
        gLatencyMonitorInform.logPageOffset = ((uint64_t)pNvmeAdminCmd->LPOU << 32) + (uint64_t)pNvmeAdminCmd->LPOL;
        if((result = SendLatencyMonIpcc(LATENCYMONFLUSH_GETLOG)) == cEcNoError)
            ADMIN_OVERLAP_REQ();
    }
    return result;

}
#endif
