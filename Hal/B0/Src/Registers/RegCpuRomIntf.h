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
//! @brief CPU_ROMIf Registers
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

/// @brief 0x0
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_EN                  :1;      ///<BIT [0] CPU_ECC_EN
        uint32_t CPU_ECC_REPAIR_EN           :1;      ///<BIT [1] CPU_ECC_REPAIR_EN
        uint32_t CPU_TEST_MODE               :1;      ///<BIT [2] CPU_TEST_MODE
        uint32_t CPU_STAT_CLR                :1;      ///<BIT [3] CPU_STAT_CLR
        uint32_t RTSEL                       :2;      ///<BIT [5:4] RTSEL
        uint32_t PTSEL                       :2;      ///<BIT [7:6] PTSEL
        uint32_t TRB                         :2;      ///<BIT [9:8] TRB
        uint32_t TM                          :1;      ///<BIT [10] TM
        uint32_t SD                          :1;      ///<BIT [11] SD
        uint32_t CPU_ECC_TEST_READ           :1;      ///<BIT [12] CPU_ECC_TEST_READ
        uint32_t CPU_TEST_READ               :1;      ///<BIT [13] CPU_TEST_READ
        uint32_t RSVD_14                     :1;      ///<BIT [14] RSVD
        uint32_t CPU_LOCK_EN                 :1;      ///<BIT [15] CPU_LOCK_EN
        uint32_t CPU_LOCK_VAL                :16;     ///<BIT [31:16] CPU_LOCK_VAL
    } b;
} CpuRomControl_t;

/// @brief 0x4
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_CORR_ERR            :1;      ///<BIT [0] CPU_ECC_CORR_ERR
        uint32_t CPU_ECC_UNCORR_ERR          :1;      ///<BIT [1] CPU_ECC_UNCORR_ERR
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVD
        uint32_t CPU_ECC_CORR_ERR_CNT        :8;      ///<BIT [15:8] CPU_ECC_CORR_ERR_CNT
        uint32_t CPU_ECC_UNCORR_ERR_CNT      :8;      ///<BIT [23:16] CPU_ECC_UNCORR_ERR_CNT
        uint32_t RSVD_24_30                  :7;      ///<BIT [30:24] RSVD
        uint32_t CPU_LOCK_STAT               :1;      ///<BIT [31] CPU_LOCK_STAT
    } b;
} CpuRomStatus_t;

/// @brief 0x8
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_ERR_ADDR_LAT        :14;     ///<BIT [13:0] CPU_ECC_ERR_ADDR_LAT
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] RSVD
    } b;
} CpuRomEccErrorAddress_t;

/// @brief 0x14
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_ERR_ECC_LAT         :8;      ///<BIT [7:0] CPU_ECC_ERR_ECC_LAT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CpuRomEccErrorEcc_t;

/// @brief 0x18
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_ERR_SYND_LAT        :8;      ///<BIT [7:0] CPU_ECC_ERR_SYND_LAT
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CpuRomEccErrorSyndrome_t;

/// @brief 0x24
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_ECC_TEST_ECC            :8;      ///<BIT [7:0] CPU_ECC_TEST_ECC
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CpuRomEccTestEcc_t;

/// @brief 0x28
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_TEST_ADDR               :14;     ///<BIT [13:0] CPU_TEST_ADDR
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] RSVD
    } b;
} CpuRomTestAddress_t;

/// @brief 0x34
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t CPU_TEST_ECC                :8;      ///<BIT [7:0] CPU_TEST_ECC
        uint32_t RSVD_8_31                   :24;     ///<BIT [31:8] RSVD
    } b;
} CpuRomTestEcc_t;

/// @brief 0x40
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ADDR                   :14;     ///<BIT [13:0] PCIE_ADDR
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] RSVD
    } b;
} PcieRomAddress_t;

/// @brief 0x48
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_EN                 :1;      ///<BIT [0] PCIE_ECC_EN
        uint32_t PCIE_ECC_REPAIR_EN          :1;      ///<BIT [1] PCIE_ECC_REPAIR_EN
        uint32_t PCIE_TEST_MODE              :1;      ///<BIT [2] PCIE_TEST_MODE
        uint32_t PCIE_STAT_CLR               :1;      ///<BIT [3] PCIE_STAT_CLR
        uint32_t RSVD_4_31                   :28;     ///<BIT [31:4] RSVD
    } b;
} PcieRomControl_t;

/// @brief 0x4C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_CORR_ERR           :1;      ///<BIT [0] PCIE_ECC_CORR_ERR
        uint32_t PCIE_ECC_UNCORR_ERR         :1;      ///<BIT [1] PCIE_ECC_UNCORR_ERR
        uint32_t RSVD_2_7                    :6;      ///<BIT [7:2] RSVD
        uint32_t PCIE_ECC_CORR_ERR_CNT       :8;      ///<BIT [15:8] PCIE_ECC_CORR_ERR_CNT
        uint32_t PCIE_ECC_UNCORR_ERR_CNT     :8;      ///<BIT [23:16] PCIE_ECC_UNCORR_ERR_CNT
        uint32_t RSVD_24_31                  :8;      ///<BIT [31:24] RSVD
    } b;
} PcieRomStatus_t;

/// @brief 0x50
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_ERR_ADDR_LAT       :14;     ///<BIT [13:0] PCIE_ECC_ERR_ADDR_LAT
        uint32_t RSVD_14_31                  :18;     ///<BIT [31:14] RSVD
    } b;
} PcieRomEccErrorAddress_t;

/// @brief 0x58
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_ERR_ECC_LAT        :7;      ///<BIT [6:0] PCIE_ECC_ERR_ECC_LAT
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} PcieRomEccErrorEcc_t;

/// @brief 0x5C
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_ERR_SYND_LAT       :7;      ///<BIT [6:0] PCIE_ECC_ERR_SYND_LAT
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} PcieRomEccErrorSyndrome_t;

/// @brief 0x64
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PCIE_ECC_TEST_ECC           :7;      ///<BIT [6:0] PCIE_ECC_TEST_ECC
        uint32_t RSVD_7_31                   :25;     ///<BIT [31:7] RSVD
    } b;
} PcieRomEccTestEcc_t;

typedef struct
{
    CpuRomControl_t cpuRomControl;                                          // 0x0 : CPU_ROM_CNTRL / CPU ROM Control
    CpuRomStatus_t cpuRomStatus;                                            // 0x4 : CPU_ROM_STAT / CPU ROM Status
    CpuRomEccErrorAddress_t cpuRomEccErrorAddress;                          // 0x8 : CPU_ROM_ECC_ERR_ADDR / CPU ROM ECC Error Address
    uint32_t cpuRomEccErrorDataLowCpuEccErrDataLoLat;                       // 0xC : CPU_ROM_ECC_ERR_DATA_LO / CPU ROM ECC Error Data Low
    uint32_t cpuRomEccErrorDataHighCpuEccErrDataHiLat;                      // 0x10 : CPU_ROM_ECC_ERR_DATA_HI / CPU ROM ECC Error Data High
    CpuRomEccErrorEcc_t cpuRomEccErrorEcc;                                  // 0x14 : CPU_ROM_ECC_ERR_ECC / CPU ROM ECC Error ECC
    CpuRomEccErrorSyndrome_t cpuRomEccErrorSyndrome;                        // 0x18 : CPU_ROM_ECC_ERR_SYND / CPU ROM ECC Error Syndrome
    uint32_t cpuRomEccTestDataLowCpuEccTestDataLo;                          // 0x1C : CPU_ROM_ECC_TEST_DATA_LO / CPU ROM ECC Test Data Low
    uint32_t cpuRomEccTestDataHighCpuEccTestDataHi;                         // 0x20 : CPU_ROM_ECC_TEST_DATA_HI / CPU ROM ECC Test Data High
    CpuRomEccTestEcc_t cpuRomEccTestEcc;                                    // 0x24 : CPU_ROM_ECC_TEST_ECC / CPU ROM ECC Test ECC
    CpuRomTestAddress_t cpuRomTestAddress;                                  // 0x28 : CPU_ROM_TEST_ADDR / CPU ROM Test Address
    uint32_t cpuRomTestDataLowCpuTestDataLo;                                // 0x2C : CPU_ROM_TEST_DATA_LO / CPU ROM Test Data Low
    uint32_t cpuRomTestDataHighCpuTestDataHi;                               // 0x30 : CPU_ROM_TEST_DATA_HI / CPU ROM Test Data High
    CpuRomTestEcc_t cpuRomTestEcc;                                          // 0x34 : CPU_ROM_TEST_ECC / CPU ROM Test ECC
    uint8_t rsvd38[8];                                                      // 0x38 : rsvd_38 / rsvd_38
    PcieRomAddress_t pcieRomAddress;                                        // 0x40 : PCIE_ROM_ADDR / PCIE ROM Address
    uint32_t pcieRomDataPcieData;                                           // 0x44 : PCIE_ROM_DATA / PCIE ROM Data
    PcieRomControl_t pcieRomControl;                                        // 0x48 : PCIE_ROM_CNTRL / PCIE ROM Control
    PcieRomStatus_t pcieRomStatus;                                          // 0x4C : PCIE_ROM_STAT / PCIE ROM Status
    PcieRomEccErrorAddress_t pcieRomEccErrorAddress;                        // 0x50 : PCIE_ROM_ECC_ERR_ADDR / PCIE ROM ECC Error Address
    uint32_t pcieRomEccErrorDataLatchPcieEccErrDataLat;                     // 0x54 : PCIE_ROM_ECC_ERR_DATA / PCIE ROM ECC Error Data Latch
    PcieRomEccErrorEcc_t pcieRomEccErrorEcc;                                // 0x58 : PCIE_ROM_ECC_ERR_ECC / PCIE ROM ECC Error ECC
    PcieRomEccErrorSyndrome_t pcieRomEccErrorSyndrome;                      // 0x5C : PCIE_ROM_ECC_ERR_SYND / PCIE ROM ECC Error Syndrome
    uint32_t pcieRomEccTestDataPcieEccTestData;                             // 0x60 : PCIE_ROM_ECC_TEST_DATA / PCIE ROM ECC Test Data
    PcieRomEccTestEcc_t pcieRomEccTestEcc;                                  // 0x64 : PCIE_ROM_ECC_TEST_ECC / PCIE ROM ECC Test ECC
} CpuRomif_t;

COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomControl)==0x0,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomStatus)==0x4,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccErrorAddress)==0x8,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccErrorDataLowCpuEccErrDataLoLat)==0xC,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccErrorDataHighCpuEccErrDataHiLat)==0x10,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccErrorEcc)==0x14,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccErrorSyndrome)==0x18,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccTestDataLowCpuEccTestDataLo)==0x1C,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccTestDataHighCpuEccTestDataHi)==0x20,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomEccTestEcc)==0x24,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomTestAddress)==0x28,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomTestDataLowCpuTestDataLo)==0x2C,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomTestDataHighCpuTestDataHi)==0x30,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,cpuRomTestEcc)==0x34,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomAddress)==0x40,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomDataPcieData)==0x44,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomControl)==0x48,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomStatus)==0x4C,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccErrorAddress)==0x50,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccErrorDataLatchPcieEccErrDataLat)==0x54,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccErrorEcc)==0x58,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccErrorSyndrome)==0x5C,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccTestDataPcieEccTestData)==0x60,"check register structure offset");
COMPILE_ASSERT(offsetof(CpuRomif_t,pcieRomEccTestEcc)==0x64,"check register structure offset");

//-----------------------------------------------------------------------------
//  Exported register reference (Volatile type)
//-----------------------------------------------------------------------------
extern volatile CpuRomif_t rCpuRomif; ///< 0x14140500
extern volatile CpuRomif_t rCpuRomifFpp; ///< 0xF4140500
