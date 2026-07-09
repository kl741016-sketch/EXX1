// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
/***********************************************************************************
*
* @file BuildCommon.h
*
* The build component definition header file.
*
***********************************************************************************/
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define MARVELL_INTERNAL            (ENABLE)

/// @brief Target types
#define EVB_REF                     0       ///< Evaluation board
#define FPGA_REF                    1       ///< FPGA platform
#define PROTIUM_REF                 2       ///< Protium platform
#define PALLADIUM_REF               3       ///< Palladium platform

/// @brief HW types
#define HW_TYPE_SOC                 0       ///< SOC
#define HW_TYPE_FPGA                1       ///< FPGA
#define HW_TYPE_EMUL                2       ///< Emulator (Palladium, Veloce or any emulator)
#define HW_TYPE_SIMUL               3       ///< HW Simulator, e.g. Simic

/// @brief Share code types
#define SHARE_BOOT                  0
#define SHARE_IRQ                   1
#define SHARE_RTOS                  2

/// @brief NAND TYPE
#define NAND_NONE                       0x00
#define NAND_3DTLC                      0x30
#define NAND_3DTLCG4                    0x31
#define NAND_3DTLC_2PL                  0x32
#define NAND_3DTLC_4PL                  0x33
#define NAND_QLC                        0x40
#define NAND_QLCG4                      0x41
#define NAND_QLCG5                      0x42

#define NAND_MASK                       0xF0

/// @brief Generation types
#define GENERATION_VAIL_EVB          0
#define GENERATION_VAIL_A0           1
#define GENERATION_VAIL_A1           2
#define GENERATION_VAIL_B0           3
#define GENERATION_VAIL_E1L          4
#define GENERATION_JE1               5
#define GENERATION_JE2               6
#define GENERATION_LD1               7
#define GENERATION_JE3               8

/// @brief Host Interface types
#define HOST_NONE                   0
#define HOST_SATA                   1
#define HOST_NVME                   2
#define HOST_SAS                    3

/// @brief Engine
#define DATA_NONE                   0
#define DATA_BASIC                  1

/// @brief Cache components
#define CACHE_NONE                  0
#define CACHE_RAMDRIVE              1
#define CACHE_SIMPLE                2
#define CACHE_ADVANCED              3
#define CACHE_NEO                   4

/// @brief Security components
#define SECURITY_NONE               0
#define SECURITY_SIMPLE             1
#define SECURITY_ATA                2
#define SECURITY_TCGOPAL            3

/// @brief Media Types
#define MEDIA_NONE                  0
#define MEDIA_DRAM                  1
#define MEDIA_NAND                  2

/// @brief NAND Model
#define NAND_TSB_BICS4_ETLC_256G    0
#define NAND_TSB_BICS4_ETLC_512G    1
#define NAND_TSB_BICS5_CTLC_512G    2
#define NAND_TSB_BICS6_CTLC_1024G   3
#define NAND_TSB_BICS5_ETLC_512G    4

#define DWPD1                       1
#define DWPD3                       3

#define TYPE_U2                     0
#define TYPE_E3S                    1

#define TCG_NONE                    0
#define TCG_OPAL                    1
#define TCG_EDRV                    2
#define TCG_PYRITE                  3

// /// @brief NAND Capacity
// #define TSB_BICS6_CTLC_1024G_4TB    0
// #define TSB_BICS6_CTLC_1024G_8TB    1
// #define TSB_BICS6_CTLC_1024G_16TB   2

// #define TSB_BICS5_ETLC_512G_4TB     0
// #define TSB_BICS5_ETLC_512G_8TB     1
// #define TSB_BICS5_ETLC_512G_16TB    2

/// @brief FTL Types
#define FTL_NONE                    0
#define FTL_SIMPLE                  1
#define FTL_EXTENDED                2

/// @brief PCIe PM
#define PCIEPM_DISABLE              0
#define PCIEPM_ENABLE               1

/// @brief PLP (_PLP_)
#define PLP_NONE                    0
#define PLP_INT                     1
#define PLP_EXT                     2

/// @brief CLUSTER id definitions
#define CLUSTER_ID0                 0
#define CLUSTER_ID1                 1
#define CLUSTER_ID2                 2

/// @brief CORE id definitions
#define CORE_ID0                    0
#define CORE_ID1                    1
#define CORE_ID2                    2
#define CORE_ID3                    3
#define CORE_SHARED                 16

/// @brief DRAM Types
#define DRAM_NONE                   0x00
#define DRAM_DDR2                   0x12
#define DRAM_DDR3                   0x13
#define DRAM_DDR4                   0x14
#define DRAM_DDR5                   0x15
#define DRAM_LPDDR2                 0x22
#define DRAM_LPDDR3                 0x23
#define DRAM_LPDDR4                 0x24
#define DRAM_LPDDR5                 0x25

/// @brief streaming mode
#define NO_STREAMING                0
#define FW_STREAMING                1
#define HW_STREAMING                2

/// @brief Nand vendor
#define VENDOR_AUTO                 0
#define VENDOR_TSB                  1
#define VENDOR_MICRON               2
#define VENDOR_HYNIX                3
#define VENDOR_SAMSUNG              4
#define VENDOR_MARVELL              5
#define VENDOR_WD                   6

/// @brief BCM type
#define BCM_TYPE_NONE               0
#define BCM_TYPE_HWBCM              1
#define BCM_TYPE_SWBCM              2

/// @brief CPU Function Type
/* BuildCommon section start: CPU_FUNCTION */
#define CPU_FUNC_HOST_MAIN                  0
#define CPU_FUNC_DATA0_MAIN                 1
#define CPU_FUNC_BUFF_MAIN                  2
#define CPU_FUNC_DATA1_MAIN                 3
#define CPU_FUNC_MEDIA_MAIN                 4
#define CPU_FUNC_MEDIA_PARA0                5
#define CPU_FUNC_LUT_MAIN                   6
#define CPU_FUNC_MEDIA_PARA1                7
#define CPU_FUNC_ADMIN_MAIN                 8
#define CPU_FUNC_EXTRA_MAIN                 9
/* BuildCommon section end: CPU_FUNCTION */

/// @brief ARM Cortex - CPU Type
#define CPU_TYPE_CORTEX_R8          0
#define CPU_TYPE_CORTEX_M7          1

/// @brief Code Type (_CODE_TYPE_)
#define CODE_BOOT                       0
#define CODE_MAIN                       1

#define CODE_MASK                       0xF
#define CHK_CODE_TYPE(X)                ((_CODE_TYPE_ & CODE_MASK) == (X))


/// @brief Code Type (_FW_TYPE_)
#define FW_NORMAL                       0x01
#define FW_AGING                        0x02
#define FW_DNLD                         0x04
#define FW_HWTEST                       0x08
#define FW_MAF                          0x10

#define FW_MASK                         0xFF
#define CHK_FW_TYPE(X)                  ((_FW_TYPE_ & FW_MASK) == (X))

/// @brief Placement Mode (_DTYPE_)
// #define DTYPE_HDM                       0
// #define DTYPE_NM                        1

// #define PLACEMENT_MASK                  0xF
// #define CHK_PLACEMENT_TYPE(X)           ((_DTYPE_ & PLACEMENT_MASK) == (X))

/// @brief Loader Type
#define LOADER_None         (0)
#define LOADER_IceLoader    (1)
#define LOADER_SBL          (2)
#define LOADER_SfLoader     (3)
#define LOADER_MbistLoader  (4)


#ifdef __cplusplus
}
#endif


# define PS1                (0)
# define PS2                (1)
# define PD1                (2)
# define PD2                (3)