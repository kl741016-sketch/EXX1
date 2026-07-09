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
#include "FwConfig.h"
#include "HwConfig.h"
#include "NvmeAdminCommands.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

#define TIMESTAMP_BUFFER_SIZE   (0x8)
#define LATENCY_MONITOR_THRAINIT  (0x05)
#define LATENCY_MONITOR_THRBINIT  (0x13)
#define LATENCY_MONITOR_THRCINIT  (0x1E)
#define LATENCY_MONITOR_THRDINIT  (0x2E)
#define LATENCY_MONITOR_CONFIGINIT  (0xFFF)
#define LATENCY_MONITOR_MINIMUMWINDOWINIT  (0x0A)
#define LATENCY_MONITOR_TRIGGERINIT  (0xFC0)

/// @brief Set/Get Features Command Dword 10 - Feature Identifiers
typedef enum
{
    cArbitration                     = 0x01,
    cPowerManagement                 = 0x02,
    cLbaRangeType                    = 0x03,
    cTemperatureThreshold            = 0x04,
    cErrorRecovery                   = 0x05,
    cVolatileWriteCache              = 0x06,
    cNumberOfQueues                  = 0x07,
    cInterruptCoalescing             = 0x08,
    cInterruptVectorConfiguration    = 0x09,
    cWriteAtomicity                  = 0x0A,
    cAsynchronousEventConfiguration  = 0x0B,
    cAutonomousPowerStateTransition  = 0x0C,
    cHostMemoryBuffer                = 0x0D,
    cTimestamp                       = 0x0E,
    cKeepAliveTimer                  = 0x0F,
    cHostControlledThermalManagement = 0x10,
    cLbaStatusInformationAttributes  = 0x15,
    cKeyValueConfiguratiuon          = 0x20,
    /// Feature Identifiers - Nvme MI
    cEnhancedControllerMetadata      = 0x7D,
    cControllerMetadata              = 0x7E,
    cNamespaceMetadata               = 0x7F,

    //cNumberOfSupportedFeatureIds,// = cHostControlledThermalManagement + 1,

    /// Feature Identifiers - NVM Command Set Specific
    cNamespaceWriteProtectionConfig = 0x84,

    /// Feature Identifiers - Vendor Specific
    cVendorSpecFeat                  = 0xC0,
    cOPCLatencyMonitor               = 0xC5,
    cSchedulingDomainConfiguration   = 0xD0,
    cSchedulingDomainAssignment      = 0xD1,
    cPerformanceMonitoring           = 0xD2,
    cDoorbellStride                  = 0xD3,
    cDefaultStreamAssignment         = 0xD4,

    /// SRS VUC
    cSRSVendorCmdE0                  = 0xE0,
    cErrorInjection                  = 0xE1, //D5 -> E1
    // cSRSVendorCmdE1                  = 0xE1,
    cNumberOfSupportedFeatureIds,    // = cHostControlledThermalManagement + 1,
} FeatureIdentifier_t;

/// @brief Set Features - LBA Range Type Command Dword 11  - Type (Type)
typedef enum
{
    cFilesystem = 0x01,
    cRaid = 0x02,
    cCache = 0x03,
    cPageSwapFile = 0x04

} SetFeaturesCmdLbaRangeTypeDword11Type_t;

/// @brief Set Features - Temperature Threshold Command Dword 11  - Threshold Type Select (THSEL)
typedef enum
{
    cOverTemperatureThreshold = 0,
    cUnderTemperatureThreshold,

} SetFeaturesCmdTemperatureThresholdDword11ThresholdTypeSelect_t;

/// @brief Set Features - Temperature Threshold Command Dword 11  - Threshold Temperature Select (TMPSEL)
typedef enum
{
    cCompositeTemperature = 0,
    cTemperatureThresholdSensor1,
    cTemperatureThresholdSensor2,
    cTemperatureThresholdSensor3,
    cTemperatureThresholdSensor4,
    cTemperatureThresholdSensor5,
    cTemperatureThresholdSensor6,
    cTemperatureThresholdSensor7,
    cTemperatureThresholdSensor8,
    cAllImplementedTemperatureSensors = 0xF,

} SetFeaturesCmdTemperatureThresholdDword11ThresholdTemperatureSelect_t;

/// @brief Set/Get Features FID 0x7D - Enhanced(E) Controller(CNTLR) Metadata(MD) - Element Type (ET)
/// @brief Set/Get Features FID 0x7E - Controller(CNTLR) Metadata(MD) - Element Type (ET)
typedef enum
{
    cCntlrMdEtReserved                    = 0x00,
    cCntlrMdEtOSControllerName            = 0x01,
    cCntlrMdEtOSDriverName                = 0x02,
    cCntlrMdEtOSDriverVersion             = 0x03,
    cCntlrMdEtPreBootControllerName       = 0x04,
    cCntlrMdEtPreBootDriverName           = 0x05,
    cCntlrMdEtPreBootDriverVersion        = 0x06,

    //07h to 10h - Enhanced Element Type
    cCntlrMdEtSystemProcessorModel        = 0x07,
    cCntlrMdEtChipsetDriverName           = 0x08,
    cCntlrMdEtChipsetDriverVersion        = 0x09,
    cCntlrMdEtOSNameAndBuild              = 0x0A,
    cCntlrMdEtSystemProductName           = 0x0B,
    cCntlrMdEtFirmwareVersion             = 0x0C,
    cCntlrMdEtOSDriverFilename            = 0x0D,
    cCntlrMdEtDisplayDriverName           = 0x0E,
    cCntlrMdEtDisplayDriverVersion        = 0x0F,
    cCntlrMdEtHostDeterminedFailureRecord = 0x10,

    // 11h to 17h - Reserved
    // 18h to 1Fh - Vendor Specific
    cCntlrMdEtNumber,    
} ControllerMetadataElementTypes_t;

/// @brief Set/Get Features FID 0x7F - Namespace(NS) Metadata(MD) - Element Type (ET)
typedef enum
{
    cNsMdEtReserved                       = 0x00,
    cNsMdEtOSNamespaceName                = 0x01,
    cNsMdEtPreBootNamespaceName           = 0x02,

    cNsMdEtOSNamespaceNameQualifier1      = 0x03,
    cNsMdEtOSNamespaceNameQualifier2      = 0x04,

    // 05h to 17h - Reserved
    // 18h to 1Fh - Vendor Specific
    cNsMdEtNumber,    
} NamespaceMetadataElementTypes_t;

/// @brief Set Features FID 0x7D/0x7E/0x7F Dword11 - Element Action (EA)
typedef enum
{
    cEAAddOrReplaceEntry                  = 0,
    cEADeleteEntryMultiple                = 1,
    cEAAddEntryMultiple                   = 2,
    cEAReserved                           = 3,
    cNumberOfEA,    
} SetFeaturesHostMetadataDw11ElementAction_t;

/// @brief Set Features FID 0xD5
typedef enum
{
    cHwError                             = 0x00,
    cPanic                               = 0x01,
    cCpuException                        = 0x02,
    cMemError                            = 0x03,
    cDoubleMemError                      = 0x04,
    cFailedReadSystemData                = 0x05,
    cFailedUpdateSystemData              = 0x06,
    cFailedPowerLossProtection           = 0x07,
    cFailedRestoreFtlData                = 0x09,
    cFailedRestorePlpData                = 0x0A,
    cFailedRestoreSystemData             = 0x0B,
    cRanShortFreeBlock                   = 0x0C,
    cRanOutOfNandOp                      = 0x0D,
    cNumberOfFailureFactor
}SetFeaturesErrorInjectionFailureFactor_t;


typedef enum
{
    cOPCSetandNoDiscard                  = 0,
    cOPCLMSetandDiscard                = 1,
    cOPCLMDiscard                   = 2,  
} SetFeaturesOPCLatencyMonitorDiscardDebugLogState_t;

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define cNumberOfTempreatureThreshold  18
#define cNumberOfSchedulingDomain       5
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @brief NVMe Admin Get/Set Features FID 0x7D/0x7E/0x7F - Metadata Element Descriptor Header
typedef struct
{
    uint32_t ET:5;            ///< Element Type bits[04:00]
    uint32_t reserved5:3;     ///< Reserved bits[07:05]
    uint32_t ER:4;            ///< Element Revision bits[11:08]
    uint32_t reserved12:4;    ///< Reserved bits[15:12]
    uint32_t ELEN:16;         ///< Element Length bits[31:16]
} MetadataElementDescriptorHeader_t;
COMPILE_ASSERT(sizeof(MetadataElementDescriptorHeader_t) == 4, "MetadataElementDescriptorHeader_t size shall be 4");

/// @brief NVMe Admin Get/Set Features FID 0x7D/0x7E/0x7F - Metadata Element Descriptor
typedef struct
{
    MetadataElementDescriptorHeader_t EH;    ///< Element Header
    uint8_t* pEVAL;                          ///< Element Value
} MetadataElementDescriptor_t;
COMPILE_ASSERT(sizeof(MetadataElementDescriptor_t) == 8, "MetadataElementDescriptor_t size shall be 8");

/// @brief NVMe Admin Get/Set Features FID 0x7D/0x7E/0x7F - Host Metadata Data Structure
typedef struct
{
    uint8_t NumberOfMetadataElementDescriptors;    ///< Number of Metadata Element Descriptors Byte[0]
    uint8_t reserved1;                             ///< Reserved Byte[1]
    uint8_t MetadataElementDescriptors[4094];      ///< Metadata Element Descriptor 0~N Byte[4095..2]
} HostMetadataDataStructure_t;
COMPILE_ASSERT(sizeof(HostMetadataDataStructure_t) == 4096, "HostMetadataDataStructure_t size shall be 4096");

/// @brief NVMe Admin Set Features FID 0x7D/0x7E/0x7F - Dword11
typedef struct
{
    uint32_t reserved0:13;     ///< Reserved bits[12:0]
    uint32_t EA:2;             ///< Element Action (EA) bits[14:13]
    uint32_t reserved15:17;    ///< Reserved bits[31:15]

} SetFeaturesHostMetadataDw11_t;
COMPILE_ASSERT(sizeof(SetFeaturesHostMetadataDw11_t) == 4, "SetFeaturesHostMetadataDw11_t size shall be 4");

/// @brief NVMe Admin Get Features FID 0x7D/0x7E/0x7F - Dword11
typedef struct
{
    uint32_t GDHM:1;        ///< Generate Default Host Metadata (GDHM) bit[0]
    uint32_t reserved2:31;  ///< Reserved bits[31:1]

} GetFeaturesHostMetadataDw11_t;
COMPILE_ASSERT(sizeof(GetFeaturesHostMetadataDw11_t) == 4, "GetFeaturesHostMetadataDw11_t size shall be 4");

/// @brief NVMe Admin Get/Set Features - Data Structure Entry - LBA Range Type
typedef struct
{
    uint8_t  Type;              ///< Type of the LBA range Byte[0]
    uint8_t  Attributes;        ///< attributes of the LBA range Byte[1]
    uint8_t  reserved2[14];     ///< Reserved Byte[15..2]
    uint64_t SLBA;              ///< Starting LBA Byte[23..16]
    uint64_t NLB;               ///< Starting LBA Byte[31..24]
    uint64_t GUID[2];           ///< Unique Identifier Byte[47..32]
    uint8_t  reserved48[16];    ///< Reserved [63:48]

} SetFeaturesDataStructureLbaRangeType_t;
COMPILE_ASSERT(sizeof(SetFeaturesDataStructureLbaRangeType_t) == 64, "Set Features DataStructure LbaRangeType size shall be 64");

/// @brief NVMe Admin Get/Set Features - Data Structure - Host Identifier
typedef struct
{
    uint64_t HOSTID:8;           ///< Host Identifier bits[07:00]
    uint64_t reserved:56;           ///< Host Identifier bits[63:08]

} NvmeAdminSetFeaturesDataStructureHostIdentifier_t;
COMPILE_ASSERT(sizeof(NvmeAdminSetFeaturesDataStructureHostIdentifier_t) == 8, "SetFeaturesDataStructureHostIdentifier size shall be 8");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Reservation Notification Mask
typedef struct
{
    uint32_t reserved0:1;        ///< Reserved [00]
    uint32_t REGPRE:1;           ///< Mask Registration Preempted Notification bits[01]
    uint32_t RESREL:1;           ///< Mask Reservation Released Notification bits[02]
    uint32_t RESPRE:1;           ///< Mask Reservation Preempted Notification bits[03]
    uint32_t reserved4:28;       ///< Reserved bits[31:04]

} Dw11ReservationNotificationMask_t;
COMPILE_ASSERT(sizeof(Dw11ReservationNotificationMask_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get Features - Select (SEL) - Supported capabilities CQ Dword0
typedef struct
{
    uint32_t savable:1;            ///< indicates Feature Identifier is saveable bits[00]
    uint32_t namespaceSpecific:1;  ///< indicates Feature Identifier is namespace specific bits[01]
    uint32_t changeable:1;         ///< indicates Feature Identifier is changeable bits[02]
    uint32_t reserved3:29;         ///< Reserved bits[31:03]

} GetFeaturesCapabilitiesCqDword0_t;
COMPILE_ASSERT(sizeof(GetFeaturesCapabilitiesCqDword0_t) == 4, "GetFeatures DW0 size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Arbitraion
typedef struct
{
    uint32_t AB:3;          ///< Arbitration Burst [2:0]
    uint32_t reserved3:5;   ///< Reserved [7:3]
    uint32_t LPW:8;         ///< Low Priority Weight [15:8]
    uint32_t MPW:8;         ///< Medium Priority Weight [23:16]
    uint32_t HPW:8;         ///< High Priority Weight [31:24]

} Dw11Arbitration_t;
COMPILE_ASSERT(sizeof(Dw11Arbitration_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Power Management
typedef union
{
    uint32_t value;
    struct 
    {
        uint32_t PS:5;           ///< Power State bits[04:00]
        uint32_t WH:3;           ///< Workload Hint[07:05]
        uint32_t reserved8:24;   ///< Reserved bits[31:08]
    };
} Dw11PowerManagement_t;
COMPILE_ASSERT(sizeof(Dw11PowerManagement_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - LBA Range Type
typedef struct
{
    uint32_t NUM:6;           ///< Number of LBA Ranges bits[05:00]
    uint32_t reserved6:26;    ///< Reserved bits[31:06]

} Dw11LbaRangeType_t;
COMPILE_ASSERT(sizeof(Dw11LbaRangeType_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Temperature Threshold
typedef struct
{
    uint32_t TMPTH:16;           ///< Temperature Threshold bits[15:00]
    uint32_t TMPSEL:4;           ///< Threshold Temperature Select[19:16]
    uint32_t THSEL:2;            ///< Threshold Type Select[21:20]
    uint32_t reserved10:10;      ///< Reserved bits[31:22]

} Dw11TemperatureThreshold_t;
COMPILE_ASSERT(sizeof(Dw11TemperatureThreshold_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Error Recovery
typedef struct
{
    uint32_t TLER:16;            ///< Time Limited Error Recovery bits[15:00]
    uint32_t DULBE:1;            ///< Deallocated or Unwritten Logical Block Error Enable bits[16]
    uint32_t reserved17:15;      ///< Reserved bits[31:17]

} Dw11ErrorRecovery_t;
COMPILE_ASSERT(sizeof(Dw11ErrorRecovery_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Volatile Write Cache
typedef struct
{
    uint32_t WCE:1;             ///< Volatile Write Cache Enable bits[00]
    uint32_t reserved1:31;      ///< Reserved bits[31:01]

} Dw11VolatileWriteCache_t;
COMPILE_ASSERT(sizeof(Dw11VolatileWriteCache_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Number of Queues
typedef struct
{
    uint32_t NSQR:16;           ///< Number of I/O Submission Queues Requested bits[15:00]
    uint32_t NCQR:16;           ///< Number of I/O Completion Queues Requested bits[31:16]

} Dw11NumberOfQueues_t;
COMPILE_ASSERT(sizeof(Dw11NumberOfQueues_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Number of queues allocated
typedef union
{
    uint32_t value;
    struct 
    {
        uint32_t NSQA:16;           ///< Number of I/O Submission Queues Allocated bits[15:00]
        uint32_t NCQA:16;           ///< Number of I/O Completion Queues Allocated bits[31:16]
    };
} Dw0NumberOfQueues_t;
COMPILE_ASSERT(sizeof(Dw0NumberOfQueues_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Interrupt Coalescing
typedef struct
{
    uint32_t THR:8;             ///< Aggregation Threshold bits[07:00]
    uint32_t TIME:8;            ///< Aggregation Time bits[15:08]
    uint32_t reserved16:16;     ///< Reserved bits[31:16]

} Dw11InterruptCoalescing_t;
COMPILE_ASSERT(sizeof(Dw11InterruptCoalescing_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Interrupt Vector Configuration
typedef struct
{
    uint32_t IV:16;             ///< Interrupt Vector bits[15:00]
    uint32_t CD:1;              ///< Coalescing Disable bits[16]
    uint32_t reserved17:15;     ///< Reserved bits[31:17]

} Dw11InterruptConfiguration_t;
COMPILE_ASSERT(sizeof(Dw11InterruptConfiguration_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Write Atomicity
typedef struct
{
    uint32_t DN:1;              ///< Disable Normal bits[00]
    uint32_t reserved1:31;      ///< Reserved bits[31:01]

} Dw11WriteAtomicity_t;
COMPILE_ASSERT(sizeof(Dw11WriteAtomicity_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Asynchronous Event Configuration
typedef union
{
    uint32_t value;
    struct 
    {
    uint32_t SMARTHealthCriticalWarnings:8;       ///< SMART / Health Critical Warnings bits[07:00]
    uint32_t NamespaceAttributeNotices:1;         ///< Namespace Attribute Notices bits[08]
    uint32_t FirmwareActivationNotices:1;         ///< Firmare Activation Notices bits[09]
    uint32_t TelemetryLogNotices:1;               ///< Telemetry Log Notices bits[10]
    uint32_t AsymmetricNamespaceChange:1;         ///< Asymmetric Namespace Access Change Notices bits[11]
    uint32_t PredictableLatencyNotices:1;         ///< Predictable Latency Event Aggregate Log Change Notices bits[12]
    uint32_t LbaStatusInfoNotices:1;              ///< LBA Status Information Notices bits[13]
    uint32_t EnduranceGroupEven:1;                ///< Endurance Group Event bits[14]
    uint32_t reserved15:17;                       ///< Reserved bits[31:15]
    };
} Dw11AsynchronousEventConfiguration_t;
COMPILE_ASSERT(sizeof(Dw11AsynchronousEventConfiguration_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Autonomous Power State Transition
typedef struct
{
    uint32_t APSTE:1;       ///< Autonomous Power State Transition Enable bits[00]
    uint32_t reserved1:31;                        ///< Reserved bits[31:01]

} Dw11AutonomousPowerStateTransition_t;
COMPILE_ASSERT(sizeof(Dw11AutonomousPowerStateTransition_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Software Progress Marker
typedef struct
{
    uint32_t PBSLC:8;           ///< Pre-boot Software Load Count bits[07:00]
    uint32_t reserved8:24;      ///< Reserved bits[31:08]

} Dw11SoftwareProgressMarker_t;
COMPILE_ASSERT(sizeof(Dw11SoftwareProgressMarker_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Set Features SQ Dword11 CQ Dword0 - Reservation Persistence
typedef struct
{
    uint32_t PTPL:1;           ///< Persist Through Power Loss bits[00]
    uint32_t reserved1:31;     ///< Reserved bits[31:01]

} Dw11ReservationPersistenceMask_t;
COMPILE_ASSERT(sizeof(Dw11ReservationPersistenceMask_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Set Features SQ Dword11 CQ Dword0 - Autonomous Power State Transition
typedef struct
{
    uint32_t APSTE:1;             ///< Autonomous Power State Transition Enable [00]
    uint32_t reserved1:31;        ///< Reserved [31:01]

} Dw11AutoPowerStateTransition_t;
COMPILE_ASSERT(sizeof(Dw11AutoPowerStateTransition_t) == 4, "NVMe Set feature DW0 size shall be 4");

/// @brief NVMe Admin Set Features SQ Dword11 CQ Dword0 - Host Controlled Thermal Management
typedef union
{
    uint32_t value;
    struct 
    {
    uint32_t TMT2:16;      ///< Thermal Management Temperature2[15:00]
    uint32_t TMT1:16;      ///< Thermal Management Temperature2[31:16]
    };
} Dw11HostControlledThermalManagement_t;
COMPILE_ASSERT(sizeof(Dw11HostControlledThermalManagement_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Get/Set Features SQ Dword11 CQ Dword0 - Lba Status Info Attr
typedef struct
{
    uint32_t LSIRI:16;              ///< LBA Status Information Report Interval bits[15:00]
    uint32_t LSIPI:16;              ///< LBA Status Information Poll Interval   bits[31:16]
} Dw11LbaStatusInfoAttr_t;
COMPILE_ASSERT(sizeof(Dw11LbaStatusInfoAttr_t) == 4, "NVMe feature size shall be 4");

/// @brief NVMe Admin Set Features SQ Dword11 CQ Dword0 - Namespace Write Protection Config
typedef struct
{
    uint32_t state:3;  ///< write protecion state
    uint32_t reserved3: 29; ///< reserved
} Dw11NamespaceWriteProtectionConfig_t;
COMPILE_ASSERT(sizeof(Dw11NamespaceWriteProtectionConfig_t) == 4, "NVMe feature size shall be 4");

/// @brief supported write protection state
typedef enum
{
    NoWriteProtect = 0,
    WriteProtect,
    WriteProtectUntilPowerCycle,
    PermanentWriteProtect
}WriteProtectState_t;

/// @brief NVMe Admin Set Features FID 0xD0 SQ Dword11 CQ Dword0 - Scheduling Domain Configuration
typedef struct
{
    uint32_t SchedulingDomain:2;        ///< Scheduling Domain [01:00]
    uint32_t reserved2:5;               ///< Reserved [06:02]
    uint32_t SuspendEnable:1;           ///< Suspend Enable [07]
    uint32_t Weight:8;                  ///< Weight: 0's based value [15:08]
    uint32_t MaximumVirtualCredit:16;   ///< Maximum Virtual Credit in microseconds [31:16]
}Dw11SchedulingDomainConfiguration_t;
COMPILE_ASSERT(sizeof(Dw11SchedulingDomainConfiguration_t) == 4, "Dw11SchedulingDomainConfiguration_t size shall be 4");

/// @brief NVMe Admin Set Features FID 0xD1 SQ Dword11 CQ Dword0 - Scheduling Domain Assignment
typedef struct
{
    uint32_t SchedulingDomain:2;        ///< Scheduling Domain [01:00]
    uint32_t reserved2:14;              ///< Reserved [15:02]
    uint32_t QID:16;                    ///< Queue Identifier (QID) [31:16]
}Dw11SchedulingDomainAssignment_t;
COMPILE_ASSERT(sizeof(Dw11SchedulingDomainAssignment_t) == 4, "Dw11SchedulingDomainAssignment_t size shall be 4");

/// @brief NVMe Admin Set Features FID 0xD3 SQ Dword11 CQ Dword0 - Doorbell Stride
typedef struct
{
    uint32_t DSTRD:4;         ///< Doorbell Stride (DSTRD) bits[3:0]
    uint32_t reserved4:28;    ///< Reserved bits[31:4]

} Dw11DoorbellStride_t;
COMPILE_ASSERT(sizeof(Dw11DoorbellStride_t) == 4, "Dw11DoorbellStride_t size shall be 4");

/// @brief NVMe Admin Set Features FID 0xD4 SQ Dword11 CQ Dword0 - Default Stream Assignment
typedef struct
{
    uint32_t Physical_Stream_ID:16; 
    uint32_t reserved16:16;

} Dw11DefaultStreamAssignment_t;
COMPILE_ASSERT(sizeof(Dw11DefaultStreamAssignment_t) == 4, "Dw11DoorbellStride_t size shall be 4");

/// @brief NVMe Admin Set Features FID 0xE1 Dword11 - Error Injection 
typedef struct
{
    uint32_t transitionMode:8;
    uint32_t reserved8     :24;    ///< Reserved bits[31:8]

} Dw11ErrorInjection_t;
COMPILE_ASSERT(sizeof(Dw11ErrorInjection_t) == 4, "Dw11ErrorInjection_t size shall be 4");

/// @brief supported feature capabilities
typedef struct
{
    bool    saveable   : 1;
    bool    NSspecific : 1;
    bool    changeable : 1;
    uint8_t reserved   : 4;
    bool    support    : 1;
} FeatureCapability_t;

typedef struct ATTR_PACKED
{
    uint16_t ActiveBucketTimerThreshold;
    uint8_t ActiveThresholdA;
    uint8_t ActiveThresholdB;
    uint8_t ActiveThresholdC;
    uint8_t ActiveThresholdD;
    union{
        uint16_t ActiveLatencyConfig;
        struct{
            uint16_t ActiveLatencyConfReadBucket0 : 1;
            uint16_t ActiveLatencyConfWriteBucket0 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket0 : 1;
            uint16_t ActiveLatencyConfReadBucket1 : 1;
            uint16_t ActiveLatencyConfWriteBucket1 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket1 : 1;
            uint16_t ActiveLatencyConfReadBucket2 : 1;
            uint16_t ActiveLatencyConfWriteBucket2 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket2 : 1;
            uint16_t ActiveLatencyConfReadBucket3 : 1;
            uint16_t ActiveLatencyConfWriteBucket3 : 1;
            uint16_t ActiveLatencyConfDeAllocTrimBucket3 : 1;
            uint16_t rsvd1: 4;
        }ActiveConfig;
    };
    uint8_t ActiveLatencyMinimumWindow;
    union{
        uint16_t DebugLogTriggerEnable;
        struct{
            uint16_t DebugLogTriggerReadEnable0 :1;
            uint16_t DebugLogTriggerWriteEnable0 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable0 :1;
            uint16_t DebugLogTriggerReadEnable1 :1;
            uint16_t DebugLogTriggerWriteEnable1 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable1 :1;
            uint16_t DebugLogTriggerReadEnable2 :1;
            uint16_t DebugLogTriggerWriteEnable2 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable2 :1;
            uint16_t DebugLogTriggerReadEnable3 :1;
            uint16_t DebugLogTriggerWriteEnable3 :1;
            uint16_t DebugLogTriggerDeAllocTrimEnable3 :1;
            uint16_t rsvd4 : 4;
        }DebugEnable;
    };
    uint8_t DiscardDebugLog;
    uint8_t LatencyMonitorFeatureEnable;
    //uint8_t reserved[4083];
} FeatureOPCLatencyEntry_t;
COMPILE_ASSERT(sizeof(FeatureOPCLatencyEntry_t) == 13, " Feature OPC Latency Monitoring Entry size shall be 4096");


/// @brief Telemetry Area Configuration (Feature Identifier C9h) Set Feature
///        Telemetry Area Configuration Data Structure


typedef struct NvmeFeatures_t
{
    Dw11Arbitration_t                     arbitration;                                          //FID=01h
    Dw11PowerManagement_t                 powerManagement;                                      //FID=02h
    Dw11LbaRangeType_t                    lbaRangeType;                                         //FID=03h
    Dw11TemperatureThreshold_t            temperatureThreshold[cNumberOfTempreatureThreshold];  //FID=04h
    Dw11ErrorRecovery_t                   errorRecovery[NVME_NUM_OF_NAMESPACES];                //FID=05h
    Dw11VolatileWriteCache_t              volatileWriteCache;                                   //FID=06h
    Dw0NumberOfQueues_t                   numberOfQueues[1 + NUMBER_OF_MAX_HW_PCIE_VF];         //FID=07h
    Dw11InterruptCoalescing_t             interruptCoalescing;                                  //FID=08h
    Dw11InterruptConfiguration_t          interruptVectorConfiguration;                         //FID=09h
    Dw11WriteAtomicity_t                  writeAtomicityNormal;                                 //FID=0Ah
    Dw11AsynchronousEventConfiguration_t  asynchronousEventConfiguration;                       //FID=0Bh
    Dw11AutonomousPowerStateTransition_t  autonomousPowerStateTransition;                       //FID=0Ch
    Dw11HostControlledThermalManagement_t hostControlledThermalManagement;                      //FID=10h
    Dw11LbaStatusInfoAttr_t               lbaStatusInfoAttr;                                    //FID=15h

    Dw11NamespaceWriteProtectionConfig_t  NamespaceWriteProtectionConfig;                            //FID=84h
    FeatureOPCLatencyEntry_t              OPCLatencyMonitor;                                         //FID=C5h
    Dw11SchedulingDomainConfiguration_t   schedulingDomainConfiguration[cNumberOfSchedulingDomain];  //FID=D0h
    Dw11SchedulingDomainAssignment_t      schedulingDomainAssignment[NUMBER_OF_FW_IO_QUEUE];         //FID=D1h
    Dw11DefaultStreamAssignment_t         defaultStreamAssignment[NVME_NUM_OF_NAMESPACES];           //FID=D4h
    Dw11ErrorInjection_t                  errorInjection;                                            //FID=D5h
    uint8_t                               allocQueFlag[1 + NUMBER_OF_MAX_HW_PCIE_VF]; 
}NvmeFeatures_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern NvmeFeatures_t currentFeatureValue;
extern NvmeFeatures_t savedFeatureValue;
extern NvmeFeatures_t defaultFeatureValue;
extern const FeatureCapability_t supportedFeatureCapability[(uint32_t)cNumberOfSupportedFeatureIds];
extern HostMetadataDataStructure_t gHostMetadataBuffer;
extern HostMetadataDataStructure_t gCurrentControllerMetadata;
extern HostMetadataDataStructure_t gCurrentNamespaceMetadata[];
extern HostMetadataDataStructure_t gDefaultControllerMetadata;
extern HostMetadataDataStructure_t gDefaultNamespaceMetadata[];

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Nvme Cmd set Features handler

    @param[in]  featureId      The feature ID
    @param[in]  dw11           The feature command Dword 11
    @param[in]  dw0            The complete queue entry dword0
    @param[in]  pDataBuffer    The data buffer pointer
    @param[in]  transferSize   The transfer size

    @return Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t NvmeCmd_SetFeaturesHandler(HostAdminCmdCtx_t* pHcmdQ, uint16_t functionId, uint32_t nsid, uint32_t featureId, uint32_t dw11, const uint32_t *pdw12to15, uint32_t* pDw0, void** ppDataBuffer, uint32_t* pTransferSize, uint32_t* pDw11, uint32_t SV);

//-----------------------------------------------------------------------------
/**
    @brief Nvme Cmd Get Features value

    @param[in]  featureId      The feature ID
    @param[in]  featureValue   The feature value record buffer

    @return corresponding feature value
**/
//-----------------------------------------------------------------------------
uint32_t NvmeCmd_GetFeaturesValue(uint16_t functionId, uint32_t featureId, uint32_t dw11, const NvmeFeatures_t *featureValue, uint32_t nsid);

//-----------------------------------------------------------------------------
/**
    @brief Nvme Cmd set Features value setting

    @param[in]  featureId      The feature ID
    @param[in]  dw11           The feature command Dword 11
    @param[in]  featureValue   The feature value record buffer

    @return none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_SetFeaturesValue(uint16_t functionId, uint32_t featureId, uint32_t dw11, NvmeFeatures_t *featureValue, uint32_t nsid);

//-----------------------------------------------------------------------------
/**
    @brief Get Current Features Temperature Threshold Value

    @param[in]  temperatureSelect         Threshold Temperature Select
    @param[out] temperatureThreshold      The SelectTemperature Threshold

    @return Temperature Threshold
**/
//-----------------------------------------------------------------------------
uint16_t NvmeGetFeatures_GetTemperatureThreshold(const uint32_t thresholdTypeSelect,const uint32_t thresholdTemperatureSelect);

//-----------------------------------------------------------------------------
/**
   @Brief Generate Default Host Metadata (GDHM)

   @param[in ]  nsid        NS ID
   @param[in ]  featureId   The feature ID

   @return      error code
 */
//-----------------------------------------------------------------------------
Error_t GenerateDefaultHostMetadata(uint32_t nsid, uint32_t featureId);



void Nvme_Admin_Timestamp_CallBack(void* pcmd);
