// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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
* @file MemIo.h
*
* Header file for Memory I/O.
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
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "SysTypes.h"
#include "ArmIntrinsics.h"
#include "MrvlGen.h"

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
/// @brief Memory operation functions
#define MEM_SET(dest, ch, n)            (memset(dest, ch, n))
#define MEM_CLR(dest, n)                (memset(dest, 0, n))
// #define MEM_CLR(dest, n)                (__builtin_memset(dest, 0, n))
#define MEM_COPY(dest, src, n)          (memcpy(dest, src, n))
#define MEM_COPY_INLINE(dest, src, n)   (__builtin_memcpy(dest, src, n))
#define MEM_MOVE(dest, src, n)          (memmove(dest, src, n))
#define MEM_CMP(src1, src2, n)          (memcmp(src1, src2, n))

/// @brief Rand routines
#define RANDOM(R)                       (((uint32_t)rand()) % (R))  ///< get random number beteen 0 to R-1
#define RAND()                          (rand())                    ///< get random value
#define SRAND(S)                        (srand(S))                  ///< set random seed value

/**
 *  Swaps the endianness of the argument
 *
 *  @param    Arg       [in ] The argument that needs to be swapped
 *  @return   Nothing
 *
 */
#define SwapEndianness(Arg)                         \
    do                                                  \
    {                                                   \
        if (sizeof(Arg) == 4)                           \
        {                                               \
            (Arg) = __rev(Arg);                         \
        }                                               \
        else if (sizeof(Arg) == 2)                      \
        {                                               \
            (Arg) = (((Arg) << 8) | ((Arg) >> 8));      \
        }                                               \
    } while (0)

#define ATTR_SHARED_SRAM     0x1
#define ATTR_CODE_SRAM       0x2
#define ATTR_DATA_SRAM       0x4

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef union MemFillModes_t
{
    uint16_t all;
    struct
    {
        bool     pattern       : 1;      ///< use specified fill pattern
        bool     incremental   : 1;      ///< use incremental fill pattern
        bool     random        : 1;      ///< use random fill pattern
        uint16_t unused        : 12;     ///< unused
        bool     tag           : 1;      ///< add the specified tag at begin, middle and end of the fill area
    } b;
} MemFillModes_t;

typedef struct
{
    uint32_t address;           ///< memory address

    uint32_t size       :24;    ///< byte size
    uint32_t attr       :4;     ///< memory region attribute
    uint32_t width      :2;     ///< 0=8bit, 1=16 bit, 2=32bit, 3=64 bit
    uint32_t burst      :1;     ///< burst accessible
    uint32_t dma        :1;     ///< dma accessible
} MemRegion_t;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
uint32_t  MemReadU8(uint32_t address);
uint32_t  MemReadU16(uint32_t address);
uint32_t  MemReadU32(uint32_t address);

void MemWriteU8(uint32_t address, uint32_t data);
void MemWriteU16(uint32_t address, uint32_t data);
void MemWriteU32(uint32_t address, uint32_t data);

void MemFillU32(void* pDest, uint32_t data, uint32_t byteSize) ATTR_NAKED;
void MemFillU32Inc(void* pDest, uint32_t data, uint32_t byteSize, uint32_t delta) ATTR_NAKED;

uint32_t MemSumU8(const uint8_t* pBuffer, uint32_t byteSize);
void MemSwapU16(uint16_t* pDestData, const uint16_t* pSrcData, uint32_t wordSize);
void MemSwapCopy(void* pDest, const void* pSrc, uint32_t byteSize);

//-----------------------------------------------------------------------------
/**
    @brief Compares two memory areas

    @param[in]  pArea1        first area to compare
    @param[in]  pArea2        second area to compare
    @param[in]  byteSize      byte size of buffer (shall be multiple of 4)
    @param[in]  dumpError     true: print error info when compare error, false: do not print error info

    @return     bool          true if areas are equal, false otherwise
**/
//-----------------------------------------------------------------------------
bool MemCompareU32InSize(uint32_t* pArea1, uint32_t* pArea2, uint32_t byteSize, bool dumpError);

//-----------------------------------------------------------------------------
/**
    @brief Compares a memory area with a pattern.

    @param[in] pArea      area to compare
    @param[in] pattern    pattern to compare with
    @param[in] byteSize   byte size of buffer

    @return    bool       true if areas matches pattern, false otherwise
**/
//-----------------------------------------------------------------------------
bool MemCompareU8WithPattern(const uint8_t* pArea, uint8_t pattern, uint32_t byteSize);

//-----------------------------------------------------------------------------
/**
    @brief Fills a memory area with a pattern.

    @param pArea        memory area to be filled
    @param byteCount    area size in number of bytes
    @param modes        fill pattern mode(s)
    @param pattern      pattern value
    @param tag          tag value

    @return void
**/
//-----------------------------------------------------------------------------
void MemFillPattern(void *pArea, uint32_t byteCount, MemFillModes_t modes, uint16_t pattern, uint32_t tag);

//-----------------------------------------------------------------------------
/**
    @brief Fills a memory area with a random pattern.

    @param pArea        memory area to be filled

    @return void
**/
//-----------------------------------------------------------------------------
void MemFillRandomData(void *pArea, uint32_t byteCount);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief returns a 32 bit value with endianness swapped

    @param[in] value        Value

    @returns  swapped endianness
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint32_t SwapEndianness32Bit(uint32_t value)
{
    return __rev(value);
}

//-----------------------------------------------------------------------------
/**
    @brief returns a 16 bit value with endianess swapped

    @param[in] value        Value

    @returns  swapped endianness
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static uint16_t SwapEndianness16Bit(uint16_t value)
{
    return ((uint16_t)((value) << 8) | ((value) >> 8));
}
#ifdef __cplusplus
}
#endif
