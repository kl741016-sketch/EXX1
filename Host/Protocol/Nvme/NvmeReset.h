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
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
typedef enum NvmeResetMode_t
{
    cCurrentReset = 0,
    cPreviousReset,
    cNumberOfResetMode
} NvmeResetMode_t;

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
 * @Brief Init NVMe reset resource.
 *
 * @param[in]   N/A
 *
 * @return      N/A
 */
//-----------------------------------------------------------------------------
void NvmeReset_Init(void);

//-----------------------------------------------------------------------------
/**
    @brief the NVMe handling flow on FLR intr

    @param[in]  functionId          function Id
    @param[in]  isPfIntr            True: Pysical function
                                    False: Virtual function

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeReset_CommonHandling(uint32_t funId, uint8_t resetType);

//-----------------------------------------------------------------------------
/**
    @brief check if all commands are completed or discarded

    @param[in] none

    @return     none
**/
//-----------------------------------------------------------------------------
void NvmeReset_ResetCmpl(void);

//-----------------------------------------------------------------------------
/**
    @brief Record the reset type of the specified function

    @param[in]  funId          function Id
    @param[in]  resetType      reset type

    @return     none
**/
//-----------------------------------------------------------------------------
void Nvme_RecordResetType(uint32_t funId, uint8_t resetType);

/**
    @brief Initialize all the function's reset type to default value

    @param[in] none

    @return     none
**/
//-----------------------------------------------------------------------------
void Nvme_InitResetType(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the reset type of the specified function

    @param[in]  funId          function Id
    @param[in]  resetMode      reset mode

    @return     reset type
**/
//-----------------------------------------------------------------------------
uint8_t NVMe_GetResetType(uint32_t funId, NvmeResetMode_t resetMode);

//-----------------------------------------------------------------------------
/**
    @brief Init the reset type of the specified function

    @param[in]  funId          function Id
    @param[in]  resetMode      reset mode

    @return     reset type
**/
//-----------------------------------------------------------------------------
void Nvme_InitFuncResetType(uint32_t funId, NvmeResetMode_t resetMode);

//-----------------------------------------------------------------------------
/**
    @brief Clean All Hardware LinkList Command

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void CleanAllHwll(void);
