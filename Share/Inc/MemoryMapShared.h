// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
    This computer program contains confidential and proprietary information, and may
    NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
    electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
    into another language without the express written permission from Solid State
    Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================

//=============================================================================
//
/*
//! @file
//! @brief Shared variables declaration
//!
    FILE:   MemoryMapShared.h

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared Memory Addressing Define

    STRUCTURE

*/
//
//=============================================================================
#pragma once
#include "BuildCommon.h"

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/
#define DDR_AXI_M72R8(addr)                 (addr - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR)
#define DDR_AXI_R82M7(addr)                 (addr - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR)
#define DDR_R8AXI2DRAM_ADDR(addr)           (addr - HW_DDR_R8_ADDR + HW_DDR_GLOBAL_ADDR)
#define DDR_M7AXI2DRAM_ADDR(addr)           (addr - HW_DDR_M7_ADDR + HW_DDR_GLOBAL_ADDR)

//================================== IDS Memory Define ===========================================================
/// @brief HW IDS definition
#define HW_IDS_R8_ADDR              0x1B000000                      /// IDS adderss (shared)
#define HW_IDS_M7_ADDR              0xDB000000                      /// IDS adderss (shared)
#if (_GENERATION_ == GENERATION_VAIL_B0)
    #define HW_IDS_SHARED_SIZE          0x0047F800                  /// IDS size (4.5MB - 2KB)
#else
    #define HW_IDS_SHARED_SIZE          0x003FF800                  /// IDS size (4MB - 2KB)
#endif

/// @brief IDS memory bitmap
#define IPCCQ_INIT_DONE_BMP_SIZE    (4 * 10)                        /// 1 DW per core, 8*R8 + 2*M7
#define IPCCQ_BMP_SIZE_PER_CORE     ((768 / 8) * 2)                 /// 192B per core to support 768 Queues(SQ and CQ)
#define IPCCQ_BMP_SIZE              (IPCCQ_BMP_SIZE_PER_CORE * 10)  /// 1920B for cores to support 768 Queues(SQ and CQ)
#define NVMEQ_INIT_DONE_SIZE        (1 * 4)                         /// 2B per core (4R8+1M7) to support 12 Queues
#define DSMQ_BMP_SIZE               (4 * 4)                         /// 2B per core (4 R8) to support 12 Queue Packs(SQ/CQ)
#define XORQ_BMP_SIZE               (1 * 4)                         /// 4B for cores to synchronize the status of queue mode initialization
#define NVME_INIT_DONE_SIZE         (1 * 4)                         /// 4B for cores to synchronize the status of NVMe initialization
#define HW_IDS_BMP_SIZE             (2 * 0x400)                     /// Total Bitmap 0x7C4 (1988 Bytes)

#define HW_IDS_PCIE_SIZE            (96 * 0x400)                    /// ToDo: Align (98 KB)
#define PLP_INIT_DONE_SIZE          (4 * 10)

// cluster 2
#define HW_IDS_M7C0_SIZE            ( 34 * 0x400)                   /// 32 KB
#define HW_IDS_M7C1_SIZE            ( 10 * 0x400)                   /// 32 KB
#define HW_IDS_CLU2_SHARE_SIZE      (  1 * 0x400)                   /// 32 KB for Share Data in Cluster2

// cluster 0
#define HW_IDS_C0C0_SIZE            ( 30 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C0C1_SIZE            ( 14 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C0C2_SIZE            ( 72 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C0C3_SIZE            ( 14 * 0x400)                   /// 32 KB for Code
#define HW_IDS_CLU0_SHARE_SIZE      (  1 * 0x400)                   /// 32 KB for Share Data in Cluster0

// cluster 1
#define HW_IDS_C1C0_SIZE            ( 14 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C1C1_SIZE            ( 14 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C1C2_SIZE            ( 22 * 0x400)                   /// 32 KB for Code
#define HW_IDS_C1C3_SIZE            ( 14 * 0x400)                   /// 32 KB for Code
#define HW_IDS_CLU1_SHARE_SIZE      (  1 * 0x400)                   /// 32 KB for Share Data in Cluster1
// --Total 512 KB--

// shared
#define HW_IDS_SHARE_SIZE           ( 40 * 0x400)                   /// 256 KB

#define HW_IDS_HWLL_SIZE            (512 * 0x400)                   /// 512 KB for HWLL

// Alloc
// #define HW_IDS_M7SH_ALLOC_SIZE      (256 * 0x400)                   /// 256 KB (1536 KB = 1.5MB)
#define HW_IDS_M7SH_ALLOC_SIZE      (1 * 0x400)                   /// 256 KB (1536 KB = 1.5MB)

// Address Define-------------------------------------------------------------
#define HW_IDS_R8_BMP_ADDR          (HW_IDS_R8_ADDR)
#define HW_IDS_M7_BMP_ADDR          (HW_IDS_M7_ADDR)

#define HW_IDS_PCIE_ADDR            (HW_IDS_R8_BMP_ADDR + HW_IDS_BMP_SIZE)

// cluster 2
#define HW_IDS_M7C0_ADDR            ((HW_IDS_PCIE_ADDR + HW_IDS_PCIE_SIZE - HW_IDS_R8_ADDR) + HW_IDS_M7_ADDR)
#define HW_IDS_M7C1_ADDR            (HW_IDS_M7C0_ADDR + HW_IDS_M7C0_SIZE)
#define HW_IDS_C2SH_ADDR            (HW_IDS_M7C1_ADDR + HW_IDS_M7C1_SIZE)

// --cluster 0
#define HW_IDS_C0C0_ADDR            (((HW_IDS_C2SH_ADDR + HW_IDS_CLU2_SHARE_SIZE) - HW_IDS_M7_ADDR) + HW_IDS_R8_ADDR)
#define HW_IDS_C0C1_ADDR            (HW_IDS_C0C0_ADDR + HW_IDS_C0C0_SIZE)
#define HW_IDS_C0C2_ADDR            (HW_IDS_C0C1_ADDR + HW_IDS_C0C1_SIZE)
#define HW_IDS_C0C3_ADDR            (HW_IDS_C0C2_ADDR + HW_IDS_C0C2_SIZE)
#define HW_IDS_C0SH_ADDR            (HW_IDS_C0C3_ADDR + HW_IDS_C0C3_SIZE)
// --cluster 1
#define HW_IDS_C1C0_ADDR            (HW_IDS_C0SH_ADDR + HW_IDS_CLU0_SHARE_SIZE)
#define HW_IDS_C1C1_ADDR            (HW_IDS_C1C0_ADDR + HW_IDS_C1C0_SIZE)
#define HW_IDS_C1C2_ADDR            (HW_IDS_C1C1_ADDR + HW_IDS_C1C1_SIZE)
#define HW_IDS_C1C3_ADDR            (HW_IDS_C1C2_ADDR + HW_IDS_C1C2_SIZE)
#define HW_IDS_C1SH_ADDR            (HW_IDS_C1C3_ADDR + HW_IDS_C1C3_SIZE)

// Share Variable in SOC
#define HW_IDS_R8SH_ADDR            (HW_IDS_C1SH_ADDR + HW_IDS_CLU1_SHARE_SIZE)
#define HW_IDS_M7SH_ADDR            ((HW_IDS_R8SH_ADDR - HW_IDS_R8_ADDR) + HW_IDS_M7_ADDR)

// cluster all used
#define HW_M7_IDS_FREE_TO_USE       (HW_IDS_M7SH_ADDR + HW_IDS_SHARE_SIZE)                                                      //User need to make sure no overlapped
#define HW_R8_IDS_FREE_TO_USE       ((HW_M7_IDS_FREE_TO_USE + HW_IDS_M7SH_ALLOC_SIZE - HW_IDS_M7_ADDR) + HW_IDS_R8_ADDR)        //User need to make sure no overlapped
#define HW_M7_IDS_FREE_END          (HW_M7_IDS_FREE_TO_USE + HW_IDS_M7SH_ALLOC_SIZE)                                            //User need to make sure no overlapped

// minicode
#define HW_SHARED_SPM_CODE_SIZE     (0x100)
#define HW_IDS_R8_MINI_CODE_ADDR    (HW_IDS_R8_ADDR + HW_IDS_SHARED_SIZE)
#define HW_IDS_M7_MINI_CODE_ADDR    (HW_IDS_M7_ADDR + HW_IDS_SHARED_SIZE + HW_SHARED_SPM_CODE_SIZE)
#define HW_IDS_MINI_CODE_END_ADDR   (HW_IDS_R8_MINI_CODE_ADDR + (HW_SHARED_SPM_CODE_SIZE * 2))

//================================== DRAM Memory Define ===========================================================
/// @brief HW DRAM definition
#define HW_DDR_GLOBAL_ADDR          (0x1000000000ULL)   /// 37-bit DDR base address
#define HW_DDR_R8_ADDR              0x20000000          /// DDR adderss (shared)
#define HW_DDR_R8_SIZE              0xC0000000          /// DDR SIZE (shared)

#define HW_DDR_M7_ADDR              0x60000000          /// DDR adderss (shared)
#define HW_DDR_M7_SIZE              0x40000000          /// DDR SIZE (shared)

/// @brief DDR memory for spinlock
#define SPIN_LOCK_ID_MAX            32                          /// Number of spinlock
#define SPIN_LOCK_MEM_SIZE          (SPIN_LOCK_ID_MAX * 128)    /// Size of DDR memory for spinlock
#define HW_DDR_SYSINFO_SIZE         (0x2000000)                 /// 32 MB Max
#define HW_DDR_SLC_RMP_SIZE         (0x15000)                   /// 84KB Remap
#define HW_DDR_DRAMMAP_SIZE         (0x4000)                    /// 16KB Dram alloc map
#define HW_DDR_DP_SIZE              (0x1000)                    /// 4KB
#define HW_DDR_MINIDUMP_SIZE        (0x80000)                   /// 512 KB
#define HW_DDR_FULLDUMP_SIZE        (0x6400000)                 /// 100 MB
#define HW_DDR_WORKLOADLOG_SIZE     (0x10000)                   /// 64 KB
#define HW_DDR_WORKLOADLOGPREV_SIZE (0x1000)                    /// 4 KB
#define HW_DDR_PLPEXDUMP_SIZE       (0x5000)                    /// 20 KB

// Apend TRACE LOG
#define HW_DDR_TRACELOG_INFO_SIZE   (0x800)                    /// 2KB
#define HW_DDR_TRACELOG_SIZE        (0xF0000)                  /// 960KB
#define HW_DDR_TRACELOG_SS_SIZE     (0x100)                    /// 256Byte
#define HW_DDR_MIQUESIZE_SIZE       (0x4000)                   /// 16384Byte

#define HW_DDR_TOTAL_SIZE           (3072 * 0x100000)   /// 3GB

///===== Define Dram code size per cpu =====
#define HW_DDR_DWFW_SIZE            (4    * 0x100000)       /// 4 MB

// Cluster 2
#define HW_DDR_M7C0_CODE_SIZE       (1    * 0x100000)       /// 1 MB
#define HW_DDR_M7C1_CODE_SIZE       (1    * 0x100000)       /// 1 MB
#define HW_DDR_M7SH_ALLOC_SIZE      (256  * 0x100000)       /// 512 MB (Share Data by Dynamic alloc in cluster2)
#define HW_DDR_M7_TOTAL_SIZE        (HW_DDR_M7C0_CODE_SIZE + HW_DDR_M7C1_CODE_SIZE + HW_DDR_M7SH_ALLOC_SIZE)

// Cluster 0
#define HW_DDR_C0C0_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C0C1_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C0C2_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C0C3_CODE_SIZE       (1    * 0x80000)       /// 512 KB

// Cluster 1
#define HW_DDR_C1C0_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C1C1_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C1C2_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_C1C3_CODE_SIZE       (1    * 0x80000)       /// 512 KB
#define HW_DDR_SHARE_DATA_SIZE      (2    * 0x1000)        ///  8 KB (Share Data)
#define HW_DDR_OTFDATA_SIZE         (32   * 0x100000)      /// 32 MB (Share Data by OTF)
#define HW_DDR_R8OTFDATA_SIZE       (24   * 0x100000)      /// 24 MB (Share Data by OTF)
#define HW_DDR_M7OTFDATA_SIZE       (8    * 0x100000)      ///  8 MB (Share Data by OTF)

//BCM
#define BCM_KEY_IV_SIZE                 (1    * 0x400)         /// 1024  Byte
#define BCM_MODULUS_SIZE                (1    * 0x180)         /// 384 Byte
#define BCM_EXPONENT_SIZE               (1    * 0x180)         /// 384 Byte
#define BCM_MAIN_CODE_SIZE              (5    * 0x100000)      /// 5MB
#define BCM_SIGNATURE_SIZE              (1    * 0x180)         /// 384 Byte
#define BCM_AES_DECRYPTED_CODE_SRC_SIZE (4    * 0x100000)      /// 4MB
#define BCM_AES_DECRYPTED_CODE_DST_SIZE (4    * 0x100000)      /// 4MB
///===== Define Dram area addr per cpu =====
// SPIN LOCK
#define SPIN_LOCK_R8_ADDR           0x20000000                  /// Spinlock base address for R8
#define SPIN_LOCK_M7_ADDR           0x60000000                  /// Spinlock base address for M7

///===== Define Dram cacheable area addr (256MB) =====
#define FW_DDR_BCM_KEY_IV_ADDR      (SPIN_LOCK_R8_ADDR + SPIN_LOCK_MEM_SIZE)
#define FW_DDR_BCM_EXPONENT_ADDR    (FW_DDR_BCM_KEY_IV_ADDR + BCM_KEY_IV_SIZE)
#define FW_DDR_BCM_MODULUS_ADDR     (FW_DDR_BCM_EXPONENT_ADDR + BCM_EXPONENT_SIZE)
#define FW_DDR_BCM_MAIN_CODE_ADDR   (FW_DDR_BCM_MODULUS_ADDR + BCM_MODULUS_SIZE)
#define FW_DDR_BCM_SIGNATURE_ADDR   (FW_DDR_BCM_MAIN_CODE_ADDR + BCM_MAIN_CODE_SIZE )
#define FW_DDR_BCM_DECRYPTED_SRC_ADDR (FW_DDR_BCM_SIGNATURE_ADDR + BCM_SIGNATURE_SIZE)
#define FW_DDR_BCM_DECRYPTED_DST_ADDR (FW_DDR_BCM_DECRYPTED_SRC_ADDR + BCM_AES_DECRYPTED_CODE_SRC_SIZE)

// cluster 0 dram code
#define HW_DDR_C0C0_CODE_ADDR       (FW_DDR_BCM_DECRYPTED_DST_ADDR + BCM_AES_DECRYPTED_CODE_DST_SIZE)
#define HW_DDR_C0C1_CODE_ADDR       (HW_DDR_C0C0_CODE_ADDR + HW_DDR_C0C0_CODE_SIZE)
#define HW_DDR_C0C2_CODE_ADDR       (HW_DDR_C0C1_CODE_ADDR + HW_DDR_C0C1_CODE_SIZE)
#define HW_DDR_C0C3_CODE_ADDR       (HW_DDR_C0C2_CODE_ADDR + HW_DDR_C0C2_CODE_SIZE)
// cluster 1 dram code
#define HW_DDR_C1C0_CODE_ADDR       (HW_DDR_C0C3_CODE_ADDR + HW_DDR_C0C3_CODE_SIZE)
#define HW_DDR_C1C1_CODE_ADDR       (HW_DDR_C1C0_CODE_ADDR + HW_DDR_C1C0_CODE_SIZE)
#define HW_DDR_C1C2_CODE_ADDR       (HW_DDR_C1C1_CODE_ADDR + HW_DDR_C1C1_CODE_SIZE)
#define HW_DDR_C1C3_CODE_ADDR       (HW_DDR_C1C2_CODE_ADDR + HW_DDR_C1C2_CODE_SIZE)

// cluster2
#define HW_DDR_M7C0_CODE_ADDR       ((HW_DDR_C1C3_CODE_ADDR + HW_DDR_C1C3_CODE_SIZE) - HW_DDR_R8_ADDR + HW_DDR_M7_ADDR) // HW_DDR_R8_ADDR mapping to HW_DDR_M7_ADDR
#define HW_DDR_M7C1_CODE_ADDR       (HW_DDR_M7C0_CODE_ADDR  + HW_DDR_M7C0_CODE_SIZE)

// Dram share data
#define HW_DDR_R8SHDARA_ADDR        ((HW_DDR_M7C1_CODE_ADDR + HW_DDR_M7C1_CODE_SIZE) - HW_DDR_M7_ADDR + HW_DDR_R8_ADDR)
#define HW_DDR_M7SHDARA_ADDR        (HW_DDR_M7C1_CODE_ADDR  + HW_DDR_M7C1_CODE_SIZE)

// SLC Remap
#define HW_DDR_R8SLCRMP_ADDR        (HW_DDR_R8SHDARA_ADDR + HW_DDR_SHARE_DATA_SIZE)
#define HW_DDR_M7SLCRMP_ADDR        (HW_DDR_M7SHDARA_ADDR + HW_DDR_SHARE_DATA_SIZE)

// Sysinfo
#define HW_DDR_R8SYSINFO_ADDR       (HW_DDR_R8SLCRMP_ADDR + HW_DDR_SLC_RMP_SIZE)
#define HW_DDR_M7SYSINFO_ADDR       (HW_DDR_M7SLCRMP_ADDR + HW_DDR_SLC_RMP_SIZE)

// DDR Map
#define HW_DDR_R8DRAMMAP_ADDR       (HW_DDR_R8SYSINFO_ADDR + HW_DDR_SYSINFO_SIZE)
#define HW_DDR_M7DRAMMAP_ADDR       (HW_DDR_M7SYSINFO_ADDR + HW_DDR_SYSINFO_SIZE)

// Device Property
#define HW_DDR_R8DP_ADDR            (HW_DDR_R8DRAMMAP_ADDR + HW_DDR_DRAMMAP_SIZE)
#define HW_DDR_M7DP_ADDR            (HW_DDR_M7DRAMMAP_ADDR + HW_DDR_DRAMMAP_SIZE)

// Main Device Property
#define HW_DDR_R8MDP_ADDR            (HW_DDR_R8DP_ADDR + HW_DDR_DP_SIZE)
#define HW_DDR_M7MDP_ADDR            (HW_DDR_M7DP_ADDR + HW_DDR_DP_SIZE)

// Backup Device Property
#define HW_DDR_R8BDP_ADDR            (HW_DDR_R8MDP_ADDR + HW_DDR_DP_SIZE)
#define HW_DDR_M7BDP_ADDR            (HW_DDR_M7MDP_ADDR + HW_DDR_DP_SIZE)

// OnTheFly Data
#define HW_DDR_R8OTFDATA_ADDR       (HW_DDR_R8BDP_ADDR + HW_DDR_DP_SIZE)
#define HW_DDR_M7OTFDATA_ADDR       (HW_DDR_M7BDP_ADDR + HW_DDR_DP_SIZE)

// Download Firmware Buffer
#define HW_DDR_R8DWFW_ADDR          (HW_DDR_R8OTFDATA_ADDR + HW_DDR_OTFDATA_SIZE)
#define HW_DDR_M7DWFW_ADDR          (HW_DDR_M7OTFDATA_ADDR + HW_DDR_OTFDATA_SIZE)

// Mini Dump
#define HW_DDR_R8MINIDUMP_ADDR      (HW_DDR_R8DWFW_ADDR + HW_DDR_DWFW_SIZE)
#define HW_DDR_M7MINIDUMP_ADDR      (HW_DDR_M7DWFW_ADDR + HW_DDR_DWFW_SIZE)

// Work Load Log
#define HW_DDR_R8WORKLOADLOG_ADDR   (HW_DDR_R8MINIDUMP_ADDR + HW_DDR_MINIDUMP_SIZE)
#define HW_DDR_M7WORKLOADLOG_ADDR   (HW_DDR_M7MINIDUMP_ADDR + HW_DDR_MINIDUMP_SIZE)

// Work Load Log (Previous)
#define HW_DDR_R8WLLPREV_ADDR       (HW_DDR_R8WORKLOADLOG_ADDR + HW_DDR_WORKLOADLOG_SIZE)
#define HW_DDR_M7WLLPREV_ADDR       (HW_DDR_M7WORKLOADLOG_ADDR + HW_DDR_WORKLOADLOG_SIZE)

// Apend Ttace Log
// Ttacelog info
#define HW_DDR_R8TRACELOG_INFO_ADDR (HW_DDR_R8WLLPREV_ADDR + HW_DDR_WORKLOADLOGPREV_SIZE)
#define HW_DDR_M7TRACELOG_INFO_ADDR (HW_DDR_M7WLLPREV_ADDR + HW_DDR_WORKLOADLOGPREV_SIZE)

// Ttacelog 960K
#define HW_DDR_R8TRACELOG_ADDR      (HW_DDR_R8TRACELOG_INFO_ADDR + HW_DDR_TRACELOG_INFO_SIZE)
#define HW_DDR_M7TRACELOG_ADDR      (HW_DDR_M7TRACELOG_INFO_ADDR + HW_DDR_TRACELOG_INFO_SIZE)

// Tracelog snapshot 256 byte
#define HW_DDR_R8TRACELOG_SS_ADDR   (HW_DDR_R8TRACELOG_ADDR + HW_DDR_TRACELOG_SIZE)
#define HW_DDR_M7TRACELOG_SS_ADDR   (HW_DDR_M7TRACELOG_ADDR + HW_DDR_TRACELOG_SIZE)

// PLP Exception Dump
#define HW_DDR_R8PLPEXDUMP_ADDR     (HW_DDR_R8TRACELOG_SS_ADDR + HW_DDR_TRACELOG_SS_SIZE)
#define HW_DDR_M7PLPEXDUMP_ADDR     (HW_DDR_M7TRACELOG_SS_ADDR + HW_DDR_TRACELOG_SS_SIZE)

// MI qBaseAddr Inband
#define HW_DDR_R8IBQBASE_ADDR       (HW_DDR_R8PLPEXDUMP_ADDR + HW_DDR_PLPEXDUMP_SIZE)
#define HW_DDR_M7IBQBASE_ADDR       (HW_DDR_M7PLPEXDUMP_ADDR + HW_DDR_PLPEXDUMP_SIZE)

// MI qBaseAddr Outband
#define HW_DDR_R8OBQBASE_ADDR       (HW_DDR_R8IBQBASE_ADDR + HW_DDR_MIQUESIZE_SIZE)
#define HW_DDR_M7OBQBASE_ADDR       (HW_DDR_M7IBQBASE_ADDR + HW_DDR_MIQUESIZE_SIZE)

// Dynamic alloc
#define HW_DDR_R8SHALLOC_ADDR       (HW_DDR_R8OBQBASE_ADDR + HW_DDR_MIQUESIZE_SIZE + HW_DDR_M7SH_ALLOC_SIZE)
#define HW_DDR_M7SHALLOC_ADDR       (HW_DDR_M7OBQBASE_ADDR + HW_DDR_MIQUESIZE_SIZE)
