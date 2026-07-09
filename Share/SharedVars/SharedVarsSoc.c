// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
    This computer program contains confidential and proprietary information, and may
    NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
    electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
    into another language without the express written permission from Solid State
    Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================

//=============================================================================
//
/*
//! @file
//! @brief Shared variables declaration
//!
    FILE:   SharedVarsSoc.c

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared variables declaration

    STRUCTURE

*/
//
//=============================================================================

/*_____________________________________________________________________________
     _     _  _______  ______    __    _  ___   __    _  _______
    | | _ | ||   _   ||    _ |  |  |  | ||   | |  |  | ||       |
    | || || ||  |_|  ||   | ||  |   |_| ||   | |   |_| ||    ___|
    |       ||       ||   |_||_ |       ||   | |       ||   | __
    |       ||       ||    __  ||  _    ||   | |  _    ||   ||  |
    |   _   ||   _   ||   |  | || | |   ||   | | | |   ||   |_| |
    |__| |__||__| |__||___|  |_||_|  |__||___| |_|  |__||_______|

    ----------------------------------------------------------------------
    ┬┌┬┐┌─┐┌─┐┬─┐┌┬┐┌─┐┌┐┌┌┬┐
    ││││├─┘│ │├┬┘ │ ├─┤│││ │
    ┴┴ ┴┴  └─┘┴└─ ┴ ┴ ┴┘└┘ ┴
    _________________________________________________________________
    |In this file                                                    |
    |Only Variable Declaration    is ALLOWED                         |
    |Any  Variable Initialization is FORBIDDEN                       |
    |Any  Function coding         is FORBIDDEN                       |
    |For  Function coding,        refer  sharedVarsApi.c             |
    |________________________________________________________________|
_____________________________________________________________________________*/


//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "Ipc.h"
#include "MemIo.h"
#include "MemorySection.h"
#include "KernelUser.h"
#include "HwLimits.h"

#include "SharedVarsSoc.h"
#include "DebugDump.h"
#include "SysInfoTypes.h"
#include "HalDram.h"
#include "TraceLogWindow.h"
#include "TraceLogId.h"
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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//-------- System Resource
//-----------------------------------------------------------------------------
// Cluster Layer
__attribute__((aligned(32)))

// Soc Layer
__attribute__((aligned(32)))
IDS_SOC_SHARED_DATA             uint32_t            smM7MemeryAllocateInitDone;                   ///< Shared IDS memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smR8SidsAllocatorAo;                          ///< Shared IDS memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smM7SidsAllocatorAo;                          ///< Shared IDS memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smR8OtfAllocatorAo;                          ///< Shared IDS memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smM7OtfAllocatorAo;                          ///< Shared IDS memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smR8DdrAllocatorAo;                           ///< Shared DDR memory allocator
IDS_SOC_SHARED_DATA             AllocatorAo_t       smM7DdrAllocatorAo;                           ///< Shared DDR memory allocator
IDS_SOC_SHARED_DATA             InitBootMode_t      smInitBootMode[HW_MAX_CPU_R8_CORES_PER_CLUSTER*HW_MAX_CPU_R8_CLUSTERS+HW_MAX_CPU_M7_CORES];


// IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) uint16_t*       smBuffHashCnt;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) uint32_t        smBuffLaaTable;
#if (VPINFO_ENABLE == TRUE)
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) uint32_t        smBuffVpInfo;
#endif
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) MiniDump_t*     smMiniDumpR8 = (MiniDump_t *)HW_DDR_R8MINIDUMP_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) MiniDump_t*     smMiniDumpM7 = (MiniDump_t *)HW_DDR_M7MINIDUMP_ADDR;

// PLP Exception Dump
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) PlpExDump_t*    smPlpExDumpR8 = (PlpExDump_t *)HW_DDR_R8PLPEXDUMP_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) PlpExDump_t*    smPlpExDumpM7 = (PlpExDump_t *)HW_DDR_M7PLPEXDUMP_ADDR;
#if (LOADER  == DISABLE)
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_PAYLOAD*        smSysInfoR8  = (tSI_PAYLOAD *)HW_DDR_R8SYSINFO_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_PAYLOAD*        smSysInfoM7  = (tSI_PAYLOAD *)HW_DDR_M7SYSINFO_ADDR;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) tSI_RU2BLOCK_TABLE* gRu2BlkTable = (tSI_RU2BLOCK_TABLE*)HW_DDR_R8SLCRMP_ADDR;
#endif

// TraceLog
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) TraceLogWindowSet_t* smpTraceLogWinAddr;
IDS_SOC_SHARED_DATA ATTR_ALIGNED(4) TraceLogWinInfo_t*   smpTraceLogWinInfoAddr;
IDS_SOC_SHARED_DATA            uint32_t            smTrCloseIpcFlag = 0;

// Kernel
__attribute__((aligned(32)))
IDS_SOC_SHARED_DATA            KernelMutex_t       smMutexPrintf;                                 ///< Mutex object for printf synchonization.
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonitor;                                ///< Kernel Event object for monitor
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonData0;                                ///< Kernel Event object for Xfer
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonData1;                              ///< Kernel Event object for engine
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonFtl;                                 ///< Kernel Event object for engine
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonMedia0;                              ///< Kernel Event object for media0
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonMedia1;                              ///< Kernel Event object for media1
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonMedia2;                              ///< Kernel Event object for media2
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonMedia3;                              ///< Kernel Event object for media3
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonAdmin;                               ///< Kernel Event object for admin
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonExtra;                               ///< Kernel Event object for extra
IDS_SOC_SHARED_DATA            KernelEvent_t       smEventMonBuffer;                               ///< Kernel Event object for extra

IDS_SOC_SHARED_DATA            NfInfo_t*           smNfInfo;
IDS_SOC_SHARED_DATA            DbgBuf_t            smDbgBuf;
IDS_SOC_SHARED_DATA            uint32_t            smAdminLogPageStartAddr;
IDS_SOC_SHARED_DATA            uint8_t*            smAdminEomStartAddr;
#if (CHK_FW_TYPE(FW_MAF) || CHK_FW_TYPE(FW_NORMAL))
IDS_SOC_SHARED_DATA            DbgBuf_t            smMstBuf;
#endif

#if (LOADER  == DISABLE)
//-----------------------------------------------------------------------------
//-------- STCM 0 Shared Variables
//-----------------------------------------------------------------------------
// Init Flag
__attribute__((aligned(32)))
IDS_SOC_SHARED_DATA volatile  uint32_t            smFlagInitCache;                            ///< host release cache message index
IDS_SOC_SHARED_DATA           uint32_t            smHostIpccNullFlag;
IDS_SOC_SHARED_DATA           uint32_t            smFwiaInitFlag;
IDS_SOC_SHARED_DATA           uint32_t            smFwiaCqCnt;
IDS_SOC_SHARED_DATA           uint32_t            smMediaInitFlag = 0;
IDS_SOC_SHARED_DATA           uint32_t            smLutInitFlag = 0;
IDS_SOC_SHARED_DATA           uint32_t            smLutFtlInitFlag = 0;
IDS_SOC_SHARED_DATA           uint32_t            smBuffInitFlag = 0;
IDS_SOC_SHARED_DATA           uint32_t            smMediaFctInitInfo = 0;
IDS_SOC_SHARED_DATA           uint32_t            smMDownFwFlag = 0;
#if(NAND_TEMPERATURE_DETECT == TRUE)
IDS_SOC_SHARED_DATA           uint8_t             smNandTemperatureIssueFlag = 0;
#endif
#endif // (LOADER  == DISABLE)
IDS_SOC_SHARED_DATA           uint32_t            smCoreInitBMP[10] = {0};

// Cache
__attribute__((aligned(32)))
IDS_SOC_SHARED_DATA           SsdTableMgr_t       smSSDTable;
IDS_SOC_SHARED_DATA           uint8_t*            smCache;
IDS_SOC_SHARED_DATA           uint8_t*            smRamDrive;
IDS_SOC_SHARED_DATA           uint8_t*            smWBufferStartAddr;
IDS_SOC_SHARED_DATA           uint32_t            smWBufferFastStartAddr;
IDS_SOC_SHARED_DATA           uint8_t*            smR0Buffer;
IDS_SOC_SHARED_DATA           uint8_t*            smR1Buffer;
IDS_SOC_SHARED_DATA           uint8_t*            smFillupBuffer;
// IDS_SOC_SHARED_DATA           uint8_t*            smZeroBuffer512;
// IDS_SOC_SHARED_DATA           uint8_t*            smZeroBuffer512MD8;
// IDS_SOC_SHARED_DATA           uint8_t*            smZeroBuffer4K;
// IDS_SOC_SHARED_DATA           uint8_t*            smZeroBuffer4KMD8;
// IDS_SOC_SHARED_DATA           uint8_t*            smZeroBuffer4KMD64;
IDS_SOC_SHARED_DATA           uint8_t*            smZeroBufAddr[17] = {0};
IDS_SOC_SHARED_DATA           uint8_t*            smParityBuffer;
IDS_SOC_SHARED_DATA           uint8_t*            smOtherBuffer;
IDS_SOC_SHARED_DATA           LedBlinkInfo_t      smLedBlinkInfo;
IDS_SOC_SHARED_DATA           DASInfo_t           smDASInfo;
IDS_SOC_SHARED_DATA           uint32_t            smPowerState = 0;
IDS_SOC_SHARED_DATA           uint8_t             smRaidFlushDoneBmp[4] = {0};
IDS_SOC_SHARED_DATA           uint8_t             smCmdLimit[2] = {0};
DRAM_SOC_SHARED_DATA          uint8_t             smTTDisable;
DRAM_SOC_SHARED_DATA          uint8_t*            smR0XORBuffer;
DRAM_SOC_SHARED_DATA          uint8_t*            smR1XORBuffer;
DRAM_SOC_SHARED_DATA          uint8_t*            smTrimBuffer;
#if CO_SUPPORT_SANITIZE
DRAM_SOC_SHARED_DATA          uint8_t*            smSanitizeBuffer;
#endif

// Debug Dump
IDS_SOC_SHARED_DATA           DebugFeatureInfo_t  smDebugFeature;
IDS_SOC_SHARED_DATA           DebugDumpInfo_t     smDebugDumpInfo;
IDS_SOC_SHARED_DATA           uint32_t            smAdminRecoveryFlag;

IDS_SOC_SHARED_DATA           TimerTick_t         smPorPerf = 0;
IDS_SOC_SHARED_DATA           uint32_t            smXorTrkMedia;
IDS_SOC_SHARED_DATA           uint32_t            smAdminSync = 0;

#if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
IDS_SOC_SHARED_DATA           uint32_t            smDebugLine = 0;
IDS_SOC_SHARED_DATA           uint32_t            smDebugFunc = 0;
IDS_SOC_SHARED_DATA           uint32_t            smDebugCaller = 0;
#endif

#if (RR_HISTORY == TRUE)
DRAM_SOC_SHARED_DATA          uint8_t             *smHistoryIdx;
#endif

#if (MEDIA_ERROR_INJECTION_READ_ENABLE || MEDIA_ERROR_INJECTION_EW_ENABLE)
IDS_SOC_SHARED_DATA           uint32_t            smEJRrCnt = MEDIA_ERROR_INJECTION_RRCNT;
IDS_SOC_SHARED_DATA           uint32_t            smEJFreq = MEDIA_ERROR_INJECTION_FREQ;
#endif
IDS_SOC_SHARED_DATA             uint32_t            smBeSmartBmp = 0;
IDS_SOC_SHARED_DATA             uint32_t            smBeSmartEccDetection = 0;
IDS_SOC_SHARED_DATA             uint32_t            smBeSmartEccCorrection = 0;

#if (LOADER  == DISABLE)
//-----------------------------------------------------------------------------
//-------- STCM 1 Shared Variables
//-----------------------------------------------------------------------------
// IPC Message Queue
__attribute__((aligned(32)))
//IDS_SOC_SHARED_DATA           CirBuf_t            smC1MsgQueue[cC1MsgPoolLast];                 ///< message queue container
//IDS_SOC_SHARED_DATA           Msg_t               smC1MsgEntry[cC1MsgUartPoolLast];             ///< message entry (for wait done ipc)
//IDS_SOC_SHARED_DATA           Msg_t               smMsgMediaTest;

//-----------------------------------------------------------------------------
//-------- IDS Shared Variables
//-----------------------------------------------------------------------------
__attribute__((aligned(32)))
IDS_SOC_SHARED_DATA volatile    uint32_t            smHoldCpuX;
IDS_SOC_SHARED_DATA             uint32_t            smFctActNvmeEnable;
IDS_SOC_SHARED_DATA             uint32_t            smPaaTestBlock;
IDS_SOC_SHARED_DATA             uint32_t            smSchedulingDomainConfiguration;              ///< Used for Set Features command with Feature Identifier D0h
IDS_SOC_SHARED_DATA             uint32_t            smSchedulingDomainAssignment;                 ///< Used for Set Features command with Feature Identifier D1h

IDS_SOC_SHARED_DATA             uint32_t            smPlmtMgr;
IDS_SOC_SHARED_DATA             uint32_t            smNMEraseMgr;
#if (TCG_ENABLE)
IDS_SOC_SHARED_DATA             uint32_t            smTcgUpdate;
#endif
IDS_SOC_SHARED_DATA             uint32_t            smEraseRuInfo;
IDS_SOC_SHARED_DATA             uint64_t            smGcStatistic;
IDS_SOC_SHARED_DATA             uint32_t            smCurMaxEc;
IDS_SOC_SHARED_DATA             uint32_t            smSMBusRstFlag;

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
IDS_SOC_SHARED_DATA             uint64_t            smParityPu;
#endif
IDS_SOC_SHARED_DATA             uint32_t            smTlcBadBlk;
IDS_SOC_SHARED_DATA             uint32_t            smBadBlkCnt;
IDS_SOC_SHARED_DATA             uint32_t            smRaidSlcBuff;
IDS_SOC_SHARED_DATA             uint32_t            smRaidXorXferBuff = DWORD_MASK;

IDS_SOC_SHARED_DATA             uint32_t            smRuPlBM;
IDS_SOC_SHARED_DATA             uint32_t            smRu2SRuTbl;                 ///< Used for
IDS_SOC_SHARED_DATA             uint32_t            smSRu2RuTbl;                 ///< Used for
IDS_SOC_SHARED_DATA             uint32_t            smSruTblBmp;                 ///< Used for

IDS_SOC_SHARED_DATA             uint32_t            smSRuNodeBuff;
IDS_SOC_SHARED_DATA             uint32_t            smRuNode;
IDS_SOC_SHARED_DATA             uint32_t            smPuMgr;
IDS_SOC_SHARED_DATA             uint32_t            smSruVac;
#if (VPINFO_ENABLE == TRUE)
IDS_SOC_SHARED_DATA             uint32_t            smVpInfoNMAddr;
IDS_SOC_SHARED_DATA             uint32_t            smSRUFullPlaneCnt;
IDS_SOC_SHARED_DATA             uint32_t            smCurrEraseVpI;
#endif
IDS_SOC_SHARED_DATA             uint32_t            smFtlNsid = 0;
IDS_SOC_SHARED_DATA             uint32_t            smCurrHeaderBmp;
IDS_SOC_SHARED_DATA             uint32_t            smCurrEraseBmp;
IDS_SOC_SHARED_DATA             uint32_t            smBadDieInfo;
IDS_SOC_SHARED_DATA             uint32_t            smErrorSruThres = 0;
IDS_SOC_SHARED_DATA             uint32_t            smMaxEsn;  //max erase serial number
IDS_SOC_SHARED_DATA             uint32_t            smTrimTag;  //format and Trim command
IDS_SOC_SHARED_DATA    volatile uint32_t            smNvmeCreateCPU[3];
IDS_SOC_SHARED_DATA             uint32_t            smResetWaitMcodCheckCnt;
IDS_SOC_SHARED_DATA             uint32_t            smBufferResetWaitMcod;

IDS_SOC_SHARED_DATA             NvmeTimeStamp_t     smNvmeTimeStamp;                              ///< Used for Set Features command with Feature Identifier D1h
IDS_SOC_SHARED_DATA             uint64_t            smTimeStampMs;
IDS_SOC_SHARED_DATA             SrsVucInfo_t        smSrsVucInfo;
IDS_SOC_SHARED_DATA             uint8_t             smBadBlkInj = 0;
IDS_SOC_SHARED_DATA             uint8_t             smPorReadFail = 0;
IDS_SOC_SHARED_DATA             uint8_t             smPorSetbadBlock = 0;
IDS_SOC_SHARED_DATA             uint8_t             smEomAbort;
IDS_SOC_SHARED_DATA             uint64_t            smHostCapSize = 0;
IDS_SOC_SHARED_DATA             uint64_t            smNandCapSize = 0;
IDS_SOC_SHARED_DATA             uint32_t            smNvmeErrorCode;
#if (SUPPORT_READ_ONLY_MODE)
IDS_SOC_SHARED_DATA             uint64_t            smHostReadOnlyAxiAddr;
IDS_SOC_SHARED_DATA             uint64_t            smBuffReadOnlyAxiAddr;
IDS_SOC_SHARED_DATA             uint32_t            smReadOnly = FALSE;
IDS_SOC_SHARED_DATA             uint32_t            smNmInitGoodRuCnt;
IDS_SOC_SHARED_DATA             uint32_t            smCurrOpGoodRuCnt;
#endif
IDS_SOC_SHARED_DATA             uint32_t            smEmergencyChkDone[3];
IDS_SOC_SHARED_DATA             uint8_t             smIdlePwrDn[10];         // idle power down
IDS_SOC_SHARED_DATA             uint8_t             smIdlePwrDnRdy[10];      // idle power down ready
IDS_SOC_SHARED_DATA    volatile uint8_t             smIdlePwrDnDisable = true;  // disable idle power down
IDS_SOC_SHARED_DATA    volatile uint8_t             smIdleWakeFlag;      // set TRUE to wakup from sleep
IDS_SOC_SHARED_DATA    volatile uint8_t             smIdleIsSleep;       // to check SOC is sleep status

IDS_SOC_SHARED_DATA             NvmeDirectiveMgr_t  smDirectiveMgr;      // smDirectiveMgr;

IDS_SOC_SHARED_DATA    volatile uint32_t            smDebugInfo;

IDS_SOC_SHARED_DATA             uint64_t            LatencyMonReadLastTimeStamp[4] = {0};
#if (PLP_SERVICE_TEST)
IDS_SOC_SHARED_DATA    volatile uint8_t             smNormalSDCplt = FALSE;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSporDoneFlag;
IDS_SOC_SHARED_DATA    volatile PlpSPORInfo_t       smPlpSPORInfo;
IDS_SOC_SHARED_DATA    volatile PlpStateInfo_t      smPlpStateInfo; // might can delete
IDS_SOC_SHARED_DATA    volatile TimerTick_t         smPlpTickPloss;
IDS_SOC_SHARED_DATA    volatile uint16_t            smGcLastBufIdx      = WORD_MASK;
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpSporStage      = BYTE_MASK;
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpSporState      = BYTE_MASK;
IDS_SOC_SHARED_DATA    volatile uint8_t             smBufferRebuildDone = 0;
IDS_SOC_SHARED_DATA    volatile uint8_t             smLutRebuildDone    = 0;
IDS_SOC_SHARED_DATA    volatile uint8_t             smLutSsLogRebuildDone = 0;
IDS_SOC_SHARED_DATA    volatile uint8_t             smFtlRaidGroup[6]; //(MINIRU_STATE_POR ~ MINIRU_STATE_LAST_LOG)
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpCoreStat[10];
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpBeCheck[3];
IDS_SOC_SHARED_DATA    volatile uint16_t            smSporBadBlkBmp       = 0;
IDS_SOC_SHARED_DATA    volatile uint16_t            smPlpExceptionDumpBmp = 0;
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpData0L2PDone     = 0;
IDS_SOC_SHARED_DATA    volatile uint8_t             smPlpData1L2PDone     = 0;
IDS_SOC_SHARED_DATA    volatile uint16_t            smPlpBufFreCnt[3];
IDS_SOC_SHARED_DATA    volatile uint16_t            smPlpLutFreCnt[3];
IDS_SOC_SHARED_DATA    volatile uint16_t            smPlpBufParityCnt[3];
IDS_SOC_SHARED_DATA    volatile uint16_t            smPlpBufRRCnt[3];
IDS_SOC_SHARED_DATA    volatile uint8_t             smShutDownTag         = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smPlpMrkReadAddr      = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smPlpMrkWriteAddr     = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smBuffWaitDone        = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSDNorEraseDone      = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSDNorSlot           = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smMrkNorSlot          = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smPlpInitNorSlot      = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSDNorSN             = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSDFtlRaidReadBMP    = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smPlpInitRecordNorAddr= 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smFwCommitDownLoadPostpone= 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smIssueCapTest        = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smEmergencyCapTest    = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smPlpCapWarning       = 0;
IDS_SOC_SHARED_DATA    volatile uint32_t            smSporMrkDone         = FALSE;

IDS_SOC_SHARED_DATA             uint32_t            smDramC0FtlRootIdxAddr;
IDS_SOC_SHARED_DATA             TemperatureRaw_t    smTempRawData;
IDS_SOC_SHARED_DATA             U16 WCTEMP;
IDS_SOC_SHARED_DATA             U16 CCTEMP;
IDS_SOC_SHARED_DATA    volatile uint32_t            smAdminModeRecoveryRebuild = 0;
IDS_SOC_SHARED_DATA             uint8_t             smIdentifyFpi         = 0;

#if (PLP_SERVICE_LOOP_TEST)
IDS_SOC_SHARED_DATA    volatile uint8_t             smStopFakePlp = FALSE;
#endif
#endif

#if((CHK_FW_TYPE(FW_AGING))&&(_PLP_ == PLP_INT)|| PLP_SERVICE_TEST)
IDS_SOC_SHARED_DATA             uint32_t            smPlpIC = DWORD_MASK; ///< Used for PLP Aging init flow
#endif
#if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
IDS_SOC_SHARED_DATA             uint32_t            smMsfFwUpdate;
#endif

#if(NPD_FEATURE_ENABLE)
IDS_SOC_SHARED_DATA             uint32_t            smNpdStateUpdate;
#endif

#if(NPD_FEATURE_ENABLE)
IDS_SOC_SHARED_DATA             uint32_t            smNpdStateUpdate;
#endif

#if (UNC_TABLE_ENABLE)
IDS_SOC_SHARED_DATA             uint32_t               smUncTblFlag[SUP_NUM_OF_NAMESPACES];
IDS_SOC_SHARED_DATA             FullUncTable_t*        gUncTblInfo;
IDS_SOC_SHARED_DATA             uint32_t               smUnctSyncFlag;
#endif
IDS_SOC_SHARED_DATA             uint8_t               smSaniFlag = FALSE;

//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------
// OTF Variable


// DRAM Variable
__attribute__((aligned(32)))
// DRAM_SOC_SHARED_DATA            TemperatureRaw_t    smTempRawData;
// DRAM_SOC_SHARED_DATA            ThermalInfo_t       smThermalInfo;
DRAM_SOC_SHARED_DATA            U32 overHeatWarnTime;            // WCS SMART Warning  Throttling Time
DRAM_SOC_SHARED_DATA            U32 overHeatCritTime;            // WCS SMART Critical Throttling Time
DRAM_SOC_SHARED_DATA            U32 smDram1bitErrorCnt;
DRAM_SOC_SHARED_DATA            U32 smDram2bitErrorCnt;
DRAM_SOC_SHARED_DATA            U32 smSram1bitErrorCnt;
DRAM_SOC_SHARED_DATA            U32 smSram2bitErrorCnt;
DRAM_SOC_SHARED_DATA            uint8_t* smTeleCtrlBufAddr = NULL;

// DRAM_SOC_SHARED_DATA            U16 WCTEMP;
// DRAM_SOC_SHARED_DATA            U16 CCTEMP;
// DRAM_SOC_SHARED_DATA            U32 gCritPeriodCnt;
// DRAM_SOC_SHARED_DATA            U32 gWarnPeriodCnt;
DRAM_SOC_SHARED_DATA            U32  SmartHostBackupFlag;
DRAM_SOC_SHARED_DATA            U64 ctrlBusyTime[2] = {0};
DRAM_SOC_SHARED_DATA            U64 ctrlBusyTimems  = 0;
DRAM_SOC_SHARED_DATA            U64 pwrOnHrs[2]     = {0};
DRAM_SOC_SHARED_DATA            U32 pwrOnSec = 0;//0-3599
__attribute__((aligned(32)))
DRAM_SOC_SHARED_DATA            NvmeMiAdminReqData_t     smMiAdmin64Byte[4] = {0};
DRAM_SOC_SHARED_DATA            NvmeMiAdminRespData_t    smMiAdminXferBuf = {0};
DRAM_SOC_SHARED_DATA            U32                      smMiMgrAddr = 0;
DRAM_SOC_SHARED_DATA            NvmeMiSubsysHealthDataStruct_t       smMiOutBandSHDS = {0};
DRAM_SOC_SHARED_DATA            NvmeMiCtrlerHealthDataStruct_t       smMiOutBandCHDS[33] = {0}; // NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION
DRAM_SOC_SHARED_DATA            NvmeMiCtrlerHealthStatusChangeFlag_t smMiOutBandCHSCF[33] = {0};
DRAM_SOC_SHARED_DATA            SanitizeMgr_t gSanitizeMgr;
DRAM_SOC_SHARED_DATA            WLLRecordInfo_t    smWllRecordInfo;
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
DRAM_SOC_SHARED_DATA            U8                 PersistenEvent_LinkUp_OneTime;
#endif
__attribute__((aligned(32)))
DRAM_SOC_SHARED_DATA           uint32_t            smDramC0Test0;

DRAM_SOC_SHARED_DATA           uint32_t            smDramC0FtlMsbBmpAddr;
DRAM_SOC_SHARED_DATA           uint64_t            smDramC0FtlFragTblAddr;
DRAM_SOC_SHARED_DATA           uint32_t            smDramC0FtlRootTblAddr;
DRAM_SOC_SHARED_DATA           uint64_t            smDramC0SlcBadBlkAddr;
DRAM_SOC_SHARED_DATA           uint64_t            smDramC2PlpTelemetryAddr = 0;
DRAM_SOC_SHARED_DATA           uint32_t            smLutDramSporInfo;
//DRAM_SOC_SHARED_DATA           uint32_t            smFtlRebuildComp;


DRAM_SOC_SHARED_DATA  volatile uint32_t            smLutInitDone = FALSE;
DRAM_SOC_SHARED_DATA  volatile uint32_t            smBufInitDone = FALSE;

__attribute__((aligned(32)))
DRAM_SOC_SHARED_DATA           FclLibEcuLdpcSchManager_t gLdpcSchManager;
DRAM_SOC_SHARED_DATA           uint32_t            smDramC1Test0;
DRAM_SOC_SHARED_DATA           uint32_t            smNpdRcTblInfo;
DRAM_SOC_SHARED_DATA           uint64_t            smNpdScanReadCnt;
DRAM_SOC_SHARED_DATA           uint32_t            smNpdWeakBlkBmp;
DRAM_SOC_SHARED_DATA           uint32_t            smNpdRbPendingBlkBmp;
DRAM_SOC_SHARED_DATA           uint32_t            smAReadLevelByDie;
DRAM_SOC_SHARED_DATA           uint32_t*           smNandAnalysis = NULL;
#endif

DRAM_SOC_SHARED_DATA           uint32_t            *smMediaWriteBuffAddr = NULL;
DRAM_SOC_SHARED_DATA           uint32_t            *smMediaReadBuffAddr = NULL;

#if (NAND_TEMPERATURE_DETECT == TRUE)
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU201;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU202;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU203;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU204;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU205;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU206;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU207;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU208;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU209;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU210;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU211;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU212;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU213;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU214;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU215;
DRAM_SOC_SHARED_DATA            U32                smSyncNandTemperature2ExtraU216;
#endif

DRAM_SOC_SHARED_DATA            uint32_t           smNvmeIfMgrAddrR8 = 0;
DRAM_SOC_SHARED_DATA            uint32_t           smPerstCheck;
DRAM_SOC_SHARED_DATA            U32                smTcgRdWrLaaDone;

#if CHK_CODE_TYPE(CODE_MAIN)
__attribute__((aligned(16)))
DRAM_SOC_SHARED_DATA tcgOTFBackupInfo_t            smOtfTcgBakData;
#endif
//-----------------------------------------------------------------------------
//  Function prototype definitions:
//-----------------------------------------------------------------------------
#if (LOADER == DISABLE)
DRAM_CODE void SharedVarsSoc_Dump(void)
{
    Debug_Log(cLogShareVarsSoc, cLogInfo, ("SharedVarsSoc_Dump\n"));
    for(uint8_t idx = 0; idx < 10; idx++)
    {
        Debug_Log(cLogShareVarsSoc, cLogInfo, ("smCoreInitBMP[%d] : %08x\n", idx, smCoreInitBMP[idx]));
    }
    #if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
    Debug_Log(cLogShareVarsSoc, cLogInfo, ("Func|0x%x Line|%d caller|0x%x\n", smDebugFunc, smDebugLine, smDebugCaller));
    #endif
}

DRAM_CODE void SharedVarsSoc_SetInitBmp(uint32_t bootMode, uint32_t initStep)
{
    BIT_SET(smCoreInitBMP[_CPU_FUNC_], BIT(initStep));
    if (smpTraceLogWinAddr == NULL)
    {
        Debug_Log(cLogCommon, cLogError, ("TraceLogNotReady initStep|%d", initStep));
        return;
    }
    #if (BOOT_TRACELOG_ENABLE == TRUE)
    TraceLogCoreInitInfo_t tLogInitInfo = {0};
    tLogInitInfo.bootMode = bootMode;
    tLogInitInfo.initStep = initStep;
    tLogInitInfo.operationMode = smSrsVucInfo.operationMode;
    tLogInitInfo.initBmp   = smCoreInitBMP[_CPU_FUNC_];
    #if (CO_SUPPORT_FEATURE_TIMESTAMP == TRUE)
    tLogInitInfo.initTimes = HalTimer_GetElapsedTimeMsec(smTimeStampMs);
    #endif
    TRACELOG_RECORD_INFO(cTrSocInitBmp, &tLogInitInfo, sizeof(TraceLogCoreInitInfo_t));
    #endif
}
#endif

DRAM_SOC_SHARED_DATA           uint8_t             smAgUartSwitch;

#if LOADER == DISABLE
#if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
DRAM_CODE void SharedVarsSoc_DebugTraceCode(uint32_t func, uint32_t line, uint32_t caller)
{
    smDebugLine = line;
    smDebugFunc = func;
    smDebugCaller = caller;
}
#endif
#endif
/* End of File */
