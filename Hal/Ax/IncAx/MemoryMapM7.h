//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
// SoC architecture
//-----------------------------------------------------------------------------

/// @brief CPU Architectures
#define SOC_NAME                                            (_SOC_)               ///
#define SOC_NICK_NAME                                       "Bravera SC5"       /// Bravera SC5
#define SOC_NUM_OF_CPU                                      0x2                 /// # of CPU

/// @brief CPU types
#define CPU_TYPE                                            "cortex-m7"         /// CPU type
#define CPU0_TYPE                                           "cortex-m7"         /// CPU0 type
#define CPU1_TYPE                                           "cortex-m7"         /// CPU1 type

/// @brief M7-CORE0's TCM definitions
#define ITCM_M7C0_ADDR                                      0x00000000          /// M7 Core0 ITCM address
#define ITCM_M7C0_SIZE                                      0x00008000          /// M7 Core0 ITCM size (32KB)
#define D0TCM_M7C0_ADDR                                     0x20000000          /// M7 Core0 D0TCM address
#define D0TCM_M7C0_SIZE                                     0x00004000          /// M7 Core0 D0TCM size (16KB)
#define D1TCM_M7C0_ADDR                                     0x20004000          /// M7 Core0 D1TCM address
#define D1TCM_M7C0_SIZE                                     0x00004000          /// M7 Core0 D1TCM size (16KB)
#define DTCM_M7C0_ADDR                                      (D0TCM_M7C0_ADDR)     /// M7 Core0 DTCM address
#define DTCM_M7C0_SIZE                                      (D0TCM_M7C0_SIZE + D1TCM_M7C0_SIZE)          /// M7 Core0 DTCM size (32KB)

#define ITCM_M7C0_AXI_ADDR                                  0x13020000          /// M7 Core0 ITCM AXI address
#define DTCM_M7C0_AXI_ADDR                                  0x13030000          /// M7 Core0 DTCM AXI address

/// @brief M7-CORE1's TCM definitions
#define ITCM_M7C1_ADDR                                      0x00000000          /// M7 Core1 ITCM address
#define ITCM_M7C1_SIZE                                      0x00008000          /// M7 Core1 ITCM size (32KB)
#define D0TCM_M7C1_ADDR                                     0x20000000          /// M7 Core1 D0TCM address
#define D0TCM_M7C1_SIZE                                     0x00004000          /// M7 Core1 D0TCM size (16KB)
#define D1TCM_M7C1_ADDR                                     0x20004000          /// M7 Core1 D1TCM address
#define D1TCM_M7C1_SIZE                                     0x00004000          /// M7 Core1 D1TCM size (16KB)
#define DTCM_M7C1_ADDR                                      (D0TCM_M7C1_ADDR)   /// M7 Core1 DTCM address
#define DTCM_M7C1_SIZE                                      (D0TCM_M7C1_SIZE + D1TCM_M7C1_SIZE)          /// M7 Core1 DTCM size (32KB)

#define ITCM_M7C1_AXI_ADDR                                  0x13040000          /// M7 Core1 ITCM AXI address
#define DTCM_M7C1_AXI_ADDR                                  0x13050000          /// M7 Core1 DTCM AXI address

/// @brief DRAM definitions
#define DIRECT_DRAM_ADDR                                    0x60000000          /// DRAM direct address
#define DIRECT_DRAM_SIZE                                    0x40000000          /// DRAM direct size (1GB)
#define DIRECT_DRAM_AXI_ADDR                                0x20000000          /// AXI mapped DRAM direct address
#define DRAM_PHYSICAL_ADDRESS                               0x1000000000        /// DRAM physical address 0x10_0000_0000

/// @brief R8 Cluster0-Core0's TCM definitions
#define ITCM_C0C0_ADDR                                      0xA8000000          /// R8 Cluster0 CORE0 ITCM address
#define ITCM_C0C0_SIZE                                      0x00030000          /// R8 Cluster0 CORE0 ITCM size (192KB)
#define DTCM_C0C0_ADDR                                      0xA8800000          /// R8 Cluster0 CORE0 DTCM address
#define DTCM_C0C0_SIZE                                      0x00040000          /// R8 Cluster0 CORE0 DTCM size (256KB)

/// @brief R8 Cluster0-Core1's TCM definitions
#define ITCM_C0C1_ADDR                                      0xAA000000          /// R8 Cluster0 CORE1 ITCM address
#define ITCM_C0C1_SIZE                                      0x00030000          /// R8 Cluster0 CORE1 ITCM size (192KB)
#define DTCM_C0C1_ADDR                                      0xAA800000          /// R8 Cluster0 CORE1 DTCM address
#define DTCM_C0C1_SIZE                                      0x00040000          /// R8 Cluster0 CORE1 DTCM size (256KB)

/// @brief R8 Cluster0-Core2's TCM definitions
#define ITCM_C0C2_ADDR                                      0xAC000000          /// R8 Cluster0 CORE2 ITCM address
#define ITCM_C0C2_SIZE                                      0x00030000          /// R8 Cluster0 CORE2 ITCM size (192KB)
#define DTCM_C0C2_ADDR                                      0xAC800000          /// R8 Cluster0 CORE2 DTCM address
#define DTCM_C0C2_SIZE                                      0x00040000          /// R8 Cluster0 CORE2 DTCM size (256KB)

/// @brief R8 Cluster0-Core3's TCM definitions
#define ITCM_C0C3_ADDR                                      0xAE000000          /// R8 Cluster0 CORE3 ITCM address
#define ITCM_C0C3_SIZE                                      0x00030000          /// R8 Cluster0 CORE3 ITCM size (192KB)
#define DTCM_C0C3_ADDR                                      0xAE800000          /// R8 Cluster0 CORE3 DTCM address
#define DTCM_C0C3_SIZE                                      0x00040000          /// R8 Cluster0 CORE3 DTCM size (256KB)

/// @brief R8 Cluster0 Shared TCM definitions
#define DTCM_C0SHARED_ADDR                                  0xA1000000          /// R8 Cluster0 shared DTCM address
#define DTCM_C0SHARED_SIZE                                  0x00040000          /// R8 Cluster0 shared DTCM size(256KB)

/// @brief R8 Cluster1-Core0's TCM definitions
#define ITCM_C1C0_ADDR                                      0xA9000000          /// R8 Cluster1 CORE0 ITCM address
#define ITCM_C1C0_SIZE                                      0x00030000          /// R8 Cluster1 CORE0 ITCM size (192KB)
#define DTCM_C1C0_ADDR                                      0xA9800000          /// R8 Cluster1 CORE0 DTCM address
#define DTCM_C1C0_SIZE                                      0x00020000          /// R8 Cluster1 CORE0 DTCM size (128KB)

/// @brief R8 Cluster1-Core1's TCM definitions
#define ITCM_C1C1_ADDR                                      0xAB000000          /// R8 Cluster1 CORE1 ITCM address
#define ITCM_C1C1_SIZE                                      0x00030000          /// R8 Cluster1 CORE1 ITCM size (192KB)
#define DTCM_C1C1_ADDR                                      0xAB800000          /// R8 Cluster1 CORE1 DTCM address
#define DTCM_C1C1_SIZE                                      0x00020000          /// R8 Cluster1 CORE1 DTCM size (128KB)

/// @brief R8 Cluster1-Core2's TCM definitions
#define ITCM_C1C2_ADDR                                      0xAD000000          /// R8 Cluster1 CORE2 ITCM address
#define ITCM_C1C2_SIZE                                      0x00030000          /// R8 Cluster1 CORE2 ITCM size (192KB)
#define DTCM_C1C2_ADDR                                      0xAD800000          /// R8 Cluster1 CORE2 DTCM address
#define DTCM_C1C2_SIZE                                      0x00020000          /// R8 Cluster1 CORE2 DTCM size (128KB)

/// @brief R8 Cluster1-Core3's TCM definitions
#define ITCM_C1C3_ADDR                                      0xAF000000          /// R8 Cluster1 CORE3 ITCM address
#define ITCM_C1C3_SIZE                                      0x00030000          /// R8 Cluster1 CORE3 ITCM size (192KB)
#define DTCM_C1C3_ADDR                                      0xAF800000          /// R8 Cluster1 CORE3 DTCM address
#define DTCM_C1C3_SIZE                                      0x00020000          /// R8 Cluster1 CORE3 DTCM size (128KB)

/// @brief R8 Cluster1 Shared TCM definitions
#define DTCM_C1SHARED_ADDR                                  0xA2000000          /// R8 Cluster1 shared DTCM address
#define DTCM_C1SHARED_SIZE                                  0x00040000          /// R8 Cluster1 shared DTCM size(128KB)

/// @brief HW IDS definition
#define HW_IDS_ADDR                                         0xDB000000          /// IDS adderss (shared)
#define HW_IDS_SO_ADDR                                      0xD010A000          /// IDS adderss (Strongly-order)
#define HW_IDS_AXI_ADDR                                     0x1B000000          /// AXI IDS adderss (shared)
#define HW_IDS_SIZE                                         0x00400000          /// IDS size (4MB)

/// @brief Global monitor definitions
#define GLOBAL_MONITOR_BAR                                  0xDBC20000          ///< Global Monitor base address
#define GLOBAL_MONITOR_REGION_SIZE                          7                   ///< Size of one global monitor region (actaul size is 2^7)
#define GLOBAL_MONITOR_REGION_MAX                           32                  ///< Number of global monitor region

/// @brief HW FCT SRAM definition
#define HW_FCTS_ADDR                                        0xDB400000          /// FCT SRAM adderss (shared)
#define HW_FCTS_SIZE                                        0x00200000          /// FCT SRAM size (2MB)

/// @brief HW DDR definitions
#define HW_DDR_ADDR                                         0x60000000          /// DDR address (shared)
#define HW_DDR_SIZE                                         0x40000000          /// DDR size (1GB)

/// @brief HW SPI definitions
#define HW_SPI_ADDR                                         0xDC000000          /// SPI address (shared)
#define HW_SPI_SIZE                                         0x04000000          /// SPI size (64MB)

/// @brief HW ACPDMA definitions
#define HW_M7C0_ACPDMA0_MEM_BASE_ADDR                       (0xE3140080)      /// M7C0 ACPDMA0 local memory address
#define HW_M7C0_ACPDMA1_MEM_BASE_ADDR                       (0xE3180080)      /// M7C0 ACPDMA1 local memory address
#define HW_M7C1_ACPDMA0_MEM_BASE_ADDR                       (0xE3240080)      /// M7C1 ACPDMA0 local memory address
#define HW_M7C1_ACPDMA1_MEM_BASE_ADDR                       (0xE3280080)      /// M7C1 ACPDMA1 local memory address
#define HW_ACPDMA_MEM_SIZE                                  (0x80)            /// ACPDMA local memory size

/// @brief M7 DTCM convert to R8
#define CONVERT_DTCM_ADDR_M7C0_TO_R8(X)                     (((X)- D0TCM_M7C0_ADDR) + 0x13030000)   ///< Convert DTCM address in M7 Core0 to R8
#define CONVERT_DTCM_ADDR_M7C1_TO_R8(X)                     (((X)- D0TCM_M7C1_ADDR) + 0x13050000)   ///< Convert DTCM address in M7 Core1 to R8
#define CONVERT_DTCM_ADDR_M7C0_TO_R8_FPP(X)                 (((X)- D0TCM_M7C0_ADDR) + 0xF3030000)   ///< Convert DTCM address in M7 Core0 to R8 FPP mapping
#define CONVERT_DTCM_ADDR_M7C1_TO_R8_FPP(X)                 (((X)- D0TCM_M7C1_ADDR) + 0xF3050000)   ///< Convert DTCM address in M7 Core1 to R8 FPP mapping

/// @brief M7[0] DTCM
#define M7_CORE0_DTCM_ADDR                                  (0xD3030000)      /// Convert DTCM address in M7 Core0 to M7 Core1

/// @brief M7[1] DTCM
#define M7_CORE1_DTCM_ADDR                                  (0xD3050000)      /// Convert DTCM address in M7 Core1 to M7 Core0


/// @brief C0 ITCM and DTCM convert to R8
#define CONVERT_C0SHARED_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C0SHARED_ADDR) + 0x01000000)   ///< Convert C0 shared DTCM in M7 to R8
#define CONVERT_C0C0ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C0C0_ADDR) + 0x08000000)   ///< Convert C0 core0 ITCM address in M7 to R8
#define CONVERT_C0C0DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C0C0_ADDR) + 0x08800000)   ///< Convert C0 core0 DTCM address in M7 to R8
#define CONVERT_C0C1ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C0C1_ADDR) + 0x0A000000)   ///< Convert C0 core1 ITCM address in M7 to R8
#define CONVERT_C0C1DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C0C1_ADDR) + 0x0A800000)   ///< Convert C0 core1 DTCM address in M7 to R8
#define CONVERT_C0C2ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C0C2_ADDR) + 0x0C000000)   ///< Convert C0 core2 ITCM address in M7 to R8
#define CONVERT_C0C2DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C0C2_ADDR) + 0x0C800000)   ///< Convert C0 core2 DTCM address in M7 to R8
#define CONVERT_C0C3ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C0C3_ADDR) + 0x0E000000)   ///< Convert C0 core3 ITCM address in M7 to R8
#define CONVERT_C0C3DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C0C3_ADDR) + 0x0E800000)   ///< Convert C0 core3 DTCM address in M7 to R8

/// @brief C1 ITCM and DTCM convert to R8
#define CONVERT_C1SHARED_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C1SHARED_ADDR) + 0x02000000)   ///< Convert C1 shared DTCM in M7 to R8
#define CONVERT_C1C0ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C1C0_ADDR) + 0x08000000)   ///< Convert C1 core0 ITCM address in M7 to R8
#define CONVERT_C1C0DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C1C0_ADDR) + 0x08800000)   ///< Convert C1 core0 DTCM address in M7 to R8
#define CONVERT_C1C1ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C1C1_ADDR) + 0x0A000000)   ///< Convert C1 core1 ITCM address in M7 to R8
#define CONVERT_C1C1DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C1C1_ADDR) + 0x0A800000)   ///< Convert C1 core1 DTCM address in M7 to R8
#define CONVERT_C1C2ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C1C2_ADDR) + 0x0C000000)   ///< Convert C1 core2 ITCM address in M7 to R8
#define CONVERT_C1C2DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C1C2_ADDR) + 0x0C800000)   ///< Convert C1 core2 DTCM address in M7 to R8
#define CONVERT_C1C3ITCM_ADDR_M7_TO_R8(X)                   (((X) - ITCM_C1C3_ADDR) + 0x0E000000)   ///< Convert C1 core3 ITCM address in M7 to R8
#define CONVERT_C1C3DTCM_ADDR_M7_TO_R8(X)                   (((X) - DTCM_C1C3_ADDR) + 0x0E800000)   ///< Convert C1 core3 DTCM address in M7 to R8

/// @brief M7 ITCM address convert from R8(Both LLPP and FPP) to M7
#define CONVERT_ITCM_ADDR_M7C0_R8_TO_M7(X)                  (((X) & 0x0000FFFF) + ITCM_M7C0_ADDR)   ///< Convert ITCM address in M7 Core0 from R8 to M7
#define CONVERT_ITCM_ADDR_M7C1_R8_TO_M7(X)                  (((X) & 0x0000FFFF) + ITCM_M7C1_ADDR)   ///< Convert ITCM address in M7 Core1 from R8 to M7

/// @brief M7 DTCM address convert from R8(Both LLPP and FPP) to M7
#define CONVERT_DTCM_ADDR_M7C0_R8_TO_M7(X)                  (((X) & 0x0000FFFF) + DTCM_M7C0_ADDR)   ///< Convert DTCM address in M7 Core0 from R8 to M7
#define CONVERT_DTCM_ADDR_M7C1_R8_TO_M7(X)                  (((X) & 0x0000FFFF) + DTCM_M7C1_ADDR)   ///< Convert DTCM address in M7 Core1 from R8 to M7

#define CONVERT_TCM_AXI_R8_TO_M7(X)                         ((X) + 0xA0000000)                        ///< Convert TCM address in R8 core to M7

/// @brief convert M7 DRAM address to physical address which is used by PCIe or Peripherals.
#define CONVERT_DRAM_ADDR_M7_TO_PHYSICAL_ADDR(X)                   (((X) - DIRECT_DRAM_ADDR) + DRAM_PHYSICAL_ADDRESS)
#define CONVERT_PHYSICAL_ADDR_TO_DRAM_ADDR_M7(X)                   (((X) - DRAM_PHYSICAL_ADDRESS) + DIRECT_DRAM_ADDR)

/// @brief convert R8 SOC&REG address(Both FPP and LLPP port) to M7
#define CONVERT_SOC_REG_ADDR_R8_TO_M7(X)                     (((X) & 0x0FFFFFFF) | 0xD0000000)       ///< convert SOC Device and Registers in R8 to M7
#ifdef __cplusplus
}
#endif
