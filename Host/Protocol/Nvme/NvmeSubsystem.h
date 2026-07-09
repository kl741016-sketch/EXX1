//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file NvmeSubsystem.h
//! @brief NVME Subsystem header file
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "NvmeSramData.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
#if 0
//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define NVME_DOMAIN_NUM                         1
//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// @brief Nvme domain attribute
typedef struct
{
    uint32_t controllerIdBitmap[(NUMBER_OF_HW_FUNC + 31) / 32];       ///< controller id attached to domain;
} NvmeDomainAttr_t;

/// @brief Nvme subsystem attribute
typedef struct
{
    bool multipleDomainSupport;                          ///< multiple domain supported(MDS)
    NvmeDomainAttr_t nvmeDomainAttr[NVME_DOMAIN_NUM];    ///< pointer to domain attribute
} NvmeSubsystemAttr_t;
#endif
//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Nvme Subsystem init

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeSubsystemInit(void);

//-----------------------------------------------------------------------------
/**
    @brief  Search function domain identifier

    @param[in]  funId       function identifier

    @return     uint32_t    domian identifier
**/
//-----------------------------------------------------------------------------
uint32_t NvmeSubsystem_SearchFunctionDomainId(uint32_t funId);

