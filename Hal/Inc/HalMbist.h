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
//! @file   HalMbist.h
//! @brief  The Timer module APIs header file.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
typedef struct  ATTR_PACKED MbistConfigHeader_t
{
    uint8_t  name[16];                ///< Name of the Test
    uint32_t len;                     ///< Number of setting entries.
    uint32_t checksum;                ///< Checksum
} MbistConfigHeader_t;

typedef struct ATTR_PACKED MbistConfigEntry_t
{
    uint32_t action;                  ///< Action ,0:delay,1:read,2:write
    uint32_t addr;                    ///< Register address
    uint32_t data;                    ///< Register value
    uint32_t size;                    ///< Register size
} MbistConfigEntry_t;

typedef struct ATTR_PACKED MbistTable_t
{
    MbistConfigHeader_t hdr;          ///< Mbist config header
    MbistConfigEntry_t  entry[8000];  ///< Table for register settings or operations
} MbistTable_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
/**
    @brief Run MBIST test pattern

    @param[in]  pData  the MBIST test entry

    @return  MBIST status
**/
Error_t HalMbist_Run(MbistTable_t* pData);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
