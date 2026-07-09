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
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file  Mctp.h
//! @brief  The MCTP module function.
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
#include "LinkList.h"
#include "HalNvmeMi.h"
#include "MctpPcieVdm.h"
#include "MctpPcieVdmError.h"
#include "MctpSmbus.h"
#include "MessageTypes.h"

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
#define MCTP_MESSAGE_TYPE_MCTP_CONTROL            0x00
#define MCTP_MESSAGE_TYPE_NVMEMI                  0x04
#define MCTP_CONTROL_VERSION                      0xF1F3F000 //Version 1.3.0
#define MCTP_BASE_SPEC_VERSION                    0xF1F3F000 //Version 1.3.0
#define MCTP_MI_VERSION                           0xF1F1F000 //Version 1.1.0
#define MCTP_MAX_TRANSMISSION_UNIT_SIZE           (256)
#define MCTP_EID_NULL                             0x00
#define MCTP_EID_BROADCAST                        0xFF
#define LOADER_MI_SUPPORT_MCTPCTRL_CMD            (FALSE)

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef struct
{
    MctpHdr_t  mctpHead;
    uint16_t   pktHdrSize;
    uint16_t   portId;

    union
    {
        SmbusXferInfo_t smbus;
        PcieVdmXferInfo_t pcieVdm;
    };
} MctpMsgInfo_t;

/// @brief Mctp message
typedef struct
{
    void *payload;
    uint32_t ploadSize;
} MctpMsg_t;

/// @brief MCTP Control Command type
typedef enum
{
    cMctpCtrlCmdRsvd                = 0x0,
    cMctpSetEndpointId,
    cMctpGetEndpointId,
    cMctpGetEndpointUuid,
    cMctpGetVerSupport,
    cMctpGetMsgType,
    cMctpGetVdmSupport,
    cMctpResolveEndpoint,
    cMctpAllocEndpoint,
    cMctpRouteInfoUpdate,
    cMctpGetRouteTabEntry,
    cMctpPrepareEndpDiscovery,
    cMctpEndpointDiscovery,
    cMctpDiscoveryNotify,
    cMctpGetNetworkId,
    cMctpQueryHop,
    cMctpResolveUuid,
    cMctpCmdcnt,
} MctpCtrlCmd_t;

/// @brief MCTP Control Command Error info
typedef enum
{
    cMctpNoError      = 0x0,
    cMctpError,
    cMctpInvalidData,
    cMctpInvalidLength,
    cMctpNotReady,
    cMctpUnsupportedCmd,
    cMctpSpecific     =0x80,
} MctpCtrlCmdError_t;

typedef enum{
    EP_TYPE_SIMPLE,
    EP_TYPE_BUSOWN_BRIDGE,
}MctpEPType_t;

typedef enum{
    EID_TYPE_DYNAMIC,
    EID_TYPE_STATIC,
}MctpEIDType_t;

typedef enum{
    EID_ASSIGN_STATUS_ACCEPT,
    EID_ASSIGN_STATUS_REJECT,
}EID_ASSIGN_ST_t;

/// @brief MCTP Control Command - Set EID operation
enum{
    EID_OP_SET,
    EID_OP_FORCE,
    EID_OP_RESET,
    EID_OP_SET_DISCOVERED_FLAG,
};

typedef struct{
    union{
        uint32_t all;
        struct{
            uint32_t UDIDDevID   :30;
            uint32_t UDIDType    :2;        // 0h:FRU Information Device,
                                            // 1h:SMBus/I2C Mux,
                                            // 2h:Management Endpoint,
                                            // 3h:Vendor Specific Devices
        }d;
    }VendorSpecificSID;
    uint16_t SubSysDevID;
    uint16_t SubSysVendorID;
    union{
        uint16_t all;
        struct{
            uint16_t SMBusVer    :4;         // SMBus Version
            uint16_t OEM         :1;         //
            uint16_t ASF         :1;         // Alert Standard Format
            uint16_t IPMI        :1;         // Intelligent Platform Management Interface
            uint16_t ZONE        :1;         // ZONE WRITE/READ protocols
            uint16_t Reserved    :8;
        }d;
    }Interface;
    uint16_t DevID;
    uint16_t VendorID;
    union{
        uint8_t all;
        struct{
            uint8_t SiliconRevID     :3;     // Silicon Revision ID
            uint8_t UDIDVer          :3;     // UDID Version, shall be set to 001b
            uint8_t Reserved         :2;
        }d;
    }VerRev;
    union{
        uint8_t all;
        struct{
            uint8_t PECSupported     :1;     // Packet Error Code, this be shall be set to 1
            uint8_t Reserved         :5;
            uint8_t AddrType         :2;     // type of address in th device
        }d;
    }DevCapabilities;
}UDID_t;

/// @brief Mctp control Request message
typedef union
{
    uint8_t all[3];
    struct
    {
        uint8_t MsgType       : 7;  // Message Type, This field shall be set to 4h in all NVMe-MI messages
        uint8_t IC            : 1;  // Integrity Check
        uint8_t InstanceId    : 5;  // Instance ID
        uint8_t rsvd_5        : 1;  // reserved
        uint8_t D             : 1;  // Datagram bit,whether the Instance ID field is being used
        uint8_t Rq            : 1;  // Request or Response
        uint8_t cmdCode;            // Command code, MCTP Control Command Code
    } b;
} MctpCtrlReqMsgHdr_t;

/// @brief Mctp control Response message
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t MsgType       : 7;      // Message Type, This field shall be set to 4h in all NVMe-MI messages
        uint32_t IC            : 1;      // Integrity Check
        uint32_t InstanceId    : 5;      // Instance ID
        uint32_t rsvd_5        : 1;      // reserved
        uint32_t D             : 1;      // Datagram bit,whether the Instance ID field is being used
        uint32_t Rq            : 1;      // Request or Response
        uint32_t cmdCode       : 8;      // Command code, MCTP Control Command Code
        uint32_t cplCode       : 8;      // Completion Code
    } b;
} MctpCtrlRespMsgHdr_t;

typedef struct{
    union{
        uint8_t all;
        struct{
            uint8_t operation    : 2;
            uint8_t reserved     : 6;
        }d;
    }Byte1;
    uint8_t EID;
}MctpCtrlReqSetEID_t;

typedef struct{
    union{
        uint8_t all;
        struct{
            uint8_t Allocate_Status          : 2;
            uint8_t reserved0                : 2;
            uint8_t AssignStatus             : 2;
            uint8_t reserved1                : 2;
        }d;
    }Byte2;
    uint8_t setting;     // If the EID setting was accepted, this value will match the EID passed in the request.
                    // Otherwise, this value returns the present EID setting.
    uint8_t poolSize;
}MctpCtrlRespSetEID_t;

typedef struct{
    uint8_t EID;
    union{
        uint8_t all;
        struct{
            uint8_t EIDType          : 2;    // EID_TYPE_e
            uint8_t reserved0        : 2;
            uint8_t epType           : 2;    // EP_TYPE_e
            uint8_t reserved1        : 2;
        }d;
    }Byte3;
    uint8_t medium_spec_info;
}MctpCtrlRespGetEID_t;

typedef struct{
    uint8_t verNumEntry;
    union{
        uint8_t all;
        struct{
            uint8_t EIDType          : 2;    // EID_TYPE_e
            uint8_t reserved0        : 2;
            uint8_t epType           : 2;    // EP_TYPE_e
            uint8_t reserved1        : 2;
        }d;
    }Byte3;
    uint8_t medium_spec_info;
}MctpCtrlRespGetVersion_t;

/// @brief Mctp control Response message
typedef struct
{
    MctpCtrlRespMsgHdr_t ctrlMsgHdr;
    union{
        MctpCtrlRespSetEID_t RespSetEID;
        MctpCtrlRespGetEID_t RespGetEID;
        uint8_t CtrlMsgData[16];
    }ctrlMsgPload;
} MctpCtrlMsg_t;

/// @brief Mctp message xfer info
typedef struct
{
    MctpMsgInfo_t msgInfo;
    MctpMsg_t msg;
} MctpMsgCtx_t;

/// @brief Mctp message entry
typedef struct
{
    LinkHeadTail_t msgListEntry;
    uint32_t       msgCnt;
} MctpMsgList_t;

/// @brief Trace log format of MCTP drop msg
typedef struct
{
    uint8_t slotIndex;
    uint8_t errValue;
    NvmeMiCSIState_t state;
} MctpErrTraceLog;

//----------------------------------------------------------------------------------
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init mctp read/send pointer.

    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
void Mctp_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief Receive mctp message.

    @param[in]  pMctpOps          mctp operation
    @param[in]  MctpMsgList_t     mctp message list manager

    @return     Error_t    cEcNoError       : receive message success
                           cEcInvalidCommand: fail to receive message
**/
//-----------------------------------------------------------------------------
Error_t Mctp_MsgRecvHandler(MctpMsgHandler_t* pMctpOps, MctpMsgList_t* pMctpMsgList);

//-----------------------------------------------------------------------------
/**
    @brief Get received message count.

    @param[in]  pMctpMsgList    received message list

    @return    uint32_t         message count
**/
//-----------------------------------------------------------------------------
uint32_t Mctp_GetMsgCnt(MctpMsgList_t* pMctpMsgList);

//-----------------------------------------------------------------------------
/**
    @brief Get message payload size.

    @param[in]  pMctpMsgList    received message list

    @return    uint32_t         message payload size
**/
//-----------------------------------------------------------------------------
uint32_t Mctp_GetMsgPloadSize(MctpMsgList_t* pMctpMsgList);

//-----------------------------------------------------------------------------
/**
    @brief Read one message from message list

    @param[in]  pMctpOps        received message operations
    @param[in]  pMctpMsgList    received message list
    @param[in]  pRecvMsg        received message

    @return     Error_t         cEcNoError: Success to read message
                                cEcInvalidCommand:Fail to read message
**/
//-----------------------------------------------------------------------------
Error_t Mctp_ReconstructCmdFromLinkList(MctpMsgHandler_t* pMctpOps, MctpMsgList_t *pMctpMsgList, MctpMsgCtx_t* pRecvMsg, uint8_t Pool_index);

//-----------------------------------------------------------------------------
/**
    @brief send message

    @param[in]  pMctpOps           send message operations
    @param[in]  pMctpMsgInfo       send message information

    @return    Error_t       cEcNoError   : Configure successful
                             cEcOutOfMemory: not enough space for message send
**/
//-----------------------------------------------------------------------------
Error_t Mctp_SendMsg(MctpMsgHandler_t* pMctpOps, MctpMsgCtx_t* pMctpMsgInfo, SendCmdType_t sendCmdtype);

//-----------------------------------------------------------------------------
/**
    @brief Is MCTP Control message

    @param[in] pMctpMsg      received message

    @return    Error_t       cEcInvalidParameter:Invalid parameter
                             cEcNoError:is CtrlPrimitive Message
                             cEcError:Is not a CtrlPrimitive Message
**/
//-----------------------------------------------------------------------------
Error_t Mctp_IsCtrlMsg(MctpMsg_t* pMctpMsg);

#if ((_CLUSTER_ == _EX_CLUSTER_) && (_CORE_ == 1)) || LOADER_MI_SUPPORT_MCTPCTRL_CMD
//-----------------------------------------------------------------------------
/**
    @brief Process MCTP Control Message

    @param[in] pMctpOps      Mctp operations
    @param[in] pMctpMsg      received message


    @return    Error_t       cEcInvalidParameter:Invalid parameter
                             cEcNoError:is CtrlPrimitive Message
                             cEcError:Is not a CtrlPrimitive Message
**/
//-----------------------------------------------------------------------------
Error_t Mctp_ProcessCtrlMsg(MctpMsgHandler_t* pMctpOps, MctpMsgCtx_t* pMctpMsg);
#endif

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
