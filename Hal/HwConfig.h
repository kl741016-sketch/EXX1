/*
    **********************************************************
    (c) Copyright Kioxia Corporation 2023 All Rights Reserved.
    Confidential.
    **********************************************************
*/

/***********************************************************************************
*
* @file HwConfig.h
*
* Define Hw Support Feature List.
*
***********************************************************************************/
#pragma once
#include "BuildCommon.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
// Target configuration (EVAL board and reference setting)
//-----------------------------------------------------------------------------
#define HW_CLOCK_FREQ_RATIO             1       // actual clock frequency ratio is 1:1
#define HW_BOOT_ROM                     TRUE    // HW has boot ROM, so ROM code initializes some blocks
#if ((_GENERATION_ == GENERATION_VAIL_A1) || (_GENERATION_ == GENERATION_VAIL_B0))
    #if(_DRAM_SIZE_ == 32768)
        #define HW_DRAM_ECC_ENABLE      (ENABLE)
    #else
        #define HW_DRAM_ECC_ENABLE      (ENABLE)
    #endif
#else
    #define HW_DRAM_ECC_ENABLE          (DISABLE)
#endif
#define HW_SRAM_ECC_ENABLE              (TRUE)  // ITCM, DTCM and IDS memory ECC

//-----------------------------------------------------------------------------
// Clock tree and frequency definitions
//-----------------------------------------------------------------------------
/// @brief  Clock source definition
#define SRC_OSC                         0
#define SRC_TBG_A                       1
#define SRC_TBG_B                       2
#define SRC_TBG_C                       3
#define SRC_TBG_D                       4
#define SRC_CPU                         8
#define SRC_RAB                         9
#define SRC_AXI                         10
#define SRC_UART                        11

//-----------------------------------------------------------------------------
// Hardware Cache definitions
//-----------------------------------------------------------------------------
#define HW_CACHE_ENABLE                 (FALSE)

//-----------------------------------------------------------------------------
// HOST - General definitions
//-----------------------------------------------------------------------------
/// @brief NVMe IP Generation
#define NVME_IP_GEN_1                   1                   // Marvell  Eldora              Series NVMe IP  (IO/Admin at same Core)
#define NVME_IP_GEN_2                   2                   // Marvell  Zao                 Series NVMe IP  (IO/Admin at same Core)
#define NVME_IP_GEN_3                   3                   // Marvell  NorthStar/Vail      Series NVMe IP  (IO/Admin at different Core)
#define NVME_IP                         NVME_IP_GEN_3

#define MAX_HCMD_Q_COUNT                (HW_MAX_ADMIN_CMD_INDEX + HW_MAX_IO_CMD_INDEX) ///< maximum number of host command queue entry count (Admin+Io Command)

#define NVME_MAX_DATA_TRANSFER_DW_SIZE  (NVME_MAX_DATA_TRANSFER_SIZE >> 2)

#if _DRAM_TYPE_ == DRAM_NONE
    #define RAM_DRIVE_BUFFER_SIZE       (16 * KBYTE)
    #define RAM_DRIVE_LBU_SIZE          MBYTE2LBU(1024)
#else
    #define CO_SUPPORT_FULLSPAN_RAMDISK FALSE

    #if (CO_SUPPORT_FULLSPAN_RAMDISK == TRUE)
        #define RAM_DRIVE_RESERVED_SIZE (32 * MBYTE)
        #define RAM_DRIVE_BUFFER_SIZE   (((uint64_t)smDramInfo.sizeMbyte << MBYTE_BIT) - RAM_DRIVE_RESERVED_SIZE)
    #else
        #define RAM_DRIVE_BUFFER_SIZE   (((uint64_t)smDramInfo.sizeMbyte << (MBYTE_BIT - 1)))
    #endif
    #define RAM_DRIVE_LBU_SIZE          MBYTE2LBU(RAM_DRIVE_BUFFER_SIZE / MBYTE)
#endif


#define NVME_NUM_OF_FW_SLOTS            2
//-----------------------------------------------------------------------------
// HOST - Logical block definitions
//-----------------------------------------------------------------------------
#define HLBU_DATA_SIZE                  512     ///< host block unit byte size (data only)
#define HLBU_ALIGN_4KB                  ((4096 / HLBU_DATA_SIZE) - 1)
#define HLBU_PREFER_128KB               ((131072 / HAU_SIZE) - 1)

//-----------------------------------------------------------------------------
// HOT - PCIe related definitions
//-----------------------------------------------------------------------------
/// PCI SubSys, Vendor and Device Ids
// #define MARVELL_PCIE_VENDOR_ID          0x1B4B
#define MARVELL_PCIE_DEVICE_ID          0x1333

//-----------------------------------------------------------------------------
// HOST - NVMe parameters and capabilities  limit definitions
//-----------------------------------------------------------------------------
#define CEL2KELVIN_CONVERTION           273

#define CO_SUPPORT_HLBA         (FALSE)

#if (CO_SUPPORT_HLBA == TRUE)
    #define HLBU_BCRC_SIZE                  4
    #define HLBU_HLBA_SIZE                  8       ///< HLBA size (0 for disabling)
    #define HLBU_MPECC_SIZE                 0       ///< MPECC size
    #define HLBA_RETRY                      FALSE
#else
    #define HLBU_BCRC_SIZE                  0
    #define HLBU_HLBA_SIZE                  0       ///< HLBA size (0 for disabling)
    #define HLBU_MPECC_SIZE                 0       ///< MPECC size
    #define HLBA_RETRY                      FALSE
#endif

#if (HLBU_BCRC_SIZE != 0)
    #define BCRC_ENABLE                     (TRUE)
    #define BCRC_LBA_PATTERN                (1)     // 0: all 0's, 1: LBA (4B), 2: Inverted LBA, 3: DWORD_MASK
#else
    #define BCRC_ENABLE                     (FALSE)
    #define BCRC_LBA_PATTERN                (1)     // 0: all 0's, 1: LBA (4B), 2: Inverted LBA, 3: DWORD_MASK
#endif

#if (HLBU_MPECC_SIZE != 0)
    #define MPECC_ENABLE                    (TRUE)
    #define MPECC_ERR_DETECT_MASK_READ      (TRUE)
    #define MPECC_ERR_DETECT_MASK_WRITE     (TRUE)
#else
    #define MPECC_ENABLE                    (FALSE)
    #define MPECC_ERR_DETECT_MASK_READ      (FALSE)
    #define MPECC_ERR_DETECT_MASK_WRITE     (FALSE)
#endif


#define PHAU_SIZE                       (HAU_SIZE + BCRC_SIZE + HLBU_HLBA_SIZE + HLBU_MPECC_SIZE)
#define PMAU_SIZE                       (PHAU_SIZE * HAU_PER_MAU)

#define NVME_NUM_OF_NAMESPACES          (32)
#define SUP_NUM_OF_NAMESPACES           (16)

//-----------------------------------------------------------------------------
// Host/Media Logical block definitions
//-----------------------------------------------------------------------------
#define AU_SIZE                         4096        ///< ECU allocation unit size

// IF CHANGE META SIZE , must check AU FMT
#define MEDIA_METADATA_SIZE             8           ///< Media AU_Size

#define HAU_SIZE                        4096        // or 512 ///< Host allocation unit size

#define LBA_PER_HAU_SFT                 0
#define RAM_DRIVE_LBA_SIZE              (RAM_DRIVE_LBU_SIZE >> 3)
#define LBA_TO_BYTE_SHIFT               12


#define HAU_ALIGN_4KB                  ((4096 / HAU_SIZE) - 1)
#define MAU_SIZE                        4096        ///< ECU allocation unit size

#define MBU_SIZE                        AU_SIZE     ///< media block unit byte size (data only)

#define CAU_SIZE                        4096        ///< Core allocation unit size for application layer (ex. L2P, cache size)

#define HBU_PER_MBU                     (MBU_SIZE / HLBU_DATA_SIZE)     ///< number of HBUs per MBU
#define HBU_PER_MBU_MASK                (HBU_PER_MBU - 1)               ///< mask of HBU_PER_MBU number

#define HAU_PER_CAU                     (CAU_SIZE / HAU_SIZE)
#define HAU_PER_CAU_MASK                (HAU_PER_CAU - 1)

#if HAU_PER_CAU == 1
    #define HAU_PER_CAU_SFT             0                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_CAU == 2
    #define HAU_PER_CAU_SFT             1                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_CAU == 4
    #define HAU_PER_CAU_SFT             2                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_CAU == 8
    #define HAU_PER_CAU_SFT             3                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_CAU == 16
    #define HAU_PER_CAU_SFT             4                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_CAU == 32
    #define HAU_PER_CAU_SFT             5                               ///< Log2 of HBU_PER_MBU
#else
    #error "unsupported size"
#endif

#define HAU_PER_MAU                     (MAU_SIZE / HAU_SIZE)
#define HAU_PER_MAU_MASK                (HAU_PER_MAU - 1)

#if HAU_PER_MAU == 1
    #define HAU_PER_MAU_SFT             0                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_MAU == 8
    #define HAU_PER_MAU_SFT             3                               ///< Log2 of HBU_PER_MBU
#elif HAU_PER_MAU == 16
    #define HAU_PER_MAU_SFT             4                               ///< Log2 of HBU_PER_MBU
#else
    #error "unsupported size"
#endif

#define MAU_PER_CAU                     (CAU_SIZE / MAU_SIZE)
#define MAU_PER_CAU_MASK                (MAU_PER_CAU - 1)

#if MAU_PER_CAU == 1
    #define MAU_PER_CAU_SFT             0                               ///< Log2 of HBU_PER_MBU
#elif MAU_PER_CAU == 2
    #define MAU_PER_CAU_SFT             1                               ///< Log2 of HBU_PER_MBU
#elif MAU_PER_CAU == 4
    #define MAU_PER_CAU_SFT             2                               ///< Log2 of HBU_PER_MBU
#else
    #error "unsupported size"
#endif


#define XOR_SUPPORT_CQ (TRUE)
// Select CPUs to enable DMAC queue, only 5 CPUs can use DMAC queue
#if (XOR_SUPPORT_CQ == TRUE)
    #if (_CLUSTER_ == _FE_CLUSTER_)
        #define XOR_CQ_ENABLE_CPU  TRUE
    #elif (_CLUSTER_ == _BE_CLUSTER_)
        #define XOR_CQ_ENABLE_CPU  TRUE
    #elif (_CLUSTER_ == _EX_CLUSTER_)
        #define XOR_CQ_ENABLE_CPU  FALSE
    #endif
#endif

//-----------------------------------------------------------------------------
// I/O
//-----------------------------------------------------------------------------
#define WRITE_MANUAL_CQ  (FALSE)
#define BE_WRITE_DONE_EN (TRUE)
//-----------------------------------------------------------------------------
// BUFFER/MEDIA - Segment and SSD definitions
//-----------------------------------------------------------------------------
#define SSD_FETCHER_4_DW_MODE           (FALSE)

// For Eldora-Plus, left shifting 2 bits to meet 34-bits PAE setting
#define SSD_ADDR_SHIFT                  2

//-----------------------------------------------------------------------------
// DRAM - Segment and SSD definitions
//-----------------------------------------------------------------------------


//-----------------------------------------------------------------------------
// I2C - Thermal Sensor
//-----------------------------------------------------------------------------
typedef enum
{
    cI2cDeviceTMP112_0 = 0,
    cI2cDeviceTMP112_1,
    cI2cDeviceTMP112_2,
    cI2cDeviceTMP112_3,
    cI2cNumberOfDevice
}I2cDevice_t;

