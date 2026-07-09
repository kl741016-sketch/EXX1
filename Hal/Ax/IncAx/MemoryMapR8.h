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
#define CORE_NUM_PER_CPU                                    0x4                 /// # of core number per CPU

/// @brief CPU types
#define CPU_TYPE                                            "cortex-r8"         /// CPU type
#define CPU0_TYPE                                           "cortex-r8"         /// CPU0 type
#define CPU1_TYPE                                           "cortex-r8"         /// CPU1 type

/// @brief CPU0-Core0's TCM definitions
#define ITCM_C0C0_ADDR                                      0x00000000          /// CPU0 CORE0 ITCM address
#define ITCM_C0C0_AXI_ADDR                                  0x08000000          /// AXI mapped CPU0 CORE0 ITCM address
#define ITCM_C0C0_SIZE                                      0x00030000          /// CPU0 CORE0 ITCM size (192KB)
#define DTCM_C0C0_ADDR                                      0x00800000          /// CPU0 CORE0 DTCM address
#define DTCM_C0C0_AXI_ADDR                                  0x08800000          /// AXI mapped CPU0 CORE0 DTCM address
#define DTCM_C0C0_SIZE                                      0x00040000          /// CPU0 CORE0 DTCM size (256KB)
#define DTCM_C0C0_BOOT_START                                0x00820000          /// FCL alloc  DTCM address in SBL
#define DTCM_COCO_BOOT_SIZE                                 0x00020000          /// FCL alloc  DTCM size in SBL
/// @brief CPU0-Core1's TCM definitions
#define ITCM_C0C1_ADDR                                      0x00000000          /// CPU0 CORE1 ITCM address
#define ITCM_C0C1_AXI_ADDR                                  0x0A000000          /// AXI mapped CPU0 CORE1 ITCM address
#define ITCM_C0C1_SIZE                                      0x00030000          /// CPU0 CORE1 ITCM size (192KB)
#define DTCM_C0C1_ADDR                                      0x00800000          /// CPU0 CORE1 DTCM address
#define DTCM_C0C1_AXI_ADDR                                  0x0A800000          /// AXI mapped CPU0 CORE1 DTCM address
#define DTCM_C0C1_SIZE                                      0x00040000          /// CPU0 CORE1 DTCM size (256KB)

/// @brief CPU0-Core2's TCM definitions
#define ITCM_C0C2_ADDR                                      0x00000000          /// CPU0 CORE2 ITCM address
#define ITCM_C0C2_AXI_ADDR                                  0x0C000000          /// AXI mapped CPU0 CORE2 ITCM address
#define ITCM_C0C2_SIZE                                      0x00030000          /// CPU0 CORE2 ITCM size (192KB)
#define DTCM_C0C2_ADDR                                      0x00800000          /// CPU0 CORE2 DTCM address
#define DTCM_C0C2_AXI_ADDR                                  0x0C800000          /// AXI mapped CPU0 CORE2 DTCM address
#define DTCM_C0C2_SIZE                                      0x00040000          /// CPU0 CORE2 DTCM size (256KB)

/// @brief CPU0-Core3's TCM definitions
#define ITCM_C0C3_ADDR                                      0x00000000          /// CPU0 CORE3 ITCM address
#define ITCM_C0C3_AXI_ADDR                                  0x0E000000          /// AXI mapped CPU0 CORE3 ITCM address
#define ITCM_C0C3_SIZE                                      0x00030000          /// CPU0 CORE3 ITCM size (192KB)
#define DTCM_C0C3_ADDR                                      0x00800000          /// CPU0 CORE3 DTCM address
#define DTCM_C0C3_AXI_ADDR                                  0x0E800000          /// AXI mapped CPU0 CORE3 DTCM address
#define DTCM_C0C3_SIZE                                      0x00040000          /// CPU0 CORE3 DTCM size (256KB)

/// @brief CPU0 Shared TCM definitions
#define DTCM_C0SHARED_ADDR                                  0x01000000          /// CPU0 shared DTCM address
#define DTCM_C0SHARED_SIZE                                  0x00040000          /// CPU0 shared DTCM size(256KB)

/// @brief CPU1-Core0's TCM definitions
#define ITCM_C1C0_ADDR                                      0x00000000          /// CPU1 CORE0 ITCM address
#define ITCM_C1C0_AXI_ADDR                                  0x09000000          /// AXI mapped CPU1 CORE0 ITCM address
#define ITCM_C1C0_SIZE                                      0x00030000          /// CPU1 CORE0 ITCM size (192KB)
#define DTCM_C1C0_ADDR                                      0x00800000          /// CPU1 CORE0 DTCM address
#define DTCM_C1C0_AXI_ADDR                                  0x09800000          /// AXI mapped CPU1 CORE0 DTCM address
#define DTCM_C1C0_SIZE                                      0x00020000          /// CPU1 CORE0 DTCM size (128KB)

/// @brief CPU1-Core1's TCM definitions
#define ITCM_C1C1_ADDR                                      0x00000000          /// CPU1 CORE1 ITCM address
#define ITCM_C1C1_AXI_ADDR                                  0x0B000000          /// AXI mapped CPU1 CORE1 ITCM address
#define ITCM_C1C1_SIZE                                      0x00030000          /// CPU1 CORE1 ITCM size (192KB)
#define DTCM_C1C1_ADDR                                      0x00800000          /// CPU1 CORE1 DTCM address
#define DTCM_C1C1_AXI_ADDR                                  0x0B800000          /// AXI mapped CPU1 CORE1 DTCM address
#define DTCM_C1C1_SIZE                                      0x00020000          /// CPU1 CORE1 DTCM size (128KB)

/// @brief CPU1-Core2's TCM definitions
#define ITCM_C1C2_ADDR                                      0x00000000          /// CPU1 CORE2 ITCM address
#define ITCM_C1C2_AXI_ADDR                                  0x0D000000          /// AXI mapped CPU1 CORE2 ITCM address
#define ITCM_C1C2_SIZE                                      0x00030000          /// CPU1 CORE2 ITCM size (192KB)
#define DTCM_C1C2_ADDR                                      0x00800000          /// CPU1 CORE2 DTCM address
#define DTCM_C1C2_AXI_ADDR                                  0x0D800000          /// AXI mapped CPU1 CORE2 DTCM address
#define DTCM_C1C2_SIZE                                      0x00020000          /// CPU1 CORE2 DTCM size (128KB)

/// @brief CPU1-Core3's TCM definitions
#define ITCM_C1C3_ADDR                                      0x00000000          /// CPU1 CORE3 ITCM address
#define ITCM_C1C3_AXI_ADDR                                  0x0F000000          /// AXI mapped CPU1 CORE3 ITCM address
#define ITCM_C1C3_SIZE                                      0x00030000          /// CPU1 CORE3 ITCM size (192KB)
#define DTCM_C1C3_ADDR                                      0x00800000          /// CPU1 CORE3 DTCM address
#define DTCM_C1C3_AXI_ADDR                                  0x0F800000          /// AXI mapped CPU1 CORE3 DTCM address
#define DTCM_C1C3_SIZE                                      0x00020000          /// CPU1 CORE3 DTCM size (128KB)

/// @brief CPU1 Shared TCM definitions
#define DTCM_C1SHARED_ADDR                                  0x02000000          /// CPU1 shared DTCM address
#define DTCM_C1SHARED_SIZE                                  0x00040000          /// CPU1 shared DTCM size(256KB)

/// @brief CPU2-Core0's TCM definitions
#define ITCM_C2C0_LLPP_ADDR                                 0x13020000          /// CPU2 CORE0 ITCM address
#define ITCM_C2C0_FPP_ADDR                                  0xF3020000          /// CPU2 CORE0 ITCM address
#define ITCM_C2C0_SIZE                                      0x00008000          /// CPU2 CORE0 ITCM size(32KB)
#define DTCM_C2C0_LLPP_ADDR                                 0x13030000          /// CPU2 CORE0 DTCM address
#define DTCM_C2C0_FPP_ADDR                                  0xF3030000          /// CPU2 CORE0 DTCM address
#define DTCM_C2C0_SIZE                                      0x00008000          /// CPU2 CORE0 DTCM size(32KB)

/// @brief CPU2-Core1's TCM definitions
#define ITCM_C2C1_LLPP_ADDR                                 0x13040000          /// CPU2 CORE1 ITCM address
#define ITCM_C2C1_FPP_ADDR                                  0xF3040000          /// CPU2 CORE1 ITCM address
#define ITCM_C2C1_SIZE                                      0x00008000          /// CPU2 CORE1 ITCM size(32KB)
#define DTCM_C2C1_LLPP_ADDR                                 0x13050000          /// CPU2 CORE1 DTCM address
#define DTCM_C2C1_FPP_ADDR                                  0xF3050000          /// CPU2 CORE1 DTCM address
#define DTCM_C2C1_SIZE                                      0x00008000          /// CPU2 CORE1 DTCM size(32KB)

/// @brief HW IDS definition
#define HW_IDS_ADDR                                         0x1B000000          /// IDS adderss (shared)
#define HW_IDS_SO_ADDR                                      0xEB000000          /// IDS adderss (Strongly-order)
#define HW_IDS_NS_ADDR                                      0xFB000000          /// IDS adderss (Non-shared)
#define HW_IDS_SIZE                                         0x00400000          /// IDS size (4MB)

/// @brief Global monitor definitions  // @SDK5.2 Need to Sync Later
#define GLOBAL_MONITOR_BAR                                  0x1BC20000          ///< Global Monitor base address
#define GLOBAL_MONITOR_REGION_SIZE                          7                   ///< Size of one global monitor region (actaul size is 2^7)
#define GLOBAL_MONITOR_REGION_MAX                           32                  ///< Number of global monitor region

/// @brief HW FCT SRAM definition
#define HW_FCTS_ADDR                                        0x1B400000          /// FCT SRAM adderss (shared)
#define HW_FCTS_SO_ADDR                                     0xEB400000          /// FCT SRAM adderss (Strongly-order)
#define HW_FCTS_NS_ADDR                                     0xFB400000          /// FCT SRAM adderss (Non-shared)
#define HW_FCTS_SIZE                                        0x00200000          /// FCT SRAM size (2MB)
#define RAID_INTERNAL_BUFFER_ADDR                           0x1B500000          ///< Mapped ECU internal RAID buffer address

/// @brief HW SPI definitions
#define HW_SPI_ADDR                                         0x1C000000          /// SPI address (shared)
#define HW_SPI_SO_ADDR                                      0xEC000000          /// SPI address (Strongly-order)
#define HW_SPI_NS_ADDR                                      0xFC000000          /// SPI address (Non-shared)
#define HW_SPI_SIZE                                         0x04000000          /// SPI size (64MB)

/// @brief DRAM definitions
#define DRAM_PHYSICAL_ADDRESS                               0x1000000000        /// DRAM physical address 0x10_0000_0000
#define DRAM_PHYSICAL_ADDRESS_8GB                           0x1200000000        /// DRAM physical address 0x10_0000_0000
#define DRAM_PHYSICAL_ADDRESS_16GB                          0x1400000000
#define DRAM_PHYSICAL_ADDRESS_32GB                          0x1800000000


#define DIRECT_DRAM_ADDR                                    0x20000000          /// AXI mapped DRAM direct address
#define DIRECT_DRAM_MAX_SIZE                                0xC0000000          /// AXI mapped DRAM direct max size (3GB)

/// @brief OP definitions
#define HW_OP_MEM_BASE_ADDR                                 0x1B402400          /// FCT OPERATION Memory address
#define HW_OP_MEM_SIZE                                      0x00005C00          /// 23K Bytes
#define HW_BC_MEM_BASE_ADDR                                 0x1B408000          /// FCT BUS CONTROL TABLE address (HW_FCTS_ADDR + 0x8000)
#define HW_BC_MEM_SIZE                                      0x00008000          /// 32K Bytes
#define HW_OP_BC_MEM_SIZE_EACH_CH                           0x00010000          /// Each channel op and bc size (byte)

/// @brief NVMe definitions
#define HW_NVME_REG_FPP_ADDR                                0xF5000000          /// NVMe REG FPP memory address
#define HW_NVME_REG_LLPP_ADDR                               0x15000000          /// NVMe REG FPP memory address
#define HW_NVME_REG_SIZE                                    0x00400000            /// NVMe REG memory mapping size
#define HW_NVME_RAM_FPP_ADDR                                0xF5400000          /// NVMe RAM FPP memory address
#define HW_NVME_RAM_LLPP_ADDR                               0x15400000          /// NVMe RAM LLPP memory address
#define HW_NVME_RAM_SIZE                                    0x00400000            /// NVMe RAM memory mapping size

/// @brief convert R8 DRAM address to physical address which is used by PCIe or Peripherals.
#define CONVERT_DRAM_ADDR_R8_TO_PHYSICAL_ADDR(X)            (((X) - DIRECT_DRAM_ADDR) + DRAM_PHYSICAL_ADDRESS)
#define CONVERT_SHARE_ADDR_R8_TO_M7(X)                                       ((X) - 0xC0000000)
#ifdef __cplusplus
}
#endif
