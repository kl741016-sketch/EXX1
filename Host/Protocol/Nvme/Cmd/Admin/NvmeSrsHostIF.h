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
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------


//  SRS Vendor Command D0
/// @brief NVMe Admin Command structure - Get Log Page
typedef  struct
{
    AdminCommandCommon_t DW9_0;    ///< DW9..0

    uint32_t LID:8;               ///< Log Page Identifier (DW10 bits[7:0])
    uint32_t reserved10_8:8;      ///< Reserved (DW10 bits[15:8])
    uint32_t NUMDL:16;            ///< Number of Dwords (DW10[ bits[32:16])

    uint32_t NUMDU:16;            ///< Number of Dwords (DW11[ bits[15:0])
    uint32_t reserved11_16:16;    ///< Reserved (DW11 bits[31:16])
    uint32_t LPOL;                ///< Log Page Offset Lower (DW12)
    uint32_t LPOU;                ///< Log Page Offset Uppoer (DW13)
    uint32_t reserved14[2];       ///< DW15..14

} NvmeAdminGetLogPageSRSHostIF_t;
COMPILE_ASSERT(sizeof(NvmeAdminGetLogPageSRSHostIF_t)==64, "NVMe command size shall be 64");



//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------

extern void GetLogPageSrsHostIF(HostAdminCmdCtx_t* pHostCmd);
extern void NvmeCmd_LutDoneMsg(IpcAdminStatusEntry_t* pMsg);
