// =================================================================================
//
//  Copyright (C) 2021 Marvell International Ltd.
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

#pragma once
//=============================================================================
//
//! @file SharedRegion.h
//! @brief Shared Execution Region header file
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define DATA_SECTION_FWIA_SIG                   ATTR_SECTION(nvmeq_init_done)
#define DATA_SECTION_NVME_INIT_DONE             ATTR_SECTION(nvme_init_done)
//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Data Declaration
//-----------------------------------------------------------------------------
extern volatile uint32_t gNvmeFwiaSig;
extern volatile uint32_t gNvmeInitDone;
extern uint32_t gTaaCounterUpdateEnable;
extern uint32_t gIoReadCount;
extern uint32_t gIoWriteCount;
extern uint32_t gIoReadTotalSizeInByte;
extern uint32_t gIoWriteTotalSizeInByte;
