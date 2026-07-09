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
/***********************************************************************************
*
* @file Debug.h
*
* The system debugging API & MACRO.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define    LOG_DEBUG                (1U)
#define    LOG_INFO                 (2U)
#define    LOG_WARNING              (3U)
#define    LOG_ERROR                (4U)
#define    LOG_CLOSE                (5U)

#define    LOG_LEVEL                LOG_DEBUG

#define    PANIC_ASSERT_ENABLE      (FALSE)
#define    DEVELOPEMENT_FW          (FALSE) //Temporary
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
/*                   Category                   , RunTimeEnabled      , CompileTimeLevels                             , HistoryLogLevels                                        , RunTimeLevels*/
#define FOREACH_DEBUG_LEVEL(DebugInformation)   \
    DebugInformation(cLogBcm                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogActivityStatus         , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogAdminVendor            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCache                  , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCacheCollision         , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCore                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCoreFtl                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCoreSkipSlcRec         , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning ) \
    DebugInformation(cLogCoreFtlSkipSlc         , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning ) \
    DebugInformation(cLogCoreFtlRec             , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogCoreMsg                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCoreDone               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogClock                  , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogCommon                 , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogDram                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogErrorLog               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogFiberScheduler         , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogFtl                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogFwImage                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogSGL                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHost                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHostCdb                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHostXfer               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHostEoc                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHostNonRw              , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogHostMsg                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogEngi                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogInternalDataStorage    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMedia                  , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaAddress           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaCmdFlow           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaCriticalError     , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaEcu               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaError             , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaDefect            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaDescPna           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaDone              , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaEnhancements      , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaFlc               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaFtl               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaFtlAlloc          , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlDm             , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlIf             , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlIssueJob       , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlLut            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaBuffer            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlMap            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlMeta           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlUtil           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaFtlWeru           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaHealth            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaLateAllocation    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaMio               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaMoh               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaMsg               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaNandCh            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaPendingAndFlush   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaPkg               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaRetry             , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaSeq               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaState             , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogMediaMldSata           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMediaWeruLog           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMonitor                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogMsgHandler             , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogNvme                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogNvmeMI                 , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogPcie                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogPerformance            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogPowerManager           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogRda                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogRebuild                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogRootStorage            , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo  ) \
    DebugInformation(cLogSata                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogSerialFlash            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogShareMemAlloc          , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogShareMemFree           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogSysLog                 , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogSystem                 , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogSysInfo                , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogDebugDump              , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogTest                   , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogTestCompileTime        , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogNone  ) \
    DebugInformation(cLogTestRunTime            , cLogCheckRunTime    , cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo   ) \
    DebugInformation(cLogTcg                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogAllLevels) \
    DebugInformation(cLogTrim                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogMcod                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogPlp                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogDrr                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogLed                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogDeviceProperty         , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogAux                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogGc                     , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogShareVarsSoc           , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogHostFlush              , cLogCheckCompileTime, cLogError | cLogWarning                       , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogVerify                 , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogRMW                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogXor                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogAging                  , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cScreeningParameter        , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogSpor                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogNpd                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogData                   , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogWorkLoadLog            , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogTraceLog               , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo            , cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo ) \
    DebugInformation(cLogFde                    , cLogCheckCompileTime, cLogError | cLogWarning | cLogInfo | cLogDebug, cLogHistoryError | cLogHistoryWarning | cLogHistoryInfo , cLogError | cLogWarning | cLogInfo )
#define GENERATE_ENUM(Category, ...)        Category,
#define GENERATE_STRING(Category, ...)      #Category,
#define GENERATE_LEVEL(Category, RunTimeEnabled, CompileTimeLevels, HistoryLogLevels, RunTimeLevels)    \
    static const LogLevel_t _##Category##LevelsEnabledAtCompileTime = (CompileTimeLevels);

#define SYSLOG_LEN_PER_LINE                 32  // 32 chars
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/**
 *  Available Log Levels
 */
#define    cLogNone               (0x000)                ///< Logging disabled.

#if LOG_DEBUG >= LOG_LEVEL
    #define    cLogDebug              (0x001)                ///< Info useful to developers for debugging the app, not useful during operations.
#else
    #define    cLogDebug              cLogNone
#endif

#if LOG_INFO >= LOG_LEVEL
    #define    cLogInfo               (0x002)                ///< Normal operational messages - may be harvested for reporting, measuring throughput, etc.
#else
    #define    cLogInfo               cLogNone
#endif

#if LOG_WARNING >= LOG_LEVEL
    #define    cLogWarning            (0x004)                ///< Warning messages - not an error, but indication that an error may occur if action is not taken.
#else
    #define    cLogWarning            cLogNone
#endif

#if LOG_ERROR >= LOG_LEVEL
    #define    cLogError              (0x008)                ///< An error condition occurred.
#else
    #define    cLogError              cLogNone
#endif

#define    cLogAllLevels          (cLogDebug | cLogInfo | cLogWarning | cLogError)            ///< All debug log levels

#define    cLogHistoryDebug       (0x010)                ///< Same as cLogDebug, but for history log.
#define    cLogHistoryInfo        (0x020)                ///< Same as cLogInfo, but for history log.
#define    cLogHistoryWarning     (0x040)                ///< Same as cLogWarning, but for history log.
#define    cLogHistoryError       (0x080)                ///< Same as cLogError, but for history log.

#define    cLogHistoryAllLevels   (cLogHistoryDebug   | cLogHistoryInfo    | cLogHistoryWarning | cLogHistoryError)     ///< All history debug log levels.

#define    cLogHistoryFastPath    (0x100)                ///< for fast path, will use macro _Debug_HistoryLogInline() as default, otherwise will use function _Debug_HistoryLog()
#define    cLogForceErrorLog      (0x200)                ///< Add this to non-error log levels to make them show up in ErrorLog.

#define    cLogHistoryDebugFastPath     (cLogHistoryDebug   | cLogHistoryFastPath)  ///< Same as cLogHistoryDebug, but for critical path
#define    cLogHistoryInfoFastPath      (cLogHistoryInfo    | cLogHistoryFastPath)  ///< Same as cLogHistoryInfo, but for critical path
#define    cLogHistoryWarningFastPath   (cLogHistoryWarning | cLogHistoryFastPath)  ///< Same as cLogHistoryWarning, but for critical path
#define    cLogHistoryErrorFastPath     (cLogHistoryError   | cLogHistoryFastPath)  ///< Same as cLogHistoryError, but for critical path

#define Debug_Log(C, L, M) _##C##_##L##_printf M

#include "Print.h"

/**
 *  This enumerator describes when the log category and level check will be executed.
 */
typedef enum LogCheck_t
{
    cLogCheckCompileTime,   ///< Check log category and level at compile time
    cLogCheckRunTime        ///< Check log category and level at run time
} LogCheck_t;

/**
 *   Log categoty
 */
extern void* stdOut;        ///< Normal message output
extern bool gbDisableCpuTag;

/********************************************************************************
*                                                                               *
*  Debug API Macro Definitions                                                  *
*                                                                               *
********************************************************************************/
#define M_PRINTF(F, args...)                    Debug_Printf_WO_Tag(F, ##args)
#define D_PRINTF(F, args...)                    Debug_Printf_WO_Tag(F, ##args)
#define _DEBUG_PRINTF(msg, args...)             Debug_Printf(msg, ##args)

#define DEBUG_PRINTF_NOLOCK(msg, args...)       Debug_PrintfNolock(msg, ##args);

// #define HALT()                                  Debug_AssertFail("HALT()", __FILE__, __LINE__, (uint32_t)__builtin_return_address(1))
#define HALT()                                  do{}while(1)

#if (!PANIC_ASSERT_ENABLE)
#define ASSERT(condition)                       if (!(condition))                                                                                       \
                                                {                                                                                                       \
                                                    Debug_AssertFail(#condition, __FILE__, __LINE__, (uint32_t)__builtin_return_address(1), false);     \
                                                }
#else
#define ASSERT(condition, C)                    _##C##_ASSERT (condition)
#define _PANIC_ASSERT(condition)                if (!(condition))                                                                                       \
                                                {                                                                                                       \
                                                    Debug_AssertFail(#condition, __FILE__, __LINE__, (uint32_t)__builtin_return_address(1), true);      \
                                                }
#if (DEVELOPEMENT_FW)
#define _DEVELOP_ASSERT(condition)             if (!(condition))                                                                                       \
                                                {                                                                                                       \
                                                    Debug_AssertFail(#condition, __FILE__, __LINE__, (uint32_t)__builtin_return_address(1), false);     \
                                                }
#else
#define _DEVELOP_ASSERT(condition)             do{}while(0)
#endif
#endif

#define TOKENIZATION (0)
#if ((TOKENIZATION != FEATURE_SUPPORTED) || (_CORE_ == CORE_SHARED) || defined(_lint))
#define ASSERT_MESSAGE(condition, message)      do                                                  \
                                                {                                                   \
                                                    if (!(condition))                               \
                                                    {                                               \
                                                        Debug_Log(cLogSystem, cLogError, message);  \
                                                        HALT();                                     \
                                                    }                                               \
                                                } while (false)
#else
#define ASSERT_MESSAGE(condition, message)      do                          \
                                                {                           \
                                                    if (!(condition))       \
                                                    {                       \
                                                        message;            \
                                                        HALT();             \
                                                    }                       \
                                                } while (false)
#endif

#define ASSERT_STACK_CHECK(condition, Y)        if (!(condition))           \
                                                {                           \
                                                    Debug_CheckStackGuardAssertFail(#condition, __FILE__, __LINE__, Y, (uint32_t)__builtin_return_address(1));  \
                                                }


/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Debug module.\n
              - set standard, debug and Error output stream to UART.
              - set all debug option variables.

    @param[in]  pLogAddress         memory to store log, each line can store up to SYSLOG_LEN_PER_LINE chars,
                                    if NULL, then output to UART, otherwise store into memory
    @param[in]  lineNum             number of lines of the pLogAddress

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_OneTimeInit(uint32_t* pLogAddress, uint32_t lineNum);

void Debug_BuffClear(void);

void Debug_BufferOutCtrl(uint8_t enable);

//-----------------------------------------------------------------------------
/**
    @brief  Print formatted output to standard output stream with resource sharing mechanism.

    @param[in] fmtStr   format control string
    @param[in] ...      variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_Printf(Cstr_t fmtStr, ...);
void Debug_Printf_WO_Tag(Cstr_t fmtStr, ...);

//-----------------------------------------------------------------------------
/**
    @brief  Print formatted output to standard output stream with resource sharing mechanism.

    @param[in] fmtStr   format control string
    @param[in] ...      variable arguments, depends on format

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_PrintfNolock(Cstr_t fmtStr, ...);

//-----------------------------------------------------------------------------
/**
    @brief Dump memory data as 8bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU8(uint32_t address, uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 16bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU16(uint32_t address, uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 32bit hexa format.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32(uint32_t address, uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data cross one AU as 32bit hexa format.

    @param[in]  addr                 The begining addr of the au.
    @param[in]  auSize               Au Size
    @param[in]  dumpByteSize         Byte size to dump the Beginning and Ending Bytes of one AU

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32CrossAu(uint32_t addr, uint32_t auSize,uint32_t dumpByteSize);

//-----------------------------------------------------------------------------
/**
    @brief  Dump memory data as 32bit hexa format with bytes per line.

    @param[in]  address         data address
    @param[in]  dumpByteSize    byte size to dump
    @param[in]  bytesPerLine    byte size to dump per line

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpMemU32PerLine(uint32_t address, uint32_t dumpByteSize, uint32_t bytesPerLine);

//-----------------------------------------------------------------------------
/**
    @brief  Dump information.
            Dump information on all CPUs when critical error

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpInformationOnCriticalError(void);

//-----------------------------------------------------------------------------
/**
    @brief  Debug assertion. Assertion, Verify FW code and RO data integrity,
            dump information and then halt a firmware execution.

    @param[in]  assertTest      Assertion test equation string
    @param[in]  fileName        Assertion file name
    @param[in]  line            Assertion line number
    @param[in]  callerAddress   caller's address

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_AssertFail(Cstr_t assertTest, Cstr_t fileName, uint32_t line, uint32_t callerAddress, bool panic);

//-----------------------------------------------------------------------------
/**
    @brief  Dump core information.
            This function dumps information on current CORE, and set completion flag.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_DumpCore(void);

//-----------------------------------------------------------------------------
/**
    @brief Assertion when check stack guard failed and dump information.

    @param[in]    assertTest        assertion test equation string
    @param[in]    fileName          Halted file name
    @param[in]    line              Halted line number
    @param[in]    stackName         stack name
    @param[in]    callerAddress     caller's address

    @return     void
**/
//-----------------------------------------------------------------------------
void Debug_CheckStackGuardAssertFail(Cstr_t assertTest, Cstr_t fileName, uint32_t line, Cstr_t stackName, uint32_t callerAddress);

void Debug_DumpFirmwareVersion(void);
void Debug_DumpAssertInfo(void);

extern uint32_t gStackPointer;
extern uint32_t gReturnAddress;
extern uint32_t gLine;
extern uint8_t  gFileName[32];
