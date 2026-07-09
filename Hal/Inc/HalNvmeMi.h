// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file HalNvmeMi.h
*
* Pure HAL API definition for PktMngr(NVMe PCIe Package Manager).
*
***********************************************************************************/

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
#include "ErrorCodes.h"
#include "SysTypes.h"
#include "HalFwQueueMgr.h"
#include "HalPciePhy.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
#define NVME_MI_SUPPORT_OCP                   (TRUE)
#define NVME_MI_SUPPORT_VPDWRITE_CMD          (FALSE)
#define MI_QUEUE_TYPE_ERROR                   (0xFFFF)
#define MI_INVAILD_PARAM                      (0xFFFFFFFF)

#define NVME_MI_PCIE_VENDOR_DMTF_VDM_ID       (0xB41A)
#define NVME_MI_PCIE_PAYLOAD_ALIGN_SIZE       (0x40)
#define NVME_MI_PCIE_RING_BUF_MAX_SIZE        (0x4000)
#define NVME_MI_PCIE_VDM_DEFAULT_QUEUE_RANGE  (0x7FF)

#define NVME_MI_MSG_MAX_UNIT_SIZE             (0x1080)   //4K + 128
#define NVME_MI_VAIL_VDM_MAX_UNIT_SIZE        (0x10C0)
#define NVME_MI_MSG_MAX_CNT                   (0x2)
#define NVME_MI_MAX_BUF_SIZE                  (NVME_MI_MSG_MAX_UNIT_SIZE * NVME_MI_MSG_MAX_CNT)
#define NVME_MI_LOADER_BUF_SIZE               (NVME_MI_MSG_MAX_UNIT_SIZE)

#define NVME_MI_DS_SMBUS_PORT_NUM             (0x00)
#define NVME_MI_DS_PCIE_PORT_NUM              (0x01)
#define NVME_MI_DS_MJR                        (0x01)    // NVMe-MI Major Version Number
#define NVME_MI_DS_MNR                        (0x02)    // NVMe-MI Minor Version Number
#define NVME_MI_DS_SUBSYSTEM_INFO_DATA_SIZE   (0x20)
#define NVME_MI_DS_PORT_INFO_DATA_SIZE        (0x20)
#define NVME_MI_DS_CTRL_LIST_DATA_SIZE        (0xF80)  ///< 0x1000 - 0x80
#define NVME_MI_PCIE_PLOAD_ALIGIN_SIZE        (0x40)
#define NVME_MI_MCTP_TRANS_MIN_SIZE           (0x40)
#define NVME_MI_SMBUS_TRANS_UINT_MAX_SIZE     (0xFA)
#define NVME_MI_VDM_TRANS_UINT_MAX_SIZE       (0xF0)
#define NVME_MI_MCTP_TRANS_DEFAULT_SIZE       (0x40)
#define NVME_MI_MCTP_TRANS_SIZE_FOR_TEST      (0x18)
#define NVME_MI_PCIE_IGNORE_DATA_SEQUENCES_CHECK    (0x18)
#define NVME_MI_CMDTIMEOUT_MSEC               (100)
#define NVME_MI_OPTIONALLY_SUPPORT_CMD_NUM    (0x0B)
#define NVME_MI_CONTROLLER_CNT                (2)
#define NVME_MI_VPD_SIZE                      (0x100)
#define NVME_MI_BM_SIZE                       (0x100)
#define NVME_MI_CRC_LENGTH                    (4)
#define NVME_MI_PCIE_VDM_HEADER_SIZE          (8)

#define SMBUS_MCTP_TEST                       FALSE
#define Z170_VDM_MCTP_TEST                    FALSE

#define NVME_MI_PRINT_RECVHANDLER_RAWDATA     FALSE
#define NVME_MI_PRINT_VDM_RAWDATA             FALSE
#define NVME_MI_PRINT_INTR_RAWDATA            FALSE
#define NVME_MI_PRINT_MCTP_ERR_HANDLE         TRUE
#define NVME_MI_PRINT_MCTP_INFO               FALSE
#define NVME_MI_PRINT_MI_ERR_HANDLE           TRUE
#define NVME_MI_PRINT_MI_INFO                 FALSE

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define MI_CONVERT_ADDR(addr)       ((addr) >> 2)
#define MI_REVERSE_ADDR(addr)       (~((addr) >> 2))    ///< Inversion of search address

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
* *                                                                                *
* Public Data Type Definitions                                                     *
* *                                                                                *
***********************************************************************************/
#pragma pack(push)
#pragma pack(1)

//@brief
typedef enum
{
    cMTCP_CTRL_Cmd  = 0x0,
    cCP_Mi_Cmd,
    cUnkown_Cmd
} SendCmdType_t;


//@brief NVMe-MI PCIe VDM Interrupt Status
typedef enum
{
    cIntIbP0ReceivedMsg           = BIT(0),   ///< Port 0 Inbound Interrupt Message Received.
    cIntIbP1ReceivedMsg           = BIT(1),   ///< Port 1 Inbound Interrupt Message Received.
    cIntIbP0BufFull               = BIT(2),   ///< Interrupt Inbound Buffer Port 0 Full.
    cIntIbP1BufFull               = BIT(3),   ///< Interrupt Inbound Buffer Port 1 Full.
    cIntIbError                   = BIT(4),   ///< Interrupt Inbound Error.
    cIntIbErrorFifoFull           = BIT(5),   ///< Interrupt Inbound Error.
    cIntObMsgDone                 = BIT(16),  ///< Interrupt Outbound Message Transmitted.
    cIntObBufEmpty                = BIT(17),  ///< Interrupt Outbound Buffer Empty.

    cIntPcieVdmAll                = (cIntIbP0ReceivedMsg | cIntIbP1ReceivedMsg | cIntIbP0BufFull| cIntIbP1BufFull | cIntIbError | cIntIbErrorFifoFull | cIntObMsgDone | cIntObBufEmpty)
} NvmeMiPcieIntrType_t;

//@brief NVMe-MI PCIe VDM Queue Id
typedef enum
{
    cInbound0                     = 0,        ///< Inbound Port0 Queue;
    cInbound1                     = 1,        ///< Inbound Port1 Queue;
    cOutbound                     = 2,        ///< Outbound Queue;

    cNumberOfMiQueue
} NvmeMiQueueId_t;

//@brief NVMe-MI PCIe VDM endian mode, only available for 1333 B0
typedef enum
{
    cMiCfgLittleEndian            = 0,
    cMiCfgBigEndian
} NvmeMiEndianMode_t;

//@brief NVMe-MI PCIe VDM configuration of Header 3DW and 4DW Position.
typedef enum
{
    c4dwLower                     = 0,        ///< 4DW is lower 64 bit of PCIe IP awmisc_info_hdr_34dw.
    c4dwUpper                                 ///< 4DW is upper 64 bit of PCIe IP awmisc_info_hdr_34dw.
} NvmeMi34dwSel_t;

//@brief NVMe-MI PCIe VDM bit mode configuration, only available for 1333 B0
typedef enum
{
    cMiCfgLower64BitMode          = 0,
    cMiCfgUpper64BitMode
} NvmeMiBitMode_t;

//@brief NVMe-MI PCIe VDM configuration, only available for 1333 B0
typedef enum
{
    cPcieVdmCfgIbHdr34DwMode      = BIT(0),
    cPcieVdmErrAddrReportEnable   = BIT(1),
    cPcieVdmCfgObHdr34DwMode      = BIT(2),
    cPcieVdmCfgIbEndianMode       = BIT(3),
    cPcieVdmCfgObEndianMode       = BIT(4),
    cPcieVdmIgnoreNonMsgEnable    = BIT(5),
    cPcieVdmR3ErrChkEnable        = BIT(6),
    cPcieVdmIbErrAccessEnable     = BIT(7),
} PcieVdmConfigurationItem_t;

/// @brief NVMe-MI Messgage Transmit port
typedef enum
{
    cPcieVdm                        = 0x0,
    cSmbus                          = 0x1,
    cMaxPortType
} NvmeMiXferPortType_t;

//@brief MCTP Message header
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t hdrVer        : 4;        ///< MCTP version. Current version is 0001b
        uint32_t mctpRsvd      : 4;        ///< reserved
        uint32_t destEID       : 8;        ///< The EID for the endpoint to receive MCTP packet.
        uint32_t srcEID        : 8;        ///< The EID of the originator of MCTP packet.
        uint32_t msgTag        : 3;        ///< Msg Tag.
        uint32_t To            : 1;        ///< Tag Owner.
        uint32_t pktSeq        : 2;        ///< Pkt Seq
        uint32_t eom           : 1;        ///< SOM.
        uint32_t som           : 1;        ///< EOM
    } b;
} MctpHdr_t;

//@brief The Common message header(DW0) of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        union
        {
            uint8_t all;
            struct
            {
                uint8_t MsgType     :7;         // Message Type, This field shall be set to 4h in all NVMe-MI messages
                uint8_t IC          :1;         // Integrity Check
            };
        }Byte0;
        union
        {
            uint8_t all;
            struct
            {
                uint8_t CSI         :1;         // Command Slot Identifier
                uint8_t rsvd9_10    :2;
                uint8_t NMIMT       :4;         // NVMe-MI Message Type
                                                // 0: Control Primitive
                                                // 1: NVMe-MI Command
                                                // 2: NVMe-MI Admin Command
                                                // 3: Reserved
                                                // 4: PCIe Command
                uint8_t ROR         :1;         // Request or Response
            };
        }Byte1;
        union
        {
            uint8_t all;
            struct
            {
                uint8_t MEB         :1;          // Management Endpoint Buffer
                uint8_t Reserved    :7;
            };
        }Byte2;
        union
        {
            uint8_t all;
        }Byte3;
    } NMP;                                       // NVMe-MI Message Parameters
} NvmeMiMsgHdr_t;

//@brief The NVMe Admin Command request message data(Not include mi header, prepare tranfer for admin core)
typedef struct
{
    union
    {
        uint32_t byte0_4;
        struct
        {
            uint8_t  opcode;    // This field specifies the opcode of the command to be executed
            struct
            {
                uint8_t lenValue    :1;  // Length value in bytes 32-35
                uint8_t ofstValue   :1;  // Offset value in bytes 28-31
                uint8_t rsvd        :6;
            } cFlgs;
            uint16_t ctlId;     // Controller ID
        };
    } sqedw0;
    uint32_t sqedw1;                  // Submission Queue Entry Dword 1
    uint32_t sqedw2;                  // Submission Queue Entry Dword 2
    uint32_t sqedw3;                  // Submission Queue Entry Dword 3
    uint32_t sqedw4;                  // Submission Queue Entry Dword 4
    uint32_t sqedw5;                  // Submission Queue Entry Dword 5
    uint32_t dofst;                   // Data Offset
    uint32_t dlen;                    // Data Length
    uint32_t rsvd_36;
    uint32_t rsvd_44;
    union
    {
        uint32_t byte40_43;
        struct
        {
            uint32_t FID:8;             ///< Feature Identifier ((DW10 bits[7:0]))
            uint32_t SEL:3;             ///< Select (DW10 bits[8:10])
            uint32_t rsvd:21;             ///< Reserved (DW10 bits[11:31])
        }Fea;   // Feature (get/set)
        struct
        {
            uint32_t LID:8;             ///< Log Page Identifier (DW10 bits[7:0])
            uint32_t LSP:7;             ///< Log Specific Field (DW10 bits[14:8])
            uint32_t RAE:1;             ///< Retain Asynchronous Event (DW10 bits[15])
            uint32_t NUMDL:16;          ///< Number of Dwords (DW10[ bits[31:16])
        }LP;    // Logpage
        struct
        {
            uint32_t SEL:4;             ///< Select (DW10 bits[3:0])
            uint32_t rsvd:28;
        }NM;    // Namespace Management
    } sqedw10;                          // Submission Queue Entry Dword 10
    uint32_t sqedw11;                   // Submission Queue Entry Dword 11
    uint32_t sqedw12;                   // Submission Queue Entry Dword 12
    uint32_t sqedw13;                   // Submission Queue Entry Dword 13
    uint32_t sqedw14;                   // Submission Queue Entry Dword 14
    uint32_t sqedw15;                   // Submission Queue Entry Dword 15
} NvmeMiAdminReqData_t;
COMPILE_ASSERT(sizeof(NvmeMiAdminReqData_t) == (16 * 4), "NvmeMiAdminReqData_t size shall be 16*4");

//@brief The NVMe Admin Command response data
typedef struct
{
    uint8_t respData[4096];
} NvmeMiAdminRespData_t;

//@brief The receive buffer header DW0 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t address       : 16;           // Incoming AXI address
        uint32_t portId        : 1;            // Port ID
        uint32_t rsvd17_31     : 15;
    } b;
} PcieVdmRecvHdrDw0_t;

//@brief The receive buffer header DW1 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t pcieTargetId  : 16;           // PCIe Target ID in TLP
        uint32_t vendorId      : 16;           // Vendor ID
    } b;
} PcieVdmRecvHdrDw1_t;

//@brief The receive buffer header DW5 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t pcieReqId  : 16;           // PCIe Target ID in TLP (Need to check!!)
        uint32_t rsvd16_31  : 16;           // Vendor ID
    } b;
} PcieVdmRecvHdrDw4_t;

//@brief The receive buffer header DW8 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t payloadSize   : 13;           // Received Payload size in bytes.
        uint32_t rsvd12_31     : 19;           // reserved
    } b;
} PcieVdmRecvHdrDw8_t;

//@brief The receive buffer header NVMe-MI MCTP Message
typedef struct
{
    PcieVdmRecvHdrDw0_t dw0;
    PcieVdmRecvHdrDw1_t dw1;
    MctpHdr_t mctpHead;
    uint32_t rsvd3;
    PcieVdmRecvHdrDw4_t dw4;
    uint32_t rsvd5_7[0x3];
    PcieVdmRecvHdrDw8_t dw8;
    uint32_t rsvdIbRecv9_15[0x7];
} PcieVdmRecvHdr_t;
COMPILE_ASSERT(sizeof(PcieVdmRecvHdr_t) == (16 * 4), "PcieVdmRecvHdr_t size shall be 16*4");

//@brief The Transmitter header DW0 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t type          : 5;           // Received Payload size in bytes.
        uint32_t rsvd5_15      : 11;          // reserved
        uint32_t portId        : 1;           // Port Number
        uint32_t rsvd17_31     : 15;          // reserved
    } b;
} PcieVdmTransHdrDw0_t;

//@brief The Transmitter header DW1 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t pcieRequestId : 16;           // PCIe Requester ID.
        uint32_t rsvd16_19     : 4;            // reserved
        uint32_t pad           : 2;            // Port Number
        uint32_t rsvd22_31     : 10;           // reserved
    } b;
} PcieVdmTransHdrDw1_t;

//@brief The Transmitter header DW2 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t pcieTargetId  : 16;           // PCIe Target ID in TLP
        uint32_t vendorId      : 16;           // Port number
    } b;
} PcieVdmTransHdrDw2_t;

//@brief The Transmitter header DW8 of NVMe-MI MCTP Message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t payloadSize   : 12;           // Received Payload size in bytes.
        uint32_t rsvd12_31     : 20;           // reserved
    } b;
} PcieVdmTransHdrDw8_t;

//@brief The Transmitter header NVMe-MI MCTP Message
typedef struct
{
    PcieVdmTransHdrDw0_t dw0;
    PcieVdmTransHdrDw1_t dw1;
    PcieVdmTransHdrDw2_t dw2;
    MctpHdr_t mctpHead;
    uint32_t dw4_7[0x4];
    PcieVdmTransHdrDw8_t dw8;
    uint32_t rsvdOutbDw9_15[0x7];
} PcieVdmTransHdr_t;
COMPILE_ASSERT(sizeof(PcieVdmTransHdr_t) == (16 * 4), "PcieVdmTransHdr_t size shall be 16*4");

/*@brief MI Command State
 * Only SSTA & PFLG is independent per command slot
 */
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t SSTA        : 2;    // [1:0]Slot Command Service State
        uint16_t reserved    : 1;    // [2]
        uint16_t CMNICS      : 1;    // [3] Command Message to non-Idle Command Slot
        uint16_t BMICE       : 1;    // [4] Bad Message Integrity Check Error
        uint16_t WPTT        : 1;    // [5] Timeout Waiting for a Packet
        uint16_t UTUNT       : 1;    // [6] Unsupported Transmission Unit
        uint16_t BHVS        : 1;    // [7] Bad Header Version
        uint16_t UDSTID      : 1;    // [8] Unknown Destination ID
        uint16_t ITU         : 1;    // [9] Incorrect Transmission Unit
        uint16_t UMEP        : 1;    // [10]Unexpected Middle or End of Packet
        uint16_t OSPSN       : 1;    // [11]Out-of-Sequence Packet Sequence Number
        uint16_t BUEMT       : 1;    // [12]Bad, Unexpected, or Expired Message Tag => host or bridge use
        uint16_t BPOPL       : 1;    // [13]Bad Packet or Other Physical Layer
        uint16_t NSSRO       : 1;    // [14]NVM Subsystem Reset Occurred
        uint16_t PFLG        : 1;    // [15]Pause Flag
    };
}NvmeMiCSIState_t;

//@brief MIInfo_s
typedef struct
{
    NvmeMiCSIState_t state;
    union
    {
        uint32_t all;
        struct
        {
            uint32_t RRO                 : 8;    // Response Replay Offset
            uint32_t moreProcessRequired : 1;    // True if the More Processing Required response has already been sent.
            uint32_t slotMask            : 1;
            uint32_t abort               : 1;
            uint32_t replay              : 1;
            uint32_t isReadyProcess      : 1;
            uint32_t isReadyTransmit     : 1;    // True if the MI message has completed the procedure.
            uint32_t ResetReason         : 2;    // MI_MEP_RST or MI_SMBUS_RST or MI_SUBSYS_RST
            uint32_t isMPRResp           : 1;    // More process required response
            uint32_t reserved            :15;
        };
    }flag;
}NvmeMiInfo_t;

//@brief NVMe-MI queue structure
typedef struct
{
    NvmeMiQueueId_t queueId;                 ///< Queue type for MI
    uint32_t queueBaseAddr;                  ///< Queue Base address, which equal to the HW base address add the size of queue manager header.
    uint32_t queueSize;                      ///< Queue buffer Size(Byte)
    uint16_t hwPtr;                          ///< The local copy of the HW head pointer used in Pointer update
    uint16_t fwPtr;                          ///< The local head pointer of Inbound
    volatile uint16_t* pHwHeadPtr;           ///< The pointer to the HW head pointer
    volatile uint16_t* pHwTailPtr;           ///< The pointer to the HW tail pointer
} MiQueueMgr_t;
COMPILE_ASSERT(sizeof(MiQueueMgr_t) == (6 * 4), "MctpTransHdr_t size shall be 6 * 4 bytes");

//@brief NVMe-MI message queue information
typedef struct
{
    uint32_t qBaseAddr;                     ///< The base address of message queue
    uint32_t qBufRange;                     ///< The buffer size of message queue(Byte)
    NvmeMiQueueId_t queueId;                ///< Queue type for NVMe-MI
} NvmeMiQueueInfo_t;

/// @brief NVMe-MI PCIe VDM Bus Transmit Message
typedef struct
{
    union
    {
        struct
        {
            void *pBuf0;
            uint32_t buf0Size;

            void *pBuf1;
            uint32_t buf1Size;
        } recvBuf;

        struct
        {
             void *pBuf0;
             uint32_t buf0Size;

             void *pBuf1;
             uint32_t buf1Size;
        } sendBuf;
    };
}BusXferMsg_t;

//@brief NVMe-MI Command Slot information
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t RRO             : 8;    // Response Replay Offset
        uint16_t PFlag           : 1;    // Pause Flag
        uint16_t SSTA            : 2;    // Command Slot Service State
        uint16_t replay          : 1;
        uint16_t Reserved        : 4;
    }d;
}NvmeMiCSIInfo_t;

//@brief NVMe-MI Subsystem Health Data Structure
typedef struct
{
    union
    {
        uint8_t all;
        struct
        {
            uint8_t rsvd0_1      : 2;
            uint8_t P1LA         : 1;    // Port 1 PCIe Link Active
            uint8_t P0LA         : 1;    // Port 0 PCIe Link Active
            uint8_t RNR          : 1;    // Reset Not Require
            uint8_t DF           : 1;    // Drive Function
            uint8_t rsvd6_7      : 2;
        }b;
    }NSS;                                // NVM Subsystem Status
    union
    {
        uint8_t all;
        struct
        {
            uint8_t ST            : 1;   // Spare Threshold
            uint8_t TATU          : 1;   // Temperature above or under threshold
            uint8_t RD            : 1;   // Reliability Degraded
            uint8_t RO            : 1;   // Read only
            uint8_t VMBF          : 1;   // volatile memory backup failed
            uint8_t rsvd5_7       : 3;
        }b;
    }SW;                                 // Smart Warnings
    uint8_t CTEMP;                       // Composite Temperature
    uint8_t PDLU;                        // Percentage Drive Life Used
    union
    {
        uint16_t all;
        struct
        {
            uint16_t RDY          : 1;    // Ready
            uint16_t CFS          : 1;    // Controller Fatal Status
            uint16_t SHST         : 1;    // Shutdown Status
            uint16_t rsvd3        : 1;
            uint16_t NSSRO        : 1;    // NVM Subsystem Reset Occurred
            uint16_t CECO         : 1;    // Controller Enable Change Occurred
            uint16_t NAC          : 1;    // Namespace Attribute Changed
            uint16_t FA           : 1;    // Firmware Actived
            uint16_t CSTS         : 1;    // Controller Status Change
            uint16_t CTEMP        : 1;    // Composite Temperature Change
            uint16_t PDLU         : 1;    // Percentage Used
            uint16_t SPARE        : 1;    // Available Spare
            uint16_t CWARN        : 1;    // Critical Warning
            uint16_t rsvd13       : 3;
        }b;
    }CCS;                                 // Composite Controller Status
    uint16_t reserved;
}NvmeMiSubsysHealthDataStruct_t;

//@brief NVMe-MI Controler Health Data Structure
typedef struct
{
    uint16_t CTLID;                      // Controller Identifier
    union
    {
        uint16_t all;
        struct
        {
            uint16_t RDY         : 1;    // Ready
            uint16_t CFS         : 1;    // Controller Fatal Status
            uint16_t SHST        : 2;    // Shutdown Status
            uint16_t NSSRO       : 1;    // NVM Subsystem Reset Occurred
            uint16_t CECO        : 1;    // Controller Enable Change Occurred
            uint16_t NAC         : 1;    // Namespace Attribute Changed
            uint16_t FA          : 1;    // Firmware Activated
            uint16_t rsvd8_15    : 8;
        }b;
    }CSTS;                               // Controller Status

    uint16_t CTEMP;                      // Composite Temperature
    uint8_t PDLU;                        // Percentage Used
    uint8_t SPARE;                       // Available Spare
    union
    {
        uint8_t all;
        struct
        {
            uint8_t ST           : 1;    // Spare Threshold
            uint8_t TAUT         : 1;    // Temperature Above or Under Threshold
            uint8_t RD           : 1;    // Reliability Degraded
            uint8_t RO           : 1;    // Read Only
            uint8_t VMBF         : 1;    // Volatile Memory Backup Failed
            uint8_t rsvd5_7      : 3;
        }b;
    }CWARN;                              // Critical Warning
    uint8_t reserved[7];
}NvmeMiCtrlerHealthDataStruct_t;

//@brief NVMe-MI Controler Health Status Changed Flags
typedef union
{
    uint16_t all;
    struct
    {
        uint16_t RDY         : 1;    // Ready
        uint16_t CFS         : 1;    // Controller Fatal Status
        uint16_t SHST        : 1;    // Shutdown Status
        uint16_t reserved0   : 1;
        uint16_t NSSRO       : 1;    // NVM Subsystem Reset Occurred
        uint16_t CECO        : 1;    // Controller Enable Change Occurred
        uint16_t NAC         : 1;    // Namespace Attribute Changed
        uint16_t FA          : 1;    // Firmware Activated
        uint16_t CSTS        : 1;    // Controller Status Change
        uint16_t CTEMP       : 1;    // Composite Temperature Chan
        uint16_t PDLU        : 1;    // Percentage Used
        uint16_t SPARE       : 1;    // Available Spare
        uint16_t CWARN       : 1;    // Critical Warning
        uint16_t reserved1   : 3;
    }b;
}NvmeMiCtrlerHealthStatusChangeFlag_t;


//@brief NVMe-MI Vital Product Data
typedef union
{
    uint8_t all[NVME_MI_VPD_SIZE];
    struct
    {
        union
        {
            uint8_t all[8];
            struct
            {
                uint8_t  IPMIVER;    // IPMI Format Version Number
                uint8_t  IUAOFF;     // Internal Use Area Starting Offset
                uint8_t  CIAOFF;     // Chassis Info Area Starting Offset
                uint8_t  BIAOFF;     // Board Info Area Starting Offset
                uint8_t  PIAOFF;     // Product Info Area Starting Offset
                uint8_t  MRIOFF;     // MultiRecord Info Area Starting Offset
                uint8_t  reserved;
                uint8_t  CHCHK;      // Common Header Checksum
            };
        }CommonHeader;

        union
        {
            uint8_t all[112];
            struct
            {
                uint8_t  IPMIVER1;     // IPMI Format Version Number
                uint8_t  PALEN1;       // Product Info Area Length
                uint8_t  LCODE;        // Language Code
                uint8_t  MNTL;         // Manufacturer Name Type/Length
                uint8_t  MNAME[8];     // Manufacturer Name
                uint8_t  PNTL;         // Product Name Type/Length
                uint8_t  PNAME[24];    // Product Name
                uint8_t  PPMNNTL;      // Product Part/Model Number Type/Length
                uint8_t  PPMN[40];     // Product Part/Model Number
                uint8_t  PVTL;         // Product Version Type/Length
                uint8_t  PVER[2];      // Product Version
                uint8_t  PSNTL;        // Product Serial Number Type/Length
                uint8_t  PSN[20];      // Product Serial Number
                uint8_t  ATTL;         // Asset Tag Type/Length
                uint8_t  FFITL;        // FRU File ID Type/Length
                uint8_t  EOR;          // End of Record
                uint8_t  reserved[6];
                uint8_t  PICHK;        // Product Info Checksum
            };
        }ProductInfo;                  // Product Info Area

        union
        {
            uint8_t all[64];
            struct
            {
                uint8_t  TypeID;            // NVMe Record Type ID
                uint8_t  Format;            // Record Format Version
                uint8_t  RLEN;              // Record Length
                uint8_t  RecordChecksum;
                uint8_t  HeaderChecksum;
                uint8_t  Version;           // NVMe MultiRecord Area Version Number
                uint8_t  MEFF;              // Management Endpoint Form Factor
                uint8_t  reserved_7[6];

                uint8_t  Init_1_8V;         // Initial 1.8V Power Supply Requirements
                uint8_t  Max_1_8V;          // Maximum 1.8V Power Supply Requirements
                uint8_t  Init_3_3V;         // Initial 3.3V Power Supply Requirements
                uint8_t  Max_3_3V;          // Maximum 3.3V Power Supply Requirements
                uint8_t  reserved_17;

                uint8_t  Max_3_3Vaux;       // Maximum 3.3V aux Power Supply Requirements
                uint8_t  Init_5V;           // Initial 5V Power Supply Requirements
                uint8_t  Max_5V;            // Maximum 5V Power Supply Requirements
                uint8_t  Init_12V;          // Initial 12V Power Supply Requirements
                uint8_t  Max_12V;           // Maximum 12V Power Supply Requirements
                uint8_t  MaxThermalLoad;    // Maximum Thermal Load
                uint64_t capacity;       // Total NVM Capacity
                uint8_t  capacityM[4];
                uint8_t  capacityH;
                uint8_t  reserved_37[27];
            };
        }MultiRecord;                       // NVMe MultiRecord Area

        union
        {
            uint8_t all[16];
            struct
            {
                uint8_t  TypeID;            // NVMe PCIe Port Record Type ID
                uint8_t  Format;            // Record Format
                uint8_t  RLEN;              // Record Length
                uint8_t  RecordChecksum;
                uint8_t  HeaderChecksum;
                uint8_t  Version;           // NVMe PCIe Port MultiRecord Area Version Number
                uint8_t  PortNumber;        // PCIe Port Number
                uint8_t  PortInfo;
                uint8_t  PCIeLinkSpeed;
                uint8_t  PCIeLinkWidth;
                uint8_t  MCTPSupport;
                uint8_t  RefClkCapabili;
                uint8_t  PortIdentifier;
                uint8_t  reserved[3];
            };
        }PCIePortMulti;                     // NVMe PCIe Port MultiRecord Area

        union
        {
            uint8_t all[41];
            struct
            {
                uint8_t  TypeID;                        // Topology Record Type ID
                uint8_t  Format;                        // Record Format
                uint8_t  RLEN;                          // Record Length
                uint8_t  RecordChecksum;
                uint8_t  HeaderChecksum;
                uint8_t  Version;                       // Version Number of Topology MultiRecord
                uint8_t  reserved_6;
                uint8_t  ElementCount;

                // Element Descriptor 0: Upstream Connector Element Descriptor
                uint8_t  Type_UpstreamElement;          // Type of Upstream Connector Element Descriptor
                uint8_t  Revision_UpstreamElement;      // Revision of Upstream Connector Element Descriptor
                uint8_t  LEN_UpstreamElement;           // Length of entire Upstream Connector Element Descriptor
                uint8_t  FF;                            // Form Factor
                uint8_t  LabelPtr;                      // Label Pointer
                uint8_t  reserved_13[2];
                uint8_t  Max_Aux;                       // Maximum Auxialiary Power
                uint8_t  Max_Power[2];                     // Maximum Power

                uint8_t  UpstreamPortCount;             // Upstream Port Descriptor Count
                uint8_t  Type_UpstreamPort;             // Type of Upstream Port Descriptor
                uint8_t  LEN_PCIeUpstreamPort;          // Length of the PCIe Upstream Port Descriptor
                uint8_t  StartLane;
                uint8_t  EndLane;
                uint8_t  PCIePtr;
                uint8_t  DestPort;                      // Destination Port

                uint8_t  Type_SmbPort;                  // Type of SMBus/I2C Port Descriptor
                uint8_t  LEN_SmbPort;                   // Length of the SMBus/I2C Port Descriptor
                uint8_t  Count;
                uint8_t  SmbPtr;                        // SMBus/I2C Pointer 0

                // Element Descriptor 1: NVM Subsystem Element Descriptor
                uint8_t  Type_SubsysElement;            // Type of NVM Subsystem Element Descriptor
                uint8_t  Revision_SubsysElement;        // Rivision of NVM Subsystem Element Descriptor
                uint8_t  LEN_SubsysElement;             // Length of NVM Subsystem Element Descriptor
                uint8_t  AddrInfo;                      // SMBUs/I2C Address Info
                uint8_t  Capabilities;                  // SMBus/I2C Capabilities

                uint8_t  SubsysPortDescriptorCount;     // NVM Subsystem Port Descriptor Count
                uint8_t  Type_SubsysPort;               // Type of NVM Subsystem Port Descriptor
                uint8_t  LEN_SubsysPort;                // Length of the NVM Subsystem Port Descriptor
                uint8_t  PCIeLinkSpeed;
                uint8_t  PCIeLinkWidth;
                uint8_t  RefClkCapabili;
                uint8_t  PortIdentifier;
            };
        }TopologyMulti;                                 // Topology MultiRecord

        uint8_t Reserved[15];
    };
}NvmeMiVPD_t;

// NVMe Basic Management Command - Status Flags
typedef union
{
    uint8_t all;
    struct
    {
        uint8_t Bit0_1           : 2;
        uint8_t PCIe1LinkActive  : 1;
        uint8_t PCIe0LinkActive  : 1;
        uint8_t ResetNotRequired : 1;
        uint8_t DriveFunctional  : 1;
        uint8_t DeviceNotReady   : 1;
        uint8_t Arbitration      : 1;
    };
}BmStatusFlags_t;

// NVMe Basic Management Command - SMART Warnings
typedef union
{
    uint8_t all;
    struct
    {
        uint8_t CriticalWarnSpare        : 1;
        uint8_t CriticalWarnTemperature  : 1;
        uint8_t CriticalWarnReliability  : 1;
        uint8_t CriticalWarnMedia        : 1;
        uint8_t CriticalWarnVolatile     : 1;
        uint8_t Bit5_7                   : 3;
    };
}BmSmartWarnings_t;

// NVMe Basic Management Command - Byte0-7
typedef union
{
    uint8_t  all[8];
    struct
    {
        uint8_t             Length;
        BmStatusFlags_t     SFLGS;
        BmSmartWarnings_t   SmartWarnings;
        uint8_t             CTemp;
        uint8_t             PDLU;
        uint8_t             Reserved[2];
        uint8_t             PEC;
    };
}BmCmd0_t;

// NVMe Basic Management Command - Byte8-31
#pragma pack(1)
typedef union
{
    uint8_t all[24];
    struct
    {
        uint8_t Length;
        uint16_t PCIeVId;
        uint8_t NVMeSN[20];
        uint8_t PEC;
    };
}BmCmd8_t;
#pragma pack()

// NVMe Basic Management Command - Byte32-49
typedef union
{
    uint8_t all[18];
    struct
    {
        uint8_t Length;
        uint8_t GUID[16];
        uint8_t PEC;
    };
}BmCmd32_t;

// NVMe Basic Management Command - Byte50-89
typedef union
{
    uint8_t all[40];
    struct
    {
        uint8_t Length;
        uint8_t TempFlag;
        uint8_t MaxPwr;
        uint8_t PwrStateDescriptor[32];
        uint8_t Capacity[4];
        uint8_t PEC;
    };
}BmCmd50_t;

// NVMe Basic Management Command - Byte90-95
typedef union
{
    uint8_t all[6];
    struct
    {
        uint8_t Length;
        uint8_t FWFlag;
        uint8_t Reserved[3];
        uint8_t PEC;
    };
}BmCmd90_t;

// NVMe Basic Management Command - Byte96-153
typedef union
{
    uint8_t all[58];
    struct
    {
        uint8_t Length;
        uint8_t FWVer[8];
        uint8_t SecurityVer[8];
        uint8_t ModelNumber[40];
        uint8_t PEC;
    };
}BmCmd96_t;

// NVMe Basic Management Command - Byte154-166
typedef union
{
    uint8_t all[13];
    struct
    {
        uint8_t Length;
        uint8_t PRA;            // Panic Rest Action
        uint8_t DRA1;           // Device Recovery Action 1
        uint8_t PID[8];         // Panic ID
        uint8_t DRA2;           // Device Recovery Action 2
        uint8_t PEC;
    };
}BmCmd154_t;

// NVMe Basic Management Command - Byte167-200
typedef union
{
    uint8_t all[34];
    struct
    {
        uint8_t Length;
        uint8_t PCB[32];         // Panic Context Buffer
        uint8_t PEC;
    };
}BmCmd167_t;

// NVMe Basic Management Command - Byte242-247
typedef union
{
    uint8_t all[6];
    struct
    {
        uint8_t Length;
        struct
        {
            uint8_t reserved0    : 5;
            uint8_t OCPRecovery  : 1;
            uint8_t FailStatus   : 1;
            uint8_t Supported    : 1;
        }SecureBoot;              // Secure Boot Failure Reporting
        uint8_t RecovCode;        // Recovery Code
        uint8_t Reserved[2];
        uint8_t PEC;
    };
}BmCmd242_t;

// NVMe Basic Management Command - Byte248-255
typedef union
{
    uint8_t all[8];
    struct
    {
        uint8_t Length;
        uint8_t FormatVer[2];     // Data Format Version Number
        uint8_t Reserved[4];
        uint8_t PEC;
    };
}BmCmd248_t;

typedef union
{
    uint8_t all[NVME_MI_BM_SIZE];
    struct
    {
        BmCmd0_t    Cmd0;               //  8 Bytes
        BmCmd8_t    Cmd8;               // 24 Bytes
        #if (NVME_MI_SUPPORT_OCP)
        BmCmd32_t   Cmd32;              // 18 Bytes
        BmCmd50_t   Cmd50;              // 40 Bytes
        BmCmd90_t   Cmd90;              //  6 Bytes
        BmCmd96_t   Cmd96;              // 58 Bytes
        BmCmd154_t  Cmd154;             // 13 Bytes
        BmCmd167_t  Cmd167;             // 34 Bytes
        uint8_t     Reserved[41];
        BmCmd242_t  Cmd242;             //  6 Bytes
        BmCmd248_t  Cmd248;             //  8 Bytes
        #endif
    };
} BasicManagement_t;

//@brief NVMe Management Interface Message Type
typedef enum
{
    cControlPrimitive        = 0x0,      ///< Control Primitive Message.
    cNvmeMiCmd               = 0x1,      ///< NVMe-MI Command Message.
    cNvmeAdmCmd              = 0x2,      ///< NVMe Admin Command.
    cPcieCmd                 = 0x4       ///< PCIe Command
} NvmeMiMsgType_t;

//@brief Management message command slot
typedef enum
{
    cCmdSlot0 = 0x0,
    cCmdSlot1,
    cCmdSlotCount
} NvmeMiMsgCmdSlot_t;

typedef enum
{
    MI_SSTA_IDLE        = 0,
    MI_SSTA_RECEIVE,
    MI_SSTA_PROCESS,
    MI_SSTA_TRANSMIT,
    MI_SSTA_COUNT
} NvmeMiSSTA_t;

//@brief MCTP Message Type
#define MCTP_MT_CNT (2) // only support mctp control & NVMe-MI
enum{
    MCTP_MT_CONTROL = 0x00,
    MCTP_MT_NVME_MI = 0x04,
    MCTP_MT_PCI_VDM = 0x7E,
};

enum{
    MI_PORT_ID_PCIE0,
    MI_PORT_ID_PCIE1,
    MI_PORT_ID_SMBUS,
    MI_PORT_ID_COUNT
};

//@brief NVMe-MI PCIe max payload size
typedef enum
{
    c128Bytes                    = 0x0,
    c256Bytes                    = 0x1,
    c512Bytes                    = 0x2,
    c1KiBytes                    = 0x3,
    c2KiBytes                    = 0x4,
    c5KiBytes                    = 0x5,
    cPlSizeReserved
} NvmeMiPCIeMaxPaySize_t;

//@brief NVMe-MI PCIe supported link speeds vector
typedef enum
{
    c2P5GTS                      = 0x0,
    c5GTS                        = 0x1,
    c8GTs                        = 0x2,
    c16GTs                       = 0x3,
    cLkSpeedReserved
} NvmeMiPCIeSupportedLkSpeeds_t;

//@brief NVMe-MI PCIe current link speeds
typedef enum
{
    cLkNotActive                 = 0x0,
    cSpeedBit0                   = 0x1,
    cSpeedBit1                   = 0x2,
    cSpeedBit2                   = 0x3,
    cSpeedBit3                   = 0x4,
    cSpeedBit4                   = 0x5,
    cSpeedBit5                   = 0x6,
    cSpeedBit6                   = 0x7,
    cSpeedBit7                   = 0x8,
    cCurLkSpeedReserved
} NvmeMiPCIeCurLkSpeeds_t;

//@brief NVMe-MI PCIe maximum link width
typedef enum
{
    cLkWidthReserved0            = 0x0,
    cPCIeX1                      = 0x1,
    cPCIeX2                      = 0x2,
    cLkWidthReserved3            = 0x3,
    cPCIeX4                      = 0x4,
    cLkWidthReserved5_7          = 0x5,
    cPCIeX8                      = 0x8,
    cLkWidthReserved9_11         = 0x9,
    cPCIeX12                     = 0xC,
    cLkWidthReserved13_15        = 0xD,
    cPCIeX16                     = 0x10,
    cLkWidthReserved17_31        = 0x17,
    cPCIeX32                     = 0x20,
    cLkWidthReserved             = 0x21
} NvmeMiPCIeMaxLkWidth_t;

//@brief NVMe-MI PCIe negotiated link width
typedef enum
{
    cNegNotActive                 = 0x0,
    cNegPCIeX1                    = 0x1,
    cNegPCIeX2                    = 0x2,
    cNegLkWidthReserved3          = 0x3,
    cNegPCIeX4                    = 0x4,
    cNegLkWidthReserved5_7        = 0x5,
    cNegPCIeX8                    = 0x8,
    cNegLkWidthReserved9_11       = 0x9,
    cNegPCIeX12                   = 0xC,
    cNegLkWidthReserved13_15      = 0xD,
    cNegPCIeX16                   = 0x10,
    cNegLkWidthReserved17_31      = 0x17,
    cNegPCIeX32                   = 0x20,
    cNegLkWidthReserved           = 0x21
} NvmeMiPCIeNegLkWidth_t;

//@brief NVMe-MI PCIe VDM message queue type, only available for 1333 B0
typedef enum
{
    cMiInboud  = 0,
    cMiOutboud = 1
} NvmeMiQueueType_t;
#pragma pack(pop)

/***********************************************************************************
* *                                                                                *
* Exported variable reference                                                      *
* *                                                                                *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Enable Management Interface Interrupt.

    @param[in]  intrMskval      Mi interrupt's enable mask bit
    @param[in]  enable          TRUE:  Enable the mask interrupt.
                                FALSE: Disable the mask interrupt.
    @return     Error_t         cHalEcInvalidParameter: input value is invalid.
                                cEcNoError: configure success
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_EnIntr(uint32_t intrMskval, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Init NVMe-MI message queue.

    @param[in]  pQueueInfo      The parameters of MI queue, which is defined by NvmeMiQueueInfo_t
    @param[in]  pQueueMgr       FW queue manager, includes queue size and queue pointer

    @return     Error_t         cHalEcInvalidParameter: The input parameter is invalid.
                                cEcNoError: configure the queue successfully.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_InitQueue(NvmeMiQueueInfo_t *pQueueInfo, MiQueueMgr_t* pQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief MI init done.

    @param[in]  None

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_InitDone(void);

//-----------------------------------------------------------------------------
/**
    @brief Get interrupt status.

    @param[in]

    @return     uint32_t         interrupt status:
                                 BIT(0):cIntIbP0ReceivedMsg
                                 BIT(1):cIntIbP1ReceivedMsg
                                 BIT(2):cIntIbP0BufFull
                                 BIT(3):cIntIbP1BufFull
                                 BIT(4):cIntIbError
                                 BIT(16):cIntObMsgDone
                                 BIT(17):cIntObBufEmpty
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure the Header 3DW and 4DW Position of PCIe IP awmisc_info_hdr_34dw.

    @param[in]  select      TRUE:  4DW is upper 64 bit of PCIe IP awmisc_info_hdr_34dw.
                            FALSE: 4DW is lower 64 bit of PCIe IP awmisc_info_hdr_34dw.

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_HeaderSelect(NvmeMi34dwSel_t select);

//-----------------------------------------------------------------------------
/**
    @brief Clear Management Interface Interrupt Status

    @param[in]  IntrMskval  The mask of interrupt status, refer to ManagementInterfaceIntrStatus_t.

    @return
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_ClearIntrStatus(uint32_t IntrMskval);

//-----------------------------------------------------------------------------
/**
    @brief Pop all of available entries from Inbound queue.

    @param[in]  pIbQueueMgr     Inbound Queue manager.
    @param[out] pRecvMsg        output informations: buffer address and length(bytes).

    @return     Error_t         cEcNoError: Success to pop entries from queue buffer.
                                MI_INVAILD_PARAM: if 'pIbQueueMgr' is NULL(UT check).
                                                  if 'pRecvMsg' is NULL(UT check).
                                cEcBufferEmpty: No New Message.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_PopIbQueueEntries(MiQueueMgr_t* pIbQueueMgr, BusXferMsg_t* pRecvMsg);

//-----------------------------------------------------------------------------
/**
    @brief Peek Control Primitive Command from Interleaving Message, only available for 1333 B0.

    @param[in]  pIbQueueMgr     Inbound Queue manager.
    @param[in]  hwTailPtr       Control Primitive Command tail pointer
    @param[out] pRecvMsg        output informations: buffer address and length(bytes)

    @return     Error_t         cEcNoError: Success to peek the Control Primitive Command
                                MI_INVAILD_PARAM: if 'pIbQueueMgr' is NULL(UT check) or
                                                  if 'pRecvMsgCtx' is NULL
**/
//-----------------------------------------------------------------------------;
Error_t HalNvmeMi_PeekCtrlPrimCmd(MiQueueMgr_t* pIbQueueMgr, uint16_t hwTailPtr, BusXferMsg_t* pRecvMsg);

//-----------------------------------------------------------------------------
/**
    @param[in]  pIbQueueMgr     Queue manager.
    @param[out] pRecvMsg        output informations: buffer address and length(bytes)

    @return
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_PopIbEntry(MiQueueMgr_t* pIbQueueMgr, BusXferMsg_t* pRecvMsg);

//-----------------------------------------------------------------------------
/**
    @brief Update Inbound Head pointer after firmware reads buffer.

    @param[in]  pIbQueueMgr     Inbound port queue manager which has queue header and queue buffer
    @param[in]  byteCnt         Bytes count to be added to the head pointer of Inbound queue

    @return     Error_t         cEcNoError:Update Inbound Headptr success.
                                cEcInvalidParameter:Invalid parameter.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_UpdateIbHeadPtr(MiQueueMgr_t* pIbQueueMgr, uint32_t byteCnt);

//-----------------------------------------------------------------------------
/**
    @brief Request message entries from the Outbound queue.

    @param[in]  pObQueueMgr     Message queue manager.
    @param[in]  sendMsgSize     Requested message size in byte
    @param[out] pBusSendMsg     Request Send Message Buffer

    @return     Error_t         cEcNoError: Success to request entrie for Outbound message.
                                MI_INVAILD_PARAM : if 'pObQueueMgr' is NULL(UT check)
                                                   if 'pBusSendMsg' is NULL
                                cEcOutOfMemory: Outbound Buffer full.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_ReqObEntry(MiQueueMgr_t* pObQueueMgr, uint32_t sendMsgSize, BusXferMsg_t* pBusSendMsg);

//-----------------------------------------------------------------------------
/**
    @brief Update Outbound Tail pointer after firmware reads buffer, If firmware updates this tail pointer,
           MI fetches data from transmit buffer then sends to host system based on header configuration

    @param[in]  pObQueueMgr  Outbound port queue manager which has queue header and queue buffer
    @param[in]  byteCnt      Bytes count to be added to the tail pointer of Outbound queue

    @return     Error_t         cEcNoError:Update Outbound hardware Header pointer success.
                                cEcInvalidParameter:Invalid parameter.
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_UpdateObTailPtr(MiQueueMgr_t* pObQueueMgr, uint32_t byteCnt);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the IB buffer is full

    @param[in]  queueId  IB0 or IB1.

    @return     bool   0     : IB buffer is full
                       1     : IB buffer is not full
                       0xFFFF: QUEUE_TYPE_ERROR
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_IsIbBufFull(NvmeMiQueueId_t queueId);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the outbound buffer is empty.

    @param[in]  None

    @return     bool   TRUE:  OB buffer is empty
                       FALSE: OB buffer is not empty
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsObBufEmpty(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the outbound free buffer is enough for send message.

    @param[in]  pMiQueueMgr  queue manager which has queue header and queue buffer
    @param[in]  sendPktSize  message size

    @return     Error_t   cEcNoError:  OB buffer is not full
                          cEcError: OB buffer is full
                          cEcInvalidParameter: invalid parameter
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_IsObBufFull(MiQueueMgr_t* pMiQueueMgr, uint32_t sendPktSize);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the inbound prot0 receive message.

    @param[in]  None

    @return     bool   TRUE:  IB0 receive a message
                       FALSE: IB0 do not receive a message
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsIbP0ReceiveMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the inbound prot1 receive message, only available for 1333 Ax.

    @param[in]  None

    @return     bool   TRUE:  IB1 receive a message
                       FALSE: IB1 do not receive a message
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsIbP1ReceiveMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the OB message Transmitted is done

    @param[in]  None

    @return     bool   TRUE:  OB message Transmitted done
                       FALSE: OB message still Transmitted
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsObMsgTransDone(void);

//-----------------------------------------------------------------------------
/**
    @brief Firmware needs to write 1 to this after error is handled and to move state machine to go further.

    @param[in]  bool    TRUE:  write 1 to move state machine to go further
                        FALSE: clear mask

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_ClearError(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get inbound error code.

    @param[in]  none

    @return     uint32_t  inbound error code
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIbErrorCode(void);

//-----------------------------------------------------------------------------
/**
    @brief Is received a new message

    @param[in]

    @return     uint32_t         interrupt status.
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsNewIncomingMsg(void);

//-----------------------------------------------------------------------------
/**
    @brief Get message queue inbound head and tail info

    @param[in]  pObQueueMgr   queue manager

    @return
**/
//-----------------------------------------------------------------------------
void HalNvmeMi_GetQueueInfo(MiQueueMgr_t* pMiQueueMgr);

//-----------------------------------------------------------------------------
/**
    @brief Check whether the Inbound Error Fifo is full, only available for 1333 B0.

    @param[in]  None

    @return     bool   TRUE:  Inbound error fifo is full
                       FALSE: Inbound error fifo is not full
**/
//-----------------------------------------------------------------------------
bool HalNvmeMi_IsIbErrorFifoFull(void);

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe VDM configuration status, only available for 1333 B0.

    @param[in]  none

    @return     uint32_t  configuration status:
                          bit0: Set IB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit1: Set WRONG_ADDR_RPT_EN enable; ///< 0x0:Disable; 0x1:Enable;
                          bit2: Set OB_SEL_HDR_34DW mode;     ///< 0x0:Lower 64bit; 0x1:Upper 64bit;
                          bit3: Set IB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit4: Set OB_SEL_ENDIAN mode;       ///< 0x0:Little Endian; 0x1:Big Endian;
                          bit5: Set IGNORE_NON_MSG enable;    ///< 0x0:Disable; 0x1:Enable Ignore Non Message;
                          bit6: Set EN_R3_ERR_CHK enable;     ///< 0x0:Disable R3 ERR CHK; 0x1:Enable R3 ERR CHK;
                          bit7: Set IB_ERR_ACCESS enable;     ///< 0x0:Disable ERR Access; 0x1:Enable ERR Access;
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetVdmConfiguration(void);

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Bit Mode, only available for 1333 B0.

    @param[in]  queueId      Message queue id
    @param[in]  bitMode      Use Upper64bit or Lower64bit for 34DW.

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// Error_t HalNvmeMi_SetVdmBitMode(NvmeMiQueueId_t queueId, NvmeMiBitMode_t bitMode);

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM Endian mode, only available for 1333 B0.

    @param[in]  queueId      Message queue id
    @param[in]  bitMode      Set IB/OB BigEndian or Little Endian

    @return    Error_t       cEcNoError:Set configuration success.
                             cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
// Error_t HalNvmeMi_SetVdmEndianMode(NvmeMiQueueId_t queueId, NvmeMiEndianMode_t endianMode);

//-----------------------------------------------------------------------------
/**
    @brief Set PCIe VDM error status, only available for 1333 B0.

    @param[in]  cfgItemSel    Select configuration items
    @param[in]  enable        Enable/Disable error status.

    @return    Error_t        cEcNoError:Set configuration success.
                              cEcInvalidParameter:Invalid input parameters
**/
//-----------------------------------------------------------------------------
Error_t HalNvmeMi_SetVdmErrorStatus(PcieVdmConfigurationItem_t cfgItemSel, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get inbound firmware tail pointer, only available for 1333 B0.

    @param[in]

    @return    uint16_t       inbound firmware tail pointer value
**/
//-----------------------------------------------------------------------------
uint16_t HalNvmeMi_GetFwTailPointer(void);

//-----------------------------------------------------------------------------
/**
    @brief Get inbound error fifo message count, only available for 1333 B0.

    @param[in]

    @return    uint32_t    Inbound Error Fifo message count
**/
//-----------------------------------------------------------------------------
uint32_t HalNvmeMi_GetIbErrorMsgCount(void);

//-----------------------------------------------------------------------------
/**
    @brief Get request Id.

    @param[in]  portId            Pcie port index

    @return     uint16_t          requester PCIe id
**/
//-----------------------------------------------------------------------------
uint16_t HalNvmeMi_GetRequestId(PciePort_t portId);

#ifdef __cplusplus
}
#endif
