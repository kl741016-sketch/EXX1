//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeAdminInc.h"
#include "NvmeAdminCommands.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
extern uint8_t* gEomSaveBuf;

#define EOM_Revision 0x01
#define EOM_DEBUG    FALSE
#define OCP_LATENCY_MONITOR_TIMEOUT         300000 //300000ms timeout, base on spec
#define AvaiSpareThreshold                  10
#define SMART_ADD_MASK                      0xFFFFFFFFFFFF
/// @brief Get Log Page Command Dword 10 - Log Page Identifiers (LID)
typedef enum
{
    cLidSupportedLogPages        = 0x00,
    cLidErrorInformation         = 0x01,
    cLidSmartHealthInformation   = 0x02,
    cLidFirmwareSlotInformation  = 0x03,
    cLidChangeNamespaceList      = 0x04,
    cLidCmdSupportedAndEffects   = 0x05,
    cLidDeviceSelfTest           = 0x06,
    cLidTelemetryHostInit        = 0x07,
    cLidTelemetryControllerInit  = 0x08,
    cLidPersistentLog            = 0x0D,
    cLidLbaStatusInfromation     = 0x0E,
    cLidFeatureSupportAndEffects = 0x12,
    cLidMiCmdSupportedAndEffects = 0x13,

    cLidPcieEyeScan              = 0x19,
	///< IO Command Set Specific
    cLidReservationNotification  = 0x80,
    cLidSanitizeStatus           = 0x81,
    ///< Vendor specific
    cLidOPCLatencyMonitor        = 0xC3,

    cLidSmartAdd                 = 0xCA,
    cLidLUT                      = 0xD0,
    cLidPuGeometry               = 0xD1,
    //cLidPlpUnrecoverUserDataList = 0xD2,
    //cLidPerformanceMonitorEvent  = 0xD4,
    ///OPC
    cLidOPCLatencyMonitorFlush   = 0xD5,
    cLastSupportedLid,
} GetLogPageCmdDword10LogPageIdentifiers_t;


typedef enum
{
    Read_LOG = 0,            // Read Log Data
    Start_Mea_And_Read,      // Start Measurement and Read Log Data
    Abort_Mea_And_Clear,     // Abort Measurement and Clear Log
}EOM_Action_t;

//EOM In Progress (EOMIP)
typedef enum
{
    No_Mea = 0,                  // No measuremen
    progress_Mea,                // A measurement is in progress.
    completed_Mea,               // A measurement has completed
}EOM_Prog_t;

typedef enum
{
    Smart_Add_2Buffer = 0,
    Smart_Add_2Data0,
    Smart_Add_2Data1,
    Smart_Add_2Host,
    Smart_Add_Done,
    Smart_Add_Count,
}Smart_Add_t;

typedef enum
{
    cItemProgramFailCnt = 0,
    cItemEraseFailCnt,
    cItemWearLevelingCnt,
    cItemE2eErrDetectCnt,
    cItemCrcErrCnt,
    cItemNandBytesWritten,
    cItemHostBytesWritten,
    cItemReallocatedSectorCnt,
    cItemUncerrSectorCnt,
    cItemNandEccDetectCnt,
    cItemNandEccCorrectionCnt,
    cItemBadBlkFailRate,
    cItemGcCnt,
    cItemDramUeccDetectCnt,
    cItemSramUeccDetectCnt,
    cItemRaidRecoveryFailCnt,
    cItemInflightCmd,
    cItemInternalE2eDectCnt,
    cItemPcieCorrErrCnt,
    cItemDieFailCnt,
    cItemWearLevelingExecCnt,
    cItemReadDisturbCnt,
    cItemDataRetentionCnt,
    cItemTotalCnt
}SmartAddSsstcItem_t;

/// @brief NVMe Admin Get Log Page - SMART / Health Information (Log Identifier 02h)
typedef struct
{
                                                    /// indicates critical warnings for the state of the controller (bytes[00])
    uint32_t criticalWarningSpareSpace:1;           ///< available spare space has fallen below the threshold (bits[00])
    uint32_t criticalWarningTemperature:1;          ///< temperature has exceeded a critical threshold (bits[01])
    uint32_t criticalWarningMediaInternalError:1;   ///< device reliability degraded due to media related errors or internal error (bits[02])
    uint32_t criticalWarningReadOnlyMode:1;         ///< media has been placed in read only mode (bits[03])
    uint32_t criticalWarningVolatileFail:1;         ///< volatile memory backup device has failed (bits[04])
    uint32_t reserved:3;                            ///< Reserved (bits[07:05])
    uint32_t temperature:16;                        ///< Contains the temperature of the overall device (bytes[2:1])
    uint32_t availableSpare:8;                      ///< Contains normalized percentage of the remaining spare capacity available with (bytes[3])

    uint8_t  availableSpareThreshold;               ///< When the Available Spare falls below the threshold indicated in this field  (bytes[4])
    uint8_t  percentageUsed;                        ///< Contains a vendor specific estimate of the percentage of device life used (bytes[5])
    uint8_t  reserved6[26];                         ///<  Reserved (bytes[31:6])

    uint64_t dataUnitsRead[2];                      ///<  Contains the number of 512 byte data units the host has read from the controller (bytes[47:32])

    uint64_t dataUnitsWritten[2];                   ///< the number of 512 byte data units the host has written to the controller (bytes[63:48])
    uint64_t hostReadCommands[2];                   ///< the number of read commands completed by the controller (bytes[79:64])
    uint64_t hostWriteCommands[2];                  ///< the number of write commands completed by the controller (bytes[95:80])
    uint64_t controllerBusyTime[2];                 ///< the amount of time the controller is busy with I/O commands (bytes[111:96])
    uint64_t powerCycles[2];                        ///< the number of power cycles (bytes[127:112])
    uint64_t powerOnHours[2];                       ///< the number of power-on hours (bytes[143:128])
    uint64_t unsafeShutdowns[2];                    ///< the number of unsafe shutdowns (bytes[159:144])
    uint64_t mediaErrors[2];                        ///< the number of occurrences where controller detected unrecovered data integrity error (bytes[175:160])
    uint64_t numberofErrorInformationLogEntries[2]; ///< the number of Error Information log entries over life of controller (bytes[191:176])
    uint32_t warningCompositeTemperatureTime;       ///< the mount of time in minutes Composite Temperature is greater then WCTEMP
    uint32_t criticalCompositeTemperatureTime;      ///< the mount of time in minutes Composite Temperature is greater then CCTEMP
    uint16_t temperatureSensor1;                    ///< the temperature with sensor 1
    uint16_t temperatureSensor2;                    ///< the temperature with sensor 2
    uint16_t temperatureSensor3;                    ///< the temperature with sensor 3
    uint16_t temperatureSensor4;                    ///< the temperature with sensor 4
    uint16_t temperatureSensor5;                    ///< the temperature with sensor 5
    uint16_t temperatureSensor6;                    ///< the temperature with sensor 6
    uint16_t temperatureSensor7;                    ///< the temperature with sensor 7
    uint16_t temperatureSensor8;                    ///< the temperature with sensor 8
    uint8_t  reserved7[296];                        ///< Reserved (bytes[511:216])
} LogPageSmartHealthInfoEntry_t;
COMPILE_ASSERT(sizeof(LogPageSmartHealthInfoEntry_t) == 512, " Smart/Health Information Log Entry size shall be 512");

/// @brief NVMe Admin Get Log Page - Firmware Slot Information (Log Identifier 03h)
typedef struct
{
                                     /// Active Firmware Info (AFI): Specifies information about the active firmware revision (bytes[00])
    uint8_t  AFI_SLOT_ACTIVE:3;      ///< the firmware slot that contains the actively running firmware revision (bits[2:0])
    uint8_t  reserved3:1;            ///< Reserved (bits[3])
    uint8_t  AFI_SLOT_ACTIVE_NEXT:3; ///< the firmware slot that is going to be activated at the next controller reset (bits[6:4])
    uint8_t  reserved7:1;            ///< Reserved (bits[7])

    uint8_t  reserved1[7];           ///< Reserved (bytes[07:01])
    uint8_t  FRS[7][8];              ///< Firmware Revision for Slot 1 to 7
    uint8_t  reserved64[448];        ///< Reserved (bytes[511:64])

} LogPageFirmwareSlotInfoEntry_t;
COMPILE_ASSERT(sizeof(LogPageFirmwareSlotInfoEntry_t) == 512, " Firmware Slot Information Log Entry size shall be 512");

/// @brief NVMe Admin Get Log Page - Change Namespace List (Log Identifier 04h)
typedef struct
{
    uint32_t Entry[NVME_NUM_OF_NAMESPACES];
} LogPageChangeNspcListEntry_t;
COMPILE_ASSERT(sizeof(LogPageChangeNspcListEntry_t) == 128, " Firmware Slot Information Log Entry size shall be 128");

/// @brief NVMe Admin Get Log Page - NVM Command Set Specific Log Page Identifiers - Reservation Notification (Log Identifier 80h)
typedef struct
{
    uint8_t   LogPageCount[8];                     ///< Reserved (bytes[07:00])
    uint8_t   ReservationNotificationLogPageType;  /// Reservation Notification Log Page Type: indicates Reservation Notification type (bytes[08])
    uint8_t   NumberofAvailableLogPages;            ///< Firmware Revision for Slot 1 (bytes[09])
    uint8_t   reserved10[2];                    ///< Reserved (bytes[11:10])
    uint32_t  NamespaceID;                      ///< Firmware Revision for Slot 3 (bytes[15:12])
    uint8_t   reserved12[48];                   ///< Reserved (bytes[63:16])

} LogPageRsvNotificationInfoEntry_t;
COMPILE_ASSERT(sizeof(LogPageRsvNotificationInfoEntry_t) == 64, " Reservation Notification Information Log Entry size shall be 64");

/// @brief NVMe Admin Get Log Page - Vendor Specific Log Page Identifiers - LUT (Log Identifier D0h)
typedef struct
{
    uint32_t RUID:16 ;                          ///< RUID (bit [15:00])
    uint32_t PUID:14 ;                          ///< PUID (bit [29:16])
    uint32_t Status:2 ;                         ///< LUT Status (bit [31:30])
}LutEntry_t;
COMPILE_ASSERT(sizeof(LutEntry_t) == 4, " LUT Entry Format size shall be 4");

typedef struct
{
    LutEntry_t LutEntry[4096];
}LogPageLutEntry_t;
COMPILE_ASSERT(sizeof(LogPageLutEntry_t) == 16*KBYTE, " LUT Entry Format size shall be 16*KBYTE");

typedef struct
{
    uint16_t  PUI;                  ///< Parallel Unit (bytes[01:00])
    uint8_t   reserved2[10];        ///< Reserved (bytes[11:2])
    uint8_t   PUCS;                 ///< Number of channels (bytes[12])
    uint8_t   CIO;                  ///< Channel Identifiers Offset(bytes[13])
    uint8_t   reserved14[2];        ///< Reserved (bytes[15:14])
    uint16_t   CI;                  ///< Channel Identifiers (bytes[17:16])
}ParallelUnitStateDescriptor_t;
COMPILE_ASSERT(sizeof(ParallelUnitStateDescriptor_t) == 18, " ParallelUnitStateDescriptor_t size shall be 18");

/// @brief NVMe Admin Get Log Page - PU Geometry (Log Identifier D1h)
typedef struct
{
    uint16_t  NPU;                                  ///< (bytes[01:00])
    uint16_t  CCHANS;                               ///< (bytes[03:02])
    uint8_t   reserved4[11];                        ///< Reserved (bytes[14:4])
    uint8_t   SPUSD;                                ///< (bytes[15])
    ParallelUnitStateDescriptor_t   PUSD[128];     ///< Parallel Unit State Descriptor 0(bytes[33:16])
}LogPagePU_t;
COMPILE_ASSERT(sizeof(LogPagePU_t) == 2320, " LogPagePU_t size shall be 2320");

// ------------Undef------------
#define DEVICE_DATA_MANAGEMENT (0)
// -----------------------------
#if (DEVICE_DATA_MANAGEMENT == FEATURE_SUPPORTED)
/// @brief NVMe Get Smart DDM - Smart Health Information
typedef struct SmartStartParameter_t
{
    HostCmd_t*                      pHostCmd;             ///< Host command
    uint32_t                        transferSize;       ///< Transfer Size for host command
    LogPageSmartHealthInfoEntry_t*  pLogPage;           ///< Smart log page page to be transfered
} SmartStartParameter_t;
#endif

/// @brief NVMe Admin Get Log Page - Vendor Specific Log Page Identifiers - SMART-ADD (Log Identifier CAh)
#if (SMART_ADD_SOLIDIGM)
#pragma pack(1)
typedef struct
{
    uint32_t id         : 8;
    uint32_t rsv0       :16;
    uint32_t normalized : 8;

    uint64_t rsv1       : 8;
    uint64_t raw        :48;
    uint64_t rsv2       : 8;

}AddEntry_t;
#pragma pack(0)
COMPILE_ASSERT(sizeof(AddEntry_t) == 12, " ADD Entry Format size shall be 12");
#else
#pragma pack(1)
typedef struct
{
    uint8_t  id;
    uint8_t  normalized;

    union
    {
        uint8_t rawAll[8];

        struct
        {
            uint16_t min;
            uint16_t max;
            uint16_t avg;
            uint16_t rsv0;
        }wearLevel;

        struct
        {
            uint16_t guardFail;
            uint16_t appTagFail;
            uint16_t reftagFail;
            uint16_t rsv1;
        }e2eErr;

        struct
        {
            uint16_t rsv2;
            uint16_t oneBitErr;
            uint16_t twoBitErr;
            uint16_t rsv3;
        }dramEcc;

        struct
        {
            uint16_t parityErr;
            uint16_t eccErr;
            uint16_t axiErr;
            uint16_t rsvd4;
        }sramEcc;

        struct
        {
            uint16_t RCmd;
            uint16_t WCmd;
            uint16_t ADCmd;
            uint16_t rsvd5;
        }inflight;

        struct
        {
            uint64_t raw  :48;
            uint64_t rsv6 :16;
        };
    };
}AddEntry_t;
#pragma pack(0)
COMPILE_ASSERT(sizeof(AddEntry_t) == 10, " ADD Entry Format size shall be 10");
#endif

/// @brief NVMe Admin Get Log Page - SMART ADD (Log Identifier CAh)
/// Reference NVMe-Cli v2.9.1
#pragma pack(1)
typedef union
{
    uint8_t   all[512];
    struct
    {
        #if (SMART_ADD_SOLIDIGM)
        AddEntry_t  smartAdd[40];
        #else
        AddEntry_t  smartAdd[cItemTotalCnt];
        #endif
    };

    #if (SMART_ADD_SOLIDIGM)
    struct
    {
        ///< Program Fail Count
        uint32_t  id_ab                         : 8;
        uint32_t  rsv_ab_0                      :16;
        uint32_t  programFailCount_nor          : 8;            // 3
        uint64_t  rsv_ab_1                      : 8;
        uint64_t  programFailCount_raw          :48;            // 10..5
        uint64_t  rsv_ab_2                      : 8;

        ///< Erase Fail Count
        uint32_t  id_ac                         : 8;
        uint32_t  rsv_ac_0                      :16;
        uint32_t  eraseFailCount_nor            : 8;            // 15
        uint64_t  rsv_ac_1                      : 8;
        uint64_t  eraseFailCount_raw            :48;            // 22..17
        uint64_t  rsv_ac_2                      : 8;

        ///< Wear Leveling Count
        uint32_t  id_ad                         : 8;
        uint32_t  rsv_ad_0                      :16;
        uint32_t  wearLevelingCount_nor         : 8;            // 27
        uint64_t  rsv_ad_1                      : 8;
        uint64_t  wearLevelingCount_min         :16;            // 30..29
        uint64_t  wearLevelingCount_max         :16;            // 32..31
        uint64_t  wearLevelingCount_avg         :16;            // 34..33
        uint64_t  rsv_ad_2                      : 8;

        ///< End to End Error Detection Count
        uint32_t  id_b8                         : 8;
        uint32_t  rsv_b8_0                      :16;
        uint32_t  e2eErrorDetectionCount_nor    : 8;            // 39
        uint64_t  rsv_b8_1                      : 8;
        uint64_t  e2eErrorDetectionCount_raw    :48;            // 46..41
        uint64_t  rsv_b8_2                      : 8;

        ///< CRC Error Count
        uint32_t  id_c7                         : 8;
        uint32_t  rsv_c7_0                      :16;
        uint32_t  crcErrorCount_nor             : 8;            // 51
        uint64_t  rsv_c7_1                      : 8;
        uint64_t  crcErrorCount_raw             :48;            // 58..53
        uint64_t  rsv_c7_2                      : 8;

        ///< Media Wear Percentage
        uint32_t  id_e2                         : 8;
        uint32_t  rsv_e2_0                      :16;
        uint32_t  mediaWearPercentage_nor       : 8;            // 63
        uint64_t  rsv_e2_1                      : 8;
        uint64_t  mediaWearPercentage_raw       :48;            // 70..65
        uint64_t  rsv_e2_2                      : 8;

        ///< Host Reads
        uint32_t  id_e3                         : 8;
        uint32_t  rsv_e3_0                      :16;
        uint32_t  hostReads_nor                 : 8;            // 75
        uint64_t  rsv_e3_1                      : 8;
        uint64_t  hostReads_raw                 :48;            // 82..77
        uint64_t  rsv_e3_                       : 8;

        ///< Timed Workload
        uint32_t  id_e4                         : 8;
        uint32_t  rsv_e4_0                      :16;
        uint32_t  timedWorkload_nor             : 8;            // 87
        uint64_t  rsv_e4_1                      : 8;
        uint64_t  timedWorkload_raw             :48;            // 94..89
        uint64_t  rsv_e4_2                      : 8;

        ///< Thermal Throttle Status
        uint32_t  id_ea                         : 8;
        uint32_t  rsv_ea_0                      :16;
        uint32_t  thermalThrottleStatus_nor     : 8;            // 99
        uint64_t  rsv_ea_1                      : 8;
        uint64_t  thermalThrottleStatus_pct     : 8;            // 101
        uint64_t  thermalThrottleStatus_cnt     :32;
        uint64_t  rsv_ea_2                      :16;

        ///< Retry Buffer overflow Count
        uint32_t  id_f0                         : 8;
        uint32_t  rsv_f0_0                      :16;
        uint32_t  retryBufOverflowCount_nor     : 8;            // 111
        uint64_t  rsv_f0_1                      : 8;
        uint64_t  retryBufOverflowCount_raw     :48;            // 118..113
        uint64_t  rsv_f0_2                      : 8;

        ///< Pll Lock Loss Count
        uint32_t  id_f3                         : 8;
        uint32_t  rsv_f3_0                      :16;
        uint32_t  pllLockLossCount_nor          : 8;            // 123
        uint64_t  rsv_f3_1                      : 8;
        uint64_t  pllLockLossCount_raw          :48;            // 130..125
        uint64_t  rsv_f3_2                      : 8;

        ///< Nand Bytes Written
        uint32_t  id_f4                         : 8;
        uint32_t  rsv_f4_0                      :16;
        uint32_t  nandBytesWritten_nor          : 8;
        uint64_t  rsv_f4_1                      : 8;
        uint64_t  nandBytesWritten_raw          :48;            // 142..137
        uint64_t  rsv_f4_2                      : 8;

        ///< Host Bytes Written
        uint32_t  id_f5                         : 8;
        uint32_t  rsv_f5_0                      :16;
        uint32_t  hostBytesWritten_nor          : 8;            // 147
        uint64_t  rsv_f5_1                      : 8;
        uint64_t  hostBytesWritten_raw          :48;            // 154..149
        uint64_t  rsv_f5_2                      : 8;

        ///< Host Context wear used
        uint32_t  id_f6                         : 8;
        uint32_t  rsv_f6_0                      :16;
        uint32_t  hostContextWearUsed_nor       : 8;            // 147
        uint64_t  rsv_f6_1                      : 8;
        uint64_t  hostContextWearUsed_raw       :48;            // 154..149
        uint64_t  rsv_f6_2                      : 8;
    };
    #endif

} LogPageSmartAddEntry_t;
#pragma pack()
COMPILE_ASSERT(sizeof(LogPageSmartAddEntry_t) == 512, " Smart Add Log Entry size shall be 512");

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Get Log Page
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t LID:8;               ///< Log Page Identifier (DW10 bits[7:0])
    uint32_t LSP:4;               ///< Log Specific Field (DW10 bits[11:8])
    uint32_t reserved14_12:3;     ///< Reserved (DW10 bits[14:12])
    uint32_t RAE:1;
    uint32_t NUMDL:16;            ///< Number of Dwords (DW10[ bits[32:16])

    uint32_t NUMDU:16;            ///< Number of Dwords (DW11[ bits[15:0])
    uint32_t LogSpecificId:16;    ///< Reserved (DW11 bits[31:16])
    uint32_t LPOL;                ///< Log Page Offset Lower (DW12)
    uint32_t LPOU;                ///< Log Page Offset Uppoer (DW13)

    uint32_t UUID:7;              ///< UUID Selection (DW14 bits[06:00])
    uint32_t reserved7:16;        ///< Reserved (DW14 bits[22:07])
    uint32_t OT:1;                ///< Offset Type (DW14 bits[23])
    uint32_t CSI:8;               ///< Command Set Identifier (DW14 bits[31:24])

    uint32_t reserved15;           ///< DW15

} NvmeAdminGetLogPageCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminGetLogPageCommand_t)==64, "NVMe command size shall be 64");


typedef union
{
    uint32_t         all;
    struct
    {
        uint32_t     LSUPP:1;           ///< LID Supported               (bit[00])
        uint32_t     IOS:1;             ///< Index Offset Supported      (bit[01])
        uint32_t     reserved_15_2:14;  ///< reserved                    (bit[15:02])
        uint32_t     LidSpecific:16;    ///< LID Specific Field          (bit[31:16])
    }b;
}LIDSupportedAndEffects_t;
COMPILE_ASSERT(sizeof(LIDSupportedAndEffects_t) == 4, " LID Supported and Effects Data Structure shall be 4");

typedef struct
{
    LIDSupportedAndEffects_t lidEffects[256];
}LogPageCmdSupportedLogPages_t;
COMPILE_ASSERT(sizeof(LogPageCmdSupportedLogPages_t) == 1024, " Command Supported Log Pages size shall be 1024");

typedef union
{
    uint32_t         all;
    struct
    {
        uint32_t     FSUPP:1;           ///< fID Supported               (bit[00])
        uint32_t     UDCC:1;            ///< User Data Content Change    (bit[01])
        uint32_t     NCC:1;             ///< Namespace Capability Change (bit[02])
        uint32_t     NIC:1;             ///< Namespace Inventory Change  (bit[03])
        uint32_t     CCC:1;             ///< Controller Capability Change(bit[04])
        uint32_t     reserved_18_05:14; ///< reserved                    (bit[15:05])
        uint32_t     UUID:1;            ///< UUID Selection Supported    (bit[19])
        uint32_t     FSP:12;            ///< FID Scope                   (bit[31:20])
    }b;
}FIDSupportedAndEffects_t;
COMPILE_ASSERT(sizeof(FIDSupportedAndEffects_t) == 4, " LID Supported and Effects Data Structure shall be 4");

typedef struct
{
    FIDSupportedAndEffects_t fidEffects[256];
}LogPageFeatureSupported_t;
COMPILE_ASSERT(sizeof(LogPageFeatureSupported_t) == 1024, " Command Supported Log Pages size shall be 1024");

typedef union
{
    uint32_t         all;
    struct
    {
        uint32_t     CSUPP:1;           ///< Command Supported            (bit[00])
        uint32_t     UDCC:1;            ///< User Data Content Change     (bit[01])
        uint32_t     NCC:1;             ///< Namespace Capability Change  (bit[02])
        uint32_t     NIC:1;             ///< Namespace Inventory Change   (bit[03])
        uint32_t     CCC:1;             ///< Controller Capability Change (bit[04])
        uint32_t     reserved5:14;      ///< reserved                     (bit[19:05])
        uint32_t     CSP:12;            ///< Command Scope                (bit[31:20])
    }b;
}MISupportedAndEffects_t;
COMPILE_ASSERT(sizeof(MISupportedAndEffects_t) == 4, " LID Supported and Effects Data Structure shall be 4");
typedef struct
{
    MISupportedAndEffects_t miEffects[256];
    uint8_t reserved[4096-1024];
}LogPageMiSupported_t;
COMPILE_ASSERT(sizeof(LogPageMiSupported_t) == 4096, " Command Supported Log Pages size shall be 1024");

typedef union
{
    uint32_t            all;
    struct
    {
        uint32_t     CSUPP:1;           ///< Command Supported                 (bit[00])
        uint32_t     LBCC:1;            ///< Logical Block Content Change      (bit[01])
        uint32_t     NCC:1;             ///< Namespace Capability Change       (bit[02])
        uint32_t     NIC:1;             ///< Namespace Inventory Change        (bit[03])
        uint32_t     CCC:1;             ///< Controller Capability Change      (bit[04])
        uint32_t     reserved0:11;      ///< reserved                          (bit[15:05])
        uint32_t     CSE:3;             ///< Command Submission and Execution  (bit[18:16])
        uint32_t     UUID:1;            ///< UUID Selection Supported          (bit[19])
        uint32_t     reserved31_20:12;  ///< reserved                          (bit[31_20])
    }b;
}LogPageCmdSupportedAndEffectsCEntry_t;
COMPILE_ASSERT(sizeof(LogPageCmdSupportedAndEffectsCEntry_t) == 4, " Commands Supported and Effects Data Structure be 4");




//EOM getlogpage EOM
typedef  struct
{
    AdminCommandCommon_t DW9_0;   ///< DW9..0

    uint32_t LID:8;               ///< Log Page Identifier (DW10 bits[7:0])
    uint32_t Quality:2;           ///< Measurement Quality               (bit[09: 08])
    uint32_t Action:2;            ///< Action                            (bit[11:10])
    uint32_t reserved14_12:3;     ///< Reserved (DW10 bits[14:12])
    uint32_t RAE:1;
    uint32_t NUMDL:16;            ///< Number of Dwords (DW10[ bits[31:16])

    uint32_t NUMDU:16;            ///< Number of Dwords (DW11[ bits[15:0])
    uint32_t Target:16;           ///< Target Controller                 (DW11[ bits[31:16])

    uint32_t LPOL;                ///< Log Page Offset Lower (DW12)
    uint32_t LPOU;                ///< Log Page Offset Uppoer (DW13)
    uint32_t reserved14[2];       ///< DW15..14

} NvmeAdminEomCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminEomCommand_t)==64, "NVMe command size shall be 64");



// EOM Header
typedef struct
{
    uint64_t LID:8;                      ///< Log Identifier                     (bytes[0])
    uint64_t EOMIP:8;                    ///< EOM In Progress                    (bytes[1])
    uint64_t HSIZE:16;                   ///< Header Size                        (bytes[3: 2])
    uint64_t RS:32;                      ///< Result Size                        (bytes[7: 4])

    uint64_t EDGN:8;                     ///< EOM Data Generation Number         (bytes[8])
    uint64_t LR:8;                       ///< Log Revision                       (bytes[9])
    uint64_t ODP:8;                      ///< Optional Data Present              (bytes[10])
    uint64_t Lanes:8;                    ///< Lanes                              (bytes[11])
    uint64_t EPL:8;                      ///< Eyes Per Lane                      (bytes[12])
    uint64_t LSPFC:8;                    ///< Log Specific Parameter Field Copy  (bytes[13])
    uint64_t LI:8;                       ///< Link Information                   (bytes[14])
    uint64_t Reserved15:8;               ///< Reserved                           (bytes[15])

    uint64_t Reserved16:16;              ///< Reserved                           (bytes[17:16])
    uint64_t LSIC:16;                    ///< Log Specific Identifier Copy       (bytes[19: 18])
    uint64_t DS:32;                      ///< Descriptor Size                    (bytes[23: 20])

    uint64_t ND:16;                      ///< Number of Descriptors LOW          (bytes[25:24])
    uint64_t MAXTB:16;                   ///< Maximum Top Bottom                 (bytes[27:26])
    uint64_t MAXLR:16;                   ///< Maximum Left Right                 (bytes[29:28])
    uint64_t ETGOOD:16;                  ///< Estimated Time for Good Quality    (bytes[31:30])

    uint64_t ETBETTER:16;                ///< Estimated Time for Better Quality  (bytes[33:32])
    uint64_t ETBEST:16;                  ///< Estimated Time for Best Quality    (bytes[35:34])
    uint64_t Reserved36:32;              ///< Reserved                           (bytes[39:36])

    uint8_t Reserved40[24];              ///< Reserved                           (bytes[63:40])
}EOM_Heard_t;
COMPILE_ASSERT(sizeof(EOM_Heard_t) == 64, " EOM Header size be 64");



typedef struct
{
    uint64_t Reserved0:8;                ///< Reserved                            (bytes[0])
    uint64_t Status:8;                   ///< Measurement Status                  (bytes[1])
    uint64_t Lane:8;                     ///< Lane                                (bytes[2])
    uint64_t Eye:8;                      ///< Eye                                 (bytes[4])
    uint64_t Top:16;                     ///< Top                                 (bytes[5:4])
    uint64_t Bottom:16;                  ///< Bottom                              (bytes[7:6])

    uint64_t Left:16;                    ///< Left                                (bytes[9:8])
    uint64_t Right:16;                   ///< Right                               (bytes[11:10])
    uint64_t NROWS:16;                   ///< Number of Rows                      (bytes[13:11])
    uint64_t NCOLS:16;                   ///< Number of Columns                   (bytes[15:14])

    uint64_t VSLEN:16;                   ///< Vendor Specific Length              (bytes[17:16])
    uint8_t Reserved18[14];              ///< Reserved                            (bytes[31:18])

}Lane_Descriptor_t;


typedef struct
{
    LogPageCmdSupportedAndEffectsCEntry_t adminEntries[NVME_ADMIN_CMD_TBL_SIZE];
    LogPageCmdSupportedAndEffectsCEntry_t ioEntries[NVME_IO_CMD_TBL_SIZE];
    uint8_t                               reserved[2048];
}LogPageCmdSupportedAndEffects_t;
COMPILE_ASSERT(sizeof(LogPageCmdSupportedAndEffects_t) == 4096, " Command Supported and Effects Log size shall be 4096");

typedef struct
{
    uint16_t    sanitizeProg;            // Byte 1:0
    union
    {
        uint16_t sanitizeStatus;
        struct
        {
            uint16_t sstatus      :3;    // Byte 3:2
            uint16_t number       :5;
            uint16_t gDataErase   :1;
            uint16_t rsvd         :7;
        };
    };

    uint32_t    sanitizeDW10;            // Byte 7:4
    uint32_t    EstiTimeOverWrite;       // Byte 11:8
    uint32_t    EstiTimeBlockErase;      // Byte 15:12
    uint32_t    EstiTimeCryptoErase;     // Byte 19:16

    uint8_t     reserved_511_20[512-20]; // Byte 511:20
}LogPageSanitizeStatus_t;
COMPILE_ASSERT(sizeof(LogPageSanitizeStatus_t) == 512, " Sanitize status Log size shall be 512");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void NvmeCmd_GetLogPageInit();
#if CO_SUPPORT_LOGPAGE_SMART
extern Error_t UpdateGetLogPageSmartHealthInformation(LogPageSmartHealthInfoEntry_t* pLogPage,  MsgSmart2Admin* pMsg, uint64_t* transferSize);
extern void    NvmeCmd_SmartOpDoneMsg(IpcAdminStatusEntry_t* pHcmdMsg);
#endif

//-----------------------------------------------------------------------------
/**
    @brief Get log page - PCIE eye scan

    @param[in]  pLogPage   log page buffer pointer

    @return Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t GetLogPagePcieEyeScan(HostAdminCmdCtx_t* pHostCtx ,NvmeAdminEomCommand_t* pHostCmd, uint8_t* pLogPagebuff, uint32_t* transferSize );

DRAM_CODE void NvmeCmd_PcieEyeMsg(IpcAdminStatusEntry_t* pMsg);

DRAM_CODE static void Update_EOM_Heard(HostAdminCmdCtx_t* pHostCmd ,uint8_t* pLogPagebuff, uint8_t Action, uint8_t Quality, uint16_t Target, uint32_t logPageOffset);
void EOM_Test(uint32_t* pLogPagebuff, uint8_t Action, uint64_t offset, uint32_t EOM_Size);
void InitEOM(void);
Error_t GetLogPageFirmwareSlotInformation(LogPageFirmwareSlotInfoEntry_t* pLogPage);
#if CO_SUPPORT_LOGPAGE_SMART
Error_t Send_Smart_Ipcc(uint8_t smart_option, uint8_t rae);
void CriticalWarningCheck(void);
#endif
#if CO_SUPPORT_SANITIZE
Error_t UpdateSanitizeTimerEvent(HostAdminCmdCtx_t* pHostCmd);
tADMIN_CMD_STATUS UpdateSanitizeLogPage(HostAdminCmdCtx_t* pHostCmd, IpcAdminStatusEntry_t* pIpcStsEntry);
#endif

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void NvmeCmd_LatencyMonitorDoneMsg(void* pHcmdMsg ,uint32_t qid);
Error_t SendLatencyMonIpcc(uint8_t LatencyMonOption);
#endif

Error_t Send_SmartAdd_Ipcc(uint8_t smart_option);

void Update_LatencyMonTimer();