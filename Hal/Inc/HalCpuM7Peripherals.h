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
//! @file   HalCpuM7Peripherals.h
//! @brief  The CPU Peripherals module APIs header file.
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
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "ArmIntrinsics.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define CPU_M7_NVIC_INTR_REGS_NUM    (8)
#define CPU_M7_NVIC_IPR_REGS_NUM     (60)

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
///  System auxiliary control block
///  @brief 0xE000E008 : System Auxiliary Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000E008_1_0_RSVD                     : 2;         ///<BIT [1:0]Reserved.
        uint32_t DISFOLD                                : 1;         ///<BIT [2]  Normal operation.
        uint32_t RE000E008_9_3_RSVD                     : 7;         ///<BIT [9:3]Reserved..
        uint32_t FPEXCODIS                              : 1;         ///<BIT [10] Disables FPU exception outputs.
        uint32_t DISRAMODE                              : 1;         ///<BIT [11] Disables dynamic read allocate mode for Write-Back Write-Allocate memory regions.
        uint32_t DISITMATBFLUSH                         : 1;         ///<BIT [12] Disables ITM and DWT ATB flush.
        uint32_t DISBTACREAD                            : 1;         ///<BIT [13] BTAC is not used and only static branch prediction can occur.
        uint32_t DISBTACALLOC                           : 1;         ///<BIT [14] No new entries are allocated in Branch Target Address Cache (BTAC), but existing entries can be updated.
        uint32_t DISCRITAXIRUR                          : 1;         ///<BIT [15] Disables critical AXI Read-Under-Read.
        uint32_t DISDI_VFP_CH0                          : 1;         ///<BIT [16] Direct branches in channel 0.
        uint32_t DISDI_IMM_CH0                           :1;         ///<BIT [17] Indirect branches, but not loads to PC in channel 0.
        uint32_t DISDI_LD_CH0                           : 1;         ///<BIT [18] Loads to PC in channel 0.
        uint32_t DISDI_INDIRECT_BRANCH_CH0              : 1;         ///<BIT [19] Integer MAC and MUL in channel 0.
        uint32_t DISDI_DIRECT_BRANCH_CH0                : 1;         ///<BIT [20] VFP in channel 0.
        uint32_t DISISS_VFP_CH1                         : 1;         ///<BIT [21] Direct branches in channel 1.
        uint32_t DISISS_IMM_CH1                         : 1;         ///<BIT [22] Indirect branches, but not loads to PC in channel 1.
        uint32_t DISISS_LD_CH1                          : 1;         ///<BIT [23] Loads to PC in channel 1.
        uint32_t DISISS_INDIRECT_BRANCH_CH1             : 1;         ///<BIT [24] Integer MAC and MUL in channel 1.
        uint32_t DISISS_DIRECT_BRANCH_CH1               : 1;         ///<BIT [25] VFP in channel 1.
        uint32_t DISDYNADD                              : 1;         ///<BIT [26] Disables dynamic allocation of ADD and SUB instructions.
        uint32_t DISCRITAXIRUW                          : 1;         ///<BIT [27] Disable critical AXI read-under-write.
        uint32_t DISFPUISSOPT                           : 1;         ///<BIT [28] Normal operation.
        uint32_t RE000E008_32_29_RSVD                   : 3;         ///<BIT [31:29] Reserved.
    } b;
} Actlr_t;

/// @brief 0xE000E008-0xE000E00F : System Auxiliary Control Block
typedef struct
{
    Actlr_t actlr;                                                    ///< 0xE000E008 : Auxiliary Control Register.
    uint32_t reserved;                                                ///< 0xE000E00C : reserved.
} SysAuxCtrlM7_t;

///  System timer
///  @brief 0xE000E010 : SysTick Control and Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                                 : 1;         ///<BIT [0]    Enables the counter.
        uint32_t TICKINT                            : 1;         ///<BIT [1]    Enables SysTick exception request.
        uint32_t CLKSOURCE                          : 1;         ///<BIT [2]    Indicates the clock source.
        uint32_t RE000E010_15_3_RSVD                : 13;        ///<BIT [15:3] Reserved.
        uint32_t COUNTFLAG                          : 1;         ///<BIT [16]   Returns 1 if timer counted to 0 since last time this was read
        uint32_t RE000E010_31_17_RSVD               : 15;        ///<BIT [31:17]Reserved.
    } b;
} Scsr_t;

///  @brief 0xE000E014 : SysTick Reload Value Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RELOAD                             : 24;         ///<BIT [23:0] Value to load into the SYST_CVR register.
        uint32_t RE000E014_31_24_RSVD               : 8;          ///<BIT [31:24]Reserved.
    } b;
} Srvr_t;

///  @brief 0xE000E018 : SysTick Current Value Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CURRENT                            : 24;         ///<BIT [23:0] Reads return the current value of the SysTick counter.
        uint32_t RE000E018_31_24_RSVD               : 8;          ///<BIT [31:24]Reserved.
    } b;
} Scvr_t;

///  @brief 0xE000E01C : SysTick Calibration Value Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TENMS                            : 24;         ///<BIT [23:0] Reload value for 10ms (100Hz) timing, subject to system clock skew errors. If the value reads as zero, the calibration value is not known.
        uint32_t RE000E01C_29_24_RSVD             : 6;          ///<BIT [29:24]Reserved.
        uint32_t SKEW                             : 1;          ///<BIT [30]   Indicates whether the TENMS value is exact.
        uint32_t NOREF                            : 1;          ///<BIT [31]   Indicates whether the device provides a reference clock to the processor.
    } b;
} Scalibr_t;

/// @brief 0xE000E010-0xE000E01F : System timer unit
typedef struct
{
    Scsr_t scsr;                                                ///<0xE000E010:SYST_CSR
    Srvr_t srvr;                                                ///<0xE000E014:SYST_RVR
    Scvr_t scvr;                                                ///<0xE000E018:SYST_CVR
    Scalibr_t scalibr;                                          ///<0xE000E01C:SYST_CALIB
} SystemTimerM7_t;

/// Nested Vectored Interrupt Controller
/// @brief 0xE000E100-0xE000E4EF : Vectored Interrupt Controller
typedef struct {
    uint32_t SET_ENABLE_BITS[CPU_M7_NVIC_INTR_REGS_NUM];         ///< 0xE000E100 - 0xE000E11F
    uint32_t RSVD0[24];                                          ///< 0xE000E120 - 0xE000E17F
    uint32_t CLR_ENABLE_BITS[CPU_M7_NVIC_INTR_REGS_NUM];         ///< 0xE000E180 - 0xE000E19F
    uint32_t RSVD1[24];                                          ///< 0xE000E1A0 - 0xE000E1FF
    uint32_t SET_PENDING_BITS[CPU_M7_NVIC_INTR_REGS_NUM];        ///< 0xE000E200 - 0xE000E21F
    uint32_t RSVD2[24];                                          ///< 0xE000E220 - 0xE000E27F
    uint32_t CLR_PENDING_BITS[CPU_M7_NVIC_INTR_REGS_NUM];        ///< 0xE000E280 - 0xE000E29F
    uint32_t RSVD3[24];                                          ///< 0xE000E2A0 - 0xE000E2FF
    uint32_t GET_ACTIVE_BITS[CPU_M7_NVIC_INTR_REGS_NUM];         ///< 0xE000E300 - 0xE000E31F
    uint32_t RSVD4[56];                                          ///< 0xE000E320 - 0xE000E3FF
    uint32_t PRIORITY_BITS[CPU_M7_NVIC_IPR_REGS_NUM];            ///< 0xE000E400 - 0xE000E4EF
}Nvic_t;

///  System control block
///  @brief 0xE000ED00 : CPUID Base Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t Revision                                : 4;        ///<BIT [3:0] Revision number.
        uint32_t PartNo                                  : 12;       ///<BIT [15:4] Part number of the processor.
        uint32_t Constant                                : 4;        ///<BIT [19:16] Reads as 0xF.
        uint32_t Variant                                 : 4;        ///<BIT [23:20] Variant number.
        uint32_t Implementer                             : 8;        ///<BIT [31:24] Implementer code.
    } b;
} Cpuidr_t;

///  @brief 0xE000ED04 : Interrupt Control and State Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VECTACTIVE                              : 9;        ///<BIT [8:0] Contains the active exception number.
        uint32_t RSVD0                                   : 2;        ///<BIT [10:9] Reserved..
        uint32_t RETTOBASE                               : 1;        ///<BIT [11] Indicates whether there are preempted active exceptions.
        uint32_t VECTPENDING                             : 9;        ///<BIT [20:12] Indicates the exception number of the highest priority pending enabled exception.
        uint32_t RSVD1                                   : 1;        ///<BIT [21] Reserved.
        uint32_t ISRPENDING                              : 1;        ///<BIT [22] Interrupt pending flag, excluding NMI and Faults.
        uint32_t RSVD2                                   : 1;        ///<BIT [23] This bit is reserved for Debug use and reads-as-zero when the processor is not in Debug.
        uint32_t RSVD3                                   : 1;        ///<BIT [24] Reserved..
        uint32_t PENDSTCLR                               : 1;        ///<BIT [25] SysTick exception clear-pending bit..
        uint32_t PENDSTSET                               : 1;        ///<BIT [26] SysTick exception set-pending bit..
        uint32_t PENDSVCLR                               : 1;        ///<BIT [27] PendSV clear-pending bit.
        uint32_t PENDSVSET                               : 1;        ///<BIT [28] PendSV set-pending bit.
        uint32_t RSVD4                                   : 2;        ///<BIT [30:29] Reserved.
        uint32_t NMIPENDSET                              : 1;        ///<BIT [31] NMI set-pending bit.
    } b;
} Icsr_t;

///  @brief 0xE000ED08 : Vector Table Offset Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD0                                   : 7;        ///<BIT [6:0] Reserved..
        uint32_t TBLOFF                                  : 25;       ///<BIT [31:7] Vector table base offset field
    } b;
} Vtor_t;

///  @brief 0xE000ED0C : Application Interrupt and Reset Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VECTRESET                               : 1;        ///<BIT [0] Reserved for Debug use.
        uint32_t VECTCLRACTIVE                           : 1;        ///<BIT [1] Reserved for Debug use.
        uint32_t SYSRESETREQ                             : 1;        ///<BIT [2] System reset request bit setting is implementation defined.
        uint32_t RSVD0                                   : 5;        ///<BIT [7:3] Reserved.
        uint32_t PRIGROUP                                : 3;        ///<BIT [10:8] Interrupt priority grouping field.
        uint32_t RSVD1                                   : 4;        ///<BIT [14:11] Reserved.
        uint32_t ENDIANNESS                              : 1;        ///<BIT [15] Data endianness bit setting is implementation defined.
        uint32_t VECTKEY                                 : 16;        ///<BIT [31:16] Register key.
    } b;
} Aircr_t;

///  @brief 0xE000ED10 : System Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD0                                   : 1;        ///<BIT [0] Reserved..
        uint32_t SLEEPONEXIT                             : 1;        ///<BIT [1] Indicates sleep-on-exit when returning from Handler mode to Thread mode.
        uint32_t SLEEPDEEP                               : 1;        ///<BIT [2] Controls whether the processor uses sleep or deep sleep as its low power mode.
        uint32_t RSVD1                                   : 1;        ///<BIT [3] Reserved.
        uint32_t SEVONPEND                               : 1;        ///<BIT [4] Send Event on Pending bit:.
        uint32_t RSVD2                                   : 27;        ///<BIT [31:5] Reserved.
    } b;
} Scr_t;

///  @brief 0xE000ED14 : Configuration and Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NONBASETHRDENA                          : 1;         ///<BIT [0] Indicates how the processor enters Thread mode.
        uint32_t USERSETMPEND                            : 1;         ///<BIT [1] Enables unprivileged software access to the STIR.
        uint32_t RE000ED14_2_2_RSVD                      : 1;         ///<BIT [2] Reserved.
        uint32_t UNALIGN_TRP                             : 1;         ///<BIT [3] Enables unaligned access traps.
        uint32_t DIV_0_TRP                               : 1;         ///<BIT [4] Enables faulting or halting when the processor executes an SDIV or UDIV instruction with a divisor of 0.
        uint32_t RE000ED14_7_5_RSVD                      : 3;         ///<BIT [7:5] Reserved.
        uint32_t BFHFNMIGN                               : 1;         ///<BIT [8] Enables handlers with priority -1 or -2 to ignore data BusFaults caused by load and store instructions..
        uint32_t STKALIGN                                : 1;         ///<BIT [9] Always reads-as-one. It indicates stack alignment on exception entry is 8-byte aligned.
        uint32_t RE000ED14_15_10_RSVD                    : 6;         ///<BIT [15:10] Reserved.
        uint32_t DC                                      : 1;         ///<BIT [16] Enables L1data cache. This bit is optional.
        uint32_t IC                                      : 1;         ///<BIT [17] Enables L1 instruction cache. This bit is optional.
        uint32_t BP                                      : 1;         ///<BIT [18] Always reads-as-one. It indicates branch prediction is enabled.
        uint32_t RE000ED14_31_19_RSVD                    : 13;        ///<BIT [31:19] Reserved.
    } b;
} Ccr_t;

///  @brief 0xE000ED18 : System Handler Priority Register 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRI_4                                   : 8;        ///<BIT [7:0] Priority of system handler 4..
        uint32_t PRI_5                                   : 8;        ///<BIT [15:8] Priority of system handler 5.
        uint32_t PRI_6                                   : 8;        ///<BIT [23:16] Priority of system handler 6.
        uint32_t PRI_7                                   : 8;        ///<BIT [31:24] Reserved.
    } b;
} Shpr1_t;

///  @brief 0xE000ED1C : System Handler Priority Register 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD0                                   : 24;       ///<BIT [23:0] Reserved.
        uint32_t PRI_11                                  : 8;        ///<BIT [31:24] Priority of system handler 11.
    } b;
} Shpr2_t;

///  @brief 0xE000ED20 : System Handler Priority Register 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RSVD0                                   : 16;       ///<BIT [15:0] Reserved.
        uint32_t PRI_14                                  : 8;        ///<BIT [23:16] Priority of system handler 14.
        uint32_t PRI_15                                  : 8;        ///<BIT [31:24] Priority of system handler 15.
    } b;
} Shpr3_t;

///  @brief 0xE000ED24 : System Handler Control and State Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEMFAULTACT                             : 1;        ///<BIT [0] MemManage exception active bit, reads as 1 if exception is active.
        uint32_t BUSFAULTACT                             : 1;        ///<BIT [1] BusFault exception active bit, reads as 1 if exception is active.
        uint32_t RSVD0                                   : 1;        ///<BIT [2] Reserved.
        uint32_t USGFAULTACT                             : 1;        ///<BIT [3] UsageFault exception active bit, reads as 1 if exception is active.
        uint32_t RSVD1                                   : 3;        ///<BIT [6:4] Reserved.
        uint32_t SVCALLACT                               : 1;        ///<BIT [7] SVCall active bit, reads as 1 if SVC call is active.
        uint32_t MONITORACT                              : 1;        ///<BIT [8] Debug monitor active bit, reads as 1 if Debug monitor is active.
        uint32_t RSVD2                                   : 1;        ///<BIT [9] Reserved.
        uint32_t PENDSVACT                               : 1;        ///<BIT [10] PendSV exception active bit, reads as 1 if exception is active.
        uint32_t SYSTICKACT                              : 1;        ///<BIT [11] SysTick exception active bit, reads as 1 if exception is active.
        uint32_t USGFAULTPENDED                          : 1;        ///<BIT [12] UsageFault exception pending bit, reads as 1 if exception is pending.
        uint32_t MEMFAULTPENDED                          : 1;        ///<BIT [13] MemManage exception pending bit, reads as 1 if exception is pending.
        uint32_t BUSFAULTPENDED                          : 1;        ///<BIT [14] BusFault exception pending bit, reads as 1 if exception is pending.
        uint32_t SVCALLPENDED                            : 1;        ///<BIT [15] SVCall pending bit, reads as 1 if exception is pending.
        uint32_t MEMFAULTENA                             : 1;        ///<BIT [17] MemManage enable bit, set to 1 to enable.
        uint32_t BUSFAULTENA                             : 1;        ///<BIT [17] BusFault enable bit, set to 1 to enable.
        uint32_t USGFAULTENA                             : 1;        ///<BIT [18] UsageFault enable bit, set to 1 to enable.
        uint32_t RSVD3                                   : 13;       ///<BIT [31:19] Reserved.
    } b;
} Shcsr_t;

///  @brief 0xE000ED28 : Configurable Fault Status Register
typedef union
{
    uint32_t all;
    struct
    {
        union
        {
            uint8_t value;
            struct
            {
                uint8_t IACCVIOL                         : 1;          ///BIT [0] Instruction access violation.
                uint8_t DACCVIOL                         : 1;          ///BIT [1] Data access violation.
                uint8_t RESERVED_2_2_RSVD                : 1;          ///BIT [2] Reserved.
                uint8_t MUNSTKERR                        : 1;          ///BIT [3] A derived MemManage fault occurred on exception return.
                uint8_t MSTKERR                          : 1;          ///BIT [4] A derived MemManage fault occurred on exception entry.
                uint8_t MLSPERR                          : 1;          ///BIT [5] A MemManage fault occurred during FP lazy state preservation.
                uint8_t RESERVED_6_6_RSVD                : 1;          ///BIT [6] Reserved.
                uint8_t MMARVALID                        : 1;          ///BIT [7] MMFAR has valid contents.
            } b1;
        } mfsr;

        union
        {
            uint8_t value;
            struct
            {
                uint8_t IBUSERR                          : 1;          ///BIT [8] A bus fault on an instruction prefetch has occurred.
                uint8_t PRECISERR                        : 1;          ///BIT [9] A precise data access error has occurred.
                uint8_t IMPREISERR                       : 1;          ///BIT [10] Imprecise data access error has occurred.
                uint8_t UNSTKERR                         : 1;          ///BIT [11] A derived bus fault has occurred on exception return.
                uint8_t STKERR                           : 1;          ///BIT [12] A derived bus fault has occurred on exception entry.
                uint8_t LSPERR                           : 1;          ///BIT [13] A bus fault occurred during FP lazy state preservation.
                uint8_t RESERVED_14_14_RSVD              : 1;          ///BIT [14] Reserved.
                uint8_t BFARVALID                        : 1;          ///BIT [15] BFAR has valid contents.
            } b1;
        } bfsr;

        union
        {
            uint16_t value;
            struct
            {
                uint16_t UNDEFINSTR                      : 1;          ///BIT [16] The processor has attempted to execute an undefined instruction.
                uint16_t INVSTATE                        : 1;          ///BIT [17] Instruction executed with invalid EPSR.T or EPSR.IT field.
                uint16_t INVPC                           : 1;          ///BIT [18] An integrity check error has occurred on EXC_RETURN.
                uint16_t NOCP                            : 1;          ///BIT [19] A coprocessor access error has occurred.
                uint16_t RESERVED_23_20_RSVD             : 4;          ///BIT [23:20] Reserved.
                uint16_t UNALIGNED                       : 1;          ///BIT [24] Unaligned access error has occurred.
                uint16_t DIVBYZERO0                      : 1;          ///BIT [25] Divide by zero error has occurred.
                uint16_t RESERVED_31_26_RSVD             : 6;          ///BIT [31:26] Reserved.
            } b1;
        } ufsr;
    } b;
} Cfsr_t;

///  @brief 0xE000ED2C : HardFault Status Register
typedef union
{
    uint32_t all;
    struct
    {
        uint32_t RESERVED_0_0_RSVD                       : 1;         ///<BIT [0] Reserved.
        uint32_t VECTTBL                                 : 1;         ///<BIT [1] Indicates when a fault has occurred because of a vector table read error on exception.
        uint32_t RESERVED_29_2_RSVD                      : 28;        ///<BIT [29:2] Reserved.
        uint32_t FORCED                                  : 1;         ///<BIT [30] Indicates that a fault with configurable priority has been escalated to a HardFault exception.
        uint32_t DEBUGEVT                                : 1;         ///<BIT [31] Indicates when a Debug event has occurred.
    } b;
} Hfsr_t;

///  @brief 0xE000ED34 : MemManage Fault Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRESS                                 : 32;        ///<BIT [31:0] When the MMARVALID bit of the MMFSR is set to 1, this field holds the address of the location that generated the MemManage fault.
    } b;
}Mmfar_t;

///  @brief 0xE000ED38 : BusFault Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ADDRESS                                 : 32;        ///<BIT [31:0] When the BFARVALID bit of the BFSR is set to 1, this field holds the address of the location that generated the BusFault.
    } b;
}Bfar_t;

/// @brief 0xE000ED00-0xE000ED3F : System Control Block Register
typedef struct
{
    Cpuidr_t cpuid;                                                   ///< 0xE000ED00 : CPUID Base Register
    Icsr_t icsr;                                                      ///< 0xE000ED04 : Interrupt Control and State Register
    Vtor_t vtor;                                                      ///< 0xE000ED08 : Vector Table Offset Register
    Aircr_t aircr;                                                    ///< 0xE000ED0C : Application Interrupt and Reset Control Register
    Scr_t scr;                                                        ///< 0xE000ED10 : System Control Register
    Ccr_t ccr;                                                        ///< 0xE000ED14 : Configuration and Control Register
    Shpr1_t shpr1;                                                    ///< 0xE000ED18 : System Handler Priority Register 1
    Shpr2_t shpr2;                                                    ///< 0xE000ED1C : System Handler Priority Register 2
    Shpr3_t shpr3;                                                    ///< 0xE000ED20 : System Handler Priority Register 3
    Shcsr_t shcsr;                                                    ///< 0xE000ED24 : System Handler Control and State Register
    Cfsr_t cfsr;                                                      ///< 0xE000ED28 : Configurable Fault Status Register
    Hfsr_t hfsr;                                                      ///< 0xE000ED2C : HardFault Status Register
    uint32_t dfsr;                                                    ///< 0xE000ED30 : Debug Fault Status Register
    Mmfar_t mmfar;                                                    ///< 0xE000ED34 : MemManage Fault Address Register
    Bfar_t bfar;                                                      ///< 0xE000ED38 : BusFault Address Register
    uint32_t afsr;                                                    ///< 0xE000ED3C : Auxiliary Fault Status Register not implemented
} SysCtrlM7_t;

///  @brief 0xE000EF00 : Software Trigger Interrupt Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t INTID                      : 8;         ///<BIT [7:0]  Interrupt ID of the interrupt to trigger, in the range 0-239.
        uint32_t RE000EF00_31_8_RSVD        : 24;        ///<BIT [31:8] Reserved.
    } b;
} Stir_t;

///  Processor features
///  @brief 0xE000ED78 : Cache Level ID Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CL1ICache                : 1;         ///<BIT [0]  instruction cache is or not implemented.
        uint32_t CL1DCache                : 1;         ///<BIT [1]  Data cache is or not implemented.
        uint32_t CL1Cache                 : 1;         ///<BIT [2]  Indicates no unified cache at CL1.
        uint32_t CL2                      : 3;         ///<BIT [5:3]  No cache at CL 2.
        uint32_t CL3                      : 3;         ///<BIT [8:6]  No cache at CL 3.
        uint32_t CL4                      : 3;         ///<BIT [11:9] No cache at CL 4.
        uint32_t CL5                      : 3;         ///<BIT [14:12]No cache at CL 5.
        uint32_t CL6                      : 3;         ///<BIT [17:15]No cache at CL 6.
        uint32_t CL7                      : 3;         ///<BIT [20:18]No cache at CL 7.
        uint32_t LoUIS                    : 3;         ///<BIT [23:21]RAZ.
        uint32_t LoC                      : 3;         ///<BIT [26:24]Level of Coherency.
        uint32_t LoU                      : 3;         ///<BIT [29:27]Level of Unification.
        uint32_t RE000ED78_31_30_RSVD     : 2;         ///<BIT [31:30] Reserved.
    } b;
} Clidr_t;

///  @brief 0xE000ED7C : Cache Type Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IminLine                 : 3;         ///<BIT [3:0]   Smallest cache line of all the instruction caches under the control of the processor
        uint32_t RE000ED7C_13_4_RSVD     : 10;         ///<BIT [13:4]  Reserved.
        uint32_t RE000ED7C_15_14_RSVD     : 2;         ///<BIT [15:14] Reserved.
        uint32_t DMinLine                 : 4;         ///<BIT [19:16] Smallest cache line of all the data and unified caches under the core control
        uint32_t ERG                      : 4;         ///<BIT [23:20] Exclusives Reservation Granule.
        uint32_t CWG                      : 4;         ///<BIT [27:24] Cache Writeback Granule.
        uint32_t RE000ED7C_28_28_RSVD     : 1;         ///<BIT [28] Reserved.
        uint32_t Format                   : 3;         ///<BIT [31:29]Register format.
    } b;
} Ctr_t;

///  @brief 0xE000ED80 : Cache Size ID Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LineSize                : 3;          ///<BIT [2:0]   Indicates the number of words in each cache line.
        uint32_t Associativity           : 10;         ///<BIT [12:3]  Indicates the number of ways.
        uint32_t NumSets                 : 15;         ///<BIT [27:13] Indicates the number of sets.
        uint32_t WA                      : 1;          ///<BIT [28]    Indicates support available for write allocation.
        uint32_t RA                      : 1;          ///<BIT [29]    Indicates support available for read allocation.
        uint32_t WB                      : 1;          ///<BIT [30]    Indicates support available for Write-Back.
        uint32_t WT                      : 1;          ///<BIT [31]    Indicates support available for Write-Through.
    } b;
} Ccsidr_t;

///  @brief 0xE000ED84 : Cache Size Selection Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t InD                     : 1;          ///<BIT [0]   Enables selection of instruction or data cache.
        uint32_t Level                   : 3;          ///<BIT [3:1] Identifies the cache level selected.
        uint32_t RE000ED84_31_4_RSVD     : 28;         ///<BIT [31:4]Reserved.
    } b;
} Csselr_t;

/// @brief 0xE000ED78-0xE000ED87 : Processor features
typedef struct
{
    Clidr_t clidr;                                     ///< 0xE000ED78 : CLIDR
    Ctr_t ctr;                                         ///< 0xE000ED7C : CTR
    Ccsidr_t ccsidr;                                   ///< 0xE000ED80 : CCSIDR
    Csselr_t csselr;                                   ///< 0xE000ED84 : CSSELR
} ProcessorFeatrueM7_t;

/// Memory Protection Unit
/// @brief 0xE000ED90 MPU type register
typedef union
{
    uint32_t all;                       ///< All bits.
    struct
    {
        uint32_t SEPARATE                   :1;           ///<BIT [0]Indicates support for unified or separate instruction and date memory maps.
        uint32_t RE000ED90_7_1_RSVD         :7;           ///<BIT [7:1]Reserved.
        uint32_t DREGION                    :8;           ///<BIT [15:8]Indicates the number of supported MPU data regions depending on your implementation.
        uint32_t IREGION                    :8;           ///<BIT [23:16]Indicates the number of supported MPU instruction regions.
        uint32_t RE000ED90_31_24_RSVD       :8;           ///<BIT [31:24]Reserved.
    } b;
} MpuTyper_t;

/// @brief 0xE000ED94 MPU Control Register
typedef union
{
    uint32_t all;                       ///< All bits.
    struct
    {
        uint32_t EN                         : 1;    ///<BIT [0]Enables the MPU.
        uint32_t HFNMIENA                   : 1;    ///<BIT [1]Enables the operation of MPU during hard fault, NMI, and FAULTMASK handlers.
        uint32_t PRIVDEFENA                 : 1;    ///<BIT [2]Enables privileged software access to the default memory map.
        uint32_t RE000ED94_31_3_RSVD        :29;    ///<BIT [31:3]Reserved.
    } b;
} MpuCtrlr_t;

/// @brief 0xE000ED98 MPU Region Number Register
typedef union
{
    uint32_t all;                       ///< All bits.
    struct
    {
        uint32_t REGION                     : 8;    ///<BIT [7:0]Indicates the MPU region referenced by the MPU_RBAR and MPU_RASR registers.
        uint32_t RE000ED98_31_9_RSVD        :24;    ///<BIT [31:8]Reserved.
    } b;
} MpuRnr_t;

/// @brief 0xE000ED9C MPU Region Base Address Register
typedef union
{
    uint32_t all;                       ///< All bits.
    struct
    {
        uint32_t REGION                     : 4;    ///<BIT [3:0]MPU region field.
        uint32_t VALID                      : 1;    ///<BIT [4]MPU Region Number valid bit.
        uint32_t ADDR                       :27;    ///<BIT [31:5]Region base address field.
    } b;
} MpuRbar_t;

/// @brief 0xE000EDA0 MPU Region Attribute and Size Register
typedef union
{
    uint32_t all;                       ///< All bits.
    struct
    {
        uint32_t EN                         : 1;    ///<BIT [0]Region enable bit.
        uint32_t SIZE                       : 5;    ///<BIT [5:1]Specifies the size of the MPU protection region.
        uint32_t RE000EDA0_7_6_RSVD         : 2;    ///<BIT [7:6]Reserved.
        uint32_t SRD                        : 8;    ///<BIT [15:8]Subregion disable bits. For each bit in this field.
        uint32_t B                          : 1;    ///<BIT [16]Memory access attributes.
        uint32_t C                          : 1;    ///<BIT [17]Memory access attributes.
        uint32_t S                          : 1;    ///<BIT [18]Shareable bit
        uint32_t TEX                        : 3;    ///<BIT [21:19]Memory access attributes.
        uint32_t RE000EDA0_23_22_RSVD       : 2;    ///<BIT [23:22]Reserved.
        uint32_t AP                         : 3;    ///<BIT [26:24]Access permission field.
        uint32_t RE000EDA0_27_27_RSVD       : 1;    ///<BIT [27]Reserved.
        uint32_t XN                         : 1;    ///<BIT [28]Instruction access disable bit.
        uint32_t RE000EDA0_31_29_RSVD       : 3;    ///<BIT [31:29]Reserved.
    } b;
} MpuRasr_t;

/// @brief 0xE000ED90-0xE000EDBB : Memory Protection Unit
typedef struct
{
    MpuTyper_t mpuType;                                 ///<0xE000ED90:MPU_TYPE
    MpuCtrlr_t mpuCtrl;                                 ///<0xE000ED94:MPU_CTRL
    MpuRnr_t  mpuRnr;                                   ///<0xE000ED98:MPU_RNR
    MpuRbar_t mpuRbar;                                  ///<0xE000ED9C:MPU_RBAR
    MpuRasr_t mpuRasr;                                  ///<0xE000EDA0:MPU_RASR

    MpuRbar_t mpuRbarAlias1;                            ///<0xE000EDA4:MPU_RBAR_A1
    MpuRasr_t mpuRasrAlias1;                            ///<0xE000EDA8:MPU_RASR_A1
    MpuRbar_t mpuRbarAlias2;                            ///<0xE000EDAC:MPU_RBAR_A2
    MpuRasr_t mpuRasrAlias2;                            ///<0xE000EDB0:MPU_RASR_A2
    MpuRbar_t mpuRbarAlias3;                            ///<0xE000EDB4:MPU_RBAR_A3
    MpuRasr_t mpuRasrAlias3;                            ///<0xE000EDB8:MPU_RASR_A3
} MpuM7_t;

///  Floating Point Unit
///  @brief 0xE000EF30 : Coprocessor Access Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000ED88_19_0_RSVD     : 20;         ///<BIT [19:0]  Reserved.
        uint32_t CP10                    : 2;          ///<BIT [21:20] Access privileges for coprocessor10.
        uint32_t CP11                    : 2;          ///<BIT [23:22] Access privileges for coprocessor11.
        uint32_t RE000ED88_31_24_RSVD    : 8;          ///<BIT [31:24]Reserved.
    } b;
} Cpacr_t;

///  @brief 0xE000EF34 : Floating-point Context Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t LSPACT                  : 1;          ///<BIT [0] Lazy state preservation is or not active
        uint32_t USER                    : 1;          ///<BIT [1] Privilege level was or not user when the floating-point stack frame was allocated
        uint32_t RE000EF34_2_2_RSVD      : 1;          ///<BIT [2] Reserved.
        uint32_t THREAD                  : 1;          ///<BIT [3] Mode was or not Thread Mode when the floating-point stack frame was allocated.
        uint32_t HFRDY                   : 1;          ///<BIT [4] Priority did or not permit setting the HardFault handler to the pending state when the floating-point stack frame was allocated.
        uint32_t MMRDY                   : 1;          ///<BIT [5] MemManage is disabled or enable
        uint32_t BFRDY                   : 1;          ///<BIT [6] BusFault is disabled or enable.
        uint32_t RE000EF34_7_7_RSVD      : 1;          ///<BIT [7] Reserved.
        uint32_t MONRDY                  : 1;          ///<BIT [8] DebugMonitor is disabled or enable.
        uint32_t RE000EF34_29_9_RSVD     : 21;         ///<BIT [29:9] Reserved
        uint32_t LSPEN                   : 1;          ///<BIT [30] Disable or enable automatic lazy state preservation for floating-point context.
        uint32_t ASPEN                   : 1;          ///<BIT [31] Disable or enable CONTROL.FPCA setting on execution of a floating-point instruction..
    } b;
} Fpccr_t;

///  @brief 0xE000EF38 : Floating-point Context Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000EF38_2_0_RSVD      : 3;          ///<BIT [2:0]  Reserved.
        uint32_t ADDRESS                 : 29;         ///<BIT [31:3] The location of the unpopulated floating-point register space allocated on an exception stack frame
    } b;
} Fpcar_t;

///  @brief 0xE000EF3C : Floating-point Default Status Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000EF3C_21_0_RSVD     : 22;         ///<BIT [21:0]  Reserved.
        uint32_t RMode                   : 2;          ///<BIT [23:22] Default value for FPSCR.RMode
        uint32_t FZ                      : 1;          ///<BIT [24] Default value for FPSCR.FZ
        uint32_t DN                      : 1;          ///<BIT [25] Default value for FPSCR.DN
        uint32_t AHP                     : 1;          ///<BIT [26] Default value for FPSCR.AHP
        uint32_t RE000EF3C_31_27_RSVD    : 5;          ///<BIT [31:27] Reserved
    } b;
} Fpdscr_t;

/// @brief 0xE000EF30-0xE000EF3F : Floating-Point Unit
typedef struct
{
    Cpacr_t cpacr;                                     ///< 0xE000EF30 : CPACR
    Fpccr_t fpccr;                                     ///< 0xE000EF34 : FPCCR
    Fpcar_t fpcar;                                     ///< 0xE000EF38 : FPCAR
    Fpdscr_t fpdscr;                                   ///< 0xE000EF3C : FPDSCR
} FpuM7_t;

///  Cache maintenance operations
///  @brief 0xE000EF58 : Instruction cache invalidate by address to the PoU
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000EF58_4_0_RSVD                   : 5;        ///<BIT [31:0] Reserved.
        uint32_t MVA                                  : 27;       ///<BIT [31:5] MVA of requested operation.
    } b;
} Icimvaur_t;

///  @brief 0xE000EF60 : Data cache invalidate by set/way
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RE000EF60_4_0_RSVD                   : 5;        ///<BIT [4:0] Reserved.
        uint32_t MVA                                  : 9;        ///<BIT [13:5] MVA of requested operation.
        uint32_t RE000EF60_29_14_RSVD                 : 16;       ///<BIT [29:14] Reserved.
        uint32_t WAY                                  : 2;        ///<BIT [31:30] Way that operation applies to,For the data cache, values 0, 1, 2 and 3 are supported.
    } b;
} Dciswr_t;

/// @brief 0xE000EF50-0xE000EF7B : Cache maintain Unit
typedef struct
{
    uint32_t iciAllu;                                           ///<0xE000EF50:ICIALLU
    uint32_t reserved;                                          ///<0xE000EF54:reserved

    Icimvaur_t  icimVau;                                        ///<0xE000EF58:ICIMVAU
    Icimvaur_t  dcimVac;                                        ///<0xE000EF5c:DCIMVAC
    Dciswr_t  dciSw;                                            ///<0xE000EF60:DCISW

    Icimvaur_t dccMvau;                                        ///<0xE000EF64:DCCMVAU
    Icimvaur_t dccMvac;                                        ///<0xE000EF68:DCCMVAC
    Dciswr_t dccSw;                                            ///<0xE000EF6c:DCCSW

    Icimvaur_t dcciMvac;                                       ///<0xE000EF70:DCCIMVAC
    Dciswr_t dcciSw;                                           ///<0xE000EF74:DCCISW

    uint32_t bpiAll;                                           ///<0xE000EF78:BPIALL
} CacheM7_t;

/// Access control
/// @brief 0xE000EF90 : Instruction Tightly-Coupled Memory Control Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                                    : 1;         ///<BIT [0] TCM enable.
        uint32_t RMW                                   : 1;         ///<BIT [1] Read-Modify-Write (RMW) enable.
        uint32_t RETEN                                 : 1;         ///<BIT [2] Retry phase enable.
        uint32_t SZ                                    : 4;         ///<BIT [6:3] TCM size. Indicates the size of the relevant TCM.
        uint32_t RE000EF90_31_7_RSVD                   : 25;        ///<BIT [31:7] Reserved.
    } b;
} Itcmcr_t;

///  @brief 0xE000EF94 : Data Tightly-Coupled Memory Control Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                                    : 1;         ///<BIT [0] TCM enable.
        uint32_t RMW                                   : 1;         ///<BIT [1] Read-Modify-Write (RMW) enable.
        uint32_t RETEN                                 : 1;         ///<BIT [2] Retry phase enable.
        uint32_t SZ                                    : 4;         ///<BIT [6:3] TCM size. Indicates the size of the relevant TCM.
        uint32_t RE000EF94_31_7_RSVD                   : 25;        ///<BIT [31:4] Reserved.
    } b;
} Dtcmcr_t;

///  @brief 0xE000EF98 : AHBP Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EN                                    : 1;         ///<BIT [0] AHBP enable.
        uint32_t SZ                                    : 3;         ///<BIT [3:1] AHBP size.
        uint32_t RE000EF98_31_7_RSVD                   : 28;        ///<BIT [31:4] Reserved.
    } b;
} Ahpbcr_t;

///  @brief 0xE000EF9C : L1 Cache Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SIWT                                  : 1;         ///<BIT [0] Shared cacheable-is-WT for data cache.
        uint32_t ECCDIS                                : 1;         ///<BIT [1] Enables ECC in the instruction and data cache.
        uint32_t FORCEWT                               : 1;         ///<BIT [2] Enables Force Write-Through in the data cache.
        uint32_t RE000EF9C_31_7_RSVD                   : 29;        ///<BIT [31:3] Reserved.
    } b;
} Cacr_t;

///  @brief 0xE000EFA0 : AHB Slave Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CTL                                   : 2;         ///<BIT [1:0] AHBS prioritization control.
        uint32_t TPRI                                  : 9;         ///<BIT [10:2] Threshold execution priority for AHBS traffic demotione.
        uint32_t INITCOUNT                             : 5;         ///<BIT [15:11] Fairness counter initialization valuee.
        uint32_t RE000EFA0_31_16_RSVD                  : 16;        ///<BIT [31:16] Reserved.
    } b;
} Ahbscr_t;

///  @brief 0xE000EFA8 : Auxiliary Bus Fault Status register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ITCM                                  : 1;         ///<BIT [0] AHBS prioritization control.
        uint32_t DTCM                                  : 1;         ///<BIT [1] Threshold execution priority for AHBS traffic demotione.
        uint32_t AHBP                                  : 1;         ///<BIT [2] Fairness counter initialization valuee.
        uint32_t AXIM                                  : 1;         ///<BIT [3] Threshold execution priority for AHBS traffic demotione.
        uint32_t EPPB                                  : 1;         ///<BIT [4] Fairness counter initialization valuee.
        uint32_t RE000EFA8_7_5_RSVD                    : 3;         ///<BIT [7:5] Reserved.
        uint32_t AXIMTYPE                              : 2;         ///<BIT [9:8] Fairness counter initialization valuee.
        uint32_t RE000EFA8_31_10_RSVD                  : 22;        ///<BIT [31:10] Reserved.
    } b;
} Abfsr_t;

///  @brief 0xE000EFB0 : Error bank Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t VALID                                   : 1;        ///<BIT [0] .
        uint32_t LOCKED                                  : 1;        ///<BIT [1] .
        uint32_t RAMLOCATION                             : 14;       ///<BIT [15:2] .
        uint32_t RAMBANK                                 : 1;        ///<BIT [16] .
        uint32_t TYPEOFERROR                             : 1;        ///<BIT [17] .
        uint32_t RE000EFB0_29_18_RSVD                    : 12;       ///<BIT [29:18] Reserved.
        uint32_t USERDEFINE                              : 2;        ///<BIT [31:30]
    } b;
} CfgErrorBank_t;

/// @brief 0xE000EF90-0xE000EFBF : AccessCtrlM7_t MODULE
typedef struct
{
    Itcmcr_t itcmcr;                                                ///< 0xE000EF90 : ITCMCR
    Dtcmcr_t dtcmcr;                                                ///< 0xE000EF94 : DTCMCR
    Ahpbcr_t ahbpcr;                                                ///< 0xE000EF98 : AHBPMCR
    Cacr_t cacr;                                                    ///< 0xE000EF9C : (CACR) L1 Cache Control
    Ahbscr_t ahbscr;                                                ///< 0xE000EFA0 : AHBSCR
    uint32_t rsvd0;                                                 ///< 0xE000EFA4 : reserved
    Abfsr_t abfsr;                                                  ///< 0xE000EFA8 : ABFSR
    uint32_t rsvd1            ;                                     ///< 0xE000EFAC : Reserved
    CfgErrorBank_t cfgItcmErrorBank0;                               ///< 0xE000EFB0 : IEBR0
    CfgErrorBank_t cfgItcmErrorBank1;                               ///< 0xE000EFB4 : IEBR1
    CfgErrorBank_t cfgDtcmErrorBank0;                               ///< 0xE000EFB8 : DEBR0
    CfgErrorBank_t cfgDtcmErrorBank1;                               ///< 0xE000EFBC : DEBR1
} AccessCtrlM7_t;

/// Cortex-M7 Private peripheral registers.
/// @brief Cortex-M7 peripherals
typedef struct
{
    SysAuxCtrlM7_t sysAuxCtrl;                                      ///<0xE000E008-0xE000E00F:System Auxiliary control block
    SystemTimerM7_t systemTimer;                                    ///<0xE000E010-0xE000E01F:System timer
    uint32_t rsd0[56];                                              ///<0xE000E020-0xE000E0FF:reserved address space.
    Nvic_t nVic;                                                    ///<0xE000E100-0xE000E4EF:Nested Vectored Interrupt Controller
    uint32_t rsd1[516];                                             ///<0xE000E4F0-0xE000ECFF:reserved address space.
    SysCtrlM7_t sysCtrl;                                            ///<0xE000ED00-0xE000ED3F:System control block
    uint32_t rsd2[14];                                              ///<0xE000ED40-0xE000ED77:reserved address space.
    ProcessorFeatrueM7_t processorFeature;                          ///<0xE000ED78-0xE000ED87:Processor features
    uint32_t rsd3[2];                                               ///<0xE000ED88-0xE000ED8F:reserved address space.
    MpuM7_t mpu;                                                    ///<0xE000ED90-0xE000EDBB:Memory Protection Unit
    uint32_t rsd4[81];                                              ///<0xE000EDBC-0xE000EEFF:reserved address space.
    Stir_t stir;                                                    ///<0xE000EF00-0xE000EF03:Software Trigger Interrupt
    uint32_t rsd5[11];                                              ///<0xE000EF04-0xE000EF2F:reserved address space.
    FpuM7_t fpu;                                                    ///<0xE000EF30-0xE000EF3F:Floating Point Unit
    uint32_t rsd6[4];                                               ///<0xE000EF40-0xE000EF4F:reserved address space.
    CacheM7_t cache;                                                ///<0xE000EF50-0xE000EF7B:Cache maintenance operations
    uint32_t rsd7[5];                                               ///<0xE000EF7C-0xE000EF8F:reserved address space.
    AccessCtrlM7_t accessCtrl;                                      ///<0xE000EF90-0xE000EFBF:Access control
} CortexM7PPB_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

extern volatile CortexM7PPB_t  rCortexM7PPB;

#ifdef __cplusplus
}
#endif
