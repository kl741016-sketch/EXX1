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

/***********************************************************************************
*
* @file Mathematics.h
*
* <Header file for Mathematics>
*
***********************************************************************************/

#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/

#include "SysTypes.h"
#include "ArmIntrinsics.h"
#include <stdbool.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C"
{
#endif

//! @file
//! @brief Mathematics interface
//!
//=============================================================================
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
#define cCelsiusToKelvinsOffset     273   ///< Celsius to Kelvins offset
/**
 *  Get the number of elements of an array
 *
 *  @param[in] array        The array
 *
 *  @returns   The number of elements
**/
#define GetNumberOfArrayElements(array)     (sizeof(array) / sizeof(array[0]))
#define NUM_ELEMENTS(a)                     (GetNumberOfArrayElements(a))
#define ARRAY_SIZE(a)                       (GetNumberOfArrayElements(a))

/**
 *  Get index position of an element in an array
 *
 *  @param[in] pElement     Reference to an array element
 *  @param[in] array        The array
 *
 *  @returns   The array index position of the element.
**/
#define GetArrayElementIndex(pElement, array) ((((uint32_t)(pElement)) - ((uint32_t)&((array)[0]))) / sizeof((array)[0]))

    /**
 *  Converts a Qx value to an unsigned long value.
 *
 *  @param[in] x      Qx factor
 *  @param[in] value  Qx Value
 *
 *  @returns   U32 value
**/
#define ConvertQxToU32(x, value) ((uint32_t)(value) / (1 << x))

/**
 *  Converts an unsigned long value to a Qx value.
 *
 *  @param[in] x      Qx factor
 *  @param[in] value  U32 Value
 *
 *  @returns   Qx value
**/
#define ConvertU32ToQx(x, value) ((uint32_t)(value) * (1 << x))

/**
 *  Sets a specified number of the least significant bits to 1
 *
 *  @param[in] number of bits to set
 *
 *  @returns   the bitmask
**/
#define BitMask(numberOfBits)          ((numberOfBits > 31) ? 0xffffffff : ((1UL << (numberOfBits))-1))

//< Offset (in bytes) of a member within a given struct
#define MEMBER_OFFSET(struct_type, member)  ((int)(void *)&((struct_type *)0)->member)

//< Size (in bytes) of a member within a given struct
#define MEMBER_SIZE(struct_type, member)    (sizeof(((struct_type *)0)->member))

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/**
*  returns a random number

*  @param[in] minimum value of the random number
*  @param[in] maximum value of the random number
*
*  @returns a random number between minimum and maximum
**/
int32_t GetRandomNumber(int32_t minimum, int32_t maximum);

/**
 *  Calculates an 8 bit CRC number from a given data buffer
 *
 *  @param[in] pData             The data buffer
 *  @param[in] dataBufferLength  The data buffer length
 *
 *  @returns   The Crc number calculated
**/
uint8_t CalculateCrc(const uint8_t * pData, uint32_t dataBufferLength);

/**
 *  Continue the previous CRC result, and calculates an 8 bit CRC number from a given data buffer
 *
 *  @param[in] crc               The previous CRC result
 *  @param[in] pData             The data buffer
 *  @param[in] dataBufferLength  The data buffer length
 *
 *  @returns   The Crc number calculated
**/
uint8_t ContinueCalculateCrc(uint8_t crc, const uint8_t * pData, uint32_t dataBufferLength);
/**
 *  Calculates the highest common denominator of two values
 *
 *  @param[in] value 1
 *  @param[in] value 2
 *
 *  @returns   highest common denominator
**/
uint32_t CalculateHighestCommonDenominator(uint32_t value1, uint32_t value2);

/**
 *  Calculates least common multiple
 *
 *  @param[in] value 1
 *  @param[in] value 2
 *
 *  @returns   least common multiple
**/
uint32_t CalculateLeastCommonMultiple(uint32_t value1, uint32_t value2);

/**
 *  Copy data and calculates an 8 bit CRC number from a given data buffer
 *
 *  @param[in] pDestination      The data buffer
 *  @param[in] pSource           The data buffer to copy to
 *  @param[in] dataBufferLength  The data buffer length
 *
 *  @returns   The Crc number calculated
**/
uint8_t CopyAndCalculateCrc(uint8_t* pDestination, uint8_t* pSource, uint32_t length);

/**
 *  Copy data and calculates an 8 bit Checksum number from a given data buffer
 *
 *  @param[in] pDestination      The data buffer
 *  @param[in] pSource           The data buffer to copy to
 *  @param[in] dataBufferLength  The data buffer length
 *
 *  @returns   The checksum number calculated
**/
uint8_t CopyAndCalculateChecksum(uint8_t* pDestination, uint8_t* pSource, uint32_t length);

/**
 *  @brief Make a CRC32 value for check
 *
 *  @param[in]  *pData     The pointer of data buffer
 *  @param[in]  len        The length of data buffer
 *
 *  @return     uint32_t   The Crc32 number calculated
**/
uint32_t CalcSum32(const uint32_t* pData, uint32_t len);
uint32_t CalcCrc32(const uint8_t* pData, uint32_t len);
uint32_t CalcCrc32c(const uint8_t *pData, uint32_t len, uint32_t remainder);

uint16_t CalcCrc16(const uint8_t* pData, uint32_t len);
uint16_t Crc16(uint8_t Data, uint16_t crc);

/**
 *  Count the number of set bits in an array
 *
 *  @param[in] array of words
 *  @param[in] number of entrees in the array
 *
 *  @returns The number of bits set.
**/
uint32_t CountNumberOfOnesInArray(const uint32_t pData[], uint32_t numberOfWordsInArray);

/**
 *  round up V(alue) to the next M(ultiple) boundary
 *
 *  @param[in] value        Value
 *  @param[in] multiple     Multiple
 *
 *  @returns   Value' rounded up to the next multiple of 'Multiple'
**/
ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextMultipleBoundary(uint32_t value, uint32_t multiple);

/**
 * Rounds up value to the next power of 2 unless it's already a power of 2.
 *
 * @param[in]   value   Value
 * @return              Rounded up value if applicable.
 */
ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextPowerOfTwo(uint32_t value);

/**
 *  round down V(alue) to the previous M(ultiple) boundary
 *
 *  @param[in] value        Value
 *  @param[in] multiple     Multiple
 *
 *  @returns   Value' rounded down to the previous multiple of 'Multiple'
**/
ATTR_ALWAYS_INLINE static uint32_t RoundDownToPreviousMultipleBoundary(uint32_t value, uint32_t multiple);

/**
 *  round up V(alue) to the next M(ultiple) boundary
 *
 *  @param[in] value        Value
 *  @param[in] multiple     Multiple
 *
 *  @returns   Value' rounded up to the next multiple of 'Multiple'
**/
ATTR_ALWAYS_INLINE static uint64_t RoundUp64BitsToNextMultipleBoundary(uint64_t value, uint64_t multiple);

/**
 *  Count the number of set bits
 *
 *  @param[in] value        Value
 *
 *  @returns   The number of bits set.
**/
ATTR_ALWAYS_INLINE static int CountNumberOfOnes(uint32_t value);

/**
 *  Count the number of leading zeros.
 *
 *  @param[in] value        Value
 *
 *  @returns   The number of leading zeros.
**/
ATTR_ALWAYS_INLINE static uint8_t CountLeadingZeros(uint32_t value);

/**
 *  Finds first set or Find first one in a range of specific bits from the start bit.
 *
 *  @param[in]  value       the value of data
 *  @param[in]  highBit     the MSB of the bits range
 *  @param[in]  lowBit      the LSB of the bits range
 *  @param[in]  startBit    the start bit to search one, which should be between highBit and lowBit.
 *
 *  @return     bitPos    0 to 31: the first bit position which is set from LSB.\n
 *                        0xFFFF:  no bits which is set.
**/
ATTR_ALWAYS_INLINE static uint16_t GetFirstSetOfRange(uint32_t value, uint32_t highBit, uint32_t startBit, uint32_t lowBit);

/**
 *  Finds first set in a range of specific bits from the start bit in reverse direction.
 *
 *  @param[in]  value       the value of data
 *  @param[in]  highBit     the MSB of the bits range
 *  @param[in]  lowBit      the LSB of the bits range
 *  @param[in]  startBit    the start bit to search one, which should be between highBit and lowBit.
 *
 *  @return     bitPos    0 to 31: the first bit position which is set from LSB.\n
 *                        0xFFFF:  no bits which is set.
**/
ATTR_ALWAYS_INLINE static uint16_t GetFirstMsbSetOfRange(uint32_t value, uint32_t highBit, uint32_t startBit, uint32_t lowBit);

/**
 *  Calculates the minimum required number of bits to represent the given value
 *
 *  @param[in] value        Value
 *
 *  @returns   minimum number of bits required
**/
ATTR_ALWAYS_INLINE static uint32_t CalculateMinimumNumberOfRequiredBits(uint32_t value);

/**
 *  Decrement a circular value.
 *
 *  @param[in] value    value, to decrement by one
 *  @param[in] maximum  maximum value
 *
 *  @returns   Decremented value
**/
ATTR_ALWAYS_INLINE static uint32_t CircularDecrement(uint32_t value, uint32_t maximum);

/**
 *  Increment a circular value.
 *
 *  @param[in] value    value, to increase by one
 *  @param[in] maximum  maximum value, will wrap at this value
 *
 *  @returns   Incremented value
**/
ATTR_ALWAYS_INLINE static uint32_t CircularIncrement(uint32_t value, uint32_t maximum);

/**
 *  round up V(alue) after division with M(ultiple) boundary
 *
 *  @param[in] value        Value
 *  @param[in] multiple     Multiple
 *
 *  @returns   rounded up quotient
**/
ATTR_ALWAYS_INLINE static uint32_t DivideAndRoundUp(uint32_t value, uint32_t multiple);

/**
 * Reverses the bit order
 *
 * @param[in]   value   Value to reverse.
 * @return              Reversed value.
 */
ATTR_ALWAYS_INLINE static uint32_t ReverseBits(uint32_t value);

/**
 *  Count the number of trailing Ones.
 *
 *  @param[in] value        Value
 *
 *  @returns   The number of trailing ones (or: the bitposition of the first least significant bit that is reset)
**/
ATTR_ALWAYS_INLINE static uint8_t CountTrailingOnes(uint32_t value);

/**
 *  Count the number of trailing Ones.
 *
 *  @param[in] value        Value
 *
 *  @returns   The number of trailing zeros (or: the bitposition of the first least significant bit that is set)
**/
ATTR_ALWAYS_INLINE static uint8_t CountTrailingZeros(uint32_t value);

/**
 * Determines if the value is a power of 2.
 *
 * @param[in]  value  The value to check.
 * @return            True if it's a power of 2, false otherwise.
 */
ATTR_ALWAYS_INLINE static bool IsPowerOfTwo(uint32_t value);

/**
 * Convert temperature from Celsius to Kelvins.
 *
 * @param[in]  temperature  Temperature in degrees of Celsius
 * @return                  Temperature in degrees of Kelvins.
 */
ATTR_ALWAYS_INLINE static uint32_t ConvertCelsiusToKelvins(int32_t temperature);

/**
 * Convert temperature from Kelvins to Celisus.
 *
 * @param[in]  temperature  Temperature in degrees of Kelvins.
 * @return                  Temperature in degrees of Celsius
 */
ATTR_ALWAYS_INLINE static int32_t ConvertKelvinsToCelsius(uint32_t temperature);
//-----------------------------------------------------------------------------
//  Inline functions
//-----------------------------------------------------------------------------

ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextMultipleBoundary(uint32_t value, uint32_t multiple)
{
//#if (NAND_CHARACTERIZATION == FEATURE_SUPPORTED)
    //return ((multiple > 1) ? (multiple * ((value + multiple - 1) / multiple)) : value);
//#else   // (NAND_CHARACTERIZATION == FEATURE_SUPPORTED)
    return (multiple * ((value + multiple - 1) / multiple));
//#endif  // (NAND_CHARACTERIZATION == FEATURE_SUPPORTED)
}

ATTR_ALWAYS_INLINE static uint32_t RoundUpToNextPowerOfTwo(uint32_t value)
{
    uint32_t log2 = 32 - CountLeadingZeros(value >> 1);

    return (BIT(log2) == value) ? BIT(log2) : BIT(log2 + 1);
}

ATTR_ALWAYS_INLINE static uint32_t RoundDownToPreviousMultipleBoundary(uint32_t value, uint32_t multiple)
{
    return (multiple * (value / multiple));
}

ATTR_ALWAYS_INLINE static uint64_t RoundUp64BitsToNextMultipleBoundary(uint64_t value, uint64_t multiple)
{
    return (multiple * ((value + multiple - 1) / multiple));
}

ATTR_ALWAYS_INLINE static uint32_t RoundDownToPreviousPowerOfTwo(uint32_t value)
{
    if (value == 0)
    {
        return 0;
    }
    else
    {
        uint32_t log2 = 32 - CountLeadingZeros(value >> 1);

        return BIT(log2);
    }
}

ATTR_ALWAYS_INLINE static int CountNumberOfOnes(uint32_t value)
{
    value = value - ((value >> 1) & 0x55555555);
    value = (value & 0x33333333) + ((value >> 2) & 0x33333333);
    return (((value + (value >> 4)) & 0x0F0F0F0F) * 0x01010101) >> 24;
}

ATTR_ALWAYS_INLINE static uint8_t CountLeadingZeros(uint32_t value)
{
    return __clz(value);
}

ATTR_ALWAYS_INLINE static uint16_t GetFirstSetOfRange(uint32_t value, uint32_t highBit, uint32_t startBit, uint32_t lowBit)
{
    // For the performance reason, take over the responsibility of checking startBit to the caller.
    // if (startBit < lowBit || startBit > highBit) {startBit = lowBit;}

    uint16_t bitPos = (uint16_t)FFS_RANGE(value, highBit, startBit); // 0xFFFF is invalid.
    if ((bitPos == 0xFFFF) && (startBit != 0))
    {
        bitPos = (uint16_t)FFS_RANGE(value, startBit - 1, lowBit);
    }

    return bitPos;
}

ATTR_ALWAYS_INLINE static uint16_t GetFirstMsbSetOfRange(uint32_t value, uint32_t highBit, uint32_t startBit, uint32_t lowBit)
{
    // For the performance reason, take over the responsibility of checking startBit to the caller.
    // if (startBit < lowBit || startBit > highBit) {startBit = lowBit;}

    uint16_t bitPos = (uint16_t)FFS_RANGE_RVS(value, startBit, lowBit);   // 0xFFFF is invalid
    if ((bitPos == 0xFFFF) && (startBit != 7))
    {
        bitPos = (uint16_t)FFS_RANGE_RVS(value, highBit, startBit + 1);
    }

    return bitPos;
}

ATTR_ALWAYS_INLINE static uint32_t CalculateMinimumNumberOfRequiredBits(uint32_t value)
{
    return (32 - CountLeadingZeros(value));
}

ATTR_ALWAYS_INLINE static uint32_t CircularDecrement(uint32_t value, uint32_t maximum)
{
    return (value == 0) ? maximum - 1 : value - 1;
}

ATTR_ALWAYS_INLINE static uint32_t CircularIncrement(uint32_t value, uint32_t maximum)
{
    return (value == maximum - 1) ? 0 : value + 1;
}

ATTR_ALWAYS_INLINE static uint32_t DivideAndRoundUp(uint32_t value, uint32_t multiple)
{
    return ((value + multiple - 1) / multiple);
}

ATTR_ALWAYS_INLINE static uint64_t DivideAndRoundUp64(uint64_t value, uint64_t multiple)
{
    return ((value + multiple - 1) / multiple);
}

ATTR_ALWAYS_INLINE static uint32_t ReverseBits(uint32_t value)
{
    return __rbit(value);
}

ATTR_ALWAYS_INLINE static uint8_t CountTrailingOnes(uint32_t value)
{
    uint32_t reversed = ReverseBits(value);
    return __clz(~reversed);
}

ATTR_ALWAYS_INLINE static uint8_t CountTrailingZeros(uint32_t value)
{
    uint32_t reversed = ReverseBits(value);
    return __clz(reversed);
}

ATTR_ALWAYS_INLINE static bool IsPowerOfTwo(uint32_t value)
{
    return (value & (value - 1)) == 0;
}

ATTR_ALWAYS_INLINE static uint32_t ConvertCelsiusToKelvins(int32_t temperature)
{
    return (uint32_t)(temperature + cCelsiusToKelvinsOffset);
}

ATTR_ALWAYS_INLINE static int32_t ConvertKelvinsToCelsius(uint32_t temperature)
{
    return (int32_t)temperature - cCelsiusToKelvinsOffset;
}
#ifdef __cplusplus
}
#endif
