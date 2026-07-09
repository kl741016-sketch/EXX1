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
//=============================================================================
//
//! @file SharedRegion.c
//! @brief Shared Execution Region file to define shared varibles
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SharedRegion.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Public Data Definitions
//-----------------------------------------------------------------------------
DATA_SECTION_FWIA_SIG ATTR_USED volatile uint32_t gNvmeFwiaSig = 0;
DATA_SECTION_NVME_INIT_DONE ATTR_USED volatile uint32_t gNvmeInitDone = 0;

uint32_t  gTaaCounterUpdateEnable = 0;
uint32_t  gIoReadCount = 0;
uint32_t  gIoWriteCount = 0;
uint32_t  gIoReadTotalSizeInByte = 0;
uint32_t  gIoWriteTotalSizeInByte = 0;
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------
