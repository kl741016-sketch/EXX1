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
#include "SysInfoTypes.h"
#include "HalNvmeController.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------


enum
{
    cIdentifierTypeRsvd     = 0x0,
    cIdentifierTypeEUI64    = 0x1,
    cIdentifierTypeNGUID    = 0x2,
    cIdentifierTypeUUID     = 0x3,
};

enum
{
    cIdentifierLengthRsvd     = 0x0,
    cIdentifierLengthEUI64    = 0x8,
    cIdentifierLengthNGUID    = 0x10,
    cIdentifierLengthUUID     = 0x10,
};

enum
{
    cCSI0_NvmCmdSet            = 0x0,
    cCSI1_KeyValueCmdSet       = 0x1,
    cCSI2_ZonedNamespaceCmdSet = 0x2,
};

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define NVME_ABORT_COMMAND_LIMIT        4           ///< Abort Command Limit (IDFY 258)

#define NVME_ASYNC_EVENT_LIMIT          6           ///< Asynchronous Event Request Limit (IDFY 259)

#define NVME_NUM_OF_FW_SLOTS            2           ///< number of firmware slots (IDFY 260[3:1])
//#define NVME_ERROR_LOG_ENTIRIES         0x80           ///< Error Log Page Entries (IDFY 262)
#define NVME_NUM_OF_POWER_STATES        4           ///< Number of Power States Support (IDFY 263)

#define IDENTIFY_DATA_BUFFER_SIZE       (4 * KBYTE)
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief Identify  Power State Descriptor Data Structure
typedef struct
{
    uint32_t MP:16;             ///< Maximum Power              (bits[15:00])
    uint32_t reserved16:8;      ///< Reserved                   (bits[23:16])
    uint32_t MPS:1;             ///< Max Power Scale            (bits[24])
    uint32_t NOPS:1;            ///< Non-Operational State      (bits[25])
    uint32_t reserved26:6;      ///< Reserved                   (bits[31:26])
    uint32_t ENLAT;             ///< Entry Latency              (bits[63:32])
    uint32_t EXLAT;             ///< Exit Latency               (bits[95:64])
    uint32_t RRT:5;             ///< Relative Read Throughput   (bits[100:96])
    uint32_t reserved101:3;     ///< Reserved                   (bits[103:101])
    uint32_t RRL:5;             ///< Relative Read Latency      (bits[108:104])
    uint32_t reserved109:3;     ///< Reserved                   (bits[111:109])
    uint32_t RWT:5;             ///< Relative Write Throughput  (bits[116:112])
    uint32_t reserved117:3;     ///< Reserved                   (bits[119:117])
    uint32_t RWL:5;             ///< Relative Write Latency     (bits[124:120])
    uint32_t reserved125:3;     ///< Reserved                   (bits[127:125])
    uint32_t IDLP:16;           ///< Idle Power                 (bits[143:128])
    uint32_t reserved144:6;     ///< Reserved                   (bits[149:144])
    uint32_t IPS:2;             ///< Idle Power Scale           (bits[151:150])
    uint32_t reserved152:8;     ///< Reserved                   (bits[159:152])
    uint32_t ACTP:16;           ///< Active Power               (bits[175:160])
    uint32_t APW:3;             ///< Active Power Workload      (bits[178:176])
    uint32_t reserved179:3;     ///< Reserved                   (bits[181:179])
    uint32_t APS:2;             ///< Active Power Scale         (bits[183:182])
    uint32_t reserved184:8;     ///< reserved                   (bits[191:184])
    uint64_t reserved192;       ///< reserved                   (bits[255:192])

} PowerStateDescriptor_t;
COMPILE_ASSERT(sizeof(PowerStateDescriptor_t) == 32, "Power State Descriptor size shall be 32");

/// @brief Identify LBA Format Data Structure, NVM Command Set Specific
typedef struct
{
    uint32_t  MS:16;           ///< Meta data Size (bits[15:00])
    uint32_t  LBADS:8;         ///< LBA Data Size (bits[23:16])
    uint32_t  RP:2;            ///< Relative Performance (bits[25:24])
    uint32_t  reserved26:6;    ///< Reserved (bits[31:26])

} LbaFormatData_t;
COMPILE_ASSERT(sizeof(LbaFormatData_t) == 4, "Lba Format Data size shall be 4");

typedef struct
{
        uint16_t SECURITY:1;             ///< controller supports the Security Send and Security Receive commands (bits[00])
        uint16_t FORMAT:1;               ///< controller supports the Format NVM command (bits[01])
        uint16_t FW_DOWNLOAD:1;          ///< controller supports the Firmware Activate and Firmware Download commands (bits[02])
        uint16_t NAMESPACE_MA_AT:1;      ///< controller supports the Nanespace Management and Namespace Attachment
        uint16_t DEVICE_ST:1;
        uint16_t DIRECTIVES:1;
        uint16_t NVME_MI:1;
        uint16_t VIRTUALIZATION:1;
        uint16_t DOORBELL:1;
        uint16_t GET_LBA_STATUS:1;
        uint16_t reserved256:6;               ///< Reserved (bits[15:10])
} NvmeIdentifyOACS_t;

/// @brief NVMe Identify structure
typedef struct
{
                                        /// Controller Capabilities and Features
    uint16_t VID;                       ///< PCI Vendor ID (bytes[01:00])
    uint16_t SSVID;                     ///< PCI Subsystem Vendor ID ((bytes[03:02])
    uint8_t  SN[20];                    ///< Serial Number (bytes[23:04])
    uint8_t  MN[40];                    ///< Model Number (bytes[63:24])
    uint8_t  FR[8];                     ///< Firmware Revision (bytes[71:64])
    uint32_t RAB:8;                     ///< Recommended Arbitration Burst (bytes[72])
    uint32_t IEEE:24;                   ///< IEEE OUI Identifier (bytes[75:73])

                                                   /// Controller Multi-Path I/O and Namespace Sharing Capabilities (bytes[76])
    uint8_t  CMIC_TWO_OR_MORE_PCIE_PORTS:1;        ///< NVM subsystem may contain two or more physical PCI Express ports (bits[00])
    uint8_t  CMIC_TWO_OR_MORE_PCIE_CONTROLLERS:1;  ///< NVM subsystem may contain two or more controllers (bits[01])
    uint8_t  CMIC_SR_IOV_ASSOCIATED:1;             ///< controller is associated with an SR-IOV Virtual Function (bits[02])
    uint8_t  CMIC_ASYMMETRIC_NAMESPACE_ACCESS_REPORTING:1;///<NVM subsystem supports Asymmetric Namespace Access Reporting.(bits[03])
    uint8_t  reserved76:4;                         ///< Reserved (bits[07:02])

    uint8_t  MDTS;                      ///< Maximum Data Transfer Size (bytes[77])
    uint16_t CNTLID;                    ///< Controller ID (bytes[79:78])
    uint32_t VER;                       ///< Version (bytes[83:80])

    uint32_t RTD3R;                     ///< RTD3R    (bytes[87:84])
    uint32_t RTD3E;                     ///< RTD3E    (bytes[91:88])

    union
    {
        uint32_t OAES;
        struct
        {
        uint32_t reserved92:8; 
        uint32_t OAES_NAMESPACE_ATTRIBUTE_NOTICES:1;
        uint32_t OAES_NAMESPACE_ACTIVATION_NOTICES:1;          
        uint32_t reserved93:1;
        uint32_t OAES_ASYMMETRIC_NAMESPACE_ACCESS_CHANGE_NOTICES:1;
        uint32_t OAES_PREDICTABLE_LATENCY_EVENT_AGGREGATE_LOG_CHANGE:1;
        uint32_t OAES_LBA_STATUS_INFORMATION_NOTICES:1;
        uint32_t OAES_ENDURANCE_GROUP_EVENT_AGGREGATE_LOG_PAGE_CHANGE:1;
        uint32_t reserved94:16;
        };
    };   

    uint32_t                CTRATT_reserved0:7;
    uint32_t                CTRATT_NG:1;
    uint32_t                CTRATT_SQ:1;
    uint32_t                CTRATT_UUID:1;                              ///< UUID List (bits[09])
    uint32_t                CTRATT_reserved96:22;

    uint16_t    RRLS;
    uint8_t  reserved102[9];   ///< Reserved (bytes[110:102]) 
    uint8_t  CNTRLTYPE;

    uint8_t  reserved112[141];             ///< Reserved (bytes[252:112])

    ///< Byte240:Byte255 define in MI spec 8.1
    uint8_t NVMSR_NVMESD:1;
    uint8_t NVMSR_NVMEE:1;
    uint8_t reserved253:6;
    union
    {
        uint8_t VWCI;           ///< VPD Write Cycle Information (bytes[254])
        struct
        {
            uint8_t  VWCR  :7;  ///< VPD Write Cycles Remaining
            uint8_t  VWCRV :1;  ///< VPD Write Cycle Remaining Valid
        };
    };

    uint8_t MEC_SMBUSME:1;
    uint8_t MEC_PCIEME:1;
    uint8_t reserved255:6;  
                                              /// Admin Command Set Attributes & Optional Controller Capabilities
                                              ///< Optional Admin Command Support (bytes[257:256])                                     
    NvmeIdentifyOACS_t OACS;

    uint8_t  ACL;                       ///< Abort Command Limit (bytes[258])
    uint8_t  AERL;                      ///< Asynchronous Event Request Limit (bytes[259])

                                                    ///< Firmware Updates (bytes[260])
    uint8_t  FRMW_FIRST_FIRMWARE_SLOT_RD_ONLY:1;    ///< indicates that the first firmware slot (slot 1) is read only (bits[00])
    uint8_t  FRMW_NUM_OF_DEVICE_SUPPORTED:3;        ///< indicate the number of firmware slots that the device supports (bits[03:01])
    uint8_t  FRMW_WITHOUT_RESET_SUPPORTED:1;        ///<indicates that the controller supports firmware activation without a reset(bits[04])
    uint8_t  reserved260:3;               ///< Reserved (bits[07:04])

    union
    {
        uint8_t LPA;
        struct
        {
            uint8_t  LPA_SUP_SMART:1;                            ///< controller supports the SMART / Health information log page on a per namespace basis (bits[00])
            uint8_t  LPA_SUP_COMMAND_EFFECTS:1;                  ///< controller supports the Command Effects log page  (bits[01])
            uint8_t  LPA_SUP_LOGPAGE_EXTENDED:1;                 ///< controller supports extended data for Get Log Page  (bits[02])
            uint8_t  LPA_SUP_LOGPAGE_TELEMETRY:1;                ///< controller supports the Telemetry logpage  (bits[03])
            uint8_t  LPA_SUP_LOGPAGE_PERSISTENT:1;               ///< controller supports the Persistent Event Log logpage  (bits[03])
            uint8_t  LPA_SUP_LOGPAGE_0:1;                        ///< Log Page Attribute (bits[05])
            uint8_t  LPA_SUP_LOGPAGE_TELEMETRY_DATAAREA4:1;
            uint8_t  reserved261_7:1;                              ///< Log Page Attribute (bits[07])
        };
    };

    uint8_t  ELPE;                      ///< Error Log Page Entries (bytes[262])
    uint8_t  NPSS;                      ///< Number of Power States Support (bytes[263])

                                        ///< Admin Vendor Specific Command Configuration (bytes[264])
    uint8_t  AVSCC:1;                   ///< indicates that all Admin Vendor Specific Commands use the format defined in Figure 13 (bits[00])
    uint8_t  reserved264:7;             ///< Reserved (bits[07:01])

                                        ///< Autonomous Power State Transition Attributes (bytes[265])
    uint8_t  APSTA:1;                   ///< controller supports autonomous power state transitions (bits[00])
    uint8_t  reserved265:7;             ///< Reserved (bits[07:01])

    uint16_t WCTEMP;                    ///< Warning Composite Temperature Threshold (bytes[267:266])
    uint16_t CCTEMP;                    ///< Critical Composite Temperature Threshold (bytes[269:268])
    uint16_t MTFA;                      ///< This field is specified in 100 millisecond (bytes[271:270])


    uint32_t HMPRE;                    ///< Host Memory Buffer Minimum Size bytes[275:272]
    uint32_t HMMIN;                    ///< Host Memory Buffer Preferred Size bytes[279:276]
    uint64_t TNVMCAP[2];               ///< total  NVM capacity (bytes[295:280])
    uint64_t UNVMCAP[2];               ///< unallocated NVM capacity (bytes[311:296])
    uint8_t reserved312[4];

    uint16_t  EDSTT;                    ///< Extended Device Self-test Time (bytes[317:316])
    uint8_t   DSTO:1;                     ///< Device Self-test Options (bytes[318])
    uint8_t   reserved318:7;
    uint8_t   FWUG;
    uint16_t  KAS;
    uint16_t  HCTMA;                    ///< Host Controlled Thermal Management Attributes (bytes[323:322])
    uint16_t  MNTMT;                    ///< Minimum Thermal Management Temperature (bytes[325:324])
    uint16_t  MXTMT;                    ///< Maximum Thermal Management Temperature (bytes[327:326])
    union
    {
        uint32_t SANICAP;
        struct
        {
            uint32_t  SANICAP_CRYPTO_ERASE:1;
            uint32_t  SANICAP_BLOCK_ERASE:1;                  
            uint32_t  SANICAP_OVERWRITE:1;                
            uint32_t  reserved328:26;
            uint32_t  SANICAP_NDI:1;
            uint32_t  SANICAP_NODMMAS:2;
        };
    };

    uint8_t  reserved332[352-332];      ///< Reserved                 (bytes[351:332])
    uint32_t PELS;                      ///< PELS                     (bytes[355:352])
    uint8_t  reserved356[512-356];      ///< Reserved                 (bytes[511:356])

                                        /// NVM Command Set Attributes
                                        ///< Submission Queue Entry Size (bytes[512])
    uint8_t  SQES_REQUIRED:4;           ///< required Submission Queue Entry size (2^n) (bits[03:00])
    uint8_t  SQES_MAXIMUM:4;            ///< maximum Submission Queue entry size (2^n) (bits[07:04])

                                        ///< Completion Queue Entry Size (bytes[513])
    uint8_t  CQES_REQUIRED:4;           ///< required Completion Queue Entry size (2^n) (bits[03:00])
    uint8_t  CQES_MAXIMUM:4;            ///< maximum Completion Queue entry size (2^n) (bits[07:04])

    uint8_t  reserved514[2];            ///< Reserved (bytes[515:514])
    uint32_t NN;                        ///< Number of Namespaces (bytes[519:516])

                                        ///< Optional NVM Command Support (bytes[521:520])
    union
    {
        uint16_t ONCS;
        struct
        {
        uint16_t ONCS_COMPARE:1;            ///< supports the Compare command (bits[00])
        uint16_t ONCS_WRITE_UNC:1;          ///< supports the Write Uncorrectable command (bits[01])
        uint16_t ONCS_DATASET_MANAGEMENT:1; ///< supports the Dataset Management command (bits[02])
        uint16_t ONCS_WRITE_ZEROES:1;       ///< supports the Write Zeroes command (bits[03])
        uint16_t ONCS_FEATURES_SAVE:1;      ///< supports the Save field in the Set Features command and Select field in Get Features command (bits[04])
        uint16_t ONCS_RESERVATIONS:1;       ///< supports reservations (bytes[5])
        uint16_t ONCS_TIMESTAMP:1;
        uint16_t ONCS_VERIFY:1;
        uint16_t reserved520:8;             ///< Reserved (bits[15:08])
        };
    };
                                        ///< Fused Operation Support (bytes[523:522])
    uint16_t FUSES:1;                   ///< controller supports the Compare and Write fused operation (bits[00])
    uint16_t reserved522:15;            ///< Reserved (bits[15:01])

                                                  ///< Format NVM Attributes (bytes[524])
    uint8_t  FNA_FORMAT_TO_ALL_NAMESPACES:1;      ///< format operation applies to all namespaces  (bits[00])
    uint8_t  FNA_ERASE_TO_ALL_NAMESPACES:1;       ///< cryptographic erase and user data erase functionality apply to all namespaces  (bits[01])
    uint8_t  FNA_CRYPTOGRAPHIC_ERASE_SUPPORT:1;   ///< cryptographic erase is supported as part of the secure erase functionality (bits[02])
    uint8_t  FNA_SUPPORT_ALL_NAMESPACE:1;
    uint8_t  reserved524:4;                       ///< Reserved  (bits[07:03])

                                        /// Volatile Write Cache (bytes[525])
    uint8_t  VWC:1;                     ///< indicates that a volatile write cache is present (bits[00])
    uint8_t  VWC_FLUSH:2;
    uint8_t  reserved525:5;             ///< Reserved (bits[07:01])

    uint16_t AWUN;                      ///< Atomic Write Unit Normal (bytes[527:526])
    uint16_t AWUPF;                     ///< Atomic Write Unit Power Fail (bytes[529:528])

                                        ///< NVM Vendor Specific Command Configuration (bytes[530])
    uint8_t  NVSCC:1;                   ///< indicates that all NVM Vendor Specific Commands use the format defined in Figure 13 (bits[00])
    uint8_t  reserved530:7;             ///< Reserved (bits[07:01])
                 
    uint8_t  NWPC_NAMESPACE_WRITE_PROTECTION:1;    ///< Namespace Write Protection Capabilities (bytes[531])
    uint8_t  NWPC_WRITE_PROTECT_UNTIL_POWER_CYCLE_STATE:1;
    uint8_t  NWPC_PERMANENT_WRITE_PROTEC_STATE:1;
    uint8_t  reserved531:5;
    uint16_t ACWU;                      ///< Atomic Compare & Write Unit (bytes[533:532])
    uint16_t reserved534;               ///< Reserved (bytes[535:534])

                                        ///< SGL Support (bytes[539:536])
    uint32_t CTR_SGL_SUPPORT:2;         ///< controller supports SGLs for the NVM Command Set bit[01:00])
    uint32_t CTR_SGL_SUPPORT_KEYED_SGL_DATA_BLOCK:1;
    uint32_t reserved536:13;            ///< Reserved bit[15:03])
    uint32_t SGL_BIT_BUCKET_SUPPORT:1;  ///< SGL Bit Bucket descriptor support bit[16])
    uint32_t SGL_PHYSICAL_BUFFER_METADATA:1;
    uint32_t SGL_LENGTH:1;
    uint32_t SGL_MPTR:1;
    uint32_t SGL_ADDRESS_FIELD:1;
    uint32_t SGL_CONTROLLER_SUP_TRANS:1;
    uint32_t reserved538:10;            ///< Reserved bit[31:22])

    uint32_t MNAN;
    uint8_t  reserved544[224];          ///< Reserved (bytes[767:544])
    uint8_t  SUBNQN[256];
    uint8_t  reserved1024[1024];        ///< Reserved (bytes[2047:1024])

    PowerStateDescriptor_t PSD[32];     ///< Power State 0-31 Descriptor (bytes[3071:2048])

                                        /// Vendor Specific
    uint8_t NUMBER_OF_SCHEDULING_DOMAINS;// Supported number of scheduling domain(HD mode only)                                        
    uint8_t VS[1023];                   ///< Vendor Specific (bytes[4095:3073])

} NvmeIdentifyController_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyController_t) == 4096, "Identify Controller Data structure size shall be 4096");

/// @brief NVMe Identify - Namespace Identification Descriptor structure
typedef struct
{
    uint8_t  NIDT1;                      ///< Namespace Identifier Type
    uint8_t  NIDL1;                      ///<  Namespace Identifier Length in bytes
    uint16_t reserved1_02;              ///< Reserved (bytes[03:02])
    uint8_t  NID1[8]; 

    uint8_t  NIDT2;
    uint8_t  NIDL2;
    uint16_t reserved2_02;
    uint8_t  NID2[16];

} NvmeIdentifyNamespaceIdfDesc_t;
//COMPILE_ASSERT(sizeof(NvmeIdentifyNamespaceIdfDesc_t) <= 20, "Identify Namespace Identification Descriptor structure size shall be equal or smaller than 20");

/*
    78          Controller Multi-Path I/O and Namespace Sharing Capabilities (CMIC) = 0
    257:256     Optional Admin Command Support (OACS) = 0
                Firmware Activate and Firmware Download commands - not supported
                Format NVM command - not supported
                Security Send and Security Receive commands. - not supported
    258         Abort Command Limit (ACL) = 3
    259         Asynchronous Event Request Limit (AERL) = 3
    261         Log Page Attributes (LPA) = 0
                SMART / Health information log page - not supported
*/

/// @brief Identify Namespace Data Structure, NVM Command Set Specific
typedef struct
{
    uint64_t NSZE;              ///< Namespace Size (bytes[7:0])
    uint64_t NCAP;              ///< Namespace Capacity (bytes[15:8])
    uint64_t NUSE;              ///< Namespace Utilization (bytes[23:16])

                                                            ///< Namespace Features (bytes[24])
    uint8_t         NSFEAT_THINP:1;                         ///< provisioning (bits[0])
    uint8_t         NSFEAT_NSABP:1;                         ///<
    uint8_t         NSFEAT_DAE:1;
    uint8_t         NSFEAT_UIDREUSE:1;
    uint8_t         NSFEAT_OPTPERF:1;                       ///< indicates NPWG,NPWA,NPDG,NPDA,NOWS(bits[4])
    uint8_t         reserved24:3;                           ///< Reserved (bits[07:05])

    uint8_t  NLBAF;             ///< Number of LBA Formats (bytes[25])

                                              /// Formatted LBA Size (bytes[26])
    uint8_t  FLBAS:4;                         ///< indicates one of the 16 supported combinations indicated in this data structure (bits[03:00])
    uint8_t  FLBAS_METADATA_LBA_END:1;        ///< indicates that the metadata is transferred at the end of the data LBA (bits[04])
    uint8_t  reserved26:3;                    ///< Reserved (bits[07:05])

                                ///< Metadata Capabilities (bytes[27])
    union
    {
        uint8_t all;
        struct
        {
            uint8_t     metadataTransferredExtendedLba    : 1;  ///< bits[0] the namespace supports metadata transferred as part of an extended data LBA
            uint8_t     metadataTransferredSeperateBuffer : 1;  ///< bits[1] the namespace supports metadata transferred as part of separate buffer
            uint8_t     reserved                          : 6;  ///< Reserved (bits[07:02])
        }b; 
     }MC;
                               /// End-to-end Data Protection Capabilities (bytes[28])

    uint8_t  DPC_INFO_TYPE1:1;              ///<  the namespace supports Protection Information Type 1 (bits[00])
    uint8_t  DPC_INFO_TYPE2:1;              ///<  the namespace supports Protection Information Type 2 (bits[01])
    uint8_t  DPC_INFO_TYPE3:1;              ///<  the namespace supports Protection Information Type 3 (bits[02])
    uint8_t  DPC_INFO_FIRST_EIGHT_BYTES:1;  ///<  the namespace supports protection information transferred as first eight-byte metadata (bits[03])
    uint8_t  DPC_INFO_LAST_EIGHT_BYTES:1;   ///<  the namespace supports protection information transferred as last eight-byte metadata (bits[04])
    uint8_t  reserved28:3;                  ///<  Reserved (bits[07:05])

                                ///< End-to-end Data Protection Type Settings (bytes[29])
    uint8_t  PI:3;              ///<  indicate Protection Information is enabled and the type of Protection Information enabled (bits[02:00])
    uint8_t  PIL:1;             ///<  indicates the protection information location, if enabled, is transferred as first eight bytes of metadata (bits[03])
    uint8_t  reserved29:4;      ///<  Reserved (bits[07:04])

                                ///< Namespace Multi-path I/O and Namespace Sharing Capabilities (bytes[30])
    uint8_t  NMIC:1;            ///< Namespace Multi-path I/O and Namespace Sharing Capabilities (bits[00])
    uint8_t  reserved30:7;      ///< Reserved (bits[07:01])

                                                  ///< Reservation Capabilities (bytes[31])
    uint8_t  RESCAP_PERSIST_THROUGH_PWR_LOSS:1;   ///<  the namespace supports the Persist Through Power Loss capability (bits[00])
    uint8_t  RESCAP_WR_EXCLUSIVE:1;               ///<  the namespace supports the Write Exclusive reservation type (bits[01])
    uint8_t  RESCAP_EXCLUSIVE_ACCESS:1;           ///<  the namespace supports the Exclusive Access reservation type (bits[02])
    uint8_t  RESCAP_WR_REGISTRANTS_ONLY:1;        ///<  the namespace supports the Write Exclusive Registrants Only reservation type (bits[03])
    uint8_t  RESCAP_ACCESS_REGISTRANTS_ONLY:1;    ///<  the namespace supports the Exclusive Access Registrants Only reservation type (bits[04])
    uint8_t  RESCAP_WR_ALL_REGISTRANTS:1;         ///<  the namespace supports the Write Exclusive All Registrants reservation type (bits[05])
    uint8_t  RESCAP_ACCESS_ALL_REGISTRANTS:1;     ///<  the namespace supports the Exclusive Access All Registrants reservation type (bits[06])
    uint8_t  reserved31:1;            ///<  (bits[07])
    
    union  ///< Format progress indicator(bytes[32])
    {
        uint8_t all;
        struct
        {                                                                           
            uint8_t     Percentage : 7;  ///< bits[06:00] percentage of Format progress 
            uint8_t     support : 1;     ///< bits[07] 0: not support FPI   1: support FPI
        }b; 
     }FPI; 

    union  ///< Deallocate Logical Block Features(bytes[33])
    {
        uint8_t all;
        struct
        {                                                                           
            uint8_t     ReadBehavior : 3;  ///< bits[02:00] 0: Not reported, 1: 00h, 2: FFh
            uint8_t     Support: 1;     ///< bits[03] 0: not support Deallocate field 1: support support Deallocate field for write zero
            uint8_t     Guard : 1;     ///< bits[04] 0: 0xFFFF  1: CRC
            uint8_t     reserved33 : 3;  ///< bits[07:05]
        }b; 
     }DLFEAT; 

    uint16_t  NAWUN;      ///< Namespace Atomic Write Unit Normal (bytes[35:34])
    uint16_t  NAWUPF;   ///< Namespace Atomic Write Unit Power Fail (bytes[37:36])
    uint16_t  NACWU;     ///< Namespace Atomic Compare & Write Unit (bytes[39:38])

    uint16_t  NABSN;   ///< Namespace Atomic Boundary Size Normal (bytes[41:40])
    uint16_t  NABO;    ///< Namespace Atomic Boundary Offset  (bytes[43:42])
    uint16_t  NABSPF; ///< Namespace Atomic Boundary Size Power Fail (bytes[45:44])
    uint16_t  NOIOB;   //< Namespace Optimal IO Boundary (bytes[47:46])
    
    uint64_t   NVMCAP[2];                              ///< NVM Capacity (bytes[63:48])

    uint16_t  NPWG;   //<Namespace Preferred Write Granularity (bytes[65:64])
    uint16_t  NPWA;   //<Namespace Preferred Write Alignment(bytes[67:66])
    uint16_t  NPDG;   //<Namespace Preferred Deallocate Granularity (bytes[69:68])
    uint16_t  NPDA;   //<Namespace Preferred Deallocate Alignment (bytes[71:70])
    uint16_t  NOWS;   //<Namespace Optimal Write Size (bytes[73:72])
    
    uint8_t  reserved74[18];    ///< Reserved (bytes[91:74])
    uint32_t ANAGRPID;     ///< ANA Group Identifier (bytes[95:92])
    uint8_t  reserved96[3];  ///< Reserved (bytes[98:96])
    
    union  ///< Namespace Attribute (bytes[99])
    {
        uint8_t all;
        struct
        {                                                                           
            uint8_t     WP : 1;  ///< bits[00] 0: Not Protected, 1: protected  currently
            uint8_t     reserved99: 7;
        }b; 
     }NSATTR; 

    uint16_t NVMSETID; ///< NVM Set Identifier (bytes[101:100])
    uint16_t ENDGID;     ///< Endurance Group Identifier (bytes[103:102])
    uint64_t NGUID[2];   ///< Namespace Globally Unique Identifier (bytes[119:104])
    
    uint64_t EUI64;             ///< IEEE Extended Unique Identifier (bytes[127:120])
    LbaFormatData_t LBAF[16];   ///< LBA Format  0 Support (bytes[191:128])
    uint8_t  reserved192[192];  ///< Reservation Capabilities (bytes[192:383])
    uint8_t  VS[3712];         ///< Vendor Specific (bytes[4095:384])
} NvmeIdentifyNamespace_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyNamespace_t) == 4096, "Nvme Identify Namespace size shall be 4096");

/// @brief Identify Active Namespace IDs Structure
typedef struct
{
    uint32_t ACTIVE_NSID[1024]; ////< Active Namespace ID
} NvmeIdentifyActiveNamespaceIds_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyActiveNamespaceIds_t) == 4096, "Nvme Identify Active Namespace Ids size shall be 4096");


// NVMe Metadata Capabilities
typedef enum
{
    cNvmeMetaDataDix = 0, //the meta data is transfered in a separate buffer
    cNvmeMetaDataDif,     //the meta data is transfered at the end of the logical block data and creates an extended logical block
}NvmeMetaDataTransferMode_t;

// NVMe End-to-end Data Protection Type
typedef enum
{
    cNvmeDataProtectionType0,     ///< regular (unprotected) I/O
    cNvmeDataProtectionType1,     ///< defines the contents of the guard and reference tags
    cNvmeDataProtectionType2,     ///< defines the contents of the guard and reference tags and
    cNvmeDataProtectionType3      ///< defines the contents of the guard tag only
}NvmeDataProtectionType_t;

// NVMe End-to-end Data Protection location in meta data
typedef enum
{
    cNvmeDpcLastEightBytes = 0,
    cNvmeDpcFirstEightBytes,
}NvmeDataProtectionLocation_t;

/// @brief Identify attach or not detach Namespace IDs Structure
typedef struct
{
    uint32_t ALLOCATED_NSID[1024]; ////< Allocated Namespace ID
} NvmeIdentifyAllocatedNamespaceIds_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyAllocatedNamespaceIds_t) == 4096, "Nvme Identify Allocated Namespace Ids size shall be 4096");

typedef struct
{
    NvmePrimaryControllerCaps_t PC_Cap;
    uint8_t  reserved80[4016];
} NvmeIdentifyPrimaryControllerCaps_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyPrimaryControllerCaps_t) == 4096, "Nvme Identify Primary Controller Caps size shall be 4096");

typedef struct
{
    uint8_t  Num_Identifiers; ////< Number of Identifiers
    uint8_t  reserved1[31];
    NvmeSecondaryControllerEntry_t SC_Entry[127];
} NvmeIdentifySecondaryControllerList_t;
COMPILE_ASSERT(sizeof(NvmeIdentifySecondaryControllerList_t) == 4096, "Nvme Identify Secondary Controller List size shall be 4096");

typedef struct
{
    uint32_t STS:7;
    uint32_t PIF:2;
    uint32_t reserved9:23;
} ExtendedLBA;
typedef struct
{
    uint64_t LBSTM;
    uint32_t PIC:8;
    uint32_t reserved9:24;

    ExtendedLBA ELBAF[64];
    uint8_t reserved268[4096-268];   
} NvmeIdentifyIOCmdSetNamespaceCSI_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyIOCmdSetNamespaceCSI_t) == 4096, "Nvme Controller List size shall be 4096");

typedef struct
{
    uint8_t  VerifySizeLimit;
    uint8_t  WriteZeroesSizeLimit;
    uint8_t  WriteUncSizeLimit;
    uint8_t  DatasetManagementRangesLimit;
    uint32_t DatasetManagementRangeSizeLimit;
    uint64_t DatasetManagementSizeLimit;
    uint8_t reserved268[4096-16];   
} NvmeIdentifyControlCSI0_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyControlCSI0_t) == 4096, "Nvme Controller List size shall be 4096");

typedef struct
{
    union
    {
        uint8_t NSFEAT;
        struct
        {                                                                           
            uint8_t reserved0:3;
            uint8_t UIDREUSE:1;
            uint8_t RMEDIA:1;
            uint8_t reserved0_5:3; 
        }; 
    }; 

    uint8_t  NMIC;
    uint8_t  RESCAP;
    union  
    {
        uint8_t all;
        struct
        {                                                                           
            uint8_t     Percentage : 7;  ///< bits[06:00] percentage of Format progress 
            uint8_t     support : 1;     ///< bits[07] 0: not support FPI   1: support FPI
        }b; 
    }FPI;

    uint32_t ANAGRPID;
    uint8_t  NSATTR;
    uint8_t  reserved9;
    uint16_t NVMSETID;
    uint16_t ENDGID;
    uint8_t  NSTAT;
    uint8_t reserved15[4096-15];   
} NvmeIdentifyIOCmdSetIndependent_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyIOCmdSetIndependent_t) == 4096, "Nvme Controller List size shall be 4096");

typedef struct
{
    uint64_t NSZE;
    uint64_t NCAP;
} NgDesc;
typedef struct
{
    uint64_t NG_Att_Mapping:1;
    uint64_t reserved_b0:31;
    uint64_t NumberOfDescriptors:8;
    uint64_t reserved_b40:64-40;
    uint64_t reserved8[3];

    NgDesc   NgDesc[64];
    uint8_t  reserved268[4096-1056];   
} NvmeIdentifyNG_t;
COMPILE_ASSERT(sizeof(NvmeIdentifyNG_t) == 4096, "Nvme NG List size shall be 4096");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern NvmeIdentifyController_t _nvmeIdentifyController;
extern NvmeIdentifyOACS_t       _nvmeIdentifyVF_OACS;

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
/**
 *  Initialization Nvme Identify Controller Data.
 */
void UpdateIdentifyControllerData(void);
Error_t IdentifyNamespace(NvmeIdentifyNamespace_t* pIdfy, uint32_t* transferSize, uint32_t funId, uint32_t nsId);
Error_t IdentifyControllerData(NvmeIdentifyController_t* pIdfy, uint32_t nsid, uint32_t* transferSize, uint32_t funId);
//-----------------------------------------------------------------------------
//  Interface function reference
//-----------------------------------------------------------------------------

/**
 * Gets the LPA value of the nvme identify controller.
 *
 * @return                  LPA
 */
ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetLPA(void);

/**
 * Gets the maximum number of Error information log entries of the nvme identify controller.
 *
 * @return                  ELPE
 */
ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetELPE(void);

/**
 * Gets the WCTEMP value of the nvme identify controller.
 *
 * @return                  WCTEMP
 */
ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetWCTEMP(void);

/**
 * Gets the CCTEMP value of the nvme identify controller.
 *
 * @return                  CCTEMP
 */
ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetCCTEMP(void);

/**
 * Gets the Host Controlled Thermal Management Attributes.
 *
 * @return                  HCTMA
 */
ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetHCTMA(void);

/**
 * Gets the Minimum Thermal Management Temperature.
 *
 * @return                  MNTMT
 */
ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetMNTMT(void);

/**
 * Gets the Maximum Thermal Management Temperature.
 *
 * @return                  MXTMT
 */
ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetMXTMT(void);

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyNamespace_GetPI(uint32_t nsId0);

//-----------------------------------------------------------------------------
//  Inline Interface function implementation
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetLPA(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.LPA;
}

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetELPE(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.ELPE;
}

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetWCTEMP(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.WCTEMP;
}

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyController_GetCCTEMP(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.CCTEMP;
}

ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetHCTMA(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.HCTMA;
}

ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetMNTMT(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.MNTMT;
}

ATTR_ALWAYS_INLINE static uint16_t NvmeIdentifyController_GetMXTMT(void)
{
    extern NvmeIdentifyController_t _nvmeIdentifyController;
    return _nvmeIdentifyController.MXTMT;
}

ATTR_ALWAYS_INLINE static uint32_t NvmeIdentifyNamespace_GetPI(uint32_t nsId0)
{
    NvmeNamespacePreset_t nsPrstInfo = (NvmeNamespacePreset_t)HalNvme_ControllerGetNamespacePreset(nsId0);
    return nsPrstInfo.b.PI;
}

