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
//! @file   Mbist.c
//! @brief  The MBIST module function.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "Mbist.h"
#include "SysTypes.h"
#include "BuildCommon.h"
#include "MbistUnitOp2Ddr.h"
#include "MbistNvme.h"
#include "MbistMaes.h"
#include "MbistUnitOp1.h"
#include "MbistCluster0.h"
#include "MbistCluster1.h"
#include "MbistEcu.h"
#include "MbistFct.h"
#include "MbistNfid0To7.h"
#include "MbistNfid8To15.h"
#include "MbistPciex2.h"
#include "MbistPciex4.h"
//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------
uint32_t*  GetTestFunctionBase(MbistIndex_t mbistId)
{
    uint32_t* pTestCase = NULL;

    switch(mbistId)
    {
        case cMbistUnitop2Ddr:
                 pTestCase = gMbistUnitOp2Ddr;
                 break;
        case cMbistNvme:
                 pTestCase = gMbistNvme;
                 break;
        case cMbistMaes:
                 pTestCase = gMbistMaes;
                 break;
        case cMbistUnitop1:
                 pTestCase = gMbistUnitop1;
                 break;
        case cMbistCluster0:
                 pTestCase = gCluster0Test;
                 break;
        case cMbistCluster1:
                 pTestCase = gCluster1Test;
                 break;
        case cMbistEcu:
                 pTestCase = gEcuTest;
                 break;
        case cMbistFct:
                 pTestCase = gFctTest;
                 break;
        case cMbistNfid_0_7:
                 pTestCase = gNfid0To7Test;
                 break;
        case cMbistNfid_8_15:
                 pTestCase = gNfid8To15Test;
                 break;
        case cMbistPcie_x2:
                 pTestCase = gPciex2Test;
                 break;
        case cMbistPcie_x4:
                 pTestCase = gPciex4Test;
                 break;
        default:
                break;
    }
    return pTestCase;
 }
