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
//! @file   HalNvmeDatm.h
//! @brief  NVMe Data Manager HAL API Header file.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "NvmeSramData.h"

#include "ErrorCodes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
#define Dual_Port_MAX_WRITE_CHANNEL_NUM    (2)
#define Single_Port_MAX_WRITE_CHANNEL_NUM  (4)
#define MAX_WRITE_CHANNEL_NUM              (4) // Set use one write channel , fix DATM_Err when multichunk enable
#define SUPPORTED_WRITE_CHANNEL_NUM        (3)

#define NORMAL_PRP_CAM_NUM                 (512)
//#define NORMAL_URGENT_CAM_NUM              (576)
#define LARGE_URGENT_CAM_NUM               (64)
#define DATM_INJECT_ERROR_BIT_IDX          (11)

///@brief type for injecting datm memory error,only used for B0.
typedef enum
{
    cDatmInjectDdrReadEccError                 = (0x00),      ///< for DDR_RD_DAB_BUF
    cDatmInjectDdrWriteEccError,                              ///< for DDR_WR_DAB_BUF
    cDatmInjectIdsReadEccError,                               ///< for IDS_RD_DAB_BUF
    cDatmInjectHmcDmaReadEccError,                            ///< for HMBC_DMA_RD_DAB_BUF
    cDatmInjectHmcDmaWriteEccError,                           ///< for HMBC_DMA_WR_DAB_BUF
}DatmInjectDabBufEccError_t;

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
///  @brief LBA Format
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t MS                :16;         ///<BIT [15:0] MetaData Size.
        uint32_t LBADS             : 3;         ///<BIT [18:16] LBA Data Size.
        uint32_t ALRATIO           : 3;         ///<BIT [21:19] AL Ratio.
        uint32_t MPECC_EN          : 1;         ///<BIT [22] MPECC Enable.
        uint32_t HLBA_EN           : 1;         ///<BIT [23] Host LBA Enable.
        uint32_t HLBA_SIZE         : 1;         ///<BIT [24] Host LBA Size.
        uint32_t HLBA_FIRST        : 1;         ///<BIT [25] HLBA in front of LBA enable.
        uint32_t BCRC_EN           : 1;         ///<BIT [26] BCRC Enable.
        uint32_t AES_EN            : 1;         ///<BIT [27] AES Enable.
        uint32_t BCRC_LBA_EMB_MODE : 2;         ///<BIT [29:28] BCRC LBA EMB Mode.
        uint32_t DPP_SEP           : 2;         ///<BIT [31:30] DPP Separate Mode setting.
    } b;
} DatmLbaFormat_t;
COMPILE_ASSERT(sizeof(DatmLbaFormat_t) == (4), "The size of DatmLbaFormat_t shall be 4");

/// @brief Extended LBA Format
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t STM               : 8;         ///<BIT [7:0] Storage Tag Mask.
        uint32_t STS               : 7;         ///<BIT [14:8] Storage Tag Size.
        uint32_t RSVD_15           : 1;         ///<BIT [15] Reserved.
        uint32_t GS                : 2;         ///<BIT [17:16] Guard CRC Size.
        uint32_t RSVD_18_31        :14;         ///<BIT [18:31] Reserved.
    } b;
} DatmLbaFormatExt_t;
COMPILE_ASSERT(sizeof(DatmLbaFormatExt_t) == (4), "The size of DatmLbaFormatExt_t shall be 4");

///  @brief data path protection error interrupt mask
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t RD_ERR_INT_MSK_DPP              : 1;         ///<BIT [0] Data Manager CPU Interrupt Mask by Read Engine DPP Error.
        uint32_t RD_ERR_INT_MSK_MPECC_ERR        : 1;         ///<BIT [1] RD Error Interrupt Mask MPECC Error.
        uint32_t RD_ERR_INT_MSK_BCRC_ERR         : 1;         ///<BIT [2] RD Error Interrupt Mask BCRC Error.
        uint32_t RD_ERR_INT_MSK_HLBA_MMATCH      : 1;         ///<BIT [3] RD Error Interrupt Mask HLBA Mismatch.
        uint32_t WR_ERR_INT_MSK_DPP              : 1;         ///<BIT [4] Data Manager CPU Interrupt Mask by Write Engine DPP Error.
        uint32_t WR_ERR_INT_MSK_MPECC_ERR        : 1;         ///<BIT [5] WR Error Interrupt Mask MPECC Error.
        uint32_t WR_ERR_INT_MSK_BCRC_ERR         : 1;         ///<BIT [6] 0h: The data manager sets DTDBM even without ABBM abort for E2E/AES error command.
                                                              ///         1h: The data manager does not set DTDBM until ABBM abort for E2E/AES error command.
        uint32_t WR_ERR_INT_MSK_HLBA_MMATCH      : 1;         ///<BIT [7] WR Error Interrupt Mask HLBA Mismatch.
        uint32_t RD_ERR_INT_MSK_E2E              : 1;         ///<BIT [8] Data Manager CPU Interrupt Mask by Read Engine E2E Error.
        uint32_t RD_ERR_INT_MSK_GUARD_ERR        : 1;         ///<BIT [9] RD E2E Guard Error Interrupt Mask.
        uint32_t RD_ERR_INT_MSK_LBAT_ERR         : 1;         ///<BIT [10] RD E2E LBAT Error Interrupt Mask.
        uint32_t RD_ERR_INT_MSK_LBRT_ERR         : 1;         ///<BIT [11] RD E2E LBRT Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_E2E              : 1;         ///<BIT [12] Data Manager CPU Interrupt Mask by Write Engine E2E Error.
        uint32_t WR_ERR_INT_MSK_GUARD_ERR        : 1;         ///<BIT [13] WR E2E Guard Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_LBAT_ERR         : 1;         ///<BIT [14] WR E2E LBAT Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_LBRT_ERR         : 1;         ///<BIT [15] WR E2E LBRT Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_AES_ERR          : 1;         ///<BIT [16] WR AES Encryption Error Interrupt Mask.
        uint32_t RD_ERR_INT_MSK_LBST_ERR         : 1;         ///<BIT [17] RD E2E LBST Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_LBST_ERR         : 1;         ///<BIT [18] WR E2E LBST Error Interrupt Mask.
        uint32_t WR_ERR_INT_MSK_DUP_ERR          : 1;         ///<BIT [19] WR E2E Duplicate UDF Error Interrupt Mask.
        uint32_t RD_ERR_INT_MSK_DUP_ERR          : 1;         ///<BIT [20] RD E2E Duplicate UDF Error Interrupt Mask.
        uint32_t PI_NEW_BYTE_SWAP                : 1;         ///<BIT [21] Data Manager PI enhancement Endianess. 0h: Little Endian. 1h: Big Endian.
        uint32_t RSVD_22_31                      :10;         ///<BIT [31:22] Reserved.
    } b;
} DatmDppErrIntrMsk_t;
COMPILE_ASSERT(sizeof(DatmDppErrIntrMsk_t) == (4), "The size of DatmDppErrIntrMsk_t shall be 4");

///  @brief Data Manager AXI Abort Status
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t DDR_RD_DONE             : 1;         ///<BIT [0] DATM DDR AXI Read Abort Done.
        uint32_t DDR_WR_DONE             : 1;         ///<BIT [1] DATM DDR AXI Write Abort Done.
        uint32_t SSDF_RD_DONE            : 1;         ///<BIT [2] DATM SSDF AXI Read Abort Done.
        uint32_t SRAM_RD_DONE            : 1;         ///<BIT [3] DATM SRAM AXI Read Abort Done.
        uint32_t RSVD_4_31               :28;         ///<BIT [31:4] Reserved.
    } b;
} DatmAxiAbtStatus_t;
COMPILE_ASSERT(sizeof(DatmAxiAbtStatus_t) == (4), "The size of DatmAxiAbtStatus_t shall be 4");

///  @brief  Force or ignore Sram Prity Error
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t PRP_ADDR_ForceReadPerr  : 2;         ///<BIT [1:0] Force PRP SRAM Address Field Read Parity Error.
        uint32_t SGL_ADDR_ForceReadPerr  : 2;         ///<BIT [3:2] Force SGL SRAM Address Field Read Parity Error.
        uint32_t PRP_ADDR_IgnorReadPerr  : 1;         ///<BIT [4] Ignor PRP SRAM Address Field Read Parity Error.
        uint32_t SGL_ADDR_IgnorReadPerr  : 1;         ///<BIT [5] Ignor SGL SRAM Address Field Read Parity Error.
        uint32_t SGL_WFIFO_ForceReadPerr : 2;         ///<BIT [7:6] Force SGL SRAM WFIFO Read Parity Error.
        uint32_t STC_SRAM_ForceReadPerr  : 2;         ///<BIT [9:8] Force STC SRAM Read Parity Error.
        uint32_t SGL_WFIFO_IgnorReadPerr : 1;         ///<BIT [10] Ignor SGL WFIFO Read Parity Error.
        uint32_t RSVD_11                 : 1;         ///<BIT [11] Reserved.
        uint32_t STC_SRAM_IgnorReadPerr  : 1;         ///<BIT [12] Ignor STC SRAM Read Parity Error.
        uint32_t RSVD_13_15              : 3;         ///<BIT [15:13] Reserved.
        uint32_t PRP_BYTE_ForceReadPerr  : 2;         ///<BIT [17:16] Force PRP SRAM Byte Field Read Parity Error.
        uint32_t RSVD_18_19              : 2;         ///<BIT [19:18] Reserved.
        uint32_t PRP_BYTE_IgnorReadPerr  : 1;         ///<BIT [20] Ignor PRP SRAM Byte Field Read Parity Error.
        uint32_t RSVD_21_23              : 3;         ///<BIT [23:21] Reserved.
        uint32_t LCE_SRAM_ForceReadPerr  : 2;         ///<BIT [25:24] Force LCE SRAM Byte Field Read Parity Error.
        uint32_t RSVD_26_27              : 2;         ///<BIT [27:26] Reserved.
        uint32_t LCE_SRAM_IgnorReadPerr  : 1;         ///<BIT [28] Ignor LCE SRAM Byte Field Read Parity Error.
        uint32_t RSVD_29_31              : 3;         ///<BIT [31:29] Reserved.
    } b;
} DatmInjectOrIgnoreSramParityError_t;
COMPILE_ASSERT(sizeof(DatmInjectOrIgnoreSramParityError_t) == (4), "The size of DatmInjectOrIgnoreSramParityError_t shall be 4");

///  @brief  0x2A: DATM (PRP Setup Engine) - LCE SRAM Parity Error
typedef union
{
    uint64_t all;
    struct                                ///< Packet Type 0, 1 or 2
    {
        uint32_t CMD_INDEX         :10;   ///<BIT [09:00] Command Index
        uint32_t RSVD_10_17        : 8;   ///<BIT [17:10] Reserved
        uint32_t LC_IDX            : 2;   ///<BIT [19:18] Large Command Index
        uint32_t RSVD_20_29        :10;   ///<BIT [29:20] Reserved
        uint32_t SC                : 1;   ///<BIT [30]    Set Clear SRAM
        uint32_t CI                : 1;   ///<BIT [31]    Correction Information (0: Uncorrectable, 1: Correctable)
        uint32_t SM_CUR_ST         : 7;   ///<BIT [38:32] Internal FSM State
        uint32_t RSVD39            : 1;   ///<BIT [39]    Reserved
        uint32_t BLOCK_ID          : 3;   ///<BIT [42:40] Internal Block ID
        uint32_t RSVD_43_55        :13;   ///<BIT [55:43] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmPrpLceSramParityError_t;
COMPILE_ASSERT(sizeof(NvmeDatmPrpLceSramParityError_t) == (8), "The size of NvmeDatmPrpLceSramParityError_t shall be 8");

///  @brief  0x4B: DATM (PRP Fecther) - Packet Manager Error, only available for 1333 B0
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CMD_INDEX         : 9;   ///<BIT [08:00] Command Index
        uint32_t RSVD_09_15        : 7;   ///<BIT [15:09] Reserved
        uint32_t PKTMSTAT          : 3;   ///<BIT [18:16] Packet Manager Status
        uint32_t RSVD_19_31        :13;   ///<BIT [31:19] Reserved
        uint32_t RSVD_32_55        :24;   ///<BIT [55:32] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmPacketManagerError_t;
COMPILE_ASSERT(sizeof(NvmeDatmPacketManagerError_t) == (8), "The size of NvmeDatmPacketManagerError_t shall be 8");

///  @brief  0x61: DATM (Read Engine) - SGL Packet Manager Error, only available for 1333 B0
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t AU_INDEX          :10;   ///<BIT [09:00] Au Index
        uint32_t RSVD_10_14        : 5;   ///<BIT [14:10] Reserved
        uint32_t CMD_INDEX         : 9;   ///<BIT [23:15] Command Index
        uint32_t RSVD_24_31        : 8;   ///<BIT [31:24] Reserved
        uint32_t RSVD_32_55        :24;   ///<BIT [55:32] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReSglPktmError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReSglPktmError_t) == (8), "The size of NvmeDatmReSglPktmError_t shall be 8");

///  @brief  0x63: DATM (Read Engine) - SGL Axi Error, only available for 1333 B0
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t AU_INDEX          :10;   ///<BIT [09:00] Au Index
        uint32_t RSVD_10_14        : 5;   ///<BIT [14:10] Reserved
        uint32_t CMD_INDEX         : 9;   ///<BIT [23:15] Command Index
        uint32_t RSVD_24_31        : 8;   ///<BIT [31:24] Reserved
        uint32_t RSVD_32_55        :24;   ///<BIT [55:32] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReSglAxiError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReSglAxiError_t) == (8), "The size of NvmeDatmReSglAxiError_t shall be 8");

///  @brief  0x64: DATM (Read Engine) - SGL Table Read Format Error, only available for 1333 B0
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t AU_INDEX          :10;   ///<BIT [09:00] Au Index
        uint32_t RSVD_10_14        : 5;   ///<BIT [14:10] Reserved
        uint32_t CMD_INDEX         : 9;   ///<BIT [23:15] Command Index
        uint32_t RSVD_24_31        : 8;   ///<BIT [31:24] Reserved
        uint32_t RSVD_32_55        :24;   ///<BIT [55:32] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReSglTblReadFormatError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReSglTblReadFormatError_t) == (8), "The size of NvmeDatmReSglTblReadFormatError_t shall be 8");

/// @brief Error Code 0x6C DATM (Read Engine) - End-to-end / Data Path Protection Errors
typedef union
{
    uint64_t all;
    struct                                 ///< Packet Type 0, 1 or 2
    {
        uint32_t CMD_INDEX          :16;   ///<BIT [15:00] Command Index
        uint32_t AU_INDEX           :16;   ///<BIT [31:16] AU Index
        uint32_t MPECC_ERR          : 1;   ///<BIT [32]    MPECC Check Error
        uint32_t HLBA_ERR           : 1;   ///<BIT [33]    HLBA Check Error
        uint32_t BCRC_ERR           : 1;   ///<BIT [34]    BCRC Check Error
        uint32_t E2E_GUARD_ERR      : 1;   ///<BIT [35]    T10 End-To-End Guard Check Error
        uint32_t E2E_LBA_ERR        : 1;   ///<BIT [36]    T10 End-To-End Logical Block Application Tag Check Error
        uint32_t E2E_LBR_ERR        : 1;   ///<BIT [37]    T10 End-To-End Logical Block Reference Tag Check Error
        uint32_t IDS_SLAVE_ERR      : 1;   ///<BIT [38]    AXI Slave Error From IDS
        uint32_t IDS_DECODE_ERR     : 1;   ///<BIT [39]    AXI Decode Error From IDS
        uint32_t DDR_SLAVE_ERR      : 1;   ///<BIT [40]    AXI Slave Error
        uint32_t DDR_DECODE_ERR     : 1;   ///<BIT [41]    AXI Decode Error
        uint32_t RSVD42             : 1;   ///<BIT [42]    Reserved
        uint32_t E2E_ST_ERR         : 1;   ///<BIT [43]    T10 End-To-End Logical Block Storage Tag Check Error
        uint32_t MPECC_ERR_SEC_NUM  : 4;   ///<BIT [47:44] MPECC Error Sector Number
        uint32_t HLBA_ERR_SEC_NUM   : 4;   ///<BIT [51:48] HLBA Error Sector Number
        uint32_t BCRC_ERR_SEC_NUM   : 4;   ///<BIT [55:52] BCRC Error Sector Number
        uint32_t ERROR_CODE         : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReE2eDppError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReE2eDppError_t) == (8), "The size of NvmeDatmReE2eDppError_t shall be 8");

/// @brief Error Code 0x6D DATM (Read Engine) - End-to-end / Data Path Protection Errors (AES)
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CMD_INDEX              :16;   ///<BIT [15:00] Command Index
        uint32_t AU_INDEX               :16;   ///<BIT [31:16] AU Index
        uint32_t AES_ERROR              : 8;   ///<BIT [39:32] AES Error
                                               ///<BIT [32] Range Error Indicator (0=Rnage Not Found, 1 = Range Access Denied)
                                               ///<BIT [33] Range Error occurs
                                               ///<BIT [34] Key1 memory 1-bit parity error occurs
                                               ///<BIT [35] Key1 memory 2-bit parity error occurs
                                               ///<BIT [36] Key2 memory 1-bit parity error occurs
                                               ///<BIT [37] Key2 memory 2-bit parity error occurs
                                               ///<BIT [38] IV memory 1-bit parity error occurs
                                               ///<BIT [39] IV memory 2-bit parity error occurs
        uint32_t RSVD_40_53             :14;   ///<BIT [55:40] reserved
        uint32_t IDS_DAB_MEM_ECC_ERROR  : 1;   ///<BIT [54:54] IDS dab memory ecc error
        uint32_t DDR_DAB_MEM_ECC_ERROR  : 1;   ///<BIT [55:55] DDR dab memory ecc error
        uint32_t ERROR_CODE             : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReE2eDppAesError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReE2eDppAesError_t) == (8), "The size of NvmeDatmReE2eDppAesError_t shall be 8");

/// @brief Error Code 0x6E DATM (Read Engine) - DATM (Read Engine) - CMD SRAM Parity Error
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CMD_INDEX         :16;   ///<BIT [15:00] Command Index
        uint32_t RSVD_15_31        :16;   ///<BIT [31:16] reserved

        uint32_t SUBMODULE_FSM     : 5;   ///<BIT [36:32] Internal FSM State​
        uint32_t PKTMSTAT          : 3;   ///<BIT [39:37] Packet Manager Status​
        uint32_t SUBMODULE         : 3;   ///<BIT [42:40] Submodule
        uint32_t RSVD_43_55        :13;   ///<BIT [55:43] reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmReCmdParityError_t;
COMPILE_ASSERT(sizeof(NvmeDatmReCmdParityError_t) == (8), "The size of NvmeDatmReCmdParityError_t shall be 8");

/// @brief Error Code 0x83 DATM (Write Engine) - Packet Manager Interface Error
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CMD_INDEX         :16;   ///<BIT [15:00] Command Index
        uint32_t PKTMSTAT          : 3;   ///<BIT [18:16] Packet Manager Status
                                                          //1h: PKTM Data sram error​
                                                          //6h: PKTM detected PCIe AXI reporting either SLVERR or​ DECERR Error​
                                                          //All other values are Reserved.​
        uint32_t RSVD_19_31        : 13;  ///<BIT [31:19] reserved

        uint32_t RSVD_32_55        :24;   ///<BIT [55:32] reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmWePktMngrIfError_t;
COMPILE_ASSERT(sizeof(NvmeDatmWePktMngrIfError_t) == (8), "The size of NvmeDatmWePktMngrIfError_t shall be 8");

/// @brief Error Code 0x85 DATM (Write Engine) - End-to-end / Data Path Protection Errors (AES)
typedef union
{
    uint64_t all;
    struct
    {
        uint32_t CMD_INDEX           :16;   ///<BIT [15:00] Command Index
        uint32_t RSVD_16_30          :15;   ///<BIT [30:16] Reserved
        uint32_t CI                  : 1;   ///<BIT [31] Correction Information (0=Uncorrectable, 1=Correctable)
        uint32_t RSVD_32_34          : 3;   ///<BIT [34:32] reserved
        uint32_t E2E_GUARD_ERROR     : 1;   ///<BIT [35] T10 End-To-End Guard Check Error
        uint32_t E2E_LBAT_ERROR      : 1;   ///<BIT [36] T10 End-To-End Logical Block Application Tag Check Error
        uint32_t E2E_LBRT_ERROR      : 1;   ///<BIT [37] T10 End-To-End Logical Block Reference Tag Check Error
        uint32_t RSVD_38_55          :18;   ///<BIT [55:38] Reserved
        uint32_t ERROR_CODE          : 8;   ///<BIT [63:56] ErrorCode
    }b;
} NvmeDatmWeE2eDppError_t;
COMPILE_ASSERT(sizeof(NvmeDatmWeE2eDppError_t) == (8), "The size of NvmeDatmWeE2eDppError_t shall be 8");

/// @brief Error Code 0x86 DATM (Write Engine) - DPP AES Tweak Builder Request Error
typedef union
{
    uint64_t all;                       ///< All 64 bits
    struct
    {
        uint32_t CMD_INDEX         :16;   ///<BIT [15:00] Command Index
        uint32_t RSVD_16_31        :16;   ///<BIT [31:16] reserved
        uint32_t AES_ERR           : 8;   ///<BIT [39:32] AES Error
                                                          //AESErr[7] - IV memory 2-bit parity error occurred
                                                          //AESErr[6] - IV memory 1-bit parity error occurred
                                                          //AESErr[5] - Key2 memory 2-bit parity error occurred
                                                          //AESErr[4] - Key2 memory 1-bit parity error occurred
                                                          //AESErr[3] - Key1 memory 2-bit parity error occurred
                                                          //AESErr[2] - Key1 memory 1-bit parity error occurred
                                                          //AESErr[1] - Range Error occurred
                                                          //AESErr[0] - Range Error indicator (valid only when AESErr[1] is set).0 = Range not found, 1 = Range access denied
        uint32_t RSVD_40_50        :16;   ///<BIT [55:40] reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    } b;
} NvmeDatmWeDppAesTweakBuilderRequestError_t;
COMPILE_ASSERT(sizeof(NvmeDatmWeDppAesTweakBuilderRequestError_t) == (8), "The size of NvmeDatmWeDppAesTweakBuilderRequestError_t shall be 8");

/// @brief Error Code 0x87 DATM (Write Engine) - AXI Error from SoC Memory
typedef union
{
    uint64_t all;                              ///< All 64 bits
    struct
    {
        uint32_t CMD_INDEX              :16;   ///<BIT [15:00] Command Index
        uint32_t RSVD_16_17             : 2;   ///<BIT [17:16] reserved
        uint32_t DDR_DAB_MEM_ECC_ERROR  : 1;   ///<BIT [18:18] DDR dab memory ecc error
        uint32_t RSVD_19_31             :13;   ///<BIT [31:19] reserved
        uint32_t RSVD_32_55             :24;   ///<BIT [55:32] reserved
        uint32_t ERROR_CODE             : 8;   ///<BIT [63:56] ErrorCode
    } b;
} NvmeDatmWeAxiFromSocMemoryError_t;
COMPILE_ASSERT(sizeof(NvmeDatmWeAxiFromSocMemoryError_t) == (8), "The size of NvmeDatmWeAxiFromSocMemoryError_t shall be 8");

/// @brief Error Code 0x4C: DATM - Invalid Prp List Error
typedef union
{
    uint64_t all;                       ///< All 64 bits
    struct
    {
        uint32_t CMD_INDEX       : 9;   ///<BIT [08:00] Command Index
        uint32_t RSVD_09_15      : 7;   ///<BIT [15:09] reserved
        uint32_t PKTM_STAT       : 3;   ///<BIT [18:16] Packet Manager Status (4: Packet Manager Data Parity error, 6: Packet Manager PCIE Error)
        uint32_t RSVD_19_31      :13;   ///<BIT [31:19] reserved
        uint32_t RSVD_32_55      :24;   ///<BIT [55:32] reserved
        uint32_t ERROR_CODE      : 8;   ///<BIT [63:56] ErrorCode
    } b;
} NvmeDatmInvalidPrpListError_t;

/// @brief Error Code 0x8C DATM (Write Engine) - PRP entry with an invalid offset
typedef union
{
    uint64_t all;                       ///< All 64 bits
    struct
    {
        uint32_t CMD_INDEX         :12;   ///<BIT [11:00] Command Index
        uint32_t PAUSE_CLR_SETTING : 8;   ///<BIT [19:12] CSRM DWord Offset
        uint32_t RSVD_20_31        :12;   ///<BIT [31:20] Reserved
        uint32_t SGL_META_ERR_INFO : 8;   ///<BIT [39:32] SGL Meta Entry Error Code if it is an SGL command.Otherwise, reserved.
        uint32_t SGL_ENTRY_ERR_INFO: 8;   ///<BIT [47:40] SGL Entry Error Code if it is an SGL command.Otherwise, reserved.
        uint32_t RSVD_48_55        : 8;   ///<BIT [55:32] Reserved
        uint32_t ERROR_CODE        : 8;   ///<BIT [63:56] ErrorCode
    } b;
} NvmeDatmWePrpInvalidOffset_t;

/// @brief Nvme Error Message structure for Data Manager
typedef union
{
    uint64_t all;   ///< All 64 bits
    uint32_t dw[2]; ///< Access to each dwords
    struct
    {
        uint32_t VALUE              :32;                   ///<BIT [31:0]  depends on error code
        uint32_t QID                :16;                   ///<BIT [47:32] Queue ID
        uint32_t FID                : 8;                   ///<BIT [55:48] Functio ID
        uint32_t ERROR_CODE         : 8;                   ///<BIT [63:56] ErrorCode
    } b;

    NvmeDatmPrpLceSramParityError_t prpLceSramparity;      ///< 0x2A: DATM (PRP Setup Engine) - LCE SRAM Parity Error
    NvmeDatmReE2eDppError_t reE2eDpp;                      ///< 0x6C: DATM (Read Engine) - End-to-end / Data Path Protection Errors
    NvmeDatmReE2eDppAesError_t reE2eDppAes;                ///< 0x6D: DATM (Read Engine) - End-to-end / Data Path Protection Errors (AES)
    NvmeDatmReCmdParityError_t reCmdParity;                ///< 0x6E: DATM (Read Engine) - CMD SRAM Parity Error
    NvmeDatmWePktMngrIfError_t wePktMngrIf;                ///< 0x83: DATM (Write Engine) - Packet Manager Interface Error
    NvmeDatmWeE2eDppError_t weE2eDpp;                      ///< 0x85: DATM (Write Engine) - End-to-end Protection Errors
    NvmeDatmWeAxiFromSocMemoryError_t weAxiFromSocMem;     ///< 0x87: DATM (Write Engine) - AXI Error from UMC
    NvmeDatmInvalidPrpListError_t prpfInvalidPrp;          ///< 0x4c: DATM (PRP Fetcher)
    NvmeDatmWePrpInvalidOffset_t wePrpInvalidOffset;       ///< 0x8C: DATM (Write Engine) - PRP entry with an invalid offset
} NvmeDatmErrorMsg_t;
COMPILE_ASSERT(sizeof(NvmeDatmErrorMsg_t) == (8), "The size of NvmeDatmErrorMsg_t shall be 8");

///  @brief  Nvme Command Type
typedef enum
{
    cNvmeExtraSmallCommand = 0,         //< Command Data <4KB
    cNvmeSmallCommand = 1,              //< 4k<Command Data<8KB
    cNvmeLargeCommand = 2,              //< Command Data > 8KB
    cNvmeCommandTypeNum
} NvmeCommandType_t;

///  @brief  Nvme Command Type
typedef enum
{
    cNvmeAddrByteMode = 0,              ///< Byte mode
    cNvmeAddrDwordMode,                 ///< DW mode
    cNvmeAddrModeInvalid                ///< Invalid
} NvmeAddressMode_t;

///  @brief  Nvme Ssd Entry Size
typedef enum
{
    cNvmeSsdEntry3Dw = 0,               ///< 3 Dword mode. One subsegment entry employs 3 Dwords
    cNvmeSsdEntry4Dw = 1,               ///< 4 Dword mode. One subsegment entry employs 4 Dwords
    cNvmeSsdEntryInvalid                ///< Invalid
} NvmeSsdEntrySize_t;

///  @brief  HWLL Data destination mode
typedef enum
{
    cNvmeHwllDataDestIds = 0,              ///< IDS
    cNvmeHwllDataDestDdr,                  ///< DDR
    cNvmeHwllDataDestInvalid               ///< Invalid
} NvmeHwllDataDestMode_t;

///  @brief  TD64 bitmap mode
typedef enum
{
    cNvmeTd64BmpFwMode = 0,             ///< FW mode
    cNvmeTd64BmpHwMode,                 ///< HW mode
} NvmeTd64BmpMode_t;

///  @brief  Large Command mode
typedef enum
{
    cLcPrpInSramMode = 0,               ///< PRP in SRAM
    cLcPrpInDdrMode = 1                 ///< PRP in DDR
} NvmeLcMode_t;

///  @brief  Bcrc Seed mode
typedef enum
{
    cNvmeBcrcSeedZero            = 0,        ///< Data with BCRC, BCRC seed is 0x00000000(Default no seed)
    cNvmeBcrcSeedFromLba         = 1,        ///< Data with BCRC, BCRC seed from LBA[31~0]
    cNvmeBcrcSeedFromInvertedLba = 2,        ///< Data with BCRC, BCRC seed from inverted LBA[31~0]
    cNvmeBcrcSeedAllOne          = 3         ///< Data with BCRC, BCRC seed is 0xFFFFFFFF
} NvmeBcrcSeedMode_t;


///
#if _CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN
extern uint32_t adminCmdCiabm;
#endif
//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

/**
 *  @brief Enable/Disable DTD FIFO
 *
 *  @param[in]  enable      true: enable DTD FIFO; false: disable DTD FIFO
 *                          By setting this bit, RE/WE can set DTDBM only when DTD FIFO is not almost full. And once DTDMBM is set, RE/WE will push current command index to DTD FIFO
 *  @param[in]  rdEnable    true: enable IO read DTD FIFO; false: disable IO read DTD FIFO. This bit will be valid when DTD_FIFO_EN is set to 1
 *  @param[in]  wrEnable    true: enable IO write DTD FIFO; false: disable IO write DTD FIFO. This bit will be valid when DTD_FIFO_EN is set to 1
 */
void HalNvme_DatmEnableDtdFifo(bool enable, bool rdEnable, bool wrEnable);

/**
 *  @brief Enable/Disable read engine to switch the port ID on the dual port
 *
 *  @param[in]  enable       true: Enable read engine to switch the port ID on the dual port
 *                          false: Disable read engine to switch the port ID on the dual port
 */
void HalNvme_DatmEnableReadEngineDualPort(bool enable);

/**
 *  @brief Configure HWLL data destination
 *
 *  @param[in]  destSelect    cNvmeHwllDataDestIds: Primary data will be fetched by IDS RD DAB
 *                            cNvmeHwllDataDestDdr: Primary data will be fetched by DDR RD DAB
 *  @return     Error_t       cEcNoError:successful
 *                            cEcInvalidParameter:destSelect is invalid value
 */
Error_t HalNvme_DatmSetHwllDataDest(NvmeHwllDataDestMode_t dataDest);

/**
 *  @brief Configure DTAM Address mode, byte mode or Dword mode.
 *
 *  @param[in]  addrMode      cNvmeAddrByteMode: Byte mode
 *                            cNvmeAddrDwordMode: HAL will right-shift 2bits for HW usage,
 *                                                HW will left-shift 2bits when fetch the address
 *  @return     Error_t       cEcNoError:successful
 *                            cEcInvalidParameter:addrMode is invalid value
 */
Error_t HalNvme_DatmSetAddressMode(SsdAddressMode_t addrMode);

/**
 *  @brief Set Admin command Command index available bitmap
 *
 *  When a admin command is fetch, should use this function to occupy a admin
 *  command available bitmap.
 *
 *  @param[in]  adminCmdIndex  Admin commnad Index
 *  @return     Error_t        cEcNoError:successful
 *                             cEcOutOfRange:adminCmdIndex is out of range.
 */
Error_t HalNvme_DatmSetAdminCommandCiabm(uint16_t adminCmdIndex);

/**
 *  @brief Clear Admin command Command index available bitmap
 *
 *  When a admin command is complete or not use, use this function to clear admin
 *  command available bitmap
 *
 *  @param[in]  adminCmdIndex  Admin commnad Index
 *  @return     Error_t        cEcNoError:successful
 *                             cEcOutOfRange:adminCmdIndex is out of range.
 */
Error_t HalNvme_DatmClrAdminCommandCiabm(uint16_t adminCmdIndex);

/**
 *  @brief Get a available command index for an admin command FIFO.\n
 *
 *  There are 8 HW_ACMD entries in HW_CMD_SRAM.\n
 *  It will pick up any available one within 8 slots.\n
 *  It searchs an available one from LSB to MSB based on a gcStartAcmdIndex.\n
 *
 *  @return     uint16_t        0 to 7 is valid
 *                              0xFFFF is invalid
 */
uint16_t HalNvme_DatmGetAvailableAdminCommandIndex(void);

/**
 *  @brief Activate Admin Command data transfer
 *
 *  When Hardware admin command is prepared, use this function to activate this
 *  admin command data transfer
 *
 *  @param[in]  adminCmdIndex  Admin commnad Index
 *  @return     Error_t        cEcNoError:successful
 *                             cEcOutOfRange:adminCmdIndex is out of range.
 */
Error_t HalNvme_DatmActivateAdminCommand(uint16_t adminCmdIndex);

/**
 *  @brief Release resource associated with Admin Command index
 *
 *  When data transfer is done, use this command to deactivate data transfer
 *
 *  @param[in]  adminCmdIndex  Admin commnad Index to release
 *  @return     Error_t        cEcNoError:successful
 *                             cEcOutOfRange:adminCmdIndex is out of range.
 */
Error_t HalNvme_DatmReleaseAdminCommand(uint16_t adminCmdIndex);

/**
 *  @brief Clear Admin command data transfer done Bitmap
 *
 *  When admin command data transfer done, ATDBM will be set,use this command to
 *  clear ATDBM when firmware has handled admin command data transfer done.
 *
 *  @param[in]  adminCmdIndex    index of the admin command to be cleared
 *  @return     Error_t          cEcNoError:successful
 *                               cEcOutOfRange:adminCmdIndex is out of range.
 */
Error_t HalNvme_DatmClearAdminTransferDoneBitmap(uint16_t adminCmdIndex);

/**
 *  @brief Get transfer done bitmap for an admin command
 *
 *  When firmware want to get the  data transfer done admin command index,
 *  use this function to get admin command index
 *
 *  @return     uint16_t  admin command data transfer done command Index
 */
uint16_t HalNvme_DatmGetAdminTransferDoneCommand(void);

/**
 *  @brief Gets the current segment transfer pointer
 *  NOTE: If the transfer of the segment is not yet started, the data of the previous transfer of the segment is returned.
 *  When using streaming mode, if firmware want to check the current streaming segment config parameters, use this
 *  function to get which ssd index and sector offset value
 *
 *  @param[in]   segment          Segment number (flowCtrl)
 *  @param[out]  pSsdIndex        Current SSD index of the transfer pointer
 *  @param[out]  pSsdOffset       The Sector Offset pointer  . The data transfer starts at the location described
 *                                by the first SSD entry of the link list plus this sector offset.
 *                                This field is only valid when RM/WM and SSD Jump(JU) are set
 *  @return      Error_t          cEcNoError:successful
 *                                cEcInvalidParameter:pSsdIndex is NULL or pSsdOffset is is NULL
 */
Error_t HalNvme_DatmGetCurrentSegmentPointer(uint8_t segment, uint32_t* pSsdIndex, uint32_t* pSsdOffset);

/**
 *  @brief Count up command count and Data Unit Read register,
 *         this function is for W/A SSDD9704 need to check if this function
 *         is needed in the future.
 *
 *  @param[in]  transferSize     transfer data size (byte)
 */
void HalNvme_DatmDataUnitReadCountUp(uint32_t transferSize);

/**
 *  @brief Modify the remaining data block count that data manager need to transfer
 *
 *  In VSC command , if user want to change the data manager transfer number of
 *  blocks according to user itself, use this command to change it.
 *
 *  @param[in]  ioCmdIndex       io command index
 *  @param[in]  nlb              The number of block count need to update in the remaining data block field
 *  @param[in]  cmdType          command type
 *  @return     Error_t          cEcNoError:successful
 *                               cEcOutOfRange:ioCmdIndex is out of range.
 *                               cEcInvalidParameter:cmdType is invalid
 */
Error_t HalNvme_DatmSetupTransferBlocks(uint16_t ioCmdIndex, uint32_t nlb, NvmeCommandType_t cmdType);

/**
 *  @brief Set Backend Write Done with the Command index
 *
 *  In write command flow, if HW_IO_CMD WC(Write Cache enable) field is 0h,the
 *  Status Manager does not post the CQ entry to the host until the Backend Write Done
 *  bit is set. If WC is 1h, the Status Manager posts the CQ entry to the host as soon
 *  as the data transfer is completed by the Data Manager (see DTDBM).
 *
 *  @param[in]  ioCmdIndex       Io command index
 *  @return     Error_t          cEcNoError:successful
 *                               cEcOutOfRange:ioCmdIndex is out of range.
 */
Error_t HalNvme_DatmSetBackendWriteDone(uint16_t ioCmdIndex);

/**
 *  @brief Set TD64 bitmap mode.
 *
 *  @param[in]  abort  True:Abort  False:Stop Abort
 */
void HalNvme_DatmSetTd64BmpMode(NvmeTd64BmpMode_t mode);

/**
 *  @brief Get LBA format index for the specified command.
 *
 *  Firmware could use this function to get command lba format,
 *  lba format may pass to FTL or other layer to execute their own service.
 *
 *  @param[in]  ioCmdIndex      Io command Index
 *  @return     uint8_t         (0-15)LBA format index
 *                              0xFF:ioCmdIndex is out of range.
 */
uint8_t HalNvme_DatmGetLbaf(uint16_t ioCmdIndex);

/**
 *  @brief Set Sub-segment Descriptor table
 *
 *  In the init phase, call athis function to setup data manager ssd fetcher.After configuration,
 *  the data manager will know the number of read/write cmd Ssd. And the base buffer address for
 *  read and write data. Also, the Max block count of One Ssd is known.
 *
 *  @param[in] numberOfReadSsd              the number of Read cmd Sub-segment Descriptor
 *  @param[in] numberOfWriteSsd             the number of Write cmd Sub-segment Descriptor
 *  @param[in] ssdReadCmdBaseAddr           Sub-segment Descriptor read  cmd base address
 *  @param[in] ssdWriteCmdBaseAddr          Sub-segment Descriptor write  cmd base address
 *  @param[in] subSegBlockCount             Max block count of One sub-segment Descriptor,
 *                                          block size is determined by Lba data size
 *  @return    Error_t                      cEcNoError:successful
 *                                          cEcInvalidParameter:ssdReadCmdBaseAddr is invalid or ssdWriteCmdBaseAddr is invalid
 */
Error_t HalNvme_DatmSetHostSsdTable(uint32_t numberOfReadSsd, uint32_t numberOfWriteSsd, uint32_t ssdReadCmdBaseAddr, uint32_t ssdWriteCmdBaseAddr, uint32_t subSegBlockCount, uint32_t ssdDwMode);

/**
 *  @brief Set NVMe Host LBA format
 *
 *  When init LBA format, setting LBA format value according to DatmLbaFormat_t
 *  then pass lba format value to this function to config Data manager LBA format
 *
 *  @param[in]  LbafIndex     LBA format index
 *  @param[in]  lbaFmt        lba format structure value
 *  @return     Error_t       cEcNoError:successful
 *                            cEcInvalidParameter:lbafIndex is invalid
 */
Error_t HalNvme_DatmSetHlbaFormat(uint32_t lbafIndex, DatmLbaFormat_t lbaFmt);

/**
 *  @brief Get NVMe Host LBA format structure value
 *
 *  @param[in]  index              LBA format index
 *  @return     DatmLbaFormat_t    LBA format
 *                                 0xFFFFFFFF:lbafIndex maybe invalid, Fw need to check lbafIndex.
 */
DatmLbaFormat_t HalNvme_DatmGetHlbaFormat(uint32_t lbafIndex);

/**
 *  @brief Set NVMe Host Extended LBA format
 *
 *  When init Extended LBA format, setting Extended LBA format value according to LbaFormatExt_t
 *  then pass the Extended LBA format value to this function to config Data manager Extended LBA format
 *
 *  @param[in]  LbafIndex     LBA format index
 *  @param[in]  lbaFmtExt     Extended LBA format structure value
 *  @return     Error_t       cEcNoError:successful
 *                            cEcInvalidParameter:lbafIndex is invalid
 */
Error_t HalNvme_DatmSetExtendedLbaFormat(uint32_t lbafIndex, DatmLbaFormatExt_t lbaFmtExt);

/**
 *  @brief Get Data manager error count when data manager error occur.
 *
 *  @return     uint32_t           data manager error count
 */
uint32_t HalNvme_DatmGetDataManagerErrorCount(void);

/**
 *  @brief Get data manager error info when error occur
 *
 *  @param[out] nvmeDatmErrorMsg nvme data manager error messgae read from register
 *  @return     Error_t          cEcNoError:successful
 *                               cEcInvalidParameter:nvmeDatmErrorMsg is invalid
 */
Error_t HalNvme_DatmGetErrorInfoDword(NvmeDatmErrorMsg_t* nvmeDatmErrorMsg);

/**
 *  @brief Set Data path protection Data stored in separate mode
 *
 *  When DPP feature is enabled, DPP(HLBA or MPECC or both) data will be used
 *  to protect user data.After set this function, DPP data will be stored in a
 *  independent buffer away from user data.This function should be set before command
 *  is acivated when DPP separate mode is enabled
 *
 *  @param[in] dppSepOffset      protection data Separate offset
 *  @param[in] nsMaxStepSize     protection data max size of all Supported namespace
 *  @param[in] scaleFactor       protection data factor
 *  @return    Error_t           cEcNoError:successful
 *                               cEcInvalidParameter:nsMaxStepSize is invalid or scaleFactor is invalid
 */
Error_t HalNvme_DatmSetDppSeparateMode(uint32_t dppSepOffset, uint8_t nsMaxStepSize, uint8_t scaleFactor);

/**
 *  @brief Init Command and data counter register value
 *         This function could be used when data manager init.
**/
void HalNvme_DatmInitCommandAndDataCounter(void);

/**
 *  @brief Set Data path protection feature interrupt mask value
 *
 *  This function is used when user does not want to care about some specific DPP error
 *  e.g.:In the OS Read MBR partition phase, may need this function to mask its interrupt
 *  first, other wise the host read command may not successfully complete
 *
 *  @param[in] dppIntrMask      Data path protection feature interrupt mask value
 */
void HalNvme_DatmSetDppIntrMask(DatmDppErrIntrMsk_t dppIntrMask);

/**
 *  @brief Abort Data manager AXI Pending.
 *
 *  When Reset NVMe data manager hardware, need to call this function to abort
 *  its internal interface
 *
 *  @param[in] abort  True:Abort  False:Stop Abort
 */
void HalNvme_DatmAbortAxiPending(bool abort);

/**
 *  @brief Get Abort Data manager AXI Pending Status
 *
 *  Use this function to check if the abort operation is done after HalNvme_DatmAbortAxiPending
 *  is called.
 *
 *  @return    DatmAxiAbtStatus_t  AXI Abort Status
 */
DatmAxiAbtStatus_t HalNvme_DatmGetAxiAbortStatus(void);

/**
 * @brief Return the read command count from register
 *
 * @return     uint32_t  Data Manager Read Command Count
 */
uint32_t HalNvme_DatmGetHostRdCmdCnt(void);

/**
 *  @brief Return the read data count from register
 *
 *  @return     uint32_t  Data Manager Read Data Count
 */
uint32_t HalNvme_DatmGetHostRdDataCnt(void);

/**
 *  @brief Return the write command count from register
 *
 *  @return     uint32_t  Data Manager Write Command Count
 */
uint32_t HalNvme_DatmGetHostWrCmdCnt(void);

/**
 *  @brief Return the write data count from register
 *
 *  @return     uint32_t  Data Manager Write Data Count
 */
uint32_t HalNvme_DatmGetHostWrDataCnt(void);

/**
 *  @brief Gets the Data Size from a Lba format
 *
 *  @param[in]  lbafIndex    lba format index
 *  @return     uint32_t     lba data size in bytes
 *                           0xFFFFFFFF:lbafIndex is invalid
 */
uint32_t HalNvme_DatmGetDataSizeFromLbaf(uint32_t lbafIndex);

/**
 *  @brief Check if Prp 1 is fetched after command has been activated
 *
 *  Before set ABBM to abort command,if command is a small command or large command,
 *  firmware must check if prp1 is fetched.
 *
 *  @param[in]  ioCmdIndex  IO command index
 *  @return     bool        True: prp 1 fetched
 *                          False: prp 1 not fetched or ioCmdIndex is out of range.
 */
bool HalNvme_DatmIsPrp1Fetched(uint16_t ioCmdIndex);

/**
 *  @brief Check if Prp 2 is fetched after command has been activated
 *
 *  Before set ABBM to abort command,if command is large command,
 *  firmware must check if prp2 is fetched.
 *
 *  @param[in]  ioCmdIndex  IO command index
 *  @return     bool        True: prp 2 fetched
 *                          False: prp 2 not fetched or ioCmdIndex is out of range.
 */
bool HalNvme_DatmIsPrp2Fetched(uint16_t ioCmdIndex);

/**
 *  @brief Get Data Manager Admin Command Activation Bitmap
 *
 *  @return     uint8_t     Admin cmd ACBM
 */
uint8_t HalNvme_DatmGetAcbm(void);

/**
 *  @brief Get Data Manager Admin Command Transfer Done Bitmap
 *
 *  @return     uint8_t     Admin cmd ATDBM
 */
uint8_t HalNvme_DatmGetAtdbm(void);

/**
 *  @brief Ignore internal SRAM parity error, once the inject error occur, inject bit field automatically clears itself
 *
 *  This function is temporarily used to inject error in debug use.
 *
 *  @param[in]  setting   inject or ignore error setting
 */
void HalNvme_DatmInjectOrIgnoreParityError(DatmInjectOrIgnoreSramParityError_t setting);

/**
 *  @brief Gets the SSD table configuration for read commands - debug purpose
 *
 *  @param[OUT]  pSsdTable   Read CMD SSD table address
 *  @return      uint32_t    Read CMD SSD count
 */
uint32_t HalNvme_DatmGetReadSsdTableInfo(NvmeSsd_t* pSsdTable);

/**
 *  @brief Gets the SSD table configuration for write commands - debug purpose
 *
 *  @param[OUT]  pSsdTable  Write CMD SSD table address
 *  @return      uint32_t   Write CMD SSD count
 */
uint32_t HalNvme_DatmGetWriteSsdTableInfo(NvmeSsd_t* pSsdTable);

/**
 *  @brief Enables or disables FCT to activate Nvme command.
 *
 *  @param[in]  enable   Enables or disables FCT to activate Nvme command.
 */
void HalNvme_EnableFctActNvme(bool enable);

/**
 *  @brief clear DATM pause setting
 *
 *  @param[in]  pauseClearSetting         the value of pauseClearSetting from NVMe Error code 0x8C FIFO's DW0
 */
void HalNvme_ClrPauseSetting(uint8_t pauseClearSetting);

//-----------------------------------------------------------------------------
/**
    @brief  Set large command configuration

    @param[in]
                lcCmdAuThreshold: The threshold for the number of AUs that determine if a command is to be considered a Large Command.
                maxLcPrpNum:    The maximum number of PRPs that can be stored in a single Large Command slot
                maxLcCmdNum:    The maximum number of Large Commands.

    @return    cEcNoError:     success
               cEcOutOfRange:  Input parameter value is invalid
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_DatmConfigureLc(uint16_t maxLcPrpNum, uint8_t lcCmdAuThreshold, uint8_t maxLcCmdNum);

//-----------------------------------------------------------------------------
/**
    @brief  Set base address for prp entries

    @param[in]  addr :  base address in bytes

    @return  None
**/
//-----------------------------------------------------------------------------
void HalNvme_DatmSetLcPrpBaseAddr(uintptr_t addr);

//-----------------------------------------------------------------------------
/**
    @brief  Set base address for prp entries

    @param[in]  enable :   enable/disable large command mode

    @return  None
**/
//-----------------------------------------------------------------------------
void HalNvme_DatmLcEnable(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief  Set datm aes enable/disable for lbafnumber

    @param[in]  enable :   enable/disable large command mode

    @return  None
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_DatmAesEnable(uint32_t lbafNumber, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief  Set datm sgl parameters

    @param[in]  sglMemAddr:     external memory address for sgl
                sglMetaMemAddr: external memory address for sgl meta
                maxHmaNum:      Maximum number of HMAs that can be stored in external memory
                maxMetaHmaNum:  Maximum number of HMAs for meta sgl that can be stored in external memory
                hmaOffset:      HMA offset in SoC memory.
                metaHmaOffset:  Meta HMA offset in SoC memory.
    @return  Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_DatmSglCfgMemory( uint32_t sglMemAddr,
                                  uint32_t sglMetaMemAddr,
                                  uint16_t maxHmaNum,
                                  uint16_t maxMetaHmaNum,
                                  uint16_t hmaOffset,
                                  uint16_t metaHmaOffset);

/**
 *  @brief Get Data Manager Normal PRP count
 *
 *  @param[in]  None
 *  @return     uint32_t     Normal PRP Count
 */
uint32_t HalNvme_DatmGetNormalPrpCount(void);

/**
 *  @brief Get Data Manager Urgent PRP count
 *
 *  @param[in]  None
 *  @return     uint32_t     Urgent PRP Count
 */
uint32_t HalNvme_DatmGetUrgentPrpCount(void);


//-----------------------------------------------------------------------------
/**
  @brief inject ecc error to datm

  @param[in]  type        memory type for injecting ecc error
  @param[in]  enable      enable or disable inject ecc error
                          TRUE: enable
                          FALSE: disable

  @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t HalNvme_DatmInjectError(DatmInjectDabBufEccError_t type,bool enable);

#ifdef __cplusplus
}
#endif
