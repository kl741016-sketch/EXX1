/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//=============================================================================
//
//! @file  TSB_RRT.c
//! @brief Source file for Toshiba Read Retry Table.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "Media.h"
#include "NandPkg.h"
#include "TSB_RRT.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
#if (_NAND_TYPE_ == NAND_3DTLC_4PL)

///M2CML08_551 BiCS FLASH Gen5 TLC VML Read (aIPR)_Rev1.0 1.pptx///
uint32_t gVoltageStageList[MAX_1BRETRY_ROW][MAX_1BRETRY_COL] =
{ // TLCL         TLCM         TLCU         SLC
  // PE 0~3k      LD3 BiCS5 4plane TLC RetryTable Rev1.20.xlsx
    {0xFBFDFD04,  0xFBFDFD04,  0x00F8FCFF,  0x000000F8}, //  1st RD Moderate read
    {0xF9FAFE01,  0xF9FAFE01,  0x00F6F9FC,  0x000000E8}, //  2st RD 0-3k 70CDR 1day
    {0xF7FAFD01,  0xF7FAFD01,  0x00F3F8FD,  0x00000008}, //  3st RD 0-3k 70CDR 2days
    {0xF6F8FD01,  0xF6F8FD01,  0x00F1F7FC,  0x00000018}, //  4st RD 0-3k 70CDR 3days
    {0xF8F8F8F5,  0xF8F8F8F5,  0x00F8F8F7,  0x000000D8}, //  5st RD OPEN BLK DR 0h 0k-3k
    {0xF2F2F3F8,  0xF2F2F3F8,  0x00EEEFF4,  0x00000028}, //  6st RD OPEN BLK DR 48h 0k-3k
    {0xFEFAF8F4,  0xFEFAF8F4,  0x0000FCF6,  0x000000C8}, //  7st RD Open Program Immediate Read (w/o STDR))
  // PE 3~7k      BiCS5_4plane_RRT.xlsx
    {0xFBFDFD04,  0xFBFDFD04,  0x00F8FCFF,  0x000000F8}, //  1st RD Moderate read
    {0xF3FCFCF9,  0xF3FCFCF9,  0x00F7F9FD,  0x000000E8}, //  2st RD 0-3k 70CDR 1day
    {0xF4FEFFFB,  0xF4FEFFFB,  0x00FCF8F8,  0x00000008}, //  3st RD 0-3k 70CDR 2days
    {0xF2F4F8EE,  0xF2F4F8EE,  0x00F0F3F7,  0x00000018}, //  4st RD 0-3k 70CDR 3days
    {0xF1E6FBF6,  0xF1E6FBF6,  0x00F5F4F5,  0x000000D8}, //  5st RD OPEN BLK DR 0h 0k-3k
    {0xEDE4FBF7,  0xEDE4FBF7,  0x00EDF3F8,  0x00000028}, //  6st RD OPEN BLK DR 48h 0k-3k
    {0xFDF7FDF6,  0xFDF7FDF6,  0x00FCFCF7,  0x000000C8}, //  7st RD Open Program Immediate Read (w/o STDR)
  // PE 7~10k     BiCS5_4plane_RRT.xlsx
    {0xFBFDFD04,  0xFBFDFD04,  0x00F8FCFF,  0x000000F8}, //  1st RD Moderate read
    {0xF3FCFCF9,  0xF3FCFCF9,  0x00F7F9FD,  0x000000E8}, //  2st RD 0-3k 70CDR 1day
    {0xF4FEFFFB,  0xF4FEFFFB,  0x00FCF8F8,  0x00000008}, //  3st RD 0-3k 70CDR 2days
    {0xF2F4F8EE,  0xF2F4F8EE,  0x00F0F3F7,  0x00000018}, //  4st RD 0-3k 70CDR 3days
    {0xF1E6FBF6,  0xF1E6FBF6,  0x00F5F4F5,  0x000000D8}, //  5st RD OPEN BLK DR 0h 0k-3k
    {0xEDE4FBF7,  0xEDE4FBF7,  0x00EDF3F8,  0x00000028}, //  6st RD OPEN BLK DR 48h 0k-3k
    {0xFDF7FDF6,  0xFDF7FDF6,  0x00FCFCF7,  0x000000C8}  //  7st RD Open Program Immediate Read (w/o STDR)
};

/// The shift value for 2-Bit Decode in NPD v0.90
U8 gVoltageSoftLevel_TLC[MAX_2BRETRY_SOFT_ROW][MAX_2BRETRY_SOFT_COL] =
{
    {0x00, 0xF4, 0x0C, NULL, NULL, NULL, NULL, NULL, NULL},  // {0,-12,+12} //  R1 ~ R3
    {0x00, 0xFA, 0x06, 0xF4, 0x0C, 0xEE, 0x12, 0x00, 0x00}   // {0, -6, +6, -12, +12, -18, +18, SB3, SB4} // {R1, R2, ..., R7, SB3, SB4}
};

U8 gDlaOfst_General[3][3] =
{
    {0x00, NULL, NULL},
    {0xFF, 0xFE, 0x01},
    {0xFD, 0xFF, 0x01}
};

U8 gDlaOfst_LAYER_55_111[3][3] =
{
    {0x00, NULL, NULL},
    {0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00}
};

#else

///NPD v0.70 Bics5 for TLC; Read Retry v1.0 for SLC///
uint32_t gVoltageStageList[MAX_1BRETRY_ROW][MAX_1BRETRY_COL] =
{ // TLCL         TLCM         TLCU         SLC
  // PE 0~3k
    {0xF9FDFFFF,  0xF9FDFFFF,  0x00F7FC02,  0x000000F8}, //  1st RD Moderate
    {0xFAFEFF01,  0xFAFEFF01,  0x00F9FC00,  0x000000E8}, //  2st RD 0~3k 75CDR 1day
    {0xF8FEFE01,  0xF8FEFE01,  0x00F6FB01,  0x00000008}, //  3st RD 0~3k 75CDR 2day
    {0xF7FCFE01,  0xF7FCFE01,  0x00F4FA00,  0x00000018}, //  4st RD 0~3k 75CDR 3day
    {0xF5F5F5F5,  0xF5F5F5F5,  0x00F7F4F7,  0x000000D8}, // 17st RD OPEN BLK DR 0h 0k-3k
  //{0xF0F5F6F0,  0xF0F5F6F0,  0x00F0F1F6,  0x00000000}, // 20st RD OPEN BLK DR 24h 0k~3k
    {0xEFF4F5F4,  0xEFF4F5F4,  0x00EEF1F6,  0x00000028}, // 23st RD OPEN BLK DR 48h 0k~3k
  //{0xEAF4F5FA,  0xEAF4F5FA,  0x00E8EFF6,  0x00000000}, // 26st RD OPEN BLK DR 72h 0k~3k
  //{0x06030300,  0x06030300,  0x00080505,  0x00000000}, // 29st RD Prog Immediate Read (w/o STDR)
    {0xFEFCFAF8,  0xFEFCFAF8,  0x0000FDF9,  0x00000038}, // 30st RD Open Prog Immediate Read (w/o STDR)
  // PE 3~7k
    {0xF9FDFFFF,  0xF9FDFFFF,  0x00F7FC02,  0x000000F8}, //  1st RD Moderate
    {0xFAFE0001,  0xFAFE0001,  0x00F8FC01,  0x000000E8}, //  7st RD 3k~7k 75CDR 1day
    {0xF8FEFE01,  0xF8FEFE01,  0x00F6FB01,  0x00000008}, //  8st RD 3k~7k 75CDR 2day
    {0xF6FCFE01,  0xF6FCFE01,  0x00F3F900,  0x00000018}, //  9st RD 3k~7k 75CDR 3day
    {0xF4F5F5F7,  0xF4F5F5F7,  0x00F5F4F7,  0x000000D8}, // 18st RD OPEN BLK DR 0h 3k~7k
  //{0xECF4F5F6,  0xECF4F5F6,  0x00ECF0F6,  0x00000000}, // 21st RD OPEN BLK DR 24h 3k~7k
    {0xEAF4F5FA,  0xEAF4F5FA,  0x00E8EFF6,  0x00000028}, // 24st RD OPEN BLK DR 48h 3k~7k
  //{0xE8F3F4F4,  0xE8F3F4F4,  0x00E6ECF4,  0x00000000}, // 27st RD OPEN BLK DR 72h 3k~7k
  //{0x06030300,  0x06030300,  0x00080505,  0x00000000}, // 29st RD Prog Immediate Read (w/o STDR)
    {0xFEFCFAF8,  0xFEFCFAF8,  0x0000FDF9,  0x00000038}, // 30st RD Open Prog Immediate Read (w/o STDR)
  // PE 7~10k
    {0xF9FDFFFF,  0xF9FDFFFF,  0x00F7FC02,  0x000000F8}, //  1st RD Moderate
    {0xF8FEFE01,  0xF8FEFE01,  0x00F0FB01,  0x000000E8}, // 12st RD 7k~10k 75CDR 1day
    {0xF7FCFF01,  0xF7FCFF01,  0x00F4FA02,  0x00000008}, // 13st RD 7k~10k 75CDR 2day
    {0xF6FAFF02,  0xF6FAFF02,  0x00F2F902,  0x00000018}, // 14st RD 7k~10k 75CDR 3day
    {0xF3F4F5F9,  0xF3F4F5F9,  0x00F3F4F6,  0x000000D8}, // 19st RD OPEN BLK DR 0h 7k~10k
  //{0xEAF4F5FA,  0xEAF4F5FA,  0x00E8EFF6,  0x00000000}, // 22st RD OPEN BLK DR 24h 7k~10k
    {0xE7F3F4FA,  0xE7F3F4FA,  0x00E4ECF6,  0x00000028}, // 25st RD OPEN BLK DR 48h 7k~10k
  //{0xE5F2F2F8,  0xE5F2F2F8,  0x00E2E9F4,  0x00000000}, // 28st RD OPEN BLK DR 72h 7k~10k
  //{0x06030300,  0x06030300,  0x00080505,  0x00000000}, // 29st RD Prog Immediate Read (w/o STDR)
    {0xFEFCFAF8,  0xFEFCFAF8,  0x0000FDF9,  0x00000038}  // 30st RD Open Prog Immediate Read (w/o STDR)
};

/// The shift value for 2-Bit Decode in NPD v0.90
U8 gVoltageSoftLevel_TLC[MAX_2BRETRY_SOFT_ROW][MAX_2BRETRY_SOFT_COL] =
{
    {0x00, 0xF4, 0x0C, NULL, NULL, NULL, NULL, NULL, NULL},  // {0,-12,+12} //  R1 ~ R3
    {0x00, 0xFA, 0x06, 0xF4, 0x0C, 0xEE, 0x12, 0x00, 0x00}   // {0, -6, +6, -12, +12, -18, +18, SB3, SB4} // {R1, R2, ..., R7, SB3, SB4}
};

U8 gDlaOfst_General[3][3] =
{
    {0x00, NULL, NULL},
    {0xFF, 0xFE, 0x01},
    {0xFD, 0xFF, 0x01}
};

U8 gDlaOfst_LAYER_55_111[3][3] =
{
    {0x00, NULL, NULL},
    {0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00}
};

#endif
//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
