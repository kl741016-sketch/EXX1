#pragma once
// ============================================================================
//
//         Copyright (c) SSSTC Corporation  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and may NOT be reproduced or transmitted, in whole or in part, in any form,
//  or by any means electronic, mechanical, photo-optical, or otherwise, and
//  may NOT be translated into another language without the express written
//  permission from SSTC Corporation.
//
//
//=============================================================================
#if CO_SUPPORT_LOGPAGE_PERSISTENTLOG

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeGetLogPage.h"
#include "SysInfo.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
// Supported Events Bitmap
#define PERS_SUPPORT_SMART                  (0x02)
#define PERS_SUPPORT_FIRMWARE               (0x04)
#define PERS_SUPPORT_TIMESTAMP              (0x08)
#define PERS_SUPPORT_RESET                  (0x10)
#define PERS_SUPPORT_HARDWARE               (0x20)
#define PERS_SUPPORT_NAMESPACE              (0x40)
#define PERS_SUPPORT_FORMAT_STR             (0x80)
#define PERS_SUPPORT_FORMAT_CPL             (0x100)
#define PERS_SUPPORT_SANITIZE_STR           (0x200)
#define PERS_SUPPORT_SANITIZE_CPL           (0x400)
#define PERS_SUPPORT_SET_FETURE             (0x800)
#define PERS_SUPPORT_TELEMETRY              (0x1000)
#define PERS_SUPPORT_THERMAL                (0x2000)
//FX1 Supported Event Types are 1h-Dh.     //PERS_SUPPORT_TELEMETRY|PERS_SUPPORT_SET_FETURE|
#define PERS_SUPPORT_EVENT                  (PERS_SUPPORT_SMART|\
                                             PERS_SUPPORT_FIRMWARE|\
                                             PERS_SUPPORT_TIMESTAMP|\
                                             PERS_SUPPORT_RESET|\
                                             PERS_SUPPORT_HARDWARE|\
                                             PERS_SUPPORT_FORMAT_STR|\
                                             PERS_SUPPORT_FORMAT_CPL|\
                                             PERS_SUPPORT_THERMAL)

#define PEL_REPORTING_CONTEXT_SIZE           SI_PAYLOAD_SIZE_PELS
#define PEL_REPORTING_CONTEXT_HEADER_SIZE    (512)
#define PEL_REPORTING_CONTEXT_MAX_ENTRIES    ((PEL_REPORTING_CONTEXT_SIZE-PEL_REPORTING_CONTEXT_HEADER_SIZE)/sizeof(PersDefaultEvent_t)) // (256k-512)/544 = 480
#define PEL_MAX_ENTRIES                      (SI_PAYLOAD_SIZE_PELS/sizeof(PersDefaultEvent_t)) // 1536K/544 = 2891

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
typedef enum
{
    READ_LOG_DATA,
    ESTABLISH_CONTEXT,
    RELEASE_CONTEXT,
    ESTABLISH_CONTEXT_512B
} GetLogPageAction_t;

typedef enum
{
    EVENT_RSRV = 0,
    SMART = 1,
    FIRMWARE_COMMIT,
    TIME_CHANGE,
    RESET,
    HARDWARE_ERROR,
    NAMESPACE,
    FORMAT_START,
    FORMAT_COMPLETION,
    SANITIZE_START,
    SANITIZE_COMPLETION,
    SET_FEATURE,
    TELEMETRY,
    THERMAL,
    MAX_EVENT_CNT
} PersistEventType_t;

typedef enum
{
    cPCIE_CORR = 0x1,
    cPCIE_UNC_NON_FATAL,
    cPCIE_UNC_FATAL,
    cPCIE_LINK_STS,
    cPCIE_LINK_NOT_ACT,
    cCRITICAL_WARN,
    cENDURANCE_WARN,
    cUNSAFE_SHN,
    cCNT_FATAL,
    cMEDIA_STS
} HardWareErrorType_t;

typedef enum
{
    cPersFwActiveNot = 0,
    cPersFwActive,
    cPersFwActiveFail,
} PersFWActivation_t;

/**
 * @brief Data structure for Persistent Event Log
 */
typedef struct
{
    uint8_t  revision;      //support
    uint16_t eventLength;
} NvmePersEvent_t;

/// Persistent Event Log - Supported Events Bitmap
#pragma pack(1)
typedef struct
{
    union
    {
        U32 all;
        struct
        {
            U8   reserved_00:1;
            U8   smartHealth:1;
            U8   firmwareCommit:1;
            U8   timeStampChange:1;
            U8   powerOnReset:1;
            U8   hardwareError:1;
            U8   changeNamespace:1;
            U8   formatNvmStart:1;
            U8   formatNvmCpl:1;
            U8   santitizeStart:1;
            U8   santitizeCpl:1;
            U8   setFeature:1;
            U8   telemetryLog:1;
            U8   thermal:1;
            U8   reserved_14_15:2;
            U8   reserved_16_23;
            U8   reserved_24_31;
        }a;
    }bitmap;
    union
    {
        U8 all[28];
        struct
        {
            U8   reserved_32_215[23];
            U8   reserved_216_221:6;
            U8   vendorSpecific :1;
            U8   reserved_223:1;
            U8   reserved_224_255[4];
        }b;
    }Vendor;
} SupportEventsBitmap_t;
#pragma pack()
COMPILE_ASSERT(sizeof(SupportEventsBitmap_t) == 32, "Support Events Bitmap size shall be 512 ");

/// Get Log Page - Persistent Event Log (Log Identifier 0Dh)
#pragma pack(1)
typedef struct{
    U8     logID;                        // Shall be 0x0D.
    U8     reserved_03_01[3];
    U32    totalNumEvent;
    U64    totalLogLength;
    U8     logRevision;
    U8     reserved_17;
    U16    logHeaderLength;
    U64    timeStamp;
    U64    powerOnHours[2];
    U64    powerCycleCount;
    U16    pciVendorID;
    U16    pciSubsystemVendorID;
    U8     serialNumber[20];
    U8     modelNumber[40];
    U8     subNQN[256];
    U16    generationNumber;  //NVMe 2.0
    U32    RCA_RCPID    :16;
    U32    RCA_RCPIT    :2;
    U32    RCA_RCE      :1;
    U32    RCA_Reserved :13; 
    U8     reserved_374_479[102];
    SupportEventsBitmap_t    eventBitmap;
} PersEventLogHeader_t;
#pragma pack()
COMPILE_ASSERT(sizeof(PersEventLogHeader_t) == 512, "Persistent Event Log Header size shall be 512 ");

/**
 * @brief Data structure for the persistent event log reporting context
 */
#pragma pack(1)
typedef struct
{
    PersEventLogHeader_t    pelHeader;                                       // 512B
    //PelEntry_t              pelEvents[PEL_REPORTING_CONTEXT_MAX_ENTRIES];    //  16B * ((256k-512)/544) = 16B * 480 = 7680B
    //LinkHeadTail_t          pelEventList;                                    //   8B * 1 
    U8                      pelEvent[SI_PAYLOAD_SIZE_PELS];
} PersEventLogReportingContext_t;
#pragma pack()
//COMPILE_ASSERT(sizeof(PersEventLogReportingContext_t) == 8200, "PersEventLogReportingContext_t size ERROR");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
extern U32 gRstCycleCnt;
extern PersEventLogReportingContext_t *pPelReportingContext;
extern U32 gSmartSnapshotCoreBmap;
#endif
#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
extern U8  gTemperatureWarnFlag;
extern U8  gTemperatureCritFlag;
#endif

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void UpdatePersistentHardwareEvent(uint16_t errEventCode, void* pSdb);

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 0))
extern void InitPersistentEventLogList(void);
//extern Error_t ReadPelReportingContext(void* pLogPage, void* pPelReportingCont, NvmeAdminGetLogPageCommand_t* pCdb);
extern Error_t EstablishPelReportingContext(void* pPelReportingCont);
extern Error_t GetLogPagePersistentEventLog(HostAdminCmdCtx_t* pHostCmd, void* pLogPage, NvmeAdminGetLogPageCommand_t* pCdb, uint64_t transferSize);
extern void PersistentSmartEventHandle(void);
extern void UpdatePersistentSmartEvent(IpcAdminStatusEntry_t* pHcmdMsg);
extern void UpdatePersistentFirmwareEvent(uint8_t fs, uint8_t commitAct, uint32_t errCode);
extern void UpdatePersistentTimestampEvent(uint64_t preTimestamp);
extern void UpdatePersistentResetEvent(uint32_t funId, uint8_t fwActivation);
extern void UpdatePersistentNamespaceEvent(void* pCmd, uint32_t cdw10,uint32_t nsId0);
extern void UpdatePersistentFormatStart(void* pCmd);
extern void UpdatePersistentFormatCompletion(void* pCmd);
extern void UpdatePersistentSanitizeStart(void* pCmd);
extern void UpdatePersistentSanitizeCompletetion(void);
extern void UpdatePersistentTelemetryEvent(uint8_t* pLogPage);
#endif

#if (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
extern void  UpdatePersistentThermalEvent(uint8_t overTemperature, uint8_t threshold);
#endif

#endif

extern uint64_t GetCurTimeStamp(uint8_t time);

