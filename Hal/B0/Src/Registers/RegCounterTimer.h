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
//! @brief Counter_Timer_Registers Registers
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

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD
        uint32_t CPU0_CNTR_1_INT_MSK_CLR     :1;      ///<BIT [1] CPU0_CNTR_1_INT_MSK_CLR
        uint32_t CPU0_CNTR_2_INT_MSK_CLR     :1;      ///<BIT [2] CPU0_CNTR_2_INT_MSK_CLR
        uint32_t CPU0_CNTR_3_INT_MSK_CLR     :1;      ///<BIT [3] CPU0_CNTR_3_INT_MSK_CLR
        uint32_t CPU0_CNTR_4_INT_MSK_CLR     :1;      ///<BIT [4] CPU0_CNTR_4_INT_MSK_CLR
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD
    } b;
} ClearIntrMaskForCpu0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CNTR_1_EN                   :1;      ///<BIT [0] CNTR_1_EN
        uint32_t CNTR_1_ACT                  :1;      ///<BIT [1] CNTR_1_ACT
        uint32_t CNTR_1_MODE                 :2;      ///<BIT [3:2] CNTR_1_MODE
        uint32_t CNTR_1_TRIGGER_SRC          :4;      ///<BIT [7:4] CNTR_1_TRIGGER_SRC
        uint32_t CNTR_1_CLK_PRE              :8;      ///<BIT [15:8] CNTR_1_CLK_PRE
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} Counter1Control_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD
        uint32_t CPU0_CNTR_1_INT_MSK_SET     :1;      ///<BIT [1] CPU0_CNTR_1_INT_MSK_SET
        uint32_t CPU0_CNTR_2_INT_MSK_SET     :1;      ///<BIT [2] CPU0_CNTR_2_INT_MSK_SET
        uint32_t CPU0_CNTR_3_INT_MSK_SET     :1;      ///<BIT [3] CPU0_CNTR_3_INT_MSK_SET
        uint32_t CPU0_CNTR_4_INT_MSK_SET     :1;      ///<BIT [4] CPU0_CNTR_4_INT_MSK_SET
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD
    } b;
} SetIntrMaskForCpu0_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD_0                      :1;      ///<BIT [0] RSVD
        uint32_t CPU0_CNTR_1_INT_PEND        :1;      ///<BIT [1] CPU0_CNTR_1_INT_PEND
        uint32_t CPU0_CNTR_2_INT_PEND        :1;      ///<BIT [2] CPU0_CNTR_2_INT_PEND
        uint32_t CPU0_CNTR_3_INT_PEND        :1;      ///<BIT [3] CPU0_CNTR_3_INT_PEND
        uint32_t CPU0_CNTR_4_INT_PEND        :1;      ///<BIT [4] CPU0_CNTR_4_INT_PEND
        uint32_t RSVD_5_31                   :27;     ///<BIT [31:5] RSVD
    } b;
} IntrPendingStatusForCpu0_t;

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t GLBL_CNTR_EN                :1;      ///<BIT [0] GLBL_CNTR_EN
        uint32_t GLBL_CNTR_ACT               :1;      ///<BIT [1] GLBL_CNTR_ACT
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVD
        uint32_t GLBL_CNTR_CLK_PRE           :8;      ///<BIT [15:8] GLBL_CNTR_CLK_PRE
        uint32_t GLBL_CNTR_RST               :1;      ///<BIT [16] GLBL_CNTR_RST
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD
    } b;
} SocGlobalCounterControl_t;

typedef struct
{
    SocGlobalCounterControl_t socGlobalCounterControl;                      // 0x0 : Global_Counter_Control / SOC Global Counter Control
    uint32_t socGlobalCounterCurrentCountLow;                               // 0x4 : GLBL_CNTR_CURR_CNT_L / SOC Global Counter Current Count Low
    uint32_t socGlobalCounterCurrentCountHigh;                              // 0x8 : GLBL_CNTR_CURR_CNT_H / SOC Global Counter Current Count High
    uint8_t rsvdC[4];                                                       // 0xC : rsvd_c / rsvd_c
    Counter1Control_t counter1Control;                                      // 0x10 : Counter_1_Control / Counter 1 Control
    uint32_t counter1InitialCountCurrentCountLow;                           // 0x14 : CNTR_1_INIT_CURR_CNT_L / Counter 1 Initial Count_Current Count Low
    uint32_t counter1InitialCountCurrentCountHigh;                          // 0x18 : CNTR_1_INIT_CURR_CNT_H / Counter 1 Initial Count_Current Count High
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    Counter1Control_t counter2Control;                                      // 0x20 : Counter_2_Control / Counter 2 Control
    uint32_t counter2InitialCountCurrentCountLow;                           // 0x24 : CNTR_2_INIT_CURR_CNT_L / Counter 2 Initial Count_Current Count Low
    uint32_t counter2InitialCountCurrentCountHigh;                          // 0x28 : CNTR_2_INIT_CURR_CNT_H / Counter 2 Initial Count_Current Count High
    uint8_t rsvd2c[4];                                                      // 0x2C : rsvd_2c / rsvd_2c
    Counter1Control_t counter3Control;                                      // 0x30 : Counter_3_Control / Counter 3 Control
    uint32_t counter3InitialCountCurrentCountLow;                           // 0x34 : CNTR_3_INIT_CURR_CNT_L / Counter 3 Initial Count_Current Count Low
    uint32_t counter3InitialCountCurrentCountHigh;                          // 0x38 : CNTR_3_INIT_CURR_CNT_H / Counter 3 Initial Count_Current Count High
    uint8_t rsvd3c[4];                                                      // 0x3C : rsvd_3c / rsvd_3c
    Counter1Control_t counter4Control;                                      // 0x40 : Counter_4_Control / Counter 4 Control
    uint32_t counter4InitialCountCurrentCount;                              // 0x44 : CNTR_4_INIT_CURR_CNT_L / Counter 4 Initial Count_Current Count
    uint32_t counter4InitialCountCurrentCountHigh;                          // 0x48 : CNTR_4_INIT_CURR_CNT_H / Counter 4 Initial Count_Current Count High
    uint8_t rsvd4c[52];                                                     // 0x4C : rsvd_4c / rsvd_4c
    SetIntrMaskForCpu0_t setIntrMaskForCpu0[10];                            // 0x80 : Set_Interrupt_Mask_for_CPU_0 / Set Interrupt Mask for CPU 0
    uint8_t rsvdA8[24];                                                     // 0xA8 : rsvd_a8 / rsvd_a8
    ClearIntrMaskForCpu0_t clearIntrMaskForCpu0[10];                        // 0xC0 : Clear_Interrupt_Mask_for_CPU_0 / Clear Interrupt Mask for CPU 0
    uint8_t rsvdE8[24];                                                     // 0xE8 : rsvd_e8 / rsvd_e8
    IntrPendingStatusForCpu0_t intrPendingStatusForCpu0[10];                // 0x100 : Interrupt_Pending_Status_for_CPU_0 / Interrupt Pending Status for CPU 0
} CounterTimers_t;

COMPILE_ASSERT(offsetof(CounterTimers_t,socGlobalCounterControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,socGlobalCounterCurrentCountLow)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,socGlobalCounterCurrentCountHigh)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter1InitialCountCurrentCountLow)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter1InitialCountCurrentCountHigh)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter2InitialCountCurrentCountLow)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter2InitialCountCurrentCountHigh)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter3InitialCountCurrentCountLow)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter3InitialCountCurrentCountHigh)==0x38,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter4InitialCountCurrentCount)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(CounterTimers_t,counter4InitialCountCurrentCountHigh)==0x48,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile CounterTimers_t rCounterTimer; ///< 0x11020000
