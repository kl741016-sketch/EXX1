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
//! @file   Wdt.c
//! @brief  The watch dog module routines.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildCommon.h"
#include "Debug.h"
#include "HalIrqGic.h"
#include "HalCpu.h"
#include "Wdt.h"
#if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #include "HostMain.h"
    #include "SharedVarsSoc.h"
#endif

//-----------------------------------------------------------------------------
// Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Function Declarations
//-----------------------------------------------------------------------------
static void HandleWdtIrq(uint32_t irqId);

//-----------------------------------------------------------------------------
// Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern WdtAutoFeed_t wdtAutoFeed;

//-----------------------------------------------------------------------------
// Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Function Definitions
//-----------------------------------------------------------------------------

void WdtInit(uint32_t initValue, uint32_t CompValue, uint32_t feedValue, bool autoFeed, WdtRebootMode_t rebootMode)
{
    Debug_Log(cLogMonitor, cLogInfo, ("WdtInit\n"));

    CoreId_t core;

    /// Get the core ID
    core = HalCpu_GetCoreId();

    /// Disable WDT
    HalWdt_Enable(false);

    /// Initial WDT pre-scale counter
    HalWdt_PrescaleOneTimeInit();

    /// Clear WDT interrupt status
    HalWdt_ClearIntrStatus(BIT(0) | BIT(1) | BIT(2));

    /// Set WDT initial value
    if (HalWdt_SetInitialValue(initValue) == cEcOutOfRange)
    {
        Debug_Log(cLogMonitor, cLogError, ("Invalid Initialization value (%dms), too large\n", initValue));
        return;
    }

    /// Set WDT compare value
    if (HalWdt_EnableCmpMode(CompValue, true) == cEcError)
    {
        Debug_Log(cLogMonitor, cLogError, ("Invalid compare value (%dms), exceed the initial value\n", CompValue));
        return;
    }

    /// Set up the interrupt priority and targets for watchdog.
    HalIrqGic_SetTargetsAndPriority(cIrqWatchDog, BIT(core), cIrqPriorityLevel0);
    HalIrqGic_SetTriggerMode(cIrqWatchDog, cIrqTriggerEdge);

    /// Register WDT Irq handler
    HalIrqGic_RegisterHandler(cIrqWatchDog, HandleWdtIrq, ENABLE);

    /// Set WDT reboot mode
    HalWdt_EnableRebootMode(rebootMode);

    Debug_DumpMemU32(0x10116000, 16);

    /// Enable WDT
    // HalWdt_Enable(true);

    /// autoFeed enabled
    if (autoFeed == true)
    {
        wdtAutoFeed.wdtFeedValueInMs = initValue;
        wdtAutoFeed.wdtFeedFreqInMs = feedValue;
        wdtAutoFeed.autoFeedEn = true;
    }
    else
    {
        wdtAutoFeed.autoFeedEn = false;
    }
}

//-----------------------------------------------------------------------------
// Private Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Interrupt handler for WDT.\n
 *
 *  @param[in] irqId      interrupt queue id
 *  @return    None
 */
static void HandleWdtIrq(uint32_t irqId)
{
    uint32_t irqStatus = HalWdt_GetIntrStatus();
    Debug_Log(cLogMonitor, cLogDebug, ("IrqId %d, wdt status = %x\n", irqId, irqStatus));

    if (irqStatus & BIT(0)) // Alarm status
    {
        Debug_Log(cLogMonitor, cLogDebug, ("WDT Alarm\n"));
        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        gWdtAlarmTag  = TRUE;
        gWdtAlarmTime = (uint64_t)HalTimer_GetElapsedTimeUsec(smPlpTickPloss);
        #endif
        HalWdt_ClearIntrStatus(BIT(0));
        // Debug_DumpMemU32(0x10116000, 16);
    }
    if (irqStatus & BIT(1))    // TO status
    {
        Debug_Log(cLogMonitor, cLogInfo, ("WDT Expired\n"));
        HalWdt_ClearIntrStatus(BIT(1));
        // Debug_DumpMemU32(0x10116000, 16);
        #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
        // Exception dump
        if (PLP_GET_STATUS(CPU_FUNC_HOST_MAIN) == PLP_DISCHARGE && (smSrsVucInfo.operationMode != ADMIN_MODE))
        {
            Host_HandlePlpExceptionDump();
        }
        #endif
    }

}
