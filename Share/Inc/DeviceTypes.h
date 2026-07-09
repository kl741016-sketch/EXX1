// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

//=============================================================================
//
//! @file DeviceTypes.h
//! @brief Header file of device data type, macro and variables.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "SysTypes.h"
#include "BitArray.h"
#include "MemorySection.h"
#include "HwConfig.h"
#include "FwConfig.h"

#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
typedef enum
{
    cNvmeFwiaFwllSq = 0,                                   ///< FWLL mode for normal read and write command (no multi-chunk)
                                                           ///< E2E Core1 Map to cNvmeFwiaDp0FwllXferQueue, E2E Core2 Map to cNvmeFwiaDp1FwllXferQueue
    cNvmeFwiaHwllSq,                                       ///< HWLL mode for read
                                                           ///< E2E Core1 Map to cNvmeFwiaDp0HwllXferQueue, E2E Core2 Map to cNvmeFwiaDp1HwllXferQueue
    cNvmeFwiaNumberOfDpSq
} NvmeFwiaDpSqId_t;

typedef enum
{
    cNvmeFwiaFwllDoneCq = 0,                               ///< FWLL mode Done (DTD or CC) for normal read and write command (no multi-chunk)
                                                           ///< Map to cNvmeFwiaDp0FwllXferQueue
    cNvmeFwiaHwllDoneCq,                                   ///< HWLL mode Done (DTD or CC) for read
                                                           ///< E2E Core1 Map to cNvmeFwiaDp0HwllXferQueue, E2E Core2 Map to cNvmeFwiaDp1HwllXferQueue
    cNvmeFwiaNumberOfDpCq
} NvmeFwiaDpCqId_t;

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define DIE_TO_CH(D)                ((D)   & gNfInfo.maskCh)
#define DIE_TO_CE(D)                (((D) >> gNfInfo.bitsCh) & gNfInfo.maskCe)
#define DIE_TO_LN(D)                ((D)  >> gNfInfo.bitsChCe)
#define LEH_TO_DIE(L,E,H)           (((L) << gNfInfo.bitsChCe) | ((E) << gNfInfo.bitsCh) | (H))

#define PAA_TO_DIE(paa)             ((paa.b.lun << gNfInfo.bitsChCe) | (paa.b.ce << gNfInfo.bitsCh) | paa.b.ch)

#define BTAG2HEX(c0)                (c0)
#define WTAG2HEX(c0,c1)             (c0+(c1<<8))
#define DWTAG2HEX(c0,c1,c2,c3)      (c0+(c1<<8)+(c2<<16)+(c3<<24))

//---------- Storage Types ----------//
// JEDEC STANDARD JESD218
// -- Solid-State Drive (SSD) Requirements and Endurance Test Method
// -- JESD218B.01 (JUNE 2016)
//    -- Annex C (normative): SSD Capacity
//    -- C.2 LBA Counts from Advertised Capacity for Low Capacity Drives
//       -- low capacity drive: a drive with an advertised capacity of 8000 GB or less
//       -- Applys on drives w/ capacity up to 8000GB
#define JEDEC_LC_GB_TO_LBA_512B(GB)     (21168 + ((U64) 1953504 * GB))
#define JEDEC_LC_LBA_TO_GB_512B(LBA)    ( (U64) ( (U64) ( (U64) LBA - 21168 ) ) / (U64) 1953504)

#define JEDEC_LC_GB_TO_LBA_4KB(GB)      ((U64) ((U64) 2646 + ((U64) 244188 * GB)))
#define JEDEC_LC_LBA_TO_GB_4KB(LBA)     ((U64) ((U64) LBA - (U64) 2646) / (U64) 244188)


//    -- C.3 LBA Counts from Advertised Capacity for High Capacity Drives
//       -- high capacity drive: a drive with an advertised capacity of greater than 8000 GB
//       -- Applys on drives w/ capacity greater than 8000GB

        // IEC 60027-2
#define IEC_DECIMAL_GB_TO_BYTE          ((U64)1000000000)
#define IEC_DECIMAL_TB_TO_BYTE          ((U64)1000000000000)

#define JEDEC_JESD218_CEILING_512B(LBA) ((LBA % (1<<21) == 0) ? LBA : ((LBA / (1<<21)) + 1) * (1<<21))
#define JEDEC_JESD218_CEILING_4KB(LBA)  ((LBA % (1<<18) == 0) ? LBA : ((LBA / (1<<18)) + 1) * (1<<18))

#define JEDEC_HC_GB_TO_LBA_512B(GB)     JEDEC_JESD218_CEILING_512B((GB / 512) * IEC_DECIMAL_GB_TO_BYTE)
#define JEDEC_HC_GB_TO_LBA_4KB(GB)      JEDEC_JESD218_CEILING_4KB(GB * IEC_DECIMAL_GB_TO_BYTE / 4096)

// JEDEC General Macro
#define JEDEC_GB_TO_LBA_512B(GB)    ((GB > 8000) ? JEDEC_HC_GB_TO_LBA_512B(GB) : JEDEC_LC_GB_TO_LBA_512B(GB))
#define JEDEC_GB_TO_LBA_4KB(GB)     ((GB > 8000) ? JEDEC_HC_GB_TO_LBA_4KB(GB) : JEDEC_LC_GB_TO_LBA_4KB(GB))

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
/// Initialize boot mode identifier
typedef enum InitBootMode_t
{
    cInitBootCold = 1,                                     ///< cold boot (power on)
    cInitBootWarm,                                         ///< warm boot
    cInitBootFwUpdated,                                    ///< Firmware is updated (preserve all host state)
    cInitBootPowerIsland,                                  ///< power island wake up (preserve all state)
    cInitBootUartDownload,                                 ///< boot from UART download mode
    cInitBootDeepPowerDown,                                ///< exit from Deep Power Down mode (preserve Core0 ATCM/B0TCM)
    cInitBootColdFAMode,                                   ///< fail occured in loader (power on)
    cInitBootRecovery
} InitBootMode_t;

/// Device Active State
typedef enum DeviceActiveState_t
{
    cDeviceInBootUp = 0,
    cDeviceInActive,
    cDeviceInIdle
} DeviceActiveState_t;

/// host data transfer flow control types
typedef enum XferFlowCtrl_t
{
    cXferHwll = 0,                                         ///< HWLL mode (IDS), Read command only
    cXferFwll                                              ///< FWLL mode (SSD)
} XferFlowCtrl_t;

typedef enum Alignment_t
{
    cAligned = 0,                                          ///< aligned
    cUnaligned                                             ///< unaligned
} Alignment_t;

/// I/O Command types
typedef enum IoCommandType_t
{
    cIoReadCommand = 0,                                    ///< read command
    cIoTrimCommand,                                        ///< trim command
    cIoWriteCommand,                                       ///< write command
    cNumberOfIoCommands                                    ///< number of I/O commands
} IoCommandType_t;

///  @brief  Nvme Command Type
typedef enum
{
    cSsdAddrByteMode  = 0,                                  ///< Byte mode
    cSsdAddrDwordMode = 1,                                  ///< DW mode
    cSsdAddrModeInvalid                                     ///< Invalid
} SsdAddressMode_t;

///  @brief  Nvme Ssd Fetcher Dw Mode
typedef enum
{
    cSsdFetcher_3DwMode = 0,                               ///< Ssd 3 Dw Mode
    cSsdFetcher_4DwMode = 1,                               ///< Ssd 4 Dw Mode
    cSsdFetcher_InvalidMode                                ///< Invalid
} SsdFetcherDwMode_t;

enum
{
    SSD_W_CACHE = 0,
    SSD_WO_CACHE,
    SSD_LIST_COUNT,
};

enum
{
    NormalMode      = 0,
    HostDirectMode
};

typedef uint32_t Lba_t;                                    ///< Logical Block Address (always 512B unit)
typedef uint32_t Hlba_t;                                   ///< Host Logical Block Address (HOST Block size)
typedef uint32_t Lma_t;                                    ///< Logical Media Address
typedef uint16_t SysCmdIndex_t;                            ///< System Command index
typedef uint32_t AuIndex_t;                                ///< Command specific AU index

typedef union
{
    uint8_t alldata[20];
    struct {
        union
        {
            uint32_t all32[2];                             ///< all flags
            struct
            {
                uint32_t laaStartBmp;
                uint32_t laaEndBmp;
            };
            struct
            {
                uint16_t jobIssueCnt;
                uint16_t jobDoneCnt;
                uint8_t  cauStartBmp;
                uint8_t  cauEndBmp;
                uint8_t  mauCnt;                           // 4K cnt
                uint8_t  rsvd;
            };
            struct
            {
                uint16_t znsLaaStartBmp;
                uint16_t znsLaaEndBmp;
                uint8_t  ssdStart;
                uint8_t  ssdEnd;
                uint8_t  zauCnt;
                uint8_t  rsvd3;
            };
        };
        uint16_t ssdIndex;                                 ///< SSD index
        uint16_t ssdCnt;                                   ///< SSD count
        uint16_t css;                                      ///< cache search status
        uint16_t nsid;                                     ///< Namesapce ID
        union
        {
            uint16_t all16;
            struct
            {
                uint16_t stream;                         ///< Stream ID
            };
            struct
            {
                uint16_t pool;                             ///< Pool ID
            };
        };
        uint8_t  prpRdy;                                   ///< PRP Ready
        union
        {
            uint8_t allFlags;                              ///< all flags
            struct
            {
                uint8_t flowCtrl   :2;                     ///< XferFlowCtrl_t flow control (non-streaming, IDS, streamingId1..7)
                uint8_t rsvdAttr   :1;                     ///< Xfer attribute
                uint8_t unxferFlag :1;                     ///< unXfer data flag
                uint8_t callBack   :1;                     ///< buffer fill completion call back
                uint8_t xferSetup  :2;                     ///< data xfer (see XferSetup_t)
                uint8_t metaMode   :1;                     ///< Meta Data Mode
            };
        };
    };
} BufDesc_Old_t;
COMPILE_ASSERT(sizeof(BufDesc_Old_t) == 20, "shall be 20 bytes size");

/// @brief Host command transfer attribute
typedef union
{
    uint32_t all;
    struct
    {
        union
        {
            uint16_t cmdId;                                ///< command  Id (unique identifier number from HAL)
            struct
            {
                uint16_t hcmdId     : 9;                   ///< hardware command Id (for HWLL)
                uint16_t funId      : 6;                   ///< hardware function Id (for SRIOV)
                uint16_t adminTag   : 1;                   ///< admin command tag
            };
        };

        uint16_t direction  :1;                            ///< data transfer direction (0=D2H, 1=H2D)
        uint16_t autoEoC    :1;                            ///< auto EoC
        uint16_t hostIrq    :1;                            ///< host interrupt request in case of autoEoC
        uint16_t mode       :2;                            ///< Transfer mode (Protocol specific)
        uint16_t chained    :1;                            ///< Transfer FIFO chained (HLD specific aggregation)
        uint16_t resetMode  :4;                            ///< (Hard/Soft) reset mode
        uint16_t rsvd       :6;                            ///< Reserve
    } b;
} fwk_XferAttr_t;
COMPILE_ASSERT(sizeof(fwk_XferAttr_t) == 4, "shall be 4 bytes size");

/// Address range information structure (8 bytes)
typedef struct AddressInfo_t
{
    //Lba_t lba;                                             ///< LBA (fixed block size, always 512B unit)
    // union
    // {
    //     uint32_t all;                                      ///< all flags
    //     struct
    //     {
    //         uint32_t nb                 :17;               ///< number of block (unit size depends on address type)
    //         uint32_t nsId               :9;                ///< name space identifier (zero based) to support 16NS
    //         uint32_t fua                :1;                ///< Force Unit Access
    //         uint32_t limitedRetry       :1;                ///< Limited Retry
    //         //uint32_t accessFrequency  :4;                ///< DSM Access Frequency
    //         uint32_t accessLatency      :2;                ///< DSM Access Latency
    //         uint32_t sequentialRequest  :1;                ///< indicates part of sequential access
    //         uint32_t incompressible     :1;                ///< indicates data is not compressible
    //         //uint32_t reserved         :1;                ///< reserved
    //     } flags;
    // };
    //union
    //{
        uint32_t bufferStartAddr;                          ///< host data buffer address
        uint32_t ssdIndex;                                 ///< SSD Index
   // };
} AddressInfo_t;
COMPILE_ASSERT(sizeof(AddressInfo_t)== 2 * 4, "shall be 12 bytes size");

/// Physical NAND Flash address
typedef struct
{
    uint8_t  ch;                                           ///< channel number
    uint8_t  dev;                                          ///< device number
    uint16_t col;                                          ///< column address
    uint32_t row;                                          ///< row address
} Pna_t;

/// Debug options when Host Reset occurs
typedef union ResetDebugOptions_t
{
    uint32_t all;
    struct
    {
        uint32_t assert      : 1;                          // Enable assertion
        uint32_t dump        : 1;                          // Enable to dump debugging information
    } b;
} ResetDebugOptions_t;

// #if (_SOC_REV_ == 0x00B0)
// /// @brief FCT Ssd Entry (3DWs)
// typedef struct
// {
//     //dw0
//     union
//     {
//         uint32_t all;
//         struct
//         {
//             uint32_t NEXTSSD_INDEX                     :16;  ///< [15: 0] Next Sub-Segment Descriptor Entry Index
//             uint32_t SUBSEG_STARTADDR1                 : 6;  ///< [21: 16] reserved
//             uint32_t RSVD22                            : 2;  ///< [22] Parity – Sub-Segment Start Address 0
//             uint32_t SUBSEG_ENDADDR1                   : 6;  ///< [29:24] Sub-Segment End Address 1
//             uint32_t RSVD30                            : 2;  ///< reserved
//         };
//     };
//
//     //dw1
//     uint32_t SUBSEG_STARTADDR0;                             ///< Sub-Segment Start Address 0
//
//     //dw2
//     uint32_t SUBSEG_ENDADDR0;                               ///< Sub-Segment End Address 0
// }NvmeSsd_t;
// COMPILE_ASSERT((3 * 4) == sizeof(NvmeSsd_t), "sizeof(NvmeSsd_t) shall be (3 * 4) bytes!");
// #else
    #if (SSD_FETCHER_4_DW_MODE == FALSE)
    #define DEFAULT_SSD_FETCHER_DW_MODE                       (cSsdFetcher_3DwMode)
    typedef struct NvmeSsd_t
    {
        uint16_t nextIndex;                             ///< DW[0]:next index

        union
        {
            uint16_t word3_all16;
            struct
            {
                uint16_t SUBSEG_STARTADDR1                 :6;  ///< [21: 16] Sub-Segment Start Address 1
                uint16_t PS                                :1;  ///< [22] Parity – Sub-Segment Start Address 0
                uint16_t PE                                :1;  ///< [23] Parity – Sub-Segment End Address 0
                uint16_t SUBSEG_ENDADDR1                   :6;  ///< [29:24] Sub-Segment End Address 1
                uint16_t PN                                :1;  ///< [30] Parity – Next SSD Entry Index
                uint16_t PU                                :1;  ///< [31] Parity – Sub-Segment Addresses 1
            }w3;
        };

        uint32_t startAddress;                          ///< DW[1]:start address

        uint32_t endAddress;                            ///< DW[2]:end address
    } NvmeSsd_t;
    COMPILE_ASSERT(sizeof(NvmeSsd_t) == (12), "The size of NvmeSsd_t shall be 12");
    #else
    #define DEFAULT_SSD_FETCHER_DW_MODE                       (cSsdFetcher_4DwMode)
    typedef struct NvmeSsd_t
    {
        uint16_t        nextIndex;                             ///< DW[0]:next index
        uint16_t        DoNotUse;                              ///< DW[0]:HW Addr Mapping, MARVEL: DO NOT USE IT

        uint32_t        startAddress;                          ///< DW[1]:start address

        uint32_t        endAddress;                            //< DW[2]:end address

        uint16_t        prevIndex;                             ///< DW[3]:prev index
        uint16_t        rsvd;                                  ///< DW[3]:rsvd
    } NvmeSsd_t;
    COMPILE_ASSERT(sizeof(NvmeSsd_t) == (16), "The size of NvmeSsd_t shall be 16");
    #endif
// #endif
typedef struct SsdTableMgr_t
{
    NvmeSsd_t*      pHostSsd;                              ///< pointer to Host Ssd's
    BitArray_t      bitArray;                              ///< bit array data
    uint32_t*       bitArrayBuffer;                        ///< bit array buffer
} SsdTableMgr_t;

#define PAA_SIZE_BYTE  (4) // (8)

/// @pma info
typedef union
{
    uint32_t all32;
    struct
    {
        uint32_t dbgFlag : 8;
        uint32_t srcIdx  : 8;
        uint32_t voltage : 9;
        uint32_t skip    : 5;
        uint32_t raid    : 2;
    } rr;
} Pma_t;
COMPILE_ASSERT(sizeof(Pma_t) == PAA_SIZE_BYTE, "shall be 4 bytes size");

/// @paa info
typedef union
{
    uint32_t all;
#if (CAU_SIZE == 4 * KBYTE)
    #if (_NAND_MODEL_ == NAND_TSB_BICS6_CTLC_1024G)
        struct
        {
            uint32_t page    :12;
            uint32_t plane   : 2;
            uint32_t block   :10;
            uint32_t rsvd    : 2;
            uint32_t ch      : 4; // 3: for 8ch; 4 for: 16ch
            uint32_t ce      : 1; // 2: for 4ce; 1 for: 2ce
            uint32_t lun     : 1;
        } b;
        struct
        {
            uint32_t row     :24;
            uint32_t rsvd    :8;
        } rough;
    #elif (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
        #if (_NAND_TYPE_ == NAND_3DTLC_2PL)
        struct
        {
            uint32_t page    :11;
            uint32_t plane   : 1;
            uint32_t block   :11;
            uint32_t rsvd    : 1;
            uint32_t ch      : 4;
            uint32_t ce      : 2;
            uint32_t lun     : 2;
        } b;

        struct
        {
            uint32_t row     :23;
            uint32_t rsvd    :9;
        } rough;
        #elif (_NAND_TYPE_ == NAND_3DTLC_4PL)
        struct
        {
            uint32_t page    :11;
            uint32_t plane   : 2;
            uint32_t block   :10;
            uint32_t rsvd    : 2;
            uint32_t ch      : 4;
            uint32_t ce      : 1;
            uint32_t lun     : 2;
        } b;
        struct
        {
            uint32_t row     :23;
            uint32_t rsvd    :9;
        } rough;
        #endif
    #else
        struct
        {
            uint32_t page    :11;
            uint32_t plane   : 1;
            uint32_t block   :12;
            uint32_t rsvd    : 2;
            uint32_t ch      : 4; // 3: for 8ch; 4 for: 16ch
            uint32_t ce      : 1; // 2: for 4ce; 1 for: 2ce
            uint32_t lun     : 1;
        } b;
        struct
        {
            uint32_t row     :24;
            uint32_t rsvd    :8;
        } rough;
    #endif
#elif (CAU_SIZE == 8 * KBYTE)
        struct
        {
            uint32_t page    :11;
            uint32_t plane   :1;
            uint32_t block   :12;
            uint32_t rsvd    :1;
            uint32_t ch      :3;
            uint32_t ce      :3;
            uint32_t lun     :1;
        } b;
#elif (CAU_SIZE == 16 * KBYTE)
        struct
        {
            uint32_t page    :11;
            uint32_t plane   :1;
            uint32_t block   :12;
            uint32_t ch      :3;
            uint32_t ce      :3;
            uint32_t lun     :2;
        } b;
#else
        #error "not supported!"
#endif
} Paa_t;
COMPILE_ASSERT(sizeof(Paa_t) == PAA_SIZE_BYTE, "shall be equal to paa bytes size");

#if (MEDIA_METADATA_SIZE == 12)
/// @aux info
typedef union
{
    uint32_t all32[3];
    struct{
        uint32_t rsvd;
        uint32_t snL;
        uint16_t snH;
        uint16_t hdr     :4;
        uint16_t bootGC  :1;
        uint16_t btGCdmy :1;
        uint16_t rsvd0   :7;
        uint16_t loop    :3;
    } tbl;
    struct{
        uint32_t laa;
        uint32_t snL;
        uint16_t snH;
        uint16_t hdr     :4;
        uint16_t bootGC  :1;
        uint16_t btGCdmy :1;
        uint16_t rsvd1   :7;
        uint16_t rsvd    :3;
    } data;
    struct{
        uint32_t paa;
        uint32_t temp;
        uint32_t loop    :21;
        uint32_t type    :8;
        uint32_t rsvd    :3;
    } ag;
    struct{
        uint32_t time;
        uint32_t desc    :10;
        uint32_t tid     :11;
        uint32_t rsvd0   :11;
        uint32_t rsvd;
    } bt;
    struct{
        uint32_t temp;
        uint32_t desc    :10;
        uint32_t tid     :11;
        uint32_t rsvd0   :11;
        uint32_t rsvd;
    } heat;
    struct{
        uint32_t offset;
        uint32_t history;
        uint32_t rsvd;
    } si;
    struct{
        uint32_t lbaL;
        uint32_t lbaH;
        uint32_t rsvd;
    } zone;
    struct{
        uint32_t esn;
        uint32_t type  :16;
        uint32_t jobIdx:16;
        uint32_t rsvd;
    } jour;
} Aux_t;
COMPILE_ASSERT(sizeof(Aux_t) == 12, "Aux sall be 12 bytes size");
#elif (MEDIA_METADATA_SIZE == 8)
typedef union
{
    uint32_t all32[2];
    struct{
        uint16_t snL;
        uint16_t snH;
        uint16_t hdr     :4;
        uint16_t bootGC  :1;
        uint16_t btGCdmy :1;
        uint16_t rsvd0   :7;
        uint16_t loop    :3;
    } tbl;
    struct{
        uint32_t laaL;
        uint32_t laaH;
        //uint16_t hdr     :4;
        //uint16_t bootGC  :1;
        //uint16_t btGCdmy :1;
        //uint16_t rsvd1   :7;
        //uint16_t rsvd    :3;
    } data;
    struct{
        uint32_t time;
        uint32_t desc    :10;
        uint32_t tid     :11;
        uint32_t rsvd0   :11;
    } bt;
    struct{
        uint32_t lbaH;
        uint32_t lbaL;
    } zone;
    struct{
        uint32_t paa;
        uint32_t loop    :16;
        uint32_t temp    :16;
    } ag;
    struct{
        uint32_t temp;
        uint32_t desc    :10;
        uint32_t tid     :11;
        uint32_t rsvd0   :11;
    } heat;
    struct{
        uint32_t offset;
        uint32_t history;
    } si;
    struct{
        uint32_t esn;
        uint32_t type    :16;
        uint32_t jobIdx  :16;
    } jour;
    struct{
        uint32_t laa;
        uint32_t nsId   : 8;
        uint32_t lbaBmp : 8;
        uint32_t uncBmp : 8;
        uint32_t rsvd   : 8;
    }wr;
}Aux_t;
COMPILE_ASSERT(sizeof(Aux_t) == 8, "Aux sall be 8 bytes size");
#endif

#if 0//(_MEDIA_ == MEDIA_NAND)
///@brief Nand Information
typedef struct
{
    uint32_t numCh                      :  5; ///< [0  :  4] number of channel
    uint32_t numCe                      :  4; ///< [5  :  8] number of ce
    uint32_t numLun                     :  2; ///< [9  : 10] number of lun
    uint32_t numDie                     :  9; ///< [11 : 19] number of die (ch * ce* lun)
    uint32_t numBank                    :  5; ///< [20 : 24] number of bank (ce* lun)
    uint32_t reserved0                  :  7; ///< [25 : 31] Reserved

    uint32_t numPage                    : 11; ///< [0  : 10] number of page
    uint32_t numPlane                   :  2; ///< [11 : 12] number of plane
    uint32_t reserved1                  : 19; ///< [13 : 31] Reserved

    uint32_t numBlockLogical            : 12; ///< [0  : 11] number of block per plane
    uint32_t numBlockPhysical           : 13; ///< [12 : 24] number of block per lun
    uint32_t numProgUnit                :  3; ///< [25 : 27] number of program page uint
    uint32_t numFrag                    :  3; ///< [28 : 30] number of frag per page
    uint32_t reserved2                  :  1; ///< [     31] Reserved

} NfInfo_t;
COMPILE_ASSERT(sizeof(NfInfo_t) == 12, "NAND Info sall be 12 bytes size");
#else
/// @brief Phyiscal NAND Flash media parameters (Assume all NANDs are same)
typedef struct
{
    uint8_t  id[8];              ///< Manufacturer Flash Id

    uint32_t userCapacity;       ///< unit:GB
    uint32_t rawCapacity;        ///< unit:GiB

    uint16_t sizePage;           ///< size of page (bytes)
    uint16_t sizeFullPage;       ///< size of full page (bytes)
    uint16_t sizeFrag;           ///< size of frag

    uint16_t numCh;              ///< number of channel
    uint16_t numCe;              ///< number of ce per channel
    uint16_t numLun;             ///< number of lun per ce
    uint16_t numDie;             ///< number of die (ch * ce * lun)
    uint16_t numBank;            ///< number of bank (ce * lun)
    uint16_t numPage;            ///< number of TLC/MLC page
    uint16_t numPlane;           ///< number of plane
    uint16_t numBlockLogical;    ///< number of block per plane
    uint16_t numBlockPhysical;   ///< number of block per lun
    uint16_t numProgUnit;        ///< number of program page unit
    uint16_t numFrag;            ///< number of frag per page

    uint16_t maskCh;             ///< mask of ch
    uint16_t maskCe;             ///< mask of ce
    uint16_t maskLun;            ///< mask of lun
    uint16_t maskDie;            ///< mask of Die
    uint16_t maskPlane;          ///< mask of plane
    uint16_t maskBank;           ///< mask of bank
    uint16_t maskFrag;           ///< mask of frag

    uint16_t bitsCe;             ///< bits of ce
    uint16_t bitsCh;             ///< bits of ch
    uint16_t bitsLun;            ///< bits of lun
    uint16_t bitsDie;            ///< bits of die
    uint16_t bitsBank;           ///< bits of bank
    uint16_t bitsPage;           ///< bits of TLC/MLC page
    uint16_t bitsPlane;          ///< bits of plane
    uint16_t bitsChCe;           ///< bits of ch and ce (bitsCh + bitsCe)
    uint16_t bitsFrag;           ///< bits of frag
    uint16_t bitsPerCell;        ///< bits per cell

    uint16_t numWl;              ///< number of wl per block
    uint16_t wlPerLayer;         ///< wl per layer
    uint16_t numLayer;           ///< number of layer per block

    // Remove Below Later
    uint32_t dataBytesPerPage;   ///< number of data bytes per Page
    uint32_t spareBytesPerPage;  ///< number of spare bytes per Page
    uint32_t pagesPerBlock;      ///< pages per block
    uint32_t blocksPerLun;       ///< blocks per Lun

    uint8_t  lunsPerDevice;      ///< LUNs per device
    uint8_t  planeAddressBits;   ///< number of plane(interleave) address bits
    uint8_t  bitsWlPerBlock;     ///< Bits wl per block
    uint8_t  bitsBlocksPerLun;   ///< Bits blocks per Lun (derivative value)
    uint8_t  reserved[24];       ///< Reserved

} NfInfo_t;
COMPILE_ASSERT((sizeof(NfInfo_t)) == 128, "128B fixed");
#endif

/// @brief NVMe TimeStamp Data Format
typedef struct
{
    union
    {
        uint64_t  all;
        struct
        {
            uint64_t time             :48;

            uint64_t synch            :1;  ///< bits[0]
            uint64_t timeStampOrigin  :3;  ///< bits[3 : 1]
            uint64_t reserved7_4      :4;  ///< bits[7 : 4]
            uint64_t SV               :8;  /// not on Nvme spec

        } field;
    };
} NvmeTimeStamp_t;

/// @brief NVMe TimeStamp Data Format
typedef struct
{
    union
    {
        uint8_t  all[512];
        struct
        {
            uint32_t Count ;
            uint32_t MsTime ;
            uint8_t revd[408];

        } field;
    };
} DASgetFeature_t;

///////////  NVME Getlogpage Telemtry Debug Event   /////////////////
/// @brief Firmware Assert Debug Event
typedef enum
{
    NVMe_Processing_Code = 0,
    Media_Code,
    Security_Code,
    Background_Code,
    FTL_Rebuild_Failed,
    FTL_Data_Mismatch,
    Other_Code
}Telemtry_AssertEvent;

/// @brief Media Debug Event
typedef enum
{
    XOR_Recovery = 0,             // XOR (or equivalent) Recovery Invoked.
    Uncorrectable_Errot,          // Uncorrectable Media Error
    Program_Error,                // Block Marked Bad Due to Program Error.
    Erase_Error,                  // Block Marked Bad Due to Erase Error.
    Read_Error,                   // Block Marked Bad Due to Read Error.
    Other_Error,                  // Block Marked bad Due to Other Error.
    Plane_Failure_Event           // Plane Failure Event.

}Telemtry_MediaEvent;

typedef union  //Namespace Attributes (NSATTR)
{
    uint8_t all;
    struct
    {
        uint8_t enable  : 1;
	    uint8_t state   : 2;
        uint8_t rsvd    : 5;
    };
} NsAttr_t;

/// @brief NVMe Name space

#pragma pack(push)
#pragma pack(1)
typedef struct //Need to Check Laa declaration
{
    // 8 + 8 + 8 + 8 + 4 + 4 + 2 + 2 = 44
    uint64_t NSZE;                  ///< namespace size    (host block unit)
    uint64_t NCAP;                  ///< namespace capacity (host block size unit)
    uint64_t laa_start;             ///< CAU start address (same as laa start)
    uint64_t laa_end;               ///< CAU end address (same as laa end, valid range till laa_end - 1)
    uint64_t Owner;               ///  Owner: The Function (Controller) which attached by this namespace
    uint16_t stream;                ///< stream ID for HDM(Host Direct mode)
    uint8_t  LBAF;                  ///< LBA Format
    uint8_t  Attach;                ///< indicate namespace attached
    uint8_t  Create;                ///< indicate namespace created
    NsAttr_t NsAttr;               ///< Namespace attributes bit 0 : write protection
    uint8_t  Nmic;                  ///< Namespace Multi-path I/O and Namespace Sharing Capabilities bit 0 : shared or private namespace
    uint8_t  MS         :1;         ///< Meta data Settings
    uint8_t  PI         :3;         ///< Protection Information
    uint8_t  PIL        :1;         ///< Protection Information Location
    uint8_t  change     :1;
    uint8_t  rsvd       :2;
    uint8_t  cau_shift;         ///< copy from Namespace table
    uint8_t  cau_mask;       ///< copy from Namespace table
    uint32_t hau_shift;      ///< copy from Namespace table (for performance purpose)
    uint32_t cache_bmp;
} NvmeNsMgrNamespace_t;
COMPILE_ASSERT(sizeof(NvmeNsMgrNamespace_t)==58,"check nvme nsid size = 58");
#pragma pack(pop)

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern volatile uint16_t smKernelTickPerSec;                                       //<KERNEL_TICK_PER_SEC >
extern volatile bool smPowerManagementFeatureDevSleep;                             //cPowerManagementFeatureDevSleep
extern volatile bool smPowerManagementFeatureDeviceInitiatedPowerManagement;       //cPowerManagementFeatureDeviceInitiatedPowerManagement

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
