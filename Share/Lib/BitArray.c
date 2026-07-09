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

//=============================================================================
//
//! @file
//! @brief source file containing Bit Array functions
//!
//=============================================================================

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BitArray.h"

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
void BitArray_Initialize(uint32_t* const pArrayBuffer, BitArray_t* const pBitArray, uint32_t numberOfEntries, uint8_t entrySizeInBits)
{
    pBitArray->numberOfEntries = numberOfEntries;
    pBitArray->entrySizeInBits = entrySizeInBits;
    pBitArray->pArrayBuffer = pArrayBuffer;
    pBitArray->mask = BitMask(entrySizeInBits);

    Debug_Log(cLogCommon, cLogDebug, ("BitArray_Initialize Buffer=0x%x\n", pBitArray->pArrayBuffer));
    ASSERT(pBitArray->numberOfEntries < (0xFFFFFFFFUL / entrySizeInBits));
}

uint32_t BitArray_SearchNextBitInArray(const uint32_t buffer[], const uint32_t numberOfBitsInBuffer, const uint32_t bitIndexToStart, const BitToSearch_t bitToSearch)
{
    const uint32_t cNumberOfBytesInBufferEntry = sizeof(uint32_t);
    const uint32_t cNumberOfBitsInBufferEntry = cNumberOfBytesInBufferEntry * 8;
    const uint32_t cBitOffsetToStart = bitIndexToStart % cNumberOfBitsInBufferEntry;
    uint32_t presentWord;
    uint32_t bufferIndex = bitIndexToStart / cNumberOfBitsInBufferEntry;
    uint32_t nextBit = bufferIndex * cNumberOfBitsInBufferEntry;

    if (bitIndexToStart < numberOfBitsInBuffer)
    {
        if (bitToSearch == cFindFirstSetBit)
        {
            presentWord = buffer[bufferIndex] & ( 0xFFFFFFFFUL << cBitOffsetToStart);
        }
        else
        {
            presentWord = buffer[bufferIndex] | ( 0xFFFFFFFFUL >> (cNumberOfBitsInBufferEntry - cBitOffsetToStart));
        }

        while (nextBit < numberOfBitsInBuffer)
        {
            if (bitToSearch == cFindFirstSetBit)
            {
                if (presentWord != 0x0)
                {
                    nextBit = nextBit + CountTrailingZeros(presentWord);
                    break;
                }
            }
            else
            {
                if (presentWord != 0xFFFFFFFF)
                {
                    nextBit = nextBit + CountTrailingOnes(presentWord);
                    break;
                }
            }

            nextBit += cNumberOfBitsInBufferEntry;
            bufferIndex++;
            presentWord = buffer[bufferIndex];
        }

        nextBit = MIN(nextBit, numberOfBitsInBuffer);
    }
    else
    {
        nextBit = numberOfBitsInBuffer;

    }
    Debug_Log(cLogCommon, cLogDebug, ( "SearchNextBitInArray %x %x start %d bit to search = %d -> Found bit %d\n", buffer[1], buffer[0], bitIndexToStart, bitToSearch, nextBit));

    return nextBit;
}

uint32_t BitArray_SearchForFirstValidEntry(const BitArray_t* pBitArray, uint32_t index, uint32_t count)
{
    uint32_t indexFound;

    ASSERT((index + count) <= pBitArray->numberOfEntries);

    const uint32_t bitIndex = index * pBitArray->entrySizeInBits;
    const uint32_t bitCount = ((index + count) * pBitArray->entrySizeInBits);

    uint32_t bitIndexFound = BitArray_SearchNextBitInArray(pBitArray->pArrayBuffer, bitCount, bitIndex, cFindFirstResetBit);

    if (bitIndexFound == bitCount)
    {
        // Nothing found.
          indexFound = pBitArray->numberOfEntries;
    }
    else
    {
        // Convert bit index to entry index.
        indexFound = bitIndexFound / pBitArray->entrySizeInBits;
    }

    return indexFound;
}

void BitArray_SetBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits)
{
    int remaining = (int) numberOfBits;

    while (remaining > 0)
    {
        if ((bitIndex % 32 == 0) && (remaining >= 32))
        {
            buffer[bitIndex / 32] = 0xFFFFFFFF;

            remaining -= 32;
            bitIndex  += 32;
        }
        else
        {
            BitArray_SetBitInArray(buffer, bitIndex);

            remaining--;
            bitIndex++;
        }
    }
}

void BitArray_ClearBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits)
{
    int remaining = (int) numberOfBits;

    while (remaining > 0)
    {
        if ((bitIndex % 32 == 0) && (remaining >= 32))
        {
            buffer[bitIndex / 32] = 0x0;

            remaining -= 32;
            bitIndex  += 32;
        }
        else
        {
            BitArray_ResetBitInArray(buffer, bitIndex);

            remaining--;
            bitIndex++;
        }
    }
}

void BitArray_InvertBitRange(uint32_t buffer[], uint32_t bitIndex, uint32_t numberOfBits)
{
    int remaining = (int) numberOfBits;

    while (remaining > 0)
    {
        if ((bitIndex % 32 == 0) && (remaining >= 32))
        {
            buffer[bitIndex / 32] = ~buffer[bitIndex / 32];

            remaining -= 32;
            bitIndex  += 32;
        }
        else
        {
            BitArray_InvertBitInArray(buffer, bitIndex);

            remaining--;
            bitIndex++;
        }
    }
}
