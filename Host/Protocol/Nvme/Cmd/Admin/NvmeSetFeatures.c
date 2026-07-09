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
/*******************************************************************************//**
*
* @file NvmeSetFeatures.c
*
* NVMe Set feature Source file
*
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_CODE_DRAM

#include "NvmeSramData.h"
#include "HostProtocol.h"
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "NvmeStatusCodes.h"
#include "NvmeFeatures.h"
#include "NvmePmCommands.h"
#include "NvmeNamespaceManagement.h"
#include "HalNvmeController.h"
#include "HalNvmeStsm.h"
#include "HalNvmeCreg.h"
#include "HalNvmeQArb.h"
#include "HalCpu.h"

#include "MemoryMapM7.h"
#include "HostAdminVar.h"
#include "CacheInc.h"
#include "SharedVarsSoc.h"
#include "MemIo.h"
#include "AdminProcessorIpc.h"
#include "NvmeSRSVendorCmd.h"
#include "NvmeMrq.h"

#include "SysInfoCommon.h"
#include "SysInfoTypes.h"
#include "SysInfo.h"
#include "DeviceProperty.h"
#include "FwConfig.h"
#include "NvmeDirective.h"
#include "SharedVarsSoc.h"
#include "NvmeAdminInc.h"
#if CO_SUPPORT_ERROR_INJECTION
#include "DebugDump.h"
#endif
#include "NvmeSanitize.h"
/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Private Data Type Definitions *                                                  *
* *                                                                                *
***********************************************************************************/
/// @brief NVMe Admin Command structure - Set Features
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t FID:8;           ///< Feature Identifier (DW10 bits[7:0])
    uint32_t reserved10:23;   ///< Reserved (DW10 bits[30:8])
    uint32_t SV:1;            ///< Save (DW10 bits[31])
    uint32_t DW11;            ///< DW11 Feature-specific
    uint32_t reserved12[4];   ///< DW15..12

} NvmeAdminSetFeaturesCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminSetFeaturesCommand_t)==64, "NVMe command size shall be 64");

/***********************************************************************************
* *                                                                                *
* Private Function Proto-type Definitions *                                        *
* *                                                                                *
***********************************************************************************/
static Error_t AllocQueues(uint16_t funId, Dw11NumberOfQueues_t* pNqn, Dw0NumberOfQueues_t* pNqa);
static void    SetTemperatureThresholdValue(uint32_t dw11, Dw11TemperatureThreshold_t *temperatureThreshold);
static Error_t EnableWriteCache(uint32_t fid, uint32_t dw11);

static Error_t HostControlledThermalManagementHandler(const Dw11HostControlledThermalManagement_t *pHctm);
static Error_t SetCommandArbitration(uint16_t fid, uint32_t burst, uint32_t lpw, uint32_t mpw, uint32_t hpw);
static Error_t CheckIoQueueCreated(void);
static Error_t SetInterruptConfiguration(uint16_t fid, uint32_t vector, uint32_t disable);
static Error_t SetNsWriteProtectConfig(uint32_t nsid, Dw11NamespaceWriteProtectionConfig_t* dw11);
static Error_t SendNsAttr(uint32_t nsId, uint32_t nsAttr);
static void    SetSchedulingDomain(bool isConfig, uint32_t value);
static Error_t AddOrReplaceEntryOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue);
static Error_t DeleteEntryMultipleOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue);
static Error_t AddEntryMultipleOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue);
static Error_t SetFeatureHostMetadata(uint32_t nsid, uint32_t featureId, uint32_t dw11, HostMetadataDataStructure_t* pSetHostMetadata);
static void    OnSetFeaturesDataTransferDone(void* pCmd);
static void    SetErrorRecoveryValue(uint32_t dw11, NvmeFeatures_t *featureValue, uint32_t nsid);
static void    SetTimeStamp(HostAdminCmdCtx_t* pHcmdQ, uint32_t SV);
static void    TimeStampTransferDone(void* pCmd);
static void    SetHostControlThermalAttribute(uint32_t isEnable, uint32_t mt1Temp, uint32_t mt2Temp);
static void    SetPowerState(uint32_t stateLevel);
#if (CO_SUPPORT_ERROR_INJECTION == TRUE)
static void    ErrorInjectionDone(IpcAdminStatusEntry_t* pEntry);
#endif
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
static void    SetOPCLatencyMonitorFeature(HostAdminCmdCtx_t* pHcmdQ, uint32_t SV);
void FeatureOPCLatencyMonitorCompletion(void* pIpcEntry);
#endif
/***********************************************************************************
* *                                                                                *
* Data declaration: Private or Public *                                            *
* *                                                                                *
***********************************************************************************/
// vendor specific strings for the Element Types of the Enhanced Controller Metadata/Controller Metadata
// TODO : update the following temporary vendor specific strings
DRAM_DATA uint8_t strVsCntlrMdEtOSControllerName[]                        = "Operating System Controller Name";
DRAM_DATA uint8_t strVsCntlrMdEtOSDriverName[]                            = "Operating System Driver Name";
DRAM_DATA uint8_t strVsCntlrMdEtOSDriverVersion[]                         = "Operating System Driver Version";
DRAM_DATA uint8_t strVsCntlrMdEtPreBootControllerName[]                   = "Pre-boot Controller Name";
DRAM_DATA uint8_t strVsCntlrMdEtPreBootDriverName[]                       = "Pre-boot Driver Name";
DRAM_DATA uint8_t strVsCntlrMdEtPreBootDriverVersion[]                    = "Pre-boot Driver Version";
DRAM_DATA uint8_t strVsCntlrMdEtSystemProcessorModel[]                    = "System Processor Model";
DRAM_DATA uint8_t strVsCntlrMdEtChipsetDriverName[]                       = "Chipset Driver Name";
DRAM_DATA uint8_t strVsCntlrMdEtChipsetDriverVersion[]                    = "Chipset Driver Version";
DRAM_DATA uint8_t strVsCntlrMdEtOSNameAndBuild[]                          = "Operating System Name and Build";
DRAM_DATA uint8_t strVsCntlrMdEtSystemProductName[]                       = "System Product Name";
DRAM_DATA uint8_t strVsCntlrMdEtFirmwareVersion[]                         = "Firmware Version";
DRAM_DATA uint8_t strVsCntlrMdEtOSDriverFilename[]                        = "Operating System Driver Filename";
DRAM_DATA uint8_t strVsCntlrMdEtDisplayDriverName[]                       = "Display Driver Name";
DRAM_DATA uint8_t strVsCntlrMdEtDisplayDriverVersion[]                    = "Display Driver Version";
DRAM_DATA uint8_t strVsCntlrMdEtHostDeterminedFailureRecord[]             = "Host-Determined Failure Record";

// vendor specific strings for the Element Types of the Namespace Metadata
DRAM_DATA uint8_t strVsNsMdEtOSNamespaceName[]                            = "Operating System Namespace Name";
DRAM_DATA uint8_t strVsNsMdEtPreBootNamespaceName[]                       = "Pre-boot Namespace Name";
DRAM_DATA uint8_t strVsNsMdEtOSNamespaceNameQualifier1[]                  = "Operating System Namespace Name Qualifier 1";
DRAM_DATA uint8_t strVsNsMdEtOSNamespaceNameQualifier2[]                  = "Operating System Namespace Name Qualifier 2";

DRAM_DATA MetadataElementDescriptor_t vsCntlrMdEtDescriptorTbl[] =
{
//======================================================================================================================
//   Element Header,                                                                                                             Element Value
//======================================================================================================================
    {.EH = {.ET = cCntlrMdEtReserved,                    .ER = 0, .ELEN = 0},    NULL},
    {.EH = {.ET = cCntlrMdEtOSControllerName,            .ER = 0, .ELEN = sizeof(strVsCntlrMdEtOSControllerName)},               strVsCntlrMdEtOSControllerName},
    {.EH = {.ET = cCntlrMdEtOSDriverName,                .ER = 0, .ELEN = sizeof(strVsCntlrMdEtOSDriverName)},                   strVsCntlrMdEtOSDriverName},
    {.EH = {.ET = cCntlrMdEtOSDriverVersion,             .ER = 0, .ELEN = sizeof(strVsCntlrMdEtOSDriverVersion)},                strVsCntlrMdEtOSDriverVersion},
    {.EH = {.ET = cCntlrMdEtPreBootControllerName,       .ER = 0, .ELEN = sizeof(strVsCntlrMdEtPreBootControllerName)},          strVsCntlrMdEtPreBootControllerName},
    {.EH = {.ET = cCntlrMdEtPreBootDriverName,           .ER = 0, .ELEN = sizeof(strVsCntlrMdEtPreBootDriverName)},              strVsCntlrMdEtPreBootDriverName},
    {.EH = {.ET = cCntlrMdEtPreBootDriverVersion,        .ER = 0, .ELEN = sizeof(strVsCntlrMdEtPreBootDriverVersion)},           strVsCntlrMdEtPreBootDriverVersion},

    {.EH = {.ET = cCntlrMdEtSystemProcessorModel,        .ER = 0, .ELEN = sizeof(strVsCntlrMdEtSystemProcessorModel)},           strVsCntlrMdEtSystemProcessorModel},
    {.EH = {.ET = cCntlrMdEtChipsetDriverName,           .ER = 0, .ELEN = sizeof(strVsCntlrMdEtChipsetDriverName)},              strVsCntlrMdEtChipsetDriverName},
    {.EH = {.ET = cCntlrMdEtChipsetDriverVersion,        .ER = 0, .ELEN = sizeof(strVsCntlrMdEtChipsetDriverVersion)},           strVsCntlrMdEtChipsetDriverVersion},
    {.EH = {.ET = cCntlrMdEtOSNameAndBuild,              .ER = 0, .ELEN = sizeof(strVsCntlrMdEtOSNameAndBuild)},                 strVsCntlrMdEtOSNameAndBuild},
    {.EH = {.ET = cCntlrMdEtSystemProductName,           .ER = 0, .ELEN = sizeof(strVsCntlrMdEtSystemProductName)},              strVsCntlrMdEtSystemProductName},
    {.EH = {.ET = cCntlrMdEtFirmwareVersion,             .ER = 0, .ELEN = sizeof(strVsCntlrMdEtFirmwareVersion)},                strVsCntlrMdEtFirmwareVersion},
    {.EH = {.ET = cCntlrMdEtOSDriverFilename,            .ER = 0, .ELEN = sizeof(strVsCntlrMdEtOSDriverFilename)},               strVsCntlrMdEtOSDriverFilename},
    {.EH = {.ET = cCntlrMdEtDisplayDriverName,           .ER = 0, .ELEN = sizeof(strVsCntlrMdEtDisplayDriverName)},              strVsCntlrMdEtDisplayDriverName},
    {.EH = {.ET = cCntlrMdEtDisplayDriverVersion,        .ER = 0, .ELEN = sizeof(strVsCntlrMdEtDisplayDriverVersion)},           strVsCntlrMdEtDisplayDriverVersion},
    {.EH = {.ET = cCntlrMdEtHostDeterminedFailureRecord, .ER = 0, .ELEN = sizeof(strVsCntlrMdEtHostDeterminedFailureRecord)},    strVsCntlrMdEtHostDeterminedFailureRecord},
};

DRAM_DATA MetadataElementDescriptor_t vsNsMdEtDescriptorTbl[] =
{
//======================================================================================================================
//   Element Header,                                                                                                             Element Value
//======================================================================================================================
    {.EH = {.ET = cNsMdEtReserved,                       .ER = 0, .ELEN = 0},    NULL},
    {.EH = {.ET = cNsMdEtOSNamespaceName,                .ER = 0, .ELEN = sizeof(strVsNsMdEtOSNamespaceName)},                   strVsNsMdEtOSNamespaceName},
    {.EH = {.ET = cNsMdEtPreBootNamespaceName,           .ER = 0, .ELEN = sizeof(strVsNsMdEtPreBootNamespaceName)},              strVsNsMdEtPreBootNamespaceName},
    {.EH = {.ET = cNsMdEtOSNamespaceNameQualifier1,      .ER = 0, .ELEN = sizeof(strVsNsMdEtOSNamespaceNameQualifier1)},         strVsNsMdEtOSNamespaceNameQualifier1},
    {.EH = {.ET = cNsMdEtOSNamespaceNameQualifier2,      .ER = 0, .ELEN = sizeof(strVsNsMdEtOSNamespaceNameQualifier2)},         strVsNsMdEtOSNamespaceNameQualifier2},
};

DRAM_DATA HostMetadataDataStructure_t gHostMetadataBuffer;
DRAM_DATA HostMetadataDataStructure_t gCurrentControllerMetadata;
DRAM_DATA HostMetadataDataStructure_t gCurrentNamespaceMetadata[NVME_NUM_OF_NAMESPACES];
DRAM_DATA HostMetadataDataStructure_t gDefaultControllerMetadata;
DRAM_DATA HostMetadataDataStructure_t gDefaultNamespaceMetadata[NVME_NUM_OF_NAMESPACES];

DRAM_DATA NvmeFeatures_t currentFeatureValue;
DRAM_DATA NvmeFeatures_t savedFeatureValue;

DRAM_DATA NvmeFeatures_t defaultFeatureValue =
{
    .arbitration =
    {
        .AB        = 0,
        .reserved3 = 0,
        .LPW       = 0x0f,
        .MPW       = 0x1f,
        .HPW       = 0x3f,
    },

    .powerManagement =
    {
        .PS        = (uint32_t)cPsHighActive,
        .WH        = 0,
        .reserved8 = 0,
    },

    .lbaRangeType =
    {
        .NUM       = 0,
        .reserved6 = 0,
    },

    .temperatureThreshold =
    {
        { .TMPTH = 0x157,  .TMPSEL = (uint32_t)cCompositeTemperature,        .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0xFD,   .TMPSEL = (uint32_t)cCompositeTemperature,        .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },  //Moet feature 0303

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor1, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor1, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor2, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor2, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor3, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor3, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor4, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor4, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor5, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor5, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor6, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor6, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor7, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor7, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },

        { .TMPTH = 0xFFFF, .TMPSEL = (uint32_t)cTemperatureThresholdSensor8, .THSEL = (uint32_t)cOverTemperatureThreshold,  .reserved10 = 0, },
        { .TMPTH = 0,      .TMPSEL = (uint32_t)cTemperatureThresholdSensor8, .THSEL = (uint32_t)cUnderTemperatureThreshold, .reserved10 = 0, },
    },

    .errorRecovery =
    {
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, },
        {.TLER       = 0, .DULBE      = 0, .reserved17 = 0, }
    },

    .volatileWriteCache =
    {
        .WCE       = 1,
        .reserved1 = 0,
    },

    .numberOfQueues =
    {
        {.NSQA = NUMBER_OF_FW_IO_QUEUE - 1, .NCQA = NUMBER_OF_FW_IO_QUEUE - 1, },
      /*{.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },
        {.NSQA = 0                        , .NCQA = 0                        , },*/
    },

    .interruptCoalescing =
    {
        .THR        = 0,
        .TIME       = 0,
        .reserved16 = 0,
    },

    .interruptVectorConfiguration =
    {
        .IV         = 0,
        .CD         = 0,
        .reserved17 = 0,
    },

    .writeAtomicityNormal =
    {
        .DN        = 0,
        .reserved1 = 0,
    },

    .asynchronousEventConfiguration =
    {
        .SMARTHealthCriticalWarnings = 0x1F,
        .NamespaceAttributeNotices   = 1,
        .FirmwareActivationNotices   = 1,
        .TelemetryLogNotices         = 0,
        .LbaStatusInfoNotices        = 0,
        .reserved15                  = 0,
    },

    .autonomousPowerStateTransition =
    {
        .APSTE     = 0,
        .reserved1 = 0,
    },

    .hostControlledThermalManagement =
    {
        .TMT2 = THERMAL_THROTTLING_THRESHOLD_2 + 273,
        .TMT1 = THERMAL_THROTTLING_THRESHOLD_1 + 273,
    },

    .lbaStatusInfoAttr =
    {
        .LSIRI = 0xFFFF,
        .LSIPI = 0xFFFF,
    },

    .schedulingDomainConfiguration =
    {
        { .SchedulingDomain = 0, .reserved2 = 0, .SuspendEnable = 1, .Weight = 0, .MaximumVirtualCredit = 1000, },
        { .SchedulingDomain = 1, .reserved2 = 0, .SuspendEnable = 1, .Weight = 0, .MaximumVirtualCredit = 1000, },
        { .SchedulingDomain = 2, .reserved2 = 0, .SuspendEnable = 1, .Weight = 0, .MaximumVirtualCredit = 1000, },
        { .SchedulingDomain = 3, .reserved2 = 0, .SuspendEnable = 1, .Weight = 0, .MaximumVirtualCredit = 1000, },
    },

    .schedulingDomainAssignment =
    {
        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 1,   },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 2,   },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 3,   },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 4,   },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 5,   },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 6,   },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 7,   },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 8,   },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 9,   },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 10,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 11,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 12,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 13,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 14,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 15,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 16,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 17,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 18,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 19,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 20,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 21,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 22,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 23,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 24,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 25,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 26,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 27,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 28,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 29,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 30,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 31,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 32,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 33,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 34,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 35,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 36,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 37,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 38,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 39,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 40,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 41,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 42,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 43,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 44,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 45,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 46,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 47,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 48,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 49,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 50,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 51,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 52,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 53,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 54,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 55,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 56,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 57,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 58,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 59,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 60,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 61,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 62,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 63,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 64,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 65,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 66,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 67,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 68,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 69,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 70,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 71,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 72,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 73,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 74,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 75,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 76,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 77,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 78,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 79,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 80,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 81,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 82,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 83,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 84,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 85,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 86,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 87,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 88,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 89,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 90,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 91,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 92,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 93,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 94,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 95,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 96,  },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 97,  },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 98,  },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 99,  },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 100, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 101, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 102, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 103, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 104, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 105, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 106, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 107, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 108, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 109, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 110, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 111, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 112, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 113, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 114, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 115, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 116, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 117, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 118, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 119, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 120, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 121, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 122, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 123, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 124, },

        { .SchedulingDomain = 0, .reserved2 = 0, .QID = 125, },
        { .SchedulingDomain = 1, .reserved2 = 0, .QID = 126, },
        { .SchedulingDomain = 2, .reserved2 = 0, .QID = 127, },
        { .SchedulingDomain = 3, .reserved2 = 0, .QID = 128, },
    },
    .OPCLatencyMonitor =
    {
        .ActiveBucketTimerThreshold = 0x7E0,
        .ActiveThresholdA = LATENCY_MONITOR_THRAINIT,
        .ActiveThresholdB = LATENCY_MONITOR_THRBINIT,
        .ActiveThresholdC = LATENCY_MONITOR_THRCINIT,
        .ActiveThresholdD = LATENCY_MONITOR_THRDINIT,
        .ActiveLatencyConfig =LATENCY_MONITOR_CONFIGINIT,
        .ActiveLatencyMinimumWindow = LATENCY_MONITOR_MINIMUMWINDOWINIT,
        .DebugLogTriggerEnable = LATENCY_MONITOR_TRIGGERINIT,
        .DiscardDebugLog = 0x0,
        .LatencyMonitorFeatureEnable = 0x1
    }
};

IDS_DATA const FeatureCapability_t supportedFeatureCapability[(uint32_t)cNumberOfSupportedFeatureIds] =
{   //     saveable,     NSspecific,    changeable, reserved, support
    {         false,          false,         false,        0,    0},
    {         false,          false,          true,        0,    1},     // FID=1,  Arbitration burst AB=3, LPW=2, MPW=2, HPW=2
    {          true,          false,          true,        0,    1},     // FID=2,  Power management
    {         false,          false,          true,        0,    0},     // FID=3,  LBA Range Type
    {         false,          false,          true,        0,    1},     // FID=4,  Temperature threshold
    {         false,           true,          true,        0,    1},     // FID=5,  Error Recovery
    {         false,          false,          true,        0,    0},     // FID=6,  Volatile write cache
    {         false,          false,          true,        0,    1},     // FID=7,  Number of queues
    {         false,          false,          true,        0,    1},     // FID=8,  Interrupt Coalescing
    {         false,          false,          true,        0,    1},     // FID=9,  Interrupt Vector Configuration
    {         false,          false,          true,        0,    1},     // FID=A,  Write Atomicity
    {          true,          false,          true,        0,    1},     // FID=B,  Asynchronous Event Configuration
    {         false,          false,          true,        0,    0},     // FID=C,  Autonomous Power State Transition
    {         false,          false,          true,        0,    0},     // FID=D,  Host Memory Buffer
    {         false,          false,          true,        0,    1},     // FID=E,  Timestamp
    {         false,          false,          true,        0,    0},     // FID=F,  Keep Alive Timer
    {          true,          false,          true,        0,    CO_SUPPORT_THERMAL_MANAGEMENT},  // FID=10, Host Controlled Thermal Management
    [cLbaStatusInformationAttributes]=
    {         false,          false,          true,        0,    CO_SUPPORT_GET_LBA_STATUS},      // FID=15, LBA Status Information Attributes
    #if (NVME_MAJOR_VER_NUM > 1) // NVMe spec revision 2.0 or later
    [cEnhancedControllerMetadata]=
    {         false,          false,          true,        0,    1},     // FID=0x7D, Enhanced Controller Metadata
    #else
    [cEnhancedControllerMetadata]=
    {         false,          false,          true,        0,    0},     // FID=0x7D, Enhanced Controller Metadata
    #endif
    [cControllerMetadata]=
    {         false,          false,          true,        0,    1},     // FID=0x7E, Controller Metadata
    [cNamespaceMetadata]=
    {         false,          true,           true,        0,    1},     // FID=0x7F, Namespace Metadata
#if CO_SUPPORT_NAMESPACE_WRITE_PROTECTION
    [cNamespaceWriteProtectionConfig]=
    {         false,          true,           true,        0,    1},     // FID=0x84, Namespace Write Protection
#endif
    [cOPCLatencyMonitor]=
    {         true,           false,          true,        0,    CO_SUPPORT_OCP_LATENCYMON},
#if CO_SUPPORT_HOST_IF_FEATURE
    [cSchedulingDomainConfiguration]=
    {         false,          false,          true,        0,    1},     // FID=0xD0, Scheduling Domain Configuration
    [cSchedulingDomainAssignment]=
    {         false,          false,          true,        0,    1},     // FID=0xD1, Scheduling Domain Assignment
    [cDoorbellStride]=
    {         true,           false,          true,        0,    1},     // FID=0xD3, Doorbell Stride
    [cDefaultStreamAssignment]=
    {         false,          false,          true,        0,    CO_SUPPORT_STREAM_DIRECTIVE},     // FID=0xD4, Default Stream Assignment
    [cErrorInjection]=
    {         false,          false,          true,        0,    CO_SUPPORT_ERROR_INJECTION},     // FID=0xD5, Error Injection
#endif
};
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
DRAM_DATA uint32_t OPCLatencyMonitorSV = FALSE;
#endif

#define FEATURE_TAG         0x46454100    // 'FEA' 0
/***********************************************************************************
* *                                                                                *
* Imported Data Proto-type Without Header Include *                                *
* *                                                                                *
***********************************************************************************/
#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern tOPCLatencyMon_LOG gAdminOPCLatencyMonitorlog;
extern tOPCLatencyMonFlush_LOG gAdminOPCLatencyMonitorFlushlog;
#endif
extern HostAdminCmdCtx_t gMiAdminCmd[cMaxPortType];
/***********************************************************************************
* *                                                                                *
* Imported Function Proto-type Without Header Include *                            *
* *                                                                                *
***********************************************************************************/
extern bool NvmeCmd_GetWriteCacheInfo(uint32_t fid);
extern void SetupWriteCache(void* pIpcEntry);
extern Error_t SendWriteCacheRequest(uint32_t fid, bool enable);
#if CO_SUPPORT_VIRTUALIZATION
extern uint32_t Nvme_GetNumberOfQueuePerFunc(uint32_t funId, bool IsVIResource);
#else
extern uint32_t Nvme_GetNumberOfQueuePerFunc(void);
#endif
extern uint64_t GetCurTimeStamp(uint8_t time);
extern void UpdatePersistentTimestampEvent(uint64_t preTimestamp);

extern void CriticalWarningCheck(void);

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
extern Error_t SendLatencyMonIpcc(uint8_t LatencyMonOption);
#endif
/***********************************************************************************
* *                                                                                *
* Public Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/

void NvmeCmd_SetFeaturesCallBack(void* pIpcEntry)
{
    NvmeAdminSetFeaturesCommand_t * pHostCmd = REINTERPRET_CAST(NvmeAdminSetFeaturesCommand_t *, NvmeCmd_GetAdminCmdPointer());
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pIpcEntry;
    Debug_Log(cLogNvme, cLogInfo,("NvmeCmd_SetFeaturesCallBack P0:%x P1:%x\n", pIpcStsEntry->param0, pIpcStsEntry->param1));
    // NvmeCmd_AdminComplete(pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);


    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief Set Features - Init
**/
//-----------------------------------------------------------------------------
void NvmeCmd_SetFeatures_Init(uint8_t init)
{
    uint8_t i;
    uint32_t nsid0 = 0;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t*) HW_DDR_M7DP_ADDR;

    Debug_Log(cLogNvme, cLogInfo,("[ADMI] %s sysTag:%x, feaTag:%x\n", "SetFeatures_Init", SYSINFO->d.NVMeData.d.Feature.Tag, FEATURE_TAG));

    defaultFeatureValue.temperatureThreshold[0].TMPTH = pDeviceproperty->thermalManager.warningCompositeTemperatureThreshold + 273;

    if (SYSINFO->d.NVMeData.d.Feature.Tag != FEATURE_TAG)
    {
        MEM_COPY(&savedFeatureValue, &defaultFeatureValue, sizeof(NvmeFeatures_t));

        SYSINFO->d.NVMeData.d.Feature.SaveFeature[cPowerManagement]                = defaultFeatureValue.powerManagement.value;
        SYSINFO->d.NVMeData.d.Feature.SaveFeature[cAsynchronousEventConfiguration] = defaultFeatureValue.asynchronousEventConfiguration.value;
        SYSINFO->d.NVMeData.d.Feature.ThermalManagement                            = defaultFeatureValue.hostControlledThermalManagement.value;

        SYSINFO->d.NVMeData.d.Feature.Tag = FEATURE_TAG;
        SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
    }
    else
    {
        MEM_COPY(&savedFeatureValue, &defaultFeatureValue, sizeof(NvmeFeatures_t));
        savedFeatureValue.powerManagement.value                         = SYSINFO->d.NVMeData.d.Feature.SaveFeature[cPowerManagement];
        savedFeatureValue.asynchronousEventConfiguration.value          = SYSINFO->d.NVMeData.d.Feature.SaveFeature[cAsynchronousEventConfiguration];
        savedFeatureValue.NamespaceWriteProtectionConfig.state          = SYSINFO->d.NVMeData.d.Feature.writeProtect;
        savedFeatureValue.hostControlledThermalManagement.value         = SYSINFO->d.NVMeData.d.Feature.ThermalManagement;

        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        savedFeatureValue.OPCLatencyMonitor.ActiveBucketTimerThreshold  = SYSINFO->d.NVMeData.d.Feature.ActiveBucketTimerThreshold;
        savedFeatureValue.OPCLatencyMonitor.ActiveThresholdA            = SYSINFO->d.NVMeData.d.Feature.ActiveThresholdA;
        savedFeatureValue.OPCLatencyMonitor.ActiveThresholdB            = SYSINFO->d.NVMeData.d.Feature.ActiveThresholdB;
        savedFeatureValue.OPCLatencyMonitor.ActiveThresholdC            = SYSINFO->d.NVMeData.d.Feature.ActiveThresholdC;
        savedFeatureValue.OPCLatencyMonitor.ActiveThresholdD            = SYSINFO->d.NVMeData.d.Feature.ActiveThresholdD;
        savedFeatureValue.OPCLatencyMonitor.ActiveLatencyConfig         = SYSINFO->d.NVMeData.d.Feature.ActiveLatencyConfig;
        savedFeatureValue.OPCLatencyMonitor.ActiveLatencyMinimumWindow  = SYSINFO->d.NVMeData.d.Feature.ActiveLatencyMinimumWindow;
        savedFeatureValue.OPCLatencyMonitor.DebugLogTriggerEnable       = SYSINFO->d.NVMeData.d.Feature.DebugLogTriggerEnable;
        savedFeatureValue.OPCLatencyMonitor.DiscardDebugLog             = SYSINFO->d.NVMeData.d.Feature.DiscardDebugLog;
        savedFeatureValue.OPCLatencyMonitor.LatencyMonitorFeatureEnable = SYSINFO->d.NVMeData.d.Feature.LatencyMonitorFeatureEnable;
        #endif
        #if (CO_SUPPORT_FEATURE_TIMESTAMP)
        //smNvmeTimeStamp.all = 0;
        if (init == TRUE)
        {
            smNvmeTimeStamp.all = 0;
            smNvmeTimeStamp.field.time = HalTimer_GetElapsedTimeMsec(smTimeStampMs);
        }
        /*else  // mark OCP2.5 NVMe-OPT-4
        {
            #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
            UpdatePersistentTimestampEvent(GetCurTimeStamp(0));
            #endif
        }*/

        /*if (SYSINFO->d.NVMeData.d.Feature.timeStampSV)
        {
            smNvmeTimeStamp.field.time = ((uint64_t)SYSINFO->d.NVMeData.d.Feature.timeStampFeat_H << 32) +
                                          (uint64_t)SYSINFO->d.NVMeData.d.Feature.timeStampFeat_L +
										  (uint64_t)smNvmeTimeStamp.field.time;
        }*/
        Debug_Log(cLogNvme, cLogAllLevels, ("Init TimeStamp:%x_%x\n", U64_TO_U32_H(smNvmeTimeStamp.all), U64_TO_U32_L(smNvmeTimeStamp.all)));
        #endif

        for(nsid0 = 0; nsid0 < gNvmeIfMgr.NsMgr.allocatedNsCnt; nsid0++)
        {
            if((gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.state == WriteProtectUntilPowerCycle) && (init))
            {
                //TODO: need to consider multi-namespace
                gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.state = NoWriteProtect;
                gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.enable = FALSE;
                NsManagement_SendNsInfo(cNsMgrOpcSetNsWriteProtect, cNsMgrSetWPState, nsid0);
            }
			#if CO_SUPPORT_STREAM_DIRECTIVE
            smDirectiveMgr.defaultstream[nsid0] = 0;
			#endif
        }
    }
    MEM_COPY(&currentFeatureValue, &savedFeatureValue, sizeof(NvmeFeatures_t));
    HalNvme_StsmDisAllInterruptVectorCoalescing();

    MEM_CLR(&gHostMetadataBuffer, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(&gCurrentControllerMetadata, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(gCurrentNamespaceMetadata, sizeof(HostMetadataDataStructure_t) * NVME_NUM_OF_NAMESPACES);
    MEM_CLR(&gDefaultControllerMetadata, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(gDefaultNamespaceMetadata, sizeof(HostMetadataDataStructure_t) * NVME_NUM_OF_NAMESPACES);

    // iol 20.0d 1.4.11
    for(i = 0; i < NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION; i++)
    {
        currentFeatureValue.allocQueFlag[i] = false;
    }
    #if CO_SUPPORT_THERMAL_MANAGEMENT
    if ((savedFeatureValue.hostControlledThermalManagement.TMT2) && (savedFeatureValue.hostControlledThermalManagement.TMT1))
    {
        SetHostControlThermalAttribute(1, savedFeatureValue.hostControlledThermalManagement.TMT1 - 273, savedFeatureValue.hostControlledThermalManagement.TMT2 - 273);
    }
    else
    {
        SetHostControlThermalAttribute(0, 0, 0);
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief Set Features - Admin 09h

    @param[in]  pHostCmd   Host command queue pointer

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_SetFeatures(HostAdminCmdCtx_t* pHostCmd)
{
    NvmeAdminSetFeaturesCommand_t* pNvmeAdminCmd;
    NvmeSdb_t*                     pNvmeAdminCmdStatus   = &pHostCmd->sdb;
    void*                          pDataBuffer  = NULL;
    uint32_t                       transferSize = 0;
    uint32_t                       nsId;
    uint16_t                       funId = NVME_GET_FUNCTION_INDEX(pHostCmd->ctx.cmdId);
    MsgMi_t                        pMsg;
    NvmeSdb_t*                     miSdb;

    if (pHostCmd->miFlag)
    {
        gMiAdminXferType = pHostCmd->miXferType;
        uint8_t bufIndex = (pHostCmd->miXferType*cMaxPortType)+(pHostCmd->miCmdSlot);
        pNvmeAdminCmd = (NvmeAdminSetFeaturesCommand_t *)&smMiAdmin64Byte[bufIndex];
        if (pNvmeAdminCmd->FID == cErrorInjection) gMiAdminInfo[gMiAdminXferType].isMiErrorInject = TRUE;
    }
    else
        pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSetFeaturesCommand_t *, NvmeCmd_GetAdminCmdPointer());

    nsId = pNvmeAdminCmd->DW9_0.NSID;

    Debug_Log(cLogNvme, cLogInfo,("[CMD ] %s funId=0x%X FID=0x%2X NSID=0x%X SV=0x%1X DW11=0x%X\n", "SetFeature", funId, pNvmeAdminCmd->FID, nsId, pNvmeAdminCmd->SV, pNvmeAdminCmd->DW11));
    
    if (!CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone))
    {
        bool bTimeout = FALSE;
        Debug_Log(cLogNvme, cLogInfo,("[CMD ][Bert] SetFeature wait 3s before Lut done\n"));
        Mrvl_WaitUntil((CHK_INIT_BMP(CPU_FUNC_LUT_MAIN, cInitBmpLutDone)), 3*1000000, &bTimeout);
    }

    if (smSrsVucInfo.operationMode == ADMIN_MODE)
    {
        if ((pNvmeAdminCmd->FID != cArbitration)         && (pNvmeAdminCmd->FID != cNumberOfQueues) &&
            (pNvmeAdminCmd->FID != cInterruptCoalescing) && (pNvmeAdminCmd->FID != cInterruptVectorConfiguration))
        {
            pHostCmd->ctx.error = Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            return;
        }
    }

    if ((pNvmeAdminCmd->FID == cNamespaceWriteProtectionConfig) && (gSanitizeMgr.sstatus == SAN_STATUS_OPERATION))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cSanitizeInProgress, NO_MORE_STATUS_INFO, MAY_RETRY);
        return;
    }

    // check invalid FID
    if ((pNvmeAdminCmd->FID >= cNumberOfSupportedFeatureIds) ||
        (!supportedFeatureCapability[pNvmeAdminCmd->FID].support))
    {
        pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    // if fid is not a changeable feature, return here with error code
    if (!supportedFeatureCapability[pNvmeAdminCmd->FID].changeable)
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cFeatureNotChangeable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((pNvmeAdminCmd->SV) && (!supportedFeatureCapability[pNvmeAdminCmd->FID].saveable))
    {
        pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cFeatureIdentifierNotSaveable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return;
    }

    if ((!supportedFeatureCapability[pNvmeAdminCmd->FID].NSspecific) &&
        (nsId != 0) && (nsId != 0xFFFFFFFF))
    {
        if (nsId <= SUP_NUM_OF_NAMESPACES)
        {
            pHostCmd->ctx.error = Nvme_MakeCommandSpecificErrorCode(cFeatureNotNamespaceSpecific, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else
        {
            pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        return;
    }
    else if (supportedFeatureCapability[pNvmeAdminCmd->FID].NSspecific)
    {
        if (nsId != 0xFFFFFFFF)
        {
            if ((nsId == 0) || (nsId > SUP_NUM_OF_NAMESPACES))
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
            else if (!gNvmeIfMgr.NsMgr.ns[nsId - 1].Attach)
            {
                pHostCmd->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                return;
            }
        }
    }




    pHostCmd->ctx.error = NvmeCmd_SetFeaturesHandler(pHostCmd, funId, pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, (uint32_t *)(&pNvmeAdminCmd->reserved12[0]), &pNvmeAdminCmdStatus->DW0, &pDataBuffer, &transferSize, &pNvmeAdminCmd->DW11, pNvmeAdminCmd->SV);

    if ((pDataBuffer != NULL) && (transferSize > 0) && !(pHostCmd->miFlag))
    {
        // handle data-out protocol here for some of the feature with data
        pHostCmd->ctx.attr.b.xferDir = cXferH2d;
        HostProtocol_TransferAdminData(pHostCmd, pDataBuffer, transferSize, cNoAutoFreeBuffer, &OnSetFeaturesDataTransferDone);
        Debug_Log(cLogHostNonRw, cLogAllLevels,("need Xfer !!!\n"));
    }

    if (pHostCmd->ctx.error == cEcNoError)
    {
        NvmeCmd_SetFeaturesValue(funId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, &currentFeatureValue, pNvmeAdminCmd->DW9_0.NSID);

        if (((pNvmeAdminCmd->SV) && (supportedFeatureCapability[pNvmeAdminCmd->FID].saveable)) || (pNvmeAdminCmd->FID == cNamespaceWriteProtectionConfig))
        {
            NvmeCmd_SetFeaturesValue(funId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, &savedFeatureValue, pNvmeAdminCmd->DW9_0.NSID);
            if ((pNvmeAdminCmd->FID == cPowerManagement) ||
                (pNvmeAdminCmd->FID == cAsynchronousEventConfiguration))
            {
                SYSINFO->d.NVMeData.d.Feature.SaveFeature[pNvmeAdminCmd->FID] = pNvmeAdminCmd->DW11;
            }

            if(pNvmeAdminCmd->FID == cNamespaceWriteProtectionConfig)
            {
                SYSINFO->d.NVMeData.d.Feature.writeProtect = savedFeatureValue.NamespaceWriteProtectionConfig.state;
            }

            if (pNvmeAdminCmd->FID == cHostControlledThermalManagement)
            {
                SYSINFO->d.NVMeData.d.Feature.ThermalManagement = savedFeatureValue.hostControlledThermalManagement.value;
            }

            // InfoPage_Set(cInfoPage_hostFeatureAttribute, &savedFeatureValue);
            SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)NvmeCmd_SetFeaturesCallBack, FALSE);
            // pHostCmd->ctx.attr.b.overlapped = true;
        }
        #if CO_SUPPORT_STREAM_DIRECTIVE
        if (pNvmeAdminCmd->FID == cDefaultStreamAssignment)
        {
            SendDirective2Hp(pHostCmd, false);
        }
        #endif
    }

    if (pHostCmd->miFlag)
    {
        // MI admin command flow
        if ((pHostCmd->ctx.error == cEcNoError) && ((pNvmeAdminCmd->FID == cEnhancedControllerMetadata) || (pNvmeAdminCmd->FID == cControllerMetadata) || (pNvmeAdminCmd->FID == cNamespaceMetadata)))
        {
            pHostCmd->ctx.error = SetFeatureHostMetadata(nsId, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, (void*)&smMiAdminXferBuf);
        }

        if ((pHostCmd->ctx.error == cEcNoError) && (pNvmeAdminCmd->FID != cErrorInjection))
            TransferMiResp(pHostCmd, NULL, 0);
    }

}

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
DRAM_CODE Error_t NvmeCmd_SetFeaturesHandler(HostAdminCmdCtx_t* pHcmdQ, uint16_t functionId, uint32_t nsid, uint32_t featureId, uint32_t dw11, const uint32_t *pdw12to15, uint32_t* pDw0, void** ppDataBuffer, uint32_t* pTransferSize, uint32_t* pDw11, uint32_t SV)
{
    Error_t result = cEcNoError;
    uint32_t ErrRecoverDULBE;
    switch (featureId)
    {
        case cArbitration:
            result = SetCommandArbitration(functionId, (REINTERPRET_CAST(Dw11Arbitration_t*, &dw11))->AB,
                                                       (REINTERPRET_CAST(Dw11Arbitration_t*, &dw11))->LPW,
                                                       (REINTERPRET_CAST(Dw11Arbitration_t*, &dw11))->MPW,
                                                       (REINTERPRET_CAST(Dw11Arbitration_t*, &dw11))->HPW);
            ((Dw11Arbitration_t*)pDw11)->reserved3 = 0;
            break;

        case cPowerManagement:
        {
            uint32_t ps = (REINTERPRET_CAST(Dw11PowerManagement_t*, &dw11))->PS;
            uint32_t wh = (REINTERPRET_CAST(Dw11PowerManagement_t*, &dw11))->WH;
            if (ps >= CO_SUPPORT_POWER_STATE)
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            if (wh < 3 )
            {
                ((Dw11PowerManagement_t*)pDw11)->WH = wh;
                //PSD[ps].ACTP = wh;
            }
            else
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                //((Dw11PowerManagement_t*)pDw11)->WH = PSD[ps].ACTP;
            }
            if(ps < CO_SUPPORT_POWER_STATE && wh < 3)
            {
                SetPowerState(ps);
            }

            //((Dw11PowerManagement_t*)pDw11)->WH = defaultFeatureValue.powerManagement.WH;
            ((Dw11PowerManagement_t*)pDw11)->reserved8 = 0;
            *pDw0 = *pDw11;
            Debug_Log(cLogHost, cLogInfo, ("[ADMI]  Dw0:0x%X)\n", *pDw0));
            break;
        }
        case cTemperatureThreshold:
        {
            uint32_t thSelect  = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->THSEL;
            uint32_t tmpSelect = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->TMPSEL;

            if ((thSelect > (uint32_t)cUnderTemperatureThreshold) || ((tmpSelect > (uint32_t)cTemperatureThresholdSensor2) && (tmpSelect != (uint32_t)cAllImplementedTemperatureSensors)))
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        }
        case cErrorRecovery:
            //uint32_t TLER  = (REINTERPRET_CAST(Dw11ErrorRecovery_t*, &dw11))->TLER;
            ErrRecoverDULBE = (REINTERPRET_CAST(Dw11ErrorRecovery_t*, &dw11))->DULBE;
            // TODO: Add code here to support this feature set
            if (ErrRecoverDULBE == 1)
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;

        case cVolatileWriteCache:
            /*if (Cache_IsFeatureSupported(cCacheFeatureVolatileWriteCache))
            {
                Cache_EnableFeature(cCacheFeatureVolatileWriteCache, ((dw11 & 0x01) == 0x01));
            }
            else
            {
                result = Nvme_MakeCommandSpecificErrorCode(cFeatureNotChangeable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }*/
            result = EnableWriteCache(functionId, dw11);
            break;

        case cNumberOfQueues:
            result = AllocQueues(functionId, REINTERPRET_CAST(Dw11NumberOfQueues_t*, pDw11) , REINTERPRET_CAST(Dw0NumberOfQueues_t*, pDw0));
            Debug_Log(cLogHost, cLogInfo, ("[ADMI]  Dw0:0x%X\n", *pDw0));
            break;

        case cInterruptCoalescing:
            HalNvme_StsmSetIntrAggrThr(functionId, (REINTERPRET_CAST(Dw11InterruptCoalescing_t*, &dw11))->TIME * 100,
                                                   (REINTERPRET_CAST(Dw11InterruptCoalescing_t*, &dw11))->THR);
            ((Dw11InterruptCoalescing_t*)pDw11)->reserved16 = 0;
            break;

        case cInterruptVectorConfiguration:
            result = SetInterruptConfiguration(functionId, (REINTERPRET_CAST(Dw11InterruptConfiguration_t*, &dw11))->IV,
                                                           (REINTERPRET_CAST(Dw11InterruptConfiguration_t*, &dw11))->CD);
            ((Dw11InterruptConfiguration_t*)pDw11)->reserved17 = 0;
            break;

        case cWriteAtomicity:
             ((Dw11WriteAtomicity_t*)pDw11)->reserved1 = 0;
           break;

        case cAsynchronousEventConfiguration:
            #if (CO_SUPPORT_ENDURANCE == FALSE)
            if ((REINTERPRET_CAST(Dw11AsynchronousEventConfiguration_t*, &dw11))->EnduranceGroupEven)
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            #endif
            ((Dw11AsynchronousEventConfiguration_t*) (pDw11))->reserved15 = 0;
            ((Dw11AsynchronousEventConfiguration_t*) (pDw11))->value &= defaultFeatureValue.asynchronousEventConfiguration.value;

           break;

        case cAutonomousPowerStateTransition:
            // result = NvmePm_SetFeatureHandler((uint32_t)cAutonomousPowerStateTransition, dw11, ppDataBuffer, pTransferSize);
            break;

        case cHostMemoryBuffer:
            // result = NvmeHmb_SetFeaturesHandler(functionId, featureId, dw11, pdw12to15, pDw0, ppDataBuffer, pTransferSize);
            // if (result != cEcNoError)
            // {
            //     Debug_Log(cLogHostNonRw, cLogError, ("Call set feature hmb failed.\n"));
            // }
            break;
        case cTimestamp:
            SetTimeStamp(pHcmdQ, SV);
            break;


        case cHostControlledThermalManagement:
            result = HostControlledThermalManagementHandler(REINTERPRET_CAST(Dw11HostControlledThermalManagement_t*, &dw11));
            break;

        case cLbaStatusInformationAttributes:
        {
            uint32_t LSIRI = (REINTERPRET_CAST(Dw11LbaStatusInfoAttr_t*, &dw11))->LSIRI;
            if (LSIRI < defaultFeatureValue.lbaStatusInfoAttr.LSIPI)
            {
                ((Dw11LbaStatusInfoAttr_t*)pDw11)->LSIRI = defaultFeatureValue.lbaStatusInfoAttr.LSIPI;
            }
            ((Dw11LbaStatusInfoAttr_t*)pDw11)->LSIPI = defaultFeatureValue.lbaStatusInfoAttr.LSIPI;
            break;
        }
        case cLbaRangeType:
            // TODO: Add code here to support this feature set
            break;

        case cEnhancedControllerMetadata:
        case cControllerMetadata:
        case cNamespaceMetadata:
        {
            uint8_t EA = (REINTERPRET_CAST(SetFeaturesHostMetadataDw11_t*, &dw11))->EA;

            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));

            if (((EA == cEAAddOrReplaceEntry) && (featureId == cEnhancedControllerMetadata)) ||
                ((EA == cEAAddEntryMultiple) && (featureId != cEnhancedControllerMetadata)) ||
                (EA == cEAReserved) || (!(REINTERPRET_CAST(NvmeAdminCmd_t*, pHcmdQ->adminCmd.ADW))->PRP1_SGL))
            {
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                MEM_CLR(gAdminCmdResMgr.pAdminXferBuff, gAdminCmdResMgr.cAdminXferBuffSize);
                *ppDataBuffer = gAdminCmdResMgr.pAdminXferBuff;
                *pTransferSize = sizeof(HostMetadataDataStructure_t);
            }
            break;
        }
        case cNamespaceWriteProtectionConfig:
            if(nsid != 0xFFFFFFFF)
            {
                result = SetNsWriteProtectConfig(nsid, REINTERPRET_CAST(Dw11NamespaceWriteProtectionConfig_t*, &dw11));
            }
            else
            {
                //for (nsid = 1; nsid <= gNvmeIfMgr.NsMgr.allocatedNsCnt; nsid++)
                for (nsid = 1; nsid <= SUP_NUM_OF_NAMESPACES; nsid++)
                {
                    if (gNvmeIfMgr.NsMgr.ns[nsid-1].Create)
                    {
                        result = SetNsWriteProtectConfig(nsid, REINTERPRET_CAST(Dw11NamespaceWriteProtectionConfig_t*, &dw11));
                    }
                }
            }
            break;
        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        case cOPCLatencyMonitor:
            SetOPCLatencyMonitorFeature(pHcmdQ, SV);
            break;
        #endif
        case cSchedulingDomainConfiguration:
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));
            SetSchedulingDomain(1, dw11);
            break;

        case cSchedulingDomainAssignment:
            /**
                QID starts with 01h and shall not exceed the value reported in the Number of Queues
                feature for I/O Submission Queues (i.e., 128 in Bellrock1).
                If QID value is 0h or larger than Number of Queues, the controller returns an error of Invalid Field in Command.
            **/

            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));

            if ((((uint16_t)(dw11>>16)) == 0) || (((uint16_t)(dw11>>16)) > NUMBER_OF_FW_IO_QUEUE))
            {
                result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                SetSchedulingDomain(0, dw11);
            }

            break;

        case cDoorbellStride:
            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));
            if (((REINTERPRET_CAST(Dw11DoorbellStride_t*, &dw11))->DSTRD) > MAX_NVME_DOORBELL_STRIDE)
            {
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            SYSINFO->d.NVMeData.d.Feature.doorbellStride = dw11;
            SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, NULL, TRUE);
            break;

        #if CO_SUPPORT_STREAM_DIRECTIVE
        case cDefaultStreamAssignment:
            //if (nsid == 0xFFFFFFFF)
            //{
            //    return Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            //}
            //else
            {
                uint32_t stream = (REINTERPRET_CAST(Dw11DefaultStreamAssignment_t*, &dw11))->Physical_Stream_ID;
                for (nsid = 1; nsid <= 32; nsid++)
                {
                    smDirectiveMgr.defaultstream[nsid-1] = stream;
                }
            }
            ((Dw11DefaultStreamAssignment_t*) (pDw11))->reserved16 = 0;
           break;
        #endif

        #if CO_SUPPORT_ERROR_INJECTION
        case cErrorInjection:
            if (smSrsVucInfo.operationMode == ADMIN_MODE)
            {
                return Nvme_MakeMediaErrorCode(cVendorSpecificC2, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else if (smSrsVucInfo.operationMode == RO_MODE)
            {
                return Nvme_MakeMediaErrorCode(cVendorSpecificC0, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }

            Debug_Log(cLogHost, cLogInfo, ("fid(0x%X), dw11(0x%X)\n", featureId, dw11));
            uint8_t mode = (REINTERPRET_CAST(Dw11ErrorInjection_t*, &dw11))->transitionMode;

            if (mode == RO_MODE)
            {
                #if (SUPPORT_READ_ONLY_MODE)
                smReadOnly = TRUE;
                Debug_Log(cLogHost, cLogInfo, ("[ADMN] Force trigger read only mode\n"));
                Admin_EnterReadOnlyMode(TRUE);
                #endif
            }
            else if (mode == ADMIN_MODE)
            {
                DebugDump_InfoClear();
                DebugDump_Trigger(MAIN_STOP_ENTER_ADMIN_MOD, 0, 0,  __FILE__, __LINE__);
                smDebugFeature.cmdId           = pHcmdQ->intCmdId;
                smDebugFeature.pCallBack       = ErrorInjectionDone;
                if (!gMiAdminInfo[gMiAdminXferType].isMiErrorInject)
                {
                    pHcmdQ->ctx.attr.b.overlapped |= TRUE;
                    ADMIN_OVERLAP_REQ();
                }
            }
            else
            {
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            break;
        #endif
        default:
            result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            Debug_Log(cLogHost, cLogInfo, ("FID NOT SUPPORT:fid(0x%X), res(0x%X)\n", featureId, result));
            break;
    }

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Nvme Cmd set Features value setting

    @param[in]  featureId      The feature ID
    @param[in]  dw11           The feature command Dword 11
    @param[in]  featureValue   The feature value record buffer

    @return none
**/
//-----------------------------------------------------------------------------
void NvmeCmd_SetFeaturesValue(uint16_t functionId, uint32_t featureId, uint32_t dw11, NvmeFeatures_t *featureValue, uint32_t nsid)
{
    switch (featureId)
    {
        case cArbitration:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->arbitration)) = dw11;
            break;

        case cPowerManagement:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->powerManagement)) = dw11;
            break;

        case cLbaRangeType:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->lbaRangeType)) = dw11;
            break;

        case cTemperatureThreshold:
            SetTemperatureThresholdValue(dw11, featureValue->temperatureThreshold);
            break;

        case cErrorRecovery:
            SetErrorRecoveryValue(dw11, featureValue, nsid);
            break;

        case cVolatileWriteCache:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->volatileWriteCache)) = dw11;
            break;

        case cNumberOfQueues:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->numberOfQueues[functionId])) = dw11;
            break;

        case cInterruptCoalescing:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->interruptCoalescing)) = dw11;
            break;

        case cInterruptVectorConfiguration:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->interruptVectorConfiguration)) = dw11;
            break;

        case cWriteAtomicity:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->writeAtomicityNormal)) = dw11;
            break;

        case cAsynchronousEventConfiguration:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->asynchronousEventConfiguration)) = dw11;
            break;

        case cAutonomousPowerStateTransition:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->autonomousPowerStateTransition)) = dw11;
            break;

        case cHostControlledThermalManagement:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->hostControlledThermalManagement)) = dw11;
            break;

        case cLbaStatusInformationAttributes:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->lbaStatusInfoAttr)) = dw11;
            break;

        case cNamespaceWriteProtectionConfig:
             *(REINTERPRET_CAST(uint32_t*, &featureValue->NamespaceWriteProtectionConfig)) = dw11;
            break;
        #if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
        case cOPCLatencyMonitor:
            break;
        #endif
        case cSchedulingDomainConfiguration:
            // Configure parameters of Scheduling Domain
            *(REINTERPRET_CAST(uint32_t*, &featureValue->schedulingDomainConfiguration[((uint8_t)dw11)&0x03])) = dw11; // Indexed by Scheduling Domain (dw11[01:00])
            break;

        case cSchedulingDomainAssignment:
            // Configure Scheduling domain of I/O Submission
            *(REINTERPRET_CAST(uint32_t*, &featureValue->schedulingDomainAssignment[((uint16_t)((dw11>>16) - 1))&0xffff])) = dw11; //  Indexed by QID (dw11[31:16])
            break;

        #if CO_SUPPORT_STREAM_DIRECTIVE
        case cDefaultStreamAssignment:
            *(REINTERPRET_CAST(uint32_t*, &featureValue->defaultStreamAssignment[0])) = dw11; //nsid-1
            break;
        #endif

        default:
            break;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Set Tempreature Threshold Value

    @param[in]  dw11                   The feature command Dword 11
    @param[in]  temperatureThreshold   The temperatureThreshold value record buffer

    @return none
**/
//-----------------------------------------------------------------------------
static void SetTemperatureThresholdValue(uint32_t dw11, Dw11TemperatureThreshold_t *temperatureThreshold)
{
    uint32_t thSelect  = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->THSEL;
    uint32_t tmpSelect = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->TMPSEL;
    uint32_t tmpTh     = (REINTERPRET_CAST(Dw11TemperatureThreshold_t*, &dw11))->TMPTH;

    for (int item = 0; item < cNumberOfTempreatureThreshold; item++)
    {
        if ((temperatureThreshold[item].THSEL == thSelect) && (temperatureThreshold[item].TMPSEL == tmpSelect))
        {
            temperatureThreshold[item].TMPTH = tmpTh;
        }
        else if ((tmpSelect == (uint32_t)cAllImplementedTemperatureSensors) && (temperatureThreshold[item].THSEL == thSelect) && (temperatureThreshold[item].TMPSEL != (uint32_t)cCompositeTemperature))
        {
            temperatureThreshold[item].TMPTH = tmpTh;
        }
    }
    CriticalWarningCheck();

}
//-----------------------------------------------------------------------------
/**
    @brief Set Namespace write protection config

    @param[in]  dw11                   The feature command Dword 11

    @return none
**/
//-----------------------------------------------------------------------------
static Error_t SetNsWriteProtectConfig(uint32_t nsid, Dw11NamespaceWriteProtectionConfig_t* dw11)
{
    Error_t result = cEcNoError;
    uint32_t nsid0 = nsid -1;

    if(gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.state >= WriteProtectUntilPowerCycle)
    {
        result = Nvme_MakeCommandSpecificErrorCode(cFeatureNotChangeable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.state = dw11->state;
        gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.enable = (dw11->state != NoWriteProtect)? TRUE:FALSE;
        SYSINFO->d.NVMeData.d.Namespace.ns[nsid0].NsAttr.state   = gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.state;
	    SYSINFO->d.NVMeData.d.Namespace.ns[nsid0].NsAttr.enable = gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.enable;
        //TODO : Set write protect will cause pCmd->EC Set, need to check
        //HalNvme_ControllerSetNsWriteProtection(nsid0, gNvmeIfMgr.NsMgr.ns[nsid0].NsAttr.enable);
        NsManagement_SendNsInfo(cNsMgrOpcSetNsWriteProtect, cNsMgrSetWPState, nsid0);
    }

    return result;
}

IDS_CODE static bool IsWriteCacheFeatureSupported(uint32_t fid)
{
     if (_HOST_CORES_ != 1)
     {
         return (0 == fid) ? true : false;
     }
     return false;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable write cache

    @param[in]  fid     function ID
    @param[in]  dw11    dw11 of the admin command

    @return     none
**/
//-----------------------------------------------------------------------------
IDS_CODE static Error_t EnableWriteCache(uint32_t fid, uint32_t dw11)
{
    Error_t result = cEcNoError;
    if (!IsWriteCacheFeatureSupported(fid))
    {
        result = Nvme_MakeCommandSpecificErrorCode(cFeatureNotChangeable, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return result;
    }
    bool wcEnable = ((REINTERPRET_CAST(Dw11VolatileWriteCache_t*, &dw11))->WCE);
    if (wcEnable == NvmeCmd_GetWriteCacheInfo(fid))
    {
        Debug_Log(cLogHost, cLogDebug, ("The write cache is (%X) the same as set info.\n", wcEnable));
        return result;
    }

    //Send request to pp
    result = SendWriteCacheRequest(fid, wcEnable);

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Allocate queues

    @param[in]  pNqn   number of queue requested
    @param[in]  pNqa   number of queue allocated

    @return none
**/
//-----------------------------------------------------------------------------
static Error_t AllocQueues(uint16_t funId, Dw11NumberOfQueues_t* pNqn, Dw0NumberOfQueues_t* pNqa)
{
    Error_t error = cEcNoError;
    uint32_t numberOfQueue;

    if (pNqn->NCQR >= U16_MAX || pNqn->NSQR >= U16_MAX)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    #if CO_SUPPORT_VIRTUALIZATION
    numberOfQueue = Nvme_GetNumberOfQueuePerFunc(funId, false) - 1;    // only for io queue
    Debug_Log(cLogNvme, cLogInfo,("%s numberOfQueue=0x%x\n", __FUNCTION__, numberOfQueue));
    #else
    if (Pcie_IsSriovEnable())
    {
        numberOfQueue = FW_IO_QUEUE_NUM_PER_FUNCTION;

        if (funId == 0)
        {
            numberOfQueue += (NUMBER_OF_FW_IO_QUEUE % (NUMBER_OF_HW_PCIE_VF + MIN_SUPPORT_FUNCTION));
        }

    }
    else
    {
        uint32_t idx;
        for (idx = 1; idx <= NUMBER_OF_FW_IO_QUEUE; idx++)
        {
            if (IS_CQ_CREATED_FW(idx))
            {
                return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            if (IS_SQ_CREATED_FW(idx))
            {
                return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
        }
        numberOfQueue = NUMBER_OF_FW_IO_QUEUE;
    }
    #endif
    uint32_t cqIndex;
    for (uint8_t cqId = 1; cqId <= 128; cqId++)
    {
        cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, funId, cqId);

        if (cqIndex != INVALID_CAM_INDEX)
        {
            return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }

    // iol 20.0d 1.4.11
    if (funId == 0)
    {
        if (currentFeatureValue.allocQueFlag[funId])
        {
            return Nvme_MakeGenericCommandErrorCode(cCommandSequenceError, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    currentFeatureValue.allocQueFlag[funId] = true;

    pNqa->NCQA = MIN(numberOfQueue - 1, pNqn->NCQR);
    pNqa->NSQA = MIN(numberOfQueue - 1, pNqn->NSQR);

    pNqn->NCQR = pNqa->NCQA;
    pNqn->NSQR = pNqa->NSQA;

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Host Controlled Thermal Management

    @param[in]  pHctm   command dw11

    @return none
**/
//-----------------------------------------------------------------------------
static Error_t HostControlledThermalManagementHandler(const Dw11HostControlledThermalManagement_t *pHctm)
{
    Error_t result = cEcNoError;
    uint16_t TMT1, TMT2;
    uint16_t MinTMT, MaxTMT;

    TMT1 = pHctm->TMT1;
    TMT2 = pHctm->TMT2;

    MinTMT = NvmeIdentifyController_GetMNTMT();
    MaxTMT = NvmeIdentifyController_GetMXTMT();

    if ((TMT1 && ((TMT1 < MinTMT) || (TMT1 > MaxTMT))) ||
        (TMT2 && ((TMT2 < MinTMT) || (TMT2 > MaxTMT))) ||
        (TMT1 && TMT2 && (TMT1 >= TMT2)))
    {
        result = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }
    else
    {
        if ((TMT1) && (TMT2))
        {
            SetHostControlThermalAttribute(1, TMT1 - 273, TMT2 - 273);
        }
        else  // A value cleared to 0h, specifies that this part of the feature shall be disabled.
        {
            SetHostControlThermalAttribute(0, 0, 0);
        }
    }
    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme command Arbitration Mechanism

    @param[in]  fid          function indetifier
    @param[in]  burst        arbitration burst
    @param[in]  lpw          low priority weight
    @param[in]  mpw          medium priority weight
    @param[in]  hpw          high priority weight

    @return    none
**/
//-----------------------------------------------------------------------------
static Error_t SetCommandArbitration(uint16_t fid, uint32_t burst, uint32_t lpw, uint32_t mpw, uint32_t hpw)
{
    Error_t error;

    error = cEcNoError;

    if (HalNvme_ControllerGetArbitrationMechanismSupported(fid) == 1)
    {
        HalNvme_QArbSetupQueueArbitrationMechanism(fid, burst, lpw, mpw, hpw);
    }
    else
    {
        error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Set Interrupt Vector configuration

    @param[in]  fid           function identifier
    @param[in]  vector        interrupt vector
    @param[in]  disable       disable coalescing

    @return error code
**/
//-----------------------------------------------------------------------------
static Error_t SetInterruptConfiguration(uint16_t fid, uint32_t vector, uint32_t disable)
{
    Error_t error = cEcNoError;

    uint32_t ivIndex = HalNvme_CtrlRegCamSearchExist(cVectorCam, fid, vector);
    uint16_t cqId, cqIndex;
    uint8_t  existIO = false;

    for (cqId = 1; cqId <= 128; cqId++)
    {
        cqIndex = HalNvme_CtrlRegCamSearchExist(cQueueCam, fid, cqId);

        if (cqIndex != INVALID_CAM_INDEX)
        {
            if (rNvmeController.queueStatus[cqIndex].cq.b.vector == ivIndex)
            {
                existIO = true;
                break;
            }
        }
    }

    if (!existIO)
    {
        return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    if ((vector <= NUMBER_OF_FW_IO_QUEUE) && (ivIndex != INVALID_CAM_INDEX))
    {
        if (vector != 0)  //Interrupt coalescing is not supported for the Admin Completion Queue
        {
            HalNvme_StsmSetInterruptVectorCoalescing(ivIndex, !disable);
        }
    }
    else
    {
        error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
    }

    return error;
}

/*static Error_t NamespaceWriteProtection(uint32_t nsid, NamespaceWriteProtectionState_t wpState)
{
    Error_t error = cEcNoError;
    if ((0 == nsid) || (nsid > NUMBER_OF_HW_NS))
    {
        error = Nvme_MakeGenericCommandErrorCode(cInvalidNamespaceOrFormat, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return error;
    }

    if (wpState >= cWriteProtectUntilPowerCycle)
    {
        //only support cWriteProtect
        error = Nvme_MakeGenericCommandErrorCode(cInvalidCommandOpcode, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        return error;
    }

    uint32_t nsIndex = nsid - 1;
    bool curWpStatus = NvmeCmd_IsNsWriteProtected(nsid);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS ATTR to PP, nsid(0x%x), attr(0x%x), iswp(%d).\n", nsid, wpState, !!curWpStatus));
    //set wpState
    if (!curWpStatus && wpState)
    {
        BA_SET_U32_L2M(&gNsMgr.nsAttr.attr[0], (nsIndex));
        HalNvme_ControllerSetNsWriteProtection(nsIndex, true);
        //update upState to pp core
        SendNsAttr(nsid, gNsMgr.nsAttr.attr[nsIndex / 32]);
    }
    else if (curWpStatus && !wpState)
    {
        BA_CLR_U32_L2M(&gNsMgr.nsAttr.attr[0], (nsIndex));
        HalNvme_ControllerSetNsWriteProtection(nsIndex, false);
        //update upState to pp core
        SendNsAttr(nsid, gNsMgr.nsAttr.attr[nsIndex / 32]);
    }

    return error;
}
*/
//-----------------------------------------------------------------------------
/**
   @Brief Send NS attribute to protocal core

   @param[in ]  nsId        NS ID
   @param[in ]  nsAttr      NS ATTR

   @return      error info
 */
//-----------------------------------------------------------------------------
static Error_t SendNsAttr(uint32_t nsId, uint32_t nsAttr)
{
    Error_t result = cEcNoError;
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .internalOnly = 1,
        .internal.opc = cIpcOpcNsManagement
    };

    ipcAdminCmdEntry.internal.msg[0] = cNsMgrOpcSetNsWriteProtect;
    ipcAdminCmdEntry.internal.msg[1] = nsId;
    ipcAdminCmdEntry.internal.msg[2] = nsAttr;
    //result = HostAdmin_SendIpcMessage(cAdminC0IpcToPp, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    Debug_Log(cLogHostNonRw, cLogInfo,("NS MGR command send NS ATTR to PP, nsid(0x%x), attr(0x%x).\n", nsId, nsAttr));

    return result;
}

//-----------------------------------------------------------------------------
/**
   @Brief Set Scheduling Domain Configuration or Assignment

   @param[in ]  isConfig    Is the setting for the Configuration or Assignment
   @param[in ]  value       The setting value of the Configuration or Assignment

   @return      none
 */
//-----------------------------------------------------------------------------
static void SetSchedulingDomain(bool isConfig, uint32_t value)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry.internalOnly = 1;
    if (isConfig)
        ipcAdminCmdEntry.internal.opc = cIpcOpcMediaScheduleDomainConfig;
    else
        ipcAdminCmdEntry.internal.opc = cIpcOpcMediaScheduleDomainAssign;
    ipcAdminCmdEntry.internal.msg[0] = value;

    Debug_Log(cLogHost, cLogInfo, ("Send Admin req Scheduling Domain\n"));

    HostAdmin_SendIpcMessage(cAdB0_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    HostAdmin_SendIpcMessage(cAdB1_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    HostAdmin_SendIpcMessage(cAdB2_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
    // HostAdmin_SendIpcMessage(cAdB3_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}
static void SetErrorRecoveryValue(uint32_t dw11, NvmeFeatures_t *featureValue, uint32_t nsid)
{
    //uint32_t TLER  = (REINTERPRET_CAST(Dw11ErrorRecovery_t*, &dw11))->TLER;
    //uint32_t DULBE = (REINTERPRET_CAST(Dw11ErrorRecovery_t*, &dw11))->DULBE;
            if(nsid != 0xFFFFFFFF)
                *(REINTERPRET_CAST(uint32_t*, &featureValue->errorRecovery[nsid-1])) = dw11;
            else{
                for(int nsid_cnt=1; nsid_cnt<=SUP_NUM_OF_NAMESPACES;nsid_cnt++){
                    if(gNvmeIfMgr.NsMgr.ns[nsid_cnt - 1].Attach)
                        *(REINTERPRET_CAST(uint32_t*, &featureValue->errorRecovery[nsid_cnt-1])) = dw11;
                }
            }
}

//-----------------------------------------------------------------------------
/**
    [0x0E] Nvme Feature TimeStamp Configuration

    @param[in]  void
**/
//-----------------------------------------------------------------------------
IDS_CODE
static void SetTimeStamp(HostAdminCmdCtx_t* pHcmdQ, uint32_t SV)
{
    NvmeTimeStamp_t* pFeaBuffer;
    pFeaBuffer  = (void*)gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(pFeaBuffer, 512);
    pHcmdQ->ctx.attr.b.xferDir = cXferH2d;               // Receive (H -> D)
    smNvmeTimeStamp.field.SV = SV;

    if (pHcmdQ->ctx.error == cEcNoError)
    {
        if (pHcmdQ->miFlag)
            TimeStampTransferDone(pHcmdQ);
        else
            NvmeCmd_TransferDwordAlignedWholeData(pHcmdQ, pFeaBuffer, sizeof(NvmeTimeStamp_t), cNoAutoFreeBuffer, &TimeStampTransferDone);
    }

}

IDS_CODE
static void TimeStampTransferDone(void* pCmd)
{
    NvmeTimeStamp_t* pFeaBuffer;
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);

    if (pHostCmd->miFlag)
        pFeaBuffer = (void*)&smMiAdminXferBuf;
    else
        pFeaBuffer = (void*)gAdminCmdResMgr.pAdminXferBuff;

    smNvmeTimeStamp.field.time =  pFeaBuffer->field.time;
    smNvmeTimeStamp.field.timeStampOrigin = TRUE;

    //smTimeStampMs = HalTimer_ReadGlobalTimerTick();
    if(smNvmeTimeStamp.field.SV)
    {
        //smSysInfoM7->d.NVMeData.d.Feature.timeStampFeat = smNvmeTimeStamp.field.time;
        //NvmeCmd_WaitSyin(pHcmdQ, SI_AREA_NVME);
        SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)Nvme_Admin_Timestamp_CallBack, FALSE);
        smNvmeTimeStamp.field.SV = 0;
    }
    #if CO_SUPPORT_LOGPAGE_PERSISTENTLOG
    UpdatePersistentTimestampEvent(GetCurTimeStamp(0));
    #endif
    Debug_Log(cLogNvme, cLogAllLevels, ("[ADMI]   Set time :%x_%x \n",U64_TO_U32_H(smNvmeTimeStamp.field.time), U64_TO_U32_L(smNvmeTimeStamp.field.time)));
}

#if (CO_SUPPORT_OCP_LATENCYMON == TRUE)
void Nvme_Admin_OPCLatencyMonitor_CallBack(void* pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    SYSINFO->d.NVMeData.d.Feature.ActiveBucketTimerThreshold  = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveBucketTimerThreshold = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveBucketTimerThreshold = currentFeatureValue.OPCLatencyMonitor.ActiveBucketTimerThreshold;
    SYSINFO->d.NVMeData.d.Feature.ActiveThresholdA            = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdA = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdA = currentFeatureValue.OPCLatencyMonitor.ActiveThresholdA;
    SYSINFO->d.NVMeData.d.Feature.ActiveThresholdB            = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdB = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdB = currentFeatureValue.OPCLatencyMonitor.ActiveThresholdB;
    SYSINFO->d.NVMeData.d.Feature.ActiveThresholdC            = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdC = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdC = currentFeatureValue.OPCLatencyMonitor.ActiveThresholdC;
    SYSINFO->d.NVMeData.d.Feature.ActiveThresholdD            = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveThresholdD = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveThresholdD = currentFeatureValue.OPCLatencyMonitor.ActiveThresholdD;
    SYSINFO->d.NVMeData.d.Feature.ActiveLatencyConfig         = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyConfig = currentFeatureValue.OPCLatencyMonitor.ActiveLatencyConfig;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket0 = currentFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket0;//Active Config: Flush = Write
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket1 = currentFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket1;//Active Config: Flush = Write
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket2 = currentFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket2;//Active Config: Flush = Write
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveConfig.ActiveLatencyConfFlushBucket3 = currentFeatureValue.OPCLatencyMonitor.ActiveConfig.ActiveLatencyConfWriteBucket3;//Active Config: Flush = Write
    SYSINFO->d.NVMeData.d.Feature.ActiveLatencyMinimumWindow  = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.ActiveLatencyMinimumWindow = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.ActiveLatencyMinimumWindow = currentFeatureValue.OPCLatencyMonitor.ActiveLatencyMinimumWindow;
    SYSINFO->d.NVMeData.d.Feature.DebugLogTriggerEnable       = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.DebugLogTriggerEnable = currentFeatureValue.OPCLatencyMonitor.DebugLogTriggerEnable;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable0 = currentFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable0;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable1 = currentFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable1;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable2 = currentFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable2;
    SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.DebugEnable.DebugLogTriggerFlushEnable3 = currentFeatureValue.OPCLatencyMonitor.DebugEnable.DebugLogTriggerWriteEnable3;
    SYSINFO->d.NVMeData.d.Feature.LatencyMonitorFeatureEnable = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitor.LatencyMonitorStatus.LatencyMonitorFeatureEnable = SYSINFO->d.LogInfo.d.LogOPCLatencyMonitorFlush.LatencyMonitorStatus.LatencyMonitorFeatureEnable = currentFeatureValue.OPCLatencyMonitor.LatencyMonitorFeatureEnable;
    SyIn_Synchronize(SI_AREA_NVME, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
}

void FeatureOPCLatencyMonitorCompletion(void* pCmd)
{
    FeatureOPCLatencyEntry_t* pBuffer;
    HostAdminCmdCtx_t *pHcmdQ = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    Error_t result = cEcNoError;
    if (pHcmdQ->miFlag)
        pBuffer = (FeatureOPCLatencyEntry_t*)&smMiAdminXferBuf;
    else
        pBuffer = (FeatureOPCLatencyEntry_t*)gAdminCmdResMgr.pAdminXferBuff;

    if(pBuffer->DiscardDebugLog != cOPCLMDiscard)
    {
        if(pBuffer->ActiveThresholdA<pBuffer->ActiveThresholdB && pBuffer->ActiveThresholdB<pBuffer->ActiveThresholdC && pBuffer->ActiveThresholdC<pBuffer->ActiveThresholdD)
        {
            MEM_COPY(&currentFeatureValue.OPCLatencyMonitor, (void*)gAdminCmdResMgr.pAdminXferBuff, sizeof(FeatureOPCLatencyEntry_t));
            gAdminOPCLatencyMonitorlog.ActiveBucketTimerThreshold                       = pBuffer->ActiveBucketTimerThreshold;
            gAdminOPCLatencyMonitorlog.ActiveThresholdA                                 = pBuffer->ActiveThresholdA;
            gAdminOPCLatencyMonitorlog.ActiveThresholdB                                 = pBuffer->ActiveThresholdB;
            gAdminOPCLatencyMonitorlog.ActiveThresholdC                                 = pBuffer->ActiveThresholdC;
            gAdminOPCLatencyMonitorlog.ActiveThresholdD                                 = pBuffer->ActiveThresholdD;
            gAdminOPCLatencyMonitorlog.ActiveLatencyConfig                              = pBuffer->ActiveLatencyConfig;
            gAdminOPCLatencyMonitorlog.ActiveConfig.rsvd1                               = 0;
            gAdminOPCLatencyMonitorlog.ActiveLatencyMinimumWindow                       = pBuffer->ActiveLatencyMinimumWindow;
            gAdminOPCLatencyMonitorlog.DebugLogTriggerEnable                            = pBuffer->DebugLogTriggerEnable;
            gAdminOPCLatencyMonitorlog.DebugEnable.rsvd4                                = 0;
            gAdminOPCLatencyMonitorlog.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pBuffer->LatencyMonitorFeatureEnable;
            gAdminOPCLatencyMonitorlog.ActiveBucketTimer                                = 0;
            MEM_CLR(gAdminOPCLatencyMonitorlog.StaticBucketCounter,sizeof(uint32_t)*16);
            //MEM_CLR(gAdminOPCLatencyMonitorlog.StaticBucketStamp,sizeof(uint64_t)*12);
            memset(gAdminOPCLatencyMonitorlog.StaticBucketStamp,U8_MAX,sizeof(uint64_t)*12);
            MEM_CLR(gAdminOPCLatencyMonitorlog.StaticBucketLatency,sizeof(uint16_t)*12);
            gAdminOPCLatencyMonitorlog.StaticBucketStampUnit = 0;

            gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimerThreshold                       = pBuffer->ActiveBucketTimerThreshold;
            gAdminOPCLatencyMonitorFlushlog.ActiveThresholdA                                 = pBuffer->ActiveThresholdA;
            gAdminOPCLatencyMonitorFlushlog.ActiveThresholdB                                 = pBuffer->ActiveThresholdB;
            gAdminOPCLatencyMonitorFlushlog.ActiveThresholdC                                 = pBuffer->ActiveThresholdC;
            gAdminOPCLatencyMonitorFlushlog.ActiveThresholdD                                 = pBuffer->ActiveThresholdD;
            gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket0       = pBuffer->ActiveConfig.ActiveLatencyConfWriteBucket0;//Active Config: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket1       = pBuffer->ActiveConfig.ActiveLatencyConfWriteBucket1;//Active Config: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket2       = pBuffer->ActiveConfig.ActiveLatencyConfWriteBucket2;//Active Config: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.ActiveConfig.ActiveLatencyConfFlushBucket3       = pBuffer->ActiveConfig.ActiveLatencyConfWriteBucket3;//Active Config: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.ActiveLatencyMinimumWindow                       = pBuffer->ActiveLatencyMinimumWindow;
            gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable0          = pBuffer->DebugEnable.DebugLogTriggerWriteEnable0;//Debug Enable: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable1          = pBuffer->DebugEnable.DebugLogTriggerWriteEnable1;//Debug Enable: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable2          = pBuffer->DebugEnable.DebugLogTriggerWriteEnable2;//Debug Enable: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.DebugEnable.DebugLogTriggerFlushEnable3          = pBuffer->DebugEnable.DebugLogTriggerWriteEnable3;//Debug Enable: Flush = Write
            gAdminOPCLatencyMonitorFlushlog.LatencyMonitorStatus.LatencyMonitorFeatureEnable = pBuffer->LatencyMonitorFeatureEnable;
            gAdminOPCLatencyMonitorFlushlog.ActiveBucketTimer                                = 0;
            MEM_CLR(gAdminOPCLatencyMonitorFlushlog.StaticBucketCounter,sizeof(uint32_t)*16);
            //MEM_CLR(gAdminOPCLatencyMonitorFlushlog.StaticBucketStamp,sizeof(uint64_t)*12);
            memset(&gAdminOPCLatencyMonitorFlushlog.StaticBucketStamp[8],U8_MAX,sizeof(uint64_t)*4);
            MEM_CLR(gAdminOPCLatencyMonitorFlushlog.StaticBucketLatency,sizeof(uint16_t)*12);
            gAdminOPCLatencyMonitorFlushlog.StaticBucketStampUnit = 0;

            if(pBuffer->DiscardDebugLog == cOPCLMSetandDiscard)
            {
                gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource = 0;
                gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency   = 0;
                gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp      = U64_MAX;
                gAdminOPCLatencyMonitorlog.DebugLogPointer           = 0;
                gAdminOPCLatencyMonitorlog.DebugLogStampUnits        = 0;

                gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource = 0;
                gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency   = 0;
                gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = U64_MAX;
                gAdminOPCLatencyMonitorFlushlog.DebugLogPointer           = 0;
                gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits        = 0;
                result = SendLatencyMonIpcc(LATENCYMON_SETFEATURE_SETANDCLEARDEBUGLOG);
            }
            else
            {
                result = SendLatencyMonIpcc(LATENCYMON_SETFEATURE_SET);
            }
            //if(OPCLatencyMonitorSV){
            SyIn_Synchronize(SI_AREA_NVME, SYSINFO_DDR_LOCK, SI_SYNC_BY_NVME, SI_REQUEST_DEFAULT_ID, (U32)Nvme_Admin_OPCLatencyMonitor_CallBack, FALSE);
            //}
        }else
        {
            pHcmdQ->ctx.error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
    }
    else
    {
        currentFeatureValue.OPCLatencyMonitor.DiscardDebugLog = pBuffer->DiscardDebugLog;
        gAdminOPCLatencyMonitorlog.DebugCounterTriggerSource  = 0;
        gAdminOPCLatencyMonitorlog.DebugLogMeasuredLatency    = 0;
        gAdminOPCLatencyMonitorlog.DebugLogLatencyStamp       = U64_MAX;
        gAdminOPCLatencyMonitorlog.DebugLogPointer            = 0;
        gAdminOPCLatencyMonitorlog.DebugLogStampUnits         = 0;

        gAdminOPCLatencyMonitorFlushlog.DebugCounterTriggerSource = 0;
        gAdminOPCLatencyMonitorFlushlog.DebugLogMeasuredLatency   = 0;
        gAdminOPCLatencyMonitorFlushlog.DebugLogLatencyStamp      = U64_MAX;
        gAdminOPCLatencyMonitorFlushlog.DebugLogPointer           = 0;
        gAdminOPCLatencyMonitorFlushlog.DebugLogStampUnits        = 0;

        result = SendLatencyMonIpcc(LATENCYMON_SETFEATURE_CLEARDEBUGLOG);
    }
    if(result!= cEcNoError)
    {
        ASSERT(0);
    }
    pHcmdQ->ctx.attr.b.overlapped = FALSE;
    ADMIN_OVERLAP_DONE();
}

static void SetOPCLatencyMonitorFeature(HostAdminCmdCtx_t* pHcmdQ, uint32_t SV)
{
    uint8_t* pBuffer;
    pHcmdQ->ctx.attr.b.xferDir = cXferH2d;
    pBuffer = gAdminCmdResMgr.pAdminXferBuff;
    MEM_CLR(gAdminCmdResMgr.pAdminXferBuff, sizeof(FeatureOPCLatencyEntry_t));
    OPCLatencyMonitorSV = SV;
    pHcmdQ->ctx.attr.b.overlapped |= TRUE;
    ADMIN_OVERLAP_REQ();
    if (pHcmdQ->ctx.error == cEcNoError)
    {
        if (pHcmdQ->miFlag)
            FeatureOPCLatencyMonitorCompletion(pHcmdQ);
        else
            NvmeCmd_TransferDwordAlignedWholeData(pHcmdQ, (void*)((uint32_t)pBuffer), 4096, cNoAutoFreeBuffer, &FeatureOPCLatencyMonitorCompletion);
    }
}
#endif
void Nvme_Admin_Timestamp_CallBack(void* pcmd)
{
    IpcAdminStatusEntry_t* pIpcStsEntry = (IpcAdminStatusEntry_t*)pcmd;
    MEM_COPY(&SYSINFO->d.NVMeData.d.Feature.timeStampFeat_L, &smNvmeTimeStamp.all, 6);
    SYSINFO->d.NVMeData.d.Feature.timeStampSV = TRUE;
    SyIn_Synchronize(SI_AREA_LOGINFO, SYSINFO_WRITE_UNLOCK, SI_SYNC_BY_NVME, pIpcStsEntry->param0, NULL, TRUE);
}



//-----------------------------------------------------------------------------
/**
   @Brief Add/Replace Entry on the Metadata

   @param[in ]  pStoredHostMetadata          Stored Host Metadata pointer
   @param[in ]  pElementHeader               Element Header pointer of the Metadata Element Descriptor to be set
   @param[in ]  pElementValue                Element Value pointer of the Metadata Element Descriptor to be set

   @return      error code
 */
//-----------------------------------------------------------------------------
static Error_t AddOrReplaceEntryOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue)
{
    Error_t error = cEcNoError;
    HostMetadataDataStructure_t* pOrgHostMetadata = &gHostMetadataBuffer;
    MetadataElementDescriptorHeader_t* pOrgElementHeader;
    uint8_t* pStoredElementDescriptors = pStoredHostMetadata->MetadataElementDescriptors;
    uint8_t* pOrgElementDescriptors = pOrgHostMetadata->MetadataElementDescriptors;
    uint8_t EHSize = sizeof(MetadataElementDescriptorHeader_t);
    uint16_t totalSize = 0;

    Debug_Log(cLogNvme, cLogInfo, ("%s ET=%d, ELEN=%d EVAL=%s\n", __FUNCTION__, pElementHeader->ET, pElementHeader->ELEN, pElementValue));

    MEM_COPY(pOrgHostMetadata, pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));

    for (int i = 0; i < pOrgHostMetadata->NumberOfMetadataElementDescriptors; i++)
    {
        pOrgElementHeader = REINTERPRET_CAST(MetadataElementDescriptorHeader_t*, pOrgElementDescriptors);

        Debug_Log(cLogNvme, cLogInfo, ("pOrgElementHeader->ET=%d, pOrgElementHeader->ELEN=%d\n", pOrgElementHeader->ET, pOrgElementHeader->ELEN));

        if (pOrgElementHeader->ET == pElementHeader->ET)
        {
            if ((totalSize + EHSize + pElementHeader->ELEN) > 4094)
            {
                MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                MEM_COPY(pStoredElementDescriptors, pElementHeader, EHSize);
                MEM_COPY(pStoredElementDescriptors + EHSize, pElementValue, pElementHeader->ELEN);
                pStoredElementDescriptors += (EHSize + pElementHeader->ELEN); // point to next stored Metadata Element Descriptor
                totalSize += (EHSize + pElementHeader->ELEN);
            }
        }
        else
        {
            if ((totalSize + EHSize + pOrgElementHeader->ELEN) > 4094)
            {
                MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                MEM_COPY(pStoredElementDescriptors, pOrgElementDescriptors, EHSize+pOrgElementHeader->ELEN);
                pStoredElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next stored Metadata Element Descriptor
                totalSize += (EHSize + pOrgElementHeader->ELEN);
                pStoredHostMetadata->NumberOfMetadataElementDescriptors++;
            }
        }

        pOrgElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next original Metadata Element Descriptor
    }

    if(pStoredHostMetadata->NumberOfMetadataElementDescriptors == pOrgHostMetadata->NumberOfMetadataElementDescriptors)
    {
        if ((totalSize + EHSize + pElementHeader->ELEN) > 4094)
        {
            MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else
        {
            MEM_COPY(pStoredElementDescriptors, pElementHeader, EHSize);
            MEM_COPY(pStoredElementDescriptors + EHSize, pElementValue, pElementHeader->ELEN);
            pStoredElementDescriptors += (EHSize + pElementHeader->ELEN); // point to next stored Metadata Element Descriptor
            totalSize += (EHSize + pElementHeader->ELEN);
        }
    }

    pStoredHostMetadata->NumberOfMetadataElementDescriptors++; // Count for the Set Element Descriptor

    Debug_Log(cLogNvme, cLogInfo, ("pStoredHostMetadata->NumberOfMetadataElementDescriptors=%d\n", pStoredHostMetadata->NumberOfMetadataElementDescriptors));
    return error;
}

//-----------------------------------------------------------------------------
/**
   @Brief Delete Entry Multiple on the Metadata

   @param[in ]  pStoredHostMetadata          Stored Host Metadata pointer
   @param[in ]  pElementHeader               Element Header pointer of the Metadata Element Descriptor to be set
   @param[in ]  pElementValue                Element Value pointer of the Metadata Element Descriptor to be set

   @return      error code
 */
//-----------------------------------------------------------------------------
static Error_t DeleteEntryMultipleOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue)
{
    Error_t error = cEcNoError;
    HostMetadataDataStructure_t* pOrgHostMetadata = &gHostMetadataBuffer;
    MetadataElementDescriptorHeader_t* pOrgElementHeader;
    uint8_t* pStoredElementDescriptors = pStoredHostMetadata->MetadataElementDescriptors;
    uint8_t* pOrgElementDescriptors = pOrgHostMetadata->MetadataElementDescriptors;
    uint8_t EHSize = sizeof(MetadataElementDescriptorHeader_t);

    Debug_Log(cLogNvme, cLogInfo, ("%s ET=%d, ELEN=%d EVAL=%s\n", __FUNCTION__, pElementHeader->ET, pElementHeader->ELEN, pElementValue));

    MEM_COPY(pOrgHostMetadata, pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));

    for (int i = 0; i < pOrgHostMetadata->NumberOfMetadataElementDescriptors; i++)
    {
        pOrgElementHeader = REINTERPRET_CAST(MetadataElementDescriptorHeader_t*, pOrgElementDescriptors);

        if (pOrgElementHeader->ET != pElementHeader->ET)
        {
            MEM_COPY(pStoredElementDescriptors, pOrgElementDescriptors, EHSize+pOrgElementHeader->ELEN);
            pStoredElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next stored Metadata Element Descriptor
            pStoredHostMetadata->NumberOfMetadataElementDescriptors++;
        }

        pOrgElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next original Metadata Element Descriptor
    }

    return error;
}


//-----------------------------------------------------------------------------
/**
   @Brief Add Entry Multiple on the Metadata

   @param[in ]  pStoredHostMetadata          Stored Host Metadata pointer
   @param[in ]  pElementHeader               Element Header pointer of the Metadata Element Descriptor to be set
   @param[in ]  pElementValue                Element Value pointer of the Metadata Element Descriptor to be set

   @return      error code
 */
//-----------------------------------------------------------------------------
static Error_t AddEntryMultipleOnMD(HostMetadataDataStructure_t* pStoredHostMetadata, MetadataElementDescriptorHeader_t* pElementHeader, uint8_t* pElementValue)
{
    Error_t error = cEcNoError;
    HostMetadataDataStructure_t* pOrgHostMetadata = &gHostMetadataBuffer;
    MetadataElementDescriptorHeader_t* pOrgElementHeader;
    uint8_t* pStoredElementDescriptors = pStoredHostMetadata->MetadataElementDescriptors;
    uint8_t* pOrgElementDescriptors = pOrgHostMetadata->MetadataElementDescriptors;
    uint8_t EHSize = sizeof(MetadataElementDescriptorHeader_t);
    uint16_t totalSize = 0;

    Debug_Log(cLogNvme, cLogInfo, ("%s ET=%d, ELEN=%d EVAL=%s\n", __FUNCTION__, pElementHeader->ET, pElementHeader->ELEN, pElementValue));

    MEM_COPY(pOrgHostMetadata, pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));
    MEM_CLR(pStoredHostMetadata, sizeof(HostMetadataDataStructure_t));

    for (int i = 0; i < pOrgHostMetadata->NumberOfMetadataElementDescriptors; i++)
    {
        pOrgElementHeader = REINTERPRET_CAST(MetadataElementDescriptorHeader_t*, pOrgElementDescriptors);

        if (pOrgElementHeader->ET == pElementHeader->ET)
        {
            MEM_COPY(pStoredElementDescriptors, pOrgElementDescriptors, EHSize + pOrgElementHeader->ELEN);
            pStoredElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next stored Metadata Element Descriptor
            totalSize += (EHSize + pOrgElementHeader->ELEN);
            pStoredHostMetadata->NumberOfMetadataElementDescriptors++;

            if ((totalSize + EHSize + pElementHeader->ELEN) > 4094)
            {
                MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                MEM_COPY(pStoredElementDescriptors, pElementHeader, EHSize);
                MEM_COPY(pStoredElementDescriptors + EHSize, pElementValue, pElementHeader->ELEN);
                pStoredElementDescriptors += (EHSize + pElementHeader->ELEN); // point to next stored Metadata Element Descriptor
                totalSize += (EHSize + pElementHeader->ELEN);
                pStoredHostMetadata->NumberOfMetadataElementDescriptors++;
            }
        }
        else
        {
            if ((totalSize + EHSize + pOrgElementHeader->ELEN) > 4094)
            {
                MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
                return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
            }
            else
            {
                MEM_COPY(pStoredElementDescriptors, pOrgElementDescriptors, EHSize + pOrgElementHeader->ELEN);
                pStoredElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next stored Metadata Element Descriptor
                totalSize += (EHSize + pOrgElementHeader->ELEN);
                pStoredHostMetadata->NumberOfMetadataElementDescriptors++;
            }
        }

        pOrgElementDescriptors += (EHSize + pOrgElementHeader->ELEN); // point to next original Metadata Element Descriptor
    }

    if(pStoredHostMetadata->NumberOfMetadataElementDescriptors == pOrgHostMetadata->NumberOfMetadataElementDescriptors)
    {
        if ((totalSize + EHSize + pElementHeader->ELEN) > 4094)
        {
            MEM_COPY(pStoredHostMetadata, pOrgHostMetadata, sizeof(HostMetadataDataStructure_t));
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }
        else
        {
            MEM_COPY(pStoredElementDescriptors, pElementHeader, EHSize);
            MEM_COPY(pStoredElementDescriptors + EHSize, pElementValue, pElementHeader->ELEN);
            pStoredElementDescriptors += (EHSize + pElementHeader->ELEN); // point to next stored Metadata Element Descriptor
            totalSize += (EHSize + pElementHeader->ELEN);
            pStoredHostMetadata->NumberOfMetadataElementDescriptors++; // Count for the Set Element Descriptor
        }
    }

    return error;
}


//-----------------------------------------------------------------------------
/**
   @Brief Set Host Metadata

   @param[in ]  nsid                    NS ID
   @param[in ]  featureId               The feature ID
   @param[in ]  dw11                    dw11 of the admin command
   @param[in ]  pSetHostMetadata        Set Host Metadata pointer

   @return      error code
 */
//-----------------------------------------------------------------------------
static Error_t SetFeatureHostMetadata(uint32_t nsid, uint32_t featureId, uint32_t dw11, HostMetadataDataStructure_t* pSetHostMetadata)
{
    Error_t error = cEcNoError;
    HostMetadataDataStructure_t* pStoredHostMetadata = (featureId == cNamespaceMetadata) ? (&gCurrentNamespaceMetadata[nsid-1]) : (&gCurrentControllerMetadata);
    MetadataElementDescriptorHeader_t *pSetElementDescriptorHeader;
    uint8_t* pSetElementDescriptors = pSetHostMetadata->MetadataElementDescriptors;
    uint8_t EA = (REINTERPRET_CAST(SetFeaturesHostMetadataDw11_t*, &dw11))->EA;
    uint8_t EHSize = sizeof(MetadataElementDescriptorHeader_t);

    Debug_Log(cLogNvme, cLogInfo, ("%s\n", __FUNCTION__));

    for (int i = 0; i < pSetHostMetadata->NumberOfMetadataElementDescriptors; i++)
    {
        pSetElementDescriptorHeader = REINTERPRET_CAST(MetadataElementDescriptorHeader_t*, pSetElementDescriptors);
        pSetElementDescriptors += EHSize;

        if(((featureId == cControllerMetadata) && ((pSetElementDescriptorHeader->ET == 0) || ((pSetElementDescriptorHeader->ET >= 7) && (pSetElementDescriptorHeader->ET <= 0x1F)))) ||
           ((featureId == cNamespaceMetadata) && ((pSetElementDescriptorHeader->ET == 0) || ((pSetElementDescriptorHeader->ET >= 3) && (pSetElementDescriptorHeader->ET <= 0x1F)))) ||
           (pSetElementDescriptorHeader->ER != 0))
        {
            Debug_Log(cLogNvme, cLogInfo, ("Descriptor 0x%x ET(0x%x)/ER(0x%x) Error!\n", i, pSetElementDescriptorHeader->ET, pSetElementDescriptorHeader->ER));
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        if((((EA==cEAAddOrReplaceEntry) || (EA==cEAAddEntryMultiple)) && (pSetElementDescriptorHeader->ELEN == 0)) ||
          ((EA==cEADeleteEntryMultiple) && (pSetElementDescriptorHeader->ELEN != 0)))
        {
            Debug_Log(cLogNvme, cLogInfo, ("Descriptor 0x%x EA(0x%x) ELEN(0x%x) Error!\n", i, EA, pSetElementDescriptorHeader->ELEN));
            return Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
        }

        switch (EA)
        {
            case cEAAddOrReplaceEntry:
                error = AddOrReplaceEntryOnMD(pStoredHostMetadata, pSetElementDescriptorHeader, pSetElementDescriptors);
                break;
            case cEADeleteEntryMultiple:
                error = DeleteEntryMultipleOnMD(pStoredHostMetadata, pSetElementDescriptorHeader, pSetElementDescriptors);
                break;
            case cEAAddEntryMultiple:
                error = AddEntryMultipleOnMD(pStoredHostMetadata, pSetElementDescriptorHeader, pSetElementDescriptors);
                break;
            default:
                error = Nvme_MakeGenericCommandErrorCode(cInvalidFieldIncommand, NO_MORE_STATUS_INFO, DO_NOT_RETRY);
                break;
        }

        if (error != cEcNoError)
            break;

        pSetElementDescriptors += pSetElementDescriptorHeader->ELEN; // point to next Metadata Element Descriptor
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
 *  Called when the Set Features data transfer completed.
 *
 *  @param[in ] pHostCmd  the command
 **/
//-----------------------------------------------------------------------------
static void OnSetFeaturesDataTransferDone(void* pCmd)
{
    HostAdminCmdCtx_t *pHostCmd = REINTERPRET_CAST(HostAdminCmdCtx_t *, pCmd);
    NvmeAdminSetFeaturesCommand_t* pNvmeAdminCmd = REINTERPRET_CAST(NvmeAdminSetFeaturesCommand_t *, pHostCmd->adminCmd.ADW);

    Debug_Log(cLogNvme, cLogInfo, ("%s\n", __FUNCTION__));

    if (pHostCmd->ctx.error == cEcNoError)
    {
        if ((pNvmeAdminCmd->FID == cEnhancedControllerMetadata) || (pNvmeAdminCmd->FID == cControllerMetadata) || (pNvmeAdminCmd->FID == cNamespaceMetadata))
        {
            pHostCmd->ctx.error = SetFeatureHostMetadata(pNvmeAdminCmd->DW9_0.NSID, pNvmeAdminCmd->FID, pNvmeAdminCmd->DW11, (void*)gAdminCmdResMgr.pAdminXferBuff);
        }
    }
}

//-----------------------------------------------------------------------------
/**
   @Brief Generate Default Host Metadata (GDHM)

   @param[in ]  nsid        NS ID
   @param[in ]  featureId   The feature ID

   @return      error code
 */
//-----------------------------------------------------------------------------
Error_t GenerateDefaultHostMetadata(uint32_t nsid, uint32_t featureId)
{
    Error_t error = cEcNoError;
    uint8_t etNum = (featureId == cNamespaceMetadata) ? cNsMdEtNumber : cCntlrMdEtNumber;
    HostMetadataDataStructure_t* pDefaultHostMetadata = (featureId == cNamespaceMetadata) ? (&gDefaultNamespaceMetadata[nsid-1]) : (&gDefaultControllerMetadata);
    MetadataElementDescriptorHeader_t* pElementHeader;
    uint8_t* pElementValue;

    Debug_Log(cLogNvme, cLogInfo, ("%s etNum=%d\n", __FUNCTION__, etNum));

    for (int i = 1; i < etNum; i++)
    {
        pElementHeader = (featureId == cNamespaceMetadata) ? (&vsNsMdEtDescriptorTbl[i].EH) : (&vsCntlrMdEtDescriptorTbl[i].EH);

        if (pElementHeader->ELEN)
        {
            pElementValue = (featureId == cNamespaceMetadata) ? (vsNsMdEtDescriptorTbl[i].pEVAL) : (vsCntlrMdEtDescriptorTbl[i].pEVAL);
            Debug_Log(cLogNvme, cLogInfo, ("%s i=%d, ET=%d, ELEN=%d EVAL=%s\n", __FUNCTION__, i, pElementHeader->ET, pElementHeader->ELEN, pElementValue));
            error = AddOrReplaceEntryOnMD(pDefaultHostMetadata, pElementHeader, pElementValue);

            if (error != cEcNoError)
                break;
        }
    }

    return error;
}



//-----------------------------------------------------------------------------
/**
   @Brief Erro Injection failure factor

   @param[in ]  nsid        DW11


   @return      error code
 */
//-----------------------------------------------------------------------------
#if CO_SUPPORT_ERROR_INJECTION
static void ErrorInjectionDone (IpcAdminStatusEntry_t* pEntry)
{
    if (gMiAdminInfo[gMiAdminXferType].isMiErrorInject)
    {
        gMiAdminInfo.[gMiAdminXferType]isMiErrorInject = 0x0;
        gMiAdminCmd[gMiAdminXferType].ctx.error = cEcNoError;
        TransferMiResp(&gMiAdminCmd[gMiAdminXferType], NULL, 0x0);
        ADMIN_OVERLAP_DONE();
        return;
    }
    uint32_t cmdId  = pEntry->hostCmdId;
    HostAdminCmdCtx_t* pHostCmd = &gHostAdminCmd[cmdId];

    pHostCmd->ctx.error = cEcNoError;
    NvmeCmd_AdminComplete(pHostCmd, pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error);

    pHostCmd->ctx.attr.b.overlapped &= ~TRUE;
    ADMIN_OVERLAP_DONE();
}
#endif

//-----------------------------------------------------------------------------
/**
   @Brief Set Host Control Thermal Attribute

   @param[in ]  Enable        Enable
   @param[in ]  mt1Temp        if Zero then disable
   @param[in ]  isZero        if Zero then disable

   @return      error code
 */
//-----------------------------------------------------------------------------
static void SetHostControlThermalAttribute(uint32_t isEnable, uint32_t mt1Temp, uint32_t mt2Temp)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .opCode    = cExtraOpHctm,
        .hctm.isEnable = isEnable,
        .hctm.mt1Temp  = mt1Temp,
        .hctm.mt2Temp  = mt2Temp
    };
    HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}

//-----------------------------------------------------------------------------
/**
   @Brief Send IPCC to Extra to set Power state

   @param[in ]  Enable        Enable
   @param[in ]  mt1Temp
   @param[in ]  isZero        if Zero then disable

   @return      error code
 */
//-----------------------------------------------------------------------------
static void SetPowerState(uint32_t stateLevel)
{
    IpcAdminCmdEntry_t ipcAdminCmdEntry = {0};

    ipcAdminCmdEntry = (IpcAdminCmdEntry_t)
    {
        .opCode    = cExtraOpPowerState,
        .pwrSt.stateLevel = stateLevel
    };
    HostAdmin_SendIpcMessage(cAdEx_SqAdminStatus, (IpcAdminCmdEntry_t *)&ipcAdminCmdEntry);
}