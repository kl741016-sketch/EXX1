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
* @file HalIds.c
*
* The IDS module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegIds.h"
#include "HalIds.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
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
void HalIds_Initialize(uint32_t eccEnableBmp, uint32_t blockBaseIndex, uint32_t NumberOfBlock)
{
    rIds.blockMemoryEccEnableSetRegisterMemeccset = eccEnableBmp;
    rIds.blockMemoryInitializationRegister.b.BLOCK_MEMORY_BASE_INDEX = blockBaseIndex;
    rIds.blockMemoryInitializationRegister.b.NO_BLOCK_MEMORY = NumberOfBlock;
    rIds.blockMemoryInitializationRegister.b.BLOCK_MEMORY_INIT_START = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable or Disable ECC per block memory bitmap. If enable ECC, has no impact on ECC-enabled blocks

    @param[in]  blockBmp            totally 16 blocks, bit0 - block 0, bit1 - block1, etc.
    @param[in]  enable              Enable or disable

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_EnableBlockMemoryEcc(uint32_t blockBmp, bool enable)
{
    if (enable)
    {
        rIds.blockMemoryEccEnableSetRegisterMemeccset = blockBmp;
    }
    else
    {
        rIds.blockMemoryEccEnableClearRegisterBlockMemoryEccEnbClr = blockBmp;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get the Ecc enable bitmap

    @param[in]  void

    @return     blockBmp            totally 16 blocks, bit0 - block 0, bit1 - block1, etc.
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetEccEnableBitmap(void)
{
    return rIds.blockMemoryEccEnableRegisterBlockMemEccEnb;
}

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
void HalIds_ZeroizeBlockMemories(uint32_t blockBaseIndex, uint32_t NumberOfBlock)
{
    rIds.blockMemoryInitializationRegister.b.BLOCK_MEMORY_BASE_INDEX = blockBaseIndex;
    rIds.blockMemoryInitializationRegister.b.NO_BLOCK_MEMORY = NumberOfBlock;
    rIds.blockMemoryInitializationRegister.b.BLOCK_MEMORY_INIT_START = 1;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if zeroizing block memories is completed

    @param[in]  void

    @return     bool        true: completed
                            false: in progress
**/
//-----------------------------------------------------------------------------
bool HalIds_IsZeroizeDone(void)
{
    return ((rIds.blockMemoryInitializationRegister.b.BLOCK_MEMORY_INIT_START == 0)? true : false);
}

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
uint32_t HalIds_GetIntrStatus(void)
{
    return rIds.memoryUnitIntrCauseRegister.all;
}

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
void HalIds_ClearIntrStatus(uint32_t intrStatus)
{
    rIds.memoryUnitIntrCauseRegister.all &= ~intrStatus;
}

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
void HalIds_EnableIntrrupt(uint32_t intrMsk, bool enable)
{
    if (enable)
    {
        rIds.memoryUnitIntrEnableSetRegister.all = intrMsk;
    }
    else
    {
        rIds.memoryUnitIntrEnableClearRegister.all = intrMsk;
    }
}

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
uint32_t HalIds_GetIntrEn(void)
{
    return rIds.memoryUnitIntrEnableRegister.all;
}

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
void HalIds_ConfigureEccErrorThreshold(IdsEccErrType_t type, uint32_t threshold)
{
    if (type == cIdsSingleBitErr)
    {
        rIds.blockMemorySingleBitErrorThrRegister.b.SINGLE_BIT_ERROR_THRESHOLD = threshold;
    }
    else
    {
        rIds.blockMemoryDoubleBitErrorThrRegister.b.DOUBLE_BIT_ERROR_THRESHOLD = threshold;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get the first failed IDS memory address with single bit ecc error or double bits ecc error, 32 bytes aligned

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     address             The first failed IDS memory address with single bit ecc error or double bits ecc error
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetFirstEccErrorAddress(IdsEccErrType_t type)
{
    if (type == cIdsSingleBitErr)
    {
        return (rIds.blockMemorySingleBitErrorLogRegister0.b.SINGLE_BIT_ERROR_ADDRESS << 5);
    }
    else
    {
        return (rIds.blockMemoryDoubleBitErrorLogRegister0.b.DOUBLE_BIT_ERROR_ADDRESS << 5);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get ECC error count per ECC error type, it's cleared to zero after read

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     errorCount          ECC error count
**/
//-----------------------------------------------------------------------------
uint32_t HalIds_GetEccErrorCount(IdsEccErrType_t type)
{
    if (type == cIdsSingleBitErr)
    {
        return (rIds.blockMemorySingleBitErrorStatusRegister.b.SINGLE_BIT_ERROR_COUNTER);
    }
    else
    {
        return (rIds.blockMemoryDoubleBitErrorStatusRegister.b.DOUBLE_BIT_ERROR_COUNTER);
    }
}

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
uint32_t HalIds_GetEccErrorLog(IdsEccErrType_t type, uint32_t logRegId)
{
    if (type == cIdsSingleBitErr)
    {
        if (logRegId == 0)
        {
            return rIds.blockMemorySingleBitErrorLogRegister0.all;
        }
        else if (logRegId == 1)
        {
            return rIds.blockMemorySingleBitErrorLogRegister1.all;
        }
        else
        {
            return 0;
        }
    }
    else
    {
        if (logRegId == 0)
        {
            return (rIds.blockMemoryDoubleBitErrorLogRegister0.all);
        }
        else
        {
            return 0;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Clear ECC error log from log register per ECC error type, log content refer to register spec

    @param[in]  type                ECC error type
                                    cIdsSingleBitErr: Single bit ECC error
                                    cIdsDoubleBitsBitErr: Double bits ECC error

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ClearEccErrorLog(IdsEccErrType_t type)
{
    if (type == cIdsSingleBitErr)
    {
        rIds.blockMemorySingleBitErrorStatusRegister.all = BIT(31);
    }
    else
    {
        rIds.blockMemoryDoubleBitErrorStatusRegister.all = BIT(31);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the IDS memory Arbitration

    @param[in]  isCellBased         true: cell-based, false: AXI packet based
    @param[in]  arbAlg              arbitration algorithm
                                    0x0: Fixed arbitration (AXI-Read 0 > AXI-Read 1 > … > AXI-Read 3> AXI-Write 0 > AXI-Write 1 > … > AXI-Write 3).
                                       Note if fixed arbitration is selected, always packet-base is considered
                                    0x1: Round-robin arbitration
                                    0x2/0x3: Weighted round-robin arbitration (default)

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ConfigureArbitration(bool isCellBased, uint32_t arbAlg)
{
    rIds.blockMemoryArbitrationControlRegister0.all = (arbAlg & 0x3) | ((isCellBased? 0 : 1) << 3);
}

//-----------------------------------------------------------------------------
/**
    @brief Configure the IDS memory Arbitration Weight for AXI Masters

    @param[in]  masterId            Master ID 0 ~ 3
                                    0: ECU
                                    1: NVMe
                                    2: XOR, etc.
                                    3: CPU, etc.
    @param[in]  writeWeight         Write Weight
    @param[in]  readWeight          Read Weitht

    @return     void
**/
//-----------------------------------------------------------------------------
void HalIds_ConfigureArbitrationWeight(uint32_t masterId, uint32_t writeWeight, uint32_t readWeight)
{
    rIds.master0WrrArbitrationWeightRegister[masterId].all = (writeWeight << 16) | (readWeight & 0xFFFF);
}
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
