#pragma once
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
    FILE:   SharedVarsSoc.h

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared variables declaration

    STRUCTURE

*/
//
//=============================================================================
#include "DeviceTypes.h"
#include "CirBuf.h"
#include "MemAlloc.h"
#include "HalFwQueueMgr.h"
#include "MessageTypes.h"

#include "CacheInc.h"
#include "HostCmd.h"


#include "FclLibEcu.h"
#include "Temperature.h"
#include "Mcod.h"
#include "HalNvmeMi.h"
#if (PLP_SERVICE_TEST)
#if (_PLP_ != PLP_NONE)
#include "Plp.h"
#endif
#endif
#include "DebugCommon.h"
#include "UncTable.h"
#include "TcgCommon.h"
#include "TcgTbl.h"
//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
//#define NUMBER_OF_HW_IO_CMD                         (512)

#define CHK_INIT_BMP(C, S)              (smCoreInitBMP[C] & BIT(S))

#if (LOADER == ENABLE)
#define SET_INIT_BMP(S)                 BIT_SET(smCoreInitBMP[_CPU_FUNC_], BIT(S));
#else
#define SET_INIT_BMP(S)                 SharedVarsSoc_SetInitBmp(FirmwareConfig_GetFirmwareConfigPtr(FALSE)->bootMode, S)
#endif

#define DEBUG_FUNC_LINE_ENABLE          (DISABLE)
#if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
#define DEBUG_FUNC_LINE()               SharedVarsSoc_DebugTraceCode((U32) __FUNCTION__, (U32)__LINE__, (U32)__builtin_return_address(0))
#endif
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// Cache Manager module variables
typedef struct
{
    uint8_t* pCacheAddr;
} CacheRamdriveMgr_t;

/// Use For Debug
typedef struct{
    uint8_t*  wBuffer;
    uint8_t*  rBuffer;
    uint16_t* eccScanTbl;
} DbgBuf_t;

typedef struct
{
        uint32_t  vendorCmdMode      :3;
        uint32_t  passwordFailCnt    :2;
        uint32_t  operationMode      :3;
        uint32_t  failureFactor      :8;

        uint32_t  skipFwVerChk       :1;   // (fid:E0, action:02)
        uint32_t  fakeTempStart      :1;   // (fid:E0, action:08)
        uint32_t  refresh            :1;   // (fid:E0, action:0B)
        uint32_t  plpCapacitorDiag   :1;   // (fid:E0, action:A0)
        uint32_t  backEndState       :1;
        uint32_t  rootPointer        :2;
        uint32_t  backendBusyCnt     :2;
        uint32_t  rsvd1              :7;

        uint32_t  patrolCycleTime[4];      // (fid:E0, action:06)
        uint32_t  persLogSmartIntTime;     // (fid:E0, action:07)

        uint16_t  availableSpareSize:8;    // (fid:E0, action:04, fc:00)
        uint16_t  hostOrDriveDecide :8;
        uint16_t  badBlockQuanity;         // (fid:E0, action:04, fc:01)

        uint16_t  currSLCbufferMode;       // (fid:E0, action:03)
        S8        temperature;             // (fid:E0, action:09)
} SrsVucInfo_t;

typedef enum
{
    RW_MODE    = 0,
    RO_MODE    = 3,
    ADMIN_MODE = 5
} fwOperationMode_t;

typedef enum
{
    SANITIZE_CMD,
    SANITIZE_TIMER,
} sanitizelogTask_t;


typedef struct
{
    uint32_t    sanitizeProg;            // Byte 1:0
    union
    {
        uint16_t sanitizeStatus;
        struct
        {
            uint16_t sstatus      :3;
            uint16_t number       :5;
            uint16_t gDataErase   :1;
            uint16_t rsvd1        :7;
        };
    };
    union
    {
        uint16_t sanitizeInternal;
        struct
        {
            uint32_t dataAvaliable  : 1;
            uint32_t timerActive    : 1;
            uint32_t timerTrigger   : 1;
            uint32_t time           : 5;
            uint32_t powerCycle     : 2;
            uint32_t cpl2Buf        : 1;
            uint32_t rsvd2          : 5;
        };
    };
    union
    {
        uint32_t sanitizeDW10;
        struct
        {
            uint32_t sanact       :3;
            uint32_t ause         :1;
            uint32_t owpass       :4;
            uint32_t oipbp        :1;
            uint32_t noDeallocate :1;
            uint32_t rsvd31_10    :22;
        };
    };
    uint32_t overwritePattern;
    uint32_t reqId;
    uint64_t transferSize;
}SanitizeMgr_t;

typedef struct
{
     uint32_t BlinkPatternIdx;
     uint32_t BlinkByteIdx;
     uint32_t BlinkCnt;
} LedBlinkInfo_t;

typedef struct
{
    uint32_t count;
    uint32_t time;
    uint32_t stopMon;
    uint32_t CSTSRDY;
    uint32_t isMoning;
} DASInfo_t;
typedef enum
{
    cOFF = 0,
    cON,
    cA,
    cB,
    cC,
    cD,
    cE,
    cF,
    cG,
    cH,
    cI,
    cJ,
    cK,
    cL,
    cM,
    cN,
    cO,
    cRsvd0,
    cRsvd1,
    cRsvd2,
    cRsvd3,
    c50ms,
    c500ms,
    c1000ms,
    c250ms,
} BlinkPattern_t;

/// @brief Stream Directive
#define SUP_NUM_OF_stream             (16)  //(8)
typedef struct
{
    union
    {
        uint32_t enAll;
        struct
        {
            uint32_t Stream:1;
            uint32_t Placement:1;
            uint32_t YAStream:1;
            uint32_t enRsv:29;
        };
    };
} NvmeDirectiveEn_t;
COMPILE_ASSERT(sizeof(NvmeDirectiveEn_t) == 4, "NvmeDirectiveEnable size shall be 4");

typedef struct
{
    uint32_t allocCnt;
    uint32_t openCnt;
    uint16_t idTable[16];
    uint8_t  stream[16];
} StreamInfo_t;

typedef struct
{
    uint8_t  pstream;
    uint8_t  nsid;
    uint16_t dspec;
    uint8_t  attribute;
    uint8_t  rsvd;
} StreamManagement_t;

typedef struct
{
    union
    {
        uint32_t All[528];
        struct
        {
            NvmeDirectiveEn_t  dirEn[SUP_NUM_OF_NAMESPACES]; // 4 * 32
            StreamInfo_t       streamInfo[SUP_NUM_OF_NAMESPACES]; // 40 * 16
            uint32_t           directiveMode:8;
            uint32_t           reserved:24;
            uint32_t           streamBmap;
            StreamManagement_t streamManage[16];
            uint8_t            defaultstream[SUP_NUM_OF_NAMESPACES];
        };
    };
} NvmeDirectiveMgr_t;
COMPILE_ASSERT(sizeof(NvmeDirectiveMgr_t) == 2112, "NvmeDirectiveMgr_t size shall be 1024 byte (OTF size)");

typedef struct
{
    uint8_t  bootMode;
    uint8_t  initStep;
    uint8_t  operationMode;
    uint8_t  rsvd;
    uint32_t initBmp;
    uint32_t initTimes;
    uint32_t rsvdDW;
} TraceLogCoreInitInfo_t;
COMPILE_ASSERT(sizeof(TraceLogCoreInitInfo_t) == 16, "TraceLogCoreInitInfo_t size Error");
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

extern          uint32_t                smM7MemeryAllocateInitDone;         ///< Shared IDS memory allocator
extern          AllocatorAo_t           smR8SidsAllocatorAo;                ///< Shared IDS memory allocator
extern          AllocatorAo_t           smM7SidsAllocatorAo;                ///< Shared IDS memory allocator
extern          AllocatorAo_t           smR8OtfAllocatorAo;                 ///< Shared OTF memory allocator
extern          AllocatorAo_t           smM7OtfAllocatorAo;                ///< Shared OTF memory allocator
extern          AllocatorAo_t           smR8DdrAllocatorAo;                 ///< Shared DDR memory allocator
extern          AllocatorAo_t           smM7DdrAllocatorAo;                 ///< Shared DDR memory allocator

extern          uint32_t                smCoreInitBMP[10];

#if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
extern          uint32_t smDebugLine;
extern          uint32_t smDebugFunc;
extern          uint32_t smDebugCaller;
#endif

typedef enum _InitBmpHost_t
{
    cInitBmpHostPowerOn = 0,    ///< cold boot (power on)
    cInitBmpHostGIC,            ///< 1
    cInitBmpHostKernal,         ///< 2
    cInitBmpHostMonitor,        ///< 3
    cInitBmpHostTimer,          ///< 4
    cInitBmpHostPciePhy,        ///< 5
    cInitBmpHostPortocol,       ///< 6
    cInitBmpHostCache,          ///< 7
    cInitBmpHostPLP,            ///< 8
    cInitBmpHostEccIRQ,         ///< 9
    cInitBmpHostRoInitDone,     ///< 10
    cInitBmpHostSrvLoop,        ///< 11
    cInitBmpHostIoReady,        ///< 12
    cHostReboot,                ///< 13
    CHostFwCommit,              ///< 14
    cInitBmpHostTriDebug,
    cInitBmpHostMax,            ///<
} InitBmpHost_t;
COMPILE_ASSERT(cInitBmpHostMax <= 31, "cInitBmpHostMax ERROR");

typedef enum _InitBmpProtocol_t
{
    cInitBmpProtocolIpccQ = 0,
    cInitBmpProtocolMcod,
    cInitBmpProtocolHwll,
    cInitBmpProtocolContext,
    cInitBmpProtocolLoadStatic,
    cInitBmpProtocolIpccEN,
    cInitBmpProtocolOPCLatencyMon,
    cHostReset,
    cInitBmpProtocolMax,
} InitBmpProtocol_t;
COMPILE_ASSERT(cInitBmpProtocolMax <= 31, "cIntBmpProtocolMax ERROR");

typedef enum _InitBmpData_t
{
    cInitBmpDataPowerOn = 0,    ///< cold boot (power on)
    cInitBmpDataGIC,            ///< 1
    cInitBmpDataKernal,         ///< 2
    cInitBmpDataTimer,          ///< 3
    cInitBmpDataIpc,            ///< 4
    cInitBmpDataTaa,            ///< 5
    cInitBmpDataPLP,            ///< 6
    cInitBmpDataMonitor,        ///< 7
    cInitBmpDataIpccDone,       ///< 8
    cInitBmpDataCache,          ///< 9
    cInitBmpDataFIO,            ///< 10
    cInitBmpDataMCOD,           ///< 11
    cInitBmpDataPAE,            ///< 12
    cInitBmpDataSrvLoop,        ///< 13
    cInitBmpDataMax,            ///<
} InitBmpData_t;
COMPILE_ASSERT(cInitBmpDataMax <= 31, "cInitBmpDataMax ERROR");

typedef enum _InitBmpBuff_t
{
    cInitBmpBuffPowerOn = 0,    ///< cold boot (power on)
    cInitBmpBuffGIC,            ///< 1
    cInitBmpBuffKernal,         ///< 2
    cInitBmpBuffTimer,          ///< 3
    cInitBmpBuffIpc,            ///< 4
    cInitBmpBuffTaa,            ///< 5
    cInitBmpBuffPLP,            ///< 6
    cInitBmpBuffIpccDone,       ///< 7
    cInitBmpBuffXor,            ///< 8
    cInitBmpBuffGlobalVar,      ///< 9
    cInitBmpBuffFIO,            ///< 10
    cInitBmpBuffBufMgr,         ///< 11
    cInitBmpBuffRuMgr,          ///< 12
    cInitBmpBuffPlmctrl,        ///< 13
    cInitBmpBuffP2L,            ///< 14
    cInitBmpBuffGc,             ///< 15
    cInitBmpBuffAcr,            ///< 16
    cInitBmpBuffWarmBoot,       ///< 17
    cInitBmpBuffFtlSpor,        ///< 18
    cInitBmpBuffFtlSporRB,      ///< 19
    cInitBmpBuffSpor1TimeInit,  ///< 20
    cInitBmpBuffOpenRuCHK,      ///< 21
    cInitBmpBuffWLL1TimeInit,   ///< 22
    cInitBmpBuffAging,          ///< 18
    cInitBmpBuffInitDone,       ///< 19
    cInitBmpBuffSrvLoop,        ///< 19
    cInitBmpBuffMax,            ///<
} InitBmpBuff_t;
COMPILE_ASSERT(cInitBmpBuffMax <= 31, "cInitBmpBuffMax ERROR");

typedef enum _InitBmpLut_t
{
    cInitBmpLutPowerOn = 0,    ///< cold boot (power on)
    cInitBmpLutGIC,            ///< 1
    cInitBmpLutKernal,         ///< 2
    cInitBmpLutTimer,          ///< 3
    cInitBmpLutIpc,            ///< 4
    cInitBmpLutTaa,            ///< 5
    cInitBmpLutPLP,            ///< 6
    cInitBmpLutXor,            ///< 7
    cInitBmpLutGlobalVar,      ///< 8
    cInitBmpLutFIO,            ///< 9
    cInitBmpLutDBG,            ///< 10
    cInitBmpLutSysInfo,        ///< 11
    cInitBmpLutMiniSru,        ///< 12
    cInitBmpLutFTL,            ///< 13
    cInitBmpLutGc,             ///< 14
    cInitBmpLutAcr,            ///< 15
    cInitBmpLutSRUVac,         ///< 16
    cInitBmpLutMCOD,           ///< 17
    cInitBmpLutNpd,            ///< 18
    cInitBmpLutAging,          ///< 19
    cInitBmpLutDone,           ///< 20
    cInitBmpLutSrvLoop,        ///< 21
    cInitBmpLutMax,            ///<
} InitBmpLut_t;
COMPILE_ASSERT(cInitBmpLutMax <= 31, "cInitBmpLutMax ERROR");

typedef enum _InitBmpMedia_t
{
    cInitBmpMediaPowerOn = 0,    ///< cold boot (power on)
    cInitBmpMediaGIC,            ///< 1
    cInitBmpMediaKernal,         ///< 2
    cInitBmpMediaTimer,          ///< 3
    cInitBmpMediaSsdMgr,         ///< 4
    cInitBmpMediaFcl,            ///< 5
    cInitBmpMediaIpc,            ///< 6
    cInitBmpMediaFctSoftReset,   ///< 7
    cInitBmpMediaDsmInit,        ///< 8
    cInitBmpMediaDsmInitQueue,   ///< 9
    cInitBmpMediaFclFctInt,      ///< 10
    cInitBmpMediaNfid,           ///< 11
    cInitBmpMediaECU,            ///< 12
    cInitBmpMediaFclLib_Flc,     ///< 13
    cInitBmpMediaFclLib_Bds,     ///< 14
    cInitBmpMediaFclLib_Fct,     ///< 15
    cInitBmpMediaNandPkg_Desc,   ///< 16
    cInitBmpMediaFclFctDone,     ///< 17
    cInitBmpMediaPLP,            ///< 18
    cInitBmpMediaDRR,            ///< 19
    cInitBmpMediaFIO,            ///< 20
    cInitBmpMediaRdRetry,        ///< 21
    cInitBmpMediaXOR,            ///< 22
    cInitBmpMediaNpd,            ///< 23
    CInitBmpMediaSrvLoop,        ///< 24
    cInitBmpMediaMax,            ///<
} InitBmpMedia_t;
COMPILE_ASSERT(cInitBmpMediaMax <= 31, "cInitBmpMediaMax ERROR");

typedef enum _InitBmpAdm_t
{
    cInitBmpAdmPowerOn = 0,    ///< cold boot (power on)
    cInitBmpAdmIpc,            ///< 1
    cInitBmpAdmNvme,           ///< 2
    cInitBmpAdmLbaFormat,      ///< 3
    cInitBmpAdmNvmeWrapper,    ///< 4
    cInitBmpAdmPLP,            ///< 5
    cInitBmpAdmCTX,            ///< 6
    cInitBmpAdmREG,            ///< 7
    cInitBmpAdmIPCC,           ///< 8
    cInitBmpAdmDualPort,       ///< 9
    cInitBmpAdmFWIA,           ///< 10
    cInitBmpAdmCmdAbort,       ///< 11
    cInitBmpAdmNvmeRst,        ///< 12
    cInitBmpAdmPcieInt,        ///< 13
    cInitBmpAdmSrvLoop,        ///< 14
    cInitBmpAdmNsInt,          ///< 15
    cInitBmpAdmMax,            ///<
} InitBmpAdm_t;
COMPILE_ASSERT(cInitBmpAdmMax <= 31, "cInitBmpAdmMax ERROR");

typedef enum _InitBmpExtra_t
{
    cInitBmpExtraPowerOn = 0,    ///< cold boot (power on)
    cInitBmpExtraIpc,            ///< 1
    cInitBmpExtraPLP,            ///< 2
    cInitBmpExtraIPCCDone,       ///< 3
#if (THERMAL_BLOCKING_MODE != TRUE)
    cInitBmpExtraI2C,            ///< 4
#endif
    cInitBmpExtraSystemTimer,    ///< 5
    cInitBmpExtraThermal,        ///< 6
    cInitBmpExtraAes,            ///< 7
    cInitBmpExtraTraceLog,       ///< 8
    cInitBmpExtraSrvLoop,        ///< 9
    cInitBmpExtraMIDone,         ///< 10
    cInitBmpExtraLoadEhsmPie,    ///< 11
    cInitBmpExtraMax,            ///<
} InitBmpExtra_t;
COMPILE_ASSERT(cInitBmpExtraMax <= 31, "cInitBmpExtraMax ERROR");

typedef union
{
    U8  all[FULL_UNC_TBL_SIZE];
    struct
    {
        U32            validTag;
        tUNCTblInfo    uncTbl[SUP_NUM_OF_NAMESPACES]; // 40912
        U8             rsvd[44];
    }d;
} FullUncTable_t;

#if (_CLUSTER_ != 2)
//-----------------------------------------------------------------------------
//-------- STCM 0 Shared Variables
//-----------------------------------------------------------------------------
// Init Flag
extern volatile uint32_t                smFlagInitCache;                    ///< host release cache message index

// Soft Ipc
//extern          Msg_t                   smHcmdMsg[];                        ///< host command message pool
extern          uint32_t                smHostIpccNullFlag;
//extern          Msg_t                   smCacheRelMsg[];                    ///< host release cache message pool
//extern          Msg_t                   smXferDoneMsg[];
extern          uint32_t                smFwiaInitFlag;
extern          uint32_t                smFwiaCqCnt;
extern          uint32_t                smMediaInitFlag;
extern          uint32_t                smLutInitFlag;
extern          uint32_t                smLutFtlInitFlag;
extern          uint32_t                smBuffInitFlag;
extern          uint32_t                smMediaFctInitInfo;
extern          uint32_t                smMDownFwFlag;

// Nvme FWIA
//extern          HalFwQueueMgr_t*        smNvmeFwiaDpSqMgr[];
//extern          HalFwQueueMgr_t*        smNvmeFwiaDpCqMgr[];

// Cache
extern          SsdTableMgr_t           smSSDTable;
extern          uint8_t*                smCache;
extern          uint8_t*                smRamDrive;

extern          uint8_t*                smWBufferStartAddr;
extern          uint32_t                smWBufferFastStartAddr;
extern          uint8_t*                smR0Buffer;
extern          uint8_t*                smR1Buffer;
extern          uint8_t*                smR0XORBuffer;
extern          uint8_t*                smR1XORBuffer;
extern          uint8_t*                smTrimBuffer;
extern          uint8_t*                smFillupBuffer;
// extern          uint8_t*                smZeroBuffer512;
// extern          uint8_t*                smZeroBuffer512MD8;
// extern          uint8_t*                smZeroBuffer4K;
// extern          uint8_t*                smZeroBuffer4KMD8;
// extern          uint8_t*                smZeroBuffer4KMD64;
extern          uint8_t*                smZeroBufAddr[17];
extern          uint8_t*                smParityBuffer;
extern          uint8_t*                smOtherBuffer;
extern          uint8_t                 smRaidFlushDoneBmp[4];
extern          uint8_t                 smCmdLimit[2];
#if CO_SUPPORT_SANITIZE
extern          uint8_t*                smSanitizeBuffer;
#endif

extern          uint32_t                smPaaTestBlock;
extern          uint32_t*               smNandAnalysis;

#if(NAND_TEMPERATURE_DETECT == TRUE)
extern          uint8_t                 smNandTemperatureIssueFlag;
#endif

//-----------------------------------------------------------------------------
//-------- STCM 1 Shared Variables
//-----------------------------------------------------------------------------
#endif
extern          uint32_t                smPlmtMgr;
extern          uint32_t                smNMEraseMgr;
#if (TCG_ENABLE)
extern          uint32_t                smTcgUpdate;
#endif
extern          uint32_t                smEraseRuInfo;
extern          uint64_t                smGcStatistic;
extern          uint32_t                smCurMaxEc;
extern          uint32_t                smSMBusRstFlag;

extern          TimerTick_t             smPorPerf;
extern          uint32_t                smXorTrkMedia;
extern          uint32_t                smAdminSync;

#if (RAID_FEATURE_ENABLE == FEATURE_SUPPORTED) /* OneBinOK */
extern          uint64_t                smParityPu;
#endif
extern          uint32_t                smTlcBadBlk;
extern          uint32_t                smBadBlkCnt;
extern          uint32_t                smRaidSlcBuff;
extern          uint32_t                smRaidXorXferBuff;

extern          uint32_t                smRuPlBM;
extern          uint32_t                smSRu2RuTbl;                 ///< Used for
extern          uint32_t                smRu2SRuTbl;                 ///< Used for
extern          uint32_t                smSruTblBmp;                 ///< Used for

extern          uint32_t                smSRuNodeBuff;
extern          uint32_t                smRuNode;
extern          uint32_t                smPuMgr;
extern          uint32_t                smSruVac;
extern          uint32_t                smFtlNsid;
#if (VPINFO_ENABLE == TRUE)
extern          uint32_t                smVpInfoNMAddr;
extern          uint32_t                smSRUFullPlaneCnt;
extern          uint32_t                smCurrEraseVpI;
#endif
extern          uint32_t                smCurrHeaderBmp;
extern          uint32_t                smCurrEraseBmp;
extern          uint32_t                smBadDieInfo;
extern          uint32_t                smErrorSruThres;
extern          uint32_t                smMaxEsn;
extern          uint32_t                smTrimTag;
extern          volatile uint32_t       smNvmeCreateCPU[3];
extern          uint8_t                 smIdentifyFpi;



//-----------------------------------------------------------------------------
//-------- IDS Shared Variables
//-----------------------------------------------------------------------------
extern volatile uint32_t                smHoldCpuX;
extern          uint32_t                smFctActNvmeEnable;
extern          NfInfo_t*               smNfInfo;
extern          DbgBuf_t                smDbgBuf;
extern          uint32_t                smAdminLogPageStartAddr;
extern          uint8_t*                smAdminEomStartAddr;
extern          uint32_t                smSchedulingDomainConfiguration;
extern          uint32_t                smSchedulingDomainAssignment;
extern          NvmeTimeStamp_t         smNvmeTimeStamp;
extern          uint64_t                smTimeStampMs;
extern          SrsVucInfo_t            smSrsVucInfo;
extern          uint8_t                 smBadBlkInj;
extern          uint8_t                 smPorReadFail;
extern          uint8_t                 smPorSetbadBlock;

extern          uint8_t                 smEomAbort;
extern          uint64_t                smHostCapSize;
extern          uint64_t                smNandCapSize;
extern          uint32_t                smNvmeErrorCode;
#if (SUPPORT_READ_ONLY_MODE)
extern          uint64_t                smHostReadOnlyAxiAddr;
extern          uint64_t                smBuffReadOnlyAxiAddr;
extern          uint32_t                smReadOnly;
extern          uint32_t                smNmInitGoodRuCnt;
extern          uint32_t                smCurrOpGoodRuCnt;
#endif
extern          uint32_t                smEmergencyChkDone[3];
extern          uint8_t                 smIdlePwrDn[10];             // idle power down
extern          uint8_t                 smIdlePwrDnRdy[10];          // idle power down
extern volatile uint8_t                 smIdlePwrDnDisable;      // disable idle power down
extern volatile uint8_t                 smIdleWakeFlag;
extern volatile uint8_t                 smIdleIsSleep;

extern          NvmeDirectiveMgr_t      smDirectiveMgr;          // smDirectiveMgr;
extern          LedBlinkInfo_t          smLedBlinkInfo;
extern          DASInfo_t               smDASInfo;
extern          uint32_t                smPowerState;

extern          uint64_t                LatencyMonReadLastTimeStamp[4];

#if((CHK_FW_TYPE(FW_AGING))&&(_PLP_ == PLP_INT)|| PLP_SERVICE_TEST)
extern          uint32_t                smPlpIC;
#endif

#if ((AGING_MST_UART_ENABLE == TRUE) && CHK_FW_TYPE(FW_AGING))
extern          uint32_t                smMsfFwUpdate;
#endif

extern volatile uint32_t                smDebugInfo;

#if (PLP_SERVICE_TEST)
extern volatile uint8_t                 smNormalSDCplt;
extern volatile uint32_t                smSporDoneFlag;
extern volatile PlpSPORInfo_t           smPlpSPORInfo;
extern volatile PlpStateInfo_t          smPlpStateInfo; // might can delete
extern volatile TimerTick_t             smPlpTickPloss;
extern volatile uint16_t                smGcLastBufIdx;
extern volatile uint8_t                 smPlpSporStage;
extern volatile uint8_t                 smPlpSporState;
extern volatile uint8_t                 smBufferRebuildDone;
extern volatile uint8_t                 smLutRebuildDone;
extern volatile uint8_t                 smLutSsLogRebuildDone;
extern volatile uint8_t                 smFtlRaidGroup[6];
extern volatile uint8_t                 smPlpCoreStat[10];
extern volatile uint8_t                 smPlpBeCheck[3];
extern volatile uint16_t                smSporBadBlkBmp;
extern volatile uint16_t                smPlpExceptionDumpBmp;
extern volatile uint8_t                 smPlpData0L2PDone;
extern volatile uint8_t                 smPlpData1L2PDone;
extern volatile uint16_t                smPlpBufFreCnt[3];
extern volatile uint16_t                smPlpLutFreCnt[3];
extern volatile uint16_t                smPlpBufParityCnt[3];
extern volatile uint16_t                smPlpBufRRCnt[3];
extern volatile uint8_t                 smShutDownTag;
extern volatile uint32_t                smPlpMrkReadAddr;
extern volatile uint32_t                smPlpMrkWriteAddr;
extern volatile uint32_t                smBuffWaitDone;
extern volatile uint32_t                smSDNorEraseDone;
extern volatile uint32_t                smSDNorSlot;
extern volatile uint32_t                smMrkNorSlot;
extern volatile uint32_t                smPlpInitNorSlot;
extern volatile uint32_t                smSDNorSN;
extern volatile uint32_t                smSDFtlRaidReadBMP;
extern volatile uint32_t                smPlpInitRecordNorAddr;
extern volatile uint32_t                smFwCommitDownLoadPostpone;
extern volatile uint32_t                smAdminModeRecoveryRebuild;
extern volatile uint32_t                smIssueCapTest;
extern volatile uint32_t                smEmergencyCapTest;
extern volatile uint32_t                smPlpCapWarning;
extern volatile uint32_t                smSporMrkDone;
extern          uint32_t                smResetWaitMcodCheckCnt;
extern          uint32_t                smBufferResetWaitMcod;

#if (PLP_SERVICE_LOOP_TEST)
extern volatile uint8_t                 smStopFakePlp;
#endif
#endif
extern          uint8_t                 smTTDisable;
extern          uint32_t                smAdminRecoveryFlag;

#if (MEDIA_ERROR_INJECTION_READ_ENABLE || MEDIA_ERROR_INJECTION_EW_ENABLE)
extern          uint32_t                smEJRrCnt;
extern          uint32_t                smEJFreq;
#endif

extern          uint32_t                smBeSmartBmp;
extern          uint32_t                smBeSmartEccDetection;
extern          uint32_t                smBeSmartEccCorrection;

#if (CHK_FW_TYPE(FW_MAF)|| CHK_FW_TYPE(FW_NORMAL))
extern          DbgBuf_t                smMstBuf;
#endif

#if(NPD_FEATURE_ENABLE)
extern          uint32_t                smNpdStateUpdate;
#endif

#if (UNC_TABLE_ENABLE)
extern          uint32_t                smUncTblFlag[SUP_NUM_OF_NAMESPACES];
extern          FullUncTable_t*         gUncTblInfo;
extern          uint32_t                smUnctSyncFlag;
#endif
extern          uint8_t                 smSaniFlag;

//-----------------------------------------------------------------------------
//-------- DRAM Shared Variables
//-----------------------------------------------------------------------------
// OTF Variable


// DRAM Variable
extern          TemperatureRaw_t        smTempRawData;
// extern          ThermalInfo_t           smThermalInfo;
extern          U32 overHeatWarnTime;            // WCS SMART Warning  Throttling Time
extern          U32 overHeatCritTime;            // WCS SMART Critical Throttling Time
extern          U32 smDram1bitErrorCnt;
extern          U32 smDram2bitErrorCnt;
extern          U32 smSram1bitErrorCnt;
extern          U32 smSram2bitErrorCnt;
extern          U16 WCTEMP;
extern          U16 CCTEMP;
extern          U32 gCritPeriodCnt;
extern          U32 gWarnPeriodCnt;
extern          U32 SmartHostBackupFlag;
extern          U64 ctrlBusyTime[2];
extern          U64 ctrlBusyTimems;
extern          U64 pwrOnHrs[2];
extern          U32 pwrOnSec;//0-3599
extern          NvmeMiAdminReqData_t    smMiAdmin64Byte[4];
extern          NvmeMiAdminRespData_t   smMiAdminXferBuf;
extern          U32                     smMiMgrAddr;
extern          NvmeMiSubsysHealthDataStruct_t       smMiOutBandSHDS;
extern          NvmeMiCtrlerHealthDataStruct_t       smMiOutBandCHDS[33]; // NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION
extern          NvmeMiCtrlerHealthStatusChangeFlag_t smMiOutBandCHSCF[33];
extern          SanitizeMgr_t gSanitizeMgr;
extern          WLLRecordInfo_t         smWllRecordInfo;
extern          uint8_t*                smTeleCtrlBufAddr;

#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
extern          U8                      PersistenEvent_LinkUp_OneTime;
#endif

#if(NAND_TEMPERATURE_DETECT == TRUE)
extern          U32                     smSyncNandTemperature2ExtraU201;
extern          U32                     smSyncNandTemperature2ExtraU202;
extern          U32                     smSyncNandTemperature2ExtraU203;
extern          U32                     smSyncNandTemperature2ExtraU204;
extern          U32                     smSyncNandTemperature2ExtraU205;
extern          U32                     smSyncNandTemperature2ExtraU206;
extern          U32                     smSyncNandTemperature2ExtraU207;
extern          U32                     smSyncNandTemperature2ExtraU208;
extern          U32                     smSyncNandTemperature2ExtraU209;
extern          U32                     smSyncNandTemperature2ExtraU210;
extern          U32                     smSyncNandTemperature2ExtraU211;
extern          U32                     smSyncNandTemperature2ExtraU212;
extern          U32                     smSyncNandTemperature2ExtraU213;
extern          U32                     smSyncNandTemperature2ExtraU214;
extern          U32                     smSyncNandTemperature2ExtraU215;
extern          U32                     smSyncNandTemperature2ExtraU216;
#endif

extern          U32                     smTcgRdWrLaaDone;
extern          tcgOTFBackupInfo_t      smOtfTcgBakData;

//-----------------------------------------------------------------------------
//-------- DRAM Cacheable Cluster0 Shared Variables
//-----------------------------------------------------------------------------
#if (LOADER  == DISABLE)
extern          uint32_t                smDramC0Test0;

extern          uint32_t                smDramC0FtlMsbBmpAddr;
extern          uint64_t                smDramC0FtlFragTblAddr;
extern          uint32_t                smDramC0FtlRootTblAddr;
extern          uint32_t                smDramC0FtlRootIdxAddr;
extern          uint64_t                smDramC0SlcBadBlkAddr;
extern          uint64_t                smDramC2PlpTelemetryAddr;
extern          uint32_t                smLutDramSporInfo;
//extern          uint32_t                smFtlRebuildComp;


extern volatile uint32_t                smLutInitDone;
extern volatile uint32_t                smBufInitDone;


#endif
extern          uint8_t                 smAgUartSwitch;
//-----------------------------------------------------------------------------
//-------- DRAM Cacheable Cluster1 Shared Variables
//-----------------------------------------------------------------------------
extern FclLibEcuLdpcSchManager_t        gLdpcSchManager;
#if (LOADER  == DISABLE)
extern          uint32_t                smDramC1Test0;
extern          uint32_t                smNpdRcTblInfo;
extern          uint64_t                smNpdScanReadCnt;
extern          uint32_t                smNpdWeakBlkBmp;
extern          uint32_t                smNpdRbPendingBlkBmp;
extern          uint32_t                smAReadLevelByDie;
#endif

extern          uint32_t                *smMediaWriteBuffAddr;
extern          uint32_t                *smMediaReadBuffAddr;

#if (RR_HISTORY == TRUE)
extern          uint8_t                 *smHistoryIdx;
#endif

extern          uint32_t                smNvmeIfMgrAddrR8;
extern          uint32_t                smPerstCheck;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void SharedVars_OneTimeInit(void);
void SharedVarsSoc_Dump(void);
void SharedVarsSoc_SetInitBmp(uint32_t bootMode, uint32_t initStep);
#if (DEBUG_FUNC_LINE_ENABLE == ENABLE)
void SharedVarsSoc_DebugTraceCode(uint32_t func, uint32_t line, uint32_t caller);
#endif
/* End of File */
