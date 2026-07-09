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
* @file Cpu.h
*
* The Cpu module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalCpu.h"
#include "MemoryMapShared.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define CPU_ENABLE_MASK   (_CPU_ENABLE_MASK_)

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief  Spin lock Identifier for multi-processor synchronization
typedef enum SpinLockId_t
{
    cSpinLockPrintf     = cNumberOfHalSpinLocks,    ///< Uart Log
    cSpinLockMemAlloc,                              ///< Memory allocation
    cSpinLockMediaInit,                             ///< FCT interrupt initialization
    cSpinLockMediaUartCmd,                          ///< FCT Uart Cmd Operation
    cSpinLockIPCIoStauts,                           ///< BE return status to FE via IPCC
    cSpinLockErrorInfoLog,                          ///< Error Info Log
    cSpinLockPelInfoLog,                            ///< PEL Info Log
    cSpinLockNvmeMi,
    cSpinLockFwDramMemory,
    cSpinLockWorkLoadLog,                           ///< Work Load Log
    cSpinLockTraceLog,                              ///< for CPU state in Tracelog
    cSpinLockDebugDump,                             ///< Debug Dump
    cSpinLockPlpExceptionDump,
    cSpinLockSmartAdd,
    cNumberOfSpinLock,                              ///< Number of spinlocks, do not put any spinlock ids below this line
    cNoSpinlock
} SpinLockId_t;
COMPILE_ASSERT((uint32_t)cNumberOfSpinLock <= SPIN_LOCK_ID_MAX, "cNumberOfSpinLocks > SPIN_LOCK_ID_MAX!!!");

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Cpu initialization.

    @param[in]   spinlockBase   Spin lock base address.

    @return     void
**/
//-----------------------------------------------------------------------------
void Cpu_OneTimeInit(uint32_t spinlockBase);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
