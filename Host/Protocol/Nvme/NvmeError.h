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
#include "HalNvmeDatm.h"

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/
extern NvmeDatmErrorMsg_t gNvmeDatmErrorMsg[NUMBER_OF_HW_IO_CMD];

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
    @brief Polling Nvme error interrupt status to process error interrupt

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeError_Handling(void);

#if (PLP_NVME_ERROR_HANDLE)
//-----------------------------------------------------------------------------
/**
    @brief Polling Nvme error interrupt status to process error interrupt at PLP

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeError_PLPHandling(void);
#endif
//-----------------------------------------------------------------------------
/**
    @brief Reset full CQ bitmap

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void NvmeError_ResetFullCqBitmap(void);

