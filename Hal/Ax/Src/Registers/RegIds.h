#pragma once
//-----------------------------------------------------------------------------
// Copyright (c) 2021 Marvell International Ltd. and its affiliates. All rights reserved.
// The following files are subject to the limited use license agreement by and between Marvell and you, your employer or other entity on behalf of whom you act.
//-----------------------------------------------------------------------------
//
// Generated with Dullahan v1.4.2.8828bfa
//
//! @file
//! @brief  Registers
//!
//! Doc Version: INTERNAL
//=============================================================================
/// @cond HW_REG

#include <stddef.h>
#include <stdint.h>
#include "SharedStruct.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//ids Registers structure definitions
//-----------------------------------------------------------------------------

typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MASTER_0_READ_WEIGHT        :16;     ///<BIT [15:0] Master_0_Read_Weight
        uint32_t MASTER_0_WRITE_WEIGHT       :16;     ///<BIT [31:16] Master_0_Write_Weight
    } b;
} Master0WrrArbitrationWeightRegister_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEM_ECC_ENB           :16;     ///<BIT [15:0] Block_Mem_ECC_Enb
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BlockMemoryEccEnableRegister_t;

/// @brief 0x44
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MEMECCSET                   :16;     ///<BIT [15:0] MEMECCSET
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BlockMemoryEccEnableSetRegister_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEMORY_ECC_ENB_CLR    :16;     ///<BIT [15:0] Block_Memory_ECC_Enb_Clr
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BlockMemoryEccEnableClearRegister_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t NO_BLOCK_MEMORY             :4;      ///<BIT [3:0] No_Block_Memory
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] RSVD
        uint32_t BLOCK_MEMORY_BASE_INDEX     :4;      ///<BIT [11:8] Block_Memory_Base_Index
        uint32_t RSVD_12_15                  :4;      ///<BIT [15:12] RSVD
        uint32_t BLOCK_MEMORY_INIT_START     :1;      ///<BIT [16] Block_Memory_Init_Start
        uint32_t RSVD_17_31                  :15;     ///<BIT [31:17] RSVD
    } b;
} BlockMemoryInitializationRegister_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEM_SINGLE_BIT_ERROR  :1;      ///<BIT [0] Block_Mem_Single_Bit_Error
        uint32_t BLOCK_MEM_DOUBLE_BIT_ERROR  :1;      ///<BIT [1] Block_Mem_Double_Bit_Error
        uint32_t BLOCK_MEM_INIT_DONE         :1;      ///<BIT [2] Block_Mem_Init_Done
        uint32_t RSVD_3                      :1;      ///<BIT [3] APB_Access_Error
        uint32_t RSVD_4                      :1;      ///<BIT [4] AXI_Master_0_Read_Error
        uint32_t RSVD_5                      :1;      ///<BIT [5] AXI_Master_0_Write_Error
        uint32_t RSVD_6                      :1;      ///<BIT [6] AXI_Master_1_Read_Error
        uint32_t RSVD_7                      :1;      ///<BIT [7] AXI_Master_1_Write_Error
        uint32_t RSVD_8                      :1;      ///<BIT [8] AXI_Master_2_Read_Error
        uint32_t RSVD_9                      :1;      ///<BIT [9] AXI_Master_2_Write_Error
        uint32_t RSVD_10                     :1;      ///<BIT [10] AXI_Master_3_Read_Error
        uint32_t RSVD_11                     :1;      ///<BIT [11] AXI_Master_3_Write_Error
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} MemoryUnitIntrCauseRegister_t;

/// @brief 0x54
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEM_SINGLE_BIT_ERROR_INT_ENB :1;      ///<BIT [0] Block_Mem_Single_Bit_Error_Int_Enb
        uint32_t BLOCK_MEM_DOUBLE_BIT_ERROR_INT_ENB :1;      ///<BIT [1] Block_Mem_Double_Bit_Error_Int_Enb
        uint32_t BLOCK_MEM_INIT_DONE_INT_ENB :1;      ///<BIT [2] Block_Mem_Init_Done_Int_Enb
        uint32_t RSVD_3                      :1;      ///<BIT [3] APB_Access_Error_Int_Enb
        uint32_t RSVD_4                      :1;      ///<BIT [4] AXI_Master_0_Read_Error_Int_Enb
        uint32_t RSVD_5                      :1;      ///<BIT [5] AXI_Master_0_Write_Error_Int_Enb
        uint32_t RSVD_6                      :1;      ///<BIT [6] AXI_Master_1_Read_Error_Int_Enb
        uint32_t RSVD_7                      :1;      ///<BIT [7] AXI_Master_1_Write_Error_Int_Enb
        uint32_t RSVD_8                      :1;      ///<BIT [8] AXI_Master_2_Read_Error_Int_Enb
        uint32_t RSVD_9                      :1;      ///<BIT [9] AXI_Master_2_Write_Error_Int_Enb
        uint32_t RSVD_10                     :1;      ///<BIT [10] AXI_Master_3_Read_Error_Int_Enb
        uint32_t RSVD_11                     :1;      ///<BIT [11] AXI_Master_3_Write_Error_Int_Enb
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} MemoryUnitIntrEnableRegister_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEM_SINGLE_BIT_ERROR_INT_ENB_SET :1;      ///<BIT [0] Block_Mem_Single_Bit_Error_Int_Enb_Set
        uint32_t BLOCK_MEM_DOUBLE_BIT_ERROR_INT_ENB_SET :1;      ///<BIT [1] Block_Mem_Double_Bit_Error_Int_Enb_Set
        uint32_t BLOCK_MEM_INIT_DONE_INT_ENB_SET :1;      ///<BIT [2] Block_Mem_Init_Done_Int_Enb_Set
        uint32_t RSVD_3                      :1;      ///<BIT [3] APB_Access_Error_Int_Enb_Set
        uint32_t RSVD_4                      :1;      ///<BIT [4] AXI_Master_0_Read_Error_Int_Enb_Set
        uint32_t RSVD_5                      :1;      ///<BIT [5] AXI_Master_0_Write_Error_Int_Enb_Set
        uint32_t RSVD_6                      :1;      ///<BIT [6] AXI_Master_1_Read_Error_Int_Enb_Set
        uint32_t RSVD_7                      :1;      ///<BIT [7] AXI_Master_1_Write_Error_Int_Enb_Set
        uint32_t RSVD_8                      :1;      ///<BIT [8] AXI_Master_2_Read_Error_Int_Enb_Set
        uint32_t RSVD_9                      :1;      ///<BIT [9] AXI_Master_2_Write_Error_Int_Enb_Set
        uint32_t RSVD_10                     :1;      ///<BIT [10] AXI_Master_3_Read_Error_Int_Enb_Set
        uint32_t RSVD_11                     :1;      ///<BIT [11] AXI_Master_3_Write_Error_Int_Enb_Set
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} MemoryUnitIntrEnableSetRegister_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEM_SINGLE_BIT_ERROR_INT_ENB_CLR :1;      ///<BIT [0] Block_Mem_Single_Bit_Error_Int_Enb_Clr
        uint32_t BLOCK_MEM_DOUBLE_BIT_ERROR_INT_ENB_CLR :1;      ///<BIT [1] Block_Mem_Double_Bit_Error_Int_Enb_Clr
        uint32_t BLOCK_MEM_INIT_DONE_INT_ENB_CLR :1;      ///<BIT [2] Block_Mem_Init_Done_Int_Enb_Clr
        uint32_t RSVD_3                      :1;      ///<BIT [3] APB_Access_Error_Int_Enb_Clr
        uint32_t RSVD_4                      :1;      ///<BIT [4] AXI_Master_0_Read_Error_Int_Enb_Clr
        uint32_t RSVD_5                      :1;      ///<BIT [5] AXI_Master_0_Write_Error_Int_Enb_Clr
        uint32_t RSVD_6                      :1;      ///<BIT [6] AXI_Master_1_Read_Error_Int_Enb_Clr
        uint32_t RSVD_7                      :1;      ///<BIT [7] AXI_Master_1_Write_Error_Int_Enb_Clr
        uint32_t RSVD_8                      :1;      ///<BIT [8] AXI_Master_2_Read_Error_Int_Enb_Clr
        uint32_t RSVD_9                      :1;      ///<BIT [9] AXI_Master_2_Write_Error_Int_Enb_Clr
        uint32_t RSVD_10                     :1;      ///<BIT [10] AXI_Master_3_Read_Error_Int_Enb_Clr
        uint32_t RSVD_11                     :1;      ///<BIT [11] AXI_Master_3_Write_Error_Int_Enb_Clr
        uint32_t RSVD_12_31                  :20;     ///<BIT [31:12] RSVD
    } b;
} MemoryUnitIntrEnableClearRegister_t;

/// @brief 0x80
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SINGLE_BIT_ERROR_CHANNEL    :3;      ///<BIT [2:0] Single_Bit_Error_Channel
        uint32_t RSVD_3_4                    :2;      ///<BIT [4:3] RSVD
        uint32_t SINGLE_BIT_ERROR_ADDRESS    :17;     ///<BIT [21:5] Single_Bit_Error_Address
        uint32_t RSVD                        :2;      ///<BIT [23:22] RSVD
        uint32_t SINGLE_BIT_ERROR_SEGMENT    :4;      ///<BIT [27:24] Single_Bit_Error_Segment
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD
    } b;
} BlockMemorySingleBitErrorLogRegister0_t;

/// @brief 0x84
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SINGLE_BIT_ERROR_SYNDROME_0 :7;      ///<BIT [6:0] Single_Bit_Error_Syndrome_0
        uint32_t RSVD_7                      :1;      ///<BIT [7] RSVD
        uint32_t SINGLE_BIT_ERROR_SYNDROME_1 :7;      ///<BIT [14:8] Single_Bit_Error_Syndrome_1
        uint32_t RSVD_15                     :1;      ///<BIT [15] RSVD
        uint32_t SINGLE_BIT_ERROR_SYNDROME_2 :7;      ///<BIT [22:16] Single_Bit_Error_Syndrome_2
        uint32_t RSVD_23                     :1;      ///<BIT [23] RSVD
        uint32_t SINGLE_BIT_ERROR_SYNDROME_3 :7;      ///<BIT [30:24] Single_Bit_Error_Syndrome_3
        uint32_t RSVD_31                     :1;      ///<BIT [31] RSVD
    } b;
} BlockMemorySingleBitErrorLogRegister1_t;

/// @brief 0x90
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SINGLE_BIT_ERROR_COUNTER    :16;     ///<BIT [15:0] Single_Bit_Error_Counter
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] RSVD
        uint32_t SINGLE_BIT_ERROR_LOG_VALID  :1;      ///<BIT [31] Single_Bit_Error_Log_Valid
    } b;
} BlockMemorySingleBitErrorStatusRegister_t;

/// @brief 0x94
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t SINGLE_BIT_ERROR_THRESHOLD  :16;     ///<BIT [15:0] Single_Bit_Error_Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BlockMemorySingleBitErrorThrRegister_t;

/// @brief 0xA0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DOUBLE_BIT_ERROR_CHANNEL    :3;      ///<BIT [2:0] Double_Bit_Error_Channel
        uint32_t RSVD_3_4                    :2;      ///<BIT [4:3] RSVD
        uint32_t DOUBLE_BIT_ERROR_ADDRESS    :17;     ///<BIT [21:5] Double_Bit_Error_Address
        uint32_t RSVD_22_23                  :2;      ///<BIT [23:22] RSVD
        uint32_t DOUBLE_BIT_ERROR_SEGMENT    :4;      ///<BIT [27:24] Double_Bit_Error_Segment
        uint32_t RSVD_28_31                  :4;      ///<BIT [31:28] RSVD
    } b;
} BlockMemoryDoubleBitErrorLogRegister0_t;

/// @brief 0xB0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DOUBLE_BIT_ERROR_COUNTER    :16;     ///<BIT [15:0] Double_Bit_Error_Counter
        uint32_t RSVD_16_30                  :15;     ///<BIT [30:16] RSVD
        uint32_t DOUBLE_BIT_ERROR_LOG_VALID  :1;      ///<BIT [31] Double_Bit_Error_Log_Valid
    } b;
} BlockMemoryDoubleBitErrorStatusRegister_t;

/// @brief 0xB4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DOUBLE_BIT_ERROR_THRESHOLD  :16;     ///<BIT [15:0] Double_Bit_Error_Threshold
        uint32_t RSVD_16_31                  :16;     ///<BIT [31:16] RSVD
    } b;
} BlockMemoryDoubleBitErrorThrRegister_t;

/// @brief 0xC0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEMORY_ARB_MODE       :4;      ///<BIT [3:0] Block_Memory_Arb_Mode
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} BlockMemoryArbitrationControlRegister0_t;

/// @brief 0x100
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t BLOCK_MEMORY_MAPPING_MODE   :3;      ///<BIT [2:0] Block_Memory_Mapping_Mode
        uint32_t RSVD_3_31                   :29;     ///<BIT [31:3] Reserved
    } b;
} BlockMemoryAccessControlRegister_t;

typedef struct
{
    uint8_t rsvd1010a000[64];                                               // 0x0 :  / 
    uint32_t blockMemoryEccEnableRegisterBlockMemEccEnb;                    // 0x40 : MEMECCENB / Block memory ECC enable register
    uint32_t blockMemoryEccEnableSetRegisterMemeccset;                      // 0x44 : MEMECCSET / Block memory ECC enable set register
    uint32_t blockMemoryEccEnableClearRegisterBlockMemoryEccEnbClr;         // 0x48 : MEMECCCLR / Block memory ECC enable clear re
    BlockMemoryInitializationRegister_t blockMemoryInitializationRegister;  // 0x4C : MEMINIT / Block memory initialization register
    MemoryUnitIntrCauseRegister_t memoryUnitIntrCauseRegister;              // 0x50 : MEMINTSTT / Memory unit interrupt cause register
    MemoryUnitIntrEnableRegister_t memoryUnitIntrEnableRegister;            // 0x54 : MEMINTENB / Memory unit interrupt enable register
    MemoryUnitIntrEnableSetRegister_t memoryUnitIntrEnableSetRegister;      // 0x58 : MEMINTSET / Memory unit interrupt enable set register
    MemoryUnitIntrEnableClearRegister_t memoryUnitIntrEnableClearRegister;  // 0x5C : MEMINTCLR / Memory unit interrupt enable clear register
    uint8_t rsvd60[32];                                                     // 0x60 : rsvd_60 / rsvd_60
    BlockMemorySingleBitErrorLogRegister0_t blockMemorySingleBitErrorLogRegister0;// 0x80 : ERRSLOG0 / Block memory single bit error log register 0
    BlockMemorySingleBitErrorLogRegister1_t blockMemorySingleBitErrorLogRegister1;// 0x84 : ERRSLOG1 / Block memory single bit error log register 1
    uint8_t rsvd88[8];                                                      // 0x88 : rsvd_88 / rsvd_88
    BlockMemorySingleBitErrorStatusRegister_t blockMemorySingleBitErrorStatusRegister;// 0x90 : ERRSSTS / Block memory single bit error status register
    BlockMemorySingleBitErrorThrRegister_t blockMemorySingleBitErrorThrRegister;// 0x94 : ERRSTHR / Block memory single bit error threshold register
    uint8_t rsvd98[8];                                                      // 0x98 : rsvd_98 / rsvd_98
    BlockMemoryDoubleBitErrorLogRegister0_t blockMemoryDoubleBitErrorLogRegister0;// 0xA0 : ERRDLOG0 / Block memory double bit error log register 0
    uint8_t rsvdA4[12];                                                     // 0xA4 : rsvd_a4 / rsvd_a4
    BlockMemoryDoubleBitErrorStatusRegister_t blockMemoryDoubleBitErrorStatusRegister;// 0xB0 : ERRDSTS / Block memory double bit error status register
    BlockMemoryDoubleBitErrorThrRegister_t blockMemoryDoubleBitErrorThrRegister;// 0xB4 : ERRDTHR / Block memory double bit error threshold register
    uint8_t rsvdB8[8];                                                      // 0xB8 : rsvd_b8 / rsvd_b8
    BlockMemoryArbitrationControlRegister0_t blockMemoryArbitrationControlRegister0;// 0xC0 : MEMARBCTL0 / Block memory arbitration control register 0
    uint8_t rsvdC4[60];                                                     // 0xC4 : rsvd_c4 / rsvd_c4
    BlockMemoryAccessControlRegister_t blockMemoryAccessControlRegister;    // 0x100 : MEMMAP0 / Block memory access control register
    uint8_t rsvd104[252];                                                   // 0x104 : rsvd_104 / rsvd_104
    Master0WrrArbitrationWeightRegister_t master0WrrArbitrationWeightRegister[4];// 0x200 : MST0WEI / Master 0 WRR arbitration weight register
} Ids_t;

COMPILE_ASSERT(offsetof(Ids_t,blockMemoryEccEnableRegisterBlockMemEccEnb)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryEccEnableSetRegisterMemeccset)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryEccEnableClearRegisterBlockMemoryEccEnbClr)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryInitializationRegister)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,memoryUnitIntrCauseRegister)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,memoryUnitIntrEnableRegister)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,memoryUnitIntrEnableSetRegister)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,memoryUnitIntrEnableClearRegister)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemorySingleBitErrorLogRegister0)==0x80,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemorySingleBitErrorLogRegister1)==0x84,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemorySingleBitErrorStatusRegister)==0x90,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemorySingleBitErrorThrRegister)==0x94,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryDoubleBitErrorLogRegister0)==0xA0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryDoubleBitErrorStatusRegister)==0xB0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryDoubleBitErrorThrRegister)==0xB4,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryArbitrationControlRegister0)==0xC0,"check register structure offset");
COMPILE_ASSERT(offsetof(Ids_t,blockMemoryAccessControlRegister)==0x100,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile Ids_t rIds; ///< 0x1010A000
