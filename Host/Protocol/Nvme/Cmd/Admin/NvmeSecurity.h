/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

#pragma once
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "NvmeCmds.h"
#include "NvmeAdminCommands.h"
#include "ErrorCodes.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
// #define tcgSiMisc           smSysInfo->d.Security.d.Misc.d.TcgMisc
// #define tcgSiShVar          tcgSiMisc.d.shareVar

#define TCG_HST_TCRX_BUF_LEN    (TCG_BUF_LEN + 4096) //(257 * 512ul) or4096 ??
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
typedef enum
{
    SECURITY_CMD_TO_EXTRA = 0,
    SECURITY_TRANSFER_DATA,
    SECURITY_DONE,
} Security_state_t;

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Security Receive command
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t NSSF:8;             ///< NVMe Security Specific Field (DW10 bits[7:0])
    uint32_t SPSP0:8;            ///< SP Specific 0 (DW10 bits[15:8])
    uint32_t SPSP1:8;            ///< SP Specific 1 (DW10[ bits[23:16])
    uint32_t SECP:8;             ///< Security Protocol (DW10[ bits[32:24])

    uint32_t AL;                 ///< Number of Dwords (DW11[ bits[31:0])

    uint32_t reserved12[4];      ///< DW15..12

} NvmeAdminSecurityReceiveCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminSecurityReceiveCommand_t)==64, "NVMe command size shall be 64");



/// @brief NVMe Admin Command structure - Security Send command
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t NSSF:8;             ///< NVMe Security Specific Field (DW10 bits[7:0])
    uint32_t SPSP0:8;            ///< SP Specific 0 (DW10 bits[15:8])
    uint32_t SPSP1:8;            ///< SP Specific 1 (DW10[ bits[23:16])
    uint32_t SECP:8;             ///< Security Protocol (DW10[ bits[32:24])

    uint32_t TL;                 ///< Number of Dwords (DW11[ bits[31:0])

    uint32_t reserved12[4];      ///< DW15..12

} NvmeAdminSecuritySendCommand_t;
COMPILE_ASSERT(sizeof(NvmeAdminSecuritySendCommand_t)==64, "NVMe command size shall be 64");

typedef struct
{
    uint8_t  reserved[6];   // 0:5
    uint8_t  lengthHigh;    // 6
    uint8_t  lengthLow;     // 7
    uint8_t  protocolID[9]; // 8:
} P00List_t;
//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern  Error_t   NvmeCmd_TcgChkAdminCmd(const NvmeAdminCmd_t *pCmd);
