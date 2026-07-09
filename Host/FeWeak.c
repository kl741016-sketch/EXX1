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
//
//! @file FeWeak.c
//! @brief Source file for front.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "Attr.h"

//-----------------------------------------------------------------------------
/**
    @brief Send Admin message thru Ipc

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void Raid_PopFlcInfoMessage(void)
{}

//-----------------------------------------------------------------------------
/**
    @brief Pop the raid information from R8 CORE 0 thru Ipc

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
ATTR_WEAK void Raid_PopRecoveryIpcMessage(void)
{}

