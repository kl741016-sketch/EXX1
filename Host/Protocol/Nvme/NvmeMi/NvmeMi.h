// =================================================================================
//
// Copyright (C) 2020 Marvell International Ltd.
// All rights reserved.
//
// This file contains information that is confidential and proprietary to Marvell
// International Ltd. Commercial use of this code is subject to licensing terms
// and is permitted only on semiconductor devices manufactured by or on behalf of
// Marvell International Ltd or its affiliates. Distribution subject to written
// consent from Marvell International Ltd.
//
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file  NvmeMi.h
//! @brief  The NvmeMi module function.
//!
//=============================================================================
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
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "MctpOps.h"
#include "Mctp.h"
#include "MctpCmdList.h"
#include "MctpPktList.h"
#include "NvmeFeatures.h"
#include "WarmBootStatistics.h"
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
#define NVME_MI_CRC32_POLY                        (0x1EDC6F41)
#define NVME_MI_MORE_PROCESSING_REQUIRED_TIME     (0xFFFF)
#define LOADER_MI_SUPPORT_CP_CMD                  (FALSE)
#define LOADER_MI_SUPPORT_MI_CMD                  (FALSE)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#pragma pack(push)
#pragma pack(1)
/// @brief message link
typedef struct
{
    MctpMsgInfo_t  msgInfo;
    MctpMsg_t      msg;
} NvmeMiCtx_t;

typedef struct
{
    MctpMsgHandler_t miMctpOps;
    MctpMsgList_t mctpMsgList;
} NvmeMiMgr_t;

//@brief Opcodes for Control Primitive
typedef enum
{
    cCtrlPrimPause             = 0x0,      ///< Suspend Receive, Process and Transmit state for Command Slot.
    cCtrlPrimResume            = 0x1,      ///< Resume from a paused condition.
    cCtrlPrimAbort             = 0x2,      ///< Abort command servicing, and Re-initialize a Command Slot to the Idle state, clear the Pause Flag.
    cCtrlPrimGetState          = 0x3,      ///< Get the state of a Command Slot.
    cCtrlPrimReplay            = 0x4,      ///< Retransmit the Response Message for the last Command Message.
    cCtrlPrimOpcodeReserved
} NvmeMiCtrlPrimOpcode_t;

//@brief Opcodes for Management Interface Commands
typedef enum
{
    cGetMiDataStruct             = 0x0,      ///< Read NVMe-MI Data Structure.
    cNvmeSubsystemHealthStsPoll  = 0x1,      ///< NVM Subsystem Health Status Poll.
    cControllerHealthStsPoll     = 0x2,      ///< Controller Health Status Poll.
    cConfigurationSet            = 0x3,      ///< Configuration Set
    cConfigurationGet            = 0x4,      ///< Configuration Get
    cVpdRead                     = 0x5,      ///< VPD Read
    cVpdWrite                    = 0x6,      ///< VPD Write
    cSubsysReset                 = 0x7       ///< Reset
} NvmeMiCmdOpcode_t;

// //@brief Opcodes for NVMe Admin Commands supported by FX1
// typedef enum
// {
//     cGetLogPage                  = 0x02,      ///< Get Log Page
//     cIdentify                    = 0x06,      ///< Identify
//     cSetFeature                  = 0x09,      ///< Set Feature
//     cGetFeatures                 = 0x0A,      ///< Get Features
//     cNamespaceManagement         = 0x0D,      ///< Namespace Management
//     cFirmwareCommit              = 0x10,      ///< Firmware Commit
//     cFirmwareImageDownload       = 0x11,      ///< Firmware Image Download
//     cDeviceSelfTest              = 0x14,      ///< Device Self-test
//     cNamespaceAttachment         = 0x15,      ///< Namespace Attachment
//     cVirtualizationManagement    = 0x1C,      ///< Virtualization Management
//     cFormatNVM                   = 0x80,      ///< Format NVM
//     cSecuritySend                = 0x81,      ///< Security Send
//     cSecurityReceive             = 0x82,      ///< Security Receive
//     cSanitize                    = 0x84,      ///< Sanitize
// } NvmeAdminCmdOpcode_t;

//@brief NVMe-MI Response Message Status Values
typedef enum
{
    cSuccessful              = 0x0,      ///< The command completed successfully.
    cMoreProcessRequierd     = 0x1,      ///< More Processing Required
    cInteralError            = 0x2,      ///< Internal Error
    cInvalidCmdOpcode        = 0x3,      ///< Invalid Command Opcode
    cInvalidParameter        = 0x4,      ///< Invalid Parameter
    cInvalidCmdSize          = 0x5,      ///< Invalid Command Size
    cInvalidCmdInputDataSize = 0x6,      ///< Invalid Command Input Data Size
    cNvmeMiMsgStsAccessDenied            = 0x7,      ///< Access Denied
    cVpdUpdateExceeded       = 0x20,     ///< VPD Updates Exceeded
    cPcieInaccessible        = 0x21      ///< PCIe Inaccessible
} NvmeMiMsgStsValue_t;

//@brief Management message ror type
typedef enum
{
    cMiRequestCmd = 0x0,
    cMiResponseCmd
} NvmeMiMsgRorType_t;

//@brief NVMe-MI Data Structure port information port type
typedef enum
{
    cInactive                    = 0x0,
    cDsPcie                      = 0x1,
    cDsSmbus                     = 0x2,
    cDSPType
} NvmeMiDataStructurePortType_t;

//@brief NVMe-MI Data Structure type
typedef enum
{
    cNvmeSubSysInfo              = 0x0,
    cPortInfo                    = 0x1,
    cControllerList              = 0x2,
    cControllerInfo              = 0x3,
    cOptionalCmdSuppot           = 0x4,
    cMEBCmdSuppot                = 0x5,
    cDSTypeReserved
} NvmeMiDataStructureType_t;

//@brief NVMe Management configure identifier
typedef enum
{
    cNvmeMiCfgIdReserved         = 0x0,      ///< Reserved
    cSmbusFreq                   = 0x1,      ///< SMBus/I2C Frequency
    cHealthStatChange            = 0x2,      ///< Health Status Change
    cMctpTransUnitSize           = 0x3       ///< MCTP Transmission Unit Size
} NvmeMiCfgIdentifier_t;

typedef enum
{
    cIdle,
    cProcess,
    cWait,
    cTransmit
} NvmeMiSvcState_t;

typedef enum
{
    // Command Slot 0
    cCP0,
    cMiCmd0,

    // Command Slot 1
    cCP1,
    cMiCmd1,

    // cMctpCtrlCmd,
    cCommandCnt
} NvmeMiCmdType_t;

typedef struct
{
    NvmeMiSvcState_t svcState;
    NvmeMiSvcState_t svcStateLast;
    uint64_t cmdTick;
} NvmeMiCmdState_t;

typedef struct
{
    uint8_t reserved        :  5;
    bool    supportMI       :  1;
    bool    getSetFeatSkip  :  1;
    bool    checkInMI       :  1;
} MIFeatureCapability_t;

typedef struct
{
    uint32_t reserved        :  31;
    uint32_t supportMI       :  1;
} MIAdminCommandSet;

//@brief Nvme-Mi Invalid Parameter Error Response
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    uint8_t status;
    uint8_t bitAddr     :3;  // Bit in the Request Message of the parameter that contained the error.
    uint8_t reserved    :5;
    uint16_t byteAddr;       // Byte in the Request Message of the parameter that contained the error.
} NvmeMiParamErrRespMsg_t;

//@brief Nvme-Mi More Processing Required Response
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    uint8_t status;
    uint8_t reserved;
    uint16_t MPRT;       // More Processing Required Time
} NvmeMiMoreProcessRequiredRespMsg_t;

//@brief The NVMe Admin Command response message header(DW0_4)
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    NvmeMiAdminReqData_t msgData;
} NvmeMiAdminReqMsg_t;

//@brief The NVMe Admin Command response message header(DW0_4)
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    uint8_t  status;          // This field specifies the opcode of the Nvme-Mi command to be executed
    uint8_t  rsvd[3];
    uint32_t cqedw0;          // Completion Queue Entry Dword 0
    uint32_t cqedw1;          // Completion Queue Entry Dword 1
    union
    {
        uint32_t cqedw3;
        struct
        {
            uint16_t cmdID;             ///< command Identifier Dword3[15:00])
            uint16_t P         :1;      ///< Phase tag (Dword3 bits[16])
            uint16_t SC        :8;      ///< Status Code (Dword3 bits[24:17])
            uint16_t SCT       :3;      ///< Status Code Type (Dword3 bits[27:25])
            uint16_t reserved  :2;      ///< Status field (Dword3 bits[29:28])
            uint16_t M         :1;      ///< More (Dword3 bits[30])
            uint16_t DNR       :1;      ///< Do Not Ready (Dword3 bits[31])
        };
    };                                  ///< Completion Queue Entry Dword 3
} NvmeMiAdminRespMsg_t;

//@brief The PCIe Command request message header(DW0_4)
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    union
    {
        uint32_t dw1;
        uint32_t opcode :8;       // This field specifies the opcode of the command to be executed
        uint32_t rsvd   :8;
        uint32_t ctlId  :16;      // Controller ID
    } b;
    uint32_t pcieReqDw0;             // Command specific Dword 0.
    uint32_t pcieReqDw1;             // Command specific Dword 1.
    uint32_t pcieReqDw2;             // Command specific Dword 2.
} NvmeMiPcieCmdReqHdr_t;
COMPILE_ASSERT(sizeof(NvmeMiPcieCmdReqHdr_t) == (5 * 4), "NvmeMiPcieCmdReqHdr_t size shall be 5*4");

//@brief Pause Control Primitive Specific Response
typedef struct
{
    uint16_t PFSS0      :1;      // Pause Flag Status Slot 0
    uint16_t PFSS1      :1;      // Pause Flag Status Slot 1
    uint16_t Reserved   :14;
} NvmeMiCtrlPrimPauseCPSR_t;

//@brief Abort Control Primitive Specific Response
typedef struct
{
    uint16_t CPAS       :2;      // Command Processing Abort Status
    uint16_t Reserved   :14;
} NvmeMiCtrlPrimAbortCPSR_t;

//@brief Replay Control Primitive Specific Response
typedef struct
{
    uint16_t RR         :1;      // Response Replay
    uint16_t Reserved   :15;
} NvmeMiCtrlPrimReplayCPSR_t;

//@brief NVMe-MI Data Structure SMBus Port Specific Data
typedef struct
{
    uint8_t vpdSmbusAddr;
    uint8_t vpdAccessMaxFreq;
    uint8_t endptSmbusAddr;
    uint8_t endptAccessMaxFreq;
    uint8_t basicMagSupport;
    uint8_t rsvdPortSpec[0x13];
} NvmeMiSmbusPortSpec_t;

//@brief NVMe-MI Data Structure PCIe Port Specific Data
typedef struct
{
    uint8_t maxPayloadSize;
    struct
    {
        uint8_t supportLkSpeedsVec :5;
        uint8_t rsvd:3;
    };
    uint8_t currentLkSpeed;
    uint8_t maxLinkWidth;
    uint8_t negotiatedLkWidth;
    uint8_t portNum;
    uint8_t rsvdSpecData[0x12];
} NvmeMiPCIePortSpecData_t;

//@brief NVMe-MI Data Structure Port Information
typedef struct
{
    uint8_t NUMP;
    uint8_t MJR;
    uint8_t MNR;
    uint8_t reserved[29];
}
NvmeMiNvmSubInfoStruct_t;
typedef struct
{
    uint8_t portType;
    struct
    {
        uint8_t CIAPS    :1;  //Command Initiated Auto Pause Supported
        uint8_t rsvd     :7;
    } Byte1;
    uint16_t maxMctpTransUnit;
    uint32_t mebSize;         //Management Endpoint Buffer Size
    union
    {
        NvmeMiSmbusPortSpec_t       smbusPortSpec;
        NvmeMiPCIePortSpecData_t    pciePortSpec;
    }portTypeSpec;
} NvmeMiDataStructurePortInfo_t;

//@brief NVMe-MI Data Structure Controller Information
typedef struct
{
    uint8_t portId;             //Port Identifier
    uint32_t reserved1_4;
    struct
    {
        uint8_t PRIDV    :1;    //PCIe Routing ID Valid
        uint8_t rsvd     :7;    //Reserved
    } PRII;                     //PCIe Routing ID Information
    struct
    {
        uint16_t PFN     :3;        //PCI Function Number
        uint16_t PDN     :5;        //PCI Device Number
        uint16_t PBN     :8;        //PCI Bus Number
    } PRI;                      //PCIe Routing ID
    uint16_t PVI;       //PCI Vendor ID
    uint16_t PDI;       //PCI Device ID
    uint16_t PSVI;      //PCI Subsystem Vendor ID
    uint16_t PSDI;      //PCI Subsystem Device ID
    uint32_t reserved16_31[4];
} NvmeMiCtrlInfoDataStructure_t;

//@brief NVMe-MI Data Structure Controller List
typedef struct
{
    uint16_t NOD;      //Number of Identifiers
    uint16_t ID[64];   //Identifier
}
NvmeMiCtrlerListDataStruct_t;

//@brief NVMe-MI Data Structure Optionally Supported Command
typedef struct
{
    struct
    {
        uint8_t rsvd0_2      :3;    //Reserved
        uint8_t NMIMT        :4;    //NVMe-MI Message Type
        uint8_t rsvd7        :1;    //Reserved
    };//Command Type
    uint8_t opCode;
} NvmeMiOpSupCmd_t;

//@brief NVMe-MI Data Structure Optionally Supported Command List
typedef struct
{
    uint16_t NUMCMD;      //Number of Commands
    NvmeMiOpSupCmd_t CMD[NVME_MI_OPTIONALLY_SUPPORT_CMD_NUM];
} NvmeMiOptionalSupCmdListDataStructure_t;

//@brief NVMe-MI Read NVMe-MI Data Structure Request Message Dword0 & Dword1
typedef struct
{
    union
    {
        uint32_t byte8_11;
        struct
        {
            uint16_t ctrlId;
            uint8_t  portId;
            uint8_t  dtype;
        } b;
    }DW0;
    union
    {
        uint32_t byte12_15;  // I/O Command Set Identifier
        struct
        {
            uint8_t  ioCSI;
            union
            {
                uint32_t  rsvd8_31 : 24;
                uint8_t   rsvd[3] ;
            };
        } b;
    }DW1;
    } NvmeMiDataStructure_t;

//@brief NVMe-MI NVM Subsystem Health Status Poll equest Message Dword0 & Dword1
typedef struct
{

    uint32_t DW0;
    union
    {
        uint32_t byte12_15;
        struct
        {
            uint32_t rsvd0       :31;
            uint32_t CS          : 1;    // Clear Status
        }b;
    }DW1;
} NvmeMiSubsysHSP_t;

//@brief NVMe-MI Controller Health Status Poll Request Message Dword0 & Dword1
typedef struct
{
    union
    {
        uint32_t byte8_11;
        struct
        {
                uint16_t SCTLID;              // Starting Controller ID
                uint8_t  MAXRENT;             // Maximum Response Entries
                uint8_t  INCF         : 1;    // Include PCI Functions
                uint8_t  INCPF        : 1;    // Include SR-IOV Physical Functions
                uint8_t  INCVF        : 1;    // Include SR-IOV Virtual Functions
                uint8_t  rsvd27_30    : 4;
                uint8_t  ALL          : 1;    // Report All
        } b;
    }DW0;
    union
    {
        uint32_t byte12_15;
        struct
        {
            uint32_t CSTS        : 1;    // Controller Status Changes
            uint32_t CTEMP       : 1;    // Composite Temperature Changes
            uint32_t PDLU        : 1;    // Percentage Used
            uint32_t SPARE       : 1;    // Available Spare
            uint32_t CWARN       : 1;    // Critical Warning
            uint32_t rsvd5_30    :26;
            uint32_t CCF         : 1;    // Clear Changed Flags
        }b;
    }DW1;
} NvmeMiCtrlerHSP_t;

//@brief NVMe-MI Configuration Set Request Message Dword0 & Dword1 - Set Smbus Frequency
typedef struct
{
    uint8_t  cfgID;           // Configuration Identifier
    uint16_t setFreq    : 4;  // SMBus/I2C Frequency
    uint16_t rsvd12_23  :12;
    uint8_t  portID;          // Port Identifier
    uint32_t reserved;
} NvmeMiSetSmbusFreq_t;

//@brief NVMe-MI Configuration Set Request Message Dword0 & Dword1 - Health Status Change
typedef struct
{
    uint8_t  cfgID;           // Configuration Identifier
    uint8_t  rsvd8_31[3];
    union
    {
        uint32_t byte12_15;
        struct
        {
            uint32_t RDY       : 1;  // Ready
            uint32_t CFS       : 1;  // Controller Fatal Status
            uint32_t SHST      : 1;  // Shutdown Status
            uint32_t NSSRO     : 1;  // NVM Subsystem Reset Occurred
            uint32_t CECO      : 1;  // Controller Enable Change Occurred
            uint32_t NAC       : 1;  // Namespace Attribute Changed
            uint32_t FA        : 1;  // Firmware Activated
            uint32_t CSCHNG    : 1;  // Controller Status Changes
            uint32_t CTEMP     : 1;  // Composite Temperature Changes
            uint32_t PDLU      : 1;  // Percentage Used
            uint32_t SPARE     : 1;  // Available Spare
            uint32_t CWARN     : 1;  // Critical Warning
            uint32_t rsvd12_31 :20;
        }b;
    }DW1;
} NvmeMiHealthStatusChange_t;

//@brief NVMe-MI Configuration Set Request Message Dword0 & Dword1 - Set MCTP Transmission Unit Size
typedef struct
{
    uint8_t  cfgID;           // Configuration Identifier
    uint16_t rsvd8_23;
    uint8_t  portID;          // Port Identifier
    uint16_t size;            // MCTP Transmission Unit Size
    uint16_t rsvd16_31;
} NvmeMiSetMctpTrans_t;

//@brief NVMe-MI Configuration Set Request Message Dword0 & Dword1
typedef union
{
    NvmeMiSetSmbusFreq_t        smbusFreq;
    NvmeMiHealthStatusChange_t  changeHealth;
    NvmeMiSetMctpTrans_t        setMctp;
} NvmeMiConfigSet_t;

//@brief NVMe-MI Configuration Get Request Message Dword0 & Dword1
typedef struct
{
    union
    {
        uint32_t byte0_4;
        struct
        {
            uint8_t  cfgID;       // Configuration Identifier
            uint16_t rsvd8_23;
            uint8_t  portID;      // Port Identifier
        } b;
    }DW0;
    uint32_t DW1;       // reserved
} NvmeMiConfigGet_t;

//@brief NVMe-MI VPD Read/Write Request Message Dword0 & Dword1
typedef struct
{
    union
    {
        uint32_t byte8_11;
        struct
        {
            uint16_t DOFST;      // Data Offset
            uint16_t rsvd16_31;
        } b;
    }DW0;
    union
    {
        uint32_t byte12_15;
        struct
        {
            uint16_t DLEN;      // Data Length
            uint16_t rsvd16_31;
        } b;
    }DW1;
} NvmeMiVpdRW_t;

//@brief NVMe-MI Reset Request Message Dword0 & Dword1
typedef struct
{
    union
    {
        uint32_t byte8_11;
        struct
        {
            uint32_t rsvd0_23      :24;
            uint8_t  resetType;
        } b;
    }DW0;
    uint32_t DW1;       // reserved
} NvmeMiReset_t;

//@brief NVMe-MI Control Primitive message format
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    union
    {
        uint32_t all;
        struct
        {
            union
            {
                uint8_t CPO;                 // Control Primitive Opcode
                uint8_t Status;
            } c;
            uint8_t Tag;
            union
            {
                uint16_t CPSP;               // Control Primitive Specific Parameter, used for request message
                struct
                {
                uint16_t CESF        :1;               // Clear Error State Flags
                uint16_t reserved    :15;
                }state;

                struct
                {
                uint16_t RRO         :8;    // Response Replay Offset
                uint16_t reserved    :8;
                }replay;

                NvmeMiCtrlPrimPauseCPSR_t PauseCPSR;
                NvmeMiCtrlPrimAbortCPSR_t AbortCPSR;
                NvmeMiCSIState_t GetStateCPSR;
                NvmeMiCtrlPrimReplayCPSR_t ReplayCPSR;
            } d;
        } b;
    };
} NvmeMiCtrlPrimMsg_t;

//@brief The Management Interface Command request message header(DW0_3)
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    uint8_t opCode;
    uint8_t rsvdReq[0x3];
    union
    {
        uint32_t              DW0_1[2];
        NvmeMiDataStructure_t readDS;
        NvmeMiSubsysHSP_t     subHSP;
        NvmeMiCtrlerHSP_t     ctrlHSP;
        NvmeMiConfigSet_t     cfgSet;
        NvmeMiConfigGet_t     cfgGet;
        NvmeMiVpdRW_t         vpdRW;
        NvmeMiReset_t         reset;
    }NMDW0_1;                 ///< Command specific Dword0 and Dword1
} NvmeMiCmdReqMsg_t;

//@brief The Management Interface Command response message header(DW0_1)
typedef struct
{
    NvmeMiMsgHdr_t msgHdr;
    uint8_t status;
    union
    {
        uint8_t byte5_7[3];
        struct
        {
            uint16_t dataLength;   // Response Data Length
            uint8_t  reserved;
        }readDS;
        struct
        {
            uint16_t reserved;
            uint8_t  RENT;         // Response Entries
        }ctrlerHSP;
        struct
        {
            uint16_t size;         // MCTP Transmission Unit Size
            uint8_t  reserved;
        }getMctpTransUnitSize;
        struct
        {
            uint8_t bitAddr     :3;  // Bit in the Request Message of the parameter that contained the error.
            uint8_t reserved    :5;
            uint16_t byteAddr;       // Byte in the Request Message of the parameter that contained the error.
        }errResp;
    }miResponse;
    union
    {
        uint8_t responseData[0x1000];  ///< Response Data(optional)
        NvmeMiNvmSubInfoStruct_t                nvmeInfo;
        NvmeMiDataStructurePortInfo_t           portInfo;
        NvmeMiCtrlInfoDataStructure_t           ctrlInfo;
        NvmeMiOptionalSupCmdListDataStructure_t listInfo;
        NvmeMiSubsysHealthDataStruct_t          subsysHDS;
        NvmeMiCtrlerHealthDataStruct_t          ctrlerHDS[NVME_MI_CONTROLLER_CNT];
        NvmeMiCtrlerListDataStruct_t            ctrlList;
    }respData;
} NvmeMiCmdRespMsg_t;

#if (LOADER == DISABLE)
#pragma pack(push)
#pragma pack(1)
typedef union
{
    uint8_t all[WARM_BOOT_STS_SIZE_EXTRA];
    struct
    {
        NvmeMiMgr_t      gMiMgr[cMaxPortType+1];
        NvmeMiInfo_t     gNvmeMiInfo[cMaxPortType*cCmdSlotCount];
        NvmeMiSSTA_t     gPrevSSTA[cMaxPortType*cCmdSlotCount];

        NvmeMiCtx_t      gMiSendRespBuf[cMaxPortType];
        NvmeMiCtx_t      gMiRecvBuf[cMaxPortType*(cCmdSlotCount+1)]; // +1 for mctp control command
        NvmeMiCmdState_t gCmdState[cMaxPortType*cCommandCnt];
        MctpMsgInfo_t    gMctpXferInfo[cMaxPortType];
        uint32_t         gRespMsgSize[cMaxPortType*cCmdSlotCount];

        NvmeMiAdminReqData_t smMiAdmin64Byte[4];

        NvmeMiXferPortType_t gMiProccesingPort;

        uint32_t gAdminDataLength;
        uint32_t gAdminDataOffset;

        uint8_t  gCurrCmdSlot;

        uint8_t  gVdmMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE];
        uint8_t  gVdmMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE];
        uint8_t  gVdmMctpMsgBuf[0x20];

        uint8_t  gSmbMiMsgBuf0[NVME_MI_LOADER_BUF_SIZE];
        uint8_t  gSmbMiMsgBuf1[NVME_MI_LOADER_BUF_SIZE];
        uint8_t  gSmbMctpMsgBuf[0x20];

    }miBackup;

} WarmBootBackUpExtraMI_t;
COMPILE_ASSERT(sizeof(WarmBootBackUpExtraMI_t) == WARM_BOOT_STS_SIZE_EXTRA, "Check Extra MI of structure!");
#pragma pack(pop)
#endif

#pragma pack(1)
typedef struct
{
    uint8_t currCmdType;             /// 1B
    uint8_t ImplicitPauseFlag;       /// 1B
    uint8_t stateIndex;              /// 1B
    uint8_t svcState;                /// 1B
} TraceLogMiSvcMsg_t;
#pragma pack()
COMPILE_ASSERT(sizeof(TraceLogMiSvcMsg_t) == (4), "TraceLogMiSvcMsg_t size not match.");
/***********************************************************************************
*                                                                                  *
* Public Variable Definitions                                                      *
*                                                                                  *
***********************************************************************************/
extern NvmeMiMgr_t gMiMgr[cMaxPortType+1];
extern BasicManagement_t gBmData;
extern NvmeMiInfo_t gNvmeMiInfo[cMaxPortType*cCmdSlotCount];
extern uint32_t gMiCounter;
#pragma pack(pop)

//----------------------------------------------------------------------------------
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init NVME-MI object in Extra.

    @param[in]
    @param[in]

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
**/
//-----------------------------------------------------------------------------
void NvmeMi_ExtraOneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Init NVME-MI object in Loader.

    @param[in]
    @param[in]

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
**/
//-----------------------------------------------------------------------------
void NvmeMi_LoaderOneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Receive command and process command.

    @param[in]  pMiMsgMgr    Mi message manager
    @param[in]  portId       port id

    @return     Error_t    cEcNoError   : success to handle received message
                           cEcError     : normal error, no received message
                           cEcInvalidCommand: invalid mi command
**/
//-----------------------------------------------------------------------------
Error_t NvmeMi_RecvMsgHandler(uint16_t portId, NvmeMiMgr_t* pMiMsgMgr);

//-----------------------------------------------------------------------------
/**
    @brief Read NVMeMi message and check message valid

    @param[in]  pMiMgr     NVMe-MI message manager
    @param[in]  pMiCtx     NvmeMi received message
    @param[in]  pMiCtx     Mctp received pool index

    @return     Error_t    cEcNoError   : Success to read message
                           cEcInvalidCommand: Fail read message
                           cEcInvalidParameter: Input parameter is valid
**/
//-----------------------------------------------------------------------------
Error_t NvmeMiReadMsg(NvmeMiMgr_t* pMiMgr, NvmeMiCtx_t* pMiCtx, uint16_t cmdPoolIndex);

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi Admin response command message handler,
           it will be called when Admin send ipcc back

    @param[in]  pMsg     NVMe-MI message of ipcc
**/
//-----------------------------------------------------------------------------
void NvmeMiAdminRespCmdHandler(MsgMi_t* pMsg);

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi Reset command message handler
**/
//-----------------------------------------------------------------------------
void NvmeMiReset();

#if (_CLUSTER_ == _EX_CLUSTER_)
//-----------------------------------------------------------------------------
/**
    @brief NvmeMi SubsysHealthPoll response command message handler,
           it will be called when Admin send ipcc back
**/
//-----------------------------------------------------------------------------
void NvmeMiSubsysHealthPollRespCmdHandler(MsgMi_t* pMsg);

//-----------------------------------------------------------------------------
/**
    @brief NvmeMi SubsysHealthPoll response command message handler,
           it will be called when Admin send ipcc back
**/
//-----------------------------------------------------------------------------
void NvmeMiControllerHealthPollRespCmdHandler(MsgMi_t* pMsg);
#endif

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
void NvmeMi_Dump(uint32_t para0, uint32_t para1);

#ifdef __cplusplus
}
#endif
