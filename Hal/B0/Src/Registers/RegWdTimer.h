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
//!
//! @brief soc_watchdog_timer_registers Registers
//!
//=============================================================================

// Generated with Dullahan v1.4.4.62b2c23

#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN_WDT_REBOOT               :1;      ///<BIT [0] EN_WDT_REBOOT
        uint32_t EN_WDT_TO_INTR              :1;      ///<BIT [1] EN_WDT_TO_INTR
        uint32_t EN_WDT_ALM_INTR             :1;      ///<BIT [2] EN_WDT_ALM_INTR
        uint32_t PR_SCL_SET                  :3;      ///<BIT [5:3] PR_SCL_SET
        uint32_t RSVD_6                      :1;      ///<BIT [6] reserved
        uint32_t EN_WDT                      :1;      ///<BIT [7] EN_WDT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] reserved
    } b;
} WatchdogTimerControl_t;

/// @brief 0xC
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WDT_ALM_INTR                :1;      ///<BIT [0] WDT_ALM_INTR
        uint32_t WDT_TO_INTR                 :1;      ///<BIT [1] WDT_TO_INTR
        uint32_t WDT_RBTD                    :1;      ///<BIT [2] WDT_RBTD
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] reserved
    } b;
} WatchdogTimerIntrStatus_t;

typedef struct
{
    uint32_t watchdogTimerCompare;                                          // 0x0 : WDT_CMP / Watchdog Timer Compare.
    uint32_t watchdogTimerCounter;                                          // 0x4 : WDT_CNT / Watchdog Timer Counter.
    WatchdogTimerControl_t watchdogTimerControl;                            // 0x8 : Watchdog_Timer_Control / Watchdog Timer Control
    WatchdogTimerIntrStatus_t watchdogTimerIntrStatus;                      // 0xC : Watchdog_Timer_Interrupt_Status / Watchdog Timer Interrupt Status
} SocWatchdogTimer_t;

COMPILE_ASSERT(offsetof(SocWatchdogTimer_t,watchdogTimerCompare)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(SocWatchdogTimer_t,watchdogTimerCounter)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(SocWatchdogTimer_t,watchdogTimerControl)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(SocWatchdogTimer_t,watchdogTimerIntrStatus)==0xC,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile SocWatchdogTimer_t rSocWatchdogTimer; ///< 0x10116000
