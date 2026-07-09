// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

#pragma once

//=============================================================================
//
//! @file BitArray.h
//! @brief A generic Bit Array implementation
//!
//=============================================================================
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Mathematics.h"
#include "Debug.h"
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// structure that holds the state information of a bit array
typedef struct BitArray_t
{
    uint32_t* pArrayBuffer;         ///< start address of the bit array
    uint32_t numberOfEntries;       ///< number of entries
    uint32_t mask;                  ///< contains entrySizeInBits set bits ( for efficiency reasons )
    uint8_t entrySizeInBits;        ///< number of bits per entry. Must be smaller then 33
}BitArray_t;

/// enum used as parameter for the BitArray_SearchNextBitInArray function
typedef enum BitToSearch_t
{
    cFindFirstResetBit,
    cFindFirstSetBit
}BitToSearch_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/

/**
 *  Initializes a BitArray_t structure
 *
 *  @param[in] pArrayBuffer start address of bit array
 *  @param[in] pBitArray: pointer to the BitArray_t structure to be initialized
 *  @param[in] numberOfEntries: number of entries of the bit array
 *  @param[in] entrySizeInBits: number of bits in one bit array entry
 *
 *  @returns   nothing
 */
void BitArray_Initialize(uint32_t* const pArrayBuffer, BitArray_t* const pBitArray, uint32_t numberOfEntries, uint8_t entrySizeInBits);

/**
 * Searches for the next bit that is set or cleared starting from the specified bit index.
 *
 * @param[in] buffer                array to search in
 * @param[in] numberOfBitsInBuffer  array size in number of bits ( does not have to be a multiple of 8 )
 * @param[in] bitIndexToStart       bit index to start the search at
 * @param[in] searchOption          whether to search for a set bit of a cleared bit
 *
 * @return The next bit position that is zero or set. If there is no bit found, numberOfBitsInBuffer is returned
 */
uint32_t BitArray_SearchNextBitInArray(const uint32_t buffer[], const uint32_t numberOfBitsInBuffer, const uint32_t bitIndexToStart, const BitToSearch_t bitToSearch);

/**
 *  Insert a value in a bit array
 *
 *  @param[in] pBitArray: pointer to the BitArray_t structure used to identify the array
 *  @param[in] index: index into the bitarray
 *  @param[in] value: value to insert in to the bitarray at index. When the value is equal or larger than 2^entrySizeInBits, only the lower bits will get saved
 *
 *  @returns   nothing
 */
static ATTR_ALWAYS_INLINE void BitArray_Insert(BitArray_t const * const pBitArray, uint32_t index, uint32_t value);

/**
 *  Retrieves a value from a bit array
 *
 *  @param[in] pBitArray: pointer to the BitArray_t structure used to identify the array
 *  @param[in] index: index into the bitarray
 *
 *  @returns   the contents at index
**/
static ATTR_ALWAYS_INLINE uint32_t BitArray_Get(BitArray_t const * const pBitArray, uint32_t index);

/**
 * Check whether a bit indicated by its bitIndex is set in an array
 *
 * @param[in] array to search in
 * @param[in] index of the bit to check
 *
 * @return true if it is set
 */
static ATTR_ALWAYS_INLINE bool BitArray_IsBitSetInArray(const uint32_t bitArray[], uint32_t bitIndex);

/**
 * Sets a range of bits to 1 in an array.
 *
 * @param[in] bitArray      array to set the bits in
 * @param[in] bitIndex      start index of the bits to set
 * @param[in] numberOfBits  number of bits to set
 *
 */
void BitArray_SetBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits);

/**
 * Clears a range of bits to 0 in an array.
 *
 * @param[in] bitIndex      start index of the bits to clear
 * @param[in] numberOfBits  number of bits to clear
 * @return nothing
 */
void BitArray_ClearBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits);

/**
 * Inverts a range of bits in an array.
 *
 * @param[in] bitIndex      start index of the bits to invert
 * @param[in] numberOfBits  number of bits to invert
 * @return nothing
 */
void BitArray_InvertBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits);

/**
 * Count how many bits are set in a bit array
 *
 * @param[in] array to search in
 * @param[in] index of the bit to check
 *
 * @return true if it is set
 */
static ATTR_ALWAYS_INLINE uint32_t BitArray_GetTotalBitsSetInArray(const uint32_t bitArray[], uint16_t entriesCount);

/**
 * Set a bit, indicated by its bitIndex, to 1 in an array
 *
 * @param[in] array to set the bit in
 * @param[in] index of the bit to set
 *
 * @return nothing
 */
static ATTR_ALWAYS_INLINE void BitArray_SetBitInArray(uint32_t bitArray[], uint32_t bitIndex);

/**
 * Set a bit, indicated by its bitIndex, to 0 in an array
 *
 * @param[in] array to reset the bit in
 * @param[in] index of the bit to reset
 *
 * @return nothing
 */
static ATTR_ALWAYS_INLINE void BitArray_ResetBitInArray(uint32_t bbbMask[], uint32_t bitIndex);

/**
 * Inverts a bit, indicated by its bitIndex, in an array
 *
 * @param[in] array to invert the bit in
 * @param[in] index of the bit to invert
 *
 * @return nothing
 */
static ATTR_ALWAYS_INLINE void BitArray_InvertBitInArray(uint32_t bitArray[], uint32_t bitIndex);

/**
 *  Searches for the first valid bit array entry.
 *  An invalid entry is an entry equal or higher than 'numberOfEntries', all
 *  other entry values are considered valid.
 *
 *  @param[in] pBitArray  bit array to be searched
 *  @param[in] index      search start entry index
 *  @param[in] count      number of entries to be searched
 *
 *  @returns   the index of the entry found or an invalid entry index if not matching entry found.
**/
uint32_t BitArray_SearchForFirstValidEntry(const BitArray_t* pBitArray, uint32_t index, uint32_t count);

//-----------------------------------------------------------------------------
//  Inline functions
//-----------------------------------------------------------------------------

static ATTR_ALWAYS_INLINE uint32_t BitArray_Get(BitArray_t const * const pBitArray, uint32_t index)
{
    uint32_t returnValue;
    uint32_t bitNumber;
    uint32_t startWordIndex;
    uint32_t startWordOffset;
    uint32_t valueStoredInFirstWord;
    int32_t remainingBitsInNextWord;

    bitNumber = index * pBitArray->entrySizeInBits;

    startWordIndex = bitNumber / (sizeof(uint32_t)*8);
    startWordOffset = bitNumber % (sizeof(uint32_t)*8);

    valueStoredInFirstWord = pBitArray->pArrayBuffer[startWordIndex];

    remainingBitsInNextWord = (int32_t)(((int32_t)startWordOffset + (int32_t)pBitArray->entrySizeInBits) - ((int32_t)sizeof(uint32_t)*8));

    ASSERT(index < pBitArray->numberOfEntries);

    if (remainingBitsInNextWord <= 0)
    {
        const uint32_t remainingBitsInThisWord = (uint32_t)(-remainingBitsInNextWord);

        valueStoredInFirstWord = valueStoredInFirstWord << remainingBitsInThisWord;
        returnValue = valueStoredInFirstWord >> (remainingBitsInThisWord + startWordOffset);
    }
    else
    {
        uint32_t valueStoredInNextWord = pBitArray->pArrayBuffer[startWordIndex+1];

        valueStoredInFirstWord = valueStoredInFirstWord >> (startWordOffset);
        valueStoredInNextWord  = valueStoredInNextWord  << (32 - remainingBitsInNextWord);
        valueStoredInNextWord  = valueStoredInNextWord  >> (32 - pBitArray->entrySizeInBits);

        returnValue = valueStoredInNextWord | valueStoredInFirstWord;
    }
    return returnValue;
}

static ATTR_ALWAYS_INLINE void BitArray_Insert(BitArray_t const * const pBitArray, uint32_t index, uint32_t value)
{
    uint32_t bitNumber;
    uint32_t startWordIndex;
    uint32_t startWordOffset;
    uint32_t valueToBeStoredInFirstWord;
    int32_t remainingBitsInNextWord;

    bitNumber = index * pBitArray->entrySizeInBits;

    startWordIndex = bitNumber / (sizeof(uint32_t)*8);
    startWordOffset = bitNumber % (sizeof(uint32_t)*8);

    valueToBeStoredInFirstWord = pBitArray->pArrayBuffer[startWordIndex];

    remainingBitsInNextWord = (int32_t)(((int32_t)startWordOffset + (int32_t)pBitArray->entrySizeInBits) - ((int32_t)sizeof(uint32_t)*8));

    ASSERT(index < pBitArray->numberOfEntries);

    value = value & (pBitArray->mask);

    valueToBeStoredInFirstWord &= (~(pBitArray->mask << startWordOffset));
    valueToBeStoredInFirstWord |= (value << startWordOffset);
    pBitArray->pArrayBuffer[startWordIndex] = valueToBeStoredInFirstWord;

    if (remainingBitsInNextWord > 0)
    {
        uint32_t valueToBeStoredInSecondWord = pBitArray->pArrayBuffer[startWordIndex + 1];

        valueToBeStoredInSecondWord &= (~(pBitArray->mask >> ( pBitArray->entrySizeInBits - remainingBitsInNextWord)));
        valueToBeStoredInSecondWord |= ( value >> ( pBitArray->entrySizeInBits - remainingBitsInNextWord));
        pBitArray->pArrayBuffer[startWordIndex + 1] = valueToBeStoredInSecondWord;
    }
}

static ATTR_ALWAYS_INLINE bool BitArray_IsBitSetInArray(const uint32_t bitArray[], uint32_t bitIndex)
{
    const uint32_t cIndex = bitIndex / 32;
    const uint16_t cOffset = bitIndex % 32;
    const uint32_t cBitMask = BIT(cOffset);

    return ((bitArray[cIndex] & cBitMask) == cBitMask);
}

static ATTR_ALWAYS_INLINE uint32_t BitArray_GetTotalBitsSetInArray(const uint32_t bitArray[], uint16_t entriesCount)
{
    uint32_t result = 0;
    uint16_t bitIndex = 0;
    uint16_t idx;
    uint16_t bitIn32;

    for (idx = 0; idx < entriesCount; idx++)
    {
        for (bitIn32 = 0; bitIn32 < 32; bitIn32++)
        {
            if (BitArray_IsBitSetInArray(bitArray, bitIndex))
            {
                result++;
            }

            bitIndex++;
        }
    }
    return result;
}

static ATTR_ALWAYS_INLINE void BitArray_ResetBitInArray(uint32_t bitArray[], uint32_t bitIndex)
{
    const uint32_t cIndex = bitIndex / 32;
    const uint16_t cOffset = bitIndex % 32;
    const uint32_t cBitMask = BIT(cOffset);

    bitArray[cIndex] &= (~cBitMask);
}

static ATTR_ALWAYS_INLINE void BitArray_SetBitInArray(uint32_t bitArray[], uint32_t bitIndex)
{
    const uint32_t cIndex = bitIndex / 32;
    const uint16_t cOffset = bitIndex % 32;
    const uint32_t cBitMask = BIT(cOffset);

    bitArray[cIndex] |= cBitMask;
}

static ATTR_ALWAYS_INLINE void BitArray_InvertBitInArray(uint32_t bitArray[], uint32_t bitIndex)
{
    const uint32_t cIndex = bitIndex / 32;
    const uint16_t cOffset = bitIndex % 32;
    const uint32_t cBitMask = BIT(cOffset);

    bitArray[cIndex] = bitArray[cIndex] ^ cBitMask;
}
