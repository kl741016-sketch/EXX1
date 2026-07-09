// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "NvmeAdminCommands.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Update R8 Core Cmd Abort bitmap

    @param[in]  cmdIndex       I/O command Identifier
    @param[in]  set            1:Set Abort bitmap, 0: Clear Abort bitmap

    @return     None
**/
//-----------------------------------------------------------------------------
void Host_UpdateCmdAbortBitmap(uint32_t cmdIndex, bool set);

//-----------------------------------------------------------------------------
/**
    Abort command

    @param[in]  fId           function Indentifier to be aborted.
    @param[in]  cmdId         command Indentifier to be aborted.
    @param[in]  sqId          submission queue Indentifier to be aborted

    @return error code
**/
//-----------------------------------------------------------------------------
Error_t MdlNvme_AbortCommand(HostAdminCmdCtx_t* pHostCmd, uint16_t fid, uint16_t cmdId, uint16_t sqId);

