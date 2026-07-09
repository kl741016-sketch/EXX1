//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file  NvmeSubsystem.c
//! @brief NVME Subsystem c source file
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "Host.h"
#include "MemIo.h"
#include "NvmeSubsystem.h"
#include "MemorySection.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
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
//-----------------------------------------------------------------------------
/**
    @brief Nvme Subsystem init

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
DRAM_CODE  void NvmeSubsystemInit(void)
{
    MEM_CLR((void* )&gHostInfo.nvmeSubsystem, sizeof(NvmeSubsystemAttr_t));

    //1.Controller division, force attach all function  to domain 0, single domain
    for (uint32_t funId = 0; funId < NUMBER_OF_HW_FUNC; funId++)
    {
        BA_SET_U32_L2M(gHostInfo.nvmeSubsystem.nvmeDomainAttr[0].controllerIdBitmap, funId);
    }

    gHostInfo.nvmeSubsystem.multipleDomainSupport = false;
}

//-----------------------------------------------------------------------------
/**
    @brief  Search function domain identifier

    @param[in]  funId       function identifier

    @return     uint32_t    domian identifier
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint32_t NvmeSubsystem_SearchFunctionDomainId(uint32_t funId)
{
    if (funId > NUMBER_OF_HW_FUNC)
    {
        return U32_MAX;
    }

    for(uint32_t domainId = 0; domainId < NVME_DOMAIN_NUM; domainId++)
    {
        if (gHostInfo.nvmeSubsystem.nvmeDomainAttr[domainId].controllerIdBitmap[funId/32] & BIT(funId))
        {
            return domainId;
        }
    }

    return U32_MAX;
}

