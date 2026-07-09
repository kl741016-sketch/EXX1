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

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe Admin Command structure - Firmware Image Download
typedef  struct
{
    AdminCommandCommon_t DW9_0;  ///< DW9..0
    uint32_t NUMD;               ///< Number of Dwords (DW10)
    uint32_t OFST;               ///< Offset           (DW11)
    uint32_t reserved12[4];      ///< DW15..12

} NvmeAdminFwDownload_t;
COMPILE_ASSERT(sizeof(NvmeAdminFwDownload_t)==64, "NVMe command size shall be 64");

/// @brief NVMe Admin Command structure - Firmware Activate
typedef  struct
{
    AdminCommandCommon_t DW9_0;  ///< DW9..0
    uint32_t FS:3;               ///< Firmware Slot (DW10 bits[2:0])
    uint32_t CA:3;               ///< Commit Action (DW10 bits[05:03])
    uint32_t reserved10:26;      ///< Reserved (DW10 bits[31:05])
    uint32_t updateBootCode;
    uint32_t reserved12[4];      ///< DW15..12

} NvmeAdminFwCommit_t;
COMPILE_ASSERT(sizeof(NvmeAdminFwCommit_t)==64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
extern void NvmeCmd_FW_Download_Init(void);
uint8_t Send_FW_Boot_Req(void);
