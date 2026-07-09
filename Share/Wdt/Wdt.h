// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
//!
//! @file   Wdt.h
//! @brief  The watch dog module routines head file.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
// Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "HalWdt.h"

//-----------------------------------------------------------------------------
// Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Data Type Definitions
//-----------------------------------------------------------------------------
typedef struct WdtAutoFeed_t
{
    uint32_t wdtFeedValueInMs;    ///< Feed value
    uint32_t wdtFeedFreqInMs;     ///< The frequence of auto feed
    bool autoFeedEn;              ///< Enable auto feed or not
    uint32_t feedCnt;             ///< The counter of auto feed
} WdtAutoFeed_t;

//-----------------------------------------------------------------------------
// Public interface functions
//-----------------------------------------------------------------------------

/**
 *  @brief Watchdog init
 *
 *  @param[in]  initValue     initial value in milliseconds
 *  @param[in]  CompValue     compare value in milliseconds
 *  @param[in]  feedValue     feed values in milliseconds for auto feed using
 *  @param[in]  autoFeed      auto feed enable or disable
 *  @param[in]  rebootMode    reboot option (WdtRebootMode_t)
 *  @return     void
 */
void WdtInit(uint32_t initValue, uint32_t CompValue, uint32_t feedValue, bool autoFeed, WdtRebootMode_t rebootMode);

//-----------------------------------------------------------------------------
// Inline functions
//-----------------------------------------------------------------------------

