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
#ifdef __cplusplus
extern "C"
{
#endif
//-----------------------------------------------------------------------------
//  Include
//-----------------------------------------------------------------------------
#include "OtpMemoryMap.h"
#include "OtpProvision.h"
#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

/**
 *  @brief OtpProvision
 *
 *  @param[in]
 *                   pBuffer
 *                   bufSize
 */
Error_t HalEhsm_OtpProvision(uint8_t *pBuffer, uint32_t bufSize);

#ifdef  __cplusplus
}
#endif
