//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
//
//! @file
//! @brief NVMe Controller Standard registers
//!
//! Doc Version: INTERNAL
//! Doc Date: 11/22/2016
// =================================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stddef.h>
#include "SysTypes.h"
/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define BP_READ_UNIT        (4 * KBYTE)
#define BP_SIZE_UNIT        (128 * KBYTE)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief NVMe CAP register Command Set Supported
typedef enum
{
    cNvmeCapCssNvmCmdSet    = BIT(0),       ///< NVM Command Set
    cNvmeCapCssNonIoCmd     = BIT(7)        ///< Non-I/O command set is supported
} NvmeCapCss_t;

/// @brief NVMe CAP register Arbitration Mechanism Supported
typedef enum
{
    cNvmeCapAmsWeightedRr   = BIT(0),       ///< Weighted Round-Robin with urgent priority class
    cNvmeCapAmsVsc          = BIT(1)        ///< vendor specific
} NvmeCapAms_t;

/// @brief CMB size unit mode
typedef enum
{
    cCmbSizeUnit4K                = 0,   ///< 0h: 4K
    cCmbSizeUnit64K               = 1,   ///< 1h: 64K
    cCmbSizeUnit1M                = 2,   ///< 2h: 1M
    cCmbSizeUnit16M               = 3,   ///< 3h: 16M
    cCmbSizeUnit256M              = 4,   ///< 4h: 256M
    cCmbSizeUnit4G                = 5,   ///< 5h: 4G
    cCmbSizeUnit64G               = 6,   ///< 5h: 64G
    cCmbSizeUnitInvalid                  ///< rsvd
} NvmeCmbSizeUnitMode_t;

/// @brief NVMe controller capabilities
typedef union
{
    uint64_t all;
    struct
    {
        uint64_t MQES       :16;            ///< BIT [15:0] Maximum Queue Entries Supported
        uint64_t CQR        : 1;            ///< BIT [16] Contiguous Queues Required
        uint64_t AMS        : 2;            ///< BIT [18:17] Arbitration Mechanism Supported
        uint64_t reserved19 : 5;            ///< BIT [23:19] Reserved
        uint64_t TO         : 8;            ///< BIT [31:24] Timeout
        uint64_t DSTRD      : 4;            ///< BIT [35:32] Doorbell Stride
        uint64_t NSSRS      : 1;            ///< BIT [36] NVM Subsystem Reset Supported
        uint64_t CSS        : 8;            ///< BIT [44:37] Command Sets Supported
        uint64_t BPS        : 1;            ///< BIT [45] Boot Partition Supported
        uint64_t CPS        : 2;            ///< BIT [47:46] Controller Power Scope
        uint64_t MPSMIN     : 4;            ///< BIT [51:48] Memory Page Size Minimum
        uint64_t MPSMAX     : 4;            ///< BIT [55:52] Memory Page Size Maximum
        uint64_t PMRS       : 1;            ///< BIT [56] Persistent Memory Region Supported
        uint64_t CMBS       : 1;            ///< BIT [57] Controller Memory Buffer Supported
        uint64_t NSSS       : 1;            ///< BIT [58] NVM Subsystem Shutdown Supported
        uint64_t CRWMS      : 1;            ///< BIT [59] Controller Ready With Media Support
        uint64_t CRIMS      : 1;            ///< BIT [60] Controller Ready Independent of Media Support
        uint64_t reserved56 : 3;            ///< BIT [63:61] Reserved
    } b;
} NvmeCap_t;
COMPILE_ASSERT(sizeof(NvmeCap_t)==8, "NvmeCap_t size shall be 8");

/// @brief NVMe Version
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t TER        : 8;            ///< BIT [8:0] Tertiary Version Number
        uint32_t MNR        : 8;            ///< BIT [15:8] Minor Version Number
        uint32_t MJR        :16;            ///< BIT [31:16] Major Version Number
    } b;
} NvmeVersion_t;
COMPILE_ASSERT(sizeof(NvmeVersion_t)==4, "NvmeVersion_t size shall be 4");

/// @brief NVMe Interrupt Mask Set
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t IVMS       :32;            ///< BIT [31:0] Interrupt Vector Mask Set
    } b;
} NvmeIntrMaskSet_t;

/// @brief NVMe Interrupt Mask Clear
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t IVMC       :32;            ///< BIT [31:0] Interrupt Vector Mask Clear
    } b;
} NvmeIntrMaskClr_t;

// @brief CMBLOC – Controller Memory Buffer Location
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t BIR        : 3;            ///< BIT[2:0] Base Indicator Register
        uint32_t CQMMS      : 1;            ///< BIT[3] CMB Queue Mixed Memory Support
        uint32_t CQPDS      : 1;            ///< BIT[4] CMB Queue Physically Discontiguous Support
        uint32_t CDPMLS     : 1;            ///< BIT[5] CMB Data Pointer Mixed Locations Support
        uint32_t CDPCILS    : 1;            ///< BIT[6] CMB Data Pointer and Command Independent Locations Support
        uint32_t CDMMMS     : 1;            ///< BIT[7] CMB Data Metadata Mixed Memory Support
        uint32_t CQDA       : 1;            ///< BIT[8] CMB Queue Dword Alignment
        uint32_t Reserved   : 3;            ///< BIT[11:9] Reserved
        uint32_t OFST       :20;            ///< BIT[31:12] Offset
    } b;
} NvmeCmbLoc_t;
COMPILE_ASSERT(sizeof(NvmeCmbLoc_t)==4, "NvmeCmbLoc_t size shall be 4");

// @brief CMBSZ – Controller Memory Buffer Size
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t SQS        : 1;            ///< BIT[0] Submission Queue Support
        uint32_t CQS        : 1;            ///< BIT[1] Completion Queue Support
        uint32_t LISTS      : 1;            ///< BIT[2] PRP SGL List Support
        uint32_t RDS        : 1;            ///< BIT[3] Read Data Support
        uint32_t WDS        : 1;            ///< BIT[4] Write Data Support
        uint32_t Reserved   : 3;            ///< BIT[7:5] Reserved
        uint32_t SZU        : 4;            ///< BIT[11:8] Size Units
        uint32_t SZ         :20;            ///< BIT[31:12] Size
    } b;
} NvmeCmbSz_t;
COMPILE_ASSERT(sizeof(NvmeCmbSz_t)==4, "NvmeCmbLoc_t size shall be 4");

/// @brief NVMe Controller Configuration register Shutdown Notification
typedef enum
{
    cNvmeCcShnNo        = 0,        ///< No Notification
    cNvmeCcShnNormal,               ///< Normal Shutdown Notification
    cNvmeCcShnAbrupt,               ///< Abrupt Shutdown Notification
    cNvmeCcShnInvalid               ///< Reserved
} NvmeCcShn_t;

/// @brief NVMe Controller Configuration register Arbitration Mechanism Selected
typedef enum
{
    cNvmeCcAmsRr        = 0,        ///< Round-Robin
    cNvmeCcAmsWeightedRr,           ///< Weighted Round-Robin with urgent priority class
    cNvmeCcAmsVsc       = 7,        ///< Vendor Specific
    cNvmeCcAmsInvalid               ///< Reserved
} NvmeCcAms_t;

/// @brief NVMe Controller Configuration register Command Set Selected
typedef enum
{
    cNvmeCcCssNvmCmdSet    = 0,       ///< NVM Command Set
    cNvmeCcCssAdminOnly    = 7        ///< Non-I/O command set is supported
} NvmeCcCss_t;

/// @brief NVMe Controller Configuration
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t EN         : 1;        ///< BIT[0] Enable
        uint32_t reserved1  : 3;        ///< BIT[3:1] Reserved
        uint32_t CSS        : 3;        ///< BIT[6:4] I/O Command Set Selected
        uint32_t MPS        : 4;        ///< BIT[10:7] Memory Page Size
        uint32_t AMS        : 3;        ///< BIT[13:11] Arbitration Mechanism Selected
        uint32_t SHN        : 2;        ///< BIT[15:14] Shutdown Notification
        uint32_t IOSQES     : 4;        ///< BIT[19:16] I/O Submission Queue Entry Size
        uint32_t IOCQES     : 4;        ///< BIT[23:20] I/O Completion Queue Entry Size
        uint32_t CRIME      : 1;        ///< BIT[24] Controller Ready Independent of Media Enable
        uint32_t reserved24 : 7;        ///< BIT[31:25] Reserved
    } b;
} NvmeConfiguration_t;
COMPILE_ASSERT(sizeof(NvmeConfiguration_t)==4, "NvmeConfiguration_t size shall be 4");

/// @brief NVMe Controller Configuration register Shutdown Notification
typedef enum
{
    cNvmeCcShStNoRequest,               ///< Normal Operation, No Shutdown requested
    cNvmeCcShStOccurring,               ///< Shutdown Processing Occurring
    cNvmeCcShStComplete,                ///< Shutdown Processing Complete
    cNvmeCcShStInvalid                  ///< Reserved
} NvmeCcShSt_t;

/// @brief NVMe Controller Status
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t RDY    : 1;            ///< BIT[0] Ready
        uint32_t CFS    : 1;            ///< BIT[1] Controller Fatal Status
        uint32_t SHST   : 2;            ///< BIT[3:2] Shutdown Status
        uint32_t NSSRO  : 1;            ///< BIT[4] NVM Subsystem Reset Occurred
        uint32_t PP     : 1;            ///< BIT[5] Processing Paused
        uint32_t ST     : 1;            ///< BIT[6] Shutdown Type
        uint32_t rsvd   :25;
    } b;
} NvmeStatus_t;

static const uint32_t cNvmeResetSignature = 0x4E564D65; // "NVMe"

/// @brief NVMe Admin Queue Attributes
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t ASQS       :12;        ///< BIT[11:0] Admin Submission Queue Size
        uint32_t reserved12 : 4;        ///< BIT[12:15] Reserved
        uint32_t ACQS       :12;        ///< BIT[27:16] Admin Completion Queue Size
    } b;
} NvmeAdminQueueAttr_t;

/// @brief NVMe Doorbell registers
typedef struct
{
    uint32_t SQTDBL;       ///< Submission Queue Tail Doorbell
    uint32_t CQHDBL;       ///< Competion Queue Head Doorbell
} NvmeDoorbell_t;

/// @brief NVMe Boot Partition Information register Read Status
typedef enum
{
    cNvmeBpiRsNoRequested           = 0,        ///< No requested
    cNvmeBpiRsInProgress,                       ///< Boot Partition read in progress
    cNvmeBpiRsCompleteWithOutError,             ///< Boot Partition read complete without error
    cNvmeBpiRsCompleteWithError                 ///< Boot Partition read complete with error
} NvmeBpiRs_t;

/// @brief NVMe Boot Partition ID
typedef enum
{
    cNvmeBpId0 = 0,        ///< Boot Partition ID 0
    cNvmeBpId1,            ///< Boot Partition ID 1
    cNvmeBpNum             ///< Boot Parition Number
} NvmeBpId_t;

/// @brief NVMe Boot Partition Information
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t BPSZ           :15;        ///< BIT[14:0] Boot Partition Size
        uint32_t reserved15     : 9;        ///< BIT[23:15] Reserved
        uint32_t BRS            : 2;        ///< BIT[25:24] Boot Read Status
        uint32_t reserved126    : 5;        ///< BIT[30:26] Reserved
        uint32_t ABPID          : 1;        ///< BIT[31] Active Boot Partition Id
    } b;
} NvmeBootPartitionInfo_t;

/// @brief NVMe Boot Partition Read Select
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t BPRSZ          :10;        ///< BIT[9:0] Boot Partition Read Size
        uint32_t BPROF          :20;        ///< BIT[29:10] Boot Partition Read Offset
        uint32_t reserved30     : 1;        ///< BIT[30] Reserved
        uint32_t BPID           : 1;        ///< BIT[31] Boot Partition Id for read
    } b;
} NvmeBootPartitionReadSelect_t;

// @brief NSSD - Nvme Subsystem Shutdown (Offset 64h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t NSSC      : 32;             ///< BIT[31:0] Nvme Subsystem Shutdown Control
    } b;
} NvmeNssd_t;
COMPILE_ASSERT(sizeof(NvmeNssd_t)==4, "NvmeNssd_t size shall be 4");

/// @brief Controller Ready Timeouts (Offset 68h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t CRWMT       :16;            ///< BIT [15:0]  Controller Ready With Media Timeout
        uint32_t CRIMT       :16;            ///< BIT [16] Controller Ready Independent of Media Timeout
    } b;
} NvmeCrto_t;
COMPILE_ASSERT(sizeof(NvmeCrto_t)==4, "NvmeCrto_t size shall be 4");

// @brief PMRCAP - Persistent Memory Region Capabilities (Offset E00h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t Rsv1       : 3;            ///< BIT[2:0] Reserved
        uint32_t RDS        : 1;            ///< BIT[3]   Read Data Support
        uint32_t WDS        : 1;            ///< BIT[4]   Write Data Support
        uint32_t BIR        : 3;            ///< BIT[7:5] Base Indicator Register
        uint32_t PMRTU      : 2;            ///< BIT[9:8] Persistent Memory Region Time Units
        uint32_t PMRWBM     : 4;            ///< BIT[13:10] Persistent Memory Region Write Barrier Mechanisms
        uint32_t Rsv2       : 2;            ///< BIT[15:14] Reserved
        uint32_t PMRTO      : 8;            ///< BIT[23:16] Persistent Memory Region Capabilities
        uint32_t CMSS       : 1;            ///< BIT[24]    Controller Memory Space Supported
        uint32_t Rsv3       : 7;            ///< BIT[31:25] Reserved
    } b;
} NvmePmrCap_t;
COMPILE_ASSERT(sizeof(NvmePmrCap_t)==4, "NvmePmrCap_t size shall be 4");

// @brief PMRCTL - Persistent Memory Region Control (Offset E04h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t EN       : 1;             ///< BIT[0]    Enable
        uint32_t Rsv      : 31;            ///< BIT[31:1] Reserved
    } b;
} NvmePmrCtl_t;
COMPILE_ASSERT(sizeof(NvmePmrCtl_t)==4, "NvmePmrCtl_t size shall be 4");

// @brief PMRSTS - Persistent Memory Region Status (Offset E08h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t ERR       : 8;             ///< BIT[7:0]   Error
        uint32_t NRDY      : 1;             ///< BIT[8]     Not Ready
        uint32_t HSTS      : 3;             ///< BIT[11:9]  Health Status
        uint32_t CBAI      : 1;             ///< BIT[12]    Controller Base Address Invalid
        uint32_t Rsv       : 19;            ///< BIT[31:13] Reserved
    } b;
} NvmePmrSts_t;
COMPILE_ASSERT(sizeof(NvmePmrSts_t)==4, "NvmePmrSts_t size shall be 4");

// @brief PMREBS - Persistent Memory Region Elasticity Buffer Size (Offset E0Ch)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t PMRSZU    : 4;             ///< BIT[3:0]  PMR Elasticity Buffer Size Units
        uint32_t RDBYPASS  : 1;             ///< BIT[4]    Read Bypass Behavior
        uint32_t Rsv1      : 3;             ///< BIT[7:5]  Reserved
        uint32_t PMRWBZ    : 24;            ///< BIT[31:8] PMR Elasticity Buffer Size Base
    } b;
} NvmePmrEbs_t;
COMPILE_ASSERT(sizeof(NvmePmrEbs_t)==4, "NvmePmrEbs_t size shall be 4");

// @brief PMRSWTP - Persistent Memory Region Sustained Write Throughput (Offset E10h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t PMRSWTU   : 4;             ///< BIT[3:0]  PMR Sustained Write Throughput Units
        uint32_t Rsv1      : 4;             ///< BIT[7:4]  Reserved
        uint32_t PMRSWTV   : 24;            ///< BIT[31:8] PMR Sustained Write Throughput
    } b;
} NvmePmrSwtp_t;
COMPILE_ASSERT(sizeof(NvmePmrSwtp_t)==4, "NvmePmrSwtp_t size shall be 4");

// @brief PMRMSCL - Persistent Memory Region Memory Space Control Lower (Offset E14h)
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t Rsv2      : 1;             ///< BIT[0]     Reserved
        uint32_t CMSE      : 1;             ///< BIT[1]     Controller Memory Space Enable
        uint32_t Rsv1      : 10;            ///< BIT[11:02] Reserved
        uint32_t CBA       : 20;            ///< BIT[31:12] Controller Base Address
    } b;
} NvmePmrMscl_t;
COMPILE_ASSERT(sizeof(NvmePmrMscl_t)==4, "NvmePmrMscl_t size shall be 4");

/// @brief NVMe Controller register, refer to soc spec '49.3.2.1 NVMe Controller Register Structure'
// #pragma pack(4)
typedef struct
{
    NvmeCap_t CAP;                ///< 00h  Controller Capabilities
    NvmeVersion_t VS;             ///< 08h  Version
    NvmeIntrMaskSet_t INTMS;      ///< 0Ch  Interrupt Mask Set
    NvmeIntrMaskClr_t INTMC;      ///< 10h  Interrupt Mask Clear
    NvmeConfiguration_t CC;       ///< 14h  Controller Configuration
    uint32_t reserved18h;         ///< 18h  Reserved
    NvmeStatus_t CSTS;            ///< 1Ch  Controller Status
    uint32_t NSSR;                ///< 20h  NVM Subsystem Reset (Optional)
    NvmeAdminQueueAttr_t AQA;     ///< 24h  Admin Queue Attributes
    uint64_t ASQB;                ///< 28h  Admin Submission Queue Base
    uint64_t ACQB;                ///< 30h  Admin Completion Queue Base
    NvmeCmbLoc_t CMBLOC;          ///< 38h Controller Memory Buffer Location (Optional)
    NvmeCmbSz_t  CMBSZ;           ///< 3Ch Controller Memory Buffer Size (Optional)
    NvmeBootPartitionInfo_t BPINFO; ///< 40h  Boot Partition Information
    NvmeBootPartitionReadSelect_t BPRSEL;   ///< 44h  Boot Partition Read Select
    uint64_t BPMBL;               ///< 48h  Boot Partition Memory Buffer Location
    uint64_t CMBMSC;              ///< 50h Controller Memory Buffer Memory Space Control (Optional)
    uint32_t CMBSTS;              ///< 58h Controller Memory Buffer Status (Optional)
    uint32_t rsvd1[2];            ///< RSV
    NvmeNssd_t NSSD;              ///< 64h NVM Subsystem Shutdown (Optional)
    NvmeCrto_t CRTO;              ///< 68h Controller Ready Timeouts (Optional)
    uint32_t rsvd2;               ///< RSV
    NvmePmrCap_t PMRCAP;          ///< Persistent Memory Capabilities (Optional)
    NvmePmrCtl_t PMRCTL;          ///< Persistent Memory Region Control (Optional)
    NvmePmrSts_t PMRSTS;          ///< Persistent Memory Region Status (Optional)
    NvmePmrEbs_t PMREBS;          ///< Persistent Memory Region Elasticity Buffer Size
    NvmePmrSwtp_t PMRSWTP;        ///< Persistent Memory Sustained Write Throughput (Optional)
    NvmePmrMscl_t PMRMSCL;        ///< Persistent Memory Region Controller Memory Space Control Lower(Optional)
    uint32_t PMRMSCH;             ///< Persistent Memory Region Controller Memory Space Control Upper(Optional)
    uint32_t rsvd3[9];
} NvmeController_t;
COMPILE_ASSERT(sizeof(NvmeController_t)==44 * 4, "NvmeController_t size shall be 36 * 4");
// #pragma pack()
#ifdef __cplusplus
}
#endif
