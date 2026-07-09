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
* @file FwLimit.h
*
* Define FW Limit Device Config Setting.
*
***********************************************************************************/
#pragma once

//-----------------------------------------------------------------------------
// Host
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Engine
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Media
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Admin
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Extra
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Sequencer map
//-----------------------------------------------------------------------------
/// @brief Sequencer maximum number of NAND channels and devices
#define FW_MAX_SUPPORTED_CHANNELS          16
#define FW_MAX_SUPPORTED_DEVICES           4
#define FW_MAX_SUPPORTED_LUNS              4
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define FW_MAX_SUPPORTED_PLANES            4
#else
#define FW_MAX_SUPPORTED_PLANES            2
#endif

#define FW_MAX_SUPPORTED_DIES              (FW_MAX_SUPPORTED_CHANNELS * FW_MAX_SUPPORTED_DEVICES * FW_MAX_SUPPORTED_LUNS)