#pragma once
//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
//! @file
//! @brief ARM R8 Cluster 0 Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  ARM R8 Cluster 0 Registers structure definitions
//-----------------------------------------------------------------------------
///  @brief 0x14200000 : SCU Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SCU_ENABLE                             : 1;         ///<BIT [0] SCU enable.
        uint32_t ADDRESS_FILTERING_ENABLE               : 1;         ///<BIT [1] Address filtering enable.
        uint32_t SCU_RAMS_ECC_ENABLE                    : 1;         ///<BIT [2] SCU RAMs ECC enable.
        uint32_t SCU_SPECULATIVE_LINEFILL_ENABLE        : 1;         ///<BIT [3] SCU speculative linefill enable.
        uint32_t R14200000_4_RSVD                       : 1;         ///<BIT [4] Reserved.
        uint32_t SCU_STANDBY_ENABLE                     : 1;         ///<BIT [5] SCU standby enable.
        uint32_t IC_STANDBY_ENABLE                      : 1;         ///<BIT [6] IC standby enable.
        uint32_t R14200000_11_7_RSVD                    : 5;         ///<BIT [11:7] Reserved.
        uint32_t ECC_CHECK_ENABLE_ON_M0                 : 1;         ///<BIT [12] ECC check enable on M0.
        uint32_t ECC_CHECK_ENABLE_ON_M1                 : 1;         ///<BIT [13] ECC check enable on M1.
        uint32_t ECC_CHECK_ENABLE_ON_MP                 : 1;         ///<BIT [14] ECC check enable on MP.
        uint32_t ECC_CHECK_ENABLE_ON_ACP                : 1;         ///<BIT [15] ECC check enable on ACP.
        uint32_t ECC_CHECK_ENABLE_ON_CORE_0_FPP         : 1;         ///<BIT [16] ECC check enable on core 0 FPP.
        uint32_t ECC_CHECK_ENABLE_ON_CORE_1_FPP         : 1;         ///<BIT [17] ECC check enable on core 1 FPP.
        uint32_t ECC_CHECK_ENABLE_ON_CORE_2_FPP         : 1;         ///<BIT [18] ECC check enable on core 2 FPP.
        uint32_t ECC_CHECK_ENABLE_ON_CORE_3_FPP         : 1;         ///<BIT [19] ECC check enable on core 3 FPP.
        uint32_t ECC_CHECK_ENABLE_ON_AXI_TCM_SLAVE_PORT : 1;         ///<BIT [20] ECC check enable on AXI TCM slave port.
        uint32_t R14200000_31_21_RSVD                   :11;         ///<BIT [31:21] Reserved.
    } b;
} ScuCtrlRegister_t;

///  @brief 0x14200004 : SCU Configuration Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NUMBER_OF_CORES         : 2;         ///<BIT [1:0] Number of cores.
        uint32_t R14200004_3_2_RSVD      : 2;         ///<BIT [3:2] Reserved.
        uint32_t CORES_IN_COHERENCY_MODE : 4;         ///<BIT [7:4] Cores in coherency mode.
        uint32_t CACHE_SIZE_FOR_CORE_0   : 4;         ///<BIT [11:8] Cache size for core 0.
        uint32_t CACHE_SIZE_FOR_CORE_1   : 4;         ///<BIT [15:12] Cache size for core 1.
        uint32_t CACHE_SIZE_FOR_CORE_2   : 4;         ///<BIT [19:16] Cache size for core 2.
        uint32_t CACHE_SIZE_FOR_CORE_3   : 4;         ///<BIT [23:20] Cache size for core 3.
        uint32_t R14200004_30_24_RSVD    : 7;         ///<BIT [30:24] Reserved.
        uint32_t M                       : 1;         ///<BIT [31] M.
    } b;
} ScuCfgRegister_t;

///  @brief 0x14200008 : SCU CPU Power Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORE_0_STATUS        : 2;         ///<BIT [1:0] Core 0 status.
        uint32_t R14200008_7_2_RSVD   : 6;         ///<BIT [7:2] Reserved.
        uint32_t CORE_1_STATUS        : 2;         ///<BIT [9:8] Core 1 status.
        uint32_t R14200008_15_10_RSVD : 6;         ///<BIT [15:10] Reserved.
        uint32_t CORE_2_STATUS        : 2;         ///<BIT [17:16] Core 2 status.
        uint32_t R14200008_23_18_RSVD : 6;         ///<BIT [23:18] Reserved.
        uint32_t CORE_3_STATUS        : 2;         ///<BIT [25:24] Core 3 status.
        uint32_t R14200008_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} ScuCpuPowerStatRegister_t;

///  @brief 0x1420000C : SCU Invalidate All Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORE_0_WAYS          : 4;         ///<BIT [3:0] Core 0 ways.
        uint32_t CORE_1_WAYS          : 4;         ///<BIT [7:4] Core 1 ways.
        uint32_t CORE_2_WAYS          : 4;         ///<BIT [11:8] Core 2 ways.
        uint32_t CORE_3_WAYS          : 4;         ///<BIT [15:12] Core 3 ways.
        uint32_t R1420000C_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} ScuInvalidaAllRegister_t;

///  @brief 0x14200040 : Master Filtering Start Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200040_19_0_RSVD     :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_START_ADDRESS :12;         ///<BIT [31:20] Filtering start address.
    } b;
} MstrFilterinStartAddrRegister_t;

///  @brief 0x14200044 : Master Filtering End Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200044_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} MstrFilterinEndAddrRegister_t;

///  @brief 0x14200048 : Peripherals Filtering Start Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200048_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} PeripherFilterinStartAddrRegister_t;

///  @brief 0x1420004C : Peripherals Filtering End Address Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1420004C_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} PeripherFilterinEndAddrRegister_t;

///  @brief 0x14200050 : SCU Access Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CORE_0_SCU_REGISTER_ACCESS : 1;         ///<BIT [0] Core 0 SCU register access.
        uint32_t CORE_1_SCU_REGISTER_ACCESS : 1;         ///<BIT [1] Core 1 SCU register access.
        uint32_t CORE_2_SCU_REGISTER_ACCESS : 1;         ///<BIT [2] Core 2 SCU register access.
        uint32_t CORE_3_SCU_REGISTER_ACCESS : 1;         ///<BIT [3] Core 3 SCU register access.
        uint32_t R14200050_31_4_RSVD        :28;         ///<BIT [31:4] Reserved.
    } b;
} ScuAccessCtrlRegister_t;

///  @brief 0x14200060 : SCU Error Bank First Entry Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS              : 2;         ///<BIT [1:0] Status.
        uint32_t R14200060_15_2_RSVD :14;         ///<BIT [15:2] Reserved.
        uint32_t WAYS_FOR_CORE0      : 4;         ///<BIT [19:16] Ways for core0.
        uint32_t WAYS_FOR_CORE1      : 4;         ///<BIT [23:20] Ways for core1.
        uint32_t WAYS_FOR_CORE2      : 4;         ///<BIT [27:24] Ways for core2.
        uint32_t WAYS_FOR_CORE3      : 4;         ///<BIT [31:28] Ways for core3.
    } b;
} ScuErrBankFirstEntryRegister_t;

///  @brief 0x14200064 : SCU Error Bank Second Entry Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STATUS               : 2;         ///<BIT [1:0] Status.
        uint32_t R14200064_4_2_RSVD   : 3;         ///<BIT [4:2] Reserved.
        uint32_t INDEX                : 9;         ///<BIT [13:5] Index.
        uint32_t R14200064_15_14_RSVD : 2;         ///<BIT [15:14] Reserved.
        uint32_t WAYS                 :16;         ///<BIT [31:16] Ways.
    } b;
} ScuErrBankScndEntryRegister_t;

///  @brief 0x14200070 : SCU Debug Tag RAM Operation Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t READ_OR_WRITE_OPERATION : 1;         ///<BIT [0] Read or write operation.
        uint32_t R14200070_4_1_RSVD      : 4;         ///<BIT [4:1] Reserved.
        uint32_t SCU_TAG_RAM_SET_TARGET  : 9;         ///<BIT [13:5] SCU tag RAM set target.
        uint32_t R14200070_23_14_RSVD    :10;         ///<BIT [23:14] Reserved.
        uint32_t SCU_TAG_RAM_CORE_TARGET : 2;         ///<BIT [25:24] SCU tag RAM core target.
        uint32_t R14200070_29_26_RSVD    : 4;         ///<BIT [29:26] Reserved.
        uint32_t SCU_TAG_RAM_WAY_TARGET  : 2;         ///<BIT [31:30] SCU tag RAM way target.
    } b;
} ScuDbgTagRamOpRegister_t;

///  @brief 0x14200074 : SCU Debug Tag RAM Data Value Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200074_16_0_RSVD  :17;         ///<BIT [16:0] Reserved.
        uint32_t VALUE                : 5;         ///<BIT [21:17] Value.
        uint32_t VALID                : 1;         ///<BIT [22] Valid.
        uint32_t R14200074_31_23_RSVD : 9;         ///<BIT [31:23] Reserved.
    } b;
} ScuDbgTagRamDataValRegister_t;

///  @brief 0x14200078 : SCU Debug Tag RAM ECC Chunk Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CHUNK               : 7;         ///<BIT [6:0] Chunk.
        uint32_t R14200078_31_7_RSVD :25;         ///<BIT [31:7] Reserved.
    } b;
} ScuDbgTagRamEccChunkRegister_t;

///  @brief 0x1420007C : ECC Fatal Error Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ECC_FATAL_ERROR_DETECTED_FOR_CORE_0 : 1;         ///<BIT [0] ECC fatal error detected for core 0.
        uint32_t ECC_FATAL_ERROR_DETECTED_FOR_CORE_1 : 1;         ///<BIT [1] ECC fatal error detected for core 1.
        uint32_t ECC_FATAL_ERROR_DETECTED_FOR_CORE_2 : 1;         ///<BIT [2] ECC fatal error detected for core 2.
        uint32_t ECC_FATAL_ERROR_DETECTED_FOR_CORE_3 : 1;         ///<BIT [3] ECC fatal error detected for core 3.
        uint32_t R1420007C_7_4_RSVD                  : 4;         ///<BIT [7:4] Reserved.
        uint32_t ECC_FATAL_ERROR_DETECTED            : 1;         ///<BIT [8] ECC fatal error detected.
        uint32_t R1420007C_31_9_RSVD                 :23;         ///<BIT [31:9] Reserved.
    } b;
} EccFatalErrRegister_t;

///  @brief 0x14200080 : FPP Filtering Start Address Register for core 0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200080_19_0_RSVD     :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_START_ADDRESS :12;         ///<BIT [31:20] Filtering start address.
    } b;
} FppFilterinStartAddrRegisterForCore0_t;

///  @brief 0x14200084 : FPP Filtering End Address Register for core 0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200084_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} FppFilterinEndAddrRegisterForCore0_t;

///  @brief 0x14200088 : FPP Filtering Start Address Register for core 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200088_19_0_RSVD     :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_START_ADDRESS :12;         ///<BIT [31:20] Filtering start address.
    } b;
} FppFilterinStartAddrRegisterForCore1_t;

///  @brief 0x1420008C : FPP Filtering End Address Register for core 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1420008C_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} FppFilterinEndAddrRegisterForCore1_t;

///  @brief 0x14200090 : FPP Filtering Start Address Register for core 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200090_19_0_RSVD     :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_START_ADDRESS :12;         ///<BIT [31:20] Filtering start address.
    } b;
} FppFilterinStartAddrRegisterForCore2_t;

///  @brief 0x14200094 : FPP Filtering End Address Register for core 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200094_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} FppFilterinEndAddrRegisterForCore2_t;

///  @brief 0x14200098 : FPP Filtering Start Address Register for core 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200098_19_0_RSVD     :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_START_ADDRESS :12;         ///<BIT [31:20] Filtering start address.
    } b;
} FppFilterinStartAddrRegisterForCore3_t;

///  @brief 0x1420009C : FPP Filtering End Address Register for core 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R1420009C_19_0_RSVD   :20;         ///<BIT [19:0] Reserved.
        uint32_t FILTERING_END_ADDRESS :12;         ///<BIT [31:20] Filtering end address.
    } b;
} FppFilterinEndAddrRegisterForCore3_t;

///  @brief 0x14200100 : CPU Interface Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14200100_0_ENABLE  : 1;         ///<BIT [0] Enable.
        uint32_t R14200100_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} CpuInterfacCtrlRegister_t;

///  @brief 0x14200104 : Interrupt Priority Mask Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRIORITY            : 8;         ///<BIT [7:0] Priority.
        uint32_t R14200104_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} IntrPriorityMskRegister_t;

///  @brief 0x14200108 : Binary Point Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BINARY_POINT        : 3;         ///<BIT [2:0] Binary point.
        uint32_t R14200108_31_3_RSVD :29;         ///<BIT [31:3] Reserved.
    } b;
} BinaryPntRegister_t;

///  @brief 0x1420010C : Interrupt Acknowledge Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ACKINTID             :10;         ///<BIT [9:0] ACKINTID.
        uint32_t CPUID                : 3;         ///<BIT [12:10] CPUID.
        uint32_t R1420010C_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} IntrAcknowleRegister_t;

///  @brief 0x14200110 : End Of Interrupt Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EOIINTID             :10;         ///<BIT [9:0] EOIINTID.
        uint32_t CPUID                : 3;         ///<BIT [12:10] CPUID.
        uint32_t R14200110_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} EndOfIntrRegister_t;

///  @brief 0x14200114 : Running Priority Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRIORITY            : 8;         ///<BIT [7:0] Priority.
        uint32_t R14200114_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} RunningPriorityRegister_t;

///  @brief 0x14200118 : Highest Priority Pending Interrupt Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PENDINTID            :10;         ///<BIT [9:0] PENDINTID.
        uint32_t CPUID                : 3;         ///<BIT [12:10] CPUID.
        uint32_t R14200118_31_13_RSVD :19;         ///<BIT [31:13] Reserved.
    } b;
} HighestPriorityPendingIntrRegister_t;

///  @brief 0x142001FC : CPU Interface Identification Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IMPLEMENTER          :12;         ///<BIT [11:0] Implementer.
        uint32_t REVISION_NUMBER      : 4;         ///<BIT [15:12] Revision number.
        uint32_t ARCHITECTURE_VERSION : 4;         ///<BIT [19:16] Architecture version.
        uint32_t PART_NUMBER          :12;         ///<BIT [31:20] Part number.
    } b;
} CpuInterfacIdentifiRegister_t;

///  @brief 0x14200208 : Global Timer Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMER_ENABLE         : 1;         ///<BIT [0] Timer enable.
        uint32_t COMP_ENABLE          : 1;         ///<BIT [1] Comp enable.
        uint32_t IRQ_ENABLE           : 1;         ///<BIT [2] IRQ enable.
        uint32_t AUTO_INCREMENT       : 1;         ///<BIT [3] Auto-increment.
        uint32_t R14200208_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t PRESCALER            : 8;         ///<BIT [15:8] Prescaler.
        uint32_t R14200208_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} GlobalTmrCtrlRegister_t;

///  @brief 0x1420020C : Global Timer Interrupt Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT               : 1;         ///<BIT [0] Event.
        uint32_t R1420020C_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} GlobalTmrIntrStatRegister_t;

///  @brief 0x14200608 : Private Timer Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t TIMER_ENABLE         : 1;         ///<BIT [0] Timer enable.
        uint32_t AUTO_RELOAD          : 1;         ///<BIT [1] Auto-reload.
        uint32_t IRQ_ENABLE           : 1;         ///<BIT [2] IRQ enable.
        uint32_t R14200608_7_3_RSVD   : 5;         ///<BIT [7:3] Reserved.
        uint32_t PRESCALER            : 8;         ///<BIT [15:8] Prescaler.
        uint32_t R14200608_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} PrivateTmrCtrlRegister_t;

///  @brief 0x1420060C : Private Timer Interrupt Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT               : 1;         ///<BIT [0] Event.
        uint32_t R1420060C_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} PrivateTmrIntrStatRegister_t;

///  @brief 0x14200628 : Watchdog Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t WATCHDOG_ENABLE      : 1;         ///<BIT [0] Watchdog Enable.
        uint32_t AUTO_RELOAD          : 1;         ///<BIT [1] Auto-reload.
        uint32_t IT_ENABLE            : 1;         ///<BIT [2] IT Enable.
        uint32_t WATCHDOG_MODE        : 1;         ///<BIT [3] Watchdog mode.
        uint32_t R14200628_7_4_RSVD   : 4;         ///<BIT [7:4] Reserved.
        uint32_t PRESCALER            : 8;         ///<BIT [15:8] Prescaler.
        uint32_t R14200628_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} WdgCtrlRegister_t;

///  @brief 0x1420062C : Watchdog Interrupt Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t EVENT               : 1;         ///<BIT [0] Event.
        uint32_t R1420062C_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} WdgIntrStatRegister_t;

///  @brief 0x14200630 : Watchdog Reset Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RESET               : 1;         ///<BIT [0] Reset.
        uint32_t R14200630_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} WdgRstStatRegister_t;

///  @brief 0x14201000 : Distributor Control Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14201000_0_ENABLE  : 1;         ///<BIT [0] Enable.
        uint32_t R14201000_31_1_RSVD :31;         ///<BIT [31:1] Reserved.
    } b;
} DistribuCtrlRegister_t;

///  @brief 0x14201004 : Interrupt Controller Type Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IT_LINES_NUMBER     : 5;         ///<BIT [4:0] IT lines number.
        uint32_t CORE_NUMBER         : 3;         ///<BIT [7:5] Core number.
        uint32_t R14201004_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} IntrControllTypeRegister_t;

///  @brief 0x14201008 : Distributor Implementer Identification Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t IMPLEMENTER            :12;         ///<BIT [11:0] Implementer.
        uint32_t REVISION_NUMBER        :12;         ///<BIT [23:12] Revision number.
        uint32_t IMPLEMENTATION_VERSION : 8;         ///<BIT [31:24] Implementation version.
    } b;
} DistribuImplemenIdentifiRegister_t;

///  @brief 0x14201400 : Interrupt Priority Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRIORITY_BYTE_OFFSET_0 : 8;         ///<BIT [7:0] Priority byte offset 0.
        uint32_t PRIORITY_BYTE_OFFSET_1 : 8;         ///<BIT [15:8] Priority byte offset 1.
        uint32_t PRIORITY_BYTE_OFFSET_2 : 8;         ///<BIT [23:16] Priority byte offset 2.
        uint32_t PRIORITY_BYTE_OFFSET_3 : 8;         ///<BIT [31:24] Priority byte offset 3.
    } b;
} IntrPriorityRegister_t;

///  @brief 0x14201800 : Interrupt Core Targets Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_TARGETS_BYTE_OFFSET0 : 8;         ///<BIT [7:0] CPU targets byte offset0.
        uint32_t CPU_TARGETS_BYTE_OFFSET1 : 8;         ///<BIT [15:8] CPU targets byte offset1.
        uint32_t CPU_TARGETS_BYTE_OFFSET2 : 8;         ///<BIT [23:16] CPU targets byte offset2.
        uint32_t CPU_TARGETS_BYTE_OFFSET3 : 8;         ///<BIT [31:24] CPU targets byte offset3.
    } b;
} IntrCoreTargetsRegister_t;

///  @brief 0x14201C00 : Software Generated Interrupts Configuration register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SGI0  : 2;         ///<BIT [1:0] SGI0.
        uint32_t SGI1  : 2;         ///<BIT [3:2] SGI1.
        uint32_t SGI2  : 2;         ///<BIT [5:4] SGI2.
        uint32_t SGI3  : 2;         ///<BIT [7:6] SGI3.
        uint32_t SGI4  : 2;         ///<BIT [9:8] SGI4.
        uint32_t SGI5  : 2;         ///<BIT [11:10] SGI5.
        uint32_t SGI6  : 2;         ///<BIT [13:12] SGI6.
        uint32_t SGI7  : 2;         ///<BIT [15:14] SGI7.
        uint32_t SGI8  : 2;         ///<BIT [17:16] SGI8.
        uint32_t SGI9  : 2;         ///<BIT [19:18] SGI9.
        uint32_t SGI10 : 2;         ///<BIT [21:20] SGI10.
        uint32_t SGI11 : 2;         ///<BIT [23:22] SGI11.
        uint32_t SGI12 : 2;         ///<BIT [25:24] SGI12.
        uint32_t SGI13 : 2;         ///<BIT [27:26] SGI13.
        uint32_t SGI14 : 2;         ///<BIT [29:28] SGI14.
        uint32_t SGI15 : 2;         ///<BIT [31:30] SGI15.
    } b;
} SwGenerateInterrupCfgRegister_t;

///  @brief 0x14201C04 : Private Peripheral Interrupt Configuration Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14201C04_21_0_RSVD :22;         ///<BIT [21:0] Reserved.
        uint32_t PPI0                : 2;         ///<BIT [23:22] PPI0.
        uint32_t PPI1                : 2;         ///<BIT [25:24] PPI1.
        uint32_t PPI2                : 2;         ///<BIT [27:26] PPI2.
        uint32_t PPI3                : 2;         ///<BIT [29:28] PPI3.
        uint32_t PPI4                : 2;         ///<BIT [31:30] PPI4.
    } b;
} PrivatePeripherIntrCfgRegister_t;

///  @brief 0x14201C08 : Shared Peripheral Interrupt Configuration Registers
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14201C08_0_RSVD  : 1;         ///<BIT [0] Reserved.
        uint32_t F0                : 1;         ///<BIT [1] F0.
        uint32_t R14201C08_2_RSVD  : 1;         ///<BIT [2] Reserved.
        uint32_t F1                : 1;         ///<BIT [3] F1.
        uint32_t R14201C08_4_RSVD  : 1;         ///<BIT [4] Reserved.
        uint32_t F2                : 1;         ///<BIT [5] F2.
        uint32_t R14201C08_6_RSVD  : 1;         ///<BIT [6] Reserved.
        uint32_t F3                : 1;         ///<BIT [7] F3.
        uint32_t R14201C08_8_RSVD  : 1;         ///<BIT [8] Reserved.
        uint32_t F4                : 1;         ///<BIT [9] F4.
        uint32_t R14201C08_10_RSVD : 1;         ///<BIT [10] Reserved.
        uint32_t F5                : 1;         ///<BIT [11] F5.
        uint32_t R14201C08_12_RSVD : 1;         ///<BIT [12] Reserved.
        uint32_t F6                : 1;         ///<BIT [13] F6.
        uint32_t R14201C08_14_RSVD : 1;         ///<BIT [14] Reserved.
        uint32_t F7                : 1;         ///<BIT [15] F7.
        uint32_t R14201C08_16_RSVD : 1;         ///<BIT [16] Reserved.
        uint32_t F8                : 1;         ///<BIT [17] F8.
        uint32_t R14201C08_18_RSVD : 1;         ///<BIT [18] Reserved.
        uint32_t F9                : 1;         ///<BIT [19] F9.
        uint32_t R14201C08_20_RSVD : 1;         ///<BIT [20] Reserved.
        uint32_t F10               : 1;         ///<BIT [21] F10.
        uint32_t R14201C08_22_RSVD : 1;         ///<BIT [22] Reserved.
        uint32_t F11               : 1;         ///<BIT [23] F11.
        uint32_t R14201C08_24_RSVD : 1;         ///<BIT [24] Reserved.
        uint32_t F12               : 1;         ///<BIT [25] F12.
        uint32_t R14201C08_26_RSVD : 1;         ///<BIT [26] Reserved.
        uint32_t F13               : 1;         ///<BIT [27] F13.
        uint32_t R14201C08_28_RSVD : 1;         ///<BIT [28] Reserved.
        uint32_t F14               : 1;         ///<BIT [29] F14.
        uint32_t R14201C08_30_RSVD : 1;         ///<BIT [30] Reserved.
        uint32_t F15               : 1;         ///<BIT [31] F15.
    } b;
} SharedPeripherIntrCfgRegister_t;

///  @brief 0x14201D00 : PPI Status Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t R14201D00_10_0_RSVD  :11;         ///<BIT [10:0] Reserved.
        uint32_t PPI_STATUS           : 5;         ///<BIT [15:11] ppi_status.
        uint32_t R14201D00_31_16_RSVD :16;         ///<BIT [31:16] Reserved.
    } b;
} PpiStatRegister_t;

///  @brief 0x14201F00 : Software Generated Interrupt Register
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SGIINTID             : 4;         ///<BIT [3:0] SGIINTID.
        uint32_t R14201F00_15_4_RSVD  :12;         ///<BIT [15:4] Reserved.
        uint32_t CPUTARGETLIST        : 8;         ///<BIT [23:16] CPUTargetList.
        uint32_t TARGETLISTFILTER     : 2;         ///<BIT [25:24] TargetListFilter.
        uint32_t R14201F00_31_26_RSVD : 6;         ///<BIT [31:26] Reserved.
    } b;
} SwGenerateIntrRegister_t;

///  @brief 0x14201FD0 : Peripheral Identification Register 4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_2               : 4;         ///<BIT [3:0] DES_2.
        uint32_t SIZE                : 4;         ///<BIT [7:4] Size.
        uint32_t R14201FD0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PeripherIdentifiRegister4_t;

///  @brief 0x14201FE0 : Peripheral Identification Register 0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_0              : 8;         ///<BIT [7:0] PART_0.
        uint32_t R14201FE0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PeripherIdentifiRegister0_t;

///  @brief 0x14201FE4 : Peripheral Identification Register 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PART_1              : 4;         ///<BIT [3:0] PART_1.
        uint32_t DES_0               : 4;         ///<BIT [7:4] DES_0.
        uint32_t R14201FE4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PeripherIdentifiRegister1_t;

///  @brief 0x14201FE8 : Peripheral Identification Register 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DES_1               : 3;         ///<BIT [2:0] DES_1.
        uint32_t JEDEC               : 1;         ///<BIT [3] JEDEC.
        uint32_t REVISION            : 4;         ///<BIT [7:4] Revision.
        uint32_t R14201FE8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PeripherIdentifiRegister2_t;

///  @brief 0x14201FEC : Peripheral Identification Register 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CMOD                : 4;         ///<BIT [3:0] CMOD.
        uint32_t REVAND              : 4;         ///<BIT [7:4] REVAND.
        uint32_t R14201FEC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} PeripherIdentifiRegister3_t;

///  @brief 0x14201FF0 : Component Identification Register 0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_0             : 8;         ///<BIT [7:0] PRMBL_0.
        uint32_t R14201FF0_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ComponenIdentifiRegister0_t;

///  @brief 0x14201FF4 : Component Identification Register 1
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_1             : 4;         ///<BIT [3:0] PRMBL_1.
        uint32_t CLASS               : 4;         ///<BIT [7:4] CLASS.
        uint32_t R14201FF4_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ComponenIdentifiRegister1_t;

///  @brief 0x14201FF8 : Component Identification Register 2
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2             : 8;         ///<BIT [7:0] PRMBL_2.
        uint32_t R14201FF8_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ComponenIdentifiRegister2_t;

///  @brief 0x14201FFC : Component Identification Register 3
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRMBL_2             : 8;         ///<BIT [7:0] PRMBL_2.
        uint32_t R14201FFC_31_8_RSVD :24;         ///<BIT [31:8] Reserved.
    } b;
} ComponenIdentifiRegister3_t;

/// @brief 0x14200000-0x14202000 : ArmR8Cluster0_t MODULE
typedef struct
{
    ScuCtrlRegister_t scuCtrlRegister;                                          ///< 0x14200000 : SCU Control Register
    ScuCfgRegister_t scuCfgRegister;                                            ///< 0x14200004 : SCU Configuration Register
    ScuCpuPowerStatRegister_t scuCpuPowerStatRegister;                          ///< 0x14200008 : SCU CPU Power Status Register
    ScuInvalidaAllRegister_t scuInvalidaAllRegister;                            ///< 0x1420000C : SCU Invalidate All Registers
    uint8_t rsvd_R14200010[48];                                                 ///< 0x14200010 - 0x1420003F : Reserved.
    MstrFilterinStartAddrRegister_t mstrFilterinStartAddrRegister;              ///< 0x14200040 : Master Filtering Start Address Register
    MstrFilterinEndAddrRegister_t mstrFilterinEndAddrRegister;                  ///< 0x14200044 : Master Filtering End Address Register
    PeripherFilterinStartAddrRegister_t peripherFilterinStartAddrRegister;      ///< 0x14200048 : Peripherals Filtering Start Address Register
    PeripherFilterinEndAddrRegister_t peripherFilterinEndAddrRegister;          ///< 0x1420004C : Peripherals Filtering End Address Register
    ScuAccessCtrlRegister_t scuAccessCtrlRegister;                              ///< 0x14200050 : SCU Access Control Register
    uint8_t rsvd_R14200054[12];                                                 ///< 0x14200054 - 0x1420005F : Reserved.
    ScuErrBankFirstEntryRegister_t scuErrBankFirstEntryRegister;                ///< 0x14200060 : SCU Error Bank First Entry Register
    ScuErrBankScndEntryRegister_t scuErrBankScndEntryRegister;                  ///< 0x14200064 : SCU Error Bank Second Entry Register
    uint8_t rsvd_R14200068[8];                                                  ///< 0x14200068 - 0x1420006F : Reserved.
    ScuDbgTagRamOpRegister_t scuDbgTagRamOpRegister;                            ///< 0x14200070 : SCU Debug Tag RAM Operation Register
    ScuDbgTagRamDataValRegister_t scuDbgTagRamDataValRegister;                  ///< 0x14200074 : SCU Debug Tag RAM Data Value Register
    ScuDbgTagRamEccChunkRegister_t scuDbgTagRamEccChunkRegister;                ///< 0x14200078 : SCU Debug Tag RAM ECC Chunk Register
    EccFatalErrRegister_t eccFatalErrRegister;                                  ///< 0x1420007C : ECC Fatal Error Register
    FppFilterinStartAddrRegisterForCore0_t fppFilterinStartAddrRegisterForCore0;///< 0x14200080 : FPP Filtering Start Address Register for core 0
    FppFilterinEndAddrRegisterForCore0_t fppFilterinEndAddrRegisterForCore0;    ///< 0x14200084 : FPP Filtering End Address Register for core 0
    FppFilterinStartAddrRegisterForCore1_t fppFilterinStartAddrRegisterForCore1;///< 0x14200088 : FPP Filtering Start Address Register for core 1
    FppFilterinEndAddrRegisterForCore1_t fppFilterinEndAddrRegisterForCore1;    ///< 0x1420008C : FPP Filtering End Address Register for core 1
    FppFilterinStartAddrRegisterForCore2_t fppFilterinStartAddrRegisterForCore2;///< 0x14200090 : FPP Filtering Start Address Register for core 2
    FppFilterinEndAddrRegisterForCore2_t fppFilterinEndAddrRegisterForCore2;    ///< 0x14200094 : FPP Filtering End Address Register for core 2
    FppFilterinStartAddrRegisterForCore3_t fppFilterinStartAddrRegisterForCore3;///< 0x14200098 : FPP Filtering Start Address Register for core 3
    FppFilterinEndAddrRegisterForCore3_t fppFilterinEndAddrRegisterForCore3;    ///< 0x1420009C : FPP Filtering End Address Register for core 3
    uint8_t rsvd_R142000A0[96];                                                 ///< 0x142000A0 - 0x142000FF : Reserved.
    CpuInterfacCtrlRegister_t cpuInterfacCtrlRegister;                          ///< 0x14200100 : CPU Interface Control Register
    IntrPriorityMskRegister_t intrPriorityMskRegister;                          ///< 0x14200104 : Interrupt Priority Mask Register
    BinaryPntRegister_t binaryPntRegister;                                      ///< 0x14200108 : Binary Point Register
    IntrAcknowleRegister_t intrAcknowleRegister;                                ///< 0x1420010C : Interrupt Acknowledge Register
    EndOfIntrRegister_t endOfIntrRegister;                                      ///< 0x14200110 : End Of Interrupt Register
    RunningPriorityRegister_t runningPriorityRegister;                          ///< 0x14200114 : Running Priority Register
    HighestPriorityPendingIntrRegister_t highestPriorityPendingIntrRegister;    ///< 0x14200118 : Highest Priority Pending Interrupt Register
    uint8_t rsvd_R1420011C[224];                                                ///< 0x1420011C - 0x142001FB : Reserved.
    CpuInterfacIdentifiRegister_t cpuInterfacIdentifiRegister;                  ///< 0x142001FC : CPU Interface Identification Register
    uint32_t globalTmrLow;                                                      ///< 0x14200200 : Global Timer Counter Low  Value[31:0]
    uint32_t globalTmrHigh;                                                     ///< 0x14200204 : Global Timer Counter High Value[31:0]
    GlobalTmrCtrlRegister_t globalTmrCtrlRegister;                              ///< 0x14200208 : Global Timer Control Register
    GlobalTmrIntrStatRegister_t globalTmrIntrStatRegister;                      ///< 0x1420020C : Global Timer Interrupt Status Register
    uint8_t rsvd_R14200210[1008];                                               ///< 0x14200210 - 0x142005FF : Reserved.
    uint32_t LOAD;                                                              ///< 0x14200600 : Private Timer Load Register
    uint8_t rsvd_R14200604[4];                                                  ///< 0x14200604 - 0x14200607 : Reserved.
    PrivateTmrCtrlRegister_t privateTmrCtrlRegister;                            ///< 0x14200608 : Private Timer Control Register
    PrivateTmrIntrStatRegister_t privateTmrIntrStatRegister;                    ///< 0x1420060C : Private Timer Interrupt Status Register
    uint8_t rsvd_R14200610[20];                                                 ///< 0x14200610 - 0x14200623 : Reserved.
    uint32_t COUNTER;                                                           ///< 0x14200624 : Watchdog Counter Register
    WdgCtrlRegister_t wdgCtrlRegister;                                          ///< 0x14200628 : Watchdog Control Register
    WdgIntrStatRegister_t wdgIntrStatRegister;                                  ///< 0x1420062C : Watchdog Interrupt Status Register
    WdgRstStatRegister_t wdgRstStatRegister;                                    ///< 0x14200630 : Watchdog Reset Status Register
    uint32_t DISABLE_14200634;                                                  ///< 0x14200634 : Watchdog Disable Register
    uint8_t rsvd_R14200638[2504];                                               ///< 0x14200638 - 0x14200FFF : Reserved.
    DistribuCtrlRegister_t distribuCtrlRegister;                                ///< 0x14201000 : Distributor Control Register
    IntrControllTypeRegister_t intrControllTypeRegister;                        ///< 0x14201004 : Interrupt Controller Type Register
    DistribuImplemenIdentifiRegister_t distribuImplemenIdentifiRegister;        ///< 0x14201008 : Distributor Implementer Identification Register
    uint8_t rsvd_R1420100C[244];                                                ///< 0x1420100C - 0x142010FF : Reserved.
    uint32_t SET_ENABLE_BITS;                                                   ///< 0x14201100 : Interrupt Set-Enable Registers
    uint8_t rsvd_R14201104[124];                                                ///< 0x14201104 - 0x1420117F : Reserved.
    uint32_t CLEAR_ENABLE_BITS;                                                 ///< 0x14201180 : Interrupt Clear-Enable Registers
    uint8_t rsvd_R14201184[124];                                                ///< 0x14201184 - 0x142011FF : Reserved.
    uint32_t SET_PENDING_BITS;                                                  ///< 0x14201200 : Interrupt Set-Pending Registers
    uint8_t rsvd_R14201204[124];                                                ///< 0x14201204 - 0x1420127F : Reserved.
    uint32_t CLEAR_PENDING_BITS;                                                ///< 0x14201280 : Interrupt Clear-Pending Registers
    uint8_t rsvd_R14201284[124];                                                ///< 0x14201284 - 0x142012FF : Reserved.
    uint32_t ACTIVE_BITS;                                                       ///< 0x14201300 : Active Bit registers
    uint8_t rsvd_R14201304[252];                                                ///< 0x14201304 - 0x142013FF : Reserved.
    IntrPriorityRegister_t intrPriorityRegister;                                ///< 0x14201400 : Interrupt Priority Registers
    uint8_t rsvd_R14201404[1020];                                               ///< 0x14201404 - 0x142017FF : Reserved.
    IntrCoreTargetsRegister_t intrCoreTargetsRegister;                          ///< 0x14201800 : Interrupt Core Targets Registers
    uint8_t rsvd_R14201804[1020];                                               ///< 0x14201804 - 0x14201BFF : Reserved.
    SwGenerateInterrupCfgRegister_t swGenerateInterrupCfgRegister;              ///< 0x14201C00 : Software Generated Interrupts Configuration register
    PrivatePeripherIntrCfgRegister_t privatePeripherIntrCfgRegister;            ///< 0x14201C04 : Private Peripheral Interrupt Configuration Register
    SharedPeripherIntrCfgRegister_t sharedPeripherIntrCfgRegister;              ///< 0x14201C08 : Shared Peripheral Interrupt Configuration Registers
    uint8_t rsvd_R14201C0C[244];                                                ///< 0x14201C0C - 0x14201CFF : Reserved.
    PpiStatRegister_t ppiStatRegister;                                          ///< 0x14201D00 : PPI Status Register
    uint32_t SPI_STATUS;                                                        ///< 0x14201D04 : SPI Status Registers
    uint8_t rsvd_R14201D08[504];                                                ///< 0x14201D08 - 0x14201EFF : Reserved.
    SwGenerateIntrRegister_t swGenerateIntrRegister;                            ///< 0x14201F00 : Software Generated Interrupt Register
    uint8_t rsvd_R14201F04[204];                                                ///< 0x14201F04 - 0x14201FCF : Reserved.
    PeripherIdentifiRegister4_t peripherIdentifiRegister4;                      ///< 0x14201FD0 : Peripheral Identification Register 4
    uint8_t rsvd_R14201FD4[12];                                                 ///< 0x14201FD4 - 0x14201FDF : Reserved.
    PeripherIdentifiRegister0_t peripherIdentifiRegister0;                      ///< 0x14201FE0 : Peripheral Identification Register 0
    PeripherIdentifiRegister1_t peripherIdentifiRegister1;                      ///< 0x14201FE4 : Peripheral Identification Register 1
    PeripherIdentifiRegister2_t peripherIdentifiRegister2;                      ///< 0x14201FE8 : Peripheral Identification Register 2
    PeripherIdentifiRegister3_t peripherIdentifiRegister3;                      ///< 0x14201FEC : Peripheral Identification Register 3
    ComponenIdentifiRegister0_t componenIdentifiRegister0;                      ///< 0x14201FF0 : Component Identification Register 0
    ComponenIdentifiRegister1_t componenIdentifiRegister1;                      ///< 0x14201FF4 : Component Identification Register 1
    ComponenIdentifiRegister2_t componenIdentifiRegister2;                      ///< 0x14201FF8 : Component Identification Register 2
    ComponenIdentifiRegister3_t componenIdentifiRegister3;                      ///< 0x14201FFC : Component Identification Register 3
} ArmR8Cluster0_t;
COMPILE_ASSERT(offsetof(ArmR8Cluster0_t,componenIdentifiRegister3)==0x14201FFC-0x14200000,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------

extern volatile ArmR8Cluster0_t rArmR8Cluster0;    ///< 0x14200000-0x14202000 : ArmR8Cluster0_t

