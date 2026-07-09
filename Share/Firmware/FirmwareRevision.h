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
//! @brief <b> Firmware revision information </b>
//!
//=============================================================================
#include "SysTypes.h"
#include "FirmwareVersion.h"

//-----------------------------------------------------------------------------
// Firmware version
//-----------------------------------------------------------------------------

#define FW_REVISION      _FW_REV_
#define INTER_FW_REV     _INTER_FW_REV_
#define FWREV_PRINT_BYTES         7
// #if(_DEFAULT_ == TRUE)  
    // FW_DATA_INFO                0x0001
    // FW_CUSTOMIZE_INFO           0xF04D
    // FW_HW_INFO                  0x002D
    // FW_MAJOR                    0x1111
    // FW_MINOR_MAJOR              0x2222  
    // #define FWID_H1_            0x0000F04D 
    // #define FWID_H2_            0x002D0000
    // #define FWID_L1_            0x22220000
// #elif(_DEFAULT_ == FALSE)
    // #define FWID_H1_            _FWID_H1_
    // #define FWID_H2_            _FWID_H2_
    // #define FWID_L1_            _FWID_L1_
// #endif