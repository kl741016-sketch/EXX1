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
/***********************************************************************************
*
* @file HwLimit.h
*
* Define HW Limit Device Config Setting.
*
***********************************************************************************/
#pragma once
#include "BuildCommon.h"
//-----------------------------------------------------------------------------
// Limitation of Capabilities of Hardware
//-----------------------------------------------------------------------------
// HW_MAX_      Maximum number of XXXX by HW    (one based value)
// HW_LAST_     Last number of XXXX by HW       (zero based value)

//-----------------------------------------------------------------------------
// Core
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Host
//-----------------------------------------------------------------------------
#if (_FW_TYPE_ != FW_DNLD)
#define HW_MAX_NAMESPACES               16                                          // max. supported number of namespace
#else
#define HW_MAX_NAMESPACES               1                                           // max. supported number of namespace
#endif

//-----------------------------------------------------------------------------
// Media
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Sequencer map
//-----------------------------------------------------------------------------
/// @brief SOC Cpu cores
#define HW_MAX_CPU_R8_CLUSTERS              2
#define HW_MAX_CPU_R8_CORES_PER_CLUSTER     4
#define HW_MAX_CPU_M7_CORES                 2

/// @brief Sequencer maximum number of NAND channels and devices
#define HW_MAX_SUPPORTED_CHANNELS       8
#define HW_MAX_SUPPORTED_DEVICES        8
#define HW_MAX_SUPPORTED_PLANES         4
#define HW_MAX_SUPPORTED_LUNS           8

#define HW_MAX_SUPPORTED_DIES           (HW_MAX_SUPPORTED_CHANNELS * HW_MAX_SUPPORTED_DEVICES * HW_MAX_SUPPORTED_LUNS)

#define HW_MAX_SUPPORTED_CWS_PER_AU     0x1                             ///< # of CWs per AU for Ecc Scan
