// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalNvmeController.h
*
* <HAL API definition for NVMe Controller>
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
* *                                                                                *
* Dependencies *                                                                   *
* *                                                                                *
***********************************************************************************/
#include "SysTypes.h"
#include "NvmeSramData.h"
#include "HalNvmeDump.h"
#include "ErrorCodes.h"
#include "HalNvmePktm.h"
#include "HalPcieLink.h"
/***********************************************************************************
* *                                                                                *
* Macros Definitions *                                                             *
* *                                                                                *
***********************************************************************************/
#define    NVME_SUBSYSTEM_NORMAL_SHUTDOWN_SIG    0x4E726D6C    ///< "Nrml"
#define    NVME_SUBSYSTEM_ABRUPT_SHUTDOWN_SIG    0x41627074    ///< "Abpt"

#define GET_IO_SQID_FROM_INDEX(I)    (rNvmeHwIoCmd[I].FQID)
#define GET_IO_FID_FROM_INDEX(I)     (rNvmeHwIoCmd[I].FID)
#define GET_IO_RW_FROM_INDEX(I)      (rNvmeHwIoCmd[I].dw0.b.RWMODE)
#define GET_IO_LBAL_FROM_INDEX(I)    (rNvmeHwIoCmd[I].SLBA_LO_CDW10)
#define GET_IO_LBAH_FROM_INDEX(I)    (rNvmeHwIoCmd[I].SLBA_HI_CDW11)

/***********************************************************************************
* *                                                                                *
* Constant Definitions *                                                           *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Data Type Definitions                                                     *
* *                                                                                *
***********************************************************************************/
/// @brief NVMe CAP register Controller Power Scope, only available for 1333 B0
typedef enum
{
    cNvmeCapCpsNotReported        = 0,      ///< Not Reported
    cNvmeCapCpsControllerScope    = 1,      ///< Controller Scope
    cNvmeCapCpsDomainScope        = 2,      ///< Domain Scope
    cNvmeCapCpsSubsystemScope     = 3       ///< Nvme Subsystem Scope
} NvmeCapCps_t;

/// @brief Nvme controller Status register Nvme Shutdown Type, only available for 1333 B0
typedef enum
{
    cNvmeCstsShController    = 0,       ///< Nvme controller shutdown
    cNvmeCstsShSubsystem     = 1,       ///< Nvme subsystem shutdown
    cNvmeCstsShTypeInvalid              ///< Invalid shutdown type value
} NvmeCstsShType_t;

typedef struct NvmeControllerTimeToRdyCfg_t
{
    uint32_t CRIMS         :1;    ///< Controller Ready Independent of Media Support
    uint32_t CRWMS         :1;    ///< Controller Ready With Media Support
    uint32_t CRIMT         :8;    ///< Controller Ready Independent of Media Timeout
    uint32_t CRWMT         :16;   ///< Controller Ready With Media Timeout
} NvmeControllerTimeToRdyCfg_t;

//-----------------------------------------------------------------------------
/**
    @brief Initialize NVMe Admin Queue.

    @param[in]  funId              Function ID

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerInitAdminQueue(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Configure NVMe Controller Capabilities.

    @param[in]  funId              function Id
                pNvmeCap           A pointer to transmit NVMe Controller Capabilities information.                                                        \n
                                   When you change the value of Doorbell Stride, please make sure the configuration of MSIx table,                        \n
                                   PBA table and PCIe BAR size match the change. Use 'HalPcie_LinkSetupMsixCap' to configure PF MSIx table and PBA table, \n
                                   'HalPcie_LinkMapNvmeSpace' to configure iATU address, 'HalPcie_LinkSetupSriovCap' to configure VF Capability.          \n
                                   You also can use 'HalPcie_CheckDbStrideConsistent' to check whether the configuration match with each other.

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pNvmeCap is NULL, or The value of nvmeDstrd is not supported
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureCap(uint32_t funId, NvmeCap_t const *pNvmeCap);

//-----------------------------------------------------------------------------
/**
    @brief Configure Controller Memory Buffer Capabilities.

    @param[in]  funId              function Id
                size               the size of the Controller Memory Buffer available for use by the host.
                                   The size is in multiples of the Size Unit.
                sizeUnit           Indicates the granularity of the Size
                offset             Indicates the offset of the Controller Memory Buffer in multiples of the Size Unit
                dataTypesSupport   CMB support Data types in Controller Memory Buffer

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range.
                                   cCmbSizeUnitInvalid: sizeUnit or dataTypesSupport is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureCmbCap(uint32_t funId, uint32_t size, NvmeCmbSizeUnitMode_t sizeUnit, uint32_t offset, NvmeCmbSupportDataTypes_t dataTypesSupport);

//-----------------------------------------------------------------------------
/**
    @brief Configure Persistent Memory Region of Nvme controller

    @param[in]  funId              function Id
    @param[in]  barIdx             bar index
    @param[in]  PmrCapConfig_t     PMR Capabilities parameters

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigurePmrCap(uint32_t funId, PcieBarIndx_t barIdx, PmrCapConfig_t pmrCfg);

//-----------------------------------------------------------------------------
/**
    @brief Configure Persistent Memory Region Elasticity Buffer and Throughput

    @param[in]  funId              function Id
    @param[in]  PmrElasticConfig_t PMR  parameters

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigurePmrElasticBuf(uint32_t funId, PmrElasticConfig_t pmrCfg);

//-----------------------------------------------------------------------------
/**
    @brief indicates the health status of the Persistent Memory Region.
           This field is always cleared to 000b when the Persistent Memory Region is not ready.

    @param[in]  funId                     function Id
    @param[in]  NvmePmrHealthStatus_t     NvmePmrHealthStatus_t

    @return     NA
**/
//-----------------------------------------------------------------------------
void HalNvme_ControllerPmrSetHealthStatus(uint32_t funId, NvmePmrHealthStatus_t healthSts);

//-----------------------------------------------------------------------------
/**
    @brief set the Not Ready (NRDY) field of PMRSTS register.
           This bit indicates if the Persistent Memory Region is ready for use

    @param[in]  funId              function Id
    @param[in]  NvmePmrReady_t     ready / not ready

    @return     NA
**/
//-----------------------------------------------------------------------------
void HalNvme_ControllerPmrSetReadyStatus(uint32_t funId, NvmePmrReady_t readySts);

//-----------------------------------------------------------------------------
/**
    @brief set Error (ERR) field status of PMRSTS register.
           note, Once this field takes on a non-zero value, it maintains a non-zero value until the PCI Function is reset.

    @param[in]  funId              function Id
    @param[in]  uint8_t            vendor specific errorCode

    @return     NA
**/
//-----------------------------------------------------------------------------
void HalNvme_ControllerPmrSetError(uint32_t funId, uint8_t errorCode);

//-----------------------------------------------------------------------------
/**
    @brief get the Enable bit of PMRCTL register.

    @param[in]  funId              function Id

    @return     bool
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerPmrGetPmrEnable(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Maximum Queue Entries Supported(MQES)

    @param[in]  funId              function Id

    @return     uint32_t           Maximum Queue Entries Supported(MQES)
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetMaxSupportedQueueEntries(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Contiguous Queues Required(CQR)

    @param[in]  funId              function Id

    @return     uint32_t           Contiguous Queues Required(CQR) value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetContiguousQueuesRequired(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Get NVMe Controller register Arbitration Mechanism Supported(AMS) value

    @param[in]  funId              function Id

    @return     uint32_t           Arbitration Mechanism Supported(AMS) value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetArbitrationMechanismSupported(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Configure NVMe VS register, which indicates the major, minor, and tertiary version in NVMe Spec. \n
           Use this API during Initializing an NVMe controller registers.

    @param[in]  funId              function Id
                pNvmeVs            VS information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pNvmeVs is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerConfigureVersion(uint32_t funId, NvmeVersion_t const *pNvmeVs);

//-----------------------------------------------------------------------------
/**
    @brief HalNvme Controller Ready Timeout Cfg
*/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerReadyTimeoutCfg(uint32_t funId, uint32_t crwmt, uint32_t crimt);

//-----------------------------------------------------------------------------
/**
    @brief Clear NVMe Controller interrupt mask.

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerInterruptMaskClear(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Clear NVMe controller status. Use this API while reseting an NVMe controller.

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearAllCsts(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Clear the subsystems reset status of NVMe function.

    @param[in]  funId              Function Id

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_ControllerClearNssro(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Configure the arbitration mechanism to be used.

    @param[in]  funId              Function Id
    @param[in]  value              Arbitration Mechanism Selected, this value include:
                                   0: Round Robin
                                   1: Weighted Round Robin with Urgent Priority Class
                                   7: Vendor Specific

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the value
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerCfgArbMech(uint32_t funId, uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Get shutdown processing before a shutdown is occurring.

    @param[in]  funId              Function Id

    @return     NvmeCcShn_t        The shutdown notification values are defined as:
                                   cNvmeCcShnNo:     No notification; no effect
                                   cNvmeCcShnNormal: Normal shutdown notification
                                   cNvmeCcShnAbrupt: Abrupt shutdown notification
                                   cNvmeCcShnInvalid: abnormal or funId is out of range.
**/
//-----------------------------------------------------------------------------
NvmeCcShn_t HalNvme_ControllerGetShn(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Clean shutdown notification.

    @param[in]  funId              Function Id

    @return     NvmeCcShn_t        The shutdown notification values are defined as:
                                   cNvmeCcShnNo:     No notification; no effect
                                   cNvmeCcShnNormal: Normal shutdown notification
                                   cNvmeCcShnAbrupt: Abrupt shutdown notification
                                   cNvmeCcShnInvalid: abnormal or funId is out of range.
**/
//-----------------------------------------------------------------------------
NvmeCcShn_t HalNvme_ControllerCleanShn(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme Controller register Memory Page size(MPS)

    @param[in]  funId              Function Id

    @return     uint32_t           Nvme Controller register Memory Page size value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetMemoryPageSize(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Clear the Nvme Controller Configuration of the specified function

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearCc(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set the shutdown status of shutdown processing.

    @param[in]  funId             Function Id
    @param[in]  shst              The shutdown status values are defined as:
                                  cNvmeCcShStNoRequest: Normal operation (no shutdown has been requested)
                                  cNvmeCcShStOccurring: Shutdown processing occurring
                                  cNvmeCcShStComplete: Shutdown processing complete
                                  cNvmeCcShnInvalid: Invalid

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the shst
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetShst(uint32_t funId, NvmeCcShSt_t shst);

//-----------------------------------------------------------------------------
/**
    @brief Get the shutdown status of shutdown processing.

    @param[in]  funId              Function Id

    @return     NvmeCcShSt_t       The shutdown status values are defined as:
                                   cNvmeCcShStNoRequest: Normal operation (no shutdown has been requested)
                                   cNvmeCcShStOccurring: Shutdown processing occurring
                                   cNvmeCcShStComplete: Shutdown processing complete
                                   cNvmeCcShnInvalid: Invalid
**/
//-----------------------------------------------------------------------------
NvmeCcShSt_t HalNvme_ControllerGetShst(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set Nvme shutdown type, only available for 1333 B0

    @param[in]  funId             Function Id
    @param[in]  shutdownType      The shutdown type values are defined as:
                                  cNvmeCstsShController: Nvme controller shutdown
                                  cNvmeCstsShSubsystem: Nvme subsystem shutdown
                                  cNvmeCstsShTypeInvalid: Invalid shutdown type value

    @return     Error_t           cEcNoError: Success.
                                  cEcInvalidParameter: FW shall check the shutdownType
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetShutdownType(uint32_t funId, NvmeCstsShType_t shutdownType);

//-----------------------------------------------------------------------------
/**
    @brief Get the Nvme shutdown type, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     NvmeCstsShType_t   The shutdown type values are defined as:
                                   cNvmeCstsShController: Nvme controller shutdown
                                   cNvmeCstsShSubsystem: Nvme subsystem shutdown
                                   cNvmeCstsShTypeInvalid: function Id out of range
**/
//-----------------------------------------------------------------------------
//NvmeCstsShType_t HalNvme_ControllerGetShutdownType(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Get Nvme subsystem shutdown control value, only available for 1333 B0

    @param[in]  funId              Function Id

    @return     uint32_t           Nvme Subsystem Shutdown value
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
//uint32_t HalNvme_ControllerGetNssc(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set controller status ready

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetCstsRdy(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set controller status ready

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClrCstsRdy(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set controller status fatal error

    @param[in]  funId              Function Id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetCstsCfs(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set boot partition size. Use this API during Initializing an NVMe controller registers
           or specialised Boot Partition Initialization

    @param[in]  funId              Function ID
    @param[in]  size               Boot partition size, this size should be the multiples of 128KB

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the size.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetBpSize(uint32_t funId, uint32_t size);

//-----------------------------------------------------------------------------
/**
    @brief Get the identifier of the active Boot Partition.

    @param[in]  funId              Function ID

    @return     uint32_t           The identifier of the active Boot Partition
                                   0xFFFFFFFF: funId is out of range, FW shall check the input funId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetActiveBpId(uint32_t funId);

//-----------------------------------------------------------------------------
/**
    @brief Set Namespace Preset if NSPresetMode is set.

    @param[in]  nsId               namespace id (zero based)
    @param[in]  nsPresetInfo       namespace preset information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsPreset(uint16_t nsId, NvmeNamespacePreset_t nsPresetInfo);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace base LBA

    @param[in]  nsId               Namespace id

    @return     uint64_t           Base lba that is used for namespace LBA mapping.
                                   U64_MAX: nsId is out of range, FW shall check the input nsId.
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceBaseLba(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace size

    @param[in]  nsId               Namespace id

    @return     uint64_t           Total size of the namespace
                                   0: nsId is out of range, FW shall check the input nsId.
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceSize(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace preset

    @param[in]  nsId               Namespace id

    @return     uint32_t           Namespace preset value
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetNamespacePreset(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace en status

    @param[in]  nsId               Namespace id

    @return     ture               The namespace is enable
                false              The namespace is not enable
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsNsEnabled(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace Write protection Enable status

    @param[in]  nsId               Namespace id

    @return     ture               The namespace is enable
                false              The namespace is not enable
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsNsWpEnabled(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Clear the specified namespace owner

    @param[in]  nsId               Namespace id

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearNamespaceOwner(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Set the specified function to become the owner of the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  fid                function id
    @param[in]  enable             true:enable the owner, false:disable the owner

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId or fid out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNamespaceOwner(uint16_t nsId, uint32_t fid, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  enable             true:enable ns; false:disable ns

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerEnableNamespace(uint16_t nsId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set the write protection of the specified namespace

    @param[in]  nsId               Namespace id
    @param[in]  enable             true:enable ns write protection
                                   false:disable ns write protection

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsWriteProtection(uint16_t nsId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Set namespace table information

    @param[in]  nsId                Namespace id
    @param[in]  baseLba             Base LBA that is used for namespace LBA mapping.
    @param[in]  sizeInLbu           Namespace size, this value indicates the total size of the namespace in logical blocks.
    @param[in]  mdtsInLbu           MDTS in logical block unit, maximum data transfer size
    @param[in]  enWp                enable write protection
    @param[in]  enable              enable this namespace

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetNsInfo(uint16_t nsId, uint64_t baseLba, uint64_t sizeInLbu, uint32_t mdtsInLbu, bool enWp, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified namespace owner, each bit indicate one function, for example, bit 0 is for function 0

    @param[in]  nsId               Namespace id

    @return     the specified ns owner
**/
//-----------------------------------------------------------------------------
uint64_t HalNvme_ControllerGetNamespaceOwner(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Clear the specified namespace owner

    @param[in]  nsId               Namespace id

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: nsId is out of range, FW shall check the nsId.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearNamespaceOwner(uint16_t nsId);

//-----------------------------------------------------------------------------
/**
    @brief Set function id table.

    @param[in]  funId              Function Id
    @param[in]  pFunIdTable        Function id table information

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: funId is out of range, FW shall check the funId.
                                   cEcInvalidParameter: pFunIdTable is NULL
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetFunctionIdTable(uint32_t funId, NvmeFunctionIdReg_t const *pFunIdTable);

//-----------------------------------------------------------------------------
/**
    @brief Clear the MSI-X PBA of the specified queue

    @param[in]  qIndex             Queue index in the queue CAM

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: qIndex is out of range, FW shall check the qIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerClearMsixPba(uint16_t qIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the specified cq is full

    @param[in]  cqId               Completion queue Id

    @return     bool               True : full or If cqId is out of range.
                                   False: not full
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsCqFull(uint32_t cqId);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the specified cq is empty

    @param[in]  cqId               Completion queue Id

    @return     bool               True:empty or If cqId is out of range
                                   False:not empty
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsCqEmpty(uint32_t cqId);

//-----------------------------------------------------------------------------
/**
    @brief Get the specified CQ phase tag which will be posted to Host

    @param[in]  cqId               CQ Id

    @return     uint32_t           CQ phase tag
                                   U32_MAX: cqId is out of range, FW shall check the input cqId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetCqPhase(uint32_t cqId);

//-----------------------------------------------------------------------------
/**
    @brief Get completion queue Interrupt Vector

    @param[in]  cqId               Completion queue id

    @return     uint32_t           Interrupt Vector
                                   U32_MAX: cqId is out of range, FW shall check the input cqId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetCqVector(uint32_t cqId);

//-----------------------------------------------------------------------------
/**
    @brief Get submission queue associative completion queue id

    @param[in]  sqId               Submission queue id

    @return     uint32_t           Associative completion queue id
                                   U32_MAX: sqId is out of range, FW shall check the input sqId.
**/
//-----------------------------------------------------------------------------
uint32_t HalNvme_ControllerGetSqAssociativeCqId(uint32_t sqId);

//-----------------------------------------------------------------------------
/**
    @brief Check if submission queue is created

    @param[in]  sqIndex            SQ CAM index

    @return     bool               True: Submission queue is created
                                   False: Submission queue is deleted or sqIndex is out of range.
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsSqCreated(uint32_t sqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Check if completion queue is created

    @param[in]  cqIndex            CQ CAM index

    @return     bool               True: Completion queue is created
                                   False: Completion queue is deleted or cqIndex is out of range
**/
//-----------------------------------------------------------------------------
bool HalNvme_ControllerIsCqCreated(uint32_t cqIndex);

//-----------------------------------------------------------------------------
/**
    @brief delete submission queue

    @param[in]  qCamEntry           Queue CAM entry

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: qCamEntry is out of range, FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteSq(uint16_t qCamEntry);

//-----------------------------------------------------------------------------
/**
    @brief delete completion queue.

    @param[in]  qCamEntry           Queue CAM entry

    @return     Error_t             cEcNoError: Success.
                                    cEcOutOfRange: qCamEntry is out of range, FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteCq(uint16_t qCamEntry);

//-----------------------------------------------------------------------------
/**
    @brief Delete the specified NVMe SQ and it's associated CQ.

    @param[in]  qIndex             queue index

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: qIndex is out of range, FW shall check the qIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerDeleteSqCqPair(uint32_t qIndex);

//-----------------------------------------------------------------------------
/**
    @brief Create the submission queue.

    @param[in]  fid                Function index
    @param[in]  prp                PRP address
    @param[in]  sqId               SQ id
    @param[in]  qSize              SQ size
    @param[in]  contiguous         Contiguous, whether the SQ is physically contiguous 1:contiguous;0:not contiguous
    @param[in]  priority           Indicates the priority of the SQ
    @param[in]  cqId               Associative CQ id
    @param[in]  sqIndex            Sq CAM index

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the sqId, cqId and qSize.
                                   cEcOutOfRange: FW shall check the fid and sqIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerCreateSubmissionQueue(uint16_t fid, uint64_t prp, uint32_t sqId, uint32_t qSize, uint32_t contiguous,
                                                                uint32_t priority, uint32_t cqId, uint32_t sqIndex);

//-----------------------------------------------------------------------------
/**
    @brief Create the completion queue.

    @param[in]  fid                Function index
    @param[in]  prp                PRP address
    @param[in]  cqId               CQ id
    @param[in]  qSize              CQ size
    @param[in]  contiguous         Contiguous, whether the CQ is physically contiguous
    @param[in]  interruptEnable    Interrupts Enabled
    @param[in]  ivIndex            Interrupt vector index
    @param[in]  cqIndex            CQ CAM index

    @return     Error_t            cEcNoError: Success.
                                   cEcInvalidParameter: FW shall check the cqId and qSize.
                                   cEcOutOfRange: FW shall check the fid,cqIndex and ivIndex.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerCreateCompletionQueue(uint16_t fid, uint64_t prp, uint32_t cqId, uint32_t qSize, uint32_t contiguous,
                                                                uint32_t interruptEnable, uint32_t ivIndex, uint32_t cqIndex);

//-----------------------------------------------------------------------------
/**
    @brief  Map the function ID and Queue ID to accociated Queue CAM entry.

    @param[in]  index       Queue CAM entry index
    @param[in]  funcId      Function ID
    @param[in]  qId         Queue ID
    @param[in]  valid       Enable or disable

    @return     Error_t         cEcNoError: Success.
                                cEcOutOfRange: FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetQueueCamEntry(uint32_t index, uint32_t fid, uint32_t qId, bool valid);

//-----------------------------------------------------------------------------
/**
    @brief  Map the function ID and MSIX ID to accociated IV CAM entry.

    @param[in]  index       IV CAM entry index
    @param[in]  funcId      Function ID
    @param[in]  ivId        Interrupt vector ID
    @param[in]  valid       Enable or disable

    @return     Error_t            cEcNoError: Success.
                                   cEcOutOfRange: FW shall check the qCamEntry.
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerSetIvCamEntry(uint32_t index, uint32_t fid, uint32_t ivId, bool valid);

//-----------------------------------------------------------------------------
/**
    @brief  Pause/Resume the given SQ channel to be arbitrated.

    @param[in]  fid              Function id
    @param[in]  fQid             Queue id
    @param[in]  PauseEnable      True: Pause, False: Resume

    @return     Error_t   cEcNoError: Success.
                          cEcOutOfRange: Fiq/Qid does not exist or can not found the queue in given function
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_ControllerPauseSq(uint32_t fid, uint32_t fQid, bool pause);

//-----------------------------------------------------------------------------
/**
    @brief  Get the Doorbell stride of target function

    @param[in]  funId                      Function id

    @return     NvmeDoorBellStrideSize_t   Doorbell stride size
                                           -cNvmeDoorBellStride4Byte      Doorbell stride is 4 Bytes
                                           -cNvmeDoorBellStride8Byte,     Doorbell stride is 8 Bytes
                                          - cNvmeDoorBellStride16Byte,    Doorbell stride is 16 Bytes
                                           -cNvmeDoorBellStride32Byte,    Doorbell stride is 32 Bytes
                                           -cNvmeDoorBellStride64Byte,    Doorbell stride is 64 Bytes
                                           -cNvmeDoorBellStride128Byte,   Doorbell stride is 128 Bytes
                                           -cNvmeDoorBellStride256Byte,   Doorbell stride is 256 Bytes
                                           -cNvmeDoorBellStride512Byte,   Doorbell stride is 512 Bytes
                                           -cNvmeDoorBellStride1024Byte,  Doorbell stride is 1 KBytes
                                           -cNvmeDoorBellStride2048Byte,  Doorbell stride is 2 KBytes
                                           -cNvmeDoorBellStride4096Byte,  Doorbell stride is 4 KBytes
                                           -cNvmeDoorBellStrideInvalid,   Doorbell stride Invalid or input parameter is invalid
**/
//-----------------------------------------------------------------------------
NvmeDoorBellStrideSize_t HalNvme_ControllerGetDstrd(uint32_t funId);

#ifdef __cplusplus
}
#endif
