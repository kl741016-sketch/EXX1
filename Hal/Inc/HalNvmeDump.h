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
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//=============================================================================
//
//! @file HalNvmeDump.h
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
typedef void (*NvmePrintf_t)(Cstr_t fmtStr, ...);

/// @brief fct Module type
typedef enum
{
    cDumpReg        = BIT(0),               ///< dump Registers
    cDumpErrFifo    = BIT(1),               ///< dump Error FIFO
    cDumpSram       = BIT(2),               ///< dump CSRM and BSRAM
    cDumpCtrl       = BIT(3),               ///< dump Controller
    cDumpMons       = BIT(4),               ///< dump Monitor signal
    cDumpHwll       = BIT(5),               ///< dump HWLL tables
    cDumpPrp        = BIT(6),               ///< dump PRP information
    cDumpLces       = BIT(7),               ///< dump LCE SRAM
    cDumpQsts       = BIT(8),               ///< dump Queue Status
    cDumpSsd        = BIT(9),               ///< dump SSD table
    cDumpPrpCam     = BIT(10),              ///<
    cDumpFwia       = BIT(11),
    cDumpAxiMonitor = BIT(12),              ///< dump AXI Monitor info
    cDumpCmdList    = BIT(13),              ///< dump Cmd List
    cDumpQstatus    = BIT(14)
} NvmeDumpType_t;

typedef enum
{
    cDumpCiabm      = BIT(0),               ///< dump CIABM bitmap
    cDumpCabm       = BIT(1),               ///< dump CABM bitmap
    cDumpPrbm       = BIT(2),               ///< dump PRBM bitmap
    cDumpRdrbm      = BIT(3),               ///< dump RDRBM bitmap
    cDumpDtdbm      = BIT(4),               ///< dump DTDBM bitmap
    cDumpBadbm      = BIT(5),               ///< dump BADBM bitmap
    cDumpCcbm       = BIT(6),               ///< dump CCBM bitmap
    cDumpCirbm      = BIT(7),               ///< dump CIRBM bitmap
    cDumpAbbm       = BIT(8),               ///< dump ABBM bitmap
    cDumpPibm       = BIT(9)                ///< dump PIBM bitmap
} NvmeDumpBsrm_t;
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Dumps NVMe debug information.

    @param[in]  printf          stand for that the 'printf' function will be input as an input parameter
    @param[in]  nvmeDumpFlag    Each Bit of this value stands for:
                                cDumpReg        = BIT(0),               ///< dump Registers
                                cDumpErrFifo    = BIT(1),               ///< dump Error FIFO
                                cDumpSram       = BIT(2),               ///< dump CSRM and BSRAM
                                cDumpCtrl       = BIT(3),               ///< dump Controller
                                cDumpMons       = BIT(4),               ///< dump Monitor signal
                                cDumpHwll       = BIT(5),               ///< dump HWLL tables
                                cDumpPrp        = BIT(6),               ///< dump PRP information
                                cDumpLces       = BIT(7),               ///< dump LCE SRAM
                                cDumpQsts       = BIT(8),               ///< dump Queue Status
                                cDumpSsd        = BIT(9)                ///< dump SSD table

    @return     None
**/
//-----------------------------------------------------------------------------
void HalNvme_DebugDump(NvmePrintf_t printf, uint32_t module);

#ifdef __cplusplus
}
#endif
