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
/***********************************************************************************
*
* @file HalEcu.h
*
* <Pure HAL API definition for ECU(Error Correction Unit) HW control>
*
***********************************************************************************/

#pragma once
#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "HalFctDump.h"
#include "RegEcu.h"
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
#define ECU_AUFMT_SIZE_DW                             10              ///< The ECU AU format size, unit is DWORD
#define ECU_AUFMT_CW_SIZE_OFFSET                      5               ///< The ECU AU format codeword offset
#define MAX_AUFMT_NUM                                 0x20            ///< Max index number of ECU AU format
#define MAX_CW_NUM_PER_AU                             0x2             ///< Max CW number per AU
#define ECU_RAID_INTERNAL_BUF_SIZE                    (576 * KBYTE)   ///< ECU internal RAID buffer size
#define ECU_MAX_SLOT_NUM_IN_LUT                       256             ///< ECU support max slot entry count
#define ECU_MAX_RAID_ID                               2047            ///< ECU support max up to 2047 RAID ID
#define ECU_MIN_INT_RAID_SLOT_NUM                     16              ///< The firmware must keep minimum 16 internal RAID Buffer Slot at all time
#define ECU_MAX_DEEP_RETRY_LLR_LUT_ENTRY_NUM          64              ///< ECU support max up to 64 Deep retry LLR LUT entry
#define ECU_DEEP_RETRY_EXTERNAL_MEM_ENTRY_CNT         0x8             ///< Deep retry external memoy entry count
#define ECU_DEEP_RETRY_CW_COUNT_PER_CWM_ENTRY         0x3             ///< The codeword count of each deep retry codeword memory entry
#define ECU_DEEP_RETRY_CW_COUNT_PER_BIM_ENTRY         0x8             ///< The codeword count of each deep retry BIN index memory entry
#define ECU_DEEP_RETRY_MEMORY_SIZE_ALIGN              0x20            ///< The deep retry memory align size

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
/// @brief Ecu Dump Type
typedef enum
{
    cEcuDumpReg             = BIT(0),                    ///< Ecu Dump Reg
    cEcuDumpBusMonitor      = BIT(1)                     ///< Ecu Dump Bus Monitor
} EcuDumpType_t;

/// LDPC Scheduler Codes for ROM download
typedef enum
{
    cEcuRomSelA10 = 0,                        ///< ROM mode select A10 code to download
    cEcuRomSelEnd
} EcuRomCodeSel_t;

/// Scrambler Seed Mapping Selection mode
typedef enum
{
    cEcuScrSeedSelRomLut = 0,                 ///< Select ROM LUT
    cEcuScrSeedSelRamLut,                     ///< Select RAM LUT
    cEcuScrSeedSelEnd
} EcuScrSeedLutMode_t;

/// Scrambler Seed Lookup Table
typedef enum
{
    cEcuScrSramLut0 = 0,                     ///< Select SRAM LUT0 to access
    cEcuScrSramLut1,                         ///< Select SRAM LUT1 to access
    cEcuScrSramLut2,                         ///< Select SRAM LUT2 to access
    cEcuScrSramLutEnd
} EcuScrSramLutSel_t;

/// RDEC Retry Q Scale
typedef enum
{
    cEcuRdecDeepRetryQScalB = 0,              ///< Specify deep retry Q scal B
    cEcuRdecDeepRetryQScalA,                  ///< Specify deep retry Q scal A
    cEcuRdecFastRetryQScalB,                  ///< Specify fast retry Q scal B
    cEcuRdecFastRetryQScalA,                  ///< Specify fast retry Q scal A
    cEcuRdecEnd
}EcuRetryQScal_t;

/// @brief LDPC Encoder/Decoder selected
typedef enum
{
    cEcuLdpcSelEncoder = 0,                    ///< Selected the encoder
    cEcuLdpcSelDecoder,                        ///< Selected the decoder
    cEcuLdpcSelEnd
}EcuLdpcSelType_t;

/// @brief Deep Retry mode
typedef enum
{
    cEcuDeepRetryLegacyMode = 0,              ///< Deep retry using legacy mode
    cEcuDeepRetryDirectMode,                  ///< Deep retry using direct mode
    cEcuDeepRetryEnd
} EcuDeepRetryMode_t;

/// @brief ECU Host LBA Handling Mode
typedef enum
{
    cEcuHlbaDropNone = 0,                      ///< Insert or drop nothing host lba
    cEcuHlbaDropAll,                           ///< Insert or drop all host lba
    cEcuHlbaDropFirst = 3,                     ///< Only insert or drop the first host lba
    cEcuHlbaDropEnd
} EcuHlbaHandleMode_t;

/// @brief Host LBA Location
typedef enum
{
    cEcuHlbaAtEnd = 0,                          ///< Host lba at the end of the host user data
    cEcuHlbaAtBegin,                            ///< Host lba at the begin of the host user data
    cEcuHlbaEnd
} EcuHlbaLocate_t;

/// @brief MPECC Enable or Disable
typedef enum
{
    cEcuDisAllMpecc = 0,                        ///< Disable mpecc of the host data and system data
    cEcuEnHostDataMpecc,                        ///< Only enable mpecc of the host data
    cEcuEnSysDataMpecc,                         ///< Only enable mpecc of the system data
    cEcuEnAllMpecc,                             ///< Enable mpecc both the system data and host data
    cEcuMpeccEnd
} EcuMpeccCfg_t;

/// @brief ECU AUX data size
typedef enum
{
    cEcuAuxNone = 0,                            ///< There is no AUX data
    cEcuAuxSize4B = 4,                          ///< AUX data size is 4 bytes
    cEcuAuxSize8B = 8,                          ///< AUX data size is 8 bytes
    cEcuAuxSize12B = 12,                        ///< AUX data size is 12 bytes
    cEcuAuxSizeEnd
} EcuAuxDataSize_t;

/// @brief Error Correction Code Select
typedef enum
{
    cEcuLdpcCodeSel0 = 0,                       ///< Select ldpc code memory 0
    cEcuLdpcCodeSel1,                           ///< Select ldpc code memory 1
    cEcuLdpcCodeSel2,                           ///< Select ldpc code memory 2
    cEcuLdpcCodeSel3,                           ///< Select ldpc code memory 3
    cEcuLdpcCodeSelEnd
} EcuLdpcCodeSel_t;

/// @brief Error Error Correction Disable or Enable
typedef enum
{
    cEcuEnEncDec = 0,                          ///< Enable LDPC encoder and decoder
    cEcuDisEncDec,                             ///< Disable LDPC encoder and decoder
    cEcuEnd
} EcuEncDecCfg_t;

/// @brief Media CRC Disable or Enable
typedef enum
{
    cEcuMediaCrcDisAll = 0,                     ///< Disable media crc of the user data and meta data
    cEcuMediaCrcEnUserData,                     ///< Only enable media crc of the user data
    cEcuMediaCrcEnMetaData,                     ///< Only enable media crc of the meta data
    cEcuMediaCrcEnAll,                          ///< Enable media crc of the user data and meta data
    cEcuMediaCrcEnd
} EcuMediaCrcCfg_t;

/// @brief Media CRC Size
typedef enum
{
    cEcuMediaCrcSize4B = 0,                     ///< Media crc size is 4 bytes
    cEcuMediaCrcSize6B,                         ///< Media crc size is 6 bytes
    cEcuMediaCrcSizeEnd
} EcuMediaCrcSize_t;

/// @brief Fit to Au
typedef enum
{
    cEcuDisFitToAu = 0,                        ///< Disable Fit to Au
    cEcuEnFitToAu,                             ///< Enable Fit to Au
    cEcuFitToAuEnd,
} EcuFitToAuCfg_t;

/// @brief Fit to Page
typedef enum
{
    cEcuDisFitToPage = 0,                     ///< Disalbe Fit to Page
    cEcuEnFitToPage,                          ///< Enable Fit to Page
    cEcuFitToPageEnd,
} EcuFitToPageCfg_t;

/// @brief Host lba size
typedef enum
{
    cEcuHlbaSize0B = 0,                         ///< Host lba size is 0 byetes
    cEcuHlbaSize4B = 1,                         ///< Host lba size is 4 byetes
    cEcuHlbaSize8B = 2,                         ///< Host lba size is 8 byetes
    cEcuHlbaSizeEnd
} EcuHlbaSize_t;

/// @brief Scrambler Seed Source Select
typedef enum
{
    cEcuScramblerSeedSrc0 = 0,                  ///< Seed value is zero
    cEcuScramblerSeedSrc1,                      ///< Seed value is register value
    cEcuScramblerSeedSrc2,                      ///< PBA
    cEcuScramblerSeedSrc3,                      ///< PBA ^ MASK
    cEcuScramblerSeedSrc4,                      ///< PBA ^ ~MASK
    cEcuScramblerSeedSrc5,                      ///< The first 4 bytes of AUX or META
    cEcuScramblerSeedSrcEnd
} EcuScrSeedSrc_t;

/// @brief Scrambler Post Process Mode
typedef enum
{
    cEcuScramblerPostByPass = 0,                ///< Bypass the srcambler post process
    cEcuScramblerPostInclLut,                   ///< Scrambler post process only inlcude the LUT table
    cEcuScramblerPostInclLutPeCnt,              ///< Scrambler post process include the LUT table and NAND program erase count
    cEcuSrcamblerPostEnd
} EcuScrSeedPostMode_t;

/// @brief Scrambler Enable or Disable
typedef enum
{
    cEcuDisScrambler = 0,                       ///< Disable scrambler
    cEcuEnScrambler,                            ///< Enable scrambler
    cEcuScramblerEnd
} EcuScramblerCfg_t;

/// @brief Media Crc Invert Enable or Disable
typedef enum
{
    cEcuEnMediaCrcInv = 0,                     ///< Enable media crc invert
    cEcuDisMediaCrcInv,                        ///< Disable media crc invert
    cEcuMediaCrcInvEnd
} EcuMediaCrcInvCfg_t;

/// @brief Effective Au Invert Enable or Disable
typedef enum
{
    cEcuEnEffAuInv = 0,                        ///< Enable effective au invert
    cEcuDisEffAuInv,                           ///< Disable effective au invert
    cEcuEffAuInvEnd
} EcuEffAuInvCfg_t;

/// @brief Accumulation Counter Select
typedef enum
{
    cEcuAccumCntSel0 = 0,                      ///< Select accumulation counter 0
    cEcuAccumCntSel1,                          ///< Select accumulation counter 1
    cEcuAccumCntSel2,                          ///< Select accumulation counter 2
    cEcuAccumCntSel3,                          ///< Select accumulation counter 3
    cEcuAccumCntSelEnd
} EcuAccumCntSel_t;

/// @brief Accumulation Counter Enable or Disable
typedef enum
{
    cEcuDisAccumCnt = 0,                       ///< Disable accumlation counter
    cEcuEnAccumCnt,                            ///< Enable accumlation counter
    cEcuAccumCntEnd
} EcuAccumCntCfg_t;

/// @brief MPECC Check configure
typedef enum
{
    cEcuMpeccChkNone = 0,                      ///< Don't check the mpecc of host data and system data
    cEcuMpeccChkHostData,                      ///< Only check the mpecc of host data
    cEcuMpeccChkSysData,                       ///< Only check the mpecc of system data
    cEcuMpeccChkAll,                           ///< Only check the mpecc of host data and system data
    cEcuMpeccChkEnd
} EcuMpeccChkCfg_t;

/// @brief MPECC Separate mode
typedef enum
{
    cEcuDisMpeccSepMode = 0,                   ///< Disable mpecc and host lba separate mode
    cEcuEnMpeccSepMode,                        ///< Enable mpecc and host lba separate mode
    cEcuMpeccSepModeEnd
} EcuMpeccSepMode_t;

/// @brief Default Decoder Select
typedef enum
{
    cEcuDecSelIdec = 0,                        ///< Select the in-line decoder as the defaut decoder
    cEcuDecSelRetry,                           ///< Select the retry decoder as the defaut decoder
    cEcuDecSelEnd
} EcuDecSel_t;

/// @brief Auto Send The Codeword to Fast Retry
typedef enum
{
    cEcuAutoSendToNone = 0,                    ///< Don't send the codeword to any fast retry
    cEcuAutoSendTo1BitFastRetry,               ///< Auto send the codeword to 1 bit fast retry
    cEcuAutoSendTo2BitFastRetry,               ///< Auto send the codeword to 2 bit fast retry
    cEcuAutoSendToAll,                         ///< Auto send the codeword to all
    cEcuAutoSendEnd
} EcuSendDecFastRetry_t;

/// @brief Decoder Bad Codeword Abort
typedef enum
{
    cEcuBadCwAbortNone = 0,                    ///< Disable abort the bad codeword
    cEcuIdecBadCwAbort,                        ///< Only enable in-line decoder bad codeword abort
    cEcuRdecBadCwAbort,                        ///< Only enable retry decoder bade codeword abort
    cEcuBadCwAbortAll,                         ///< Enable in-line and retry decoder bad codeword abort
    cEcuBadCwAbortEnd
} EcuBadCwAbort_t;

/// @brief In-Line Decoder Force Failure
typedef enum
{
    cEcuNoCwForceFail = 0,                     ///< No codeword to force fail
    cEcuCw0ForceFail,                          ///< Select Codeword 0 to force fail
    cEcuCw1ForceFail,                          ///< Select Codeword 1 to force fail
    cEcuAllCwForceFail,                        ///< Select all Codeword to force fail
    cEcuForceFailEnd
} EcuCwForceFail_t;

/// @brief Erase Page Bit Value
typedef enum
{
    cEcuErasePageBitIs0 = 0,                   ///< The bit of the erase page is 0
    cEcuErasePageBitIs1,                       ///< The bit of the erase page is 1
    cEcuErasePageBitEnd
} EcuErasePageBitVal_t;

/// @brief ECU RAID
typedef enum
{
    cEcuRaidModeNormal = 0,                    ///< Raid normal mode
    cEcuRaidModeExtended,                      ///< Raid extended mode
    cEcuRaidModeExternal,                      ///< Raid external mode
    cEcuRaidModeEnd
} EcuRaidMode_t;

/// @brief ECU Soft Information I/F type
typedef enum
{
    cEcuSoftInfoIfType1 = 1,                  ///< Soft Info. I/F type 1
    cEcuSoftInfoIfType2,                      ///< Soft Info. I/F type 2
    cEcuSoftInfoIfTypeEnd
} EcuSoftInfoIfType_t;

/// @brief ECU Rdec Engine Num
typedef enum
{
    cEcuRdecEngineNum0 = 0,                  ///< Rdec Engine Num 0
    cEcuRdecEngineNum1,                      ///< Rdec Engine Num 1
    cEcuRdecEngineNum2 = 3,                  ///< Rdec Engine Num 2
    cEcuRdecEngineNumEnd
} EcuRdecEngineNum_t;

/// @brief ECU Iterations select
typedef enum
{
    cEcuMaxIterSet0 = 0,                     ///< The set index 0 of ECU maximum number for IDEC and RDEC
    cEcuMaxIterSet1,                         ///< The set index 1 of ECU maximum number for IDEC and RDEC
    cEcuMaxIterSet2,                         ///< The set index 2 of ECU maximum number for IDEC and RDEC
    cEcuMaxIterSet3,                         ///< The set index 3 of ECU maximum number for IDEC and RDEC
    cEcuMaxIterSetEnd
}EcuMaxIterSet_t;

/// @brief ECU retry select type
typedef enum
{
    cEcuSelIdec = 0,                           ///< Specify ECU IDEC retry mode
    cEcuSelFastRetry,                          ///< Specify ECU Fast retry mode
    cEcuSelRdec,                               ///< Specify ECU RDEC retry mode
    cEcuSelRetryEnd
}EcuRetryType_t;

/// @brief ECU retry mode
typedef enum
{
    cEcuIdec1BitRetry = 0,                    ///< Specify ECU IDEC 1 Bit retry
    cEcuRdecFastRetry = 2,                    ///< Specify ECU RDEC fast retry
    cEcuRdecDeepRetry,                        ///< Specify ECU RDEC deep retry
    cEcuRetryEnd
}EcuRetryMode_t;

/// @brief ECU Intf Ctrl Type
typedef enum
{
    cEcuIntfCtrlNone = 0,                               ///< none port abort
    cEcuIntfCtrlAxi = BIT(0),                            ///< Master Port Abort.
    cEcuIntfCtrlHwll = BIT(1),                           ///< Hardware Linked List Port Abort.
    cEcuIntfCtrlHostReadNoti = BIT(2)                    ///< Host Read Notification Port Abort.
} EcuIntfCtrlType_t;

/// @brief ECU Dpp Err inject Type
typedef enum
{
    cEcuDppErrInjectEncScr = 0,                    ///< encode scrambler DPP error.
    cEcuDppErrInjectEncMcrc,                       ///< encode MCRC DPP error.
    cEcuDppErrInjectDecScr,                        ///< decode scrambler DPP error.
    cEcuDppErrInjectEnd
} EcuDppErrInjectType_t;

/// @brief ECU AXI register index
typedef enum
{
    cEcuAxiConfigReg1 = 0,                    ///< ECU AXI Configuration 1
    cEcuAxiConfigReg2,                        ///< ECU AXI Configuration 2
    cEcuAxiConfigReg3,                        ///< ECU AXI Configuration 3
    cEcuAxiConfigReg4,                        ///< ECU AXI Configuration 4
    cEcuAxiConfigReg5,                        ///< ECU AXI Configuration 5
    cEcuAxiConfigReg6,                        ///< ECU AXI Configuration 6
    cEcuAxiConfigRegEnd
} EcuAxiConfigRegIndex_t;
/// @brief ECU AXI Error Type
typedef enum
{
    cEcuMainAxiReadErr = 0,                   ///< the main AXI read error
    cEcuRaidSwapAxiReadErr,                   ///< the RAID swap AXI read error
    cEcuMainAxiWriteErr,                      ///< the main AXI write error
    cEcuRaidSwapAxiWriteErr,                  ///< the RAID swap AXI write error
    cEcuAxiErrTypeEnd
} EcuAxiErrType_t;

/// @brief TraceType Encoder/Decoder selected
typedef enum
{
    cEcuTraceTypeEncoder = 0,                ///< Selected the encoder
    cEcuTraceTypeDecoder,                    ///< Selected the decoder
    cEcuTraceTypeEnd
}EcuTraceType_t;

/// @brief ECU Deep Retry Command Type
typedef enum
{
    cEcuDrtStartDecoding = 0x1,               ///< Start to decoding deep retry.
    cEcuDrtStartBinIndexGen = 0x2,            ///< Start to generate the bin index.
    cEcuDrtStartHistogramCollect = 0x20,      ///< Start to collect histogram.
    cEcuDrtStartEnd
} EcuDrtCmdType_t;

/// @brief ECU Deep Retry External Memory Entry Index
typedef enum
{
    cEcuDrtExtMemEntry0 = 0x0,                 ///< Specify deep retry external memory entry0
    cEcuDrtExtMemEntry1,                       ///< Specify deep retry external memory entry1
    cEcuDrtExtMemEntry2,                       ///< Specify deep retry external memory entry2
    cEcuDrtExtMemEntry3,                       ///< Specify deep retry external memory entry3
    cEcuDrtExtMemEntry4,                       ///< Specify deep retry external memory entry4
    cEcuDrtExtMemEntry5,                       ///< Specify deep retry external memory entry5
    cEcuDrtExtMemEntry6,                       ///< Specify deep retry external memory entry6
    cEcuDrtExtMemEntry7,                       ///< Specify deep retry external memory entry7
    cEcuDrtExtMemEntryEnd
} EcuDrtExtMemIdx_t;

/// @brief SEC-DED error report type
typedef enum
{
    cEcuSecDedErrReportOnlyDed = 0,          ///< only report DED error
    cEcuSecDedErrReportSecAndDed,            ///< Report both SEC and DED error
    cEcuSecDedErrReportTypeEnd
}EcuSecDedErrorReportType_t;

/// @brief SEC-DED error interrupt type
typedef enum
{
    cEcuSecDedRdecErrIntr = BIT(0),                ///< RDEC SRAM DPP error interrupt
    cEcuSecDedRaidErrIntr = BIT(1),                ///< RAID SRAM DPP error interrupt
    cEcuSecDedRomErrIntr  = BIT(2),                ///< ROM DPP error interrupt
    cEcuSecDedErrIntrTypeEnd = BIT(3)
}EcuSecDedIntrType_t;

/// @brief ECU AU Format Table
typedef union
{
    uint32_t dw[10];
    struct
    {
        //AU Format Entry-Dword 0
        struct
        {
            uint32_t L2A_RATIO                           :6;  ///< [0 : 5] Host LBA to AU Ratio
            uint32_t RSVD0_DW0                           :10; ///< [6 :15] Reserved
            uint32_t HLH                                 :2;  ///< [16:17] Host LBA Handling Mode
            uint32_t RSVD1_DW0                           :5;  ///< [18:22] Reserved
            uint32_t HLL                                 :1;  ///< [   23] Host LBA Location
            uint32_t MPE                                 :2;  ///< [24:25] MPECC Enable
            uint32_t RSVD2_DW0                           :6;  ///< [26:31] Reserved
        };

        //AU Format Entry-Dword 1
        struct
        {
            uint32_t NC                                  :1;  ///< [    0] Number of Codeword
            uint32_t RSVD0_DW1                           :7;  ///< [1 : 7] Reserved
            uint32_t ECS                                 :2;  ///< [8 : 9] Error Correction Code Select
            uint32_t RSVD1_DW1                           :5;  ///< [10:14] Reserved
            uint32_t ECD                                 :1;  ///< [   15] Error Correcion Disable
            uint32_t RSVD2_DW1                           :8;  ///< [16:23] Reserved
            uint32_t MCE                                 :2;  ///< [24:25] Media CRC Enable
            uint32_t RSVD3_DW1                           :1;  ///< [   26] Reserved
            uint32_t MCS                                 :1;  ///< [   27] Media CRC Size
            uint32_t RSVD4_DW1                           :2;  ///< [28:29] Reserved
            uint32_t FA                                  :1;  ///< [   30] Fit-to-AU
            uint32_t FP                                  :1;  ///< Reserved bit for A0, Used for A1 and need to enabled if FA is enabled
        };

        //AU Format Entry-Dword 2
        struct
        {
            uint32_t HLSS                                :2;  ///< [0 : 1] Host LBA Size Select
            uint32_t RSVD0_DW2                           :14; ///< [2 :15] Reserved
            uint32_t HOST_USER_DATA_SIZE                 :14; ///< [16:29] Hoset User Data Size
            uint32_t RSVD1_DW2                           :2;  ///< [30:31] Reserved
        };

        //AU Format Entry-Dword 3
        struct
        {
            uint32_t MEDIA_METADTA_SIZE                  :9;  ///< [0 : 8] Media Metadata Size
            uint32_t RSVD0_DW3                           :7;  ///< [9 :15] Reserved
            uint32_t MEDIA_AU_SIZE                       :14; ///< [16:29] Media AU Size
            uint32_t RSVD1_DW3                           :2;  ///< [30:31] Reserved
        };

        //AU Format Entry-Dword 4
        struct
        {
            uint32_t NAND_PHYSICAL_PAGE_SIZE             :16; ///< [0 :15] Nand physical Page Size
            uint32_t RSVD0_DW4                           :16; ///< [16:31] Reserved
        };

        //AU Format Entry-Dword 5
        struct
        {
            uint32_t CODEWORD0_SIZE                      :14; ///< [0 :13] Codeword 0 Size
            uint32_t RSVD0_DW5                           :2;  ///< [15:16] Reserved
            uint32_t CODEWORD1_SIZE                      :14; ///< [16:29] Codeword 1 Size
            uint32_t RSVD1_DW5                           :2;  ///< [30:31] Reserved
        };

        //AU Format Entry-Dword 6
        struct
        {
            uint32_t SCS_SRC_SEL                         :5;  ///< [0 : 4] Scrambler Seed Source Select
            uint32_t RSVD0_DW6                           :3;  ///< [5 : 7] Reserved
            uint32_t SCPM                                :2;  ///< [8 : 9] Scrambler Post-Process Mode
            uint32_t RSVD1_DW6                           :1;  ///< [   10] Reserved
            uint32_t SCE                                 :1;  ///< [   11] Scrambler Enable
            uint32_t RSVD2_DW6                           :1;  ///< [   15] Reserved
            uint32_t MCI                                 :1;  ///< [   13] Media CRC Invert
            uint32_t EAI                                 :1;  ///< [   14] Effective AU Invert
            uint32_t RSVD3_DW6                           :1;  ///< [   15] Reserved
            uint32_t ACS                                 :2;  ///< [16:17] Accumulation Counter Select
            uint32_t RSVD4_DW6                           :2;  ///< [18:19] Reserved
            uint32_t ACE                                 :1;  ///< [   20] Accumulation Counter Enable
            uint32_t RSVD5_DW6                           :3;  ///< [21:23] Reserved
            uint32_t MPCE                                :2;  ///< [24:25] MPECC Check Enable
            uint32_t RSVD6_DW6                           :1;  ///< [   26] Reserved
            uint32_t LMS                                 :1;  ///< [   27] Host LBA & MPECC Separate Mode
            uint32_t RSVD7_DW6                           :4;  ///< [28:31] Reserved
        };

        //AU Format Entry-Dword 7
        struct
        {
            uint32_t DS                                  :1;  ///< [    0] Decoder Select
            uint32_t RSVD0_DW7                           :3;  ///< [1 : 3] Reserved
            uint32_t DFRT                                :2;  ///< [4 : 5] Decoder Fast Retry
            uint32_t RSVD1_DW7                           :2;  ///< [6 : 7] Reserved
            uint32_t DBCA                                :2;  ///< [8 : 9] Decoder Bad Codeword Abort
            uint32_t RSVD2_DW7                           :2;  ///< [10:11] Reserved
            uint32_t DMIS                                :2;  ///< [12:13] Decoder Maximun Number of Iteration Select
            uint32_t RSVD3_DW7                           :2;  ///< [14:15] Reserved
            uint32_t IDFF_1B                             :4;  ///< [16:19] In-Line Decoder Force Failure-1-Bit Decoding
            uint32_t IDFF_2B                             :4;  ///< [20:23] In-Line Decoder Force Failure-2-Bit Decoding
            uint32_t RDFF                                :4;  ///< [24:27] Retry Decoder Force Failure
            uint32_t RSVD4_DW7                           :4;  ///< [28:31] Reserved
        };

        //AU Format Entry-Dword 8
        struct
        {
            uint32_t ERASE_PAGE_DETECTION_THR            :12; ///< [0 :11] Erase Page Detection Threshold
            uint32_t RSVD0_DW8                           :3;  ///< [12:14] Reserved
            uint32_t EBV                                 :1;  ///< [   15] Erase Page Bit Value
            uint32_t RSVD1_DW8                           :16; ///< [16:31] Reserved
        };

        //AU Format Entry-Dword 9
        struct
        {
            uint32_t ERROR_OVER_LIMIT_THR                :11; ///< [0 :10] Error Over-Limit Threshold
            uint32_t RSVD0_DW9                           :5;  ///< [11:15] Reserved
            uint32_t DBCD_OFFSET_SV                      :6;  ///< [16:21] Decoder Bad Codeword Detection Offset-S-Value
            uint32_t RSVD1_DW9                           :2;  ///< [22:23] Reserved
            uint32_t DBCD_OFFSET_SW                      :6;  ///< [24:29] Decoder Bad Codeword Detection Offset-Syndrome Weight
            uint32_t RSVD2_DW9                           :2;  ///< [30:31] Reserved
        };
    }field;
}EcuAuFmt_t;
COMPILE_ASSERT((10 * 4) == sizeof(EcuAuFmt_t), "sizeof(EcuAuFmt_t) shall be (10 * 4) bytes!");

/// @brief ECU Deep Retry Status Struct
typedef union
{
    uint32_t DW[5];
    struct
    {
        // ECU deep retry decoder status entry DW0
        union
        {
            // The data struct for status code is Asynchronous error(0x7)
            uint32_t RSVD0_DW0;                              ///< Reserved

            // The data struct for status code is Abort target(0xC) not found.
            struct
            {
                uint32_t HW_DCMD_ID                      :13; ///< [0 :12] Hardware descriptor command ID.
                uint32_t RSVD0_DW0                       :15; ///< [13:27] Reserved
                uint32_t CH_ID                           :4;  ///< [28:31] Channel ID
            } abortNotFound;

            // The data struct for status code is others
            struct
            {
                uint32_t HW_DCMD_ID                      :13; ///< [0 :12] Hardware descriptor command ID.
                uint32_t RSVD0_DW0                       :3;  ///< [13:15] Reserved
                uint32_t LUN_ID                          :4;  ///< [16:19] Lun ID
                uint32_t VOL_ID                          :4;  ///< [20:23] Volume ID
                uint32_t DEV_ID                          :4;  ///< [24:27] Device ID
                uint32_t CH_ID                           :4;  ///< [28:31] Channel ID
            } others;
        } statusIdentify;

        // ECU deep retry decoder status entry DW1
        union
        {
            // The data struct for status code is succeed(0x0) or failure(0x4)
            struct
            {
                uint32_t STATUS_CODE                     :4;  ///< [0 : 3] Status code
                uint32_t STCA                            :4;  ///< [4 : 7] Status code appendix
                uint32_t AU_EID                          :3;  ///< [8 :10] AU execution ID
                uint32_t EC                              :1;  ///< [11] Error correction configuration enable
                uint32_t RAID_OP                         :4;  ///< [12:15] RAID operation code
                uint32_t RAID_ID                         :11; ///< [16:26] RAID ID.
                uint32_t RSVD0_DW1                       :3;  ///< [27:29] Reserved
                uint32_t ASE                             :1;  ///< [30] AU decoding status enable
                uint32_t IGI                             :1;  ///< [31] Ivalid general information
            } successOrFail;

            // The data struct for status code is asynchronous error
            struct
            {
                uint32_t STATUS_CODE                     :4;  ///< [0 : 3] Status code
                uint32_t STCA                            :4;  ///< [4 : 7] Status code appendix
                uint32_t RSVD1_DW1                       :8;  ///< [8 :31] Reserved
                uint32_t RAID_ID                         :11; ///< [16:26] RAID ID
                uint32_t RSVD0_DW1                       :4;  ///< [27:31] Reserved
            } asyncError;

            // The data struct for status code is abort target not found
            struct
            {
                uint32_t STATUS_CODE                     :4;  ///< [0 : 3] Status code
                uint32_t STCA                            :4;  ///< [4 : 7] Status code appendix
                uint32_t RSVD0_DW1                       :24; ///< [8 :31] Reserved;
            } abortTargetNotFound;

            // The data struct for status code is other
            struct
            {
                uint32_t STATUS_CODE                     :4;  ///< [0 : 3] Status code
                uint32_t STCA                            :4;  ///< [4 : 7] Status code appendix
                uint32_t AU_EID                          :3;  ///< [8 :10] AU execution ID
                uint32_t EC                              :1;  ///< [11] Error correction configuration enable
                uint32_t RAID_OP                         :4;  ///< [12:15] RAID operation code
                uint32_t RAID_ID                         :11; ///< [16:26] RAID ID
                uint32_t RSVD1_DW1                       :1;  ///< [27] Reserved
                uint32_t LA                              :1;  ///< [28] Last aborted AU
                uint32_t RSVD0_DW1                       :1;  ///< [29] Reserved
                uint32_t ARD                             :1;  ///< [30] Abort request detected
                uint32_t IGI                             :1;  ///< [31] Ivalid general information
            } others;
        } generalInfo;

        // ECU deep retry decoder status entry DW2-DW4
        union
        {
            // The data struct of DW2-DQ4 for status code is success or failure.
            struct
            {
                struct
                {
                    uint8_t DRE                               :1;  ///< [0] Deep rety transfer error
                    uint8_t RSVD0_DW2                         :3;  ///< [1:3] Reserved
                    uint8_t DPE                               :2;  ///< [4:5] Data path error detected flag
                    uint8_t OLI                               :1;  ///< [6] Over-limit indicator
                    uint8_t EP                                :1;  ///< [7] Erase page flag
                    uint8_t IDEC_INVOL_CW0                    :1;  ///< [8] In-line involved flag for CW0
                    uint8_t IDEC_RESULT_CW0                   :1;  ///< [9] In-line decoder for CW0
                    uint8_t IDEC_ABORT_CW0                    :1;  ///< [10] In-line decoder abort flag for CW0
                    uint8_t RSVD1_DW2                         :1;  ///< [11] Reserved
                    uint8_t RETRY_DEC_INVOL_CW0               :1;  ///< [12] Retry decoder involved flag for CW0
                    uint8_t RETRY_DEC_RESULT_CW0              :1;  ///< [13] Retry decoder result for CW0
                    uint8_t RETRY_DEC_ABORT_CW0               :1;  ///< [14] Retry decoder abort flag for CW0
                    uint8_t RSVD2_DW2                         :1;  ///< [15] Reserved
                    uint8_t IDEC_INVOL_CW1                    :1;  ///< [16] In-line involved flag for CW1
                    uint8_t IDEC_RESULT_CW1                   :1;  ///< [17] In-line decoder for CW1
                    uint8_t IDEC_ABORT_CW1                    :1;  ///< [18] In-line decoder abort flag for CW1
                    uint8_t RSVD3_DW2                         :1;  ///< [19] Reserved
                    uint8_t RETRY_DEC_INVOL_CW1               :1;  ///< [20] Retry decoder involved flag for CW1
                    uint8_t RETRY_DEC_RESULT_CW1              :1;  ///< [21] Retry decoder result for CW1
                    uint8_t RETRY_DEC_ABORT_CW1               :1;  ///< [22] Retry decoder abort flag for CW1
                    uint8_t RSVD4_DW2                         :1;  ///< [23] Reserved
                    uint8_t AU_ID;                                 ///< [24:31] AU ID
                };
                union
                {
                    struct
                    {
                        uint32_t DE_ASSERTED_ERR_CNT          :11; ///< [32:42] De-asserted error count
                        uint32_t RSVD0_DW2                    :5;  ///< [43:47] Reserved
                        uint32_t ASSERTED_ERR_CNT             :11; ///< [48:58] Asserted error count
                        uint32_t RSVD1_DW2                    :5;  ///< [59:63] Reserved
                    } success;

                    struct
                    {
                        uint32_t SYNC_WEIGHT                 :11; ///< [32:42] Syndrome weight
                        uint32_t RSVD0_DW2                   :5;  ///< [43:47] Reserved
                        uint32_t SVALUE                      :11; ///< [48:58] S-Value
                        uint32_t RSVD1_DW2                   :5;  ///< [59:63] Reserved
                    } failure;
                };
                uint32_t ROW_ADDR;                                ///< [64:95]Row address
            } successOrFail;

            // The data struct of DW2-DQ4 for status code is memory error
            struct
            {
                uint32_t ACCESS_ADDR                         :20; ///< [0:19] Access address
                uint32_t RSVD0_DW2                           :2;  ///< [20:21] Reserved
                uint32_t DTI                                 :1;  ///< [22] Data transfer initiated
                uint32_t IAI                                 :1;  ///< [23] The invalid AU ID
                uint32_t AU_ID                               :8;  ///< [24:31] The AU ID
                uint32_t ACCESS_DATA_H;                           ///< [32:63] The high 32 bit of access data
                uint32_t ACCESS_DATA_L;                           ///< [64:95] The low 32 bit of access data
            } memoryErr;

            // The data struct of DW2-DQ4 for status code is data pata error
            struct
            {
                union
                {
                    // The data struct for status code appendix is mediameta/HLBA/Scrambler/RAID/LDPC/LLR Gen/Data DMA/BDS/SSD Entry/
                    struct
                    {
                        uint32_t EST                         :4;  ///< [0:3] Error source type
                        uint32_t RSVD0_DW2                   :18; ///< [4:21] Reserved
                        uint32_t DTI                         :1;  ///< [22] Data transfer initiated
                        uint32_t IAI                         :1;  ///< [23] The invalid AU ID
                        uint32_t AU_ID                       :8;  ///< [24:31] The AU ID
                        uint32_t RSVD0_DW3;                       ///< [32:63] Reserved
                        uint32_t RSVD0_DW4;                       ///< [64:95] Reserved
                    } MediaMeta;

                    // The data struct for status code appendix is Media CRC
                    struct
                    {
                        uint32_t EST                         :4;  ///< [0:3] Error source type
                        uint32_t RSVD0_DW2                   :4;  ///< [4:7] Reserved
                        uint32_t DPE                         :2;  ///< [8:9] data path error detected
                        uint32_t RSVD1_DW2                   :12; ///< [10:21] Reserved
                        uint32_t DTI                         :1;  ///< [22] Data transfer initiated
                        uint32_t IAI                         :1;  ///< [23] The invalid AU ID
                        uint32_t AU_ID                       :8;  ///< [24:31] The AU ID
                        uint32_t RSVD0_DW3;                       ///< [32:63] Reserved
                        uint32_t RSVD0_DW4;                       ///< [64:95] Reserved
                    } general;

                    // The data struct for status code appendix is HW link list
                    struct
                    {
                        uint32_t EST                         :4;  ///< [0:3] Error source type
                        uint32_t RSVD0_DW2                   :4;  ///< [4:7] Reserved
                        uint32_t HOST_CMD_INDEX              :10; ///< [8:17] Host command index
                        uint32_t RSVD1_DW2                   :4;  ///< [18:21] Reserved
                        uint32_t DTI                         :1;  ///< [22] Data transfer initiated
                        uint32_t IAI                         :1;  ///< [23] The invalid AU ID
                        uint32_t AU_ID                       :8;  ///< [24:31] The AU ID
                        uint32_t RSVD0_DW3;                       ///< [32:63] Reserved
                        uint32_t RSVD0_DW4;                       ///< [64:95] Reserved
                    } Hwll;

                    // The data struct for status code appendix is tag memory
                    struct
                    {
                        uint32_t EST                         :4;  ///< [0:3] Error source type
                        uint32_t RSVD0_DW2                   :4;  ///< [4:7] Reserved
                        uint32_t TAG_ID                      :5;  ///< [8:12] Tag ID
                        uint32_t RSVD1_DW2                   :9;  ///< [13:21] Reserved
                        uint32_t DTI                         :1;  ///< [22] Data transfer initiated
                        uint32_t IAI                         :1;  ///< [23] The invalid AU ID
                        uint32_t AU_ID                       :8;  ///< [24:31] The AU ID
                        uint32_t RSVD0_DW3;                       ///< [32:63] Reserved
                        uint32_t RSVD0_DW4;                       ///< [64:95] Reserved
                    } TagMem;
                };
            } dataPathErr;
        } statusMessage;
    } field;
} EcuDeepRetryStatus_t;
COMPILE_ASSERT((5 * 4) == sizeof(EcuDeepRetryStatus_t), "sizeof(EcuDeepRetryStatus_t) shall be (5 * 4) bytes!");

/// @brief Deep Retry done Status Entry struct
typedef union
{
    uint32_t dw;
    struct
    {
        uint32_t DEC_DONE                                 :1;  ///< [0] DEC_DONE
        uint32_t BIDX_DONE                                :1;  ///< [1] BIDX_DONE
        uint32_t RSVD0_DW                                 :3;  ///< [4:2] Reserved
        uint32_t HIST_DONE                                :1;  ///< [5] HIST_DONE
        uint32_t RSVD1_DW                                 :10; ///< [15:6] Reserved
        uint32_t MEM_ERR                                  :1;  ///< [16] Memory error
        uint32_t DATA_PATH_ERR                            :1;  ///< [17] Data-path error
        uint32_t RSVD2_DW                                 :14; ///< [31:18] Reserved
    } field;
} EcuDecDeepRetryStatusEntry_t;
COMPILE_ASSERT(4 == sizeof(EcuDecDeepRetryStatusEntry_t), "sizeof(EcuDecDeepRetryStatusEntry_t) shall be (1 * 4) bytes!");

/// @brief Ecu Axi Cfg struct
typedef union
{
    uint32_t all;///< All bits.
    struct
    {
        uint32_t ID                          :4;      ///<BIT [3:0] ID
        uint32_t RSVD_4_7                    :4;      ///<BIT [7:4] rsvd_4_7
        uint32_t LEN                         :8;      ///<BIT [15:8] LEN
        uint32_t LOCK                        :2;      ///<BIT [17:16] LOCK
        uint32_t RSVD_18                     :1;      ///<BIT [18] rsvd_18
        uint32_t BUFFERABLE                  :1;      ///<BIT [19] BUFFERABLE
        uint32_t PROT                        :3;      ///<BIT [22:20] PROT
        uint32_t RSVD_23                     :1;      ///<BIT [23] rsvd_23
        uint32_t MAXRSP                      :5;      ///<BIT [28:24] MAXRSP
        uint32_t RSVD_29_31                  :3;      ///<BIT [31:29] rsvd_29_31
    } b;
} EcuAxiCfg_t;
COMPILE_ASSERT(4 == sizeof(EcuAxiCfg_t), "sizeof(EcuAxiCfg_t) shall be (1 * 4) bytes!");

/// @brief Deep Retry External Memory configuration data structure
typedef struct ATTR_PACKED
{
    uint64_t cwmBaseAddr                                    :40;  ///< The base address of Codeword Memory
    uint64_t cwmNumEntry                                    :16;  ///< The number of CWM Entries, maximum is 128
    uint64_t reserved0                                      :8;   ///< Reserved
    uint32_t cwmMemSize;                                          ///< The memory size of the CWM memory

    uint64_t bimBaseAddr                                    :40;  ///< The base address of Bin Index Memory
    uint64_t bimNumEntry                                    :16;  ///< The number of BIM Entries, maximum is 128
    uint64_t reserve1                                       :8;   ///< Reserved
    uint32_t bimMemSize;                                          ///< The memory size of the BIM memory
} EcuDremConfig_t;
COMPILE_ASSERT((6 * 4) == sizeof(EcuDremConfig_t), "sizeof(DsmDremConfig_t) shall be (6 * 4) bytes!");

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
/***********************************************************************************
*                              LDPC Module Begin                                   *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief The ROM download feature requires boot-ROM firmware to set up only a small
 number of registers to trigger scheduler downloading from ROM. With this feature, the
 CPU can perform other operations during the download, This API function is to download
 encoder codes and decoder codes using ROM mode.

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for download
                                      cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] romCode                ROM may contain multiple encoder/decoder codes inside
                                      upper layer using romCode to select which codes for download
                                      Currently, there are two codes inside the ROM
                                      cEcuRomSelA10: A10 Codes
                                      cEcuRomSelZz9: ZZ9 Codes

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRomDownloadFail:   download LDPC encoder through ROM mode timeout.
                                      cEcHalFctEcuDecRomDownloadFail:  download LDPC decoder through ROM mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:   input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchRomMode(EcuLdpcSelType_t codeSel, uint32_t memSel, EcuRomCodeSel_t romCode);

//-----------------------------------------------------------------------------
/**
    @brief Iterative encoder and decoder codes can be downloaded from DDR to code
 memory on the AXI bus, which requires less CPU time and is completed faster than
direct register download. This method also allows firmware to change codes on the
fly, using three active codes for ongoing operations while a fourth code is
downloading on the AXI bus.This API function is to download encoder code and
decoder code using AXI mode.

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for download
                                      cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be download
    @param[in] pWriteBuffer           Encoder/Decoder codes source address

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncAxiDownloadFail:download LDPC encoder through AXI mode timeout.
                                      cEcHalFctEcuDecAxiDownloadFail:download LDPC decoder through AXI mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchAxiMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t const *pWriteBuffer);

//-----------------------------------------------------------------------------
/**
    @brief Iterative encoder and decoder codes can be downloaded using register
access.This API function is to download encoder code and decoder code using
register mode.

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for download
                                      cEcuLdpcSelDecoder: Select the decoder codes for download
    @param[in] memSel                 There are four regions where the encoder/decoder code
                                      can be downloaded to, the upper layer shall use memSel
                                      to select which code memory will be used.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be download
    @param[in] pWriteBuffer           Encoder/Decoder codes source address

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRegDownloadFail:download LDPC encoder through register mode timeout.
                                      cEcHalFctEcuDecRegDownloadFail:download LDPC decoder through register mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_DownloadLdpcSchRegMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t const *pWriteBuffer);

//-----------------------------------------------------------------------------
/**
    @brief Iterative Encoder and Decoder code Read out Using Register

    @param[in] codeSel               Encoder/Decoder selected.
                                      cEcuLdpcSelEncoder: Select the encoder codes for read
                                      cEcuLdpcSelDecoder: Select the decoder codes for read
    @param[in] memSel                 There are four region can read for encoders/decoder
                                      so upper layer should using memSel to selected which
                                      code memory for read.
    @param[in] sizeInByte             Encoder/Decoder total bytes to be read out
    @param[in] pReadBuffer            Encoder/Decoder codes read pointer

    @return Error_t.
                                      cEcNoError:  No Error.
                                      cEcHalFctEcuEncRegReadFail:  read LDPC encoder through register mode timeout.
                                      cEcHalFctEcuDecRegReadFail:  read LDPC decoder through register mode timeout.
                                      cEcHalFctEcuInvalidLdpcSel:  input parameter "codeSel" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ReadLdpcSchRegMode(EcuLdpcSelType_t codeSel, uint32_t memSel, uint32_t sizeInByte, uint32_t *pReadBuffer);
/***********************************************************************************
*                              LDPC Module  End                                    *
***********************************************************************************/

/***********************************************************************************
*                               ECU Module  Begin                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Ecu onetime initiaze procedure, if registers in ecu should initiaze
only one time and have the determined value, then those registers should put here.

    @param[in]                             None.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_OneTimeInit(void);

//-----------------------------------------------------------------------------
/**
    @brief The FCT supports up to 32 AU Formats which can be configured through
    ECU_AUFMT_* registers. The upper layer FW need prepare the ECU AU format and
    set it to HW registers by calling this interface

    @param[in] auFmtIdx                     The index of the AU format table, the value
                                            shall is 0-31
    @param[in] pEcuFmt                      Pointer of ECU AU format table
    @param[in] maxXferAuSize                The max transfer size per AU
    @param[in] paritySize                   LDPC scheduler file parity size

    @return    xferSizePerAu                Transfer size per AU in bytes
                                            Others:  No Error.
                                            0x0:  the ECU AU format table is not correct.
                                            0xFFFFFFFF:  effecive AU size is larger than media AU size,Firmware should check the AU format table.
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_SetAuFmtTable(uint32_t auFmtIdx,const EcuAuFmt_t *pEcuFmt, uint32_t maxXferAuSize, uint32_t paritySize);

//-----------------------------------------------------------------------------
/**
    @brief set the threshold that is used for Error Over-Limit Detection

    @param[in] auFormatIndex                The index of the AU format table, the value
                                            shall is 0-31
    @param[in] threshold                    the threshold value

    @return    none
**/
//-----------------------------------------------------------------------------
void HalEcu_SetErrOverLimitThr(uint32_t auFormatIndex, uint32_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief All state machines and address pointers are reset.
    ECU control and configuration registers are not reset.

    @param[in]  enDisable             Enable or Disable the ECU soft reset.
                                      TRUE: Assert reset condition.
                                      FALSE: Remove reset condition

    @return None
**/
//------------------------------------------------------------------------------
void HalEcu_SoftReset(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief ECU scrambler seed generation logic will first generate the raw seed,
    FW can control the generation of the scrambler seed through ECU AU format.
    if FW choose using mixed mode to generate the raw seed, HW will AND/XOR PAL
    and scrambler seed mask, the scrambler seed mask directly come from ECU register,
    this register shall be configured in the initialization.

    @param[in] seedMask               The seed mask while FW select mixed mode to generate the raw seed

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_SetScramblerMixedMask(uint32_t mixedMask);

//-----------------------------------------------------------------------------
/**
    @brief ECU scrambler seed generation logic will first generate the raw seed,
    FW can control the generation of the scrambler seed through ECU AU format.
    if FW choose register as raw seed source, the raw seed will come from ECU register
    directly, this register shall be configured in the initialization.

    @param[in] registerSeed           The raw seed value while FW select register mode to generate the raw seed.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_SetScramblerSeedReg(uint32_t registerSeed);

//-----------------------------------------------------------------------------
/**
    @brief scrambler seed lookup table is used to add another layer of randomness
    during the post-process stage of the scrambler seed generation, there are 2
    source of the scrambler seed LUTs, ROM LUT and SRAM LUT, FW can choose any kind
    of lookup table, if FW select SRAM LUT, then FW must initialize the SRAM LUT
    context in the initialization.

    @param[in] SeedLutMode            The scrambler seed lookup table soure.
                                      cEcuScrSeedSelRomLut: Select ROM LUT as scrambler seed lookup table.
                                      cEcuScrSeedSelRamLut: Select SRAM LUT as scrambler seed lookup table.

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "SeedLutMode" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SelScramblerSeedLut(EcuScrSeedLutMode_t SeedLutMode);

//-----------------------------------------------------------------------------
/**
    @brief if FW select SRAM LUT, then FW must initialize the SRAM LUT context in
    the initialization, FW shall not access the scrambler seed lookup table when
    there is on-going traffic. This API is using to program the SRAM LUT.

    @param[in] lutIdx                 The accessed scrambler seed lookup table index.
                                      cEcuSelSramLut0: Select SRAM LUT0 to access
                                      cEcuSelSramLut1: Select SRAM LUT1 to access
                                      cEcuSelSramLut2: Select SRAM LUT2 to access
                                      cEcuSelSramLutAll: Select SRAM LUT0, LUT1, LUT2 to access
    @param[in] addrAutoInc            Enable or Disable address auto increase
                                      true: Enable address auto increase
                                      false: Disable address auto increase
    @param[in] startEntry             The start entry of selected SRAM to be writed
    @param[in] wtCnt                  The total count to be write
    @param[in] pData                  The seed lookup table data pointer

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "lutIdx" or "pData" is invalid.

**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ProgScrSramSeedLut(EcuScrSramLutSel_t lutIdx, bool addrAutoInc, uint32_t startEntry, uint32_t wtCnt, uint32_t const *pData);

//-----------------------------------------------------------------------------
/**
    @brief if FW select SRAM LUT, then FW must initlize the SRAM LUT context in
    the initialization, FW shall not access the scrambler seed lookup table when
    there is on-going traffic. This API is using to read out the SRAM LUT context.

    @param[in] lutIdx                 The accessed scrambler seed lookup table index.
                                      cEcuSelSramLut0: Select SRAM LUT0 to access
                                      cEcuSelSramLut1: Select SRAM LUT1 to access
                                      cEcuSelSramLut2: Select SRAM LUT2 to access
                                      cEcuSelSramLutAll: Select SRAM LUT0, LUT1, LUT2 to access
    @param[in] addrAutoInc            Enable or Disable address auto increase
                                      true: Enable address auto increase
                                      false: Disable address auto increase
    @param[in] startEntry             The start entry of selected SRAM to be writed
    @param[in] rdCnt                  The total count to be write
    @param[in|out] pData              The seed lookup table data pointer

    @return Error_t
                                      cEcNoError:  No Error.
                                      cEcInvalidParameter:  the input parameter "lutIdx" or "pData" is invalid.

**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ReadScrSramSeedLut(EcuScrSramLutSel_t lutIdx, bool addrAutoInc, uint32_t startEntry, uint32_t rdCnt, uint32_t *pData);

//-----------------------------------------------------------------------------
/**
    @brief In current implementation, the HW provides options for the FW to disable
    the data transfer in the read direction when the data size is not zero, in the
    case of host user data, the FW can drop the host user data and only transfer
    media metadata, this option is known as media metadata recovery mode

    @param[in] enDisable                Enable or Disable media metadata recovery mode
                                        true: Enable edia metadata recovery mode
                                        false: Disable edia metadata recovery mode

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableMmdRcvrMode(bool enDisable);

/**
    @brief To better track the existence of erased page (EP), enable this to let FCT report track error
    in case of reading erased page.

    @param[in] enDisable                Enable Track error report for EP detection
                                        False: Disable Track error report for EP
                                        True:  Enable Track error report for EP
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableEpTrkError(bool enDisable);

/**
    @brief Get the status that  FCT enDisable report track error in case of reading erased page.

    @param[in] None

    @return bool
                                        False: Disable Track error report for EP
                                        True:  Enable Track error report for EP
**/
//-----------------------------------------------------------------------------
bool  HalEcu_GetEnDisableEpTrkErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief To better track the existence of error out of limit (EOL), enable this to let FCT report track error
    in case of reading pages with error bit out of limit.

    @param[in] enDisable                Enable Track error report for EOL detection
                                        False: Disable Track error report for EOL
                                        True:  Enable Track error report for EOL
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableEolTrkError(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief The ECU provides the Convergence Profile Adjustment feature which allows
    the firmware to adjust the default threshold which is combined with certain LDPC
    code, this setting will effect the IDEC to select the Rule to perform the 1-bit
    decoding.

    @param[in] enDisable                Enable or Disable fast convergence
                                        False: Disable fast convergence
                                        True: Enable fast convergence
    @param[in] activeIter               The activation time of the adjustment, the CPA Offset is applied to the
                                        default Syndrome Weight Threshold after the activeIter decoding iteration.
    @param[in] cpaOffset                Convergence Profile Adjustment Offset, The CPA Offset is a sign number.
                                        The smaller the value (toward negative), the higher chance that Rule O
                                        is used and lower chance that Rule S is used, vice versa.

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetIdecConvergeProfileAdjust(bool enDisable, uint32_t activeIter, int cpaOffset);

//-----------------------------------------------------------------------------
/**
    @brief The ECU IDEC settngs for debugging purpose

    @param[in] coreBmp                  IDEC core enable bitmap for debugging purpose.
    @param[in] halt                     IDEC core halt signal selection for debugging purpose.

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetIdecDebugProfileAdjust(uint32_t coreBmp, bool halt);

//-----------------------------------------------------------------------------
/**
    @brief ECU will return the error count to register when enable the ECU Error
    Count Return Mode, the error count returned whether contains the parity data
    error depends on whether the FW havee enabled this feature.

    @param[in] retryType                Speicfy the retry type
                                        cEcuSelIdec: Specify IDEC retry
                                        cEcuSelRdec: Specify RDEC retry
    @param[in] enDisable                Enable or Disable ECU error count contain the parity data error count
                                        FALSE: ECU error count contain the parity data error count
                                        TRUE: ECU error count contain the parity data error count
    @return Error_t
                                        cEcNoError:  No Error.
                                        cEcHalFctEcuInvalidRetryMode:  the input parameter "retryType" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_EnDisableErrCntIncludeParity(EcuRetryType_t retryType, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief When the read error, ECU fast retry mainly using to correct the error
AU, so before the fast retry start to work, there should be some configure for
fast retry on good codeword (an Optional feature), when FW use it, should enable
fast retry on good codeword and good codeword threshold.

    @param[in] goodCwThr                The threshold for enforce fast retry on good codeword
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetFastRetryOnGoodCwThr(uint32_t goodCwThr);

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable RDEC codeword found.

    @param[in] enDisable            Enable/Diable RDEC codeword found
                                    False: Diable RDEC codeword found
                                    True: Enable RDEC codeword found

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableRdecCwFound(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable IDEC or RDEC early termination.

    @param[in] type                 Specify retry type
    @param[in] enDisable            Enable/Diable IDEC/RDEC early termination
                                    False: Diable IDEC/RDEC early termination
                                    True: Enable IDEC/RDEC early termination

    @return Error_t
                                    cEcNoError:  No Error.
                                    cEcHalFctEcuInvalidRetryMode:  the input parameter "type" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_EnDisableEarlyTerm(EcuRetryType_t type, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief The AU ID Conversion Table is used by the ECU to change the granularity
    of AU ID assignment. The granularity determines the increment value between 2
    consecutive AU ID. The AIC Table has 64 entries, the value in each entry is 0's
    based value. The firmware is required to program this table during initialization.

    @param[in] entryIndex             The entry index of the AU ID conversion table
    @param[in] entryData              The granularity value of current entry

    @return None
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetAuIdConversionTable(uint32_t entryIndex, uint32_t entryData);

//-----------------------------------------------------------------------------
/**
    @brief 1-Bit decoding LLR lookup table coverts the Hard-Decision (HD) bit to
    the LLR. The table index is the value of HD. The content of the table entry
    is the 5-bit LLR. There are total 2 table entries. The entire table is directly
    mapped to ECU register space. The firmware is required to program this table
    if the Retry Decoder is involved in any 1-Bit decoding.

    @param[in] llrDataForHd0             5-bit LLR value for HD=0
    @param[in] llrDataForHd1             5-bit LLR value for HD=1

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetRdec1BitLlrLut(uint32_t llrValForHd0, uint32_t llrValForHd1);

//-----------------------------------------------------------------------------
/**
    @brief 2-Bit decoding LLR lookup table converts the Hard Data Hard-Decision
    (HD) bit and Soft-Decision (SD) bit to the LLR. This table is also known as
    Re-Read LLR Lookup Table. The table index is the value of HD and SD
    (the least significant bit of the table index). The content of the table entry
    is the 5-bit LLR. There are total 4 table entries. The entire table is directly
    mapped to ECU register space. The firmware is required to program this table if
    the Retry Decoder is involved in the 2-Bit Re-Read operation.

    @param[in] llrValForHd1Sd1           5-bit LLR value for HD=1 and SD=1
    @param[in] llrValForHd1Sd0           5-bit LLR value for HD=1 and SD=0
    @param[in] llrValForHd0Sd1           5-bit LLR value for HD=0 and SD=1
    @param[in] llrValForHd0Sd0           5-bit LLR value for HD=0 and SD=0

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetRdec2BitLlrLut(uint32_t llrValForHd1Sd1, uint32_t llrValForHd1Sd0, uint32_t llrValForHd0Sd1, uint32_t llrValForHd0Sd0);

//-----------------------------------------------------------------------------
/**
    @brief Deep retry LLR lookup table table converts the Bin Index to the LLR.
    The table index is the value of 6-bit Bin Index. The content of the table
    entry is the 5-bit LLR. There are total 64 table entries. The entire table
    is directly mapped to ECU register space. The firmware is required to program
    this table if the Retry Decoder is involved in the Deep Retry.

    @param[in] entryIndex             The entry index of the deep retry LLR lookup table
    @param[in] llrVal                 The LLR data of current entry

    @return Error Code
                                       cEcNoError:  No Error.
                                       cEcHalFctEcuDrtInvalidEntryNum:  the input parameter "entryIndex" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRdecDrtLlrLut(uint32_t entryIndex, uint32_t llrVal);

//-----------------------------------------------------------------------------
/**
    @brief Set RDEC retry Q scale.

    @param[in] mode                      Q Scale mode select
    @param[in] val                       Q Scale value to be setting

    @return Error_t
                                         cEcNoError:  No Error.
                                         cEcHalFctEcuInvalidRetryQScale:  the input parameter "mode" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRdecQScale(EcuRetryQScal_t mode, uint32_t val);

//-----------------------------------------------------------------------------
/**
    @brief For 1bit IDEC read retry, there have 4 different LDPC scheduler, each
scheduler have its maximum number of iteration, This API is to set the IDEC
Maximum Number of Iterations.

    @param[in] mode                     Specify the IDEC retry mode
    @param[in] maxIterSetSel            The group set index of maximum number of interation
                                        cEcuMaxIterSet0: Group set 0 of of maximum number of interation
                                        cEcuMaxIterSet1: Group set 1 of of maximum number of interation
                                        cEcuMaxIterSet2: Group set 2 of of maximum number of interation
                                        cEcuMaxIterSet3: Group set 3 of of maximum number of interation
    @param[in] maxIterNum               Maximum Number of Iterations

    @return Error_t
                                        cEcNoError:  No Error.
                                        cEcHalFctEcuInvalidRetryMode:  the input parameter "mode" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetMaxRetryIterNum(EcuRetryMode_t mode, EcuMaxIterSet_t maxIterSetSel, uint32_t maxIterNum);

//-----------------------------------------------------------------------------
/**
    @brief The size of the RAID buffer slot is configured by FW through ECU register
    the slot size must be 128 byte aligned, since the slot size is a global configuration,
    the FW must use the largest AU size among all the valid AU formats when it determines
    the slot size. This API is using to calculate the RAID slot size and return to upper
    layer.

    @param[in] None
    @return RAID slot size.
                                                None zero or None 0xFFFFFFFF: Valid RAID slot size
                                                0xFFFFFFFF:  Invalid RAID slot size
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetRaidSlotSize(void);

//-----------------------------------------------------------------------------
/**
    @brief Get RAID buffer address according to RAID ID

    @param[in] raidId                 raid ID
    @return    RAID buffer of this RAID ID
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetRaidBufferAddr(uint32_t raidId);

//-----------------------------------------------------------------------------
/**
    @brief HW have internal RAID buffer to support RAID operation, it is 32-bit
    wide SRAM, the total number of RAID buffer slot is configured by FW. The FW
    must ensure that the product of slot size and slot count must be less than
    or equal to 576KB, you could configure the RAID normal mode through this function.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] slotCnt                         The internal RAID buffer slot count for RAID normal mode
    @param[in] enRaidSlotLut                   Enable or Disable RAID slot lookup table
                                               true: Enable slot lookup table
                                               false: Disable RAID slot lookup table
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter:  Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRaidNormalMode(uint32_t slotCnt, bool enRaidSlotLut, uint32_t slotSizeInByte);

//-----------------------------------------------------------------------------
/**
    @brief RAID normal mode have internal buffer, but the buffer size only has 576KB,
    so the ECU's internal RAID buffer may only use part of slot lookup table due to
    physical limitation of the internal RAID buffer, the ECU provides the extended mode
    for the FW to extend the RAID buffer to the system, such that the slot lookup table
    can be fully utilized and the number of active RAID stripe can be maximized.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] extendedAddr                    The base address of external RAID buffer for RAID extended mode
    @param[in] internalSlotCnt                 The internal RAID buffer slot count for RAID extended mode
    @param[in] extendedSlotCnt                 The extended RAID buffer slot count for RAID extended mode
    @param[in] enRaidSlotLut                   Enable or Disable RAID slot lookup table
                                               true: Enable slot lookup table
                                               false: Disable RAID slot lookup table
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes

    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter:  Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRaidExtendedMode(uint64_t extendedAddr, uint32_t internalSlotCnt, uint32_t extendedSlotCnt, bool enRaidSlotLut, uint32_t slotSizeInByte);

//-----------------------------------------------------------------------------
/**
    @brief ECU support FW provides an external RAID buffer in the system memory
    instead of using the HW internal buffer, the FW must provide the based address
    and size through ECU register and makes sure that the buffer is accessible by
    the ECU. For ECU RAID external mode, the slot lookup table can't be disabled.
    Note:HalEcu_SetAuFmtTable() shall be called prior to this function.

    @param[in] externalAddr                    The base address of external RAID buffer for RAID external mode
    @param[in] internalSlotCnt                 The internal RAID buffer slot count for RAID external mode
    @param[in] externalSlotCnt                 The extended RAID buffer slot count for RAID external mode
    @param[in] slotSizeInByte                  The RAID Slot Size in byte unit, must be multiple of 128 bytes

    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRaidExternalMode(uint64_t externalAddr, uint32_t internalSlotCnt, uint32_t externalSlotCnt, uint32_t slotSizeInByte);

//-----------------------------------------------------------------------------
/**
    @brief RAID is a well-known technique that protects the data and increase the
    reliability of the storage drive at the cost of sacrificing storage space for
    data redundancy, this API is using to enable or disable RAID feature, if upper
    layer wants to enable RAID feature, then FW must call HalEcu_SetRaidNormalMode
    or HalEcu_SetRaidExtendedMode or HalEcu_SetRaidExternalMode to setup the RAID mode

    @param[in] enDisable                        Enable or Disable RAID feature
                                                true: Enable RAID feature
                                                false: Disable RAID feature
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableRaid(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Get the maximum retry codeword size used to calculate the read retry
    memory size when the upper layer allocates read retry memory.

    @param[in]  void
    @return     The value of max retry codeword size
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetRetryMaxCwSize(void);

//-----------------------------------------------------------------------------
/**
    @brief The codeword memory entry stores the LDPC codewords that are involved
    in the bin index generation. A codeword memory entry can hold up to 3 LDPC codewords
    that is read from the NAND. This API is used to allocate the external buffer to hold
    the failed codeword in the deep retry.The API HalEcu_GetRetryMaxCwSize must be first
    to get the the worst-case scenario of LDPC Codeword size among all the valid AU Formats.

    Limits:1.Each codeword memory entry address should be 32-bytes aligned.
            2.Codeword memory entry can hold up to 3 LDPC codewords.
            3.Codeword memory only support 8 entries.

    @param[in] cwMemBaseAddr                The buffer address pointer of codeword memory buffer.

    @return Error_t
                                             cEcNoError:  No Error.
                                             cEcNotAligned:  the input parameter "cwMemBaseAddr" is not align with 32-bytes.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetDeepRetryCwMem(uint64_t cwMemBaseAddr);

//-----------------------------------------------------------------------------
/**
    @brief The bin index memory entry stores the bin indexes that are generated
    during the bin index generation. In the current implementation, each bit of
    the failed LDPC codeword requires total 8-bit to store the Bin Indexes. Therefore,
    the size of a bin index memory entry is 8 LDPC Codeword sizes. This API is used
    to set the external buffer address which is used to hold the bin index in the deep retry.
    The API HalEcu_GetRetryMaxCwSize must be first to get the the worst-case scenario of LDPC
    Codeword size among all the valid AU Formats.

    Limits:1.Each bin index memory entry address should be 32-bytes aligned.
            2.Bin index memory entry is 8 LDPC codeword sizes.
            3.Bin index memory only support 8 entries.

    @param[in] binIdxMemBaseAddr                 The bin index memory buffer.

    @return Error_t
                                                 cEcNoError:  No Error.
                                                 cEcNotAligned:  the input parameter "binIdxMemBaseAddr" is not align with 32-bytes.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetDeepRetryBinIdxMem(uint64_t binIdxMemBaseAddr);

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry is active, after the data has been prepared in the
    target code word memory, the firware can trigger LLT GEN to generate the Bin
    Index, after the Bin Index if generated, the firmware can trigger the ECU to
    collect the Histogram. After all necessary information has been prepared by the FW,
    the FW can trigger the deep retry decoding.
    The above operation including Bin Index Generation, Histogram Collection, Deep Retry
    Decoding must be triggered by FW.

    @param[in] drtExtMemEntryNum                  Specify which deep retry external memory entry number to trigger the opeartion.
                                                  cEcuDrtExtMemEntry0: Deep retry external memory entry number0 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry1: Deep retry external memory entry number1 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry2: Deep retry external memory entry number2 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry3: Deep retry external memory entry number3 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry4: Deep retry external memory entry number4 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry5: Deep retry external memory entry number5 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry6: Deep retry external memory entry number6 to trigger the opeartion.
                                                  cEcuDrtExtMemEntry7: Deep retry external memory entry number7 to trigger the opeartion.
    @param[deepRetrCmdType]                       Deep retry command type.
                                                  cEcuDrtStartDecoding: Start to decoding deep retry for selected entry.
                                                  cEcuDrtStartBinIndexGen: Start to generate the bin index for selected entry.
                                                  cEcuDrtStartHistogramCollect: Start to collect histogram for selected entry.

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter "drtExtMemEntryNum" of "deepRetrCmdType" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_TriggerDeepRetryStart(EcuDrtExtMemIdx_t drtExtMemEntryNum, EcuDrtCmdType_t deepRetrCmdType);

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry decoding, Bin Index Generation, or Histogram Collection
    has been triggered, the operation status will be reported to HW register, the FW
    could find out if the operation is done through this API

    @param[in] pDoneStt                           deep retry CMD done status.
    @param[in] drtExtMemEntryNum                  Specify get which deep retry done status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry done status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry done status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry done status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry done status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry done status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry done status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry done status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry done status for deep retry external memory entry number7
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidParameter:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetDeepRetryDoneStatus(EcuDecDeepRetryStatusEntry_t *pDoneStt , EcuDrtExtMemIdx_t drtExtMemEntryNum);

//-----------------------------------------------------------------------------
/**
    @brief The deep retry decoding status will be returned to HW decoding status
    registers(cEcuDEC_DRT_DEC_STT_*). The HW decoding status are equally divided into
    8 status entries, each status entry is formed by 8 contiguous dwords, every status
    entry is assigned with a DREM index to correlate the DREM entry. FW can access those
    HW decoding status register to check whether the deep retry decoding is success or
    failure, if deep retry is failure, FW can access those register to get more detail
    error information

    @param[in] drtExtMemEntryNum                  Specify get which deep retry decoding status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @param[out] pDrtStatus                        The deep retry decoding status pointer

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidParameter:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetDeepRetryDecodingStatus(EcuDrtExtMemIdx_t drtExtMemEntryNum ,EcuDeepRetryStatus_t const *pDrtStatus);

//-----------------------------------------------------------------------------
/**
    @brief When the deep retry have finiseh its job, FW should handle the deep
retry interrupt and set it to their defalt value(clearing the interrupt).

    @param[in]                                   None.

    @return ECU DRTM interrupt value.
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetAndClrDeepRetryInt(void);

//-----------------------------------------------------------------------------
/**
    @brief In normal operation, the table memory in the LLR generator is used to
store the LLR mapping table. If ICIC aggressor state compression is enabled, the
memory is re-used to store compression table storage.

    @param[in] pLlrTable                        LLR table pointer.
    @param[in] entries                          Entries.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_ProgramLlrTable(uint32_t* pLlrTable, uint32_t entries);

//-----------------------------------------------------------------------------
/**
    @brief The ECU provides hardware assistance to collect a histogram. For example
the firmware issues three re-reads, and the cell voltage value should belong to one
of four regions. Histogram collection calculates the number of bits in each region.

    @param[in] pHistogram                      Histogram pointer.
    @param[in] drtExtMemEntryNum               Specify get which deep retry decoding status for deep retry external memory entry number.
                                               cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                               cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                               cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                               cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                               cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                               cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                               cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                               cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @return Error Code.
                                               cEcNoError:  No Error.
                                               cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t  HalEcu_CollectHistogram(uint32_t *pHistogram, EcuDrtExtMemIdx_t drtExtMemEntryNum);

//-----------------------------------------------------------------------------
/**
    @brief  the firmware can initiate the read operation to read out the Histogram through
    ECU_DEC_DRT_HIST_CMD_ETRY_* registers. When the ECU starts the read operation, it first
    clears its internal done and error registers. It then waits for the firmware to read the
    data through ECU_DEC_DRT_HIST_DATA_ETRY_* registers. The firmware must continue read the data
    (i.e. Histogram) until the hardware sets internal done and error registers (if error occurs during
    read operation). The internal done and error registers are mapped to ECU_DEC_DRT_HIST_STT_ETRY_* registers
    which can be accessed by the firmware.this Api is used to get the status of the read operation to read out the Histogram.

    @param[in] pStatus                         Status pointer.
    @param[in] drtExtMemEntryNum               Specify get which deep retry decoding status for deep retry external memory entry number.
                                               cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                               cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                               cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                               cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                               cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                               cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                               cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                               cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @return Error Code.
                                               cEcNoError:  No Error.
                                               cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetStatusOfReadHistogramOperation(uint32_t *pStatus, EcuDrtExtMemIdx_t drtExtMemEntryNum);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable accumulate VREF counter for all channel.

    @param[in] enDisable                        Configure accumulate VREF counter.
                                                TRUE: Enable all channel accmulation.
                                                FALSE: Disable all channel accmulation.
    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableAccumulateVrefCounter(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief Hardware Linked List Abort on AU Error. When this bit is asserted,
the ECU sends an abort request for the corresponding HWLL when an AU has errors
in the read path.

    @param[in] enDisable                         Configure HWLL abort.
                                                 TRUE: Send an abort request to the HWLL builder.
                                                 FLASE: Do not send an abort request to the HWLL builder.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableHwllAbortOnDecError(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief HW support separate mode for the MEPCC and HLBA, if FW using this mode, then
FW should prepare the separate mode address and size.

    @param[in] baseAddr                         ECU sep mode base address.
    @param[in] stepSize                         ECU sep mode step size.
    @param[in] scaleFactor                      ECU sep mode scale factor.
                                                The scaleFactor must be set to 0-3.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_MpeccSepModeInit(uint32_t baseAddr, uint32_t stepSize, uint32_t scaleFactor);

//-----------------------------------------------------------------------------
/**
    @brief When channel arbitraction scheme select fairness mode, the fairness mode
    try to limit the number of AU that can be transferred to a NAND channel(AU Budget),
    FW shall  configure the fairness mode AU budget at the initialize.

    @param[in] auBudget               The AU budget value for fairness mode, the maximum value is 3.

    @return None.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_CfgFairnessMode(uint32_t auBuget);

//-----------------------------------------------------------------------------
/**
    @brief For read path, if the SSD linked list is corrupted, HW won't transfer the
    data to system memory, because it may over-writes important data in the system
    memory, in order to solve this problem, FW should setup the data purge buffer,
    for the hardware to dump un-wanted data.
    Notes: The size of the buffer must be larger than or equal to the worst-case
    scenario of AU size among all the valid AU formats.

    @param[in] bufferAddrL                The lower 32-bits data purge buffer address.
    @param[in] bufferAddrH                The higher 8-bits data purge buffer address.

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_SetupDataPurgeBuffer(uint32_t bufferAddrL, uint32_t bufferAddrH);

//-----------------------------------------------------------------------------
/**
    @brief The field of MMC in the DSM descriptor queue determines whether the
    hardware should compete the first 12 bytes of the media metadata against with
    the reference data which always came from the AUX data queue in the FCT SQ.
    The firmware can specify which bits should be compared by configuring a reference
    mask. This API is using to configure the media metadata comparison mask.

    @param[in] maskBit0To31               The media metadata mask bit for bit0 to bit32
    @param[in] maskBit32To63              The media metadata mask bit for bit32 to bit63
    @param[in] maskBit64To95              The media metadata mask bit for bit64 to bit95

    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_SetMediaMetaDataCompMask(uint32_t maskBit0To31, uint32_t maskBit32To63, uint32_t maskBit64To95);

//-----------------------------------------------------------------------------
/**
    @brief This API is used for setting core enable bitmap for debugging purpose.

    @param[in] bitmap                     The bitmap for debugging purpose

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetLdpcEncConfig(uint32_t bitmap);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to set syndrome over-limit threshold for LDPC code 0-4.

    @param[in] thrCode0                   Syndrome Over-Limt Threshold for LDPC code 0
    @param[in] thrCode1                   Syndrome Over-Limt Threshold for LDPC code 1
    @param[in] thrCode2                   Syndrome Over-Limt Threshold for LDPC code 2
    @param[in] thrCode3                   Syndrome Over-Limt Threshold for LDPC code 3

    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_SetLdpcOverLimitThr(uint32_t thrCode0, uint32_t thrCode1, uint32_t thrCode2, uint32_t thrCode3);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable Host Read Notification.

    @param[in] enDisable                        Enable or Disable Host Read Notification
                                                true: Enable Host Read Notification
                                                false: Disable Host Read Notification
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableHostReadNoti(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable prefetche HWLL slots.

    @param[in] enDisable                        Enable or Disable prefetche HWLL slots
                                                true: Enable prefetche HWLL slots
                                                false: Disable prefetche HWLL slots
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableHwllPrefetchSlot(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable the HWLL prefetch slot pending clear.

    @param[in] enDisable                        Enable or Disable the HWLL prefetch slot pending clear
                                                true: Enable the HWLL prefetch slot pending clear
                                                false: Disable the HWLL prefetch slot pending clear
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableHwllPrefetchSlotPendingClear(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to abort hwll prefetch slots.

    @param[in] timeOutUsec       time out period in usec
    @return     Error Code
                                 cEcNoError: No error
                                 cEcInvalidParameter: Invalid Parameter
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_AbortHwllPrefetchSlot(uint32_t timeOutUsec);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to reset hwll prefetche slots.

    @param[in] None
    @return None
**/
//-----------------------------------------------------------------------------
void HalEcu_ResetHwllPrefetchSlot(void);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the counts and accumulates the number of a specific bit value (i.e. 0 or 1)
    in the data that is read from NAND before LDPC decoding. refer to the AU format fields - ACE, ACS

    @param[in] counterSel       Counter select
                                cEcuAccumCntSel0 :Select accumulation counter 0
                                cEcuAccumCntSel1 :Select accumulation counter 1
                                cEcuAccumCntSel2 :Select accumulation counter 2
                                cEcuAccumCntSel3 :Select accumulation counter 3
    @param[in] pValue           value pointer
    @return Error Code.
                                cEcNoError: No Error.
                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetAccumCnt(EcuAccumCntSel_t counterSel,uint32_t *pValue);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get MPECC Error Data Type.

    @param[in] None
    @return MPECC Error status
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetMpeccErrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Enable/Disable inject ECU DPP error.

    @param[in] enDisable                        Enable or Disable inject decode scrambler DPP error
                                                true: Enable inject decode scrambler DPP error
                                                false: Disable inject decode scrambler DPP error
    @param[in] dppErrInjectType                 Dpp Err Inject Type
                                                cEcuDppErrInjectEncScr  :encode scrambler DPP error.
                                                cEcuDppErrInjectEncMcrc :encode MCRC DPP error.
                                                cEcuDppErrInjectDecScr  :decode scrambler DPP error.
    @return Error Code.
                                               cEcNoError: No Error.
                                               cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_EnDisableInjectDppErr(bool enDisable ,EcuDppErrInjectType_t dppErrInjectType);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the parity length of LDPC code after LDPC encoding.
    (These registers are just for debugging, so only for code 0 and 1 (code 2 and 3 are missing).

    @param[in] pLdpcParityLen     Ldpc Parity Len pointer.
    @param[in] memSel             Select ldpc code memory
                                    cEcuLdpcCodeSel0 :Select ldpc code memory 0
                                    cEcuLdpcCodeSel1 :Select ldpc code memory 1
    @return Error Code.
                                    cEcNoError: No Error.
                                    cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetLdpcParityLen(uint32_t *pLdpcParityLen, EcuLdpcCodeSel_t memSel);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the codeword length of LDPC code after LDPC encoding.
    (These registers are just for debugging, so only for code 0 and 1 (code 2 and 3 are missing).

    @param[in] pLdpcCwLen       Ldpc codeword Len pointer.
    @param[in] memSel               Select ldpc code memory
                                    cEcuLdpcCodeSel0 :Select ldpc code memory 0
                                    cEcuLdpcCodeSel1 :Select ldpc code memory 1
    @return Error Code.
                                    cEcNoError: No Error.
                                    cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetLdpcCwLen(uint32_t *pLdpcCwLen, EcuLdpcCodeSel_t memSel);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to set static clock gating of two RDEC engines.
    The ECU provides clock gating feature for the firmware to stop the clock of the Encoder
    and/or Decoder.It can reduce the power consumption of the ECU during the normal operation.
    When the Encoder/Decoder is disabled, its clock is gated off. The Encoder/Decoder is no longer
    considered as available resource. The firmware must enable at least one Encoder and Decoder,
    otherwise, the ECU can not accept any encoding or decoding request.

    @param[in] engineNum                        controls static clock gating for two RDEC engines
                                                cEcuRdecEngineNum0 : disable all RDEC engines
                                                cEcuRdecEngineNum1: enable one RDEC engine
                                                cEcuRdecEngineNum2: enable two RDEC engines
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetRdecEngineNum(EcuRdecEngineNum_t engineNum);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to get the size of ROM code size,there is only one rom in Bravera SC5

    @param[in] selType                          LdpcSelType
                                                cEcuLdpcSelEncoder :Selected the encoder
                                                cEcuLdpcSelDecoder :Selected the decoder
    @param[in] pSize                            RomCodeSize
    @return Error Code.
                                                cEcNoError: No Error.
                                                cEcInvalidParameter: Invalid parameters
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetRomCodeSize(EcuLdpcSelType_t selType,uint32_t *pSize);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable Deep Retry LLR Lookup Table Bypass.
    The firmware can instruct the hardware to bypass the Deep Retry LLR Lookup Table
    through cEcuDEC_DRT_CFG register. If the Deep Retry LLR Lookup Table is bypassed,
    the Bin Index is treated as the LLR. Otherwise, the Deep Retry LLR Lookup Table converts
    the Bin Index to LLR. The generated LLR is directly delivered to the Retry Decoder for decoding.

    @param[in] enDisable                Enable or Disable Deep Retry LLR Lookup Table Bypass
                                        False: Disable Deep Retry LLR Lookup Table Bypass
                                        True: Enable Deep Retry LLR Lookup Table Bypass
    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableDeepRetryLlrLutBypass(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief The firmware can start the Histogram Collection operation through ECU_DEC_DRT_CMD_ETRY_* registers.
    The status of the operation is reported through ECU_DEC_DRT_STT_ETRY_* register.Once the Histogram Collection
    operation is completed, the firmware can initiate the read operation to read out the Histogram through
    ECU_DEC_DRT_HIST_CMD_ETRY_* registers. This API is used to starts the read Histogram operation

    @param[in] drtExtMemEntryNum                  Specify get which deep retry decoding status for deep retry external memory entry number.
                                                  cEcuDrtExtMemEntry0: Get read retry decoding status for deep retry external memory entry number0
                                                  cEcuDrtExtMemEntry1: Get read retry decoding status for deep retry external memory entry number1
                                                  cEcuDrtExtMemEntry2: Get read retry decoding status for deep retry external memory entry number2
                                                  cEcuDrtExtMemEntry3: Get read retry decoding status for deep retry external memory entry number3
                                                  cEcuDrtExtMemEntry4: Get read retry decoding status for deep retry external memory entry number4
                                                  cEcuDrtExtMemEntry5: Get read retry decoding status for deep retry external memory entry number5
                                                  cEcuDrtExtMemEntry6: Get read retry decoding status for deep retry external memory entry number6
                                                  cEcuDrtExtMemEntry7: Get read retry decoding status for deep retry external memory entry number7
    @param[out] enDisable                         starts the read Histogram operation

    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter "drtExtMemEntryNum" is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_StartReadHistogram(EcuDrtExtMemIdx_t drtExtMemEntryNum, bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief This table converts the Bin Index to the LLR. The table index is the value of 6-bit Bin Index.
    The content of the table entry is the 5-bit LLR. There are total 64 table entries. The entire table is
    directly mapped to ECU register space which can be accessed through ECU_DEC_DRT_LLR_LUT_* registers. The
    firmware is required to program this table if the Retry Decoder is involved in the Deep Retry.
    This API is used to program Deep Retry LLR Lookup Table
    @param[in] llrLutNum                          select the LLR lookUp table
    @param[in] data                               data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ProgDeepRetryLlrLut(uint32_t llrLutNum, uint32_t data);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable report an 1-bit SRAM data error even though HW can correct it.
    The HW can correct 1-bit data error in most of SRAMs. By setting this register, the HW will report an 1-bit
    SRAM data error even though it can correct it.

    @param[in] enDisable                Enable report an 1-bit SRAM data error
                                        False: Disable report an 1-bit SRAM data error
                                        True: Enable report an 1-bit SRAM data error
    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_EnDisableReport1BitSramDataErr(bool enDisable);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable or Disable ECU abort operation.
    the ECU abort operation include Host Read Notification Port Abort,
    Hardware Linked List Port Abort,Master Port Abort.
    Note:This register only supports 32-bit write operations.

    @param[in] intfCtrlType
                                        BIT[0]: Master Port Abort.
                                        BIT[1]: Hardware Linked List Port Abort.
                                        BIT[2]: Host Read Notification Port Abort.
                                        BIT[0]|BIT[1]: Master Port Abort & Hardware Linked List Port Abort
                                        BIT[0]|BIT[2]: Master Port Abort & Host Read Notification Port Abort
                                        BIT[1]|BIT[2]: Hardware Linked List Port Abort & Host Read Notification Port Abort
                                        BIT[0]|BIT[1]|BIT[2]: Master Port Abort & Hardware Linked List Port Abort & Host Read Notification Port Abort
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_IntfCtrlOperation(EcuIntfCtrlType_t intfCtrlType);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to get ECU abort operation done status.
    the ECU abort operation include Host Read Notification Port Abort,
    Hardware Linked List Port Abort,Master Port Abort.
    @param[in] intfCtrlType
                                        cEcuIntfCtrlAxi: Master Port Abort.
                                        cEcuIntfCtrlHwll: Hardware Linked List Port Abort.
                                        cEcuIntfCtrlHostReadNoti: Host Read Notification Port Abort.
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetIntfCtrlOperationStatus(EcuIntfCtrlType_t intfCtrlType);

//-----------------------------------------------------------------------------
/**
    @brief  The ECU provides 2 traces. One is from the Encoder and another is from the Decoder.
    Since ECU only has one Trace Port, It can only outputs one trace at a time. The firmware can
    select the trace through ECU_TRP_CFG_SEL_* registers.This API is used to select the trace Type,
    the values for the registers are given by FCT4 spec.

    @param[in] traceType                select the trace
                                        cEcuTraceTypeEncoder:Encoder trace
                                        cEcuTraceTypeDecoder:Decoder trace
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SelTraceType(EcuTraceType_t traceType);

//-----------------------------------------------------------------------------
/**
    @brief  This API is used to Enable/Disable AXI Error mask.

    @param[in] enDisable                Enable AXI Error mask
                                        False: Disable AXI Error mask
                                        True: Enable AXI Error mask
    @param[in] axiErrType
                                        cEcuMainAxiReadErr:the main AXI read error
                                        cEcuRaidSwapAxiReadErr:the RAID swap AXI read error
                                        cEcuMainAxiWriteErr:the main AXI write error
                                        cEcuRaidSwapAxiWriteErr:the RAID swap AXI write error
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_EnDisableAxiErrMask(bool enDisable ,EcuAxiErrType_t axiErrType);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Set Axi related registers.
    @param[in] regIndex                          register index
                                                  cEcuAxiConfigReg1:ECU AXI Configuration 1
                                                  cEcuAxiConfigReg2:ECU AXI Configuration 2
                                                  cEcuAxiConfigReg3:ECU AXI Configuration 3
                                                  cEcuAxiConfigReg4:ECU AXI Configuration 4
                                                  cEcuAxiConfigReg5:ECU AXI Configuration 5
                                                  cEcuAxiConfigReg6:ECU AXI Configuration 6
    @param[in] pData                             data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_SetAxiReg(EcuAxiConfigRegIndex_t regIndex, EcuAxiCfg_t const *pData);

//-----------------------------------------------------------------------------
/**
    @brief This API is used to Get value of Axi related registers.
    @param[in] regIndex                          register index
                                                  cEcuAxiConfigReg1:ECU AXI Configuration 1
                                                  cEcuAxiConfigReg2:ECU AXI Configuration 2
                                                  cEcuAxiConfigReg3:ECU AXI Configuration 3
                                                  cEcuAxiConfigReg4:ECU AXI Configuration 4
                                                  cEcuAxiConfigReg5:ECU AXI Configuration 5
                                                  cEcuAxiConfigReg6:ECU AXI Configuration 6
    @param[in] pData                             data
    @return Error Code.
                                                  cEcNoError:  No Error.
                                                  cEcInvalidCommand:  the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_GetAxiRegConfiguration(EcuAxiConfigRegIndex_t regIndex, EcuAxiCfg_t *pData);

//-----------------------------------------------------------------------------
/**
    @brief the RAID mode is configured when initialization or test the RAID feature. the RAID mode include
    normal mode, extend mode and external mode, when doing the RAID recovery operation in M7 core, firmware
    need to get the RAID mode and according the RAID mode to set he start RAID id.

    @param[in] void

    @return RAID mode.
                                                0: RAID normal mode
                                                1: RAID extend mode
                                                2: RAID external mode
**/
//-----------------------------------------------------------------------------
EcuRaidMode_t HalEcu_GetRaidMode(void);

//-----------------------------------------------------------------------------
/**
    @brief  configure the SEC-DED error report type

    @param[in] secDedErrReportType
                                        cEcuSecDedErrReportOnlyDed:only report DED error
                                        cEcuSecDedErrReportSecAndDed:Report both SEC and DED error
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ConfigureSecDedErrReportType(EcuSecDedErrorReportType_t secDedErrReportType);

//-----------------------------------------------------------------------------
/**
    @brief  Get SEC-DED error interrupt status

    @param[in] none

    @return    error interrupt status
                                        BIT(0):RDEC SRAM DPP interrupt
                                        BIT(1):RAID SRAM DPP interrupt
                                        BIT(2):ROM DPP err
**/
//-----------------------------------------------------------------------------
uint32_t HalEcu_GetSecDedErrIntStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief  Clear SEC-DED error interrupt status

    @param[in] secDedErrType
                                        cEcuSecDedRdecErrIntr:RDEC SRAM DPP error interrupt
                                        cEcuSecDedRaidErrIntr:RAID SRAM DPP error interrupt
                                        cEcuSecLdpRomErrIntr:cEcuSecDedRomErrIntr
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_ClearSecDedErrIntStatus(EcuSecDedIntrType_t secDedErrType);

//-----------------------------------------------------------------------------
/**
    @brief  Enable/Disable SEC-DED error interrupt mask.

    @param[in] enDisable                Enable SEC-DED error mask
                                        False: Disable SEC-DED error mask
                                        True: Enable SEC-DED error mask
    @param[in] secDedErrType
                                        cEcuSecDedRdecErrIntr:RDEC SRAM DPP error interrupt
                                        cEcuSecDedRaidErrIntr:RAID SRAM DPP error interrupt
                                        cEcuSecLdpRomErrIntr:cEcuSecDedRomErrIntr
    @return Error Code.
                                        cEcNoError:  No Error.
                                        cEcInvalidParameter: the input parameter is invalid.
**/
//-----------------------------------------------------------------------------
Error_t HalEcu_EnDisableSecDedErrMask(bool enDisable ,EcuSecDedIntrType_t secDedErrType);

//-----------------------------------------------------------------------------
/**
    @brief This API is using for dumping the ECU inforamtion.

    @param[in] printf                      stand for that the 'printf' function will be input as an input parameter
    @param[in] dumpFlag         Each Bit of this value stands for:
                                BIT(0): Dump REG info
                                BIT(1): Dump Bus monitor info
                                BIT(2): Dump REG and monitor info
    @return None.
**/
//-----------------------------------------------------------------------------
void HalEcu_DumpInfo(FctPrintf_t printf,uint32_t dumpFlag);

/***********************************************************************************
*                               ECU Module  End                                    *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
