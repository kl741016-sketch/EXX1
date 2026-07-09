// =================================================================================
//
// Copyright (C) 2020 Marvell International Ltd.
// All rights reserved.
//
// This file contains information that is confidential and proprietary to Marvell
// International Ltd. Commercial use of this code is subject to licensing terms
// and is permitted only on semiconductor devices manufactured by or on behalf of
// Marvell International Ltd or its affiliates. Distribution subject to written
// consent from Marvell International Ltd.
//
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file  Mbist.h
//! @brief  The MBIST module function.
//!
//=============================================================================

#pragma once
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
typedef enum MbistIndex_t
{
    cMbistCluster0         = 0x0,
    cMbistCluster1         = 0x1,
    cMbistFct              = 0x2,
    cMbistEcu              = 0x3,
    cMbistNfid_0_7         = 0x4,
    cMbistNfid_8_15        = 0x5,
    cMbistPcie_x2          = 0x6,
    cMbistPcie_x4          = 0x7,
    cMbistUnitop1          = 0x8,
    cMbistUnitop2Ddr       = 0x9,
    cMbistUnitop1Ids       = 0xA,
    cMbistNvme             = 0xB,
    cMbistMaes             = 0xC,
} MbistIndex_t;

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief  Get test binay pointer

    @param[in]  reset data

    @return  void
**/
//-----------------------------------------------------------------------------
uint32_t* GetTestFunctionBase(MbistIndex_t mbistId);
