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
//=============================================================================
//!
//! @file   SerialFlash.h
//! @brief  Manages serial flash memory
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalSflash.h"

#define CHIP_ERASE_TIMEOUT_US (9900000 * 6)       ///< Chip erase time out

//-----------------------------------------------------------------------------
//  Public Interface Functions
//-----------------------------------------------------------------------------

/**
 *  @brief  Get serial flash
 *
 *  @param[in]  none.
 *  @return     SfDeviceCmdAndAttrTable
 */
SfDeviceCmdAndAttrTable_t *SerailFlash_GetDeviceTable(void);

uint32_t SerialFlash_Copy(uint32_t srcAddr, uint32_t dstAddr, uint32_t size);