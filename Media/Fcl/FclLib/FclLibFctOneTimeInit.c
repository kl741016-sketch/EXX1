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
//! @file FclLibFctOneTimeInit.c
//! @brief The libary of interfaces to do the one time initialization in the upper layer
//!  of FCT HAL.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "EVB_REF.h"
#include "SharedVarsSoc.h"
#include "DeviceDataFormat.h"

#include "HalCpu.h"
#include "HalDsm.h"
#include "HalFct.h"
#include "HalPmu.h"
#include "HalBds.h"
#include "HalXor.h"
#include "RegEcu.h"

#include "FclLibFctInit.h"
#include "FclLibEcu.h"
#include "FclLibFlc.h"
#include "FclLibNfid.h"
#include "FclLibBds.h"
#include "FclLibEcu.h"
#include "FclLibDsm.h"

#include "NandPkg.h"
#include "Media.h"
#include "MediaSsdMgr.h"
#include "Dram.h"

#if (LOADER  == DISABLE)
#include "MediaIpc.h"
#include "DeviceProperty.h"
#endif

#include "HalSflash.h"
#include "SerialFlash.h"
#include "TimBlock.h"
#include "MemoryMapShared.h"
#include "Mathematics.h"

#include "PowerCreditCtrl.h"
#include "Secure.h"
#include "FirmwareConfig.h"

#include "Raid.h"
//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

// Specific Phase wait time pointers
#define PhaseWaitTimePointer_Reset      0x0
#define PhaseWaitTimePointer_Prog       0x1
#define PhaseWaitTimePointer_Read       0x2
#define PhaseWaitTimePointer_Erase      0x3
#define PhaseWaitTimePointer_SnapRead   0x4
#define PhaseWaitTimePointer_CacheRead  0x5
#define PhaseWaitTimePointer_GetSetFeat 0x6
//Generic phase wait time pointers (Used in micro sequences)
#define PhaseWaitTimePointer_1us        0x7
#define PhaseWaitTimePointer_5us        0x8
#define PhaseWaitTimePointer_10us       0x9
#define PhaseWaitTimePointer_AIPR       0xA
#define PhaseWaitTimePointer_20us       0x10
#define PhaseWaitTimePointer_30us       0x11
#define PhaseWaitTimePointer_40us       0x12
#define PhaseWaitTimePointer_50us       0x13
#define PhaseWaitTimePointer_60us       0x14
#define PhaseWaitTimePointer_70us       0x15
#define PhaseWaitTimePointer_80us       0x16
#define PhaseWaitTimePointer_90us       0x17
#define PhaseWaitTimePointer_100us      0x18
#define PhaseWaitTimePointer_200us      0x19
#define PhaseWaitTimePointer_300us      0x20
#define PhaseWaitTimePointer_400us      0x21
#define PhaseWaitTimePointer_500us      0x22
#define PhaseWaitTimePointer_600us      0x23
#define PhaseWaitTimePointer_700us      0x24
#define PhaseWaitTimePointer_800us      0x25
#define PhaseWaitTimePointer_900us      0x26
#define PhaseWaitTimePointer_1ms        0x27
#define PhaseWaitTimePointer_2ms        0x28
#define PhaseWaitTimePointer_3ms        0x29
#define PhaseWaitTimePointer_4ms        0x30
#define PhaseWaitTimePointer_5ms        0x31

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define MAX_NUM_OF_DSM_TRACK            2048           ///< DSM support max track number

#define MS_BEGIN_SIGNATURE              0xDFDFDFDF     ///< The begin signature, to check the Micro sequence data whether is overwritten in the DTCM memory
#define MS_END_SIGNATURE                0xFDFDFDFD     ///< The end signature, to check the Micro sequence data whether is overwritten in the DTCM memory
#define MS_SIGNATURE_OFFSET             0x1            ///< Micro sequence signature offset (1-DW)
#define MS_SIGNATURE_LEN                0x8            ///< Micro sequence signature occupied length (8-BYTE)

#define NFID_SUPPORT_COLADDR_NUM        0x8            ///< NFID column address number support when CAM fied = 1.

#define DSM_MAX_POWER_CREDIT_SET_NUM    64                                                           // The set number of power credit
#define DSM_MAX_GLOBAL_POWER_CREDIT     0x80000000                                                   // Max global power credit number
#define DSM_MAX_POWER_CREDIT_PER_CH     (DSM_MAX_GLOBAL_POWER_CREDIT / MAX_HW_CHANNEL_NUM)           // Max global power credit number for each channel
#define DSM_MAX_POWER_CREDIT_PER_SET    (DSM_MAX_POWER_CREDIT_PER_CH / DSM_MAX_POWER_CREDIT_SET_NUM) // Max global power credit number for each set

#define RAID_LUT_ENABLE                 (TRUE) // LUT enable or disable
#define RAID_INTERNAL_BUF_SIZE          (576 * KBYTE)
#define RAID_EXTENDED_MAX_BUF_CNT       (256)

#if (_NAND_TYPE_ == NAND_3DTLC_4PL)
#define RAID_EXTERNAL_MAX_BUF_CNT       (1296) // NOTE SSDD-19660, Don't use RAID ID = 2047d, using only 0~2046 // Should be 1104 if 4 Plane.
#else
#define RAID_EXTERNAL_MAX_BUF_CNT       (648)  // NOTE SSDD-19660, Don't use RAID ID = 2047d, using only 0~2046 // Should be 552 if 2 Plane.
#endif

COMPILE_ASSERT((RAID_REQ_NUM_TLC * NAND_PLANES * NAND_SUBPAGES_PER_WL * NAND_AUS_PER_PAGE + RAID_REQ_NUM_SLC * NAND_PLANES * NAND_AUS_PER_PAGE) == (RAID_EXTERNAL_MAX_BUF_CNT), "RAID EXTERNAL BUFFER SLOT NUMBER MISMATCH!!!!!");

#define ECU_FMT(idx, dwx)                                       ECU_FMT_##idx##_##dwx

//                                                              L2A_RATIO   RSVD  HLH                RSVD  HLL             MPE               RSVD
#define ECU_FMT_NORMAL_DW0                                      {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_LONG_DW0                                        {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_DCC_TRAIN_DW0                                   {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_READ_TRAIN_DW0                                  {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_WRITE_TRAIN_DW0                                 {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_BASE_DW0                               {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW0                    {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW0                     {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW0              {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META8B_DW0                             {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW0                    {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW0            {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW0       {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META16B_DW0                            {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW0      {8,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_BASE_DW0                                 {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW0                           {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW0                      {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW0                {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DW0                               {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW0                       {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW0                      {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW0                      {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW0              {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW0             {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW0             {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW0         {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META16B_DW0                              {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW0        {1,          0,    cEcuHlbaDropNone,  0,    cEcuHlbaAtEnd,  cEcuDisAllMpecc,  0}

//                                                               NC                      RSVD  ECS                RSVD  ECD            RSVD   MCE                 RSVD  MCS                  RSVD  FA              RSVD
#define ECU_FMT_NORMAL_DW1                                      {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,      cEcuMediaCrcEnAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_LONG_DW1                                        {0,                      0,    cEcuLdpcCodeSel0,  0,   cEcuDisEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_DCC_TRAIN_DW1                                   {0,                      0,    cEcuLdpcCodeSel0,  0,   cEcuDisEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_READ_TRAIN_DW1                                  {0,                      0,    cEcuLdpcCodeSel0,  0,   cEcuDisEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_WRITE_TRAIN_DW1                                 {0,                      0,    cEcuLdpcCodeSel0,  0,   cEcuDisEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_BASE_DW1                               {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW1                    {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW1                     {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW1              {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META8B_DW1                             {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW1                    {0,                      0,    cEcuLdpcCodeSel2,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW1            {0,                      0,    cEcuLdpcCodeSel3,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW1       {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META16B_DW1                            {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW1      {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_BASE_DW1                                 {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW1                           {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW1                      {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW1                {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DW1                               {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW1                       {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW1                      {0,                      0,    cEcuLdpcCodeSel3,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW1                      {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW1              {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW1             {0,                      0,    cEcuLdpcCodeSel1,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW1             {0,                      0,    cEcuLdpcCodeSel3,  0,    cEcuEnEncDec,  0, cEcuMediaCrcEnUserData, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW1         {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META16B_DW1                              {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW1        {0,                      0,    cEcuLdpcCodeSel0,  0,    cEcuEnEncDec,  0,     cEcuMediaCrcDisAll, 0,    cEcuMediaCrcSize4B,  0,    cEcuDisFitToAu, 0}

//                                                               HLSS                   RSVD                  HOST_USER_DATA_SIZE   RSVD
#define ECU_FMT_NORMAL_DW2                                      {cEcuHlbaSize4B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_LONG_DW2                                        {cEcuHlbaSize0B,        0,                              NAND_PAGE_SIZE / 4,  0}
#define ECU_FMT_DCC_TRAIN_DW2                                   {cEcuHlbaSize0B,        0,                              NAND_PAGE_SIZE / 4,  0}
#define ECU_FMT_READ_TRAIN_DW2                                  {cEcuHlbaSize0B,        0,                         NAND_READ_DQ_TRAIN_SIZE,  0}
#define ECU_FMT_WRITE_TRAIN_DW2                                 {cEcuHlbaSize0B,        0,                        NAND_WRITE_DQ_TRAIN_SIZE,  0}
#define ECU_FMT_E2E_512B_BASE_DW2                               {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW2                    {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW2                     {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW2              {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_META8B_DW2                             {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW2                    {cEcuHlbaSize0B,        0,                     ((AU_SIZE / 8) + BCRC_SIZE),  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW2            {cEcuHlbaSize0B,        0, ((AU_SIZE / 8) + BCRC_SIZE + HOST_META_SIZE_8B),  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW2       {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_META16B_DW2                            {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW2      {cEcuHlbaSize0B,        0,                                     AU_SIZE / 8,  0}
#define ECU_FMT_E2E_4K_BASE_DW2                                 {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW2                           {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW2                      {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW2                {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_META8B_DW2                               {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW2                       {cEcuHlbaSize0B,        0,                  (AU_SIZE  + HOST_META_SIZE_8B),  0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW2                      {cEcuHlbaSize0B,        0,                 (AU_SIZE  + HOST_META_SIZE_64B),  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW2                      {cEcuHlbaSize0B,        0,                                       (AU_SIZE),  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW2              {cEcuHlbaSize0B,        0,                   (AU_SIZE + HOST_META_SIZE_8B),  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW2             {cEcuHlbaSize0B,        0,                  (AU_SIZE + HOST_META_SIZE_16B),  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW2             {cEcuHlbaSize0B,        0,                  (AU_SIZE + HOST_META_SIZE_64B),  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW2         {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_META16B_DW2                              {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW2        {cEcuHlbaSize0B,        0,                                         AU_SIZE,  0}

//                                                               MEDIA_METADTA_SIZE     RSVD  MEDIA_AU_SIZE             RSVD
#define ECU_FMT_NORMAL_DW3                                      {MEDIA_METADATA_SIZE,   0,                           0, 0}
#define ECU_FMT_LONG_DW3                                        {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_DCC_TRAIN_DW3                                   {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_READ_TRAIN_DW3                                  {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_WRITE_TRAIN_DW3                                 {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_BASE_DW3                               {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW3                    {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW3                     {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW3              {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META8B_DW3                             {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW3                    {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW3            {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW3       {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META16B_DW3                            {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW3      {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_BASE_DW3                                 {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW3                           {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW3                      {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW3                {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DW3                               {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW3                       {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW3                      {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW3                      {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW3              {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW3             {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW3             {      cEcuAuxSize8B,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW3         {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META16B_DW3                              {        cEcuAuxNone,   0,                           0, 0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW3        {        cEcuAuxNone,   0,                           0, 0}

//                                                               NAND_PAGE_SIZE            RSVD
#define ECU_FMT_NORMAL_DW4                                      {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_LONG_DW4                                        {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_DCC_TRAIN_DW4                                   {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_READ_TRAIN_DW4                                  { NAND_READ_DQ_TRAIN_SIZE, 0}
#define ECU_FMT_WRITE_TRAIN_DW4                                 {NAND_WRITE_DQ_TRAIN_SIZE, 0}
#define ECU_FMT_E2E_512B_BASE_DW4                               {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW4                    {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW4                     {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW4              {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META8B_DW4                             {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW4                    {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW4            {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW4       {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META16B_DW4                            {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW4      {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_BASE_DW4                                 {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW4                           {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW4                      {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW4                {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DW4                               {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW4                       {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW4                      {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW4                      {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW4              {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW4             {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW4             {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW4         {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META16B_DW4                              {          NAND_PAGE_SIZE, 0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW4        {          NAND_PAGE_SIZE, 0}

//                                                               CODEWORD0_SIZE  RSVD  CODEWORD1_SIZE  RSVD
#define ECU_FMT_NORMAL_DW5                                      {0,              0,    0,              0}
#define ECU_FMT_LONG_DW5                                        {0,              0,    0,              0}
#define ECU_FMT_DCC_TRAIN_DW5                                   {0,              0,    0,              0}
#define ECU_FMT_READ_TRAIN_DW5                                  {0,              0,    0,              0}
#define ECU_FMT_WRITE_TRAIN_DW5                                 {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_BASE_DW5                               {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW5                    {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW5                     {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW5              {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DW5                             {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW5                    {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW5            {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW5       {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META16B_DW5                            {0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW5      {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_BASE_DW5                                 {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW5                           {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW5                      {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW5                {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DW5                               {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW5                       {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW5                      {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW5                      {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW5              {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW5             {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW5             {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW5         {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META16B_DW5                              {0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW5        {0,              0,    0,              0}

//                                                               SCS_SRC_SEL             RSVD  SCPM                             RSVD  SCE               RSVD    MCI                  EAI                RSVD  ACS                RSVD  ACE               RSVD  MPCE               RSVD  LMS                   RSVD
#define ECU_FMT_NORMAL_DW6                                      {cEcuScramblerSeedSrc4,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_LONG_DW6                                        {cEcuScramblerSeedSrc1,  0,    cEcuScramblerPostInclLut,        0,   cEcuDisScrambler,  0,     cEcuDisMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_DCC_TRAIN_DW6                                   {cEcuScramblerSeedSrc1,  0,    cEcuScramblerPostInclLut,        0,   cEcuDisScrambler,  0,     cEcuDisMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_READ_TRAIN_DW6                                  {cEcuScramblerSeedSrc1,  0,    cEcuScramblerPostInclLut,        0,   cEcuDisScrambler,  0,     cEcuDisMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_WRITE_TRAIN_DW6                                 {cEcuScramblerSeedSrc1,  0,    cEcuScramblerPostInclLut,        0,   cEcuDisScrambler,  0,     cEcuDisMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_BASE_DW6                               {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW6                    {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW6                     {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW6              {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META8B_DW6                             {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW6                    {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW6            {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW6       {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META16B_DW6                            {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW6      {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_BASE_DW6                                 {cEcuScramblerSeedSrc4,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW6                           {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW6                      {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW6                {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DW6                               {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW6                       {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW6                      {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW6                      {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW6              {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW6             {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW6             {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLutPeCnt,   0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW6         {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META16B_DW6                              {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW6        {cEcuScramblerSeedSrc2,  0,    cEcuScramblerPostInclLut,        0,    cEcuEnScrambler,  0,      cEcuEnMediaCrcInv,   cEcuDisEffAuInv,   0,    cEcuAccumCntSel0,  0,    cEcuDisAccumCnt,  0,    cEcuMpeccChkNone,  0,    cEcuDisMpeccSepMode,  0}

//                                                               DS               RSVD           DFRT                          RSVD  DBCA                 RSVD  DMIS              RSVD  IDFF_1B             IDFF_2B             RDFF                RSVD
#define ECU_FMT_NORMAL_DW7                                      {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_LONG_DW7                                        {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_DCC_TRAIN_DW7                                   {cEcuDecSelIdec,  0,             cEcuAutoSendToNone,           0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_READ_TRAIN_DW7                                  {cEcuDecSelIdec,  0,             cEcuAutoSendToNone,           0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_WRITE_TRAIN_DW7                                 {cEcuDecSelIdec,  0,             cEcuAutoSendToNone,           0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_BASE_DW7                               {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW7                    {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW7                     {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW7              {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META8B_DW7                             {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW7                    {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW7            {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW7       {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META16B_DW7                            {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW7      {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_BASE_DW7                                 {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW7                           {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW7                      {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW7                {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DW7                               {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW7                       {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW7                      {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW7                      {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW7              {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW7             {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW7             {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW7         {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META16B_DW7                              {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW7        {cEcuDecSelIdec,  0,             cEcuAutoSendTo1BitFastRetry,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}
#define ECU_FMT_HSB_RETRY_DW7                                   {cEcuDecSelRetry, 0,                      cEcuAutoSendToNone,  0,    cEcuBadCwAbortNone,  0,    cEcuMaxIterSet0,  0,    cEcuNoCwForceFail,  cEcuNoCwForceFail,  cEcuNoCwForceFail,  0}

//                                                              ERASE_PAGE_DETECTION_THR   RSVD  EBV                   RSVD
#define ECU_FMT_NORMAL_DW8                                      {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_LONG_DW8                                        {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_DCC_TRAIN_DW8                                   {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_READ_TRAIN_DW8                                  {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_WRITE_TRAIN_DW8                                 {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_BASE_DW8                               {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW8                    {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW8                     {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW8              {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META8B_DW8                             {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW8                    {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW8            {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW8       {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META16B_DW8                            {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW8      {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_BASE_DW8                                 {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW8                           {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW8                      {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW8                {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DW8                               {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW8                       {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW8                      {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW8                      {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW8              {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW8             {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW8             {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW8         {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META16B_DW8                              {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW8        {ERASE_PAGE_DETECTION_THR,  0,    cEcuErasePageBitIs1,  0}

//                                                                ERROR_OVER_LIMIT_THR   RSVD  DBCD_OFFSET_SV  RSVD  DBCD_OFFSET_SW  RSVD
#define ECU_FMT_NORMAL_DW9                                      { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_LONG_DW9                                        { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_DCC_TRAIN_DW9                                   { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_READ_TRAIN_DW9                                  { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_WRITE_TRAIN_DW9                                 { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_BASE_DW9                               { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_DW9                    { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_MPECC_DW9                     { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_DPP_BCRC_HLBA8B_MPECC_DW9              { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DW9                             { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_DW9                    { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HMETA8B_DW9            { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META8B_DPP_BCRC_HLBA8B_MPECC_DW9       { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META16B_DW9                            { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_512B_META16B_DPP_BCRC_HLBA8B_MPECC_DW9      { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_BASE_DW9                                 { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_HLBA8B_DW9                           { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_DW9                      { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_DPP_BCRC_HLBA8B_MPECC_DW9                { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DW9                               { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_HMETA8B_DW9                       { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_HMETA64B_DW9                      { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_DW9                      { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA8B_DW9              { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA16B_DW9             { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HMETA64B_DW9             { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META8B_DPP_BCRC_HLBA8B_MPECC_DW9         { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META16B_DW9                              { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_E2E_4K_META16B_DPP_BCRC_HLBA8B_MPECC_DW9        { ERROR_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_4K_META8B_DW9                               {NPD_G2_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_4K_META8B_DPP_BCRC_DW9                      {NPD_G2_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_4K_META8B_DPP_BCRC_HMETA8B_DW9              {NPD_H3_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_4K_META8B_DPP_BCRC_HMETA16B_DW9             {NPD_H3_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_4K_META8B_DPP_BCRC_HMETA64B_DW9             {NPD_O5_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_512B_META8B_DPP_BCRC_DW9                    {NPD_I4_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_512B_META8B_DPP_BCRC_HMETA8B_DW9            {NPD_O5_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_G2_OL_THR_DW9                               {NPD_G2_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_H3_OL_THR_DW9                               {NPD_H3_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_I4_OL_THR_DW9                               {NPD_I4_OVER_LIMIT_THR,  0,    0,              0,    0,              0}
#define ECU_FMT_NPD_O5_OL_THR_DW9                               {NPD_O5_OVER_LIMIT_THR,  0,    0,              0,    0,              0}

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------
static void DownloadMicroSequence(void);
static void RaidModeSelect(EcuRaidMode_t mode);
static void AimSetup(void);
static uint32_t GetTotalHlbuSize(EcuAuFmt_t const *pEcuAuFmt, uint32_t hostMpeccSize);
static void UpdateHostAuFmtToEcuAuFmt(EcuAuFmt_t *pEcuAuFmt, DeviceDataFormatId_t hostFmtIdx);
static void SetupEcuAuFmt(void);
static uint32_t CalculateNandAuSize(uint32_t nandPageSize, uint32_t auSize);
static Error_t LdpcCopy(uint32_t dir, uint8_t* pBuffer, uint32_t size);
static Error_t CheckLdpcSchFilesIntegrity(void);
static Error_t LoadLdpcSchFiles(uint8_t* pBuffer);
static void SortLdpcSchFiles(void);
static Error_t EcuLdpcDownLoad(bool bRomDownload);
static void UpdateAuFmtInfoToEcuAuFmtMgr(MediaAuFmtIdx_t fmtIdx, EcuAuFmt_t const *pEcuAuFmt);
static DsmTrkNumVsDescNum_t GetTrkAndDescCfgNum(void);
static void Ecu_DremSetup(void);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
EcuAuFmt_t gEcuFmtList[cMediaAuEcuFmtEnd] =
{
    // 0
    // cMediaAuFmtNormal = 0, ///< AU_FORMAT#0  : Nomral mode including meta, MPECC, scramble, ldpc etcs
    {.field = {ECU_FMT(NORMAL, DW0), ECU_FMT(NORMAL, DW1), ECU_FMT(NORMAL, DW2),
               ECU_FMT(NORMAL, DW3), ECU_FMT(NORMAL, DW4), ECU_FMT(NORMAL, DW5),
               ECU_FMT(NORMAL, DW6), ECU_FMT(NORMAL, DW7), ECU_FMT(NORMAL, DW8), ECU_FMT(NORMAL, DW9)}},
    // cMediaAuFmtLong, ///< AU_FORMAT#1  : LONG(RAW) mode
    {.field = {ECU_FMT(LONG, DW0), ECU_FMT(LONG, DW1), ECU_FMT(LONG, DW2),
               ECU_FMT(LONG, DW3), ECU_FMT(LONG, DW4), ECU_FMT(LONG, DW5),
               ECU_FMT(LONG, DW6), ECU_FMT(LONG, DW7), ECU_FMT(LONG, DW8), ECU_FMT(LONG, DW9)}},
    // cMediaAuFmtDccTrain, ///< AU_FORMAT#2  : Dcc Training Without ECU (DCC Training is 4584B)
    {.field = {ECU_FMT(DCC_TRAIN, DW0), ECU_FMT(DCC_TRAIN, DW1), ECU_FMT(DCC_TRAIN, DW2),
               ECU_FMT(DCC_TRAIN, DW3), ECU_FMT(DCC_TRAIN, DW4), ECU_FMT(DCC_TRAIN, DW5),
               ECU_FMT(DCC_TRAIN, DW6), ECU_FMT(DCC_TRAIN, DW7), ECU_FMT(DCC_TRAIN, DW8), ECU_FMT(DCC_TRAIN, DW9)}},
    // cMediaAuFmtReadTrain, ///< AU_FORMAT#3  : Read DQ Training Without ECU (Read Training is 16B)
    {.field = {ECU_FMT(READ_TRAIN, DW0), ECU_FMT(READ_TRAIN, DW1), ECU_FMT(READ_TRAIN, DW2),
               ECU_FMT(READ_TRAIN, DW3), ECU_FMT(READ_TRAIN, DW4), ECU_FMT(READ_TRAIN, DW5),
               ECU_FMT(READ_TRAIN, DW6), ECU_FMT(READ_TRAIN, DW7), ECU_FMT(READ_TRAIN, DW8), ECU_FMT(READ_TRAIN, DW9)}},
    // cMediaAuFmtWriteTrain, ///< AU_FORMAT#4  : Write DQ Training Without ECU (Write Training is 96B)
    {.field = {ECU_FMT(WRITE_TRAIN, DW0), ECU_FMT(WRITE_TRAIN, DW1), ECU_FMT(WRITE_TRAIN, DW2),
               ECU_FMT(WRITE_TRAIN, DW3), ECU_FMT(WRITE_TRAIN, DW4), ECU_FMT(WRITE_TRAIN, DW5),
               ECU_FMT(WRITE_TRAIN, DW6), ECU_FMT(WRITE_TRAIN, DW7), ECU_FMT(WRITE_TRAIN, DW8), ECU_FMT(WRITE_TRAIN, DW9)}},

    /// Used for Patrol Read Case
    // cMediaAuFmtNpdPr4KBAux, ///< AU_FORMAT#5  : For NPD PR: 4KB data sector size + 8B AUX data
    {.field = {ECU_FMT(E2E_4K_META8B, DW0), ECU_FMT(E2E_4K_META8B, DW1), ECU_FMT(E2E_4K_META8B, DW2),
               ECU_FMT(E2E_4K_META8B, DW3), ECU_FMT(E2E_4K_META8B, DW4), ECU_FMT(E2E_4K_META8B, DW5),
               ECU_FMT(E2E_4K_META8B, DW6), ECU_FMT(E2E_4K_META8B, DW7), ECU_FMT(E2E_4K_META8B, DW8), ECU_FMT(NPD_G2_OL_THR, DW9)}},
    // cMediaAuFmtNpdPr4KBAux8BHMeta, ///< AU_FORMAT#6  : For NPD PR: 4KB data sector size + 8B AUX data + 8B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA8B, DW0), ECU_FMT(E2E_4K_META8B_HMETA8B, DW1), ECU_FMT(E2E_4K_META8B_HMETA8B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW3), ECU_FMT(E2E_4K_META8B_HMETA8B, DW4), ECU_FMT(E2E_4K_META8B_HMETA8B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW6), ECU_FMT(E2E_4K_META8B_HMETA8B, DW7), ECU_FMT(E2E_4K_META8B_HMETA8B, DW8), ECU_FMT(NPD_G2_OL_THR, DW9)}},
    // cMediaAuFmtNpdPr4KBAux64BHMeta, ///< AU_FORMAT#7  : For NPD PR: 4KB data sector size + 8B AUX data + 64B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA64B, DW0), ECU_FMT(E2E_4K_META8B_HMETA64B, DW1), ECU_FMT(E2E_4K_META8B_HMETA64B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW3), ECU_FMT(E2E_4K_META8B_HMETA64B, DW4), ECU_FMT(E2E_4K_META8B_HMETA64B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW6), ECU_FMT(E2E_4K_META8B_HMETA64B, DW7), ECU_FMT(E2E_4K_META8B_HMETA64B, DW8), ECU_FMT(NPD_O5_OL_THR, DW9)}},

    /// Used for HSB Case
    // cMediaAuFmtHsbRetry4KBAux, ///< AU_FORMAT#8  : For SB: 4KB data sector size + 8B AUX data
    {.field = {ECU_FMT(E2E_4K_META8B, DW0), ECU_FMT(E2E_4K_META8B, DW1), ECU_FMT(E2E_4K_META8B, DW2),
               ECU_FMT(E2E_4K_META8B, DW3), ECU_FMT(E2E_4K_META8B, DW4), ECU_FMT(E2E_4K_META8B, DW5),
               ECU_FMT(E2E_4K_META8B, DW6), ECU_FMT(HSB_RETRY, DW7),     ECU_FMT(E2E_4K_META8B, DW8), ECU_FMT(NPD_G2_OL_THR, DW9)}},
    // cMediaAuFmtHsbRetry4KBAux8BHMeta, ///< AU_FORMAT#9  : For SB: 4KB data sector size + 8B AUX data + 8B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA8B, DW0), ECU_FMT(E2E_4K_META8B_HMETA8B, DW1), ECU_FMT(E2E_4K_META8B_HMETA8B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW3), ECU_FMT(E2E_4K_META8B_HMETA8B, DW4), ECU_FMT(E2E_4K_META8B_HMETA8B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW6), ECU_FMT(HSB_RETRY, DW7),             ECU_FMT(E2E_4K_META8B_HMETA8B, DW8), ECU_FMT(NPD_G2_OL_THR, DW9)}},
    // cMediaAuFmtHsbRetry4KBAux64BHMeta, ///< AU_FORMAT#10 : For SB: 4KB data sector size + 8B AUX data + 64B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA64B, DW0), ECU_FMT(E2E_4K_META8B_HMETA64B, DW1), ECU_FMT(E2E_4K_META8B_HMETA64B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW3), ECU_FMT(E2E_4K_META8B_HMETA64B, DW4), ECU_FMT(E2E_4K_META8B_HMETA64B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW6), ECU_FMT(HSB_RETRY, DW7),              ECU_FMT(E2E_4K_META8B_HMETA64B, DW8), ECU_FMT(NPD_O5_OL_THR, DW9)}},

    // Used for End2End usage
    // cMediaAuFmtE2e4KB, ///< AU_FORMAT#11 : For End to end: 4KB data sector size
    {.field = {ECU_FMT(E2E_4K_BASE, DW0), ECU_FMT(E2E_4K_BASE, DW1), ECU_FMT(E2E_4K_BASE, DW2),
               ECU_FMT(E2E_4K_BASE, DW3), ECU_FMT(E2E_4K_BASE, DW4), ECU_FMT(E2E_4K_BASE, DW5),
               ECU_FMT(E2E_4K_BASE, DW6), ECU_FMT(E2E_4K_BASE, DW7), ECU_FMT(E2E_4K_BASE, DW8), ECU_FMT(E2E_4K_BASE, DW9)}},

    // cMediaAuFmtE2e512BAux, ///< AU_FORMAT#12 : For End to end: Mapping 512B data sector size + 8B AUX data >> 4KB data sector size + 8B AUX data
    {.field = {ECU_FMT(E2E_4K_META8B, DW0), ECU_FMT(E2E_4K_META8B, DW1), ECU_FMT(E2E_4K_META8B, DW2),
               ECU_FMT(E2E_4K_META8B, DW3), ECU_FMT(E2E_4K_META8B, DW4), ECU_FMT(E2E_4K_META8B, DW5),
               ECU_FMT(E2E_4K_META8B, DW6), ECU_FMT(E2E_4K_META8B, DW7), ECU_FMT(E2E_4K_META8B, DW8), ECU_FMT(E2E_4K_META8B, DW9)}},
    #if METADATA_FUNC_SUPPORT
    // cMediaAuFmtE2e512BAux8BHMeta, ///< AU_FORMAT#13 : For End to end: Mapping 512B data sector size + 8B AUX data + 8B Host MetaData >> 4KB data sector size + 8B AUX data + 64B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA64B, DW0), ECU_FMT(E2E_4K_META8B_HMETA64B, DW1), ECU_FMT(E2E_4K_META8B_HMETA64B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW3), ECU_FMT(E2E_4K_META8B_HMETA64B, DW4), ECU_FMT(E2E_4K_META8B_HMETA64B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW6), ECU_FMT(E2E_4K_META8B_HMETA64B, DW7), ECU_FMT(E2E_4K_META8B_HMETA64B, DW8), ECU_FMT(E2E_4K_META8B_HMETA64B, DW9)}},
    #endif

    // cMediaAuFmtE2e4KBAux, ///< AU_FORMAT#14 : For End to end: 4KB data sector size + 8B AUX data
    {.field = {ECU_FMT(E2E_4K_META8B, DW0), ECU_FMT(E2E_4K_META8B, DW1), ECU_FMT(E2E_4K_META8B, DW2),
               ECU_FMT(E2E_4K_META8B, DW3), ECU_FMT(E2E_4K_META8B, DW4), ECU_FMT(E2E_4K_META8B, DW5),
               ECU_FMT(E2E_4K_META8B, DW6), ECU_FMT(E2E_4K_META8B, DW7), ECU_FMT(E2E_4K_META8B, DW8), ECU_FMT(E2E_4K_META8B, DW9)}},
    #if METADATA_FUNC_SUPPORT
    // cMediaAuFmtE2e4KBAux8BHMeta, ///< AU_FORMAT#15 : For End to end: 4KB data sector size + 8B AUX data + 8B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA8B, DW0), ECU_FMT(E2E_4K_META8B_HMETA8B, DW1), ECU_FMT(E2E_4K_META8B_HMETA8B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW3), ECU_FMT(E2E_4K_META8B_HMETA8B, DW4), ECU_FMT(E2E_4K_META8B_HMETA8B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA8B, DW6), ECU_FMT(E2E_4K_META8B_HMETA8B, DW7), ECU_FMT(E2E_4K_META8B_HMETA8B, DW8), ECU_FMT(E2E_4K_META8B_HMETA8B, DW9)}},
    // cMediaAuFmtE2e4KBAux64BHMeta, ///< AU_FORMAT#16 : For End to end: 4KB data sector size + 8B AUX data + 64B Host MetaData
    {.field = {ECU_FMT(E2E_4K_META8B_HMETA64B, DW0), ECU_FMT(E2E_4K_META8B_HMETA64B, DW1), ECU_FMT(E2E_4K_META8B_HMETA64B, DW2),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW3), ECU_FMT(E2E_4K_META8B_HMETA64B, DW4), ECU_FMT(E2E_4K_META8B_HMETA64B, DW5),
               ECU_FMT(E2E_4K_META8B_HMETA64B, DW6), ECU_FMT(E2E_4K_META8B_HMETA64B, DW7), ECU_FMT(E2E_4K_META8B_HMETA64B, DW8), ECU_FMT(E2E_4K_META8B_HMETA64B, DW9)}},
    #endif
    // cMediaAuEcuFmtEnd

};
IDS_DATA uint8_t gFclSecureBootFail = 0x00;

/// @brief Ldpc scheduler file management
extern MediaAbortMgr_t gMediaAbortMgr;

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief - One time initialization of DSM module.\n
    Global settings for DSM, CLUSTER0 Core0 will do this job, other Backend cores(CLUSTER0 Core1/2/3)
    only initialize DSM Queues by itself

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_DsmInit(void)
{
    Error_t  error = cEcNoError;
    uint32_t sqId;
    uint32_t idx;

    Debug_Log(cLogMediaNandCh, cLogInfo, ("DSM One Time Init Start\n"));

    // Setup the track count and descritpor count
    DsmTrkNumVsDescNum_t trkDescNumCfg = GetTrkAndDescCfgNum();
    HalDsm_SetTrkAndDescNum(trkDescNumCfg);

    // Row increment configure
    HalDsm_SetRowIncrement(0);

    // LUN available counter configuration
    HalDsm_ConfigureLunAvailableCounter(7, 1);

    // Skip descriptor manager Configuration: if no resources, put the descriptors in skip fifo which is configured here
    HalDsm_ConfigureSkipDescMgr(ENABLE, DISABLE, cDsmTickTimer0, DISABLE, 0x12,1,1);

    // Skip descriptor manager skip FIFO Threshold conguration
    HalDsm_SetSkipFifoFlushThresAndTimeLimit(0x10, 0xFFFFFFFF);

    // Skip Descriptor Manager Statistic notification associate CQ for channel 0-7,8-15
    // WA: BE core0-3 use CH0-CH3 temporarily. in the final design, core0 use CH0-CH3, core1 use CH4-CH7, ..., core3 use CH12-CH15
    // TEMP FOR MEDIA only C1C0 case
    // HalDsm_SetSdmStatNotiAcq(0x11110000, 0x33332222);
    HalDsm_SetSdmStatNotiAcq(0x10310310, 0x03103103);
    // HalDsm_SetSdmStatNotiAcq(0x00000000, 0x0000);

    // Set Descriptor FIFO Weight
    HalDsm_SetSqAuxFifoDataCmpMask(0x0, 0x0, 0x0);

    // Enable the FCT resolution timer
    //HalDsm_EnableResolutionTimer(ENABLE, 1);

    // Setup DSM AIM memory
    AimSetup();

    // Set resoltion timer threshold
    HalDsm_SetDsmTickTimerThreshold(cDsmTickTimerResolution, 1);
    HalDsm_EnableDsmTickTimer(cDsmTickTimerResolution, TRUE);

    // Tick Timer0 setting for pointer posting for DSM completion SQ
    HalDsm_SetDsmTickTimerThreshold(cDsmTickTimer0, 1);
    HalDsm_EnableDsmTickTimer(cDsmTickTimer0, TRUE);
    HalDsm_ResetDsmTickTimer(cDsmTickTimer0);

    // Tick Timer1 setting for DSM completion CQ
    HalDsm_SetDsmTickTimerThreshold(cDsmTickTimer1, 1);
    HalDsm_EnableDsmTickTimer(cDsmTickTimer1, TRUE);
    HalDsm_ResetDsmTickTimer(cDsmTickTimer1);

    // Tick Timer2 setting for abort completion queue
    HalDsm_SetDsmTickTimerThreshold(cDsmTickTimer2, 1);
    HalDsm_EnableDsmTickTimer(cDsmTickTimer2, TRUE);
    HalDsm_ResetDsmTickTimer(cDsmTickTimer2);

    // Set the entry threshold and tick timer select for sumission queue
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmSqDescripterQueue, 1, cDsmTickTimer0);      // SQ Threshold for triggering Descriptor FIFO pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmSqAuxDataQueue, 1, cDsmTickTimer0);         // SQ Threshold for triggering Auxliary Data pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmSqHlbaDataQueue, 1, cDsmTickTimer0);        // SQ Threshold for triggering HLBA Data pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmSqEcConfigureQueue, 1, cDsmTickTimer0);     // SQ Threshold for triggering EC Configure pointer posting

    // Set the entry threshold and tick timer select for completion queue
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmCqTrackCompletionQueue, 1, cDsmTickTimer0); // CQ  Threshold for triggering Track Complete FIFO pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmCqAuxDataQueue, 1, cDsmTickTimer0);         // CQ Threshold for triggering Auxiliary Extract FIFO pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmCqAdminDataQueue, 1, cDsmTickTimer0);       // CQ  Threshold for triggering Admin Data FIFO pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmCqNotificationQueue, 1, cDsmTickTimer0);    // CQ Threshold for triggering Notification FIFO pointer posting
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmCqErrorQueue, 1, cDsmTickTimer0);           // CQ Threshold for triggering Error FIFO pointer posting

    // Set the entry threshold and tick timer select for abort queue
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmAbortCmplQueue, 10, cDsmTickTimer0);         // Abort Completion Queue Pointer Posting Tick Timer Select
    HalDsm_SetPtrPostEntryThresAndTickSel(cDsmAbortReqQueue, 10, cDsmTickTimer0);          // Abort Request Queue Pointer Posting Tick Timer Select

    // Enable or Disable PointerPosting
    HalDsm_EnableQueuePackPointerPosting(cDsmPackTypeSq, ENABLE);
    HalDsm_EnableQueuePackPointerPosting(cDsmPackTypeCq, ENABLE);

    // Power credit configuration
    FctPowerCreditParam_t pccConfig;
    pccConfig.field.funcId = cPccUseDefaultLevel;
    FctPcc_Configure(&pccConfig);

    // This field enable/disable the notification of skipped fifo statistic memory
    uint8_t upperBound = 6, lowerBound = 2;
    bool isNotify = FALSE;
    HalDsm_SetSkipFifoNoti(upperBound, lowerBound, isNotify);

    // Set timer selct and entry threshole for track completion queue, error queue and notification queue
    HalDsm_SetCqAcqTickSelAndEntryThreshold(cDsmCqTrackCompletionQueue, 0x0, cDsmTickTimer1);
    HalDsm_SetCqAcqTickSelAndEntryThreshold(cDsmCqErrorQueue, 0x0, cDsmTickTimer1);
    HalDsm_SetCqAcqTickSelAndEntryThreshold(cDsmCqNotificationQueue, 0x0, cDsmTickTimer1);

    // Configure available number of active lun job processor by channel
    uint32_t numOfALJP = 0xF;
    for (idx = 0; idx < MAX_HW_CHANNEL_NUM; idx++)
    {
        HalDsm_SetNumOfActiveLjp(idx, numOfALJP);
    }

    // Number of Available Job Slot for each LUN Job Processor. This is a 0's based value, MAX is 8
    uint32_t numOfJobSlot = 7;  // 0h:1 slot; 1h:2 slot; ...... 8h: 9 slot
    HalDsm_SetNumberOfAvailJobSlot(numOfJobSlot);

    // Number of jobs can be stored in job memory for CH0-7.
    uint32_t valPerCh = 7;  // 0h: 16*1 jobs; 1h: 16*2 jobs; ...... 7h:16*8 jobs
    for (idx = 0; idx < MAX_HW_CHANNEL_NUM; idx++)
    {
        HalDsm_SetJobNumInJobMem(idx, valPerCh);
    }

    // DSM global interaction configurations
    HalDsm_EnableCqRegisterReportingMode(FALSE);
    HalDsm_SelectInteractionMode(cDsmInteractionPointer);
    HalDsm_SetLbaAndAuxQueueEntrySize(cDsmHlbaQueueEntrySizeVar, cDsmAuxQueueEntrySizeVar);

    //TODO:These APIs need to be put together with the initialization of each queue.
    // DSM SQ/CQ pack enable/disable configuration
    for (sqId = cDsmSqCqPackId0; sqId < cDsmSqCqPackId4; sqId++)
    {
        if (sqId != cDsmSqCqPackId2)
        {
            HalDsm_SqPackResume(sqId, TRUE);                   //SQP enable 0-3
            HalDsm_SetCqPackErrQueueEnable(sqId, TRUE, TRUE);  //CQP enable 0-3
            HalDsm_SetCqPackErrQueueEnable(sqId, TRUE, FALSE); //Err Queue enable 0-3
        }
    }

    HalDsm_SqPackResume(cDsmSqCqPackId2, FALSE);                   //SQP enable 4-11
    HalDsm_SetCqPackErrQueueEnable(cDsmSqCqPackId2, FALSE, TRUE);  //CQP enable 4-11
    HalDsm_SetCqPackErrQueueEnable(cDsmSqCqPackId2, FALSE, FALSE); //Err Queue enable 4-11

    for (sqId = cDsmSqCqPackId4; sqId < cDsmSqCqPackIdEnd; sqId++)
    {
        HalDsm_SqPackResume(sqId, FALSE);                   //SQP enable 4-11
        HalDsm_SetCqPackErrQueueEnable(sqId, FALSE, TRUE);  //CQP enable 4-11
        HalDsm_SetCqPackErrQueueEnable(sqId, FALSE, FALSE); //Err Queue enable 4-11
    }

    // Configure the global setting for abort queue
    HalDsm_AbortRequestTimeOutSetting(cDsmTickTimer2, 0x20000);

    // Set the Srcamble Seed source for PBA, {RA[29-n:0], PLSS[1:0], AUSS IDX[n-1:0]}, 0<n<=3
    if (HalApb_GetRevision() > SOC_REV_A1) // For B0
    {
        error = HalDsm_SetRawScramblerSeedGenerationFormat(cRssGenFmtPartialRaPlssAussIdx, cAussIdxLen2bit);
    }
    else
    {
        error = HalDsm_SetRawScramblerSeedGenerationFormat(cRssGenFmtPartialRaPlssAussIdx, cAussIdxLen2bit);
    }
    ASSERT(error == cEcNoError);

    // #if (LOADER  == DISABLE)
    // uint32_t qid;

    // for (qid = cBwBx_SqSyncCmd; qid <= cBwBy_SqSyncCmd; qid++)
    // {
    //     IpcAdminCmdEntry_t * pEntry = NULL;
    //     do
    //     {
    //         pEntry = (IpcAdminCmdEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));

    //         if (pEntry != NULL)
    //         {
    //             pEntry->internal.opc = cIpcOpcBeDsmInfo;
    //             HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
    //         }
    //     } while (pEntry == NULL);
    // }
    // #endif

    #if(LOADER==DISABLE)
    smMediaFctInitInfo = 1;
    #endif
    ///---------------------------------------------------------------------------///
    Debug_Log(cLogMediaNandCh, cLogInfo, ("DSM One Time Init Done!\n"));

}
//-----------------------------------------------------------------------------
/**
    @brief - One time initialization.\n
    1. copy the Micro Sequence from DTCM to Operation Memory. The data of Micro Sequence is put
    in the source file of the each NAND Pakage. For example, the data of Micro Sequence about TSB
    is in the MS_TSB_BICS4_CTLC_512G.c.c. When adding a new NAND, need to create a new source file,
    and the file name is "MS_NAND_VENDOR_NAME.c".

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_NfidInit(void)
{
    NfidEceLut_t eceLut;
    NandPhyClockFreq_t freqMhz;
    uint32_t dqNum;
    uint32_t channelNum = 0;
    uint32_t colAddrCnt;
    uint32_t dramSize;
    uint16_t colAddr;
    uint16_t raiv[7] = {1,2,2,2,2,2,2};
    InitBootMode_t bootMode = 0;
    Debug_Log(cLogMedia, cLogInfo, ("NFID init starts here...\n"));
    DownloadMicroSequence();

    freqMhz = InitNandPhyInfo(NAND_IF_SPEED_POWER_ON);  // Power on NAND Speed is 400Mbps

    HalPmu_FwEnableNandPhyPower(ENABLE);

    dramSize = (uint32_t) (Dram_GetSize() / MBYTE);//Dram_GetTotalSize();

    /// PRE Check NAND Capacity by Dram size
    if (dramSize == 32768)      gNandCap = cNandCap_16T;
    else if (dramSize == 16384) gNandCap = cNandCap_8T;
    else                        gNandCap = cNandCap_4T;

    // temporary for PD2 case
    #if (_BOARD_TYPE_== PD2)
    gNandCap = cNandCap_16T;
    #endif

    #if (LOADER == DISABLE)
    bootMode = FirmwareConfig_GetFirmwareConfigPtr(true)->bootMode;
    #else
    bootMode = cInitBootCold;
    #endif

    for (channelNum = 0; channelNum < MAX_HW_CHANNEL_NUM; channelNum++)
    {
        HalNfid_NandPhyExternalResistorCalibrate(channelNum, 0, 1);

        if((bootMode == cInitBootCold) || (bootMode == cInitBootColdFAMode))
        {
            if (HW_TYPE == HW_TYPE_SOC)
            {
                // Below two settings may need adjust after change NAND timing mode
                // Set Clock ratio between NFID Channel Engine clock and NAND PHY clock
                HalNfid_SetClockRatio(channelNum, CLOCK_RATIO);
                // Set nfid clock unit per NAND Channel Engine clock
                HalNfid_SetClockUnitByFreq(channelNum, 0x64);// NAND PHY init under 100MHZ

                NandPhyInit(channelNum, NAND_IF_POWER_ON_MODE, freqMhz);
            }
            else
            {
                // Set Clock ratio between NFID Channel Engine clock and NAND PHY clock
                HalNfid_SetClockRatio(channelNum, CLOCK_RATIO);
                // Set nfid clock unit per NAND Channel Engine clock
                HalNfid_SetClockUnitByFreq(channelNum, 0x4b);
                // Initialize the NAND phy
                HalNfid_InitNandPhyPerCh(channelNum);

                // Set DQ/DQS Receive Type, bit17: QS_RCVTYPE, bit16:DQ_RCVTYPE
                HalNfid_ConfigDqDqsReceiverSetting(channelNum, 1, 1, 2, 0);

                // DLL bypass
                HalNfid_EnDisableDllBypassPerCh(channelNum, TRUE);
            }
        }

        // Cofigure micro sequence memory parity error control
        HalNfid_CofigureMicroSequenceMemCtrl(channelNum, FALSE, FALSE);

        // GDS initialization
        HalNfid_SetGenericDataPointerWithData(channelNum, 0, 0xA2030201);
        HalNfid_SetGenericDataPointerWithData(channelNum, 1, 0xA2030201);
        HalNfid_SetGenericDataPointerWithData(channelNum, 2, 0x02);
        HalNfid_SetGenericDataPointerWithData(channelNum, 3, 0x03);
        HalNfid_SetGenericDataPointerWithData(channelNum, 4, 0x00040000);
        HalNfid_SetGenericDataPointerWithData(channelNum, 5, 0x18000100);

        // Device setting: configure dev, vol, lun
        HalNfid_ConfigureDeviceSetting(channelNum, (DEVICE_NUM - 1), 0, 3);

        #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
        if (gNandCap == cNandCap_16T)
            HalNfid_ConfigLunBitMirrorBitmap(channelNum, 0xF0F0, 0x00);
        #endif

        HalNfid_ConfigWarmupCycle(channelNum, 0, 0, TRUE, FALSE);

        HalNfid_SetPhaseTimeOutThr(channelNum, 0x1FFF);

        // Configure the Job Memory
        if (HalApb_GetRevision() < SOC_REV_B0) //For B0
        {
            HalNfid_ConfigureJobMemory(channelNum, 0x7, 0x12);
        }

        // Phase wait time adjustment - default values
        HalNfid_ConfigurePhaseAdjustmentTimeUnits(channelNum, 0, 0);

        // Set Conditional Wait Phase Dynamic Wait Time (2 period, 1us, decremental)
        HalNfid_SetPhaseDynamicWaitTimeMethod(channelNum, 4, 10, 0);

        // Set wait time for phase wait time pointers

        // Specific wait time pointers
        if (HW_TYPE == HW_TYPE_SOC)
        {
            // reset      100 us (1000 X 100ns)
            HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Reset, PHASE_WAIT_TIME_RESET_SOC);
        }
        else
        {
            // reset   5 us (50 X 100ns)
            HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Reset, PHASE_WAIT_TIME_RESET_NOT_SOC);
        }

        // prog      40 us (400 X 100ns)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Prog, PHASE_WAIT_TIME_PROG);

        // read       3 us (100 X 100ns)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Read, PHASE_WAIT_TIME_READ);

        // erase       2 ms (20000 x 100 ns)
        if (gNandCap == cNandCap_16T)
        {
            HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Erase, PHASE_WAIT_TIME_ERASE_1);
        }
        else
        {
            HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_Erase, PHASE_WAIT_TIME_ERASE);
        }
        // snap read  200 us (2000 X 100ns)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_SnapRead, PHASE_WAIT_TIME_SNAPREAD);

        // cache read  14 us (140 X 100ns)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_CacheRead, PHASE_WAIT_TIME_CACHEREAD);

        // read status  5 us (50 X 100ns)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_GetSetFeat, PHASE_WAIT_TIME_GETSETFEAT);

        //Generic Phae wait time pointers
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_1us, 10);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_5us, 50);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_10us, 100);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_20us, 200);
        #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_AIPR, 30); // 30 * 100 ns = 3 us
        // HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_AIPR, 40);
        #else
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_AIPR, 20);
        #endif
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_30us, 300);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_40us, 400);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_50us, 500);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_60us, 600);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_70us, 700);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_80us, 800);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_90us, 900);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_100us, 1000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_200us, 2000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_300us, 3000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_400us, 4000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_500us, 5000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_600us, 6000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_700us, 7000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_800us, 8000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_900us, 9000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_1ms, 10000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_2ms, 20000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_3ms, 30000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_4ms, 40000);
        HalNfid_SetPhaseWaitTimePointerWithTime(channelNum, PhaseWaitTimePointer_5ms, 50000);

        // Set dll bypass delay, for lun0, lun1, lun2, lun 3
        HalNfid_SetDllBypassDelayPerLun(channelNum, 0, NAND_DLL_DELAY_TEST);
        HalNfid_SetDllBypassDelayPerLun(channelNum, 1, NAND_DLL_DELAY_TEST);
        HalNfid_SetDllBypassDelayPerLun(channelNum, 2, NAND_DLL_DELAY_TEST);
        HalNfid_SetDllBypassDelayPerLun(channelNum, 3, NAND_DLL_DELAY_TEST);

        // Controls the delay from RE toggle to NFID advance Data PHY FIFO read pointer
        HalNfid_SetReToggleDelayToDataFifoRptr(channelNum, NAND_RPTR_DLY_CFG);

        // Controls the delay from NFID toggles RE to NDPHY latches DQ
        HalNfid_SetSdrReToDqsDelay(channelNum, NAND_SDR_RE_DLY_CFG);

        // Set QS gating window control
        HalNfid_SetDqsGatingWindow(channelNum, NAND_QS_GATE_DLY_CFG);

        // Enable or disable DQS gating
        HalNfid_EnDisableDqsGating(channelNum, NAND_QS_GATE_EN);

        for (dqNum = 0; dqNum < 8; dqNum++)
        {
            HalNfid_SetDqWrDelay(channelNum, dqNum, 1);
        }

        // Setup the Row-Address Increment Values, location and range
        HalNfid_ConfigureRowAddressIncrement(channelNum, 0, 16, raiv);

        // Col addr configure - CAM=1 mode
        // There are 8 registers so divide page into sections
        for (colAddrCnt = 0; colAddrCnt < NFID_SUPPORT_COLADDR_NUM; colAddrCnt++)
        {
            colAddr = (uint16_t)((colAddrCnt * NAND_PAGE_SIZE) / NFID_SUPPORT_COLADDR_NUM);
            if ((colAddr % 2) != 0)
            {
                colAddr++;
            }
            HalNfid_ConfigureColumnAddress(channelNum, colAddrCnt, colAddr);
        }

        // Set NFID Pull up and down for DQS_C Pad
        HalNfid_SetDqsPadUpAndDown(channelNum, TRUE, TRUE); //dqs_c pull down=0, pull up=1

        // Set Micro sequence pointer for assertion event
        uint32_t aseVolLunSelPointer;
        uint32_t aseDeviceRstPointer;
        uint32_t aseLunRstPointer;
        NandPkg_GetAseVolLunSelPointer(&aseVolLunSelPointer, &aseDeviceRstPointer, &aseLunRstPointer);
        HalNfid_SetAssertOpMsPtr(channelNum, aseVolLunSelPointer, aseDeviceRstPointer, aseLunRstPointer);
        HalNfid_EnDisableLunResetAssertEvent(channelNum, TRUE);

        // Weak job abort configuration
        HalNfid_WeakJobAbortConfiguration(channelNum, FALSE, FALSE);
        /// Phase timeout
        //HalNfid_SetPhaseTimeOutThr(channelNum, 200);
        /// Configure micro sequence IPR exception Operation
        HalNfid_EnDisableIprExceptionOp(channelNum, FALSE, FALSE);

        /// Specify the maximum number FCT Descriptors that can be executed simultaneously during Interleave Plane Read.
        HalNfid_SetIprExceptionJobNumber(channelNum, NAND_PLANES);

        if (HalApb_GetRevision() > SOC_REV_A1) // For B0
        {
            HalNfid_EnDisableIprJobPriority(channelNum, TRUE);
            #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
            HalNfid_SetIprExceptionWaitTime(channelNum, cNfidIprExcWaitTime1000ns);
            #else
            HalNfid_SetIprExceptionWaitTime(channelNum, cNfidIprExcWaitTime0ns);
            #endif
        }

        HalNfid_ConfigureReadAndProgramWeight(channelNum, FALSE, 1, 1);
        HalNfid_ConfigureJobsPriorityWeight(channelNum, 1, 1);

        /// Configure Suspend exception Operation
        HalNfid_SetJobEnterSuspendStateTimes(channelNum, 0, 0);//Set 0 no limit times,all read suspend!//
        HalNfid_ConfigSuspendPhaseWaitTimeAdjustment(channelNum, 0, 1000);
        HalNfid_SetSuspendMinWaitTime(channelNum, SUSPEND_PROG_WAIT_TIME, SUSPEND_ERASE_WAIT_TIME);
        HalNfid_ConfigSuspendExceptionSwitching(channelNum, 0x05);
        HalNfid_ConfigSuspendedJobImmuneBit(channelNum, 0, 0);
        HalNfid_SetSuspendDesiredDurationTime(channelNum, 0, 0);
        HalNfid_SetSuspendAccumulationTime(channelNum, SUSPEND_PROG_ACCM_TIME, SUSPEND_ERASE_ACCM_TIME);
        //1P Tlc 0x0400~01R 0x0800~02R 0x1000~04R 0x1800~06R 0x2000~08R//W MAX
        //1P Tlc 0x2800~10R 0x3000~12R 0x3800~14R 0x4000~16R 0x4800~18R//W MAX
        //2P Tlc 0x05a0~01R 0x0b40~02R 0x1680~04R 0x21C0~06R 0x2d00~08R//W MAX
        //2P Tlc 0x3840~10R 0x4380~12R 0x4ec0~14R 0x5a00~16R 0x6540~18R//W MAX
        //1P Tlc 0x03a0~01R 0x0800~02R 0x0f90~04R 0x17c0~06R 0x2000~08R//E MAX
        //1P Tlc 0x2740~10R 0x2f80~12R 0x37c0~14R 0x3f20~16R 0x4740~18R//E MAX
        //2P Tlc 0x0520~01R 0x0b40~02R 0x15b0~04R 0x2100~06R 0x2c60~08R//E MAX
        //2P Tlc 0x36c0~10R 0x4200~12R 0x4d60~14R 0x57c0~16R 0x6320~18R//E MAX

        // Prepare suspend lookup table 0
        // Erase   : Suspend, TLC single plane resume
        // Prgoram : LUN 0 suspend/resume
        eceLut.field.ES.SusMsPtr = USEQ_OP_C_MS_ERASE_SUSPEND;
        eceLut.field.ES.ResMsPtr = USEQ_OP_C_MS_SP_TLC_ERASE_RESUME;
        eceLut.field.PS.SusMsPtr = USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN0;
        eceLut.field.PS.ResMsPtr = USEQ_OP_C_MS_PROGRAM_RESUME_LUN0;
        HalNfid_SetEceLookupTable(channelNum, cNfidEceLut0, eceLut);

        // Prepare suspend lookup table 1
        // Erase   : Suspend, TLC multi plane resume
        // Prgoram : LUN 1 suspend/resume
        eceLut.field.ES.SusMsPtr = USEQ_OP_C_MS_ERASE_SUSPEND;
        eceLut.field.ES.ResMsPtr = USEQ_OP_C_MS_MP_TLC_ERASE_RESUME;
        eceLut.field.PS.SusMsPtr = USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN1;
        eceLut.field.PS.ResMsPtr = USEQ_OP_C_MS_PROGRAM_RESUME_LUN1;
        HalNfid_SetEceLookupTable(channelNum, cNfidEceLut1, eceLut);

        // Prepare suspend lookup table 2
        // Erase   : Suspend, SLC single plane resume
        // Prgoram : Lun 2 suspend/resume
        eceLut.field.ES.SusMsPtr = USEQ_OP_C_MS_ERASE_SUSPEND;
        eceLut.field.ES.ResMsPtr = USEQ_OP_C_MS_SP_SLC_ERASE_RESUME;
        eceLut.field.PS.SusMsPtr = USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN2;
        eceLut.field.PS.ResMsPtr = USEQ_OP_C_MS_PROGRAM_RESUME_LUN2;
        HalNfid_SetEceLookupTable(channelNum, cNfidEceLut2, eceLut);

        // Prepare suspend lookup table 3
        // Erase   : Suspend, SLC multi plane resume
        // Prgoram : Lun 3 suspend/resume
        eceLut.field.ES.SusMsPtr = USEQ_OP_C_MS_ERASE_SUSPEND;
        eceLut.field.ES.ResMsPtr = USEQ_OP_C_MS_MP_SLC_ERASE_RESUME;
        eceLut.field.PS.SusMsPtr = USEQ_OP_C_MS_PROGRAM_SUSPEND_LUN3;
        eceLut.field.PS.ResMsPtr = USEQ_OP_C_MS_PROGRAM_RESUME_LUN3;
        HalNfid_SetEceLookupTable(channelNum, cNfidEceLut3, eceLut);

        /// Configure Exceptional State time limit include Cache read, IPR and data-in Suspend.(To do)
        // HalNfid_SetExceptionTimeLimt(channelNum, 0, 0, 0);
    }

    Debug_Log(cLogMediaNandCh, cLogInfo, ("NFID One Time Init Done!\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief - NandPkg One time initialization.\n
    FW should reset all the nand target, and get the nand flash topo through read id
    and read other inforamtions which FW want to get, then FW should change the nand
    driver strength, set the timing mode through the set feature.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_NandPkgInit(void)
{
    IpcAdminCmdEntry_t* pEntry = NULL;
    uint32_t qid;

    // CLUSTER0 CORE0 Nand flash topo scan flow
    NandPkg_SetupNandFlash(NAND_IF_TYPE,NAND_IF_MODE, NAND_IF_SPEED_POWER_ON);

    #if (LOADER  == DISABLE)
    uint64_t axiAddr = HalCpu_GetAxiAddr((uint64_t)&gFcl.nandPkgTopoInfo);

    for (qid = cBwBx_SqSyncCmd; qid <= cBwBy_SqSyncCmd; qid++)
    {
        // push the FLC information into the IPC queue cBe0IpcSyncInfoToBe1
        pEntry = NULL;

        do
        {
            pEntry = (IpcAdminCmdEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
            if (pEntry != NULL)
            {
                pEntry->internal.opc = cIpcOpcBeNandInfo;
                *(uint64_t*)&(pEntry->internal.msg[0]) = axiAddr;

                // Update the write pointer
                HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
            }
        } while (pEntry == NULL);
    }

    // Init Finish
    #endif

}

//-----------------------------------------------------------------------------
/**
    @brief - FLC One time initialization
    Cluster0 CORE0 does the ssd memory allocation flow, other cores in Cluster0
    wait for the information posted by Core0 throngh the IPC Queue

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_FlcInit(void)
{
    IpcAdminCmdEntry_t* pEntry = NULL;
    void* ssdMemoryAddr;
    // CLUSTER1 CORE0 allocate SSD memory,then get the start addr
    ssdMemoryAddr = smMediaSSD;
    ASSERT(ssdMemoryAddr != NULL);

    FclLib_FlcOneTimeInit((uint64_t)ssdMemoryAddr, SSD_TOTAL_NUM, WRITE_SSD_NUM_PER_CORE, READ_SSD_NUM_PER_CORE);

    FclLib_SetupFlcSsdTable(WRITE_SSD_NUM_PER_CORE, READ_SSD_NUM_PER_CORE);

    #if (LOADER  == DISABLE)
    uint64_t axiAddr = HalCpu_GetAxiAddr((uint64_t)&gFcl.flcTopInfo);
    uint32_t qid;

    for (qid = cBwBx_SqSyncCmd; qid <= cBwBy_SqSyncCmd; qid++)
    {
        // push the FLC information into the IPC queue cBe0IpcSyncInfoToBe1
        pEntry = NULL;

        do
        {
            pEntry = (IpcAdminCmdEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));

            if (pEntry != NULL)
            {
                pEntry->internal.opc = cIpcOpcBeFlcInfo;
                *(uint64_t*)&(pEntry->internal.msg[0]) = axiAddr;

                // Update the write pointer
                HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
            }
        } while (pEntry == NULL);
    }
    #endif

    Debug_Log(cLogMedia, cLogInfo, ("FCL One Time Init Done\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief - Ecu One time initialization.\n
    Ecu au format decide the data transfer size in write/read path, so when ECU
    set up process, FW shoude set up the ecu au format for back end and end to
    end.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_EcuInit(void)
{
    Error_t error = cEcNoError;
    uint32_t idx;

    MEM_CLR((void *)gFcl.flcEcuAuFmtInfo, sizeof(gFcl.flcEcuAuFmtInfo));

    // Configure the ECU channel arbitraction Scheme.
    HalEcu_CfgFairnessMode(0x3);

    // Scrambler seed configure, including seed select, seed value, seed mask configuration
    HalEcu_SetScramblerMixedMask(0x0);
    HalEcu_SetScramblerSeedReg(0xA2000000);
    HalEcu_SelScramblerSeedLut(cEcuScrSeedSelRomLut);

    /// Enable erase page detection
    HalEcu_EnDisableEpTrkError(FALSE);

    /// Enable Error out of limit
    HalEcu_EnDisableEolTrkError(TRUE);

    // RAID configure: disable RAID
    HalEcu_EnDisableRaid(FALSE);

    // Configure the AU converstion table
    for (idx = 0; idx < 64; idx++)
    {
        error |= HalEcu_SetAuIdConversionTable(idx, 0);
    }

    // Set IDEC 1_Bit Maximum Number of Iterations
    error |= HalEcu_SetMaxRetryIterNum(cEcuIdec1BitRetry, cEcuMaxIterSet0, 0x60);
    error |= HalEcu_SetMaxRetryIterNum(cEcuIdec1BitRetry, cEcuMaxIterSet1, 0x20);
    error |= HalEcu_SetMaxRetryIterNum(cEcuIdec1BitRetry, cEcuMaxIterSet2, 0x40);
    error |= HalEcu_SetMaxRetryIterNum(cEcuIdec1BitRetry, cEcuMaxIterSet3, 0x7F);

    // Set fast retry Maximum Number of Iterations
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecFastRetry, cEcuMaxIterSet0, 0x14);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecFastRetry, cEcuMaxIterSet1, 0x0A);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecFastRetry, cEcuMaxIterSet2, 0x20);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecFastRetry, cEcuMaxIterSet3, 0x28);

    // Set deep retry Maximum Number of Iterations
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecDeepRetry, cEcuMaxIterSet0, 0x20);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecDeepRetry, cEcuMaxIterSet1, 0x0A);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecDeepRetry, cEcuMaxIterSet2, 0x14);
    error |= HalEcu_SetMaxRetryIterNum(cEcuRdecDeepRetry, cEcuMaxIterSet3, 0x28);

    // Set the IDEC global configure0
    error |= HalEcu_EnDisableErrCntIncludeParity(cEcuSelIdec, TRUE);

    // Set the RDEC global configure0
    /// MARVELL RECOMMEND
    if (HalApb_GetRevision() > SOC_REV_A0) // For B0 and A1
    {
        error |= HalEcu_EnDisableErrCntIncludeParity(cEcuSelRdec, TRUE);
    }

    if (HalApb_GetRevision() < SOC_REV_B0) // For Ax
    {
        error |= HalEcu_EnDisableEarlyTerm(cEcuSelIdec, TRUE);
    }

    HalEcu_SetIdecConvergeProfileAdjust(TRUE, 0x1, 0x0);

    //These registers have been renamed in the latest design for ECU IDEC/RDEC/END clock gating
    HalEcu_SetIdecDebugProfileAdjust(0xF, 0x1);
    HalEcu_SetLdpcEncConfig(0x7);

    // RDEC configure
    HalEcu_SetFastRetryOnGoodCwThr(0x80);
    HalEcu_SetRdec1BitLlrLut(0xC, 0x13);
    HalEcu_SetRdec2BitLlrLut(0x13, 0x1C, 0x0C, 0x03);  // -12, -3, 12, 3
    HalFct_SetReadRetryDecType(0x2);                   // 2-Bit Type (2 or 1)
    HalBds_Set2BitConvertLut(0xE44E);                  // Disable Effective AU Invert (if EAI enable -> 0xB11B)

    HalEcu_EnDisableDeepRetryLlrLutBypass(FALSE);

    // Syndrome Over-Limt Threshold for LDPC code 0-3.
    HalEcu_SetLdpcOverLimitThr(0x80, 0x80, 0x80, 0x80);

    error |= HalEcu_SetRdecQScale(cEcuRdecDeepRetryQScalB, 0x9A);
    error |= HalEcu_SetRdecQScale(cEcuRdecDeepRetryQScalA, 0x8);
    error |= HalEcu_SetRdecQScale(cEcuRdecFastRetryQScalB, 0x78);
    error |= HalEcu_SetRdecQScale(cEcuRdecFastRetryQScalA, 0x8);

    // According to the encoding and decoding ability, sort LDPC scheduler files from strong to weak
    // gLdpcSchManager will be resorted in this function, and it is the base of EcuLdpcDownLoad() and
    // SetupEcuAuFmt(), this function shall be called prior to the later two.
    BEGIN_MULTI_CS(cSpinLockFwDramMemory)
    if(CheckLdpcSchFilesIntegrity() == cEcNoError)
    {
        SortLdpcSchFiles();
        // LDPC Scheduler File Download
        EcuLdpcDownLoad(FALSE);
    }
    #if (_FWSIGN_ == FWSIGN_AES)
    // If secure boot failed, retry cause slot had been recovered
    else if(CheckLdpcSchFilesIntegrity() == cEcNoError)
    {
        SortLdpcSchFiles();
        // LDPC Scheduler File Download
        EcuLdpcDownLoad(FALSE);
    }
    #endif
    else
    {
        Debug_Log(cLogMedia, cLogError, ("Ldpc Init error!\n"));
        ASSERT(0);
    }
    END_MULTI_CS(cSpinLockFwDramMemory)
    // Backend ECU AU format and End2End AU format setup
    SetupEcuAuFmt();

    // Set up DREM memory
    Ecu_DremSetup();

    // Set the data purge buffer
    uint32_t *pPurgeDataAxiAddr = MEM_AllocSids(gFcl.fclEcuMaxAuSize, 4);
    uint64_t purgeDataAxiAddr   = HalCpu_GetAxiAddr((uint64_t)pPurgeDataAxiAddr);
    HalEcu_SetupDataPurgeBuffer(LOW32(purgeDataAxiAddr), LOW8(HIGH32(purgeDataAxiAddr)));

    RaidModeSelect(cEcuRaidModeExternal);

    if (error)
    {
        Debug_Log(cLogMedia, cLogError, ("ECU Init error!\n"));
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("ECU One Time Init Done!\n"));
    }
}

//-----------------------------------------------------------------------------
/**
	The DREM has 8 entries, and each entry contains the following sub-entries:
	Codeword Memory (CWM)
	Bin Index Memory (BIM)
**/
//-----------------------------------------------------------------------------
static void Ecu_DremSetup(void)
{
    EcuDremConfig_t dremInfo;
    uint32_t cmwNumEntry = 8;
    uint32_t bimNumEntry = 8;
    uint32_t cwsize;

    /*Codeword Memory allocate*/
    cwsize = rEcu.readRetryExternalMemoryPartitionSize.b.ECU_RRT_MAX_CW_SIZE;
    Debug_Log(cLogMediaNandCh, cLogDebug, ("DREMSetup Max CW size = %d \n", cwsize));

    dremInfo.cwmNumEntry = cmwNumEntry;
    dremInfo.cwmMemSize = dremInfo.cwmNumEntry * 3 * cwsize; //total CWM size

    void* cwmMemAddr = DDR_AllocBuffer("DREMSetup cwmMem", dremInfo.cwmMemSize, 32);
    MEM_CLR(cwmMemAddr, ALIGN_CEIL(dremInfo.cwmMemSize, 8));
    Debug_Log(cLogMediaNandCh, cLogDebug, ("DREMSetup cwmMemAddr:0x%x\n", cwmMemAddr));
    ASSERT(cwmMemAddr != NULL);

    if(HalEcu_SetDeepRetryCwMem((uint64_t)cwmMemAddr) != cEcNoError)
    {
        Debug_Log(cLogMediaNandCh, cLogDebug, ("DREM CWM Address is not 32 byte align :0x%x\n", cwmMemAddr));
    }

    /*Bin Index Memory allocate*/
    dremInfo.bimNumEntry = bimNumEntry;
    dremInfo.bimMemSize = dremInfo.bimNumEntry * 8 * cwsize; //total BIM size
    void* bimMemAddr = DDR_AllocBuffer("DREMSetup bimMem",dremInfo.bimMemSize, 32);
    MEM_CLR(bimMemAddr, ALIGN_CEIL(dremInfo.bimMemSize, 8));
    Debug_Log(cLogMediaNandCh, cLogDebug, ("DREMSetup bimMemAddr:0x%x\n", bimMemAddr));
    ASSERT(bimMemAddr != NULL);

    if(HalEcu_SetDeepRetryBinIdxMem((uint64_t)bimMemAddr) != cEcNoError)
    {
        Debug_Log(cLogMediaNandCh, cLogDebug, ("DREM BIM Address is not 32 byte align :0x%x\n", bimMemAddr));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief - FCT One time initialization.\n

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_FctInit(void)
{
    HalFct_FctNandFlashIntEnable(TRUE);

    // Set the DSM interrupt threshold
    HalFct_DsmTrkIntThr(0xFFF);

    Debug_Log(cLogMedia, cLogInfo, ("FCT One Time Init Done..\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of Backend Data Storage(BDS).\n

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_BdsInit(void)
{
    uint32_t ch = 0;
    HalBds_InitBufferSlot(BDS_SLOT_SIZE, BDS_TOTAL_SLOT_NUM);
    HalBds_SetSharedProgramSlotNum(BDS_SHARED_PROGRAM_SLOT_NUM);
    HalBds_SetSharedReadSlotNum(BDS_SHARED_READ_SLOT_NUM);

    for (ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
    {
        HalBds_SetDedicatedProgramSlotNumPerCh(ch, 0x02);
        HalBds_SetDedicatedReadSlotNumPerCh(ch, 0x02);
    }
    Debug_Log(cLogMedia, cLogInfo, ("BDS Init Done.\n"));
}
//-----------------------------------------------------------------------------
/**
    @brief configure the FCT soft reset, after doing these, the FCT will be reset.

    @param[in] none

    @return    none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void FclLib_FctSoftReset(void)
{
    //Stop and abort FCT AXI Master Ports' activities
    HalDsm_ForceAbortOnGoingAxiWriteTraffic(TRUE);
    HalDsm_ForceAbortOnGoingAxiReadTraffic(TRUE);
    HalEcu_IntfCtrlOperation(cEcuIntfCtrlAxi|cEcuIntfCtrlHwll|cEcuIntfCtrlHostReadNoti);
    HalBds_AxiMastPortReset(TRUE);
    Mrvl_WaitUntil(HalDsm_GetStatusOfAbortAxiWriteTraffic(), 2000000, NULL);
    Mrvl_WaitUntil(HalDsm_GetStatusOfAbortAxiReadTraffic(), 2000000, NULL);
    Mrvl_WaitUntil(HalBds_GetAxiMastPortResetWriteStatus(), 2000000, NULL);
    Mrvl_WaitUntil(HalBds_GetAxiMastPortResetReadStatus(), 2000000, NULL);
    Mrvl_WaitUntil(HalEcu_GetIntfCtrlOperationStatus(cEcuIntfCtrlHwll), 2000000, NULL);
    Mrvl_WaitUntil(HalEcu_GetIntfCtrlOperationStatus(cEcuIntfCtrlHostReadNoti), 2000000, NULL);
    Mrvl_WaitUntil(HalEcu_GetIntfCtrlOperationStatus(cEcuIntfCtrlAxi), 2000000, NULL);
    HalEcu_SoftReset(TRUE);
    HalFlc_Reset(TRUE);
    HalBds_SoftReset(TRUE);
    HalDsm_Reset(TRUE);
    for(uint32_t ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
    {
        HalNfid_SoftReset(ch, TRUE);
    }
    HalFct_LogicReset(TRUE);
    //clearing the AXI Master Abort Bit
    HalDsm_ForceAbortOnGoingAxiWriteTraffic(FALSE);
    HalDsm_ForceAbortOnGoingAxiReadTraffic(FALSE);
    HalBds_AxiMastPortReset(FALSE);
    HalEcu_IntfCtrlOperation(cEcuIntfCtrlNone);

    //Clear the Reset Bit,release the soft reset.
    HalEcu_SoftReset(FALSE);
    HalFlc_Reset(FALSE);
    HalBds_SoftReset(FALSE);
    HalDsm_Reset(FALSE);
    for(uint32_t ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
    {
        HalNfid_SoftReset(ch, FALSE);
    }
    HalFct_LogicReset(FALSE);

    Debug_Log(cLogMediaNandCh, cLogInfo, ("Fct Soft Reset Done\n"));
}

//-----------------------------------------------------------------------------
//  Private function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief - Download the Micro sequence temporary stored in the DTCM to the Operation memory.

    @param[in] none

    @return none
**/
//-----------------------------------------------------------------------------
static void DownloadMicroSequence(void)
{
    uint32_t opSize;
    uint32_t *opSrcMem;
    uint32_t opDesMem;
    uint32_t opBeginSignature;
    uint32_t opBaseAddr;
    uint32_t opEndSignature;

    uint32_t bcSize;
    uint32_t *bcSrcMem;
    uint32_t bcDesMem;
    uint32_t bcBeginSignature;
    uint32_t bcBaseAddr;
    uint32_t bcEndSignature;

    uint32_t ch;
    XorCopyCommand_t copyCmd = {0};
    bool bTimeout = false;

    /// --------------------------------------------------------- ///
    /// --------------------------------------------------------- ///
    /// --------- R8 DTCM temp store opearation memory  --------- ///
    /// --------------------------------------------------------- ///
    /// --------------------------------------------------------- ///
    extern unsigned int Image$$IDS_NFID_MS_OP$$Base;
    extern unsigned int Image$$IDS_NFID_MS_OP$$Length;
    extern unsigned int Image$$IDS_NFID_MS_OP$$Limit;

    opBeginSignature = Image$$IDS_NFID_MS_OP$$Base;
    opBaseAddr = (uint32_t)&Image$$IDS_NFID_MS_OP$$Limit;
    opEndSignature = *(uint32_t *)(opBaseAddr - MS_SIGNATURE_OFFSET * sizeof(uint32_t));

    opSrcMem = &Image$$IDS_NFID_MS_OP$$Base + MS_SIGNATURE_OFFSET;
    opSize = ((uint32_t)&Image$$IDS_NFID_MS_OP$$Length - 2 * sizeof(uint32_t)) / sizeof(uint32_t);

    // Download Operation memory
    if (opBeginSignature == MS_BEGIN_SIGNATURE && (opEndSignature == MS_END_SIGNATURE))
    {
        Debug_Log(cLogMedia, cLogInfo, ("Operation Sequence Download Dst:%x, Src:%x, Size:%x\n", HW_OP_MEM_BASE_ADDR, opSrcMem, opSize));
        for (ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
        {
            opDesMem = HW_OP_MEM_BASE_ADDR + ch * HW_OP_BC_MEM_SIZE_EACH_CH;

            copyCmd.addrMode = 1;
            copyCmd.address.linear.src = (uint32_t)opSrcMem;
            copyCmd.byteCount = opSize * 4;
            copyCmd.address.linear.dest = opDesMem;
            copyCmd.blockCount = 1;
            // Debug_Log(cLogMedia, cLogInfo, ("test Operation Sequence Download Dst:%x, Src:%x, Size:%x\n", (uint32_t)copyCmd.address.linear.dest, (uint32_t)copyCmd.address.linear.src, copyCmd.byteCount));
            HalXor_StartCopy(&copyCmd);
            Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
            if (bTimeout == true)
            {
                Debug_Log(cLogDram, cLogInfo, ("Xor copy failed\n"));
            }
        }
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("Operation Sequence Memory Signature Error Begin:%x:%x End %x:%x!\n", &opBeginSignature, opBeginSignature, &opEndSignature, opEndSignature));
        ASSERT(0);
    }

    /// --------------------------------------------------------- ///
    /// --------------------------------------------------------- ///
    /// ------ R8 DTCM temp store bus control table memory ------ ///
    /// --------------------------------------------------------- ///
    /// --------------------------------------------------------- ///
    /*
        ---------------------------------------------------------
        | NAND type | FW type | Capacity | busTbl               |
        | BiCS6     | ALL     | ALL      | IDS_NFID_MS_BC       |
        | BiCS5     | SBL     | ALL      | IDS_NFID_MS_BC       |
        | BiCS5     | Main    | 4TB      | IDS_NFID_MS_BC_WOIF  |
        | BiCS5     | Main    | 8TB      | IDS_NFID_MS_BC       |
        | BiCS5     | Main    | 16TB     | IDS_NFID_MS_BC       |
        ---------------------------------------------------------
    */
    #if ((LOADER == DISABLE) && (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G))
    uint8_t nandId4D[6] = NAND_ID_4D;
    DeviceProperty_t* pDeviceproperty = (DeviceProperty_t *)HW_DDR_R8DP_ADDR;
    // Debug_Log(cLogMedia, cLogInfo, ("[FCL] Device property nand ID %2X_%2X_%2X_%2X_%2X_%2X\n",
    //           pDeviceproperty->nandId.nandID[0], pDeviceproperty->nandId.nandID[1], pDeviceproperty->nandId.nandID[2],
    //           pDeviceproperty->nandId.nandID[3], pDeviceproperty->nandId.nandID[4], pDeviceproperty->nandId.nandID[5]));

    if (!(MEM_CMP(pDeviceproperty->nandId.nandID, nandId4D, sizeof(uint8_t) * 6)))
    {
        Debug_Log(cLogMedia, cLogInfo, ("Load Bus Control Table w/o IF chip\n"));
        extern unsigned int Image$$IDS_NFID_MS_BC_WOIF$$Base;
        extern unsigned int Image$$IDS_NFID_MS_BC_WOIF$$Length;
        extern unsigned int Image$$IDS_NFID_MS_BC_WOIF$$Limit;

        bcBeginSignature = Image$$IDS_NFID_MS_BC_WOIF$$Base;
        bcBaseAddr = (uint32_t)&Image$$IDS_NFID_MS_BC_WOIF$$Limit;
        bcEndSignature = *(uint32_t *)(bcBaseAddr - MS_SIGNATURE_OFFSET * sizeof(uint32_t));

        bcSrcMem = &Image$$IDS_NFID_MS_BC_WOIF$$Base + MS_SIGNATURE_OFFSET;

        bcSize = ((uint32_t)&Image$$IDS_NFID_MS_BC_WOIF$$Length - 2 * sizeof(uint32_t)) / sizeof(uint32_t);
    }
    else
    #endif
    {
        Debug_Log(cLogMedia, cLogInfo, ("Load Bus Control Table\n"));
        extern unsigned int Image$$IDS_NFID_MS_BC$$Base;
        extern unsigned int Image$$IDS_NFID_MS_BC$$Length;
        extern unsigned int Image$$IDS_NFID_MS_BC$$Limit;

        bcBeginSignature = Image$$IDS_NFID_MS_BC$$Base;
        bcBaseAddr = (uint32_t)&Image$$IDS_NFID_MS_BC$$Limit;
        bcEndSignature = *(uint32_t *)(bcBaseAddr - MS_SIGNATURE_OFFSET * sizeof(uint32_t));

        bcSrcMem = &Image$$IDS_NFID_MS_BC$$Base + MS_SIGNATURE_OFFSET;

        bcSize = ((uint32_t)&Image$$IDS_NFID_MS_BC$$Length - 2 * sizeof(uint32_t)) / sizeof(uint32_t);
    }

    // Downlaod Bus Control memory
    if (bcBeginSignature == MS_BEGIN_SIGNATURE && (bcEndSignature == MS_END_SIGNATURE))
    {
        Debug_Log(cLogMedia, cLogInfo, ("Bus Control Download Dst:%x, Src:%x, Size:%x\n", HW_BC_MEM_BASE_ADDR, bcSrcMem, bcSize));
        for (ch = 0; ch < MAX_HW_CHANNEL_NUM; ch++)
        {
            bcDesMem = HW_BC_MEM_BASE_ADDR + ch * HW_OP_BC_MEM_SIZE_EACH_CH;

            copyCmd.addrMode = 1;
            copyCmd.address.linear.src = (uint32_t)bcSrcMem;
            copyCmd.byteCount = bcSize * 4;
            copyCmd.address.linear.dest = bcDesMem;
            copyCmd.blockCount = 1;
            // Debug_Log(cLogMedia, cLogInfo, ("test Operation Sequence Download Dst:%x, Src:%x, Size:%x\n", (uint32_t)copyCmd.address.linear.dest, (uint32_t)copyCmd.address.linear.src, copyCmd.byteCount));
            HalXor_StartCopy(&copyCmd);
            Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 1000, &bTimeout);
            if (bTimeout == true)
            {
                Debug_Log(cLogDram, cLogInfo, ("Xor copy failed\n"));
            }
        }
    }
    else
    {
        Debug_Log(cLogMedia, cLogInfo, ("Bus Control Memory Signature Error!\n"));
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief configure the raid mode

    @param[in] raidMode             raid mode
                                    - 0:normal mode
                                    - 1:extend mode
                                    - 2:external mode

    @return    none
**/
//-----------------------------------------------------------------------------
static void RaidModeSelect(EcuRaidMode_t raidMode)
{
    bool enSlotLut; // LUT enable or disable
    uint32_t slotSize;
    uint32_t internalSlotCnt;
    uint32_t extendedSlotCnt;
    uint32_t externalSlotCnt;
    uint32_t error = cEcNoError;

    enSlotLut = RAID_LUT_ENABLE;
    slotSize = HalEcu_GetRaidSlotSize();
    HalEcu_EnDisableRaid(ENABLE);

    switch (raidMode)
    {
    case cEcuRaidModeNormal:
    {
        internalSlotCnt = RAID_INTERNAL_BUF_SIZE / slotSize;
        error = HalEcu_SetRaidNormalMode(internalSlotCnt, enSlotLut, slotSize);
        Debug_Log(cLogMedia, cLogInfo, ("[RAID] Normal Mode, Slot Size[%x] InC[%x] LUT|%s\n", slotSize, internalSlotCnt, (enSlotLut ? "TRUE" : "FALSE")));
        break;
    }
    case cEcuRaidModeExtended:
    {
        internalSlotCnt = RAID_INTERNAL_BUF_SIZE / slotSize;
        extendedSlotCnt = RAID_EXTENDED_MAX_BUF_CNT - internalSlotCnt;
        // void *pExtendAddr = MEM_AllocBuffer(slotSize * extendedSlotCnt, 4);
        void *pExtendAddr = DDR_AllocBuffer("Alloc RAID extended buf", slotSize * extendedSlotCnt, 8);
        ASSERT(pExtendAddr != NULL);
        MEM_CLR(pExtendAddr, ALIGN_CEIL(slotSize * extendedSlotCnt, 8));
        error = HalEcu_SetRaidExtendedMode((uint64_t)pExtendAddr, internalSlotCnt, extendedSlotCnt, enSlotLut, slotSize);
        Debug_Log(cLogMedia, cLogInfo, ("[RAID] Extended Mode, Slot Size[%x] InC[%x] ExC[%x] LUT|%s\n", slotSize, internalSlotCnt, extendedSlotCnt, (enSlotLut ? "TRUE" : "FALSE")));
        break;
    }
    case cEcuRaidModeExternal:
    {
        internalSlotCnt = RAID_INTERNAL_BUF_SIZE / slotSize;
        externalSlotCnt = RAID_EXTERNAL_MAX_BUF_CNT;
        // void *pExternalAddr = MEM_AllocBuffer(slotSize * externalSlotCnt, 4);
        void *pExternalAddr = DDR_AllocBuffer("Alloc RAID external buf", slotSize * externalSlotCnt, 8);
        ASSERT(pExternalAddr != NULL);
        MEM_CLR(pExternalAddr, ALIGN_CEIL(slotSize * externalSlotCnt, 8));
        error = HalEcu_SetRaidExternalMode((uint64_t)pExternalAddr, internalSlotCnt, externalSlotCnt, slotSize);
        Debug_Log(cLogMedia, cLogInfo, ("[RAID] External Mode, Slot Size[%x] InC[%x] ExC[%x] LUT|TRUE\n", slotSize, internalSlotCnt, extendedSlotCnt));
        break;
    }
    default:
        Debug_Log(cLogMedia, cLogInfo, ("[RAID] Invalid RAID Mode\n"));
        break;
    }

    if (error)
    {
        Debug_Log(cLogMedia, cLogInfo, ("[RAID] Set ERROR|%x\n", error));
        ASSERT(0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief - Configure the AIM(AU Information memory)

    @param[in]              None

    @return                 None
**/
//-----------------------------------------------------------------------------
static void AimSetup(void)
{
    Error_t error = cEcNoError;
    DsmAimConfig_t aimInfo;
    uint32_t aimNumEntry = 2198;                       //maximum
    uint32_t attEntrySize = 6;                         //4~9 DWs, without considering AUX data and HLBA
    uint32_t attSetSize = cDsmAimAttSet8AuPerSlot;    //default, 4 ATT entries per AIM entry
    uint32_t ectNumEntry = 0x80;                       //default is 0x80

    aimInfo.aimNumEntry = aimNumEntry;
    aimInfo.citMemSize = aimNumEntry * sizeof(DsmCitEntry_t);
    void* citMemAddr = MEM_AllocSids(aimInfo.citMemSize, 4);
    ASSERT(citMemAddr != NULL);
    aimInfo.citBaseAddr = (uint64_t)citMemAddr;

    aimInfo.attEntrySize = attEntrySize;
    aimInfo.attSetSize = attSetSize;
    aimInfo.attMemSize = BIT(attSetSize) * aimNumEntry * (aimInfo.attEntrySize) * sizeof(uint32_t);

#if LOADER == ENABLE
    void* attMemAddr = DDR_AllocBuffer("AIM attMemAddr", aimInfo.attMemSize, 8);
    MEM_CLR(attMemAddr ,ALIGN_CEIL(aimInfo.attMemSize, 8));
#else
    void* attMemAddr = MEM_AllocSids(aimInfo.attMemSize, 8);
#endif
    ASSERT(attMemAddr != NULL);
    aimInfo.attBaseAddr = (uint64_t)attMemAddr;


    aimInfo.ectNumEntry = ectNumEntry;
    aimInfo.ectMemSize = aimInfo.ectNumEntry * sizeof(DsmEctEntry_t);
    void* ectMemAddr = MEM_AllocSids(aimInfo.ectMemSize, 4);
    ASSERT(ectMemAddr != NULL);
    aimInfo.ectBaseAddr = (uint64_t)ectMemAddr;

    error = HalDsm_ConfigAuInfoMem(aimInfo);

    ASSERT(error == cEcNoError);
}

//-----------------------------------------------------------------------------
/**
    @brief Calculate the physical nand au size

    @param[in] nandPageSize                Physical nand page size.
    @param[in] auSize                      Ecu au size

    @return Physical nand au size.
**/
//-----------------------------------------------------------------------------
static uint32_t CalculateNandAuSize(uint32_t nandPageSize, uint32_t auSize)
{
    ASSERT(nandPageSize > 0x4000);
    uint32_t auCnt = nandPageSize / auSize;
    uint32_t nandAuSize = nandPageSize / auCnt;

    return nandAuSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Update the host lba to au ratio according to the host au format

    @param[in] pEcuAuFmt                   Ecu au format pointer.
    @param[in] hostFmtIdx                  Device data format identifier.

    @return None.
**/
//-----------------------------------------------------------------------------
static void UpdateEcuL2ARatio(EcuAuFmt_t *pEcuAuFmt, DeviceDataFormatId_t hostFmtIdx)
{
    pEcuAuFmt->field.L2A_RATIO = DeviceDataFormat_GetLbaDataSize(hostFmtIdx);
}

//-----------------------------------------------------------------------------
/**
    @brief The size of the Host User Data which comprises the Host Sector, \
Host Metadata, and BCRC which are defined in the host format. FW should update\
the host user data size in ecu au format

    @param[in] pEcuAuFmt                   Ecu au format pointer.
    @param[in] hostFmtIdx                  Device data format identifier.

    @return None.
**/
//-----------------------------------------------------------------------------
static void UpdateHostAuFmtToEcuAuFmt(EcuAuFmt_t *pEcuAuFmt, DeviceDataFormatId_t hostFmtIdx)
{
    uint32_t hostUserDataSize;
    const DeviceDataFormat_t *pDeviceDataFmt;

    // Update the AU ratio
    pEcuAuFmt->field.L2A_RATIO = DeviceDataFormat_GetAuRatio(hostFmtIdx);

    // Update the HLBA data size
    pEcuAuFmt->field.HLSS = (DeviceDataFormat_GetDeviceDataFormat(hostFmtIdx)->hlbaSize) / 4;

    // Update the host user data(not contain HLBA size and host MPECC)
    pDeviceDataFmt = DeviceDataFormat_GetDeviceDataFormat(hostFmtIdx);
    hostUserDataSize = pDeviceDataFmt->lbaDataSize + pDeviceDataFmt->lbaMetaSize + pDeviceDataFmt->bcrcSize;
    // D_PRINTF("HOST FMTIdx|%d.L2A_RATIO|%d.HLSS|%d.USER|%d.CRC|%d.HMETA|%d\n",
    // hostFmtIdx, pEcuAuFmt->field.L2A_RATIO, pEcuAuFmt->field.HLSS, hostUserDataSize, pDeviceDataFmt->bcrcSize, pDeviceDataFmt->lbaMetaSize);
    pEcuAuFmt->field.HOST_USER_DATA_SIZE = hostUserDataSize;
    if (pDeviceDataFmt->mpeccSize == 0)
    {
        pEcuAuFmt->field.MPE &= ~(1 << 0);
    }
    else
    {
        pEcuAuFmt->field.MPE |= (1 << 0);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief This function is used to calculate the total HLBU size

    @param[in] pEcuAuFmt                   Ecu au format pointer.
    @param[in] hostMpeccSize               The host MPECC size

    @return None.
**/
//-----------------------------------------------------------------------------
static uint32_t GetTotalHlbuSize(EcuAuFmt_t const *pEcuAuFmt, uint32_t hostMpeccSize)
{
    uint32_t totalHlbuSize;
    uint32_t auRatio = pEcuAuFmt->field.L2A_RATIO;
    uint32_t hlbaSize = pEcuAuFmt->field.HLSS * 4;
    totalHlbuSize = (pEcuAuFmt->field.HOST_USER_DATA_SIZE + hlbaSize + hostMpeccSize) * auRatio;
    if (pEcuAuFmt->field.LMS)
    {
        totalHlbuSize = totalHlbuSize - (hlbaSize + hostMpeccSize) * auRatio;
    }

    return totalHlbuSize;
}

//-----------------------------------------------------------------------------
/**
    @brief Update the ECU AU format to the ECU AU format manager

    @param[in] auFmtIdx                     The index of the AU format table, the value shall is 0-31
    @param[in] pEcuAuFmt                    Ecu au format pointer.

    @return None.
**/
//-----------------------------------------------------------------------------
static void UpdateAuFmtInfoToEcuAuFmtMgr(MediaAuFmtIdx_t fmtIdx, EcuAuFmt_t const *pEcuAuFmt)
{
    gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaMpeccSepMode = pEcuAuFmt->field.LMS;
    gFcl.flcEcuAuFmtInfo[fmtIdx].mpeccEnable = pEcuAuFmt->field.MPE;
    gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaLocation = pEcuAuFmt->field.HLL;
    gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaSizeSel = pEcuAuFmt->field.HLSS;
    gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaHandMode = pEcuAuFmt->field.HLH;
    gFcl.flcEcuAuFmtInfo[fmtIdx].mediaMetadataSize = pEcuAuFmt->field.MEDIA_METADTA_SIZE;
}

//-----------------------------------------------------------------------------
/**
    @brief The FCT supports up to 32 AU Formats which can be configured through\
ECU_AUFMT_* registers. The first sixteen ecu format is using for the back end, \
the last sixteen ecu format is using for the end to end. This API is conguire the\
back end ecu format and set the relate hw register

    @param[in] None.

    @return None.
**/
//-----------------------------------------------------------------------------
static void SetupEcuAuFmt(void)
{
    IpcAdminCmdEntry_t* pEntry = NULL;
    uint32_t mediaAusize;
    uint32_t paritySize;
    uint32_t xferSizePerAu;
    uint32_t hostMpeccSize;
    EcuAuFmt_t *pEcuAuFmt;

    gFcl.fclEcuMaxAuSize = 0;

    // Get the media au size
    mediaAusize = CalculateNandAuSize(NAND_PAGE_SIZE, AU_SIZE);

    // Set up the back-end ECU AU format
    for (MediaAuFmtIdx_t fmtIdx = 0; fmtIdx < cMediaAuEcuFmtEnd ; fmtIdx++)
    {
        hostMpeccSize = 0;
        pEcuAuFmt = &gEcuFmtList[fmtIdx];

        // if (fmtIdx >= cMediaAuFmtE2e512BAux)
        // {
        //     UpdateHostAuFmtToEcuAuFmt(pEcuAuFmt, (DeviceDataFormatId_t)(fmtIdx - cMediaAuFmtE2e512BAux));
        //     hostMpeccSize = DeviceDataFormat_GetDeviceDataFormat((DeviceDataFormatId_t)(fmtIdx - cMediaAuFmtE2e512BAux))->mpeccSize;
        // }

        UpdateAuFmtInfoToEcuAuFmtMgr(fmtIdx, pEcuAuFmt);

        paritySize = gLdpcSchManager.pLdpcSchInfo[pEcuAuFmt->field.ECS].nParitySize;

        // Set the HW register
        xferSizePerAu = HalEcu_SetAuFmtTable((uint32_t)fmtIdx, pEcuAuFmt, mediaAusize, paritySize);

        // D_PRINTF("FIDX|%d.RATIO|%d.MCS|%d.USERSIZE|%d.MEDAMETASIZE|%d, mediaAusize %x, paritySize %x, xferSizePerAu %x\n",
        // fmtIdx, pEcuAuFmt->field.L2A_RATIO, pEcuAuFmt->field.MCS, pEcuAuFmt->field.HOST_USER_DATA_SIZE, pEcuAuFmt->field.MEDIA_METADTA_SIZE, mediaAusize, paritySize, xferSizePerAu);

        if ((xferSizePerAu == U32_MAX) || (xferSizePerAu == 0))
        {
            Debug_Log(cLogMedia, cLogError, ("Error: ECU AU format index%d, the transfer size per AU is invalid!\n", fmtIdx));
        }
        else
        {
            // Get the maximum acutal AU size amont all 32 group AU format setting
            if (xferSizePerAu > gFcl.fclEcuMaxAuSize)
            {
                gFcl.fclEcuMaxAuSize = xferSizePerAu;
            }
        }

        gFcl.flcEcuAuFmtInfo[fmtIdx].ecuFmtXferSize = xferSizePerAu;
        gFcl.flcEcuAuFmtInfo[fmtIdx].ecuFmtHlbuSize = GetTotalHlbuSize(pEcuAuFmt, hostMpeccSize);
        gFcl.flcEcuAuFmtInfo[fmtIdx].aicGranularity = MEDIA_AIC_GT;
        gFcl.flcEcuAuFmtInfo[fmtIdx].cwNumPerAu = pEcuAuFmt->field.NC;

        // D_PRINTF("flcEcuAuFmtInfo[%d].hlbaMpeccSepMode |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaMpeccSepMode );
        // D_PRINTF("flcEcuAuFmtInfo[%d].mpeccEnable      |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].mpeccEnable      );
        // D_PRINTF("flcEcuAuFmtInfo[%d].hlbaLocation     |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaLocation     );
        // D_PRINTF("flcEcuAuFmtInfo[%d].hlbaSizeSel      |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaSizeSel      );
        // D_PRINTF("flcEcuAuFmtInfo[%d].hlbaHandMode     |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].hlbaHandMode     );
        // D_PRINTF("flcEcuAuFmtInfo[%d].mediaMetadataSize|%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].mediaMetadataSize);
        // D_PRINTF("flcEcuAuFmtInfo[%d].aicGranularity   |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].aicGranularity   );
        // D_PRINTF("flcEcuAuFmtInfo[%d].cwNumPerAu       |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].cwNumPerAu       );
        // D_PRINTF("flcEcuAuFmtInfo[%d].ecuFmtXferSize   |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].ecuFmtXferSize   );
        // D_PRINTF("flcEcuAuFmtInfo[%d].ecuFmtHlbuSize   |%x\n", fmtIdx, gFcl.flcEcuAuFmtInfo[fmtIdx].ecuFmtHlbuSize   );
    }

    #if (LOADER  == DISABLE)
    uint64_t axiAddr  = HalCpu_GetAxiAddr((uint64_t)&gFcl.fclEcuMaxAuSize);
    uint64_t axiAddr1 = HalCpu_GetAxiAddr((uint64_t)&gFcl.flcEcuAuFmtInfo);
    uint32_t qid;

    for (qid = cBwBx_SqSyncCmd; qid <= cBwBy_SqSyncCmd; qid++)
    {
        // push the FLC information into the IPC queue cBe0IpcSyncInfoToBe1
        pEntry = NULL;

        do
        {
            pEntry = (IpcAdminCmdEntry_t *)HalIpcc_RequestProducerQueueEntry(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));

            if (pEntry != NULL)
            {
                pEntry->internal.opc = cIpcOpcBeEcuAuFmtInfo;
                *(uint64_t*)&(pEntry->internal.msg[0]) = axiAddr;
                *(uint64_t*)&(pEntry->internal.msg[1]) = axiAddr1;

                // Update the write pointer
                HalIpcc_UpdateProducerQueueWrPtr(gBeIpccSqMgr[qid], sizeof(IpcAdminCmdEntry_t));
            }
        } while (pEntry == NULL);
    }
    #endif
}

static Error_t LdpcCopy(uint32_t dir, uint8_t* pBuffer, uint32_t size)
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t srcAddr, dstAddr, retryCnt = 3, BlockCnt;
    Error_t error = cEcNoError;

    // dir: 0 -> copy Ldpc0 to Ldpc1, 1 -> copy Ldpc1 to Ldpc0
    if(dir)
    {
        dstAddr = SFH_ADDR(FCL);
    }
    else
    {
        dstAddr = SFH_ADDR(FCL) + ((SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR);
    }

    // Carefully Modify LPFC Address in sflash
    BlockCnt = (size / BLOCK_SIZE_64K);
    if((error = HalSflash_Erase64KBlock(deviceId, dstAddr, BlockCnt, retryCnt, cWaitForCompletion, pSfDevices)) == cEcNoError)
    {
        // Copy src to dst
        error = HalSflash_Program(deviceId, (void*)pBuffer, dstAddr, size, pSfDevices);
    }

    if(error != cEcNoError)
    {
        D_PRINTF("[Fcl]: (Warning)Copy dir[%d] fail\n", dir);
    }
    return error;
}

DRAM_CODE
static Error_t CheckLdpcSchFilesIntegrity(void)
{
    typedef struct{
        uint32_t version;
        uint32_t addr;
        uint32_t buffer;
        uint8_t  crc32mismatch;
    }ldpcInfo_t;
    ldpcInfo_t ldpcInfo[2]={{0, SFH_ADDR(FCL), HW_DDR_R8DWFW_ADDR, 1},
                            {0, SFH_ADDR(FCL) + ((SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR), HW_DDR_R8DWFW_ADDR + ((SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR), 1}};
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    Error_t error = cEcNoError;
    uint32_t numOfBytes;
    uint8_t idx;
    uint8_t slotFailState = cBootSlot_AllPass;

    // Get AES IV Key from SBL
    //GetAesIvKey();

    Debug_Log(cLogMediaEcu, cLogInfo, ("Load Fcl Image from nor\n"));
    for (idx = 0; idx < 2; idx++)
    {
        #if ((_FWSIGN_ == FWSIGN_AES) || (_FWSIGN_ == FWSIGN_RSA3))

            uint8_t *pDecryptedBuff;
            FclBlockHeader_t  *fclHeader;

            numOfBytes = (SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR;

            HalSflash_Read(deviceId, (uint8_t*)ldpcInfo[idx].buffer, ldpcInfo[idx].addr, numOfBytes, pSfDevices);

            #if (_FWSIGN_ == FWSIGN_AES)
                Debug_Log(cLogSystem, cLogInfo, ("Decrypted / Verify FCL Image\n"));
                error = Decrypted_AES((uint8_t*)ldpcInfo[idx].buffer, FCL_State);
                if (error == cEcNoError)
                {
                    pDecryptedBuff = (uint8_t*)FW_DDR_BCM_DECRYPTED_DST_ADDR + AES_IV_Size + GCM_AAD_Size;
                    error  = FirmwareImage_VerifyFCL_RSA3(pDecryptedBuff);
                    if(error != cEcNoError)
                    {
                        Debug_Log(cLogSystem, cLogInfo, ("Verify FCL Image fail\n"));
                        //TODO: security boot failed
                        slotFailState += (idx + 1);
                        continue;
                    }
                }
                else
                {
                    Debug_Log(cLogFwImage, cLogInfo, ("[debug]FCL Decrypted_AES fail\n"));
                    //TODO: security boot failed
                    slotFailState += (idx + 1);
                    continue;
                }
                fclHeader = (FclBlockHeader_t*)pDecryptedBuff;
                numOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t);
                MEM_CLR((uint8_t*)ldpcInfo[idx].buffer, (SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR);
                MEM_COPY((uint8_t*)ldpcInfo[idx].buffer ,pDecryptedBuff ,numOfBytes);
            #elif (_FWSIGN_ == FWSIGN_RSA3)
                error  = FirmwareImage_VerifyFCL_RSA3((uint8_t*)ldpcInfo[idx].buffer);
                if(error != cEcNoError)
                {
                    Debug_Log(cLogSystem, cLogInfo, ("Verify FCL Image fail\n"));
                    //TODO: security boot failed
                    slotFailState += (idx + 1);
                    continue;
                }
                fclHeader = (FclBlockHeader_t*)ldpcInfo[idx].buffer;
                numOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t);
            #endif

        #elif (_FWSIGN_ == FWSIGN_NONE)
            FclBlockHeader_t *fclHeader;
            numOfBytes = (SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR;
            HalSflash_Read(deviceId, (uint8_t*)ldpcInfo[idx].buffer, ldpcInfo[idx].addr, numOfBytes, pSfDevices);
            fclHeader = (FclBlockHeader_t*)ldpcInfo[idx].buffer;
        #endif
            if (fclHeader->tag != FCL_TAG_BLOCK_HEADER)
            {
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] (Warning)Tag[%d] not found\n", idx));
                continue;
            }
            numOfBytes = fclHeader->blkSize + sizeof(FclBlockHeader_t);
            uint32_t crc32buffer = CalcCrc32((uint8_t*)(ldpcInfo[idx].buffer + sizeof(FclBlockHeader_t)), fclHeader->blkSize);
            if (crc32buffer == fclHeader->crc32)
            {
                ldpcInfo[idx].version = fclHeader->version;
                ldpcInfo[idx].crc32mismatch = 0;
            }
            else
            {
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] (Warning)Crc[%d] not match\n", idx));
            }

    }

    // Decryption has failed in slot(s)
    Debug_Log(cLogMediaEcu, cLogWarning, ("[FCL] Slot encrypt fail state: %d\n", slotFailState));
    if (slotFailState)
    {
        // Both slots failed
        if (slotFailState == cBootSlot_BothFail)
        {
            // Raise smbus bit: Secure boot failed status
            gFclSecureBootFail = TRUE;
            Debug_Log(cLogMediaEcu, cLogWarning, ("[FCL] 0x%01x\n", gFclSecureBootFail));
            return cEcError;
        }
        // Only one of the slots failed
        else
        {
            // slot 0 failed, use slot 1 to overwrite slot 0
            if (slotFailState == cBootSlot_Slot0Fail)
            {
                numOfBytes = (SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR;
                error = HalSflash_Read(deviceId, (uint8_t*)ldpcInfo[1].buffer, ldpcInfo[1].addr, numOfBytes, pSfDevices);
                D_PRINTF("[FCL] Slot 0 Failed, re-read from ldpcInfo[1].addr, error = %x\n", error);
                error = FirmwareImage_SaveToNor(ldpcInfo[0].addr, (uint8_t*)ldpcInfo[1].buffer, numOfBytes);
                D_PRINTF("[FCL] Copying slot 1 to overwrite to slot 0, error = %x\n", error);

                error = slotFailState;
                return error;
            }
            // slot 1 failed, use slot 0 to overwrite slot 1
            else
            {
                numOfBytes = (SFH_SECTOR_CNT(FCL) / 2) * SFLASH_SIZE_SECTOR;
                error = HalSflash_Read(deviceId, (uint8_t*)ldpcInfo[0].buffer, ldpcInfo[0].addr, numOfBytes, pSfDevices);
                D_PRINTF("[FCL] Slot 1 Failed, re-read from ldpcInfo[0].addr, error = %x\n", error);
                error = FirmwareImage_SaveToNor(ldpcInfo[1].addr, (uint8_t*)ldpcInfo[0].buffer, numOfBytes);
                D_PRINTF("[FCL] Copying slot 0 to overwrite to slot 1, error = %x\n", error);

                error = slotFailState;
                return error;
            }
        }
    }

    if(ldpcInfo[0].crc32mismatch || ldpcInfo[1].crc32mismatch || (ldpcInfo[0].version != ldpcInfo[1].version))
    {
        // One update pass, another fail
        numOfBytes = ALIGN_CEIL(numOfBytes, SFLASH_SIZE_SECTOR);
        if(ldpcInfo[0].crc32mismatch ^ ldpcInfo[1].crc32mismatch)
        {
            if(ldpcInfo[1].crc32mismatch)
            {
                // copy 0 to 1
                error = LdpcCopy(0, (uint8_t*)ldpcInfo[0].buffer, numOfBytes);
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] (Warning)Update Fail[%x]\n", error));
                error = LoadLdpcSchFiles((uint8_t*)ldpcInfo[0].buffer);
            }
            else
            {
                // copy 1 to 0
                error = LdpcCopy(1, (uint8_t*)ldpcInfo[1].buffer, numOfBytes);
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] Fix backup[%x]\n", error));
                error = LoadLdpcSchFiles((uint8_t*)ldpcInfo[1].buffer);
            }
        }
        // Both image correct, but one updated
        else if(ldpcInfo[0].version != ldpcInfo[1].version)
        {
            // Choose new one
            if(ldpcInfo[0].version > ldpcInfo[1].version)
            {
                // copy 0 to 1
                error = LdpcCopy(0, (uint8_t*)ldpcInfo[0].buffer, numOfBytes);
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] (Warning)Update Fail[%x]\n", error));
                error = LoadLdpcSchFiles((uint8_t*)ldpcInfo[0].buffer);
            }
            else
            {
                // copy 1 to 0
                error = LdpcCopy(1, (uint8_t*)ldpcInfo[1].buffer, numOfBytes);
                Debug_Log(cLogMediaEcu, cLogWarning, ("[Fcl] Fix backup[%x]\n", error));
                error = LoadLdpcSchFiles((uint8_t*)ldpcInfo[1].buffer);
            }
        }
        // All update fail
        else
        {
            // Error: No Ldpc exist
            Debug_Log(cLogMediaEcu, cLogError, ("[Fcl]: (Error)All Fcl image corrupted\n"));
            error = cEcError;
        }
    }
    else
    {
        error = LoadLdpcSchFiles((uint8_t*)ldpcInfo[0].buffer);
    }

    if(error != cEcNoError)
    {
        Debug_Log(cLogMediaEcu, cLogError, ("[Fcl]: (error)Load Fcl Image fail %x\n", error));
    }
    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief LoadLdpc form sflash.

    @param[in] None.

    @return None.
**/
//-----------------------------------------------------------------------------
static Error_t LoadLdpcSchFiles(uint8_t* pBuffer)
{
    Error_t error = cEcNoError;
    uint8_t  *tag;
    uint32_t *ptr;
    uint32_t ldpcIdx, ctrlIdx;
    FclBlockHeader_t  *fclHeader;
    FclLoadHeader_t   *fclLoad;
    FclControl_t      *fclCtrl;

    // Start Load Ldpc
    fclHeader = (FclBlockHeader_t*)pBuffer;
    fclLoad   = (FclLoadHeader_t*)(pBuffer + sizeof(FclBlockHeader_t));
    for(ldpcIdx = 0; ldpcIdx < fclHeader->subCnt; ldpcIdx++)
    {
        if(fclLoad->tag == FCL_TAG_LDPC_LOAD_HEADER)
        {
            // Load ine by one
            tag = (uint8_t*)&fclLoad->tag;
            Debug_Log(cLogMediaEcu, cLogDebug, ("%c%c%c%c %d Load from  0x%x size:%x\n",
                    *(tag), *(tag+1), *(tag+2), *(tag+3), fclLoad->index, fclLoad->offset, fclLoad->length));

            fclCtrl = (FclControl_t*)(pBuffer + fclLoad->offset);
            for(ctrlIdx = 0; ctrlIdx < 4; ctrlIdx++)
            {
                if(MEM_CMP(&fclCtrl->tag, "SCHN", 4) == 0)
                {
                    tag = (uint8_t*)&fclCtrl->tag;
                    Debug_Log(cLogMediaEcu, cLogDebug, ("%c%c%c%c len:0x%x value:%c%c%c%c\n",
                            *(tag), *(tag+1), *(tag+2), *(tag+3), fclCtrl->length,
                            *((uint8_t*)&fclCtrl->value), *((uint8_t*)&fclCtrl->value+1), *((uint8_t*)&fclCtrl->value+2), *((uint8_t*)&fclCtrl->value+3)));
                    MEM_COPY((void *)gLdpcSchManager.pLdpcSchInfo[ldpcIdx].pSchName, (void*)&fclCtrl->value, fclCtrl->length);
                }
                else if(MEM_CMP(&fclCtrl->tag, "PLEN", 4) == 0)
                {
                    tag = (uint8_t*)&fclCtrl->tag;
                    Debug_Log(cLogMediaEcu, cLogDebug, ("%c%c%c%c len:0x%x value:0x%x\n", *(tag), *(tag+1), *(tag+2), *(tag+3), fclCtrl->length, fclCtrl->value));
                    gLdpcSchManager.pLdpcSchInfo[ldpcIdx].nParitySize = fclCtrl->value;
                }
                else if(MEM_CMP(&fclCtrl->tag, "DECD", 4) == 0)
                {
                    tag = (uint8_t*)&fclCtrl->tag;
                    Debug_Log(cLogMediaEcu, cLogDebug, ("%c%c%c%c len:0x%x offset:0x%x\n", *(tag), *(tag+1), *(tag+2), *(tag+3), fclCtrl->length, fclCtrl->start));
                    ptr = (uint32_t*)(pBuffer + fclLoad->offset + fclCtrl->start);
                    gLdpcSchManager.pLdpcSchInfo[ldpcIdx].pDecBuf  = ptr;
                    gLdpcSchManager.pLdpcSchInfo[ldpcIdx].nDecSize = fclCtrl->length;
                }
                else if(MEM_CMP(&fclCtrl->tag, "ENCD", 4) == 0)
                {
                    tag = (uint8_t*)&fclCtrl->tag;
                    Debug_Log(cLogMediaEcu, cLogDebug, ("%c%c%c%c len:0x%x offset:0x%x\n", *(tag), *(tag+1), *(tag+2), *(tag+3), fclCtrl->length, fclCtrl->start));
                    ptr = (uint32_t*)(pBuffer + fclLoad->offset + fclCtrl->start);
                    gLdpcSchManager.pLdpcSchInfo[ldpcIdx].pEncBuf  = ptr;
                    gLdpcSchManager.pLdpcSchInfo[ldpcIdx].nEncSize = fclCtrl->length;
                }
                else
                {
                    Debug_Log(cLogMediaEcu, cLogDebug, ("[Error] Unknown Ctrl %d Tag:%x\n", ctrlIdx, fclCtrl->tag));
                    while(1);
                }
                fclCtrl++;
            }
            gLdpcSchManager.index++;
        }
        else
        {
            Debug_Log(cLogMediaEcu, cLogDebug, ("Fcl Load invalid 0x%x != 0x%x skip\n", fclLoad->tag, FCL_TAG_LDPC_LOAD_HEADER));
        }
        fclLoad++;
    }

    return error;
}
//-----------------------------------------------------------------------------
/**
    @brief HW can support four LDPC scheduler files, each LDPC scheduler file has different parity
parity size, Sort the LDPC scheduler files according to theirs parity size.

    @param[in] None.

    @return None.
**/
//-----------------------------------------------------------------------------
static void SortLdpcSchFiles(void)
{
    uint32_t maxParitySizeIdx = 0;
    uint32_t ldpcSchFileSize;
    uint32_t i, j;
    FclLibEcuLdpcSchInfo_t temp;

    ldpcSchFileSize = sizeof(FclLibEcuLdpcSchInfo_t);

    for (i = 0; i < (MAX_SUPPORT_LDPC_SCH_CNT - 1); i++)
    {
        maxParitySizeIdx = i;

        for (j = i + 1; j < MAX_SUPPORT_LDPC_SCH_CNT; j++)
        {
            if (gLdpcSchManager.pLdpcSchInfo[j].nParitySize > gLdpcSchManager.pLdpcSchInfo[maxParitySizeIdx].nParitySize)
            {
                maxParitySizeIdx = j;
                MEM_COPY((void *)&temp, &gLdpcSchManager.pLdpcSchInfo[i], ldpcSchFileSize);
                MEM_COPY((void *)&gLdpcSchManager.pLdpcSchInfo[i], &gLdpcSchManager.pLdpcSchInfo[maxParitySizeIdx], ldpcSchFileSize);
                MEM_COPY((void *)&gLdpcSchManager.pLdpcSchInfo[maxParitySizeIdx], &temp, ldpcSchFileSize);
            }
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief HW can max support four LDPC sheduler file to encode/decode the codes, LDPC scheduler
file shoud be down load to the HW memory before any other operation.

    @param[in]  bRomDownload                      Whether using ROM mode to download LDPC.
                                                  -TRUE: Using ROM mode to downlaod LDPC to HW memory select0.
                                                  -FALSE: Do not using ROM mode to downlaod LDPC, using AXI or register mode to download

    @return None.
**/
//-----------------------------------------------------------------------------
static Error_t EcuLdpcDownLoad(bool bRomDownload)
{
    Error_t error = cEcNoError;
    uint32_t codeMemIdx = 0;

    ASSERT((gLdpcSchManager.index) + ((uint32_t)bRomDownload) <= MAX_SUPPORT_LDPC_SCH_CNT);

    // There have not any valid LDPC scheduler files, so default using ROM mode to download LDPC.
    if (bRomDownload)
    {
        error |= HalEcu_DownloadLdpcSchRomMode(cEcuLdpcSelEncoder, MAX_SUPPORT_LDPC_SCH_CNT - 1, cEcuRomSelA10);
        error |= HalEcu_DownloadLdpcSchRomMode(cEcuLdpcSelDecoder, MAX_SUPPORT_LDPC_SCH_CNT - 1, cEcuRomSelA10);

        Debug_Log(cLogMedia, cLogInfo, ("LDPC Scheduler Files Rom Download A10 Status is:%s\n", error ? "FAIL" : "PASS"));

        if (error)
        {
            //error |= HalEcu_DownloadLdpcSchRomMode(cEcuLdpcSelEncoder, MAX_SUPPORT_LDPC_SCH_CNT - 1, cEcuRomSelZz9);
            //error |= HalEcu_DownloadLdpcSchRomMode(cEcuLdpcSelDecoder, MAX_SUPPORT_LDPC_SCH_CNT - 1, cEcuRomSelZz9);

            Debug_Log(cLogMedia, cLogInfo, ("LDPC Scheduler Files Rom Download ZZ9 Status is:%s\n", error ? "FAIL" : "PASS"));
        }
    }

    // Upper layer have select spcified LDPC files, using AXI/Register mode to download.
    for (codeMemIdx = 0; codeMemIdx < gLdpcSchManager.index; codeMemIdx++)
    {
        // Using AXI mode to download LDPC scheduler file, if fail then using register mode to download
        error |= HalEcu_DownloadLdpcSchRegMode(cEcuLdpcSelEncoder, codeMemIdx, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].nEncSize, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].pEncBuf);
        error |= HalEcu_DownloadLdpcSchRegMode(cEcuLdpcSelDecoder, codeMemIdx, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].nDecSize, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].pDecBuf);

        Debug_Log(cLogMedia, cLogInfo, ("LDPC Files Download %s\n", error ? "FAIL" : "PASS"));

        if (error)
        {
            error |= HalEcu_DownloadLdpcSchAxiMode(cEcuLdpcSelEncoder, codeMemIdx, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].nEncSize, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].pEncBuf);
            error |= HalEcu_DownloadLdpcSchAxiMode(cEcuLdpcSelDecoder, codeMemIdx, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].nDecSize, gLdpcSchManager.pLdpcSchInfo[codeMemIdx].pDecBuf);

            Debug_Log(cLogMedia, cLogInfo, ("LDPC Scheduler Files AXI Download Done Status is:%s\n", error ? "FAIL" : "PASS"));
        }
    }

    return error;
}

//-----------------------------------------------------------------------------
/**
    @brief Get the track and descriptor configure information according to the max FCL command
    count.

    @param[in]  None

    @return     Track and descriptor configure number
**/
//-----------------------------------------------------------------------------
static DsmTrkNumVsDescNum_t GetTrkAndDescCfgNum(void)
{
    DsmTrkNumVsDescNum_t trkVsDescCfg;

    ASSERT(MAX_NUM_OF_FCL_CMD <= (MAX_NUM_OF_DSM_TRACK/_BE_CORES_));

    if ((MAX_NUM_OF_FCL_CMD > (1024 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (2048 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk2048VsDesc4;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (512 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (1024 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk1024VsDesc8;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (256 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (512 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk512VsDesc16;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (128 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (256 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk256VsDesc32;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (64 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (128 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk128VsDesc64;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (32 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (64 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk64VsDesc128;
    }
    else if ((MAX_NUM_OF_FCL_CMD > (8 / _BE_CORES_)) && (MAX_NUM_OF_FCL_CMD <= (32 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk32VsDesc256;
    }
    else if ((MAX_NUM_OF_FCL_CMD <= (8 / _BE_CORES_)))
    {
        trkVsDescCfg = cTrk8VsDesc1024;
    }
    else
    {
        ASSERT(FALSE);
    }

    return trkVsDescCfg;
}
