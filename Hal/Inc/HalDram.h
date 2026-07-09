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
//!
//! @file   HalDram.h
//! @brief  The Dram module APIs header file.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

#pragma pack(push, enterHalDramh)
#pragma pack(1)

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------
#define MAX_BYTES   (8)

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------
typedef void (*Printf_t)(Cstr_t fmtStr, ...);

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------
/// Dram type select
typedef enum DramType_t
{
    cDramNone    = 0x00,        ///< None
    cDramDdr3    = 0x13,        ///< Selects DDR3 SDRAM
    cDramDdr4    = 0x14,        ///< Selects DDR4 SDRAM
    cDramDdr5    = 0x15,        ///< Selects DDR5 SDRAM
    cDramLpddr3  = 0x23,        ///< Selects LPDDR3 SDRAM
    cDramLpddr4  = 0x24,        ///< Selects LPDDR4 SDRAM
    cDramLpddr5  = 0x25,        ///< Selects LPDDR5 SDRAM
    cDramLpddr4x = 0x34         ///< Selects LPDDR4x SDRAM
} DramType_t;

// Dram master feature select
typedef enum DramConfigMasterFeature_t
{
    cMasterBurstChop = 0,      ///< Burst-chop in DDR3/DDR4
    cMaster2TMode,             ///< 2T timing ( All command signals (except chip select) are held for 2 clocks on the SDRAM bus )
    cMasterGearDownMode,       ///< DRAM in gear-down mode
    cMasterDllOffMode          ///< DLL-off mode for low frequency operation
} DramConfigMasterFeature_t;

// Dram burst length select
typedef enum DramBurstLength_t
{
    cBurstLength2  = 0x01,     ///< 0001 - Burst length of 2 (only supported for mDDR)
    cBurstLength4  = 0x02,     ///< 0010 - Burst length of 4
    cBurstLength8  = 0x04,     ///< 0100 - Burst length of 8
    cBurstLength16 = 0x08      ///< 1000 - Burst length of 16 (only supported for mDDR, LPDDR2, and LPDDR4)
} DramBurstLength_t;

// Dram DQ bus width select
typedef enum DramDqBusWidth_t
{
    cFullDQBus = 0,            ///< Full DQ bus width
    cHalfDQBus,                ///< Half DQ bus width
    cQuarterDQBus              ///< Quarter DQ bus width
} DramDqBusWidth_t;

// DRAM Logic Active Ranks setting
typedef enum DramLogicActiveRanks_t
{
    cLogicRanksNoStack = 0,    ///< Monolithic (no stack)
    cLogicRanks2HStack,        ///< 2H stack
    cLogicRanks4HStack,        ///< 4H stack
    cLogicRanks8HStack         ///< 8H stack
} DramLogicActiveRanks_t;

// DRAM multiple rank setting
typedef enum DramMultiRank_t
{
    cOneRank   = 0x01,         ///< One rank
    cTwoRanks  = 0x03,         ///< Two ranks
    cFourRanks = 0x0F          ///< Four ranks
} DramMultiRank_t;

// The number of devices to be used in the system
typedef enum DramDeviceNumber_t
{
    cX4Device = 0,             ///<  4 devices used in the system
    cX8Device,                 ///<  8 devices used in the system
    cX16Device,                ///< 16 devices used in the system
    cX32Device                 ///< 32 devices used in the system
} DramDeviceNumber_t ;

// DRAM Operation Mode Status
typedef enum DramOperationModeStatus_t
{
   cOperatingMode = 0,         ///< DRAM operation mode
   cSelfRefreshType,           ///< DRAM Refresh Type
   cSelfRefreshState,          ///< DRAM Refresh State
   cSelfRefreshCam             ///< DRAM self refresh with CAMs not empty
} DramOperationModeStatus_t;

// DRAM operation feature type
typedef enum DramMrFeature_t
{
    cModeRegisterMultiPurposeRegister = 0,   ///< Mode Register operation is MRS or WR/RD for MPR. (only supported for DDR4)
    cModeRegisterPerDramAddress,             ///< Mode Register operation is MRS in PDA mode or not
    cMrSwIntervetionAllow,                   ///< Whether software intervention is allowed before automatic DRAM initialization routine
    cModeRegisterPerBufferAddress            ///< 1: Per Buffer Addressablity, 0: Per Dram Addressablity Mode
} DramMrFeature_t;

// DRAM Mode Register Read Write Direction
typedef enum DramModeRegisterReadWriteType_t
{
    cModeRegisterWrite = 0,    ///< Mode Register Write
    cModeRegisterRead          ///< Mode Register Read
} DramModeRegisterReadWriteType_t;

// The rank to be selected
typedef enum DramModeRegisterRank_t
{
    cSelectRank0       = 0x1,  ///< Select rank 0 only
    cSelectRank1       = 0x2,  ///< Select rank 1 only
    cSelectRank0_2     = 0x5,  ///< Select rank 0 and 2
    cSelectRank1_3     = 0xA,  ///< Select rank 1 and 3
    cSelectRank0_1_2_3 = 0xF   ///< Select rank 0, 1, 2 and 3
} DramModeRegisterRank_t;

// Selection of DRAM Mode Register address to be programmed
typedef enum DramModeRegisterAddr_t
{
    cSelectMR0 = 0,            ///< Mode Register 0
    cSelectMR1,                ///< Mode Register 1
    cSelectMR2,                ///< Mode Register 2
    cSelectMR3,                ///< Mode Register 3
    cSelectMR4,                ///< Mode Register 4
    cSelectMR5,                ///< Mode Register 5
    cSelectMR6,                ///< Mode Register 6
    cSelectMR7                 ///< Mode Register 7
} DramModeRegisterAddr_t;

// DRAM Mode Register status type
typedef enum DramMrRWStatus_t
{
    cSelectMrWriteBusy = 0,         ///< Mode Register busy status
    cSelectPdaDone                  ///< Check Mode Register write operation related to PDA/PBA in proves or completed
} DramMrRWStatus_t;

// Low power feature type selection. See the Value column in the table below.
typedef enum DramLowPowerFatureType_t
{
    cSelfRefresh = 0,               ///< true: The uMCTL2 puts the SDRAM into self-refresh
    cPowerDown,                     ///< true: The uMCTL2 goes into power-down
    cDeepPowerDown,                 ///< true: The uMCTL2 puts the SDRAM into deep power-down mode
    cDfiDramClkDisable,             ///< true: Enable the assertion of DDR PHY (DFI) Dram clock disable
    cMaxPowerSavingMode,            ///< true: The uMCTL2 puts the SDRAM into max power saving mode
    cSelfRefreshSW,                 ///< true: Software Entry to self-refresh
    cStarInSelfrefrsh,              ///< true: Prohibit transition from self-refresh state
    cCamDrainSelfrefresh,           ///< true: CAMs are not empty before entering self refresh
    cLpddr4SelfRefreshAllow,        ///< true: Self Refresh(SR)-Power Down(PD) -> SR -> SR-PD allowed
    cHWLowPowerInterface,           ///< true: Enable the bit of hardware low power interface
    cHWLowPOwerExitIdle             ///< true: Use cactive_in_ddrc pin of the DDR controller (DDRC) to exist from automatic clock stop
} DramLowPowerFatureType_t;

// Type of low power time
typedef enum DramLpTimingType_t
{
    cPowerDownTime = 0,             ///< Idle time of DDRC command channel to have SDRAM enter power down mode.
    cDeepPowerDownTime,             ///< Minimum deep power-down time
    cSelfRefreshTime,               ///< Idle time of DDRC command channel to have SDRAM into self refresh
    cHWLowPowerIdleTime             ///< Hardware idle period
} DramLpTimingType_t;

// Refresh time type
typedef enum DramRefreshTimingType_t
{
    cRefresh_margin = 0,            ///< Threshold of critical refresh or page timer expiring
    cRefresh_to_x1_x32,             ///< The refresh timer has expired at least once since the last refresh
    cRefresh_brust,                 ///< A series of refresh cycles are performed one after another until all the rows have been refreshed
    cRefresh_Timer_0,               ///< Refresh timer start for rank 0 (only present in multi-rank configurations)
    cRefresh_Timer_1,               ///< Refresh timer start for rank 1 (only present in multi-rank configurations)
    cRefresh_Timer_2,               ///< Refresh timer start for rank 2 (only present in multi-rank configurations)
    cRefresh_Timer_3,               ///< Refresh timer start for rank 3 (only present in multi-rank configurations)
    cRefresh_Timer_lr,              ///< Refresh start timer offset for logical ranks (DDR4 3DS only)
    cT_Rfc_Nom_x1_x32,              ///< Average time interval between refreshes per rank (rfc)
    cT_Rfc_Min,                     ///< Minimum time from refresh to refresh or activate
    cT_Rfc_Min_Dlr,                 ///< Minimum time interval between refreshing different logic ranks
    cT_Pbr2pbr                      ///< The interval between per-bank refreshing to per-rank refreshing
} DramRefreshTimingType_t;

// The refresh bank type
typedef enum DramRefreshBankType_t
{
    cSelect_All_Bank_Refresh = 0,   ///< All-bank refresh
    cSelect_Per_Bank_Refresh        ///< Per-bank refresh
} DramRefreshBankType_t;

// Nominal Refresh Register type
typedef enum DramRefreshNominalReg_t
{
    cSelect_x32_Reg = 0,            ///< x32 register values are used
    cSelect_x1_Reg                  ///< x1 register value is used
} DramRefreshNominalReg_t ;

// Type of Mode Register used in DRAM initial setting.
typedef enum DramInitialModeRegisterType_t
{
    cModeRegister1 = 0,             ///< Mode Register 1
    cModeRegister2,                 ///< Mode Register 2
    cModeRegister3,                 ///< Mode Register 3
    cModeRegister11,                ///< Mode Register 11
    cModeRegister12,                ///< Mode Register 12
    cModeRegister13,                ///< Mode Register 13
    cModeRegister14,                ///< Mode Register 14
    cModeRegister22                 ///< Mode Register 22
} DramInitialModeRegisterType_t ;

// Type of the DRAM operation time interval setting on power-on initial sequence.
typedef enum DramInitialTimingType_t
{
    cPost_Cke_x1024 = 0,            ///< The number of cycles to wait after driving CKE high to start the SDRAM initial sequence
    cPre_Cke_x1024,                 ///< The number of cycles to wait after RESET_n de-assertion until CKE is registered HIGH to start the SDRAM initial sequence
    cMin_Stable_Clock_x1,           ///< The time to wait for clock stable after the first CKE High
    cDram_Rstn_x1024,               ///< The number of cycles to assert SDRAM reset signal during initial sequence
    cIdle_Ater_Reset_x32,           ///< The idle time after the reset command
    cPre_Ocd_x32,                   ///< The wait period before driving the OCD Complete command to SDRAM
    cDev_Zqinit_x32,                ///< ZQ initial calibration
    cMax_Auto_Init_x1024            ///< The maximum duration of the automatic initialization
} DramInitialTimingType_t;

// Initial routine skip type selection.
typedef enum DramInitialSkipType_t
{
    cSDRAM_Init_After_PowerUp = 0,     ///< SDRAM initial routine is run after power-up
    cSDRAM_Skip_Init_Normal_mode,      ///< SDRAM initial routine is skipped after power-up, and started up in normal mode
    cSDRAM_Skip_Init_SelfRefresh_mode  ///< SDRAM initial routine is skipped after power-up, and started up in self-refresh mode
} DramInitialSkipType_t;

/// Enter & Exit Self-Refresh Mode
typedef enum SelfRefreshMode_t
{
    cSelfRefreshEnter = 1,             ///< Enter Self-Refresh mode
    cSelfRefreshExit                   ///< Exit Self-Refresh mode
} SelfRefreshMode_t;

/// DRAM Mode Definition
typedef enum DramPowerMode_t
{
    cDramPmActive       =  1,          ///< DRAM active mode - highest power consumption state
    cDramPmSelfRefresh  =  2,          ///< DRAM Self refresh mode
    cDramPmDeepSleep    = 15           ///< Deep sleep mode - lowest power consumption state
} DramPowerMode_t;

/// DRAM ECC mode indicator
typedef enum DramEccMode_t
{
    cDramEccDisable         = 0x00,    ///< Disabled ECC engine.
    cDramEccEnableSecDec    = 0x04,    ///< Enabled ECC engine with SEC/DED over 1 beat mode.
    cDramEccEnableAdvanced  = 0x05     ///< Enabled ECC engine with advanced ECC X4/X8 mode.
} DramEccMode_t;

/// SRAM ECC error type
typedef enum SramEccErrorType_t
{
    cSramEccSingleErrorWdataram0     = 0,           ///< Sram ecc single error for Wdataram0
    cSramEccDoubleErrorWdataram0,                   ///< Sram ecc double error for Wdataram0
    cSramEccSingleErrorRrbram0,                     ///< Sram ecc single error for Rrbram0
    cSramEccDoubleErrorRrbram0,                     ///< Sram ecc double error for Rrbram0
    cSramEccSingleErrorRrbram1,                     ///< Sram ecc single error for Rrbram1
    cSramEccDoubleErrorRrbram1,                     ///< Sram ecc double error for Rrbram1
    cSramEccSingleErrorRrbram2,                     ///< Sram ecc single error for Rrbram2
    cSramEccDoubleErrorRrbram2,                     ///< Sram ecc double error for Rrbram2
    cSramEccSingleErrorRrbram3,                     ///< Sram ecc single error for Rrbram3
    cSramEccDoubleErrorRrbram3,                     ///< Sram ecc double error for Rrbram3
    cSramEccSingleErrorRrbram4,                     ///< Sram ecc single error for Rrbram4
    cSramEccDoubleErrorRrbram4,                     ///< Sram ecc double error for Rrbram4
    cSramEccSingleErrorRrbram5,                     ///< Sram ecc single error for Rrbram5
    cSramEccDoubleErrorRrbram5                      ///< Sram ecc double error for Rrbram5
} SramEccErrorType_t;

typedef enum DramRefreshRate_t
{
    cDramRefreshFixed_1x     = 0x000,
    cDramRefreshFixed_2x     = 0x001,
    cDramRefreshFixed_4x     = 0x002,
    cDramRefresh_OnTheFly_2x = 0x005,
    cDramRefresh_OnTheFly_4x = 0x006
}DramRefreshRate_t;

/// Read/Write operation
typedef enum RwOperation_t
{
    cRead = 0,     ///< Read
    cWrite         ///< Write
} RwOperation_t;

/// Odt operation
typedef enum OdtOperation_t
{
    cHold = 0,     ///< Odt hold
    cDelay         ///< Odt delay
} OdtOperation_t;

/// The timing to issue ZQ calibration long command
typedef enum ZqCaliLongSend_t
{
    cSelfRefresExit = 0,      ///< Issues ZQ calibration long command at self refresh exits
    cMaxPowerSavingExit       ///< Issues ZQ calibration long command at max power saving exits
} ZqCaliLongSend_t;

/// Rank number
typedef enum RankNum_t
{
    cRank0 = 0,    ///< Rank 0
    cRank1,        ///< Rank 1
    cRank2,        ///< Rank 2
    cRank3,        ///< Rank 3
} RankNum_t;

typedef enum Dram_Vendor_t
{
    UNKNOWN = 0,
    MICRON = 1,
    HYNIX = 2,
    SAMSUNG = 3,
} Dram_Vendor_t;

typedef struct Dram_DllPointResult_t
{
    uint16_t vref;
    uint16_t phSel;
} Dram_DllPointResult_t;

typedef struct Dram_DllByteResult_t
{
    Dram_DllPointResult_t upper;
    Dram_DllPointResult_t lower;
    Dram_DllPointResult_t left;
    Dram_DllPointResult_t right;
} Dram_DllByteResult_t;

typedef struct Dram_DllResult_t
{
    Dram_DllByteResult_t byteResult[8];
} Dram_DllResult_t;

//*FDCT Strip* Remove contents above!
/// Dram parameter configuration header information
typedef struct DramParamHeader_t
{
    uint32_t signature;     ///< DDR parameter signature

    uint8_t name[16];       ///< Name of the Dram
    uint8_t type[8];        ///< Dram type (DDR3, LPDDR3, DDR4, LPDDR4)
    uint8_t vender[16];     ///< The Vender of Dram
    uint32_t size;          ///< Dram module size(MB)
    uint32_t freq;          ///< Frequency of TBG providing frequency for DDR
    uint32_t vendor;        ///< vendor.

    uint32_t len;           ///< Number of setting entries.
    uint32_t checksum;      ///< Checksum
} DramParamHeader_t;
COMPILE_ASSERT((sizeof(DramParamHeader_t) == 64), "DramParamHeader_t shall be 64 bytes size");

typedef struct ATTR_PACKED DramParamEntry_t
{
    uint8_t action;
    uint32_t addr;          ///< Register address
    uint32_t data;          ///< Register value
} DramParamEntry_t;
COMPILE_ASSERT((sizeof(DramParamEntry_t) == 9), "DramParamEntry_t shall be 9 bytes size");

typedef struct ATTR_PACKED DramParamTable_t
{
    DramParamHeader_t hdr;       ///< Dram settings header
    DramParamEntry_t entry[430]; ///< Table for register settings or operations
} DramParamTable_t;
COMPILE_ASSERT(((sizeof(DramParamEntry_t) * 430 + sizeof(DramParamHeader_t)) == 3934), "DramParamTable_t shall be 3934 bytes size");
//*FDCT Strip* Remove contents below!

/// Dram Ecc inject information
typedef struct DramEccInject_t
{
    uint32_t errBits : 1;    ///< Number of bit to inject error,  0: 2-bit, 1: 1-bit
    uint32_t rank : 2;       ///< Rank address for ECC poisoning
    uint32_t chipId : 2;     ///< Chip ID for ECC poisoning (Note: DDR4 3DS only, otherwise, set to 0)
    uint32_t column : 12;    ///< Column address for for ECC poisoning
    uint32_t bankGroup : 2;  ///< Bank group for ECC poisoning
    uint32_t bank : 3;       ///< Bank address for ECC poisoning
    uint32_t rsvd1 : 10;     ///< reserved
    uint32_t row : 18;       ///< Row address for ECC poisoning
    uint32_t rsvd2 : 14;     ///< reserved
} DramEccInject_t;
COMPILE_ASSERT((sizeof(DramEccInject_t) == 8), "DramEccInject_t shall be 8 bytes size");

/// Dram Ecc Syndrome information
typedef struct DramEccSyndromeInfo_t
{
    uint64_t data;           ///< 64 data bits
    uint32_t check;          ///< 8 Ecc check bits
} DramEccSyndromeInfo_t;
COMPILE_ASSERT((sizeof(DramEccSyndromeInfo_t) == 12), "DramEccSyndromeInfo_t shall be 12 bytes size");

/// Dram Ecc bits corrected information
typedef struct DramEccCorrectInfo_t
{
    uint64_t data;           ///< 64 data bits
    uint8_t check;           ///< 8 Ecc check bits
    uint8_t bitNum;          ///< Number of bits be corrected
} DramEccCorrectInfo_t;
COMPILE_ASSERT((sizeof(DramEccCorrectInfo_t) == 10), "DramEccCorrectInfo_t shall be 10 bytes size");

typedef union DramEccInfo_t
{
    struct
    {
        uint64_t address;                     ///< [61:60]: CID, [57:56]: bank group, [50:48]: bank, [43:32]: column, [25:24]: rank, [17:0]: row
        uint16_t errCnt;                      ///< Error count
        DramEccSyndromeInfo_t syndromeInfo;   ///< Dram Ecc Syndrome information
        DramEccCorrectInfo_t correctInfo;     ///< Dram Ecc bits corrected information
    } correct;

    struct
    {
        uint64_t address;                     ///< [61:60]: CID, [57:56]: bank group, [50:48]: bank, [43:32]: column, [25:24]: rank, [17:0]: row
        uint16_t errCnt;                      ///< Error count
        DramEccSyndromeInfo_t syndromeInfo;   ///< Dram Ecc Syndrome information
        uint8_t rsvd[10];                     ///< Reserved
    } unCorrect;
} DramEccInfo_t;
COMPILE_ASSERT((sizeof(DramEccInfo_t) == 32), "DramEccInfo_t shall be 32 bytes size");

/// DRAM eye diagram payload definition
typedef struct DramEyeDiagram_t
{
    uint16_t*   pEyeDiagram;                 ///< Payload of all eye diagrams, including read and write eye.
    uint32_t    eyeDiagramOffset;           ///< Offset of eye diagram array.
    uint32_t    sizeOfTotalDiagram;         ///< Size of eye diagram payload
    uint8_t     numDiagram;                 ///< Number of eye diagrams. If ECC is enabled, read eye should have 8(all byte lane) + 1(ECC byte) graphs
    uint8_t     xAxisMaximumRange;          ///< Range of x axis in a graph
    uint8_t     yAxisMaximumRange;          ///< Range of y axis in a graph
    uint8_t     reservedByte;               ///< Reserved byte for future implementation
} DramEyeDiagram_t;

/// @brief DDR Vref range
typedef enum VrefRange_t
{
    cVrefRange0 = 0,                          ///< VREF ranges from 15.0% to 44.9%
    cVrefRange1                               ///< VREF ranges from 32.9% to 62.9%
} VrefRange_t;

/// DRAM VREF training range definition
typedef struct DramVrefRange_t
{
    uint8_t     range0Start;            ///<
    uint8_t     range0End;              ///<
    uint8_t     range1Start;            ///<
    uint8_t     range1End;              ///<
} DramVrefRange_t;

/// DRAM training range definition of phase/DQC
typedef struct DramPhaseRange_t
{
    uint8_t     phaseStart;             ///<
    uint8_t     phaseEnd;               ///<
    uint8_t     stepSize;               ///<
    uint8_t     reservedByte;           ///<
} DramPhaseRange_t;

/// DRAM training range structure
typedef struct DramCalibrationRange_t
{
    DramVrefRange_t     vrefSetting;               ///< Reserved byte for future implementation
    DramPhaseRange_t    phaseSetting;
} DramCalibrationRange_t;
typedef struct DPDramInfo_t
{
    uint32_t freq_mhz;
    uint32_t ddr_type;
    uint32_t ddr_size;
    uint32_t burst_rdwr;
    uint32_t active_ranks;
    uint32_t device_config;
    uint32_t selfref_to_x32;
    uint32_t selfref_en;
    uint32_t powerDown_en;
    uint32_t deepPowerDown_en;
    uint32_t mr0_init;
    uint32_t mr1_init;
    uint32_t mr2_init;
    uint32_t mr3_init;
    uint32_t mr4_init;
    uint32_t mr5_init;
    uint32_t mr6_init;
    uint32_t idle_after_reset_x32;
    uint32_t min_stable_clock_x1;
    uint32_t max_rank_rd;
    uint32_t diff_rank_rd_gap;
    uint32_t diff_rank_wr_gap;
    uint32_t max_rank_wr;
    uint32_t ras_min;
    uint32_t ras_max;
    uint32_t faw;
    uint32_t wr2pre;
    uint32_t t_rc;
    uint32_t rd2pre;
    uint32_t t_xp;
    uint32_t wr2rd;
    uint32_t rd2wr;
    uint32_t readlatency;
    uint32_t writelatency;
    uint32_t t_mod;
    uint32_t t_mrd;
    uint32_t t_mrw;
    uint32_t t_rp;
    uint32_t t_rrd;
    uint32_t t_ccd;
    uint32_t t_cke;
    uint32_t t_rcd;
    uint32_t t_ckesr;
    uint32_t t_cksre;
    uint32_t t_cksrx;
    uint32_t t_ckcsx;
    uint32_t t_ckdpdx;
    uint32_t t_ckdpde;
    uint32_t t_ckpdx;
    uint32_t t_ckpde;
    uint32_t wr2rd_s;
    uint32_t t_rrd_s;
    uint32_t t_ccd_s;
    uint32_t tgear_hold;
    uint32_t tgear_setup;
    uint32_t tcmd_gear;
    uint32_t tsync_gear;
    uint32_t t_ckmpe;
    uint32_t t_mpx_s;
    uint32_t t_mpx_lh;
    uint32_t t_mrd_pda;
    uint32_t t_cmdcke;
    uint32_t t_wr_mpr;
    uint32_t t_ppd;
    uint32_t t_ccd_mw;
    uint32_t dfi_tphy_wrlat;
    uint32_t addrmap_cs_bit0;
    uint32_t addrmap_cs_bit1;
    uint32_t addrmap_bank_b0;
    uint32_t addrmap_bank_b1;
    uint32_t addrmap_bank_b2;
    uint32_t addrmap_col_b2;
    uint32_t addrmap_col_b3;
    uint32_t addrmap_col_b4;
    uint32_t addrmap_col_b5;
    uint32_t addrmap_col_b6;
    uint32_t addrmap_col_b7;
    uint32_t addrmap_col_b8;
    uint32_t addrmap_col_b9;
    uint32_t addrmap_col_b10;
    uint32_t addrmap_col_b11;
    uint32_t addrmap_row_b0;
    uint32_t addrmap_row_b1;
    uint32_t addrmap_row_b2_10;
    uint32_t addrmap_row_b11;
    uint32_t addrmap_row_b12;
    uint32_t addrmap_row_b13;
    uint32_t addrmap_row_b14;
    uint32_t addrmap_row_b15;
    uint32_t addrmap_row_b16;
    uint32_t addrmap_row_b17;
    uint32_t addrmap_bg_b0;
    uint32_t addrmap_bg_b1;
    uint32_t addrmap_row_b10;
    uint32_t rd_odt_delay;
    uint32_t rd_odt_hold;
    uint32_t wr_odt_delay;
    uint32_t wr_odt_hold;
    uint32_t rank0_wr_odt;
    uint32_t rank0_rd_odt;
    uint32_t rank1_wr_odt;
    uint32_t rank1_rd_odt;
    uint32_t rank2_wr_odt;
    uint32_t rank2_rd_odt;
    uint32_t rank3_wr_odt;
    uint32_t rank3_rd_odt;
    uint32_t vdac_vref_rnge;
    uint32_t vdac_vref_ctrl;
    uint32_t dq_zptrm;
    uint32_t dq_zntrm;
    uint32_t dq_zpdrv;
    uint32_t dq_zndrv;
    uint32_t ck_zpdrv;
    uint32_t ck_zndrv;
    uint32_t adcm_zptrm;
    uint32_t adcm_zntrm;
    uint32_t adcm_zpdrv;
    uint32_t adcm_zndrv;
    uint32_t plla_kvco;
    uint32_t plla_clkout_se_div_sel;
}DPDramInfo_t;

typedef union
{
    uint32_t all;              
    struct
    {
        uint32_t DQN_WDQ0; //10120320h
        uint32_t DQN_WDQ2; //10120324h
        uint32_t DQN_WDQ4; //10120328h
        uint32_t DQN_WDQ6; //1012032Ch
        uint32_t DQN_WDM;  //10120330h
    } b;
} HalByte_WriteDelay_t;

typedef struct 
{
    uint32_t clock;
    uint32_t vendor[4];
    uint32_t timingmode;
    uint32_t CAwindows;
    uint32_t DPHY_CK0_DELAY;
    uint32_t DPHY_CK1_DELAY;
    uint32_t DPHY_AD0_DELAY;

    uint32_t DPHY_CA0_DELAY;
    uint32_t DPHY_CA1_DELAY;
    uint32_t DPHY_CA2_DELAY;
    uint32_t DPHY_CA3_DELAY;
    uint32_t DPHY_CA4_DELAY;

    uint32_t DPHY_QS0_DELAY;
    uint32_t DPHY_QS1_DELAY;
    uint32_t DPHY_QS2_DELAY;
    uint32_t DPHY_QS3_DELAY;
    uint32_t DPHY_QS4_DELAY;

    uint32_t DPHY_VERF_CTRL0;
    uint32_t DPHY_APB;
    uint32_t DPHY_VERF_CTRL3;

    uint32_t DPHY_DLL0;
    uint32_t DPHY_DLL1;
    uint32_t DPHY_DLL2;
    uint32_t DPHY_DLL3;
    uint32_t DPHY_DLL4;
    
    HalByte_WriteDelay_t byte[9];
} HalDFIData_t;

typedef struct 
{
    uint32_t ECC_ADDR_HIGH;
    uint32_t ECC_ADDR_LOW;
    uint32_t ECC_ADDR_TYPE;  //0: Dram, 1: Sram
    uint32_t ECC_ERROR_TYPE; //0: 1bit error, 1: 2bit error
} ECC_OCCURRED_ADDR_t;

#pragma pack(1)
typedef struct 
{
    uint32_t clock;
    uint32_t vendor;
    uint32_t size;
    uint32_t timingmode;

    uint32_t DPHY_QS0_DELAY;            //0x10128160
    uint32_t DPHY_QS1_DELAY;            //0x10128164
    uint32_t DPHY_QS2_DELAY;            //0x10128168
    uint32_t DPHY_QS3_DELAY;            //0x1012816C
    uint32_t DPHY_QS4_DELAY;            //0x10128170

    uint32_t DPHY_VERF_CTRL0;           //0x101280CC
    uint32_t DPHY_APB;                  //0x101280F0
    uint32_t DPHY_VERF_CTRL3;           //0x101280FC

    uint32_t DPHY_DLL0;                 //0x10128100
    uint32_t DPHY_DLL1;                 //0x10128104
    uint32_t DPHY_DLL2;                 //0x10128108
    uint32_t DPHY_DLL3;                 //0x1012810C
    uint32_t DPHY_DLL4;                 //0x10128110
    
    uint32_t Byte_DQN_WDQ0[9];          //0x10120320

    uint32_t MSTR;                      //0x11000000
    uint32_t INIT3;                     //0x110000DC
    uint32_t INIT4;                     //0x110000E0
    uint32_t INIT6;                     //0x110000E8
    uint32_t DPHY_DQS_PAD_CTRL2;        //0x10128014
    uint32_t DPHY_CK_PAD_CTRL2;         //0x10128024
    uint32_t DPHY_ADCM_PAD_CTRL2;       //0x10128034
    uint32_t DPHY_CK0_DELAY_CTRL;       //0x10128230

}DED_TrainingData_t;
#pragma pack()

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

/**
 *  @brief Configure Ddr phy and control by using initialization parameter.
 *
 *  @param[in]  pData         Ddr initialization parameters
 *  @return     Error_t       cEcNoError: Ddr init successful
 *                            cEcError: Ddr init fail
 *                            cEcInvalidParameter: Input pointer is null
 */
Error_t HalDram_ConfigurePhyAndCtrl(DramParamTable_t const* pData, uint32_t rowAddressBit, uint32_t rankSet);

/**
 *  @brief Ddr parameter verify.
 *
 *  @param[in]  pData         the pointer of the Ddr paramter table.
 *  @return     Error_t       cEcNoError: if verified success
 *                            cEcError: if verified failed
 *                            cEcInvalidParameter: Input pointer is null
 */
Error_t HalDram_VerifyParam(uint32_t *pData);

/**
 *  @brief Ddr Self Refresh enter and exit process.
 *
 *  @param[in]  powDownMode   Power down mode
 *  @return     Error_t       cEcNoError: if execute success
 *                            cEcError: if execute failed
 */
Error_t HalDram_SelfRefresh(SelfRefreshMode_t powDownMode);

/**
 *  @brief DRAM ECC Enable/Disable
 *
 *  @param[in]  mode                ECC mode indicator.
 *  @param[in]  corErrorInterrupt   Enable correctable error interrupt.
 *  @param[in]  corErrorInterrupt   Enable uncorrectable error interrupt.
 */
void HalDram_EnableEcc(DramEccMode_t mode, bool corErrorInterrupt, bool uncErrorInterrupt);

/**
 *  @brief Enables or disables DRAM ECC scrubbing
 *
 *  @param[in]  enable       Enable scrubbing if true, disable scrubbing if false.
 *  @return     Error_t      cEcNoError: no error
 *                           cEcError: setting error
 */
Error_t HalDram_EnableEccScrub(bool enable);

/**
 *  @brief Reset DRAM ECC engine
 */
void HalDram_ResetEcc(bool isClrErrCnt);

/**
 *  @brief      Enter QuasiDynamic program State
 *  @param[in]  NULL
 *  @param[out] Error_t
 *            cEcNoError     : Set QuasiDynamic programable state success
 *            cEcAssertFail  : Internel logic erro
 *            cEcTimeOut     : Wait port /pipeline idle timeout
 */
Error_t HalDram_EnterQuasiDynamicState(void);

/**
 *  @brief      Exit QuasiDynamic program State
 *  @param[in]  NULL
 *  @param[out] Error_t
 *              cEcNoError  : Exit QuasiDynamic programe State successful
 *              cEcTimeOut  : Wait Sw done ack timeout
 */
Error_t HalDram_ExitQuasiDynamicState(void);

/**
 *  @brief Enables or disables DRAM ECC error injection
 *
 *  @param[in]  injectInfo   ECC error inject info.
 *  @param[in]  enable       Error inject enable or disable.
 *  @return     Error_t      cEcNoError: no error
 *                           cEcError: setting error
 */
Error_t HalDram_InjectEccError(DramEccInject_t injectInfo, bool enable);

/**
 *  @brief Gets DRAM ECC 1-bit or 2-bit error information
 *
 *  @param[in]  isCorrError  Correctable error (One bit error) if true, Uncorrectable error if false.
 *  @param[out] pEccInfo     Ecc information
 *  @return     Error_t      cEcNoError: no error
 *                           cEcError: buffer null error
 */
Error_t HalDram_GetEccErrorInfo(bool isCorrError, DramEccInfo_t* pEccInfo,uint8_t printLog);

/**
 *  @brief Enable SRAM ECC Interrupt
 *
 *  @param[in]  corErrorInterrupt   Enable correctable error interrupt.
 *  @param[in]  uncErrorInterrupt   Enable uncorrectable error interrupt.
 */
void HalDram_EnableSramEccInterrupt(bool corErrorInterrupt, bool uncErrorInterrupt);

/**
 *  @brief Get Sram Ecc Error Information
 *
 *  @return     The value of sram ecc error info.
 *
 *              bit[0] SRAM ECC 1bit error status wdataram
 *              bit[1] SRAM ECC 2bit error status wdataram
 *              bit[2] SRAM ECC 1bit error status rrbram0
 *              bit[3] SRAM ECC 2bit error status rrbram0
 *              bit[4] SRAM ECC 1bit error status rrbram1
 *              bit[5] SRAM ECC 2bit error status rrbram1
 *              bit[6] SRAM ECC 1bit error status rrbram2
 *              bit[7] SRAM ECC 2bit error status rrbram2
 *              bit[8] SRAM ECC 1bit error status rrbram3
 *              bit[9] SRAM ECC 2bit error status rrbram3
 *              bit[10] SRAM ECC 1bit error status rrbram4
 *              bit[11] SRAM ECC 2bit error status rrbram4
 *              bit[12] SRAM ECC 1bit error status rrbram5
 *              bit[13] SRAM ECC 2bit error status rrbram5
 *              bit[31:14] RSVD
 */
uint32_t HalDram_GetSramEccErrorInfo(void);

/**
 *  @brief Clear Sram Ecc Error Info
 *
 *  @param[in]  ErrBitMask   Bits need clear in sram ecc error info.
 */
void HalDram_ClearSramEccErrorInfo(uint32_t ErrBitMask);

/**
 *  @brief Get Sram Ecc Error Address
 *
 *  @param[in]  sramEccErrorType   sram ecc error type.
 *  @return     The value of sram ecc error address.
 */
uint32_t HalDram_GetSramEccErrorAddress(SramEccErrorType_t sramEccErrorType);

/**
 *  @brief Inject Sram Ecc Error
 *
 *  @param[in]  injectUnc   false: inject 1-bit ecc error
 *                          true: inject 2-bit ecc error
 */
void HalDram_InjectSramEccError(bool injectUnc);

// /**
//  *  @brief Enables or disables DRAM CRC, C/A parity
//  *         Note: only support DDR4
//  *
//  *  @param[in]  enableParity  Enable C/A parity.
//  *  @param[in]  enableCrc     Enable CRC.
//  *  @param[in]  crcIncreaseDm Enable CRC calculation includes DM signal.
//  */
// void HalDram_EnableCrcParity(bool enableParity, bool enableCrc, bool crcIncreaseDm);

/**
 *  @brief Resets DRAM CRC, C/A parity engine
 */
void HalDram_ResetCrcParity(void);

/**
 *  @brief Gets DRAM CRC, C/A parity error count value
 *
 *  @return     The RAM CRC parity statistic error count.
 */
uint32_t HalDram_GetCrcParityErrorCount(void);

/**
 *  @brief Checks DRAM CRC, C/A parity error or not.
 *
 *  @return     True when the CRC parity error occurs, false otherwise.
 */
bool HalDram_IsCrcParityError(void);

/**
 *  @brief Configures initial ZQ Cycle which performs the initial ZQ calibration during the power-up initialization sequence
 *
 *  @param[in]  value         ZQ calibration cycle, it's 0-based, range is 0~255 (8 bits).
 */
void HalDram_ConfigInitZqCycle(uint32_t value);

/**
 *  @brief Enables or disables auto generate ZQCS/MPC(ZQ calibration) commands
 *
 *  @param[in]  enable     True : internally generate ZQCS/MPC(ZQ calibration) commands
 *                         False: disable uMCTL2 generation of ZQCS/MPC(ZQ calibration) command.
 *  @param[in]  interval   Interval to generate ZQCS/MPC(ZQ calibration) commands, it's 0-based, range is 0~1048575 (20 bits)
 */
void HalDram_EnableZqAuto(bool enable, uint32_t interval);

/**
 *  @brief Configures ZQ reset cycle
 *         Note: only support LPDDR2/LPDDR3/LPDDR4
 *
 *  @param[in]  nopCycle      Number of DFI clock cycles of NOP required after a ZQ Reset command is issued to SDRAM
 *                            it's 0-based, range is 0~1023 (10 bits).
 *  @return     Error_t       cEcNoError: no error
 *                            cEcError: setting error, ZQ reset signal is busy
 */
Error_t HalDram_ConfigResetZqCycle(uint32_t nopCycle);

/**
 *  @brief Checks ZQ reset signal is busy or not
 *
 *  @return     True when the ZQ reset signal is busy, false otherwise.
 */
bool HalDram_IsZqResetBusy(void);

/**
 *  @brief Configures NOP cycle count of ZQ calibration short command
 *
 *  @param[in]  nopCycle      Number of DFI clock cycles of NOP required after a ZQ calibration short command is issued to SDRAM
 *                            it's 0-based, range is 0~1023 (10 bits).
 */
void HalDram_ConfigZqCalibrShortNop(uint32_t nopCycle);

/**
 *  @brief Configures to issue ZQ calibration long command at certain timing
 *
 *  @param[in]  issueTime      The time to issue Zq calibration long command
 *  @param[in]  enable         True : Enable issuing of ZQCL (Zq calibration long) command
 *                             False: Disable issuing of ZQCL (Zq calibration long) command
 *  @param[in]  nopCycle       Number of DFI clock cycles of NOP required after a ZQ calibration long command is issued to SDRAM
 *                             it's 0-based, range is 0~2047 (11 bits).
 */
void HalDram_ConfigZqCalibrLong(ZqCaliLongSend_t issueTime, bool enable, uint32_t nopCycle);

/**
 *  @brief Enables or disables to share ZQ resistor between ranks.
 *
 *  @param[in]  share         True : ZQ resistor is shared between ranks
 *                            False: ZQ resistor is not shared between ranks
 */
void HalDram_EnableZqResistorShare(bool share);

/**
 *  @brief Configures DFI PHY clock cycles to hold/delay ODT for a read/write command
 *
 *  @param[in]  odtOp         Odt operation indicator.
 *  @param[in]  rwOp          Read/write operation indicator.
 *  @param[in]  value         Value to be set, it's 0-based.
 *                            For cHold ,the range is 0~15 (4 bits). For cDelay ,the range is 0~31 (5 bits).
 */
void HalDram_SetOdtDelayHoldValue(OdtOperation_t odtOp, RwOperation_t rwOp, uint32_t value);

/**
 *  @brief Configures ODT setting of ranks
 *
 *  @param[in]  mode          Read/write mode indicator.
 *  @param[in]  num           Rank indicator.
 *  @param[in]  value         Value to be set, it's 0-based, range is 0~15 (4 bits).
 */
void HalDram_SetOdtRankValue(RwOperation_t mode, RankNum_t num, uint32_t value);

/**
 *   @brief Config DRAM type
 *
 *   @param[in]  dramType   Select SDRAM DDR3/LPDDR2/LPDDR3/DDR4/LPDDR4 type
 */
void HalDram_ConfigDramType(DramType_t dramType);

/**
 *   @brief Get DRAM type
 *
 *   @param[in] void
 *
 *   @return    dramType   Select SDRAM DDR3/LPDDR2/LPDDR3/DDR4/LPDDR4 type
 */
DramType_t HalDram_GetDramType(void);

/**
 *   @brief Config DRAM master feature
 *
 *   @param[in]  cMasterBurstChop
 *                   Enable burst-chop (BC4 or 8 on-the-fly) in DDR3/DDR4
 *   @param[in]  cMaster2TMode
 *                   1:  Enable for 2T timing
 *                   0: Disable for 1T timing
 *   @param[in]  cMasterGearDownMode
 *                   1:  Enable for DRAM in geardown mode
 *                   0: Disable for DRAM in normal mode
 *   @param[in]  cMasterDllOffMode
 *                   1:  Enable for DLL - off mode for low frequency operation
 *                   0: Disable for DLL - on mode for normal frequency operation
 */
void HalDram_ConfigMasterFeature(DramConfigMasterFeature_t masterFeature, bool enable);

/**
 *   @brief Config DRAM burst length
 *
 *   @param[in]  burstLength   Config DRAM burst length
 */
void HalDram_ConfigBustLength(DramBurstLength_t burstLength);

/**
 *   @brief Config DRAM DQ bus width
 *
 *   @param[in]  dqBusWidth   Full/Half/Quarter DQ bus width to SDRAM
**/
void HalDram_ConfigDqBusWidth(DramDqBusWidth_t dqBusWidth);

/**
 *   @brief Configures DRAM number of logic ranks for DDR4 3DS
 *
 *   @param[in]  activeLogicRanks   DRAM Logic Active Ranks Setting
 */
void HalDram_ConfigActiveLogicRanks(DramLogicActiveRanks_t activeLogicRanks);

/**
 *   @brief Configures DRAM multiple rank setting
 *
 *   @param[in]  multiRank          DRAM multiple rank setting
 */
void HalDram_ConfigActiveRanks(DramMultiRank_t multiRank);

/**
 *   @brief Config DRAM device num used in the system
 *
 *   @param[in]  deviceNumber       The number of devices to be used in the system
 */
void HalDram_ConfigDeviceNumber(DramDeviceNumber_t deviceNumber);

/**
 *   @brief Get DRAM operation mode status
 *
 *   @param[in]  cOperatingMode     DRAM operation mode
 *   @return      000 - Init
 *                001 - Normal
 *                010 - Power-down
 *                011 - Selfrefresh/Selfrefresh power down
 *                1xx - Deep powerdown/Max Power Saving mode
 *
 *   @param[in]  cSelfRefreshType   DRAM Refresh Type
 *   @return      00 - SDRAM is not in selfrefresh
 *                01 - SDRAM is in selfrefresh, which is caused by PHY Master Request
 *                10 - SDRAM is in selfrefresh, caused by HW Low Power interface
 *                11 - SDRAM is in selfrefresh, caused by auto selfrefresh only
 *
 *   @param[in]  cSelfRefreshState   DRAM Refresh State
 *   @return      00 - SDRAM is not in selfrefresh
 *                01 - Self-refresh 1
 *                10 - Self-refresh power done
 *                11 - Self-refresh 2
 *
 *   @param[in]  cSelfRefreshCam     DRAM self refresh with CAMs not empty
 *                1  - Self-refresh is entered bu CAMs are not drained
 */
uint32_t HalDram_GetDramOperationModeStatus(DramOperationModeStatus_t operationModeStatus);

/**
 *   @brief Configures DRAM operation features.
 *
 *   @param[in]  cModeRegisterMultiPurposeRegister
 *   @param[in]  enable          1 - WR/RD for MPR (Multi-purpose Register)
 *                               0 - MRS (Mode register set)
 *
 *   @param[in]  cModeRegisterPerDramAddress
 *   @param[in]  enable          1 - WR/RD for MPR (Multi-purpose Register)
 *                               0 - MRS (Mode register set)
 *
 *   @param[in]  cMrSwIntervetionAllow
 *   @param[in]  enable          1 - Software intervention is allowed
 *                               0 - Software intervention is not allowed
 *
 *   @param[in]  cModeRegisterPerBufferAddress
 *   @param[in]  enable          1 - Per Buffer Addressability mode
 *                               0 - Per   DRAM Addressability mode
 */
void HalDram_ConfigModeRegisterFeature(DramMrFeature_t moderegisterFeature, bool enable);

/**
 *   @brief Configures the Mode Register operation to be read or write
 *
 *   @param[in]  moderegisterReadWriteDirection  1 - Mode Register Read
 *                                               0 - Mode Register Write
**/
void HalDram_ConfigModeRegisterReadWriteDirection(DramModeRegisterReadWriteType_t moderegisterReadWriteDirection);

/**
 *   @brief Configures Mode Register to select the rank
 *
 *   @param[in]  moderegisterRank   The rank to be selected.
 *
 *   @Note       Do not enable simultaneously
 */
void HalDram_ConfigModeRegisterRank(DramModeRegisterRank_t moderegisterRank);

/**
 *   @brief Configure Mode Register to set Chip ID value for Read/Write command during MPR access (DDR3 3DS)
 *
 *   @param[in]  value   Chip ID value.
 */
void HalDram_ConfigModeRegisterCid(uint8_t value);

/**
 *   @brief Selects the devices which MRS command is applied to.
 *
 *   @param[in]  value    Each bit is associated with one device. For example, bit[0] corresponds to Device 0, bit[1] to Device 1 and so on
 */
void HalDram_ConfigModeRegisterDeviceSelect(uint32_t value);

/**
 *   @brief Program Mode Register at the memory address to which the data to be stored
 *
 *   @param[in]  mrAddr   select mode register address
 *   @param[in]  value    Selection of DRAM Mode Register address to be programmed
 */
void HalDram_SetModeRegisterAddrAndData(DramModeRegisterAddr_t mrAddr, uint32_t value);

/**
 *   @brief Triggers to the Read/Write operations on the Mode Registers
 */
void HalDram_SetModeRegisterReadWriteTrigger(void);

/**
 *   @brief Get the Mode Register status
 *
 *   @return  Select cSelectPdaDone
 *                0 - Indicates that Mode Register write operation related to PDA/PBA is in progress or has not started yet
 *                1 - Indicates that mode register write operation related to PDA/PBA has completed
 *
 *   @return  Select cSelectMrWriteBusy
 *                0 - Indicates that the SOC can initiate a mode register write operation
 *                1 - Indicates that the mode register write operation is in progress
 */
uint32_t HalDram_GetModeRegisterStatus(DramMrRWStatus_t mrStatusType);

/**
 *   @brief Config DRAM Low Power Feature
 *
 *   @param[in]  lpFeatureType          Select Low Power Mode
 *   @param[in]  enable                 enable/disable
 */
void HalDram_ConfigLowPwrFeature(DramLowPowerFatureType_t lpFeatureType, bool enable);

/**
 *   @brief Configures the low power time of features
 *
 *   @param[in]  lpTimingType              Type of low power time
 *   @param[in]  value                     Number of DDR PHY Interface (DFI) clock cycles
 */
void HalDram_ConfigLowPowerTiming(DramLpTimingType_t lpTimingType, uint16_t value);

/**
 *   @brief Configures the refresh time
 *
 *   @param[in]  refreshTimeType           Refresh time type
 *   @param[in]  value                     Number of DDR PHY Interface (DFI) clock cycles
 */
void HalDram_RefreshTimeValue(DramRefreshTimingType_t refreshTimeType, uint16_t value);

/**
 *   @brief Configures the refresh bank method.
 *
 *   @param[in]  refreshNomRegType         1 - Per-Bank refresh
 *                                         0 - All-bank refresh
 */
void HalDram_RefreshBankSelect(DramRefreshBankType_t refreshBankType);

/**
 *   @brief Configures the nominal refresh register value.
 *
 *   @param[in]  refreshNominalRegType     1 -  x1 register value is used
 *                                         0 - x32 register values are used
 */
void HalDram_RefreshNominalRegValue(DramRefreshNominalReg_t refreshNominalRegType);

/**
 *   @brief Configures tREFBW time (time of Refresh Burst Window) to refresh LPDDR3
 *
 *   @param[in]  true                      tREFBW is used
 *               false                     tREFBW is not used
 */
void HalDram_RefreshLpddr3Trefbw(bool enable);

/**
 *   @brief Configures the Mode Register initial value
 *
 *   @param[in]  initialModeRegisterType   Select init mode register
 *   @param[in]  value                     Mode Register Definition in JEDEC Standard LDPPR4 document
 */
void HalDram_InitialModeRegisterValue(DramInitialModeRegisterType_t initialModeRegisterType, uint16_t value);

/**
 *   @brief Configures the DRAM initial timing
 *
 *   @param[in]  initialTimingType         Type of the DRAM operation time interval setting on power-on initial sequence.
 *   @param[in]  value                     Number of unit of DDR PHY Interface (DFI) clock cycles.
 */
void HalDram_InitialTiming(DramInitialTimingType_t initialTimingType, uint16_t value);

/**
 *   @brief Configures the initial skip type after power-up.
 *
 *   @param[in]  dramInitialSkipType       Initial routine skip type selection.
 */
void HalDram_InitialSkipConfig(DramInitialSkipType_t dramInitialSkipType);

/**
 *   @brief Configure DDR mode register.
 *
 *   @param[in] addr        DDR mode register address
 *   @param[in] data        Value cofigured to mode register
 *   @param[in] type        DDR type
 */
void HalDram_WriteModeReg(uint32_t addr, uint32_t data, DramType_t type);

/**
 *   @brief Enable Mode Register Read out and dump reg data, for debug purpose
 *
 *   @param[in]  addr      The mode register address to read out
 *   @param[in]  type      The DRAM type
 *   @param[in]  mr_rank   The mode register rank
 */
Error_t HalDram_ModeRegReadOut(uint32_t addr, DramType_t type, uint32_t mr_rank, Printf_t print);

/**
 *   @brief DLL reset.
 */
void HalDram_DllReset(void);

/**
 *   @brief Send a DQS pulse for DDR write leveling.
 *
 *   @param[in]  byte       Data byte lane
 *   @return     uint32_t   return ture if detected clock edge from 0 to 1
 */
uint32_t HalDram_DqsPulse(uint8_t byte);

/**
 *   @brief Gets CS (chip select) delay value.
 *
 *   @param[in]  cs         chip select
 *   @return     uint32_t   return delay value for a specific CS
 */
uint32_t HalDram_GetAdDelay(uint32_t cs);

/**
 *   @brief Gets CS (chip select) clock delay value.
 *
 *   @param[in]  cs         chip select
 *   @return     uint32_t   return clock delay value for a specific CS
 */
uint32_t HalDram_GetAdcDelay(uint32_t cs);

/**
 *   @brief Sets CS (chip select) delay value.
 *
 *   @param[in]  cs         chip select
 *   @param[in]  dly        delay value for a specific CS
 */
void HalDram_SetAdDelay(uint32_t cs, uint32_t dly);

/**
 *   @brief Sets CS (chip select) clock delay value.
 *
 *   @param[in]  cs         chip select
 *   @param[in]  dly        clock delay value for a specific CS
 */
void HalDram_SetAdcDelay(uint32_t cs, uint32_t dly);

/**
 *   @brief Gets CA (command and address) bus delay value.
 *
 *   @param[in]  cs         chip select
 *   @return     uint32_t   delay value for a specific CA bus
 */
uint32_t HalDram_GetCaDelay(uint32_t caLine);

/**
 *   @brief Gets CA (command and address) bus clock delay value.
 *
 *   @param[in]  cs         chip select
 *   @return     uint32_t   clock delay value for a specific CA bus
 */
uint32_t HalDram_GetCacDelay(uint32_t caLine);

/**
 *   @brief Sets CA (command and address) bus delay value.
 *
 *   @param[in]  cs         chip select
 *   @param[in]  dly        delay value for a specific CA bus.
 */
void HalDram_SetCaDelay(uint32_t caLine, uint32_t dly);

/**
 *   @brief Sets CA (command and address) bus clock delay value.
 *
 *   @param[in]  cs         chip select
 *   @param[in]  dly        clock delay value for a specific CA bus
 */
void HalDram_SetCacDelay(uint32_t caLine, uint32_t dly);

/**
 *   @brief Gets DDR clock signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   delay value
 */
uint32_t HalDram_GetCkDelay(uint32_t byte);

/**
 *   @brief Gets DDR clock signal clock delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   clock delay value
 */
uint32_t HalDram_GetCkcDelay(uint32_t byte);

/**
 *   @brief Sets DDR clock signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  ck         delay value
 */
void HalDram_SetCkDelay(uint32_t byte, uint32_t ck);

/**
 *   @brief Sets DDR clock signal clock delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  ckc        clock delay value
 */
void HalDram_SetCkcDelay(uint32_t byte, uint32_t ckc);

/**
 *   @brief Gets DDR DQS signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   delay value
 */
uint32_t HalDram_GetQsDly(uint32_t byte);

/**
 *   @brief Gets DDR DQS clock signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   clock delay value
 */
uint32_t HalDram_GetQscDly(uint32_t byte);

/**
 *   @brief Sets DDR DQS signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  qs         delay value
 */
void HalDram_SetQsDly(uint32_t byte, uint32_t qs);

/**
 *   @brief Sets DDR DQS clock signal delay for a specific byte lane.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  qsc        clock delay value
 */
void HalDram_SetQscDly(uint32_t byte, uint32_t qsc);

/**
 *   @brief Gets the DLL PHSEL0 and PHSEL1 for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  phsel0     pointer of phsel0 value
 *   @param[in]  phsel1     pointer of phsel1 value
 */
void HalDram_GetDll(uint8_t byte, uint32_t *phsel0, uint32_t *phsel1);

/**
 *   @brief Sets the DLL PHSEL0 and PHSEL1 for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  phsel0     phsel0 value
 *   @param[in]  phsel1     phsel1 value
 */
void HalDram_SetDll(uint8_t byte, uint32_t phsel0, uint32_t phsel1);

/**
 *   @brief Gets the DQ signal delay for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   DQ delay value
 */
uint32_t HalDram_GetDq(uint32_t byte);

/**
 *   @brief Gets the DQ clock signal delay for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @return     uint32_t   DQ clock delay value
 */
uint32_t HalDram_GetDqc(uint32_t byte);

/**
 *   @brief Sets the DQ signal delay for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  dq         DQ delay value
 */
void HalDram_SetDq(uint32_t byte, uint32_t dq);

/**
 *   @brief Sets the DQ clock signal delay for a specific byte.
 *
 *   @param[in]  byte       DDR byte lane
 *   @param[in]  dqc        DQ clock delay value
 */
void HalDram_SetDqc(uint32_t byte, uint32_t dqc);

void HalDram_SetWriteDelay(uint32_t delay);
void HalDram_SetVref(uint32_t vref);
void HalDram_SetRefreshRate(DramRefreshRate_t mode);
uint32_t HalDram_GetWriteDelay();
uint32_t HalDram_GetVendor();
uint32_t HalDram_GetVref();
uint64_t HalDram_BitDecode(bool isCorrError);
uint64_t HalDram_BitDecodeInner(uint32_t tmpBM, uint8_t* map);
uint8_t HalDram_GetTimingMode(void);

void HalDram_DPDramInfo(DPDramInfo_t* dpdram);
uint16_t HalDram_GetBitErrCnt (bool getCorrCnt);
void HalDram_ClrBitErrCnt (bool clrCorrCnt);
void HalDram_GetAllDfiReg(HalDFIData_t *dfiData);

/**
 *   @brief Set Dll Vreg Sel for SVC
 *
 *   @param[in]  value          value to choose regulator output voltage
 */
void HalDram_SetDllVregSel(uint8_t value);

/**
 *   @brief Get Dll Vreg Sel for SVC
 *
 *   @param[in]  dllVregSel     pointer to DLL voltage regulator
 *   @param[in]  dllVregSel1    pointer to DLL voltage regulator 1
 *   @param[in]  dllVregSel2    pointer to DLL voltage regulator 2
 */
void HalDram_GetDllVregSel(uint8_t* dllVregSel, uint8_t* dllVregSel1, uint8_t* dllVregSel2);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#pragma pack(pop, enterHalDramh)
#ifdef __cplusplus
}
#endif
