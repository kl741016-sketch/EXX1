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
//! @brief NVME_STSM Registers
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
        uint32_t COUNTER_LO                  :8;      ///<BIT [7:0] Counter_lo
        uint32_t TIMER_LO                    :8;      ///<BIT [15:8] Timer_lo
        uint32_t COUNTER_HI                  :8;      ///<BIT [23:16] Counter_hi
        uint32_t TIMER_HI                    :8;      ///<BIT [31:24] Timer_hi
    } b;
} IntrAggrThrForFunction0And1_t;

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COUNTER_LO                  :8;      ///<BIT [7:0] Counter_lo
        uint32_t TIMER_LO                    :8;      ///<BIT [15:8] Timer_lo
        uint32_t COUNTER_HI                  :8;      ///<BIT [23:16] Counter_hi
        uint32_t TIMER_HI                    :8;      ///<BIT [31:24] Timer_hi
    } b;
} IntrAggrStatusForVector0And1_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALIDENTRYCNT               :4;      ///<BIT [3:0] ValidEntryCnt
        uint32_t STATUS                      :2;      ///<BIT [5:4] Status
        uint32_t RSVD_6_31                   :26;     ///<BIT [31:6] Reserved
    } b;
} StatusOfErrorReportFifo_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t FLUSHFIFO                   :1;      ///<BIT [0] FlushFIFO
        uint32_t RSVD_1_31                   :31;     ///<BIT [31:1] Reserved
    } b;
} ControlRegisterOfErrorReportFifo_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALIDBITS                   :4;      ///<BIT [3:0] ValidBits
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} ValidBitsOfIntrVectorGroup36_t;

/// @brief 0x160
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUSBIT                   :4;      ///<BIT [3:0] StatusBit
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} IntrStatusOfVectorGroup36_t;

/// @brief 0x210
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t COALESCINGDISABLE           :4;      ///<BIT [3:0] CoalescingDisable
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] Reserved
    } b;
} CoalscingDisableBitsOfIntrVectorGroup36_t;

/// @brief 0x230
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CURTIMESTAMP                :8;      ///<BIT [7:0] CurTimeStamp
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] Reserved
    } b;
} AggrMonitorRegister_t;

/// @brief 0x234
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MAXRETRY                    :3;      ///<BIT [2:0] MaxRetry
        uint32_t CACHEEN                     :1;      ///<BIT [3] CacheEn
        uint32_t AUTOCCBMCLREN               :1;      ///<BIT [4] AutoCcbmClrEn
        uint32_t AUTOCQFULLREPORTEN          :1;      ///<BIT [5] AutoCqFullReportEn
        uint32_t CCFIFOEN                    :1;      ///<BIT [6] CCFIFOEn
        uint32_t CCBMEN                      :1;      ///<BIT [7] CCBMEn
        uint32_t PORTEN                      :2;      ///<BIT [9:8] PortEn
        uint32_t AUTOCABMCLRWRDIS            :1;      ///<BIT [10] AutoCabmClrWrDis
        uint32_t STSM_CQ_INTR_MODE           :1;      ///<BIT [11] STSM_CQ_INTR_MODE
        uint32_t CCFIFOEN_FW                 :1;      ///<BIT [12] CCFIFOEn_FW
        uint32_t RSVD_13_30                  :18;     ///<BIT [30:13] Reserved
        uint32_t INT_MSK_DIS                 :1;      ///<BIT [31] INT_MSK_DIS
    } b;
} ControlRegister0_t;

/// @brief 0x238
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SELECT0                     :4;      ///<BIT [3:0] Select0
        uint32_t SELECT1                     :4;      ///<BIT [7:4] Select1
        uint32_t SELECT2                     :4;      ///<BIT [11:8] Select2
        uint32_t SELECT3                     :4;      ///<BIT [15:12] Select3
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} MonitorSignaSelect_t;

typedef struct
{
    uint8_t rsvd15015000[16];                                               // 0x0 :  / 
    uint32_t readPortOfErrorReportFifo;                                     // 0x10 : ErrRptFifoRdPort / Read Port of Error Report FIFO
    StatusOfErrorReportFifo_t statusOfErrorReportFifo;                      // 0x14 : ErrRptStatus / Status Of Error Report FIFO
    ControlRegisterOfErrorReportFifo_t controlRegisterOfErrorReportFifo;    // 0x18 : ErrRptFifoCtrl / Control Register of Error Report FIFO
    uint8_t rsvd1c[4];                                                      // 0x1C : rsvd_1c / rsvd_1c
    uint32_t ivValidBits[36];                                               // 0x20 - 0xAF : Valid Bits of Intr Vector Group 0
    ValidBitsOfIntrVectorGroup36_t validBitsOfIntrVectorGroup36;            // 0xB0 : IntVectValid36 / Valid Bits of Interrupt Vector Group 36
    uint8_t rsvdB4[28];                                                     // 0xB4 : rsvd_b4 / rsvd_b4
    uint32_t intrStatusBits[36];                                            // 0xD0 - 0xCF: Intr Status of Vector Group 0
    IntrStatusOfVectorGroup36_t intrStatusOfVectorGroup36;                  // 0x160 : IrqStatus36 / Interrupt Status of Vector Group 36
    uint8_t rsvd164[28];                                                    // 0x164 : rsvd_164 / rsvd_164
    uint32_t ivCoalescingDisable[36];                                         ///< 0x180 - 0x20C: Coalscing Disable Bits of Intr Vector Group 0
    CoalscingDisableBitsOfIntrVectorGroup36_t coalscingDisableBitsOfIntrVectorGroup36;// 0x210 : CoalescingDisable36 / Coalscing Disable Bits of Interrupt Vector Group 36
    uint8_t rsvd214[28];                                                    // 0x214 : rsvd_214 / rsvd_214
    AggrMonitorRegister_t aggrMonitorRegister;                              // 0x230 : TimeStamp / Aggregation Monitor Register
    ControlRegister0_t controlRegister0;                                    // 0x234 : CtrlReg0 / Control Register0
    MonitorSignaSelect_t monitorSignaSelect;                                // 0x238 : MonSel / Monitor Signa Select
    uint8_t rsvd23c[4];                                                     // 0x23C : rsvd_23c / rsvd_23c
    IntrAggrThrForFunction0And1_t intrAggrThrForFunction0And1[32];          // 0x240 : IntAggreThre_1_0 / Interrupt Aggregation Threshold for Function 0 and 1
    uint8_t rsvd2c0[576];                                                   // 0x2C0 : rsvd_2c0 / rsvd_2c0
    IntrAggrStatusForVector0And1_t intrAggrStatusForVector0And1[578];       // 0x500 : IntAggreSts_1_0 / Interrupt Aggregation Status for Vector 0 and 1
} NvmeStsm_t;

COMPILE_ASSERT(offsetof(NvmeStsm_t,readPortOfErrorReportFifo)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeStsm_t,statusOfErrorReportFifo)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeStsm_t,controlRegisterOfErrorReportFifo)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeStsm_t,aggrMonitorRegister)==0x230,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeStsm_t,controlRegister0)==0x234,"check register structure offset");
COMPILE_ASSERT(offsetof(NvmeStsm_t,monitorSignaSelect)==0x238,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile NvmeStsm_t rNvmeStsm; ///< 0x15015000
extern volatile NvmeStsm_t rNvmeStsmFpp; ///< 0xF5015000
