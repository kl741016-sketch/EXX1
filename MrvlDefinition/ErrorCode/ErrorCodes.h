// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

/***********************************************************************************
*
* @file ErrorCodes.h
*
* Header file for Error Code.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
*  Public Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define GROUP_OFFSET                                (24)
#define SUBGROUP_OFFSET                             (16)

#define GROUP_MASK                                  (0xFFUL)
#define SUBGROUP_MASK                               (0xFFUL)
#define ERR_CODE_MASK                               (0xFFFFUL)
#define EXTENDED_ERROR_CODE_MASK                    (0xFFFFFFUL)
#define ERROR_CODE_GROUP_MASK                       (GROUP_MASK << GROUP_OFFSET)
#define ERROR_CODE_GROUP_AND_SUBGROUP_MASK          ((GROUP_MASK << GROUP_OFFSET) | (SUBGROUP_MASK << SUBGROUP_OFFSET))

#define GROUP_CODE(x)                               (((x) & GROUP_MASK) << GROUP_OFFSET)
#define SUBGROUP_CODE(x)                            (((x) & SUBGROUP_MASK) << SUBGROUP_OFFSET)
#define ERR_CODE(x)                                 ((x) & ERR_CODE_MASK)
#define EXTENDED_ERROR_CODE(x)                      ((x) & EXTENDED_ERROR_CODE_MASK)
#define EXTENDED_ENUM(x)                            ((int)(x))

/// Each group of errors has it's own macro style
#define COMPOSE_GENERIC_ERROR_CODE(subgroup, code)       EXTENDED_ENUM(GROUP_CODE(0) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_HAL_ERROR_CODE(subgroup, code)           EXTENDED_ENUM(GROUP_CODE(5) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_HOST_ERROR_CODE(subgroup, code)          EXTENDED_ENUM(GROUP_CODE(6) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_MEDIA_ERROR_CODE(subgroup, code)         EXTENDED_ENUM(GROUP_CODE(7) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_FTL_ERROR_CODE(subgroup, code)           EXTENDED_ENUM(GROUP_CODE(8) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_SYS_MODULE_ERROR_CODE(subgroup, code)    EXTENDED_ENUM(GROUP_CODE(9) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_MST_MODULE_ERROR_CODE(subgroup, code)    EXTENDED_ENUM(GROUP_CODE(64) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))
#define COMPOSE_SIP_MODULE_ERROR_CODE(subgroup, code)    EXTENDED_ENUM(GROUP_CODE(128) | SUBGROUP_CODE(subgroup) | ERR_CODE(code))

/***********************************************************************************
*                                                                                  *
*  Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
// System error code enumeration
//-----------------------------------------------------------------------------
//
//  Error code takes 16 bit and can have 3 fields: Group, Subgroup and Status code
//
//  Subgroups are only a convention used for organizational purposes within the group and not always required.
//  There can be no partitioning at all or a group specific partitioning.
//
//  bit[00:07] - Status code
//  bit[08:12] - Subgroup (subgroups are optional and can be group specific)
//  bit[13:15] - Group
//
// RULES
//
// 1. GLOBALLY UNIQUE ERROR CODES
//    Don't reuse error code for different meaning.
// 2. Codes are for pure definition only, DO NOT use conditional compile options.
// 3. ERROR CODES
//    xx00h   : DO NOT USE except 0000h for no error.
//    xx01h   : Usually reserved for general failure.
//
//    Group 0 : Reserved for system generic error codes.
//    Group 1 : Reserved for HAL Layer error codes.
//    Group 2 : Reserved for Host Layer error codes.
//    Group 3 : Reserved for Media Layer error codes.
//    Group 4 : Reserved for FTL Layer error codes.
//    Group 5 : Reserved for Share/Infrastructure/Monitor Error Codes.
//    Group 6 : Reserved for SoC Specific Error Codes.
//    Group 7 : Reserved for NVMe Command Status Codes.
//
/// @brief System error codes
typedef enum Error_t
{
    /// Group 0-4: Generic Error Codes (0..4)
    /// Subgroup 0: General System Errors - All standard errors such as Success/Failure 0x0000 0000 - 0x0000 FFFF
    cEcNoError                          = COMPOSE_GENERIC_ERROR_CODE(0, 0x0000),    ///< No error, OK or Passed
    cEcInProgress                       = COMPOSE_GENERIC_ERROR_CODE(0, 0x0001),    ///< No error, request is in progress (not complete yet)
    cEcError                            = COMPOSE_GENERIC_ERROR_CODE(0, 0x0002),    ///< Generic Error, Not OK or Failed
    cEcTimeOut                          = COMPOSE_GENERIC_ERROR_CODE(0, 0x0003),    ///< Time out error
    cEcNotReady                         = COMPOSE_GENERIC_ERROR_CODE(0, 0x0004),    ///< Not Ready
    cEcAssertFail                       = COMPOSE_GENERIC_ERROR_CODE(0, 0x0005),    ///< Firmware Assertion failed
    cEcInvalidCommand                   = COMPOSE_GENERIC_ERROR_CODE(0, 0x0006),    ///< Invalid command code
    cEcMissingParam                     = COMPOSE_GENERIC_ERROR_CODE(0, 0x0007),    ///< Missing parameters
    /// Subgroup 1: General Function Errors 0x0001 0000 - 0x0001 FFFF
    cEcOutOfResources                   = COMPOSE_GENERIC_ERROR_CODE(1, 0x0000),    ///< Out of resources
    cEcOutOfRange                       = COMPOSE_GENERIC_ERROR_CODE(1, 0x0001),    ///< Parameter out of range
    cEcUnsupported                      = COMPOSE_GENERIC_ERROR_CODE(1, 0x0002),    ///< Unsupported
    cEcIllegalRequest                   = COMPOSE_GENERIC_ERROR_CODE(1, 0x0003),    ///< Illegal request
    cEcRequestAborted                   = COMPOSE_GENERIC_ERROR_CODE(1, 0x0004),    ///< Request Aborted
    cEcInvalidParameter                 = COMPOSE_GENERIC_ERROR_CODE(1, 0x0005),    ///< Invalid parameter but valid command code
    cEcNotImplemented                   = COMPOSE_GENERIC_ERROR_CODE(1, 0x0006),    ///< Item not implemented
    /// Subgroup 2: General File Errors 0x0002 0000 - 0x0002 FFFF
    cEcFileIdNotFound                   = COMPOSE_GENERIC_ERROR_CODE(2, 0x0000),    ///< File ID not found
    cEcFileWriteSizeMisMatch            = COMPOSE_GENERIC_ERROR_CODE(2, 0x0001),    ///< Write size mismatch
    cEcFileReadSizeMisMatch             = COMPOSE_GENERIC_ERROR_CODE(2, 0x0002),    ///< Read size mismatch
    /// Subgroup 3: General Memory Errors 0x0003 0000 - 0x0003 FFFF
    cEcOutOfMemory                      = COMPOSE_GENERIC_ERROR_CODE(3, 0x0000),    ///< Out of memory
    cEcBufferFull                       = COMPOSE_GENERIC_ERROR_CODE(3, 0x0001),    ///< Buffer full
    cEcBufferEmpty                      = COMPOSE_GENERIC_ERROR_CODE(3, 0x0002),    ///< Buffer empty
    cEcNotAligned                       = COMPOSE_GENERIC_ERROR_CODE(3, 0x0003),    ///< Address, size or value is not properly aligned
    /// Subgroup 4: General SSD Errors 0x0004 0000 - 0x0004 FFFF
    cEcInvalidLba                       = COMPOSE_GENERIC_ERROR_CODE(4, 0x0000),    ///< Invalid Logical Block Address
    cEcMisCompare                       = COMPOSE_GENERIC_ERROR_CODE(4, 0x0001),    ///< Data mis-compare
    /// Subgroup 5: General Testing Errors 0x0005 0000 - 0x0005 FFFF
    cEcTestIllegalCmd                   = COMPOSE_GENERIC_ERROR_CODE(5, 0x0000),    ///< Illegal test command
    cEcTestBadResult                    = COMPOSE_GENERIC_ERROR_CODE(5, 0x0001),    ///< Bad test results
    cEcTestCmdError                     = COMPOSE_GENERIC_ERROR_CODE(5, 0x0002),    ///< Test command error status
    cEcTestScriptVersionError           = COMPOSE_GENERIC_ERROR_CODE(5, 0x0003),    ///< Test Script Version error
    cEcTestScriptParameterError         = COMPOSE_GENERIC_ERROR_CODE(5, 0x0004),    ///< Test Script Parameter error
    /// Subgroup 6: General Queue Operation Errors 0x0006 0000 - 0x0006 FFFF
    cEcQueueInvalidLocation             = COMPOSE_GENERIC_ERROR_CODE(6, 0x0000),    ///< Queue Buffer location invalid
    cEcQueueInvalidSize                 = COMPOSE_GENERIC_ERROR_CODE(6, 0x0001),    ///< Queue Buffer size invalid
    cEcQueueEntrySizeNotAligned         = COMPOSE_GENERIC_ERROR_CODE(6, 0x0003),    ///< Queue Entry Size not aligned

    /// Group 5: HAL Layer Error Codes (5)
    /// Subgroup 0: HAL CPU                Errors 0x0500 0000 - 0x0500 FFFF
    cEcHalCpuDataAbort                  = COMPOSE_HAL_ERROR_CODE(0, 0x0000),        ///< Data abort
    cEcHalCpuPrefetchAbort              = COMPOSE_HAL_ERROR_CODE(0, 0x0001),        ///< Prefetch abort
    cEcHalCpuUndefInst                  = COMPOSE_HAL_ERROR_CODE(0, 0x0002),        ///< Undefined instruction
    cEcHalCpuSwi                        = COMPOSE_HAL_ERROR_CODE(0, 0x0003),        ///< Software Interrupt exception
    /// Subgroup 1: HAL Clock              Errors 0x0501 0000 - 0x0501 FFFF
    /// Subgroup 2: HAL PCIe               Errors 0x0502 0000 - 0x0502 FFFF
    /// Subgroup 3: HAL NVMe               Errors 0x0503 0000 - 0x0503 FFFF
    cEcHalNvmeReadEccError              = COMPOSE_HAL_ERROR_CODE(3, 0x0000),        ///< NVMe MPECC retry error code
    cEcHalNvmePktmPcieError             = COMPOSE_HAL_ERROR_CODE(3, 0x0001),        ///< Nvme Packet manager Pcie error
    cEcHalNvmeDatmWeIfError             = COMPOSE_HAL_ERROR_CODE(3, 0x0002),        ///< Write Engine Interface Error
    cEcHalNvmeReadDppError              = COMPOSE_HAL_ERROR_CODE(3, 0x0003),        ///< NVMe read DPP error code
    /// Subgroup 4: HAL TAA                Errors 0x0504 0000 - 0x0504 FFFF
    /// Subgroup 5: HAL SEQ (FCT3)         Errors 0x0505 0000 - 0x0505 FFFF
    cEcHalFctSeqInvalidCfn              = COMPOSE_HAL_ERROR_CODE(5, 0x0000),        ///< Invalid sequencer configuration
    cEcHalFctSeqFatalError              = COMPOSE_HAL_ERROR_CODE(5, 0x0001),        ///< sequencer fatal error
    /// Subgroup 6: HAL DSM (FCT4)         Errors 0x0506 0000 - 0x0506 FFFF
    cEcHalFctDsmInvalidQueuePackNum     = COMPOSE_HAL_ERROR_CODE(6, 0x0000),        ///< Invalid queue pack number
    cEcHalFctDsmInvalidPackType         = COMPOSE_HAL_ERROR_CODE(6, 0x0001),        ///< Invalid queue pack type
    cEcHalFctDsmInvalidQueueType        = COMPOSE_HAL_ERROR_CODE(6, 0x0002),        ///< Invalid queue type
    cEcHalFctDsmAimEntryNumOutOfRange   = COMPOSE_HAL_ERROR_CODE(6, 0x0003),        ///< The number of AIM Entry is out of range
    cEcHalFctDsmAimMemSizeTooSmall      = COMPOSE_HAL_ERROR_CODE(6, 0x0004),        ///< AIM memory size is too small
    /// Subgroup 7: HAL ECU                Errors 0x0507 0000 - 0x0507 FFFF
    cEcHalFctEcuInvalidErrReportNum     = COMPOSE_HAL_ERROR_CODE(7, 0x0000),        ///< Invalid error reporting mode number
    cEcHalFctEcuInvalidScrSeedSel       = COMPOSE_HAL_ERROR_CODE(7, 0x0001),        ///< Invalid scrambler seed mapping selection mode
    cEcHalFctEcuInvalidRaidMode         = COMPOSE_HAL_ERROR_CODE(7, 0x0002),        ///< Invalid RAID mode
    cEcHalFctEcuInvalidRetryMode        = COMPOSE_HAL_ERROR_CODE(7, 0x0003),        ///< Invalid retry mode
    cEcHalFctEcuEncRomDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0004),        ///< LDPC encoder rom download fail
    cEcHalFctEcuDecRomDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0005),        ///< LDPC decoder rom download fail
    cEcHalFctEcuEncAxiDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0006),        ///< LDPC encoder axi download fail
    cEcHalFctEcuDecAxiDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0007),        ///< LDPC decoder axi download fail
    cEcHalFctEcuEncRegDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0008),        ///< LDPC encoder register download fail
    cEcHalFctEcuDecRegDownloadFail      = COMPOSE_HAL_ERROR_CODE(7, 0x0009),        ///< LDPC decoder register download fail
    cEcHalFctEcuEncRegReadFail          = COMPOSE_HAL_ERROR_CODE(7, 0x000A),        ///< LDPC encoder register read fail
    cEcHalFctEcuDecRegReadFail          = COMPOSE_HAL_ERROR_CODE(7, 0x000B),        ///< LDPC decoder register read fail
    cEcHalFctEcuInvalidLdpcSel          = COMPOSE_HAL_ERROR_CODE(7, 0x000C),        ///< Invalid ldpc coder select
    cEcHalFctEcuInvalidRetryCwSize      = COMPOSE_HAL_ERROR_CODE(7, 0x000D),        ///< Invalid retry codeword size
    cEcHalFctEcuExceedMaxRetrySlotNum   = COMPOSE_HAL_ERROR_CODE(7, 0x000E),        ///< The retry externl memory slot number exceed the max slot number
    cEcHalFctEcuInvalidRetryQScale      = COMPOSE_HAL_ERROR_CODE(7, 0x000F),        ///< Invalid retry Q scale
    cEcHalFctEcuInvalidSoftInfoType     = COMPOSE_HAL_ERROR_CODE(7, 0x0010),        ///< Invalid soft information type
    cEcHalFctEcuAuFmtNotConfigure       = COMPOSE_HAL_ERROR_CODE(7, 0x0011),        ///< Current using ECU AU format have not configured before.
    cEcHalFctEcuAicInvalidEntryNum      = COMPOSE_HAL_ERROR_CODE(7, 0x0012),        ///< Invalid AU conversion entry number.
    cEcHalFctEcuDrtInvalidEntryNum      = COMPOSE_HAL_ERROR_CODE(7, 0x0013),        ///< Invalid deep retry LLR entry number.
    cEcHalFctEcuInvalidAuFmtIdx         = COMPOSE_HAL_ERROR_CODE(7, 0x0014),        ///< Invalid AU Format index.
    cEcHalFctEcuInvalidCwErrThresh      = COMPOSE_HAL_ERROR_CODE(7, 0x0015),        ///< Invalid Codeword error threshold.
    cEcHalFctEcuInvalidConfig           = COMPOSE_HAL_ERROR_CODE(7, 0x0016),        ///< Invalid ECU configuration.
    cEcHalFctEcuConfigError             = COMPOSE_HAL_ERROR_CODE(7, 0x0017),        ///< Configure ECU failed.
    /// Subgroup 8: HAL NFID               Errors 0x0508 0000 - 0x0508 FFFF
    cEcHalFctNfidInvalidNdDataIf        = COMPOSE_HAL_ERROR_CODE(8, 0x0000),        ///< Invalid Nand flash data interface
    cEcHalFctNfidInvalidNdXferMode      = COMPOSE_HAL_ERROR_CODE(8, 0x0001),        ///< Invalid NAND Flash transfer mode
    cEcHalFctNfidInvalidOpMode          = COMPOSE_HAL_ERROR_CODE(8, 0x0002),        ///< Invalid operation mode
    cEcHalFctNfidIdFifoAccessTimeout    = COMPOSE_HAL_ERROR_CODE(8, 0x0003),        ///< NFID ID FIFO access timeout
    /// Subgroup 9: HAL FLC                Errors 0x0509 0000 - 0x0509 FFFF
    cEcHalFctFlcInvalidConfigParam      = COMPOSE_HAL_ERROR_CODE(8, 0x0000),        ///< FLC invalid configuration parameter
    /// Subgroup 10: HAL BDS               Errors 0x050A 0000 - 0x050A FFFF
    cEcHalFctBdsExceedSupportedSize     = COMPOSE_HAL_ERROR_CODE(10, 0x0000),       ///< Exceed HW supported maximum size
    cEcHalFctBdsInvalidSlotNum          = COMPOSE_HAL_ERROR_CODE(10, 0x0001),       ///< Invalid BDS buffer slot number
    cEcHalFctBdsInvalidChIdx            = COMPOSE_HAL_ERROR_CODE(10, 0x0002),       ///< Invalid channel index
    /// Subgroup 11: HAL DMA                Errors 0x050B 0000 - 0x050B FFFF
    /// Subgroup 12: HAL IPC                Errors 0x050C 0000 - 0x050C FFFF
    /// Subgroup 13: HAL DDR                Errors 0x050D 0000 - 0x050D FFFF
    cEcHalDramInitFail                  = COMPOSE_HAL_ERROR_CODE(13, 0x0000),       ///< DRAM initialization failure
    /// Subgroup 14: HAL Timer              Errors 0x050E 0000 - 0x050E FFFF
    /// Subgroup 15: HAL UART               Errors 0x050F 0000 - 0x050F FFFF
    /// Subgroup 16: HAL SPI                Errors 0x0510 0000 - 0x0510 FFFF
    /// Subgroup 17: HAL AVS                Errors 0x0511 0000 - 0x0511 FFFF
    /// Subgroup 18: HAL I2C                Errors 0x0512 0000 - 0x0511 FFFF
    /// Subgroup 19: HAL PMU                Errors 0x0513 0000 - 0x0513 FFFF
    /// Subgroup 20: HAL GPIO               Errors 0x0514 0000 - 0x0514 FFFF
    /// Subgroup 21: HAL ELA                Errors 0x0515 0000 - 0x0515 FFFF
    /// Subgroup 22: HAL SETM               Errors 0x0516 0000 - 0x0516 FFFF
    /// Subgroup 23: HAL Temperature Sensor Errors 0x0517 0000 - 0x0517 FFFF
    /// Subgroup 24: HAL BCM                Errors 0x0518 0000 - 0x0518 FFFF
    /// Subgroup 25: HAL NVMe HMB           Errors 0x051A 0000 - 0x051A FFFF
    cEcHalNvmeHmbcTableInitFailed       = COMPOSE_HAL_ERROR_CODE(25, 0x0000),       ///< HMBC Table initialization done failed
    cEcHalNvmeHmbcTableInitError        = COMPOSE_HAL_ERROR_CODE(25, 0x0001),       ///< HMBC Table Initialization Error Status
    cEcHalNvmeHmbcReadReqFifoFull       = COMPOSE_HAL_ERROR_CODE(25, 0x0002),       ///< HMBC CPU Read Request FIFO Full
    cEcHalNvmeHmbcReadTimeout           = COMPOSE_HAL_ERROR_CODE(25, 0x0003),       ///< HMBC CPU Read Completion FIFO Count zero(read timeout)
    cEcHalNvmeHmbcWriteReqFifoFull      = COMPOSE_HAL_ERROR_CODE(25, 0x0004),       ///< HMBC Write Request FIFO Full.
    cEcHalNvmeHmbcWriteTimeout          = COMPOSE_HAL_ERROR_CODE(25, 0x0005),       ///< HMBC CPU write Completion FIFO Count zero(write timeout)
    cEcHalNvmeHmbcSlotFull              = COMPOSE_HAL_ERROR_CODE(25, 0x0006),       ///< HMB slot full.
    cEcHalNvmeHmbcDmaCmdFull            = COMPOSE_HAL_ERROR_CODE(25, 0x0007),       ///< HMB DMA command FIFO Full.
    cEcHalNvmeHmbcDmaReleaseInvalidCmd  = COMPOSE_HAL_ERROR_CODE(25, 0x0008),       ///< HMB DMA command FIFO Full.

    /// Group 6: Host Layer Error Codes (6)
    /// Subgroup 0: NVMe Command Status Errors 0x0600 0000 - 0x0600 FFFF
    /* It's not allowed to define error codes for NVMe Command Status Code in Error_t,
     * conversion functions defined in NvmeStatusCodes.h shall be used instead.
     * Structure of NVMe Command Status Code: (Group[13:15] + DNR[12] + More[11] + StatusType[10:8] + StatusCode[7:0])
     */
    cEcNvmeStatusCodeBase               = COMPOSE_HOST_ERROR_CODE(0, 0x0000),       ///< See NvmeStatusCodes.h for NVMe specific error code
    /// Subgroup 1: DPP                 Errors 0x0601 0000 - 0x0601 FFFF
    /// Subgroup 2: Asynchronous        Errors 0x0602 0000 - 0x0602 FFFF
    cEcAerWriteToInvalidDoorbell        = COMPOSE_HOST_ERROR_CODE(2, 0x0000),       ///< Host software wrote the doorbell of queue that was not created
    cEcAerInvalidDoorbellWriteValue     = COMPOSE_HOST_ERROR_CODE(2, 0x0001),       ///< Host software attempted to write an invalid doorbell value. Some possible causes of this error are
    cEcAerDiagnosticFailure             = COMPOSE_HOST_ERROR_CODE(2, 0x0002),       ///< A diagnostic failure was detected.
    cEcAerPersistentInternalError       = COMPOSE_HOST_ERROR_CODE(2, 0x0003),       ///< Persistent Internal Error
    cEcAerTransientInternalError        = COMPOSE_HOST_ERROR_CODE(2, 0x0004),       ///< Transient Internal Error
    cEcAerFirmwareImageLoadFail         = COMPOSE_HOST_ERROR_CODE(2, 0x0005),       ///< The firmware image could not be loaded
    /// Subgroup 3: Reset
    cEcData0ResetTo                     = COMPOSE_HOST_ERROR_CODE(3, 0x0000),    ///< Data core 0 reset timeout
    cEcData1ResetTo                     = COMPOSE_HOST_ERROR_CODE(3, 0x0001),    ///< Data core 1 reset timeout
    cEcLut0ResetTo                      = COMPOSE_HOST_ERROR_CODE(3, 0x0002),   ///< Lut core 0 reset timeout
    cEcLut1ResetTo                      = COMPOSE_HOST_ERROR_CODE(3, 0x0003),   ///< Lut core 1 reset timeout
    cEcBufferResetTo                    = COMPOSE_HOST_ERROR_CODE(3, 0x0004),    ///< Buffer reset timeout

    cEcNvmeFuncReset                    = COMPOSE_HOST_ERROR_CODE(3, 0x000A),    ///< SRIOV Function Reset
    /// Group 7: Media Layer Error Codes (7)
    /// Subgroup 0: NAND I/F Errors 0x0700 0000 - 0x0700 FFFF
    cEcNfifUnknownTarget                = COMPOSE_MEDIA_ERROR_CODE(0, 0x0000),      ///< Unknown target NAND flash
    cEcNfifFeatureMismatch              = COMPOSE_MEDIA_ERROR_CODE(0, 0x0001),      ///< feature mismatch
    cEcNfifNotSupportReadParam          = COMPOSE_MEDIA_ERROR_CODE(0, 0x0002),      ///< Not support Read Parameter page
    cEcNfifPkgNotFound                  = COMPOSE_MEDIA_ERROR_CODE(0, 0x0003),      ///< Nand package Not found
    cEcNfifNotSupport                   = COMPOSE_MEDIA_ERROR_CODE(0, 0x0004),      ///< Nand IF not support
    /// Subgroup 1: NAND Indirect I/F Errors 0x0701 0000 - 0x0701 FFFF
    /// Subgroup 2: NAND SEQ I/F Errors 0x0702 0000 - 0x0702 FFFF
    /// Subgroup 3: NAND ECU Errors 0x0703 0000 - 0x0703 FFFF
    /// Subgroup 4: NAND FLC Errors 0x0704 0000 - 0x0704 FFFF
    /// Subgroup 5: NAND PKG Errors 0x0705 0000 - 0x0705 FFFF
    cEcPkgConfigError                   = COMPOSE_MEDIA_ERROR_CODE(5, 0x0000),      ///< Configuration error
    cEcPkgRstError                      = COMPOSE_MEDIA_ERROR_CODE(5, 0x0001),      ///< NAND PKG reset NAND error
    cEcPkgReadIdError                   = COMPOSE_MEDIA_ERROR_CODE(5, 0x0002),      ///< NAND PKG NAND read id error
    cEcPkgReadFeatureError              = COMPOSE_MEDIA_ERROR_CODE(5, 0x0003),      ///< NAND PKG NAND read feature error
    /// Subgroup 6: NAND HLD MIO Errors 0x0706 0000 - 0x0706 FFFF
    cEcMioInvalidEcuMode                = COMPOSE_MEDIA_ERROR_CODE(6, 0x0000),      ///< Invalid ECU mode
    cEcNoMioInternalResources           = COMPOSE_MEDIA_ERROR_CODE(6, 0x0001),      ///< MIO is running out of internal resources
    cEcMioInternalPending               = COMPOSE_MEDIA_ERROR_CODE(6, 0x0002),      ///< MIO is on going
    cEcMioInAbortState                  = COMPOSE_MEDIA_ERROR_CODE(6, 0x0003),      ///< MIO is performing an abort sequence
    cEcMioNotIdle                       = COMPOSE_MEDIA_ERROR_CODE(6, 0x0004),      ///< MIO is not IDLE state
    cEcNoOutstandingCmd                 = COMPOSE_MEDIA_ERROR_CODE(6, 0x0005),      ///< No outstanding command (Mio is in IDLE state)
    cEcMioAbortPendingAlready           = COMPOSE_MEDIA_ERROR_CODE(6, 0x0006),      ///< MIO is already in the abort state
    cEcUnsupportedAbort                 = COMPOSE_MEDIA_ERROR_CODE(6, 0x0007),      ///< Incorrect Abort Request
    cEcMioTimeoutDetect                 = COMPOSE_MEDIA_ERROR_CODE(6, 0x0008),      ///< Timeout detect
    cEcMioUnsupportedRetry              = COMPOSE_MEDIA_ERROR_CODE(6, 0x0009),      ///< Retry mode not supported
    cEcNoRetrySteps                     = COMPOSE_MEDIA_ERROR_CODE(6, 0x000A),      ///< No Retry Steps
    /// Subgroup 7: Translation of mio Errors 0x0707 0000 - 0x0707 FFFF
    cEcMioInitNotDone                   = COMPOSE_MEDIA_ERROR_CODE(7, 0x0000),      ///< Mio Initialization not done
    cEcMioUncorrectable                 = COMPOSE_MEDIA_ERROR_CODE(7, 0x0001),      ///< Mio uncorrectable error
    cEcMioProgramOpErr                  = COMPOSE_MEDIA_ERROR_CODE(7, 0x0002),      ///< Mio program op error
    cEcMioEraseOpErr                    = COMPOSE_MEDIA_ERROR_CODE(7, 0x0003),      ///< Mio erase op error
    cEcMioHlbaMismatch                  = COMPOSE_MEDIA_ERROR_CODE(7, 0x0004),      ///< Mio HLBA mismatch
    cEcMioMpeccErr                      = COMPOSE_MEDIA_ERROR_CODE(7, 0x0005),      ///< Mio MPECC error
    cEcMioUserMcrcErr                   = COMPOSE_MEDIA_ERROR_CODE(7, 0x0006),      ///< Mio user data media CRC error
    cEcMioMetaMcrcErr                   = COMPOSE_MEDIA_ERROR_CODE(7, 0x0007),      ///< Mio metadata media CRC error
    cEcMioRaidErr                       = COMPOSE_MEDIA_ERROR_CODE(7, 0x0008),      ///< Mio RAID error
    cEcMioNumbOfErrorBitOverLimit       = COMPOSE_MEDIA_ERROR_CODE(7, 0x0009),      ///< Mio error bit is high error
    /// Subgroup 8: TBD 0x0708 0000 - 0x0708 FFFF
    /// Subgroup 9: Media Read Errors 0x0709 0000 - 0x0709 FFFF
    cEcMediaReadUnrecoverableError      = COMPOSE_MEDIA_ERROR_CODE(9, 0x0000),      ///< Unrecoverable read error
    cEcMediaReadIdsUnrecoverableError   = COMPOSE_MEDIA_ERROR_CODE(9, 0x0001),      ///< Unrecoverable read error with IDS
    cEcMediaReadErasedError             = COMPOSE_MEDIA_ERROR_CODE(9, 0x0002),      ///< Read erased error
    cEcMediaReadHwllParityError         = COMPOSE_MEDIA_ERROR_CODE(9, 0x0003),      ///< HWLL parity error
    /// Subgroup 10: Media Write Errors 0x070A 0000 - 0x070A FFFF
    cEcMediaWriteCorrectableMpeccErr    = COMPOSE_MEDIA_ERROR_CODE(10, 0x0000),     ///< Correnctable Mpecc error
    cEcMediaWriteUncorrectableMpeccErr  = COMPOSE_MEDIA_ERROR_CODE(10, 0x0001),     ///< Un-CorrenctableMpecc error
    /// Subgroup 11: Media EraseErrors 0x070B 0000 - 0x070B FFFF
    /// Subgroup 12: Media Allocation Errors 0x070C 0000 - 0x070C FFFF
    cEcMediaAllocationInvalidSignature  = COMPOSE_MEDIA_ERROR_CODE(12, 0x0000),     ///< Media allocation invalid signature

    /// Group 8: FTL Layer Error Codes (8)
    /// Subgroup 0: FTL Layer Errors - IO Command Errors 0x0800 0000 - 0x0800 FFFF
    cEcFtlErrorMapping                  = COMPOSE_FTL_ERROR_CODE(0, 0x0000),        ///< FTL mapping error

    /// Group 9: System Module Error Codes (9)
    /// Subgroup 0: System Module Errors - Monitor Commands Errors 0x0900 0000 - 0x0900 FFFF
    cEcMonitorInvalidCommand            = COMPOSE_SYS_MODULE_ERROR_CODE(0, 0x0000), ///< Invalid command code
    /// Subgroup 1: System Module Errors - XModem Errors 0x0901 0000 - 0x0901 FFFF
    cEcXmodemTransferAborted            = COMPOSE_SYS_MODULE_ERROR_CODE(1, 0x0000), ///< Xmodem Transfer Aborted
    cEcXmodemTransferFail               = COMPOSE_SYS_MODULE_ERROR_CODE(1, 0x0001), ///< Xmodem Transfer Failed
    cEcPlpTriggerProsponseCommand       = COMPOSE_SYS_MODULE_ERROR_CODE(1, 0x0002), ///< Plp prospone 

    /// Group 64: MST Error Codes (64)
    /// Subgroup 0: Unified MST Errors 0x4000 0000 - 0x4000 FFFF
    cEcMstDefectListError               = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0000), ///< Defect related error, e.g list not been initialize
    cEcMstExcludedRegionError           = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0001), ///< Excluded region related error, e.g info not exist or get info fail
    cEcMstMediaError                    = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0002), ///< Media related error, e.g media info not found
    cEcMstFwMgrError                    = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0003), ///< Firmware management related error, e.g firmware checksum compare fail
    cEcMstMiscError                     = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0004), ///< Misc function generic error or Ext HW check fail
    cEcMstInitFail                      = COMPOSE_MST_MODULE_ERROR_CODE(0, 0x0005), ///< Object related error, e.g not exist or data storage not been initialize

    /// Subgroup 1: Unified MST Simulation Errors 0x4001 0000 - 0x4001 FFFF
    cEcMstWriteToPatternBlock           = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0000), ///< Over write to pattern block, simulation use only
    cEcMstWriteToDataBlock              = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0001), ///< Over write to au data block, simulation use only.
    cEcMstWriteToDefectBlock            = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0002), ///< Write to defect block, simulation use only.
    cEcMstWriteOrderError               = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0003), ///< Write order wrong, simulation use only.
    cEcMstDoubleErase                   = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0004), ///< Double eraer error, simulation use only.
    cEcMstSimulationFail                = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0005), ///< Generic simulation error
    cEcMstUncaughtException             = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0006), ///< Uncatched exection error.
    cEcMstRepeatThisCmd                 = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0007), ///< Exection error code for SPOR.
    cEcMstRebootNormalMode              = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0008), ///< Reboot to normal mode failed
    cEcMstRebootSafeModePcie            = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x0009), ///< Reboot to safe mode - Pcie failed
    cEcMstRebootSafeModeUart            = COMPOSE_MST_MODULE_ERROR_CODE(1, 0x000A), ///< Reboot to safe mode - Uart failed

    /// Subgroup 2: Unified MST Data Storage Errors 0x4002 0000 - 0x4002 FFFF
    cEcMstDataStorageNotInitialized     = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0000), ///< Data storage parameter not intial
    cEcMstDataStorageReadOnly           = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0001), ///< Data storage is in critical state, abort all write data storage operation
    cEcMstDataStorageInvalidSignature   = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0002), ///< Read invalid signature from Md or Mdr
    cEcMstDataStorageNoValidDataFound   = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0003), ///< Can't find data in NAND
    cEcMstDataStorageIncompleteCopies   = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0004), ///< MD or MDR not complete, possible meet SPOR
    cEcMstDataStorageNeedToMigrate      = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0005), ///< MD or MDR Need to do migrate, possible meet SPOR
    cEcMstDataStorageObjectIdMismatch   = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0006), ///< The object id in Md and MDR mismatch
    cEcMstDataStorageNoEnoughResource   = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0007), ///< The block in MD or MDR is not enough
    cEcMstObjectManagerGetRootError     = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0008), ///< Failed to get Object Manager Root
    cEcMstObjectManagerUpdateError      = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x0009), ///< Failed to update Object Manager
    cEcMstObjectManagerInitialError     = COMPOSE_MST_MODULE_ERROR_CODE(2, 0x000A), ///< Failed to initial Object Manager

    /// Group 128: SIP Status Error Codes (128)
    /// Subgroup 0: SIP Operation Error Code    Errors 0x8000 0000 - 0x8000 FFFF
    cEcSipAuthenticationFail                = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0000),   ///< User authentication fail
    cEcSipFirmwareDownloadVersionFail       = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0001),   ///< Firmware download security version check fail
    cEcSipFirmwareDownloadSignatureFail     = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0002),   ///< Firmware download signature check fail
    cEcSipFirmwareDownloadCrcCheckFail      = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0003),   ///< Firmware download signature check fail
    cEcSipFirmwareDownloadLoaderCheckSumFail= COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0004),   ///< Firmware download signature check fail
    cEcSipFirmwareDownloadSblCheckSumFail   = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0005),   ///< Firmware download signature check fail
    cEcSipFirmwareDownloadIllegalTarFile    = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0006),   ///< Firmware download signature check fail
    cEcSipFirmwareDownloadIllegalBinSize    = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0006),   ///< Firmware download signature check fail

    // cEcSipCrossRange                        = COMPOSE_SIP_MODULE_ERROR_CODE(0, 0x0003),   ///< Data access cross range

    /// Subgroup 1: Tcg Opal Interface Error as Handling Common TPer Errors of TCG SIIS spec   Errors 0x8001 0000 - 0x8001 FFFF
    cEcSipTcgOpalIfGood                                 = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0000),   ///< Good
    cEcSipTcgOpalIfInvalidSecurityProtocolIdParam       = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0001),   ///< Invalid Security Protocol ID parameter
    cEcSipTcgOpalIfInvalidTransferLenOnIfSendParam      = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0002),   ///< Invalid Transfer Length parameter on IF-SEND
    cEcSipTcgOpalIfOtherInvalidCmdParameter             = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0003),   ///< Other Invalid Command Parameter
    cEcSipTcgOpalIfSyncProtocolViolation                = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0004),   ///< Synchronous Protocol Violation
    cEcSipTcgOpalIfDataProtectionError                  = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0005),   ///< Data Protection Error
    cEcSipTcgOpalIfInvalidSecurityState                 = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0006),   ///< Invalid Security State
    cEcSipTcgOpalIfAccessDenied                         = COMPOSE_SIP_MODULE_ERROR_CODE(1, 0x0007),   ///< Operation Denied

    /// Subgroup 5: SIP Module Management Error Code     Errors Errors 0x8005 0000 - 0x8005 FFFF
    cEcSipSwapInOutPending                  = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0000),   ///< There is swap in/out pending already
    cEcSipSaveImmediateError                = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0001),   ///< Sip overlay swap out fail immediately
    cEcSipRestoreImmediateError             = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0002),   ///< Sip overlay swap in fail immediately
    cEcSipSwapOutNotReady                   = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0003),   ///< Sip overlay is not ready to be swapped out
    cEcSipSaveRWDataError                   = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0004),   ///< Sip overlay swap out fail with callback
    cEcSipRestoreRWDataError                = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0005),   ///< Sip overlay swap in fail with callback
    cEcSipStateWillNotAllow                 = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0006),   ///< Current state will not allow the request
    cEcSipInvalidBufferNumBytesInvalid      = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0007),   ///< The number of bytes in the buffer is invalid
    cEcSipMediaError                        = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0008),   ///< An error occurred during file IO
    cEcSipInitializationFailure             = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x0009),   ///< Sip_Init() could not initialize the system
    cEcSipReadShadowMbrTableNotReady        = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x000A),   ///< Read Shadow MBR Table need to retry
    cEcSipAesError                          = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x000B),   ///< An AES error was detected
    cEcSipEncryptionError                   = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x000C),   ///< An AES Encryption error was detected
    cEcSipDecryptionError                   = COMPOSE_SIP_MODULE_ERROR_CODE(5, 0x000D),   ///< An AES Decryption error was detected

    cEcErrorCodeEnd
} Error_t;

#ifdef __cplusplus
}
#endif
