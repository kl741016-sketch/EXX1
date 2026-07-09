// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
//  All rights reserved.
//
//  This  file contains information that is confidential and proprietary to Marvell
//  International Ltd.  Commercial  use of this code is subject to licensing terms
//  and  is permitted only on semiconductor devices manufactured by or on behalf of
//  Marvell International Ltd or its affiliates.  Distribution  subject to written
//  consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalIds.h
*
* The IDS module APIs header file.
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
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/// @brief  IDS ECC Error Type
typedef enum
{
    cIdsSingleBitErr = 0,
    cIdsDoubleBitsBitErr  = 1,
} IdsEccErrType_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Initialize IDS block memory including ECC enable, zeroize the blocks. Firmware has to poll the initialization done by calling HalIds_IsZeroizeDone

    @param[in]  eccEnableBmp        totally 16 blocks, bit0 - block 0, bit1 - block1, etc.
                                    0: disable ECC
                                    1: enable ECC
    @param[in]  blockBaseIndex      the start block index to zeroize, it's 0-based, range is 0~15
    @param[in]  NumberOfBlock       number of blocks to be zeroized, and the block memory index will be wrap-arounded
                                    for example, if blockBaseIndex=0, NumberOfBlock=5, then block 0~5 will be zeroized
                                    if blockBaseIndex=0xF, NumberOfBlock=2, then block 0xF and 0 will be zeroized

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_Initialize(uint32_t eccEnableBmp, uint32_t blockBaseIndex, uint32_t NumberOfBlock);

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable ECC per block memory bitmap. If enable ECC, has no impact on ECC-enabled blocks

    @param[in]  blockBmp            totally 16 blocks, bit0 - block 0, bit1 - block1, etc.
    @param[in]  enable              Enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_EnableBlockMemoryEcc(uint32_t blockBmp, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get the Ecc enable bitmap

    @param[in]  void

    @return     blockBmp            totally 16 blocks, bit0 - block 0, bit1 - block1, etc.
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetEccEnableBitmap(void);

//-----------------------------------------------------------------------------
/**
    @brief Zeroize the specific block memories

    @param[in]  blockBaseIndex      the start block index to zeroize, it's 0-based, range is 0~15
    @param[in]  NumberOfBlock       number of blocks to be zeroized, and the block memory index will be wrap-arounded
                                    for example, if blockBaseIndex=0, NumberOfBlock=5, then block 0~5 will be zeroized
                                    if blockBaseIndex=0xF, NumberOfBlock=2, then block 0xF and 0 will be zeroized

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ZeroizeBlockMemories(uint32_t blockBaseIndex, uint32_t NumberOfBlock);

//-----------------------------------------------------------------------------
/**
    @brief Check if zeroizing block memories is completed

    @param[in]  void

    @return     bool        true: completed
                            false: in progress
**/
//-----------------------------------------------------------------------------
bool HalIds_IsZeroizeDone(void);

//-----------------------------------------------------------------------------
/**
    @brief Get the IDS memory interrupt status

    @param[in]  void

    @return     intrStatus          bit0: Single bit ECC error
                                    bit1: Double bits ECC error
                                    bit2: Zeroize Done
                                    others: Reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetIntrStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear the IDS memory interrupt status, write 1 to clear the corresponding bits

    @param[in]  intrStatus          bit0: Single bit ECC error
                                    bit1: Double bits ECC error
                                    bit2: Zeroize Done
                                    others: Reserved

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ClearIntrStatus(uint32_t intrStatus);

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable the IDS memory interrupt. If enable new interrupts, has no impact on the enabled interrupts.

    @param[in]  intrMsk             bit0: Single bit ECC error
                                    bit1: Double bits ECC error
                                    bit2: Zeroize Done
                                    others: Reserved
    @param[in]  enable              Enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_EnableIntrrupt(uint32_t intrMsk, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Get the IDS memory interrupt enable status

    @param[in]  void

    @return     enabled             bit0: Single bit ECC error
                                    bit1: Double bits ECC error
                                    bit2: Zeroize Done
                                    others: Reserved
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetIntrEn(void);

//-----------------------------------------------------------------------------
/**
    @brief Configure the ECC error threshold for single bit or double bits error, when the error count exceed the threshold, will generate the interrupts

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error
    @param[in]  threshold           0 based

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ConfigureEccErrorThreshold(IdsEccErrType_t type, uint32_t threshold);

//-----------------------------------------------------------------------------
/**
    @brief Get the first failed IDS memory address with single bit ecc error or double bits ecc error, 32 bytes aligned

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     address             The first failed IDS memory address with single bit ecc error or double bits ecc error
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetFirstEccErrorAddress(IdsEccErrType_t type);

//-----------------------------------------------------------------------------
/**
    @brief Get ECC error count per ECC error type, it's cleared to zero after read

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     errorCount          ECC error count
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetEccErrorCount(IdsEccErrType_t type);

//-----------------------------------------------------------------------------
/**
    @brief Get ECC error log from log register per ECC error type, log content refer to register spec

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error
    @param[in]  logRegId            Log register ID
                                    0: Single bit ECC error Log register 0, or Double bits ECC error Log register 0
                                    1：Single bit ECC error Log register 1

    @return     errorLog            ECC error log
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetEccErrorLog(IdsEccErrType_t type, uint32_t logRegId);

//-----------------------------------------------------------------------------
/**
    @brief Clear ECC error log from log register per ECC error type, log content refer to register spec

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ClearEccErrorLog(IdsEccErrType_t type);

//-----------------------------------------------------------------------------
/**
    @brief Configure the IDS memory Arbitration, support 4 master ports,
           0 - FCT ECU, 1 - NVMe write/read/hwll-read, 2 - NVMe(CMB/PMR)/FCT(RAID)/FCT(ECU XOR SWAP)/XOR
           3 - Others including IPCC/TAA

    @param[in]  isCellBased         true: cell-based, false: AXI packet based
    @param[in]  arbAlg              arbitration algorithm
                                    0x0: Fixed arbitration (AXI-Read 0 > AXI-Read 1 > … > AXI-Read 3> AXI-Write 0 > AXI-Write 1 > … > AXI-Write 3).
                                       Note if fixed arbitration is selected, always packet-base is considered
                                    0x1: Round-robin arbitration
                                    0x2/0x3: Weighted round-robin arbitration (default)

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ConfigureArbitration(bool isCellBased, uint32_t arbAlg);

//-----------------------------------------------------------------------------
/**
    @brief Configure the IDS memory Arbitration Weight for AXI Masters

    @param[in]  masterId            Master ID 0 ~ 3
    @param[in]  writeWeight         Write Weight
    @param[in]  readWeight          Read Weitht

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ConfigureArbitrationWeight(uint32_t masterId, uint32_t writeWeight, uint32_t readWeight);
