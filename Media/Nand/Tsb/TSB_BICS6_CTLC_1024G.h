#pragma once

/// @brief SOC dependent information
// #define NAND_TYPE                                         0x30                                                                            ///00h:MLC,10h:TLC-A, 11h:TLC-B,20h:Oneshot MLC-A, 21h:Oneshot MLC-B,30h:Oneshot TLC-A, 31h:Oneshot TLC-B, 32h:Oneshot TLC-C, 33h: Oneshot TLC-D,40h:QLC-A
#define NAND_TYPE_HEADER_FILE_STRING                      "TSB_3D_TLC.h"                                                                  /// NAND_TYPE source file string
#define NAND_TYPE_SOURCE_FILE_STRING                      "TSB_3D_TLC.c"                                                                  /// NAND_TYPE header file string
#define LDPC_TYPE                                         0x0A                                                                            ///00h:A17a, 01h:A17b, 02h:CC3a, 03h:CC3b, 04h:D3a, 05h:D3b, 06h:E3a, 07h:E3b, 08h:EE3a, 09h:EE3b, 0Ah:F3a, 0Bh:F3b, 0Ch:G2a, 0Dh:G2b, 0Eh:G3a, 0Fh:G3b,10h:H3a, 11h:H3b, 12h:H4b, 13h:I3a, 14h:I3b, 15h:K3a, 16h:K3b, 17h:K5a, 18h:L4_2b, 19h:N5a, 1Ah:R3a, 1Bh:R3b, 1Ch:T3a, 1D:T3b, 1E:U3a, 1Fh:U3b,20h:V3a, 21h:V3b, 22h:W3a, 23h:W3b, 24h:X4a, 25h:X4b, 26h:Z4_2a, 27h:a10a, 28h:zz9a, 29h:A17c, 2Ah:A17d, 2Bh:G2c, 2Ch:G2d, 2Dh:G2e, 2Eh:G2f, 2Fh:G2g,30h:W3c, 31h:W3d, F0h:A0 0:Soft bit value 0 indicates reliable bit, 1:Soft bit value 1 indicates reliable bit
#define LDPC_TYPE_HEADER_FILE_STRING                      "LDPC_0AH.h"                                                                    /// LDPC_TYPE header file string
#define RELIABLE_SOFT_BIT                                 0x01                                                                            ///0:Soft bit value 0 indicates reliable bit, 1:Soft bit value 1 indicates reliable bit
// #define AU_SIZE                                           0x1000                                                                          /// AU_Size
#define DEVICE_NUM                                        0x8

/// @brief NAND String information
#define NAND_VENDOR_NAME                                  "TSB"
#define NAND_PACKAGE_NAME                                 "BiCS6 cTLC 1024Gb"
#define NAND_FULL_NAME                                    "TSB BiCS6 cTLC 1024Gb"

/// @brief NAND ID information
#define NAND_ID0_4D                                        0x98
#define NAND_ID1_4D                                        0x48                                                                            ///0x3E:SDP&DDP, 0x48:ODP
#define NAND_ID2_4D                                        0xA8                                                                            ///0x98:SDP&DDP, 0x99:ODP
#define NAND_ID3_4D                                        0x03
#define NAND_ID4_4D                                        0x7A                                                                            ///0x76:SDP&DDP, 0x7A:ODP
#define NAND_ID5_4D                                        0xE5
#define NAND_ID_4D                                         {0x98,0x48,0xA8,0x03,0x7A,0xE5}  // 4CE 1LUN

#define NAND_ID0_8D                                        0x98
#define NAND_ID1_8D                                        0x49                                                                            ///0x3E:SDP&DDP, 0x48:ODP
#define NAND_ID2_8D                                        0xA9                                                                            ///0x98:SDP&DDP, 0x99:ODP
#define NAND_ID3_8D                                        0x03
#define NAND_ID4_8D                                        0x7E                                                                            ///0x76:SDP&DDP, 0x7A:ODP
#define NAND_ID5_8D                                        0xE5
#define NAND_ID_8D                                         {0x98,0x49,0xA9,0x03,0x7E,0xE5}  // 4CE 2LUN

#define NAND_ID0_16D                                       0x98
#define NAND_ID1_16D                                       0x48                                                                            ///0x3E:SDP&DDP, 0x48:ODP
#define NAND_ID2_16D                                       0xA8                                                                            ///0x98:SDP&DDP, 0x99:ODP
#define NAND_ID3_16D                                       0x03
#define NAND_ID4_16D                                       0x7A                                                                            ///0x76:SDP&DDP, 0x7A:ODP
#define NAND_ID5_16D                                       0xE5
#define NAND_ID_16D                                        {0x98,0x48,0xA8,0x03,0x7A,0xE5}  // 16TB ???

#define MAX_READID_TYPE_NUM                                0x3

/// @brief NAND Toggle Frequency
#define NAND_TGL2_100M                                    0x4                                                                             ///4:100MHz/200MBps
#define NAND_TGL2_133M                                    0x5                                                                             ///5:133MHz/266MBps
#define NAND_TGL2_166M                                    0x6                                                                             ///5:166MHz/333MBps
#define NAND_TGL2_200M                                    0x7                                                                             ///5:200MHz/400MBps
#define NAND_TGL2_266M                                    0x8                                                                             ///5:266MHz/533MBps
#define NAND_TGL2_333M                                    0x9                                                                             ///5:333MHz/666MBps
#define NAND_TGL2_400M                                    0xA                                                                             ///5:400MHz/800MBps
#define NAND_TGL2_533M                                    0xB                                                                             ///5:533MHz/1066MBps
#define NAND_TGL2_600M                                    0xC                                                                             ///5:600MHz/1200MBps

/// @brief NAND Interface Type
#define NAND_IF_TYPE_JEDEC                                0x0                                                                             ///0:JEDEC, 1:ONFI
#define NAND_IF_TYPE_ONFI                                 0x1                                                                             ///0:JEDEC, 1:ONFI

/// @brief NAND Interface Mode
#define NAND_IF_MODE_ASY                                  0x0                                                                             ///0:ASYNC
#define NAND_IF_MODE_SDR                                  0x1                                                                             ///1:SDR
#define NAND_IF_MODE_NVDDR                                0x2                                                                             ///2:NVDDR
#define NAND_IF_MODE_TG1                                  0x3                                                                             ///3:TG1
#define NAND_IF_MODE_NVDDR2                               0x4                                                                             ///4:NVDDR2
#define NAND_IF_MODE_TG2                                  0x5                                                                             ///5:TG2

/// @brief NAND Interface information
#define NAND_IF_TYPE                                      NAND_IF_TYPE_JEDEC                                                              ///0:JEDEC, 1:ONFI
#define NAND_IF_POWER_ON_MODE                             NAND_IF_MODE_TG2                                                                ///0:ASYNC, 1:SDR, 2:NVDDR, 3:TG1, 4:NVDDR2, 5:TG2
#define NAND_IF_MODE                                      NAND_IF_MODE_TG2                                                                ///0:ASYNC, 1:SDR, 2:NVDDR, 3:TG1, 4:NVDDR2, 5:TG2
#define NAND_IF_SPEED_MIN                                 NAND_TGL2_100M                                                                  ///4:100MHz, 5:133MHz, 6:166MHz, 7: 200MHz, 8:266MHz, 9:333MHz, 10:400MHz, 11:533MHz, 12:600MHz
#define NAND_IF_SPEED_POWER_ON                            NAND_TGL2_200M                                                                  ///4:100MHz, 5:133MHz, 6:166MHz, 7: 200MHz, 8:266MHz, 9:333MHz, 10:400MHz, 11:533MHz, 12:600MHz
#define NAND_IF_SPEED_RUN_TIME                            NAND_TGL2_600M                                                                  ///4:100MHz, 5:133MHz, 6:166MHz, 7: 200MHz, 8:266MHz, 9:333MHz, 10:400MHz, 11:533MHz, 12:600MHz
#define NAND_IF_SPEED_MAX                                 NAND_TGL2_600M                                                                  ///4:100MHz, 5:133MHz, 6:166MHz, 7: 200MHz, 8:266MHz, 9:333MHz, 10:400MHz, 11:533MHz, 12:600MHz

/// @brief NAND AIPR Feature
#define NAND_AIPR_FEATURE                                 (ENABLE)                                                                       /// # AIPR Feature

/// @brief NAND SET FEATURE WO BUSYTIME
#define NAND_SET_FEATURE_WO_BUSYTIME_ENABLE               (DISABLE)

/// @brief NAND Configuration information
#define NAND_BITS_PER_CELL                                0x3                                                                             /// # of bits per Cell
#define NAND_PLANES                                       0x4                                                                             /// # of Planes of Lun
#define NAND_BLOCKS_PER_LUN                               0xE4C                                                                           /// # of Blocks per Lun
#define NAND_BLOCKS_PER_PLANE                             0x393                                                                           /// # of Blocks per Plane
#define NAND_PAGES_PER_BLOCK                              0x97E                                                                           /// # of Pages per Block
#define NAND_PAGE_SIZE                                    0x47A0                                                                          /// Page size
#define NAND_DATA_SIZE_PER_PAGE                           0x4000                                                                          /// Main data size
#define NAND_SPARE_SIZE_PER_PAGE                          0x7A0                                                                           /// Spare data  size
#define NAND_AUS_PER_PAGE                                 0x4                                                                             /// # of AUs per Page
#define NAND_AUS_PER_WL                                   0xC                                                                             /// # of AUs per WL
#define NAND_AUS_PER_PLANE                                0x4                                                                             /// # of AUs per Plane
#define NAND_AUS_PER_PLANES                               0x10                                                                            /// # of AUs per all Planes
#define NAND_SUBPAGES_PER_WL                              0x3                                                                             /// # of  SubPages per WL
#define NAND_WLS_PER_BLOCK                                0x334                                                                           /// # of WLs per block(include ELS WLs)
#define NAND_WLS_PER_BLOCK_SLC                            0x334                                                                           /// # of WLs per block in SLC mode (include ELS WLs)
#define NAND_WLS_TLC_PER_BLOCK                            0x325                                                                           /// # of TLC WLs per block
#define NAND_WLS_ELS_PER_BLOCK                            0xF                                                                             /// # of ELS WLs per block
#define NAND_WLS_PER_LAYER                                0x5                                                                             /// # of WLs per layer
#define NAND_WLS_PER_ADDR_GAP                             0x3                                                                             /// # of WLs per address gap
#define NAND_PLANE_LSB                                    0xB                                                                             /// Plane LSB
#define NAND_BLOCK_LSB                                    0xD                                                                             /// Block LSB
#define NAND_LUN_LSB                                      0x17                                                                            /// Lun LSB
#define NAND_PLANES_BITS                                  0x2                                                                             /// # of bits of NAND_PLANES
#define NAND_BLOCKS_PER_LUN_BITS                          0xC                                                                             /// # of bits of NAND_BLOCKS_PER_LUN
#define NAND_BLOCKS_PER_PLANE_BITS                        0xA                                                                             /// # of bits of NAND_BLOCKS_PER_PLANE
#define NAND_PAGES_PER_BLOCK_BITS                         0xC                                                                             /// # of bits of NAND_PAGES_PER_BLOCK
#define NAND_PAGE_SIZE_BITS                               0xF                                                                             /// # of bits of NAND_PAGE_SIZE
#define NAND_AUS_PER_PAGE_BITS                            0x2                                                                             /// # of bits of NAND_AUS_PER_PAGE
#define NAND_AUS_PER_PLANE_BITS                           0x2                                                                             /// # of bits of NAND_AUS_PER_PLANE
#define NAND_AUS_PER_PLANES_BITS                          0x3                                                                             /// # of bits of NAND_AUS_PER_PLANES
#define NAND_SUBPAGES_PER_WL_BITS                         0x2                                                                             /// # of bits of NAND_SUBPAGES_PER_WL
#define NAND_WLS_PER_BLOCK_BITS                           0xA                                                                             /// # of bits of NAND_WLS_PER_BLOCK
#define NAND_PLANES_MASK                                  0x3                                                                             /// Bitmask of NAND_PLANES_BITS
#define NAND_BLOCKS_PER_LUN_MASK                          0xFFF                                                                           /// Bitmask of NAND_BLOCKS_PER_LUN_BITS
#define NAND_BLOCKS_PER_PLANE_MASK                        0x3FF                                                                           /// Bitmask of NAND_BLOCKS_PER_PLANE_BITS
#define NAND_PAGES_PER_BLOCK_MASK                         0x7FF                                                                           /// Bitmask of NAND_PAGES_PER_BLOCK_BITS
#define NAND_PAGE_SIZE_MASK                               0x7FFF                                                                          /// Bitmask of NAND_PAGE_SIZE_BITS
#define NAND_AUS_PER_PAGE_MASK                            0x3                                                                             /// Bitmask of NAND_AUS_PER_PAGE_BITS
#define NAND_AUS_PER_PLANE_MASK                           0x3                                                                             /// Bitmask of NAND_AUS_PER_PLANE_BITS
#define NAND_AUS_PER_PLANES_MASK                          0x7                                                                             /// Bitmask of NAND_AUS_PER_PLANES_BITS
#define NAND_SUBPAGES_PER_WL_MASK                         0x3                                                                             /// Bitmask of NAND_SUBPAGES_PER_WL_BITS
#define NAND_WLS_PER_BLOCK_MASK                           0x3FF                                                                           /// Bitmask of NAND_WLS_PER_BLOCK_BITS

/// @brief NAND Set Feature Retry Count
#define SET_FEATURE_RETRY_CNT                             0x5

/// @brief NAND Driver strength information
// #define NAND_DRIVER_STRENGTH_UNDERDRIVE                   0x2
// #define NAND_DRIVER_STRENGTH_DEFAULT                      0x4
// #define NAND_DRIVER_STRENGTH_OVERDRIVE1                   0x6

/// @brief NAND Training Information
#define NAND_DCC_TRAIN_RETRY_CNT                          (2)
#define NAND_READ_DQ_TRAIN_SIZE                           (16)
#define NAND_WRITE_DQ_TRAIN_SIZE                          (96)

/// @brief Read DQ Training information
#define READ_DQ_INVERSE_SETTING                           0x35
#define READ_DQ_1ST_PATTERN                               0x5A
#define READ_DQ_2ST_PATTERN                               0x82

/// @brief NAND Command definition
/// None Use
#define NAND_READ_CMD0                                    0x00                                                                            /// [00h] -<C1C2+R1R2R3> - 30h - tR
#define NAND_READ_CMD1                                    0x30                                                                            /// 00h -<C1C2+R1R2R3> - [30h] - tR
#define NAND_READ_CMD2                                    0x00                                                                            /// NA
#define NAND_READ_CMD3                                    0x60                                                                            /// [60h] - <C1C2+R1R2R3> - [60h] - <C1'C2'+R1'R2'R2'> - 30h - tR
#define NAND_READ_CMD4                                    0x05                                                                            /// [05h] - <C1C2+R1R2R3> - E0h
#define NAND_READ_CMD5                                    0xE0                                                                            /// 05h - <C1C2+R1R2R3> - [E0h]
#define NAND_READ_CMD6                                    0x35                                                                            /// 00h - <C1C2+R1R2R3> - 00h - <C1C2+R1'R2'R3'> - [35h] - tR
#define NAND_READ_CMD7                                    0x32                                                                            /// 00h - <C1C2+R1R2R3> - [32h] - tDCBSYW1 - 00h -  <C1C2+R1'R2'R3'> - 30h - tR
#define NAND_READ_CMD8                                    0x05                                                                            /// [05h] - <C1C2+R1R2R3> - E0h - RDATA
#define NAND_PROG_CMD0                                    0x80                                                                            /// [80h] - <C1C2+R1R2R3> - WDATA - 10h - tPROG
#define NAND_PROG_CMD1                                    0x10                                                                            /// 80h - <C1C2+R1R2R3> - WDATA - [10h] - tPROG
#define NAND_PROG_CMD2                                    0x11                                                                            /// 80h - <C1C2+R1R2R3> - WDATA - [11h] -  tDCBSYW1 - 80h - <C1C2+R1'R2'R3'> - WDATA - 10h - tPROG
#define NAND_PROG_CMD3                                    0x80                                                                            /// 80h - <C1C2+R1R2R3> - WDATA - 11h -  tDCBSYW1 - [80h] - <C1C2+R1'R2'R3'> - WDATA - 10h - tPROG
#define NAND_PROG_CMD4                                    0x85                                                                            /// [85h] - <C1C2+R1R2R3> - WDATA
#define NAND_PROG_CMD5                                    0x1A                                                                            /// 80h - <C1C2+R1R2R3> - WDATA - [1Ah] - tDCBSYW3
#define NAND_ERASE_CMD0                                   0x60                                                                            /// [60h] - <R1R2R3> - D0h - tBERASE
#define NAND_ERASE_CMD1                                   0xD0                                                                            /// 60h - <R1R2R3> - [D0h] - tBERASE
#define NAND_ERASE_CMD2                                   0x00                                                                            /// NA
#define NAND_STATUS_CMD0                                  0x70                                                                            ///
#define NAND_STATUS_CMD0_EN_ROW                           0x00                                                                            ///
#define NAND_STATUS_CMD0_FAIL_BIT                         0x00                                                                            ///
#define NAND_STATUS_CMD0_PL0_FAIL_BIT                     0x01                                                                            /// Fail bit for Plane0, Multiplane
#define NAND_STATUS_CMD0_PL1_FAIL_BIT                     0x02                                                                            /// Fail bit for Plane1, Multiplane
#define NAND_STATUS_CMD0_PL2_FAIL_BIT                     0x03                                                                            /// Fail bit for Plane2, Multiplane
#define NAND_STATUS_CMD0_PL3_FAIL_BIT                     0x04                                                                            /// Fail bit for Plane3, Multiplane
#define NAND_STATUS_CMD0_READY_BIT                        0x06                                                                            ///
#define NAND_STATUS_CMD1                                  0x78                                                                            ///
#define NAND_STATUS_CMD1_EN_ROW                           0x01                                                                            ///
#define NAND_STATUS_CMD1_FAIL_BIT                         0x00                                                                            ///
#define NAND_STATUS_CMD1_PL0_FAIL_BIT                     0x01                                                                            /// Fail bit for Plane0, Multiplane
#define NAND_STATUS_CMD1_PL1_FAIL_BIT                     0x02                                                                            /// Fail bit for Plane1, Multiplane
#define NAND_STATUS_CMD1_PL2_FAIL_BIT                     0x03                                                                            /// Fail bit for Plane2, Multiplane
#define NAND_STATUS_CMD1_PL3_FAIL_BIT                     0x04                                                                            /// Fail bit for Plane3, Multiplane
#define NAND_STATUS_CMD1_READY_BIT                        0x06                                                                            ///
#define NAND_STATUS_CMD2                                  0xF1                                                                            ///
#define NAND_STATUS_CMD2_EN_ROW                           0x00                                                                            ///
#define NAND_STATUS_CMD2_FAIL_BIT                         0x00                                                                            ///
#define NAND_STATUS_CMD2_PL0_FAIL_BIT                     0x01                                                                            /// Fail bit for Plane0, Multiplane
#define NAND_STATUS_CMD2_PL1_FAIL_BIT                     0x02                                                                            /// Fail bit for Plane1, Multiplane
#define NAND_STATUS_CMD2_PL2_FAIL_BIT                     0x03                                                                            /// Fail bit for Plane2, Multiplane
#define NAND_STATUS_CMD2_PL3_FAIL_BIT                     0x04                                                                            /// Fail bit for Plane3, Multiplane
#define NAND_STATUS_CMD2_READY_BIT                        0x06                                                                            ///
#define NAND_STATUS_CMD3                                  0xF2                                                                            ///
#define NAND_STATUS_CMD3_EN_ROW                           0x00                                                                            ///
#define NAND_STATUS_CMD3_FAIL_BIT                         0x00                                                                            ///
#define NAND_STATUS_CMD3_PL0_FAIL_BIT                     0x01                                                                            /// Fail bit for Plane0, Multiplane
#define NAND_STATUS_CMD3_PL1_FAIL_BIT                     0x02                                                                            /// Fail bit for Plane1, Multiplane
#define NAND_STATUS_CMD3_PL2_FAIL_BIT                     0x03                                                                            /// Fail bit for Plane2, Multiplane
#define NAND_STATUS_CMD3_PL3_FAIL_BIT                     0x04                                                                            /// Fail bit for Plane3, Multiplane
#define NAND_STATUS_CMD3_READY_BIT                        0x06
#define NAND_STATUS_PLANE_MASK                            0xF                                                                             ///
#define NAND_SOFT_READ_XNOR_CMD0                          0xCB                                                                            /// XNOR between SBn data and SBp data, cmd0
#define NAND_SOFT_READ_XNOR_CMD1                          0x3F                                                                            /// XNOR between SBn data and SBp data, cmd1
#define NAND_SOFT_READ_TERMINATE                          0xFF                                                                            /// Terminate soft bit read
/// Use
#define NAND_PREFIX_BYTE0                                 0x01                                                                            /// Prefix
#define NAND_PREFIX_BYTE1                                 0x02                                                                            /// Prefix
#define NAND_PREFIX_BYTE2                                 0x03                                                                            /// Prefix
#define NAND_PREFIX_BYTE3                                 0x04                                                                            /// Prefix
#define NAND_PREFIX_BYTE4                                 0xA2                                                                            /// Prefix
#define NAND_PREFIX_BYTE5                                 0xA4                                                                            /// Prefix

/// @brief NAND PE count information
#define NAND_LIMIT_WE_TLC_BLOCK_COUNT                     0x2710
#define NAND_LIMIT_WE_PSLC_BLOCK_COUNT                    0xC350

/// @brief NAND Timing information
#define NAND_TPROG_TLC_PROGRAM                            0x666
#define NAND_TPROG_PSLC_PROGRAM                           0x82
#define NAND_TREAD_TLC_PAGE                               0x32
#define NAND_TREAD_PSLC_PAGE                              0x23
#define NAND_TREAD_FAST_PAGE                              0x2D
#define NAND_TERASE_INTERVAL                              0x64
#define NAND_TPROG_INTERVAL                               0x28
#define NAND_TREAD_INTERVAL                               0x2
#define NAND_TRESET_INTERVAL                              0x64
#define NAND_TERASE                                       0x2710
#define NAND_TRESET                                       0x64
#define NAND_TERASE_RESET                                 0x2BC
#define NAND_TPROG_RESET                                  0x64
#define NAND_TERASEMAXSUSPEND                             0x2625A
#define NAND_TPROGMAXSUSPEND                              0x13880
#define NAND_TDCBSYW2                                     0x12C
#define NAND_TDCBSYW3                                     0x8                                                                       /// tDCBSYR (us) - Cache busy in Read cache

/// @brief NAND TGL2 information
/// None Use
#define NAND_TGL2_100M_TADL                               0x12C                                                                           /// Adress to Data Loading time (ns)
#define NAND_TGL2_100M_TAR                                0xA                                                                             /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_100M_TCALH                              0x5                                                                             /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_100M_TCALS                              0xF                                                                             /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_100M_TCALS2                             0x19                                                                            /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_100M_TCAH                               0x5                                                                             /// Command/Address Hold Time (ns)
#define NAND_TGL2_100M_TCAS                               0x5                                                                             /// Command/Address Setup Time (ns)
#define NAND_TGL2_100M_TCDQSH                             0x64                                                                            /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_100M_TCDQSS                             0x64                                                                            /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_100M_TCH                                0x5                                                                             /// CE_N Hold Time (ns)
#define NAND_TGL2_100M_TCHZ                               0x1E                                                                            /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_100M_TCLHZ                              0x1E                                                                            /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_100M_TCLR                               0xA                                                                             /// CLE to RE Low (ns)
#define NAND_TGL2_100M_TCOH                               0x5                                                                             /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_100M_TCR                                0xA                                                                             /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_100M_TCRES                              0xA                                                                             /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_100M_TCS                                0x14                                                                            /// CE_N Setup Time (ns)
#define NAND_TGL2_100M_TCS2                               0x1E                                                                            /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_100M_TCWAW                              0x12C                                                                           /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_100M_TDH                                0.9                                                                             /// Data Hold Time (ns)
#define NAND_TGL2_100M_TDQSH                              0x4                                                                             /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_100M_TDQSL                              0x4                                                                             /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_100M_TDQSQ                              0.8                                                                             /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_100M_TDQSRE                             0x19                                                                            /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_100M_TDSC                               10                                                                              /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_100M_TDS                                0.9                                                                             /// Data Setup Time (ns)
#define NAND_TGL2_100M_TDVW                               0x2                                                                             /// Output data valid window (ns)
#define NAND_TGL2_100M_TFEAT                              0x1                                                                             /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_100M_TQH                                3.2                                                                             /// Output hold time from DQS (ns)
#define NAND_TGL2_100M_TQHS                               0.8                                                                             /// DQS hold skew factor (ns)
#define NAND_TGL2_100M_TRC                                10                                                                              /// Read Cycle Time (ns)
#define NAND_TGL2_100M_TREH                               0x4                                                                             /// RE_N High pulse width (ns)
#define NAND_TGL2_100M_TRP                                0x4                                                                             /// RE_N Low pulse width (ns)
#define NAND_TGL2_100M_TRPP                               0x1E                                                                            /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_100M_TRPRE                              0xF                                                                             /// Read Preamble (ns)
#define NAND_TGL2_100M_TRPST                              30                                                                              /// Read Postamble (ns)
#define NAND_TGL2_100M_TRPSTH                             0x19                                                                            /// Read Postamble Host Time (ns)
#define NAND_TGL2_100M_TRR                                0x5                                                                             /// Ready to RE_N Low (ns)
#define NAND_TGL2_100M_TWB                                0x64                                                                            /// WE_N High to Busy (ns)
#define NAND_TGL2_100M_TWC                                0x19                                                                            /// Write Cycle Time (ns)
#define NAND_TGL2_100M_TWH                                0xB                                                                             /// WE_N High pulse width (ns)
#define NAND_TGL2_100M_TWHR                               0x78                                                                            /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_100M_TWHR2                              0x12C                                                                           /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_100M_TWP                                0xB                                                                             /// WE_N Low pulse width (ns)
#define NAND_TGL2_100M_TWPRE                              0xF                                                                             /// Write Preamble (ns)
#define NAND_TGL2_100M_TWPRE2                             0x19                                                                            /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_100M_TWPST                              6.5                                                                             /// Write Postamble (ns)
#define NAND_TGL2_100M_TWPSTH                             0x19                                                                            /// Write Postamble Hold Time (ns)
#define NAND_TGL2_100M_TWW                                0x64                                                                            /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_100M_TZQCL                              0x1                                                                             /// Initial ZQ calibration (us)
#define NAND_TGL2_100M_TZQCS                              0.3                                                                             /// Runtime ZQ calibration (us)
#define NAND_TGL2_100M_TCCS                               0x12C                                                                           /// change column setup (ns)
#define NAND_TGL2_100M_TRHW                               0x0                                                                             /// Data output to command,address or data input (ns) for NVDDR2
#define NAND_TGL2_100M_TCEH                               0x0                                                                             /// CE_N High hold time (ns) for MU VOLUME_SELECT
#define NAND_TGL2_100M_VCCQ_12V                           0x0                                                                             /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_100M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_100M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_100M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_100M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_100M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_100M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_100M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_100M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_100M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_100M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_100M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_100M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_100M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_100M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_100M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_100M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_133M_TADL                               0x12C                                                                           /// Adress to Data Loading time (ns)
#define NAND_TGL2_133M_TAR                                0xA                                                                             /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_133M_TCALH                              0x5                                                                             /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_133M_TCALS                              0xF                                                                             /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_133M_TCALS2                             0x19                                                                            /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_133M_TCAH                               0x5                                                                             /// Command/Address Hold Time (ns)
#define NAND_TGL2_133M_TCAS                               0x5                                                                             /// Command/Address Setup Time (ns)
#define NAND_TGL2_133M_TCDQSH                             0x64                                                                            /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_133M_TCDQSS                             0x64                                                                            /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_133M_TCH                                0x5                                                                             /// CE_N Hold Time (ns)
#define NAND_TGL2_133M_TCHZ                               0x1E                                                                            /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_133M_TCLHZ                              0x1E                                                                            /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_133M_TCLR                               0xA                                                                             /// CLE to RE Low (ns)
#define NAND_TGL2_133M_TCOH                               0x5                                                                             /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_133M_TCR                                0xA                                                                             /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_133M_TCRES                              0xA                                                                             /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_133M_TCS                                0x14                                                                            /// CE_N Setup Time (ns)
#define NAND_TGL2_133M_TCS2                               0x1E                                                                            /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_133M_TCWAW                              0x12C                                                                           /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_133M_TDH                                0.75                                                                            /// Data Hold Time (ns)
#define NAND_TGL2_133M_TDQSH                              0x3                                                                             /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_133M_TDQSL                              0x3                                                                             /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_133M_TDQSQ                              0.6                                                                             /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_133M_TDQSRE                             0x19                                                                            /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_133M_TDSC                               7.5                                                                             /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_133M_TDS                                0.75                                                                            /// Data Setup Time (ns)
#define NAND_TGL2_133M_TDVW                               0x1                                                                             /// Output data valid window (ns)
#define NAND_TGL2_133M_TFEAT                              0x1                                                                             /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_133M_TQH                                2.4                                                                             /// Output hold time from DQS (ns)
#define NAND_TGL2_133M_TQHS                               0.6                                                                             /// DQS hold skew factor (ns)
#define NAND_TGL2_133M_TRC                                7.5                                                                             /// Read Cycle Time (ns)
#define NAND_TGL2_133M_TREH                               0x3                                                                             /// RE_N High pulse width (ns)
#define NAND_TGL2_133M_TRP                                0x3                                                                             /// RE_N Low pulse width (ns)
#define NAND_TGL2_133M_TRPP                               0x1E                                                                            /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_133M_TRPRE                              0xF                                                                             /// Read Preamble (ns)
#define NAND_TGL2_133M_TRPST                              28.75                                                                           /// Read Postamble (ns)
#define NAND_TGL2_133M_TRPSTH                             0x19                                                                            /// Read Postamble Host Time (ns)
#define NAND_TGL2_133M_TRR                                0x5                                                                             /// Ready to RE_N Low (ns)
#define NAND_TGL2_133M_TWB                                0x64                                                                            /// WE_N High to Busy (ns)
#define NAND_TGL2_133M_TWC                                0x19                                                                            /// Write Cycle Time (ns)
#define NAND_TGL2_133M_TWH                                0xB                                                                             /// WE_N High pulse width (ns)
#define NAND_TGL2_133M_TWHR                               0x78                                                                            /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_133M_TWHR2                              0x12C                                                                           /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_133M_TWP                                0xB                                                                             /// WE_N Low pulse width (ns)
#define NAND_TGL2_133M_TWPRE                              0xF                                                                             /// Write Preamble (ns)
#define NAND_TGL2_133M_TWPRE2                             0x19                                                                            /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_133M_TWPST                              6.5                                                                             /// Write Postamble (ns)
#define NAND_TGL2_133M_TWPSTH                             0x19                                                                            /// Write Postamble Hold Time (ns)
#define NAND_TGL2_133M_TWW                                0x64                                                                            /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_133M_TZQCL                              0x1                                                                             /// Initial ZQ calibration (us)
#define NAND_TGL2_133M_TZQCS                              0.3                                                                             /// Runtime ZQ calibration (us)
#define NAND_TGL2_133M_TCCS                               0x12C                                                                           /// change column setup (ns)
#define NAND_TGL2_133M_TRHW                               0x0                                                                             /// Data output to command,address or data input (ns) for NVDDR2
#define NAND_TGL2_133M_TCEH                               0x0                                                                             /// CE_N High hold time (ns) for MU VOLUME_SELECT
#define NAND_TGL2_133M_VCCQ_12V                           0x0                                                                             /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_133M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_133M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_133M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_133M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_133M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_133M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_133M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_133M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_133M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_133M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_133M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_133M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_133M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_133M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_133M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_133M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_166M_TADL                               0x12C                                                                           /// Adress to Data Loading time (ns)
#define NAND_TGL2_166M_TAR                                0xA                                                                             /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_166M_TCALH                              0x5                                                                             /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_166M_TCALS                              0xF                                                                             /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_166M_TCALS2                             0x19                                                                            /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_166M_TCAH                               0x5                                                                             /// Command/Address Hold Time (ns)
#define NAND_TGL2_166M_TCAS                               0x5                                                                             /// Command/Address Setup Time (ns)
#define NAND_TGL2_166M_TCDQSH                             0x64                                                                            /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_166M_TCDQSS                             0x64                                                                            /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_166M_TCH                                0x5                                                                             /// CE_N Hold Time (ns)
#define NAND_TGL2_166M_TCHZ                               0x1E                                                                            /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_166M_TCLHZ                              0x1E                                                                            /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_166M_TCLR                               0xA                                                                             /// CLE to RE Low (ns)
#define NAND_TGL2_166M_TCOH                               0x5                                                                             /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_166M_TCR                                0xA                                                                             /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_166M_TCRES                              0xA                                                                             /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_166M_TCS                                0x14                                                                            /// CE_N Setup Time (ns)
#define NAND_TGL2_166M_TCS2                               0x1E                                                                            /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_166M_TCWAW                              0x12C                                                                           /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_166M_TDH                                0.55                                                                            /// Data Hold Time (ns)
#define NAND_TGL2_166M_TDQSH                              0x2                                                                             /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_166M_TDQSL                              0x2                                                                             /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_166M_TDQSQ                              0.5                                                                             /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_166M_TDQSRE                             0x19                                                                            /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_166M_TDSC                               6                                                                               /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_166M_TDS                                0.55                                                                            /// Data Setup Time (ns)
#define NAND_TGL2_166M_TDVW                               1.4                                                                             /// Output data valid window (ns)
#define NAND_TGL2_166M_TFEAT                              0x1                                                                             /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_166M_TQH                                1.9                                                                             /// Output hold time from DQS (ns)
#define NAND_TGL2_166M_TQHS                               0.5                                                                             /// DQS hold skew factor (ns)
#define NAND_TGL2_166M_TRC                                6                                                                               /// Read Cycle Time (ns)
#define NAND_TGL2_166M_TREH                               2.4                                                                             /// RE_N High pulse width (ns)
#define NAND_TGL2_166M_TRP                                2.4                                                                             /// RE_N Low pulse width (ns)
#define NAND_TGL2_166M_TRPP                               0x1E                                                                            /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_166M_TRPRE                              0xF                                                                             /// Read Preamble (ns)
#define NAND_TGL2_166M_TRPST                              28                                                                              /// Read Postamble (ns)
#define NAND_TGL2_166M_TRPSTH                             0x19                                                                            /// Read Postamble Host Time (ns)
#define NAND_TGL2_166M_TRR                                0x5                                                                             /// Ready to RE_N Low (ns)
#define NAND_TGL2_166M_TWB                                0x64                                                                            /// WE_N High to Busy (ns)
#define NAND_TGL2_166M_TWC                                0x19                                                                            /// Write Cycle Time (ns)
#define NAND_TGL2_166M_TWH                                0xB                                                                             /// WE_N High pulse width (ns)
#define NAND_TGL2_166M_TWHR                               0x78                                                                            /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_166M_TWHR2                              0x12C                                                                           /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_166M_TWP                                0xB                                                                             /// WE_N Low pulse width (ns)
#define NAND_TGL2_166M_TWPRE                              0xF                                                                             /// Write Preamble (ns)
#define NAND_TGL2_166M_TWPRE2                             0x19                                                                            /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_166M_TWPST                              6.5                                                                             /// Write Postamble (ns)
#define NAND_TGL2_166M_TWPSTH                             0x19                                                                            /// Write Postamble Hold Time (ns)
#define NAND_TGL2_166M_TWW                                0x64                                                                            /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_166M_TZQCL                              0x1                                                                             /// Initial ZQ calibration (us)
#define NAND_TGL2_166M_TZQCS                              0.3                                                                             /// Runtime ZQ calibration (us)
#define NAND_TGL2_166M_TCCS                               0x12C                                                                           /// change column setup (ns)
#define NAND_TGL2_166M_TRHW                               0x0                                                                             /// Data output to command,address or data input (ns) for NVDDR2
#define NAND_TGL2_166M_TCEH                               0x0                                                                             /// CE_N High hold time (ns) for MU VOLUME_SELECT
#define NAND_TGL2_166M_VCCQ_12V                           0x0                                                                             /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_166M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_166M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_166M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
//----------------------------------------------For_FPGA---------------------------------------------------------------------------------//
#define NAND_TGL2_166M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                          /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_166M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_166M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_166M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_166M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_166M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_166M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_166M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_166M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_166M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_166M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_166M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_166M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

//Below AC timing parameters are from TH58LKTxT25BAxx_132BGA spec
/// None Use
#define NAND_TGL2_200M_TADL                               300                                                                               /// Adress to Data Loading time (ns)
#define NAND_TGL2_200M_TADLT                              100                                                                               /// Address to Data Loading Time for Training
#define NAND_TGL2_200M_TAR                                10                                                                                /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_200M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_200M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_200M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_200M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_200M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_200M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_200M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_200M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_200M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_200M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_200M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_200M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_200M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_200M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_200M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_200M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_200M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_200M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_200M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_200M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_200M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_200M_TDH                                0.4                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_200M_TDS                                0.4                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_200M_TDQSH                              2.25                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_200M_TDQSL                              2.25                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_200M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_200M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_200M_TDSC                               5                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_200M_TDVW                               1.3                                                                               /// Output data valid window (ns)
#define NAND_TGL2_200M_TDVWCIO                            1.3                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_200M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_200M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_200M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_200M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_200M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_200M_TQH                                1.6                                                                               /// Output hold time from DQS (ns)
#define NAND_TGL2_200M_TQHS                               0.4                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_200M_TDQSQ                              0.4                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_200M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_200M_TQSH_WO_DCC                        2.1                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_200M_TQSL_WO_DCC                        2.1                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_200M_TQSH_W_DCC                         NA                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_200M_TQSL_W_DCC                         NA                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_200M_TRC                                5                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_200M_TREH                               2.3                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_200M_TRP                                2.3                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_200M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_200M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_200M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_200M_TRPST                              28                                                                              /// Read Postamble (ns)
#define NAND_TGL2_200M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_200M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_200M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_200M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_200M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_200M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_200M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_200M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_200M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_200M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_200M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_200M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_200M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_200M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_200M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_200M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_200M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_200M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_200M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_200M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_200M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_200M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_200M_TDIPW                              1.6                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_200M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_200M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_200M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_200M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_200M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_200M_HIGH_SPEED_SETTING_PARAM           0x00000007                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_200M_HIGH_SPEED_ENH_SETTING_ADDR        0x000000C0                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_200M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_200M_TRAIN_SETTING_ADDR                 0x00000020                                                                      /// Address for Training Setting
#define NAND_TGL2_200M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_200M_EXT_VPP_SETTING_ADDR               0x00000030                                                                      /// Address for External VPP setting
#define NAND_TGL2_200M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_200M_LTT_SETTING_ADDR                   0x00000022                                                                      /// Address for LTT setting
#define NAND_TGL2_200M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for LTT setting
#define NAND_TGL2_200M_LTT2_SETTING_ADDR                  0x00000023                                                                      /// Address for LTT2 setting
#define NAND_TGL2_200M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for LTT2 setting
#define NAND_TGL2_200M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_200M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_266M_TADL                               300                                                                               /// Adress to Data Loading time (ns)
#define NAND_TGL2_266M_TADLT                              100                                                                               /// Address to Data Loading Time for Training
#define NAND_TGL2_266M_TAR                                10                                                                                /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_266M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_266M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_266M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_266M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_266M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_266M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_266M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_266M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_266M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_266M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_266M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_266M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_266M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_266M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_266M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_266M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_266M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_266M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_266M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_266M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_266M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_266M_TDH                                0.3                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_266M_TDS                                0.3                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_266M_TDQSH                              1.7                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_266M_TDQSL                              1.7                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_266M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_266M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_266M_TDSC                               3.75                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_266M_TDVW                               0.85                                                                               /// Output data valid window (ns)
#define NAND_TGL2_266M_TDVWCIO                            0.96                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_266M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_266M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_266M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_266M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_266M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_266M_TQH                                1.225                                                                               /// Output hold time from DQS (ns)
#define NAND_TGL2_266M_TQHS                               0.375                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_266M_TDQSQ                              0.375                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_266M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_266M_TQSH_WO_DCC                        1.6                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_266M_TQSL_WO_DCC                        1.6                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_266M_TQSH_W_DCC                         NA                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_266M_TQSL_W_DCC                         NA                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_266M_TRC                                3.75                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_266M_TREH                               1.7                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_266M_TRP                                1.7                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_266M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_266M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_266M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_266M_TRPST                              27                                                                              /// Read Postamble (ns)
#define NAND_TGL2_266M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_266M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_266M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_266M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_266M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_266M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_266M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_266M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_266M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_266M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_266M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_266M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_266M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_266M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_266M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_266M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_266M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_266M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_266M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_266M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_266M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_266M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_266M_TDIPW                              1.2                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_266M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_266M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_266M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_266M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_266M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_266M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_266M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_266M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_266M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_266M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_266M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_266M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_266M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_266M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_266M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_266M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_266M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_266M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_333M_TADL                               300                                                                               /// Adress to Data Loading time (ns)
#define NAND_TGL2_333M_TADLT                              100                                                                               /// Address to Data Loading Time for Training
#define NAND_TGL2_333M_TAR                                10                                                                                /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_333M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_333M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_333M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_333M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_333M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_333M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_333M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_333M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_333M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_333M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_333M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_333M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_333M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_333M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_333M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_333M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_333M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_333M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_333M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_333M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_333M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_333M_TDH                                0.24                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_333M_TDS                                0.24                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_333M_TDQSH                              1.4                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_333M_TDQSL                              1.4                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_333M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_333M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_333M_TDSC                               3                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_333M_TDVW                               0.7                                                                               /// Output data valid window (ns)
#define NAND_TGL2_333M_TDVWCIO                            0.8                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_333M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_333M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_333M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_333M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_333M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_333M_TQH                                1                                                                                 /// Output hold time from DQS (ns)
#define NAND_TGL2_333M_TQHS                               0.3                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_333M_TDQSQ                              0.3                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_333M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_333M_TQSH_WO_DCC                        1.3                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_333M_TQSL_WO_DCC                        1.3                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_333M_TQSH_W_DCC                         NA                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_333M_TQSL_W_DCC                         NA                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_333M_TRC                                3                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_333M_TREH                               1.4                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_333M_TRP                                1.4                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_333M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_333M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_333M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_333M_TRPST                              27                                                                              /// Read Postamble (ns)
#define NAND_TGL2_333M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_333M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_333M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_333M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_333M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_333M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_333M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_333M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_333M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_333M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_333M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_333M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_333M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_333M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_333M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_333M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_333M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_333M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_333M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_333M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_333M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_333M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_333M_TDIPW                              0.95                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_333M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_333M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)#define NAND_TGL2_333M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 Specific
/// Use
#define NAND_TGL2_333M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_333M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_333M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_333M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_333M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_333M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_333M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_333M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_333M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_333M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_333M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_333M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_333M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_333M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_333M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_333M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_400M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_400M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_400M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_400M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_400M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_400M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_400M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_400M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_400M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_400M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_400M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_400M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_400M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_400M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_400M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_400M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_400M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_400M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_400M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_400M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_400M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_400M_TDH                                0.2                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_400M_TDS                                0.2                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_400M_TDQSH                              2.25                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_400M_TDQSL                              2.25                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_400M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_400M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_400M_TDSC                               2.5                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_400M_TDVW                               0.5                                                                               /// Output data valid window (ns)
#define NAND_TGL2_400M_TDVWCIO                            0.65                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_400M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_400M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_400M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_400M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_400M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_400M_TQH                                0.75                                                                               /// Output hold time from DQS (ns)
#define NAND_TGL2_400M_TQHS                               0.25                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_400M_TDQSQ                              0.25                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_400M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_400M_TQSH_WO_DCC                        1                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_400M_TQSL_WO_DCC                        1                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_400M_TQSH_W_DCC                         1                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_400M_TQSL_W_DCC                         1                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_400M_TRC                                2.5                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_400M_TREH                               1.13                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_400M_TRP                                1.13                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_400M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_400M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_400M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_400M_TRPST                              26.3                                                                              /// Read Postamble (ns)
#define NAND_TGL2_400M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_400M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_400M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_400M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_400M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_400M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_400M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_400M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_400M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_400M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_400M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_400M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_400M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_400M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_400M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_400M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_400M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_400M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_400M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_400M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_400M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_400M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_400M_TDIPW                              0.8                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_400M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_400M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)
/// Use
#define NAND_TGL2_400M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_400M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_400M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_400M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_400M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_400M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_400M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_400M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_400M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_400M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_400M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_400M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_400M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_400M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_400M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_400M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_533M_TADL                               300                                                                               /// Adress to Data Loading time (ns)
#define NAND_TGL2_533M_TADLT                              100                                                                               /// Address to Data Loading Time for Training
#define NAND_TGL2_533M_TAR                                10                                                                                /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_533M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_533M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_533M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_533M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_533M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_533M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_533M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_533M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_533M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_533M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_533M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_533M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_533M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_533M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_533M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_533M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_533M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_533M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_533M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_533M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_533M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_533M_TDH                                0.2                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_533M_TDS                                0.2                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_533M_TDQSH                              0.85                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_533M_TDQSL                              0.85                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_533M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_533M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_533M_TDSC                               1.875                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_533M_TDVW                               0.384                                                                               /// Output data valid window (ns)
#define NAND_TGL2_533M_TDVWCIO                            0.48                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_533M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_533M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_533M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_533M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_533M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_533M_TQH                                0.617                                                                               /// Output hold time from DQS (ns)
#define NAND_TGL2_533M_TQHS                               0.233                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_533M_TDQSQ                              0.233                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_533M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_533M_TQSH_WO_DCC                        NA                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_533M_TQSL_WO_DCC                        NA                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_533M_TQSH_W_DCC                         0.85                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_533M_TQSL_W_DCC                         0.85                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_533M_TRC                                1.875                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_533M_TREH                               0.85                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_533M_TRP                                0.85                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_533M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_533M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_533M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_533M_TRPST                              25.95                                                                              /// Read Postamble (ns)
#define NAND_TGL2_533M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_533M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_533M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_533M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_533M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_533M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_533M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_533M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_533M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_533M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_533M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_533M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_533M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_533M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_533M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_533M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_533M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_533M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_533M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_533M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_533M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_533M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_533M_TDIPW                              0.619                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_533M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_533M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)#define NAND_TGL2_333M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 Specific
/// Use
#define NAND_TGL2_533M_DRIVER_STRENGTH_ADDR               0x80000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_533M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_533M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_533M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_533M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_533M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_533M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_533M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_533M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_533M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_533M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_533M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_533M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_533M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_533M_IPR_SETTING_ADDR                   0x80000091                                                                      /// Address for IPR feature
#define NAND_TGL2_533M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// None Use
#define NAND_TGL2_600M_TADL                               300                                                                               /// Adress to Data Loading time (ns)
#define NAND_TGL2_600M_TADLT                              100                                                                               /// Address to Data Loading Time for Training
#define NAND_TGL2_600M_TAR                                10                                                                                /// ALE Low to RE_N Low (ns)
#define NAND_TGL2_600M_TCALH                              5                                                                                 /// CLE/ALE Hold Time (ns)
#define NAND_TGL2_600M_TCALS                              15                                                                                /// CLE/ALE Setup Time (ns)
#define NAND_TGL2_600M_TCALS2                             25                                                                                /// CLE/ALE Setup Time (ns) when ODT is enabled
#define NAND_TGL2_600M_TCALS3                             3                                                                                 /// CLE/ALE Setup Time when the previous ‘Low’ duration of both CLE/ALE is less than 10ns
#define NAND_TGL2_600M_TCAH                               3                                                                                 /// Command/Address Hold Time (ns)
#define NAND_TGL2_600M_TCAS                               3                                                                                 /// Command/Address Setup Time (ns)
#define NAND_TGL2_600M_TCDQSH                             100                                                                               /// DQS Hold Time for data input mode finish (ns)
#define NAND_TGL2_600M_TCDQSHT                            100                                                                               /// DQS Hold Time for data input mode finish for Training (ns)
#define NAND_TGL2_600M_TCDQSS                             100                                                                               /// DQS Setup Time for data input mode finish (ns)
#define NAND_TGL2_600M_TCDQSST                            25                                                                                /// DQS Setup Time for data input mode start for Training (ns)
#define NAND_TGL2_600M_TCED                               10                                                                                /// CE Disable to signal (CLE, ALE, WE) time
#define NAND_TGL2_600M_TCH                                5                                                                                 /// CE_N Hold Time (ns)
#define NAND_TGL2_600M_TCHZ                               30                                                                                /// CE_N High to Output Hi-Z (ns)
#define NAND_TGL2_600M_TCLHZ                              30                                                                                /// CLE High to Output Hi-Z (ns)
#define NAND_TGL2_600M_TCLR                               10                                                                                /// CLE to RE Low (ns)
#define NAND_TGL2_600M_TCOH                               5                                                                                 /// Data Hold Time after CE disable (ns)
#define NAND_TGL2_600M_TCR                                10                                                                                /// CE_N Low to RE_N Low (ns)
#define NAND_TGL2_600M_TCRES                              10                                                                                /// RE_N Setup Time before CE_N Low (ns)
#define NAND_TGL2_600M_TCS                                20                                                                                /// CE_N Setup Time (ns)
#define NAND_TGL2_600M_TCS2                               30                                                                                /// CE_N Setup Time (ns) when ODT is enabled
#define NAND_TGL2_600M_TCWAW                              300                                                                               /// Command Write cycle to Address Write cycle Time for Random data input (ns)
#define NAND_TGL2_600M_TDH                                0.2                                                                               /// Data Hold Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_600M_TDS                                0.2                                                                               /// Data Setup Time (w/o Write DQ Training) (ns)
#define NAND_TGL2_600M_TDQSH                              0.844                                                                              /// DQS Input High Pulse Width (ns)
#define NAND_TGL2_600M_TDQSL                              0.844                                                                              /// DQS Input Low Pulse Width (ns)
#define NAND_TGL2_600M_TDQSRE                             25                                                                                /// RE_N to DQS and DQ delay (ns)
#define NAND_TGL2_600M_TDQSZ2RET                          25                                                                                /// DQS Hi-Z to RE toggle time for Training
#define NAND_TGL2_600M_TDSC                               1.67                                                                                 /// Data Strobe Cycle Time (ns)
#define NAND_TGL2_600M_TDVW                               0.31                                                                               /// Output data valid window (ns)
#define NAND_TGL2_600M_TDVWCIO                            0.43                                                                               /// Output data valid window per Chip per IO (w/ Read DQ Training) (ns)
#define NAND_TGL2_600M_TFEAT                              1                                                                                 /// Busy time for Set Feature and Get Feature (us)
#define NAND_TGL2_600M_TODT2CA                            29                                                                                /// ODT off to CLEx/ALEx ‘H’ time(ns)
#define NAND_TGL2_600M_TODTH                              29                                                                                /// ODT to preamble hold time (ns)
#define NAND_TGL2_600M_TODTOFF                            1                                                                                 /// DQS/RE last cycle to ODT off time (ns)
#define NAND_TGL2_600M_TODTS                              1                                                                                 /// ODT to preamble setup time (ns)
#define NAND_TGL2_600M_TQH                                0.535                                                                               /// Output hold time from DQS (ns)
#define NAND_TGL2_600M_TQHS                               0.225                                                                               /// DQS hold skew factor (ns)
#define NAND_TGL2_600M_TDQSQ                              0.225                                                                               /// Output skew among data output and corresponding DQS (ns)
#define NAND_TGL2_600M_TQDQSS                             5                                                                                 /// First valid data Setup time for Read status and Read ID (ns)
#define NAND_TGL2_600M_TQSH_WO_DCC                        NA                                                                                 /// DQS Output high pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_600M_TQSL_WO_DCC                        NA                                                                                 /// DQS Output low pulse width (w/o DCC Training) (ns)
#define NAND_TGL2_600M_TQSH_W_DCC                         0.76                                                                                 /// DQS Output high pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_600M_TQSL_W_DCC                         0.76                                                                                 /// DQS Output low pulse width (w/ DCC Training) (ns)
#define NAND_TGL2_600M_TRC                                1.67                                                                                 /// Read Cycle Time (ns)
#define NAND_TGL2_600M_TREH                               0.76                                                                              /// RE_N High pulse width (ns)
#define NAND_TGL2_600M_TRP                                0.76                                                                              /// RE_N Low pulse width (ns)
#define NAND_TGL2_600M_TRPP                               30                                                                                /// RE Low pulse width for Read Status at power-up sequence (ns)
#define NAND_TGL2_600M_TRPRE                              15                                                                                /// Read Preamble (ns)
#define NAND_TGL2_600M_TRPRE2                             30                                                                                /// Read Preamble (ns) when ODT is enabled
#define NAND_TGL2_600M_TRPST                              25.84                                                                              /// Read Postamble (ns)
#define NAND_TGL2_600M_TRPST2                             30                                                                                /// Read Postamble when ODT is enabled (ns)
#define NAND_TGL2_600M_TRPSTH                             25                                                                                /// Read Postamble Host Time (ns)
#define NAND_TGL2_600M_TRR                                5                                                                                 /// Ready to RE_N Low (ns)
#define NAND_TGL2_600M_TRSTR                              10                                                                                /// Device Resetting Time (Read) (us)
#define NAND_TGL2_600M_TRSTP                              30                                                                                /// Device Resetting Time (Program) (us)
#define NAND_TGL2_600M_TRSTE                              100                                                                               /// Device Resetting Time (Erase) (us)
#define NAND_TGL2_600M_TWB                                100                                                                               /// WE_N High to Busy (ns)
#define NAND_TGL2_600M_TWC                                10                                                                                /// Write Cycle Time (ns)
#define NAND_TGL2_600M_TWH                                4.5                                                                               /// WE_N High pulse width (ns)
#define NAND_TGL2_600M_TWHR                               120                                                                               /// WE_N Highto RE_N Low (ns)
#define NAND_TGL2_600M_TWHR2                              300                                                                               /// WE_N Highto RE_N Low for Random data input (ns)
#define NAND_TGL2_600M_TWHRT                              125                                                                               /// WE High to RE Low for Training (ns)
#define NAND_TGL2_600M_TWP                                4.5                                                                               /// WE_N Low pulse width (ns)
#define NAND_TGL2_600M_TWPRE                              15                                                                                /// Write Preamble (ns)
#define NAND_TGL2_600M_TWPRE2                             25                                                                                /// Write Preamble (ns) when ODT is enabled
#define NAND_TGL2_600M_TWPST                              6.5                                                                               /// Write Postamble (ns)
#define NAND_TGL2_600M_TWPST2                             25                                                                                /// Write Preamble when ODT is enabled (ns)
#define NAND_TGL2_600M_TWPSTH                             25                                                                                /// Write Postamble Hold Time (ns)
#define NAND_TGL2_600M_TWPSTT                             100                                                                               /// Write Postamble for Training (ns)
#define NAND_TGL2_600M_TWW                                100                                                                               /// WE_N High/Low to WE_N log (ns)
#define NAND_TGL2_600M_TZQCL                              1                                                                                 /// Initial ZQ calibration (us)
#define NAND_TGL2_600M_TZQCS                              0.3                                                                               /// Runtime ZQ calibration (us)
#define NAND_TGL2_600M_TDIPW                              0.552                                                                              /// DQ Input Pulse Width(us)
#define NAND_TGL2_600M_TCCS                               300                                                                               /// change column setup (ns)
#define NAND_TGL2_600M_VCCQ_12V                           1                                                                                 /// VCCQ 1.2V(0:Disable, 1:Enable)#define NAND_TGL2_333M_HIGH_SPEED_SETTING_ADDR            0x80000002                                                                      /// Address for Toggle2 Specific
/// Use
#define NAND_TGL2_600M_DRIVER_STRENGTH_ADDR               0x00000010                                                                      /// Address for NAND driver strength
#define NAND_TGL2_600M_DRIVER_STRENGTH_PARAM              0x00000004                                                                      /// Parameter for NAND driver strength
#define NAND_TGL2_600M_HIGH_SPEED_SETTING_ADDR            0x00000002                                                                      /// Address for Toggle2 High Speed setting
#define NAND_TGL2_600M_HIGH_SPEED_SETTING_PARAM           0x00000027                                                                      /// Parameter for Toggle2 High Speed setting
#define NAND_TGL2_600M_HIGH_SPEED_ENH_SETTING_ADDR        0x00000000                                                                      /// Address for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_600M_HIGH_SPEED_ENH_SETTING_PARAM       0x00000000                                                                      /// Parameter for Toggle2 High Speed Enhanced setting
#define NAND_TGL2_600M_TRAIN_SETTING_ADDR                 0x00000000                                                                      /// Address for Training Setting
#define NAND_TGL2_600M_TRAIN_SETTING_PARAM                0x00000000                                                                      /// Parameter for Training Setting
#define NAND_TGL2_600M_EXT_VPP_SETTING_ADDR               0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_600M_EXT_VPP_SETTING_PARAM              0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_600M_LTT_SETTING_ADDR                   0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_600M_LTT_SETTING_PARAM                  0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_600M_LTT2_SETTING_ADDR                  0x00000000                                                                      /// Address for External VPP setting
#define NAND_TGL2_600M_LTT2_SETTING_PARAM                 0x00000000                                                                      /// Parameter for External VPP setting
#define NAND_TGL2_600M_IPR_SETTING_ADDR                   0x00000091                                                                      /// Address for IPR feature
#define NAND_TGL2_600M_IPR_SETTING_PARAM                  0x00000001                                                                      /// Parameter for IPR feature

/// @brief NFID Manual IO mode
#define NFID_MIO_SET_FEATURE                              (0xEF)                                                                          ///< NAND Set Feature Command
#define NFID_MIO_GET_FEATURE                              (0xEE)                                                                          ///< NAND Get Feature Command
#define NFID_MIO_SET_LUN_FEATURE                          (0xD5)                                                                          ///< NAND Set Feature Command by LUN
#define NFID_MIO_GET_LUN_FEATURE                          (0xD4)                                                                          ///< NAND Get Feature Command by LUN
#define NFID_MIO_READ_STATUS                              (0x70)                                                                          ///< NAND Read Status Cpmmand
#define NFID_MIO_READ_ID                                  (0x90)                                                                          ///< NAND Read ID Command
#define NFID_MIO_ZQ_Calibration                           (0xF9)                                                                          ///< NAND ZQ Long Calibration Command
#define NFID_MIO_STATUS_READY_BIT                         (6)                                                                             ///< Nand Ready bit of Nand Status
#define NFID_MIO_STATUS_FAIL_BIT                          (0)                                                                             ///< Nand Fail bit of Nand Status
#define NFID_NAND_FEATURE_PARAM_BYTES                     (4)

#define NFID_MIO_TRST                                     (500)                                                                          ///< Device reset time
#define NFID_MIO_TR                                       (200)                                                                          ///< Data transfer from Cell to Register
#define NFID_MIO_TWHR                                     (2)                                                                            ///< WE_n high to RE_n low
#define NFID_MIO_TFEAT                                    (3)                                                                            ///< Busy time for Set Features and Get Features
#define NFID_MIO_TRP                                      (1)                                                                            ///< RE_n/RE_t low level width
#define NFID_MIO_TWP                                      (1)                                                                            ///< WE_n pulse width
#define NFID_MIO_TDQSRE                                   (1)                                                                            ///< RE_n to DQS delay time
#define NFID_MIO_ZQCL                                     (2)                                                                            ///< Busy time for ZQ Calibration

/// @brief SOC NAND PHY Infomation
#define SOC_100M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_100M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_100M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_100M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_100M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_100M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_100M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_100M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_100M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_100M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_100M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_100M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_100M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_100M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_100M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_100M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_100M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_100M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_100M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_100M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_100M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_100M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_100M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_100M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_100M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_100M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_100M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_100M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_100M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_100M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_100M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_100M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_100M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_100M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_100M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_100M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_100M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_100M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_100M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_100M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_100M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_100M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_100M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_100M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_100M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_100M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_100M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_100M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_100M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_100M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_100M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_100M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_100M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_100M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_100M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_100M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_100M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_100M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_100M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_100M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_100M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_100M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_100M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_100M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_100M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_100M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_100M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_100M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_100M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_100M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_100M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_100M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_100M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_100M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_100M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_100M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_100M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_100M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_100M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_100M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_100M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_100M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_100M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_100M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_100M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_100M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_100M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_100M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_100M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_100M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_100M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_100M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_100M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_100M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_100M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_100M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_100M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_100M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_100M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_100M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_100M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_100M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_100M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_100M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_100M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_100M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_100M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_100M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_100M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_100M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_100M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_100M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_100M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_100M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_100M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_100M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_100M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_100M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_100M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_100M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_100M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_100M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_100M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_100M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_100M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_100M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_100M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_100M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_100M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_133M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_133M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_133M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_133M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_133M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_133M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_133M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_133M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_133M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_133M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_133M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_133M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_133M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_133M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_133M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_133M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_133M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_133M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_133M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_133M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_133M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_133M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_133M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_133M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_133M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_133M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_133M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_133M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_133M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_133M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_133M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_133M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_133M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_133M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_133M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_133M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_133M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_133M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_133M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_133M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_133M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_133M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_133M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_133M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_133M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_133M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_133M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_133M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_133M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_133M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_133M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_133M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_133M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_133M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_133M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_133M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_133M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_133M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_133M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_133M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_133M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_133M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_133M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_133M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_133M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_133M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_133M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_133M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_133M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_133M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_133M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_133M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_133M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_133M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_133M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_133M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_133M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_133M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_133M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_133M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_133M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_133M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_133M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_133M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_133M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_133M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_133M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_133M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_133M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_133M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_133M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_133M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_133M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_133M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_133M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_133M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_133M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_133M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_133M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_133M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_133M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_133M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_133M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_133M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_133M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_133M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_133M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_133M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_133M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_133M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_133M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_133M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_133M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_133M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_133M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_133M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_133M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_133M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_133M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_133M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_133M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_133M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_133M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_133M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_133M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_133M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_133M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_133M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_133M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_166M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_166M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_166M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_166M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_166M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_166M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_166M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_166M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_166M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_166M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_166M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_166M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_166M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_166M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_166M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_166M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_166M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_166M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_166M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_166M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_166M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_166M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_166M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_166M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_166M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_166M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_166M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_166M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_166M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_166M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_166M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_166M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_166M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_166M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_166M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_166M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_166M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_166M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_166M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_166M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_166M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_166M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_166M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_166M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_166M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_166M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_166M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_166M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_166M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_166M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_166M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_166M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_166M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_166M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_166M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_166M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_166M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_166M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_166M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_166M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_166M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_166M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_166M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_166M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_166M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_166M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_166M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_166M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_166M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_166M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_166M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_166M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_166M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_166M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_166M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_166M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_166M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_166M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_166M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_166M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_166M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_166M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_166M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_166M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_166M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_166M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_166M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_166M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_166M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_166M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_166M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_166M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_166M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_166M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_166M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_166M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_166M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_166M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_166M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_166M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_166M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_166M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_166M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_166M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_166M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_166M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_166M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_166M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_166M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_166M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_166M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_166M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_166M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_166M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_166M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_166M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_166M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_166M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_166M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_166M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_166M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_166M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_166M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_166M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_166M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_166M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_166M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_166M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_166M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_200M_SOC_DRV_CH0                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_200M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_200M_ODT_DATA_CH0                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_200M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_200M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_200M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_200M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_200M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_200M_SOC_DRV_CH1                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_200M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_200M_ODT_DATA_CH1                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_200M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_200M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_200M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_200M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_200M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_200M_SOC_DRV_CH2                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_200M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_200M_ODT_DATA_CH2                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_200M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_200M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_200M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_200M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_200M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_200M_SOC_DRV_CH3                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_200M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_200M_ODT_DATA_CH3                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_200M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_200M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_200M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_200M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_200M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_200M_SOC_DRV_CH4                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_200M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_200M_ODT_DATA_CH4                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_200M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_200M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_200M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_200M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_200M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_200M_SOC_DRV_CH5                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_200M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_200M_ODT_DATA_CH5                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_200M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_200M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_200M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_200M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_200M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_200M_SOC_DRV_CH6                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_200M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_200M_ODT_DATA_CH6                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_200M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_200M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_200M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_200M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_200M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_200M_SOC_DRV_CH7                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_200M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_200M_ODT_DATA_CH7                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_200M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_200M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_200M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_200M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_200M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_200M_SOC_DRV_CH8                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_200M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_200M_ODT_DATA_CH8                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_200M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_200M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_200M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_200M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_200M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_200M_SOC_DRV_CH9                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_200M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_200M_ODT_DATA_CH9                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_200M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_200M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_200M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_200M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_200M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_200M_SOC_DRV_CH10                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_200M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_200M_ODT_DATA_CH10                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_200M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_200M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_200M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_200M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_200M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_200M_SOC_DRV_CH11                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_200M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_200M_ODT_DATA_CH11                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_200M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_200M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_200M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_200M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_200M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_200M_SOC_DRV_CH12                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_200M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_200M_ODT_DATA_CH12                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_200M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_200M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_200M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_200M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_200M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_200M_SOC_DRV_CH13                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_200M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_200M_ODT_DATA_CH13                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_200M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_200M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_200M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_200M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_200M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_200M_SOC_DRV_CH14                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_200M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_200M_ODT_DATA_CH14                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_200M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_200M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_200M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_200M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_200M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_200M_SOC_DRV_CH15                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_200M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_200M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_200M_ODT_DATA_CH15                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_200M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_200M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_200M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_200M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_200M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_266M_SOC_DRV_CH0                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_266M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_266M_ODT_DATA_CH0                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_266M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_266M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_266M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_266M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_266M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_266M_SOC_DRV_CH1                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_266M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_266M_ODT_DATA_CH1                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_266M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_266M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_266M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_266M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_266M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_266M_SOC_DRV_CH2                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_266M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_266M_ODT_DATA_CH2                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_266M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_266M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_266M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_266M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_266M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_266M_SOC_DRV_CH3                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_266M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_266M_ODT_DATA_CH3                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_266M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_266M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_266M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_266M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_266M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_266M_SOC_DRV_CH4                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_266M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_266M_ODT_DATA_CH4                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_266M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_266M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_266M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_266M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_266M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_266M_SOC_DRV_CH5                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_266M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_266M_ODT_DATA_CH5                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_266M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_266M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_266M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_266M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_266M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_266M_SOC_DRV_CH6                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_266M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_266M_ODT_DATA_CH6                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_266M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_266M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_266M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_266M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_266M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_266M_SOC_DRV_CH7                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_266M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_266M_ODT_DATA_CH7                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_266M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_266M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_266M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_266M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_266M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_266M_SOC_DRV_CH8                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_266M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_266M_ODT_DATA_CH8                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_266M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_266M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_266M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_266M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_266M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_266M_SOC_DRV_CH9                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_266M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_266M_ODT_DATA_CH9                             0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_266M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_266M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_266M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_266M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_266M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_266M_SOC_DRV_CH10                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_266M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_266M_ODT_DATA_CH10                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_266M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_266M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_266M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_266M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_266M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_266M_SOC_DRV_CH11                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_266M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_266M_ODT_DATA_CH11                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_266M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_266M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_266M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_266M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_266M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_266M_SOC_DRV_CH12                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_266M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_266M_ODT_DATA_CH12                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_266M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_266M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_266M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_266M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_266M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_266M_SOC_DRV_CH13                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_266M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_266M_ODT_DATA_CH13                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_266M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_266M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_266M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_266M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_266M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_266M_SOC_DRV_CH14                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_266M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_266M_ODT_DATA_CH14                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_266M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_266M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_266M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_266M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_266M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_266M_SOC_DRV_CH15                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_266M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_266M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_266M_ODT_DATA_CH15                            0x5                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_266M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_266M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_266M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_266M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_266M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_333M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_333M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_333M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_333M_PHSEL0_CH0                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_333M_PHSEL1_CH0                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_333M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_333M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_333M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_333M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_333M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_333M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_333M_PHSEL0_CH1                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_333M_PHSEL1_CH1                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_333M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_333M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_333M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_333M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_333M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_333M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_333M_PHSEL0_CH2                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_333M_PHSEL1_CH2                               29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_333M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_333M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_333M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_333M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_333M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_333M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_333M_PHSEL0_CH3                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_333M_PHSEL1_CH3                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_333M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_333M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_333M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_333M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_333M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_333M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_333M_PHSEL0_CH4                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_333M_PHSEL1_CH4                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_333M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_333M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_333M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_333M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_333M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_333M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_333M_PHSEL0_CH5                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_333M_PHSEL1_CH5                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_333M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_333M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_333M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_333M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_333M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_333M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_333M_PHSEL0_CH6                               34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_333M_PHSEL1_CH6                               30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_333M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_333M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_333M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_333M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_333M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_333M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_333M_PHSEL0_CH7                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_333M_PHSEL1_CH7                               27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_333M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_333M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_333M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_333M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_333M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_333M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_333M_PHSEL0_CH8                               33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_333M_PHSEL1_CH8                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_333M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_333M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_333M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_333M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_333M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_333M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_333M_PHSEL0_CH9                               32                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_333M_PHSEL1_CH9                               28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_333M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_333M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_333M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_333M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_333M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_333M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_333M_PHSEL0_CH10                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_333M_PHSEL1_CH10                              28                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_333M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_333M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_333M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_333M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_333M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_333M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_333M_PHSEL0_CH11                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_333M_PHSEL1_CH11                              27                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_333M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_333M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_333M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_333M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_333M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_333M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_333M_PHSEL0_CH12                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_333M_PHSEL1_CH12                              29                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_333M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_333M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_333M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_333M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_333M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_333M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_333M_PHSEL0_CH13                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_333M_PHSEL1_CH13                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_333M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_333M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_333M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_333M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_333M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_333M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_333M_PHSEL0_CH14                              34                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_333M_PHSEL1_CH14                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_333M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_333M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_333M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_333M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_333M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_333M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_333M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_333M_PHSEL0_CH15                              33                                                                            /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_333M_PHSEL1_CH15                              30                                                                            /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_333M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_333M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_333M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_400M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_400M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_400M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_400M_PHSEL0_CH0                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_400M_PHSEL1_CH0                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_400M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_400M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_400M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_400M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_400M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_400M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_400M_PHSEL0_CH1                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_400M_PHSEL1_CH1                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_400M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_400M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_400M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_400M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_400M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_400M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_400M_PHSEL0_CH2                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_400M_PHSEL1_CH2                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_400M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_400M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_400M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_400M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_400M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_400M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_400M_PHSEL0_CH3                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_400M_PHSEL1_CH3                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_400M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_400M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_400M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_400M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_400M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_400M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_400M_PHSEL0_CH4                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_400M_PHSEL1_CH4                               29                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_400M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_400M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_400M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_400M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_400M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_400M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_400M_PHSEL0_CH5                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_400M_PHSEL1_CH5                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_400M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_400M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_400M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_400M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_400M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_400M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_400M_PHSEL0_CH6                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_400M_PHSEL1_CH6                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_400M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_400M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_400M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_400M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_400M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_400M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_400M_PHSEL0_CH7                               29                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_400M_PHSEL1_CH7                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_400M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_400M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_400M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_400M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_400M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_400M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_400M_PHSEL0_CH8                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_400M_PHSEL1_CH8                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_400M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_400M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_400M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_400M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_400M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_400M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_400M_PHSEL0_CH9                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_400M_PHSEL1_CH9                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_400M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_400M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_400M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_400M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_400M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_400M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_400M_PHSEL0_CH10                              30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_400M_PHSEL1_CH10                              27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_400M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_400M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_400M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_400M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_400M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_400M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_400M_PHSEL0_CH11                              31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_400M_PHSEL1_CH11                              28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_400M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_400M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_400M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_400M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_400M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_400M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_400M_PHSEL0_CH12                              33                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_400M_PHSEL1_CH12                              28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_400M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_400M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_400M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_400M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_400M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_400M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_400M_PHSEL0_CH13                              32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_400M_PHSEL1_CH13                              28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_400M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_400M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_400M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_400M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_400M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_400M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_400M_PHSEL0_CH14                              31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_400M_PHSEL1_CH14                              28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_400M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_400M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_400M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_400M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_400M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_400M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_400M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_400M_PHSEL0_CH15                              39                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_400M_PHSEL1_CH15                              27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_400M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_400M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_400M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_533M_SOC_DRV_CH0                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_533M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_533M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_533M_PHSEL0_CH0                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_533M_PHSEL1_CH0                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_533M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_533M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_533M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_533M_SOC_DRV_CH1                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_533M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_533M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_533M_PHSEL0_CH1                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_533M_PHSEL1_CH1                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_533M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_533M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_533M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_533M_SOC_DRV_CH2                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_533M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_533M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_533M_PHSEL0_CH2                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_533M_PHSEL1_CH2                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_533M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_533M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_533M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_533M_SOC_DRV_CH3                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_533M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_533M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_533M_PHSEL0_CH3                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_533M_PHSEL1_CH3                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_533M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_533M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_533M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_533M_SOC_DRV_CH4                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_533M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_533M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_533M_PHSEL0_CH4                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_533M_PHSEL1_CH4                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_533M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_533M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_533M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_533M_SOC_DRV_CH5                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_533M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_533M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_533M_PHSEL0_CH5                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_533M_PHSEL1_CH5                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_533M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_533M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_533M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_533M_SOC_DRV_CH6                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_533M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_533M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_533M_PHSEL0_CH6                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_533M_PHSEL1_CH6                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_533M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_533M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_533M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_533M_SOC_DRV_CH7                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_533M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_533M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_533M_PHSEL0_CH7                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_533M_PHSEL1_CH7                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_533M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_533M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_533M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_533M_SOC_DRV_CH8                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_533M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_533M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_533M_PHSEL0_CH8                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_533M_PHSEL1_CH8                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_533M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_533M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_533M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_533M_SOC_DRV_CH9                              0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_533M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_533M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_533M_PHSEL0_CH9                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_533M_PHSEL1_CH9                               28                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_533M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_533M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_533M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_533M_SOC_DRV_CH10                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_533M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_533M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_533M_PHSEL0_CH10                              32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_533M_PHSEL1_CH10                              27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_533M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_533M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_533M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_533M_SOC_DRV_CH11                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_533M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_533M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_533M_PHSEL0_CH11                              29                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_533M_PHSEL1_CH11                              26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_533M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_533M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_533M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_533M_SOC_DRV_CH12                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_533M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_533M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_533M_PHSEL0_CH12                              30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_533M_PHSEL1_CH12                              26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_533M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_533M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_533M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_533M_SOC_DRV_CH13                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_533M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_533M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_533M_PHSEL0_CH13                              29                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_533M_PHSEL1_CH13                              25                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_533M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_533M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_533M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_533M_SOC_DRV_CH14                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_533M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_533M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_533M_PHSEL0_CH14                              33                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_533M_PHSEL1_CH14                              27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_533M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_533M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_533M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_533M_SOC_DRV_CH15                             0x4                                                                             /// SOC driver strength for specify channel
#define SOC_533M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_533M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_533M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_533M_PHSEL0_CH15                              28                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_533M_PHSEL1_CH15                              26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_533M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_533M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_533M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

#define SOC_600M_SOC_DRV_CH0                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH0                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel0
#define SOC_600M_ODT_REB_CH0                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel0
#define SOC_600M_ODT_DATA_CH0                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_600M_PHSEL0_CH0                               33                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_600M_PHSEL1_CH0                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel0
#define SOC_600M_ZP_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_600M_ZN_CH0                                   0x15                                                                            /// SOC ZP for channel 0
#define SOC_600M_ZPNODT_CH0                               0x6                                                                             /// SOC ZPNODT for channel 0
#define SOC_600M_SOC_DRV_CH1                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH1                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel1
#define SOC_600M_ODT_REB_CH1                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel1
#define SOC_600M_ODT_DATA_CH1                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel1
#define SOC_600M_PHSEL0_CH1                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel1                                                                          /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel0
#define SOC_600M_PHSEL1_CH1                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel1
#define SOC_600M_ZP_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_600M_ZN_CH1                                   0x15                                                                            /// SOC ZP for channel 1
#define SOC_600M_ZPNODT_CH1                               0x6                                                                             /// SOC ZPNODT for channel 1
#define SOC_600M_SOC_DRV_CH2                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH2                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel2
#define SOC_600M_ODT_REB_CH2                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel2
#define SOC_600M_ODT_DATA_CH2                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel2
#define SOC_600M_PHSEL0_CH2                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel2
#define SOC_600M_PHSEL1_CH2                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel2
#define SOC_600M_ZP_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_600M_ZN_CH2                                   0x15                                                                            /// SOC ZP for channel 2
#define SOC_600M_ZPNODT_CH2                               0x6                                                                             /// SOC ZPNODT for channel 2
#define SOC_600M_SOC_DRV_CH3                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH3                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel3
#define SOC_600M_ODT_REB_CH3                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel3
#define SOC_600M_ODT_DATA_CH3                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel3
#define SOC_600M_PHSEL0_CH3                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel3
#define SOC_600M_PHSEL1_CH3                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel3
#define SOC_600M_ZP_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_600M_ZN_CH3                                   0x15                                                                            /// SOC ZP for channel 3
#define SOC_600M_ZPNODT_CH3                               0x6                                                                             /// SOC ZPNODT for channel 3
#define SOC_600M_SOC_DRV_CH4                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH4                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel4
#define SOC_600M_ODT_REB_CH4                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel4
#define SOC_600M_ODT_DATA_CH4                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel4
#define SOC_600M_PHSEL0_CH4                               28                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel4
#define SOC_600M_PHSEL1_CH4                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel4
#define SOC_600M_ZP_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_600M_ZN_CH4                                   0x15                                                                            /// SOC ZP for channel 4
#define SOC_600M_ZPNODT_CH4                               0x6                                                                             /// SOC ZPNODT for channel 4
#define SOC_600M_SOC_DRV_CH5                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH5                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel5
#define SOC_600M_ODT_REB_CH5                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel5
#define SOC_600M_ODT_DATA_CH5                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel5
#define SOC_600M_PHSEL0_CH5                               31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel5
#define SOC_600M_PHSEL1_CH5                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel5
#define SOC_600M_ZP_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_600M_ZN_CH5                                   0x15                                                                            /// SOC ZP for channel 5
#define SOC_600M_ZPNODT_CH5                               0x6                                                                             /// SOC ZPNODT for channel 5
#define SOC_600M_SOC_DRV_CH6                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH6                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel6
#define SOC_600M_ODT_REB_CH6                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel6
#define SOC_600M_ODT_DATA_CH6                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel6
#define SOC_600M_PHSEL0_CH6                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel6
#define SOC_600M_PHSEL1_CH6                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel6
#define SOC_600M_ZP_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_600M_ZN_CH6                                   0x15                                                                            /// SOC ZP for channel 6
#define SOC_600M_ZPNODT_CH6                               0x6                                                                             /// SOC ZPNODT for channel 6
#define SOC_600M_SOC_DRV_CH7                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH7                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel7
#define SOC_600M_ODT_REB_CH7                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel7
#define SOC_600M_ODT_DATA_CH7                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel7
#define SOC_600M_PHSEL0_CH7                               30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel7
#define SOC_600M_PHSEL1_CH7                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel7
#define SOC_600M_ZP_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_600M_ZN_CH7                                   0x15                                                                            /// SOC ZP for channel 7
#define SOC_600M_ZPNODT_CH7                               0x6                                                                             /// SOC ZPNODT for channel 7
#define SOC_600M_SOC_DRV_CH8                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH8                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel8
#define SOC_600M_ODT_REB_CH8                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel8
#define SOC_600M_ODT_DATA_CH8                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel8
#define SOC_600M_PHSEL0_CH8                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel8
#define SOC_600M_PHSEL1_CH8                               26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel8
#define SOC_600M_ZP_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_600M_ZN_CH8                                   0x15                                                                            /// SOC ZP for channel 8
#define SOC_600M_ZPNODT_CH8                               0x6                                                                             /// SOC ZPNODT for channel 8
#define SOC_600M_SOC_DRV_CH9                              0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH9                              0x0                                                                             /// SOC Command Syb-PHY ODT value for channel9
#define SOC_600M_ODT_REB_CH9                              0x0                                                                             /// SOC REB Sub-PHY ODT value for channel9
#define SOC_600M_ODT_DATA_CH9                             0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel9
#define SOC_600M_PHSEL0_CH9                               32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel9
#define SOC_600M_PHSEL1_CH9                               27                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel9
#define SOC_600M_ZP_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_600M_ZN_CH9                                   0x15                                                                            /// SOC ZP for channel 9
#define SOC_600M_ZPNODT_CH9                               0x6                                                                             /// SOC ZPNODT for channel 9
#define SOC_600M_SOC_DRV_CH10                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH10                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel10
#define SOC_600M_ODT_REB_CH10                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel10
#define SOC_600M_ODT_DATA_CH10                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel0
#define SOC_600M_PHSEL0_CH10                              31                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel10
#define SOC_600M_PHSEL1_CH10                              26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel10
#define SOC_600M_ZP_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_600M_ZN_CH10                                  0x15                                                                            /// SOC ZP for channel 10
#define SOC_600M_ZPNODT_CH10                              0x6                                                                             /// SOC ZPNODT for channel 10
#define SOC_600M_SOC_DRV_CH11                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH11                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel11
#define SOC_600M_ODT_REB_CH11                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel11
#define SOC_600M_ODT_DATA_CH11                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel11
#define SOC_600M_PHSEL0_CH11                              28                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel11
#define SOC_600M_PHSEL1_CH11                              25                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel11
#define SOC_600M_ZP_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_600M_ZN_CH11                                  0x15                                                                            /// SOC ZP for channel 11
#define SOC_600M_ZPNODT_CH11                              0x6                                                                             /// SOC ZPNODT for channel 11
#define SOC_600M_SOC_DRV_CH12                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH12                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel12
#define SOC_600M_ODT_REB_CH12                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel12
#define SOC_600M_ODT_DATA_CH12                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel12
#define SOC_600M_PHSEL0_CH12                              30                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel12
#define SOC_600M_PHSEL1_CH12                              25                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel12
#define SOC_600M_ZP_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_600M_ZN_CH12                                  0x15                                                                            /// SOC ZP for channel 12
#define SOC_600M_ZPNODT_CH12                              0x6                                                                             /// SOC ZPNODT for channel 12
#define SOC_600M_SOC_DRV_CH13                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH13                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel13
#define SOC_600M_ODT_REB_CH13                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel13
#define SOC_600M_ODT_DATA_CH13                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel13
#define SOC_600M_PHSEL0_CH13                              28                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel13
#define SOC_600M_PHSEL1_CH13                              25                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel13
#define SOC_600M_ZP_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_600M_ZN_CH13                                  0x15                                                                            /// SOC ZP for channel 13
#define SOC_600M_ZPNODT_CH13                              0x6                                                                             /// SOC ZPNODT for channel 13
#define SOC_600M_SOC_DRV_CH14                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH14                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel14
#define SOC_600M_ODT_REB_CH14                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel14
#define SOC_600M_ODT_DATA_CH14                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel14
#define SOC_600M_PHSEL0_CH14                              32                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel14
#define SOC_600M_PHSEL1_CH14                              26                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel14
#define SOC_600M_ZP_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_600M_ZN_CH14                                  0x15                                                                            /// SOC ZP for channel 14
#define SOC_600M_ZPNODT_CH14                              0x6                                                                             /// SOC ZPNODT for channel 14
#define SOC_600M_SOC_DRV_CH15                             0x6                                                                             /// SOC driver strength for specify channel
#define SOC_600M_ODT_CMD_CH15                             0x0                                                                             /// SOC Command Syb-PHY ODT value for channel15
#define SOC_600M_ODT_REB_CH15                             0x0                                                                             /// SOC REB Sub-PHY ODT value for channel15
#define SOC_600M_ODT_DATA_CH15                            0x0                                                                             /// SOC Data(DQ/DQS) Syb-PHY ODT value for channel15
#define SOC_600M_PHSEL0_CH15                              26                                                                              /// SOC DLL Phase select(QS falling edge delay cell for DQ) for channel15
#define SOC_600M_PHSEL1_CH15                              24                                                                              /// SOC DLL Phase select(QS rising edge delay cell for DQ) for channel15
#define SOC_600M_ZP_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_600M_ZN_CH15                                  0x15                                                                            /// SOC ZP for channel 15
#define SOC_600M_ZPNODT_CH15                              0x6                                                                             /// SOC ZPNODT for channel 15

/// ================================================================
///  NAND VREF  definitions
/// ================================================================

/// @brief NAND VREF Table count definitions
/// None Use
#define NAND_VREF_TYPE0_COUNT                             0x00000001
#define NAND_VREF_TYPE1_COUNT                             0x00000000
#define NAND_VREF_TYPE2_COUNT                             0x00000000
#define NAND_VREF_TYPE3_COUNT                             0x00000000
#define NAND_VREF_TYPE4_COUNT                             0x00000000
#define NAND_VREF_TYPE5_COUNT                             0x00000000
#define NAND_VREF_TYPE6_COUNT                             0x00000000
#define NAND_VREF_TYPE7_COUNT                             0x00000000
#define NAND_VREF_TYPE8_COUNT                             0x00000000
#define NAND_VREF_TYPE9_COUNT                             0x00000000
#define NAND_VREF_TYPE10_COUNT                            0x00000000
#define NAND_VREF_TYPE11_COUNT                            0x00000000
#define NAND_VREF_TYPE12_COUNT                            0x00000000
#define NAND_VREF_TYPE13_COUNT                            0x00000000
#define NAND_VREF_TYPE14_COUNT                            0x00000000
#define NAND_VREF_TYPE15_COUNT                            0x00000000

/// @brief NAND VREF Type0 table definitions
/// None Use
#define NAND_VREF_TYPE0_ID0_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID0_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID0_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID0_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID0_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID0_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID0_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID0_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID0_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID0_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID0_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID0_DATA0                         0xF5FA0DF7
#define NAND_VREF_TYPE0_ID0_DATA1                         0x00FA0001
#define NAND_VREF_TYPE0_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID0_DATA3                         0x00000000

#define NAND_VREF_TYPE0_ID1_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID1_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID1_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID1_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID1_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID1_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID1_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID1_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID1_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID1_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID1_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID1_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID1_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID1_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID1_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID1_DATA0                         0xF0FEFEFB
#define NAND_VREF_TYPE0_ID1_DATA1                         0x00FA0009
#define NAND_VREF_TYPE0_ID1_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID1_DATA3                         0x00000000

#define NAND_VREF_TYPE0_ID2_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID2_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID2_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID2_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID2_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID2_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID2_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID2_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID2_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID2_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID2_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID2_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID2_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID2_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID2_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID2_DATA0                         0xF4FAFE03
#define NAND_VREF_TYPE0_ID2_DATA1                         0x00FEF809
#define NAND_VREF_TYPE0_ID2_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID2_DATA3                         0x00000000

#define NAND_VREF_TYPE0_ID3_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID3_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID3_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID3_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID3_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID3_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID3_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID3_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID3_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID3_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID3_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID3_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID3_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID3_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID3_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID3_DATA0                         0xECFAFE07
#define NAND_VREF_TYPE0_ID3_DATA1                         0x00FA0005
#define NAND_VREF_TYPE0_ID3_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID3_DATA3                         0x00000000

#define NAND_VREF_TYPE0_ID4_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID4_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID4_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID4_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID4_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID4_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID4_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID4_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID4_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID4_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID4_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID4_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID4_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID4_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID4_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID4_DATA0                         0xE8F6FAF7
#define NAND_VREF_TYPE0_ID4_DATA1                         0x00EAF805
#define NAND_VREF_TYPE0_ID4_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID4_DATA3                         0x00000000

#define NAND_VREF_TYPE0_ID5_TYPE                          0x00000000
#define NAND_VREF_TYPE0_ID5_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE0_ID5_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE0_ID5_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID5_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID5_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE0_ID5_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE0_ID5_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE0_ID5_CMD1                          0x00000000
#define NAND_VREF_TYPE0_ID5_CMD2                          0x00000000
#define NAND_VREF_TYPE0_ID5_CMD3                          0x00000000
#define NAND_VREF_TYPE0_ID5_ADDR0                         0x00008A89
#define NAND_VREF_TYPE0_ID5_ADDR1                         0x00000000
#define NAND_VREF_TYPE0_ID5_ADDR2                         0x00000000
#define NAND_VREF_TYPE0_ID5_ADDR3                         0x00000000
#define NAND_VREF_TYPE0_ID5_DATA0                         0xDDEEF5F7
#define NAND_VREF_TYPE0_ID5_DATA1                         0x00E6F805
#define NAND_VREF_TYPE0_ID5_DATA2                         0x00000000
#define NAND_VREF_TYPE0_ID5_DATA3                         0x00000000

/// @brief Definition for reset VREF value
/// None Use
#define NAND_VREF_TYPE0_ID63_TYPE                         0x00000000
#define NAND_VREF_TYPE0_ID63_CMD_LENGTH                   0x00000002
#define NAND_VREF_TYPE0_ID63_CMD_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE0_ID63_ADDR_LENGTH                  0x00000002
#define NAND_VREF_TYPE0_ID63_ADDR_VALIDBITMAP             0x00000003
#define NAND_VREF_TYPE0_ID63_DATA_LENGTH                  0x00000008
#define NAND_VREF_TYPE0_ID63_DATA_VALIDBITMAP             0x000000FF
#define NAND_VREF_TYPE0_ID63_CMD0                         0x0000D5D5
#define NAND_VREF_TYPE0_ID63_CMD1                         0x00000000
#define NAND_VREF_TYPE0_ID63_CMD2                         0x00000000
#define NAND_VREF_TYPE0_ID63_CMD3                         0x00000000
#define NAND_VREF_TYPE0_ID63_ADDR0                        0x00008A89
#define NAND_VREF_TYPE0_ID63_ADDR1                        0x00000000
#define NAND_VREF_TYPE0_ID63_ADDR2                        0x00000000
#define NAND_VREF_TYPE0_ID63_ADDR3                        0x00000000
#define NAND_VREF_TYPE0_ID63_DATA0                        0x00000000
#define NAND_VREF_TYPE0_ID63_DATA1                        0x00000000
#define NAND_VREF_TYPE0_ID63_DATA2                        0x00000000
#define NAND_VREF_TYPE0_ID63_DATA3                        0x00000000

#define NAND_VREF_TYPE1_ID0_TYPE                          0x00000001
#define NAND_VREF_TYPE1_ID0_CMD_LENGTH                    0x00000001
#define NAND_VREF_TYPE1_ID0_CMD_VALIDBITMAP               0x00000001
#define NAND_VREF_TYPE1_ID0_ADDR_LENGTH                   0x00000001
#define NAND_VREF_TYPE1_ID0_ADDR_VALIDBITMAP              0x00000001
#define NAND_VREF_TYPE1_ID0_DATA_LENGTH                   0x00000004
#define NAND_VREF_TYPE1_ID0_DATA_VALIDBITMAP              0x0000000F
#define NAND_VREF_TYPE1_ID0_CMD0                          0x000000D5
#define NAND_VREF_TYPE1_ID0_CMD1                          0x00000000
#define NAND_VREF_TYPE1_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE1_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE1_ID0_ADDR0                         0x0000008B
#define NAND_VREF_TYPE1_ID0_ADDR1                         0x00000000
#define NAND_VREF_TYPE1_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE1_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE1_ID0_DATA0                         0x00000010
#define NAND_VREF_TYPE1_ID0_DATA1                         0x00000000
#define NAND_VREF_TYPE1_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE1_ID0_DATA3                         0x00000000

/// @brief Definition for reset VREF value
/// None Use
#define NAND_VREF_TYPE1_ID63_TYPE                         0x00000001
#define NAND_VREF_TYPE1_ID63_CMD_LENGTH                   0x00000001
#define NAND_VREF_TYPE1_ID63_CMD_VALIDBITMAP              0x00000001
#define NAND_VREF_TYPE1_ID63_ADDR_LENGTH                  0x00000001
#define NAND_VREF_TYPE1_ID63_ADDR_VALIDBITMAP             0x00000001
#define NAND_VREF_TYPE1_ID63_DATA_LENGTH                  0x00000004
#define NAND_VREF_TYPE1_ID63_DATA_VALIDBITMAP             0x0000000F
#define NAND_VREF_TYPE1_ID63_CMD0                         0x000000D5
#define NAND_VREF_TYPE1_ID63_CMD1                         0x00000000
#define NAND_VREF_TYPE1_ID63_CMD2                         0x00000000
#define NAND_VREF_TYPE1_ID63_CMD3                         0x00000000
#define NAND_VREF_TYPE1_ID63_ADDR0                        0x0000008B
#define NAND_VREF_TYPE1_ID63_ADDR1                        0x00000000
#define NAND_VREF_TYPE1_ID63_ADDR2                        0x00000000
#define NAND_VREF_TYPE1_ID63_ADDR3                        0x00000000
#define NAND_VREF_TYPE1_ID63_DATA0                        0x00000000
#define NAND_VREF_TYPE1_ID63_DATA1                        0x00000000
#define NAND_VREF_TYPE1_ID63_DATA2                        0x00000000
#define NAND_VREF_TYPE1_ID63_DATA3                        0x00000000

/// @brief VREF Hard decision(HD) - 2B_T1
/// None Use
#define NAND_VREF_TYPE2_ID0_TYPE                          0x00000002
#define NAND_VREF_TYPE2_ID0_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE2_ID0_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE2_ID0_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE2_ID0_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE2_ID0_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE2_ID0_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE2_ID0_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE2_ID0_CMD1                          0x00000000
#define NAND_VREF_TYPE2_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE2_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE2_ID0_ADDR0                         0x00008A89
#define NAND_VREF_TYPE2_ID0_ADDR1                         0x00000000
#define NAND_VREF_TYPE2_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE2_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE2_ID0_DATA0                         0x00000000
#define NAND_VREF_TYPE2_ID0_DATA1                         0x00000000
#define NAND_VREF_TYPE2_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE2_ID0_DATA3                         0x00000000

#define NAND_VREF_TYPE2_ID63_TYPE                         0x00000002
#define NAND_VREF_TYPE2_ID63_CMD_LENGTH                   0x00000002
#define NAND_VREF_TYPE2_ID63_CMD_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE2_ID63_ADDR_LENGTH                  0x00000002
#define NAND_VREF_TYPE2_ID63_ADDR_VALIDBITMAP             0x00000003
#define NAND_VREF_TYPE2_ID63_DATA_LENGTH                  0x00000008
#define NAND_VREF_TYPE2_ID63_DATA_VALIDBITMAP             0x000000FF
#define NAND_VREF_TYPE2_ID63_CMD0                         0x0000D5D5
#define NAND_VREF_TYPE2_ID63_CMD1                         0x00000000
#define NAND_VREF_TYPE2_ID63_CMD2                         0x00000000
#define NAND_VREF_TYPE2_ID63_CMD3                         0x00000000
#define NAND_VREF_TYPE2_ID63_ADDR0                        0x00008A89
#define NAND_VREF_TYPE2_ID63_ADDR1                        0x00000000
#define NAND_VREF_TYPE2_ID63_ADDR2                        0x00000000
#define NAND_VREF_TYPE2_ID63_ADDR3                        0x00000000
#define NAND_VREF_TYPE2_ID63_DATA0                        0x00000000
#define NAND_VREF_TYPE2_ID63_DATA1                        0x00000000
#define NAND_VREF_TYPE2_ID63_DATA2                        0x00000000
#define NAND_VREF_TYPE2_ID63_DATA3                        0x00000000

/// @brief VREF 1st Soft descision(SD) - 2B_T1
/// None Use
#define NAND_VREF_TYPE4_ID0_TYPE                          0x00000004
#define NAND_VREF_TYPE4_ID0_CMD_LENGTH                    0x00000007
#define NAND_VREF_TYPE4_ID0_CMD_VALIDBITMAP               0x0000007F
#define NAND_VREF_TYPE4_ID0_ADDR_LENGTH                   0x00000007
#define NAND_VREF_TYPE4_ID0_ADDR_VALIDBITMAP              0x0000007F
#define NAND_VREF_TYPE4_ID0_DATA_LENGTH                   0x00000007
#define NAND_VREF_TYPE4_ID0_DATA_VALIDBITMAP              0x0000007F
#define NAND_VREF_TYPE4_ID0_CMD0                          0x55555555
#define NAND_VREF_TYPE4_ID0_CMD1                          0x00555555
#define NAND_VREF_TYPE4_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE4_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE4_ID0_ADDR0                         0x06050403
#define NAND_VREF_TYPE4_ID0_ADDR1                         0x00090807
#define NAND_VREF_TYPE4_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE4_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE4_ID0_DATA0                         0x08080808
#define NAND_VREF_TYPE4_ID0_DATA1                         0x00080808
#define NAND_VREF_TYPE4_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE4_ID0_DATA3                         0x00000000

#define NAND_VREF_TYPE4_ID63_TYPE                         0x00000004
#define NAND_VREF_TYPE4_ID63_CMD_LENGTH                   0x00000008
#define NAND_VREF_TYPE4_ID63_CMD_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE4_ID63_ADDR_LENGTH                  0x00000007
#define NAND_VREF_TYPE4_ID63_ADDR_VALIDBITMAP             0x0000007F
#define NAND_VREF_TYPE4_ID63_DATA_LENGTH                  0x00000007
#define NAND_VREF_TYPE4_ID63_DATA_VALIDBITMAP             0x0000007F
#define NAND_VREF_TYPE4_ID63_CMD0                         0x55555555
#define NAND_VREF_TYPE4_ID63_CMD1                         0xFF555555
#define NAND_VREF_TYPE4_ID63_CMD2                         0x00000000
#define NAND_VREF_TYPE4_ID63_CMD3                         0x00000000
#define NAND_VREF_TYPE4_ID63_ADDR0                        0x06050403
#define NAND_VREF_TYPE4_ID63_ADDR1                        0x00090807
#define NAND_VREF_TYPE4_ID63_ADDR2                        0x00000000
#define NAND_VREF_TYPE4_ID63_ADDR3                        0x00000000
#define NAND_VREF_TYPE4_ID63_DATA0                        0x00000000
#define NAND_VREF_TYPE4_ID63_DATA1                        0x00000000
#define NAND_VREF_TYPE4_ID63_DATA2                        0x00000000
#define NAND_VREF_TYPE4_ID63_DATA3                        0x00000000

/// @brief VREF 2nd Soft descision(SD) - 2B_T1
/// None Use
#define NAND_VREF_TYPE5_ID0_TYPE                          0x00000005
#define NAND_VREF_TYPE5_ID0_CMD_LENGTH                    0x00000007
#define NAND_VREF_TYPE5_ID0_CMD_VALIDBITMAP               0x0000007F
#define NAND_VREF_TYPE5_ID0_ADDR_LENGTH                   0x00000007
#define NAND_VREF_TYPE5_ID0_ADDR_VALIDBITMAP              0x0000007F
#define NAND_VREF_TYPE5_ID0_DATA_LENGTH                   0x00000007
#define NAND_VREF_TYPE5_ID0_DATA_VALIDBITMAP              0x0000007F
#define NAND_VREF_TYPE5_ID0_CMD0                          0x55555555
#define NAND_VREF_TYPE5_ID0_CMD1                          0x00555555
#define NAND_VREF_TYPE5_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE5_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE5_ID0_ADDR0                         0x06050403
#define NAND_VREF_TYPE5_ID0_ADDR1                         0x00090807
#define NAND_VREF_TYPE5_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE5_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE5_ID0_DATA0                         0xF8F8F8F8
#define NAND_VREF_TYPE5_ID0_DATA1                         0x00F8F8F8
#define NAND_VREF_TYPE5_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE5_ID0_DATA3                         0x00000000

/// @brief VREF positive for Soft descision(SD) - 2B_T2
/// None Use
#define NAND_VREF_TYPE8_ID0_TYPE                          0x00000008
#define NAND_VREF_TYPE8_ID0_CMD_LENGTH                    0x00000002
#define NAND_VREF_TYPE8_ID0_CMD_VALIDBITMAP               0x00000003
#define NAND_VREF_TYPE8_ID0_ADDR_LENGTH                   0x00000002
#define NAND_VREF_TYPE8_ID0_ADDR_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE8_ID0_DATA_LENGTH                   0x00000008
#define NAND_VREF_TYPE8_ID0_DATA_VALIDBITMAP              0x000000FF
#define NAND_VREF_TYPE8_ID0_CMD0                          0x0000D5D5
#define NAND_VREF_TYPE8_ID0_CMD1                          0x00000000
#define NAND_VREF_TYPE8_ID0_CMD2                          0x00000000
#define NAND_VREF_TYPE8_ID0_CMD3                          0x00000000
#define NAND_VREF_TYPE8_ID0_ADDR0                         0x00008A89
#define NAND_VREF_TYPE8_ID0_ADDR1                         0x00000000
#define NAND_VREF_TYPE8_ID0_ADDR2                         0x00000000
#define NAND_VREF_TYPE8_ID0_ADDR3                         0x00000000
#define NAND_VREF_TYPE8_ID0_DATA0                         0x08080808
#define NAND_VREF_TYPE8_ID0_DATA1                         0x00080808
#define NAND_VREF_TYPE8_ID0_DATA2                         0x00000000
#define NAND_VREF_TYPE8_ID0_DATA3                         0x00000000

#define NAND_VREF_TYPE8_ID63_TYPE                         0x00000008
#define NAND_VREF_TYPE8_ID63_CMD_LENGTH                   0x00000002
#define NAND_VREF_TYPE8_ID63_CMD_VALIDBITMAP              0x00000003
#define NAND_VREF_TYPE8_ID63_ADDR_LENGTH                  0x00000002
#define NAND_VREF_TYPE8_ID63_ADDR_VALIDBITMAP             0x00000003
#define NAND_VREF_TYPE8_ID63_DATA_LENGTH                  0x00000008
#define NAND_VREF_TYPE8_ID63_DATA_VALIDBITMAP             0x000000FF
#define NAND_VREF_TYPE8_ID63_CMD0                         0x0000D5D5
#define NAND_VREF_TYPE8_ID63_CMD1                         0x00000000
#define NAND_VREF_TYPE8_ID63_CMD2                         0x00000000
#define NAND_VREF_TYPE8_ID63_CMD3                         0x00000000
#define NAND_VREF_TYPE8_ID63_ADDR0                        0x00008A89
#define NAND_VREF_TYPE8_ID63_ADDR1                        0x00000000
#define NAND_VREF_TYPE8_ID63_ADDR2                        0x00000000
#define NAND_VREF_TYPE8_ID63_ADDR3                        0x00000000
#define NAND_VREF_TYPE8_ID63_DATA0                        0x00000000
#define NAND_VREF_TYPE8_ID63_DATA1                        0x00000000
#define NAND_VREF_TYPE8_ID63_DATA2                        0x00000000
#define NAND_VREF_TYPE8_ID63_DATA3                        0x00000000

/// @brief VREF positive for Soft descision(SD) in pSLC - 2B_T2

/// @brief VREF negative for Soft descision(SD) - 2B_T2
/// None Use
// #define NAND_VREF_TYPE10_ID0_TYPE                          0x0000000A
// #define NAND_VREF_TYPE10_ID0_CMD_LENGTH                    0x00000002
// #define NAND_VREF_TYPE10_ID0_CMD_VALIDBITMAP               0x00000003
// #define NAND_VREF_TYPE10_ID0_ADDR_LENGTH                   0x00000002
// #define NAND_VREF_TYPE10_ID0_ADDR_VALIDBITMAP              0x00000003
// #define NAND_VREF_TYPE10_ID0_DATA_LENGTH                   0x00000008
// #define NAND_VREF_TYPE10_ID0_DATA_VALIDBITMAP              0x000000FF
// #define NAND_VREF_TYPE10_ID0_CMD0                          0x0000D5D5
// #define NAND_VREF_TYPE10_ID0_CMD1                          0x00000000
// #define NAND_VREF_TYPE10_ID0_CMD2                          0x00000000
// #define NAND_VREF_TYPE10_ID0_CMD3                          0x00000000
// #define NAND_VREF_TYPE10_ID0_ADDR0                         0x00008A89
// #define NAND_VREF_TYPE10_ID0_ADDR1                         0x00000000
// #define NAND_VREF_TYPE10_ID0_ADDR2                         0x00000000
// #define NAND_VREF_TYPE10_ID0_ADDR3                         0x00000000
// #define NAND_VREF_TYPE10_ID0_DATA0                         0xF8F8F8F8
// #define NAND_VREF_TYPE10_ID0_DATA1                         0x00F8F8F8
// #define NAND_VREF_TYPE10_ID0_DATA2                         0x00000000
// #define NAND_VREF_TYPE10_ID0_DATA3                         0x00000000

/// @brief DLL bypass delay
#define NAND_DLL_DELAY_TEST                                0x0000006e

/// @brief NAND Task Manager Configuration
#define NAND_QS_GATE_EN                                    0x00000000
#define NAND_QS_GATE_DLY_CFG                               0x00000006
#define NAND_SDR_RE_DLY_CFG                                0x00000006
#define NAND_RPTR_DLY_CFG                                  0x00000004

/// @brief VREF negative for Soft descision(SD) in pSLC - 2B_T2

/// @brief NAND relative phase wait time value settings
#define PHASE_WAIT_TIME_RESET_SOC                         (1000)     // reset - 100 us (1000 X 100ns) Phase wait time value
#define PHASE_WAIT_TIME_RESET_NOT_SOC                     (50)       // reset - 5 us (50 X 100ns) Phase wait time value for FPGA/ Emulator/ HW Simulator, except SOC.
#define PHASE_WAIT_TIME_PROG                              (400)      // program - 40us (400 X 100ns) Phase wait time value
#define PHASE_WAIT_TIME_READ                              (100)      // read - 3us (30 X 100ns) Phase wait time value
#define PHASE_WAIT_TIME_ERASE                             (20000)    // erase - 2ms (20000 x 100 ns) Phase wait time value
#define PHASE_WAIT_TIME_SNAPREAD                          (2000)     // snap read - 200 us (2000 X 100ns)Phase wait time value
#define PHASE_WAIT_TIME_CACHEREAD                         (140)      // cache read - 14us (140 X 100ns) Phase wait time value
#define PHASE_WAIT_TIME_GETSETFEAT                        (10)       // get/set feat - 1 us (10 X 100ns) Phase wait time value

/// @brief NAND LUN per CE
#define GET_NAND_LUNS(ID)                                 (1<<((ID[2])&0x3))

/// @brief NAND Micro Sequence
#define USEQ_OP_C_MS_BUSY_CHECK                          0
#define USEQ_OP_C_MS_RESET                               7
#define USEQ_OP_C_MS_ASE_DEV_RST                         17
#define USEQ_OP_C_MS_POWER_ON_RESET                      27
#define USEQ_OP_C_MS_ASE_LUN_RST                         34
#define USEQ_OP_C_MS_ASE_VOL_LUN_SEL                     46
#define USEQ_OP_C_MS_ZQ_CALIBRATION                      48
#define USEQ_OP_C_MS_READ_ID                             59
#define USEQ_OP_C_MS_SET_FEATURE_DDR                     65
#define USEQ_OP_C_MS_SET_FEATURE_DDR_BY_LUN              74
#define USEQ_OP_C_MS_GET_FEATURE_DDR                     84
#define USEQ_OP_C_MS_GET_FEATURE_DDR_BY_LUN              100
#define USEQ_OP_C_MS_DCC_TRAINING_PAGE_REG_READ          111
#define USEQ_OP_C_MS_LUN_READ_DQ_TRAINING                125
#define USEQ_OP_C_MS_LUN_WRITE_DQ_TRAINING_DATA_WRITE    131
#define USEQ_OP_C_MS_LUN_WRITE_DQ_TRAINING_DATA_READ     137
#define USEQ_OP_C_MS_REG_WRITE                           143
#define USEQ_OP_C_MS_SP_TLC_CELL_READ                    149
#define USEQ_OP_C_MS_SP_SLC_CELL_READ                    157
#define USEQ_OP_C_MS_SP_SLC_READ                         171
#define USEQ_OP_C_MS_SP_TLC_READ                         193
#define USEQ_OP_C_MS_REG_READ                            201
#define USEQ_OP_C_MS_IPR_READ                            209
#define USEQ_OP_C_MS_MP_SLC_READ                         232
#define USEQ_OP_C_MS_MP_TLC_READ                         269
#define USEQ_OP_C_MS_SP_ELS_READ                         307
#define USEQ_OP_C_MS_IPR_ELS_READ                        324
#define USEQ_OP_C_MS_READ_RETRY_TLC_ONE_DESC             348
#define USEQ_OP_C_MS_READ_RETRY_SLC_ONE_DESC             400
#define USEQ_OP_C_MS_SP_SLC_WRITE                        449
#define USEQ_OP_C_MS_SP_TLC_WRITE                        464
#define USEQ_OP_C_MS_MP_SLC_WRITE                        512
#define USEQ_OP_C_MS_MP_TLC_WRITE                        542
#define USEQ_OP_C_MS_SP_TLC_WRITE_WITH_PS_ENABLE         638
#define USEQ_OP_C_MS_MP_TLC_WRITE_WITH_PS_ENABLE         686
#define USEQ_OP_C_MS_SP_ELS_WRITE                        782
#define USEQ_OP_C_MS_MP_ELS_WRITE                        799
#define USEQ_OP_C_MS_SP_SLC_ERASE                        833
#define USEQ_OP_C_MS_SP_TLC_ERASE                        847
#define USEQ_OP_C_MS_MP_SLC_ERASE                        861
#define USEQ_OP_C_MS_MP_TLC_ERASE                        881
#define USEQ_OP_C_MS_SP_TLC_ERASE_WITH_ES_ENABLE         897
#define USEQ_OP_C_MS_MP_TLC_ERASE_WITH_ES_ENABLE         911
#define USEQ_OP_C_MS_SP_SLC_ERASE_WITH_ES_ENABLE         927
#define USEQ_OP_C_MS_MP_SLC_ERASE_WITH_ES_ENABLE         941
#define USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN0                961
#define USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN1                973
#define USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN2                985
#define USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN3                997
#define USEQ_OP_C_MS_PROGRAM_RESUME_LUN0                 1009
#define USEQ_OP_C_MS_PROGRAM_RESUME_LUN1                 1015
#define USEQ_OP_C_MS_PROGRAM_RESUME_LUN2                 1021
#define USEQ_OP_C_MS_PROGRAM_RESUME_LUN3                 1027
#define USEQ_OP_C_MS_ERASE_SUSPEND                       1033
#define USEQ_OP_C_MS_SP_SLC_ERASE_RESUME                 1052
#define USEQ_OP_C_MS_MP_SLC_ERASE_RESUME                 1065
#define USEQ_OP_C_MS_SP_TLC_ERASE_RESUME                 1078
#define USEQ_OP_C_MS_MP_TLC_ERASE_RESUME                 1091
#define USEQ_OP_C_MS_READ_RETRY_TLC_SSR                  1104
#define USEQ_OP_C_MS_IFDCC_TRAINING_DATA_WRITE           NULL
#define USEQ_OP_C_MS_IFDCC_TRAINING_DATA_READ            NULL
#define USEQ_OP_C_MS_NO_BUSY_SET_FEATURE_BY_LUN          NULL
#define USEQ_OP_C_MS_READ_RETRY_DLA_TLC_ONE_DESC         NULL

/// @brief NAND High Speed Releated Configuration
// #define NAND_DRIVE_FEATURE_ADDR                                      0x00000010 ///<    ADDR = Drive strength
// #define NAND_ODT_FEATURE_ADDR                                        0x00000002 ///<    ADDR = Set/Get ODT
// #define NAND_DCC_TRAINING_FEATURE_ADDR                               0x00000020 ///<    ADDR = DCC Training
// #define NAND_WRITE_TRAINING_RX_FEATURE_ADDR                          0x00000021 ///<    ADDR = WRITE Training RX

//define this array for keep compile pass
// extern const uint8_t gReadDqTrainingDataArray[1];
