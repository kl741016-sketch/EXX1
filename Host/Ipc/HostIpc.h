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
#include "MessageTypes.h"

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------
void Host_IpcSendCoreAlocFlushCacheMsg(HostCmd_t* pHcmdQ);
uint32_t Host_IpcSendDataResetMsg(HostResetMode_t resetMode, HostMisc_t* pMiscCMD);
uint32_t Host_IpcSendBufferResetMsg(HostResetMode_t resetMode, HostMisc_t* pMiscCMD);

Error_t Host_IpcWaitDone(uint32_t timeout, HalFwQueueMgr64B_t* pQueueMgr);
