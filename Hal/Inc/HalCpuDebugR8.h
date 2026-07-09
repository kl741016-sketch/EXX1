// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================

//=============================================================================
//!
//! @file   HalEla.h
//! @brief  The ELA module APIs header file.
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
#include "ErrorCodes.h"
#include "SysTypes.h"
#include "HalCpu.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define INVALID_CPU_DEBUG_POINTER                        (0xFFFF)
//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

/**
 *  @brief Lock R8 debug register.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_LockDebugRegisters(ClusterId_t clusterId, CoreId_t coreId);

/**
 *  @brief Unlock R8 debug register.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 *                            cEcTimeOut: Timeout error
 */
Error_t HalCpuDebug_UnlockDebugRegisters(ClusterId_t clusterId, CoreId_t coreId);

/**
 *  @brief Enable R8 debug mode.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  mode          External DCC access mode. 0: Non-blocking debug mode, 1: Stall debug mode, 2: Fast debug mode
 *  @param[in]  ITRen         Execute ARM instruction enable. 1: enable, 0:disable
 *  @param[in]  HDBGen        Halting debug-mode enable. 1: enable, 0:disable
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_EnableDebugMode(ClusterId_t clusterId, CoreId_t coreId, uint32_t mode, uint32_t ITRen, uint32_t HDBGen);

/**
 *  @brief Request R8 debug mode.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 *                            cEcTimeOut: Timeout error
 */
Error_t HalCpuDebug_RequestDebugMode(ClusterId_t clusterId, CoreId_t coreId);

/**
 *  @brief Sets program counter and restart address.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  restartAddr   The restart address
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_SetPC(ClusterId_t clusterId, CoreId_t coreId, uint32_t restartAddr);

/**
 *  @brief Requests restart.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 *                            cEcTimeOut: Timeout error
 */
Error_t HalCpuDebug_RequestRestart(ClusterId_t clusterId, CoreId_t coreId);

/**
 *  @brief Set the data value that will be transfered to ARM processor.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  value         The data value that will be transfered to debug target.
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_SetDataXferValue(ClusterId_t clusterId, CoreId_t coreId, uint32_t value);

/**
 *  @brief Set the ARM instruction value that will be transfered to the processor for execution.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  value         The ARM instruction value
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_SetInstruction(ClusterId_t clusterId, CoreId_t coreId, uint32_t value);

/**
 *  @brief Configure the run control of debug mode.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  value         The run control value. 0: No action, 1: Halt request. 2: Restart request.
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_ConfigRunCtrl(ClusterId_t clusterId, CoreId_t coreId, uint32_t value);

/**
 *  @brief Configure the control setting of debug mode
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @param[in]  value         The control value.
 *  @return     Error_t       cEcNoError: No error
 *                            cEcInvalidParameter: Invalid parameter
 */
Error_t HalCpuDebug_ConfigDebugModeCtrl(ClusterId_t clusterId, CoreId_t coreId, uint32_t value);

/**
 *  @brief Get the status of debug mode.
 *
 *  @param[in]  clusterId     The cluster Id
 *  @param[in]  coreId        The core Id
 *  @return     uint32_t      Debug mode status
 */
uint32_t HalCpuDebug_GetDebugModeStatus(ClusterId_t clusterId, CoreId_t coreId);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
