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
* @file MemIo.c
*
* Memory Input/Output codes through CPU not SoC's HW.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include <stdlib.h>
#include <string.h>
#include "Debug.h"
#include "MemIo.h"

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
    Read a byte(uint8_t) data from memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address

    @return     data value
**/
//-----------------------------------------------------------------------------
uint32_t MemReadU8(uint32_t address)
{
    return MEM_U8(address);
}

//-----------------------------------------------------------------------------
/**
    Read a word(uint16_t) data from memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address

    @return     data value
**/
//-----------------------------------------------------------------------------
uint32_t MemReadU16(uint32_t address)
{
    // aligned, use native read
    if (TEST_U16_ALIGNED(address))
    {
        return MEM_U16(address);
    }

    return PACKED_U16(address);
}

//-----------------------------------------------------------------------------
/**
    Read a double word(uint32_t) data from memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address

    @return     data value
**/
//-----------------------------------------------------------------------------
uint32_t MemReadU32(uint32_t address)
{
    // aligned, use native read
    if (TEST_U32_ALIGNED(address))
    {
        return MEM_U32(address);
    }

    return PACKED_U32(address);
}

//-----------------------------------------------------------------------------
/**
    Write a byte(uint8_t) data to memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address
    @param[in]  data        uint8_t data value to be written

    @return     data value
**/
//-----------------------------------------------------------------------------
void MemWriteU8(uint32_t address, uint32_t data)
{
     MEM_U8(address) = (uint8_t)data;
}

//-----------------------------------------------------------------------------
/**
    Write a word(uint16_t) data to memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address
    @param[in]  data        uint16_t data value to be written

    @return     data value
**/
//-----------------------------------------------------------------------------
void MemWriteU16(uint32_t address, uint32_t data)
{
    // aligned, use native write
    if (TEST_U16_ALIGNED(address))
    {
        MEM_U16(address) = (uint16_t)data;
    }
    else
    {
        PACKED_U16(address) = (uint16_t)data;
    }
}

//-----------------------------------------------------------------------------
/**
    Write a double word(uint32_t) data to memory.\n
    Guarantee for unaligned address access.

    @param[in]  address     CPU's address
    @param[in]  data        uint32_t data value to be written

    @return     data value
**/
//-----------------------------------------------------------------------------
void MemWriteU32(uint32_t address, uint32_t data)
{
    // aligned, use native write
    if (TEST_U32_ALIGNED(address))
    {
        MEM_U32(address) = data;
    }
    else
    {
        PACKED_U32(address) = data;
    }
}

//-----------------------------------------------------------------------------
/**
    Fill a memory region with 32bit data pattern.\n
    This routine is used to fill a memory before C-Library initialization.\n
    Do not use any stack !!!

    @param[in]  pDest    destination memory pointer
    @param[in]  data     32bit data value to be fill
    @param[in]  byteSize byte size to fill (size shall be multiple of 4)

    @return     increased memory pointer

    @see MemRead, MEM_U8, REG_U8, MEM_U16, REG_U16, MEM_U32, REG_U32
    @callgraph
**/
//-----------------------------------------------------------------------------
void MemFillU32(void* pDest, uint32_t data, uint32_t byteSize)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1     \n"

    "LSRS     r2,r2,#2      \n"   // count /=4, convert to DWord unit
    "B        0f            \n"
"1:                         \n"
    "STM      r0!,{r1}      \n"
"0:                         \n"
    "SUBS     r2,r2,#1      \n"
    "BCS      1b            \n"

    "BX       lr            \n"
    );

}

//-----------------------------------------------------------------------------
/**
    Fill a memory region with incremental 32bit data pattern.\n

    This routine is used to fill a memory before C-Library initialization.\n
    Do not use any stack !!!

    @param[in]  pDest    destination memory pointer
    @param[in]  data     32bit data value to be fill
    @param[in]  byteSize byte size to fill (size shall be multiple of 4)
    @param[in]  delta    incremental vlaue

    @return     increased memory pointer

    @see MemRead, MEM_U8, REG_U8, MEM_U16, REG_U16, MEM_U32, REG_U32
    @callgraph
**/
//-----------------------------------------------------------------------------
void MemFillU32Inc(void* pDest, uint32_t data, uint32_t byteSize, uint32_t delta)
{
    __asm volatile(
    ".eabi_attribute   Tag_ABI_align_preserved, 1       \n"

    "LSRS     r2,r2,#2  \n"   // count /=4, convert to DWord unit
    "B        0f        \n"
"1:                     \n"
    "STM      r0!,{r1}  \n"
    "ADDS     r1,r1,r3  \n"     //
"0:                     \n"
    "SUBS     r2,r2,#1  \n"
    "BCS      1b        \n"

    "BX       lr        \n"
    );
}

//-----------------------------------------------------------------------------
/**
    sum of byte memories

    @param[in]  pData   memory pointer
    @param[in]  size    byte size

    @return     sum of byte memories
**/
//-----------------------------------------------------------------------------
uint32_t MemSumU8(const uint8_t* pData, uint32_t size)
{
    uint32_t sum = 0;

    while (size-- > 0)
    {
        sum += *pData++;
    }

    return sum;
}

//-----------------------------------------------------------------------------
/**
    Swap endian format (little to big or big to little endian)

    @param[in]  pDest       destination buffer pointer
    @param[in]  pSrc        source buffer pointer
    @param[in]  wordSize    word size of buffer

**/
//-----------------------------------------------------------------------------
void MemSwapU16(uint16_t* pDestData, const uint16_t* pSrcData, uint32_t wordSize)
{
    uint16_t value;

    while (wordSize-- > 0)
    {
        value = *pSrcData++;
        *pDestData++ = ((value & 0xFF) << 8) | ((value >> 8) & 0xFF);
    }
}

//-----------------------------------------------------------------------------
/**
    Swaps and copies bytes between memories\n

    @param[in]  pDest   destination buffer pointer
    @param[in]  pSrc    source buffer pointer
    @param[in]  size    byte size of buffer

**/
//-----------------------------------------------------------------------------
void MemSwapCopy(void* pDest, const void* pSrc, uint32_t byteSize)
{
    MEM_COPY(pDest, pSrc, byteSize);
    MemSwapU16((uint16_t *)pDest, (uint16_t *)pSrc, byteSize / 2);
}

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
bool MemCompareU32InSize(uint32_t* pArea1, uint32_t* pArea2, uint32_t byteSize, bool dumpError)
{
    bool succes = true;

    byteSize /= 4; // Convert to DWord Size

    while (byteSize-- > 0)
    {
        if(*pArea1 != *pArea2)
        {
            succes = false;
            if (dumpError == true)
            {
                Debug_Log( cLogCommon, cLogWarning, ("  MISCOMPARE (0x%x vs 0x%x) (0x%x != 0x%x)\n", pArea1, pArea2, *pArea1, *pArea2) );
            }
        }
        pArea1++;
        pArea2++;

    }
    return succes;
}

//-----------------------------------------------------------------------------
/**
    @brief Compares a memory area with a pattern.

    @param[in] pArea      area to compare
    @param[in] pattern    pattern to compare with
    @param[in] byteSize   byte size of buffer

    @return    bool       true if areas matches pattern, false otherwise
**/
//-----------------------------------------------------------------------------
bool MemCompareU8WithPattern(const uint8_t* pArea, uint8_t pattern, uint32_t byteSize)
{
    bool succes = true;

    while (byteSize-- > 0)
    {
        if (*pArea != pattern)
        {
            succes = false;
        }
        pArea++;
    }
    return succes;
}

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
void MemFillRandomData(void *pArea, uint32_t byteCount)
{
    uint32_t wordCount = byteCount / 4;
    uint32_t* pData     = (uint32_t*) pArea;
    uint32_t idx;

    for (idx = 0; idx < wordCount; idx++)
    {
        pData[idx] = (uint32_t)rand();
    }

    uint8_t* pData8     = (uint8_t*)pArea;
    uint32_t lastRandom = (uint32_t)rand();

    uint32_t remainingByteCount = byteCount % sizeof(uint32_t);
    uint32_t startByte = wordCount * sizeof(uint32_t);
    uint32_t byteIndex;

    for (byteIndex = startByte; byteIndex < (startByte + remainingByteCount); byteIndex++)
    {
        pData8[byteIndex] = (uint8_t)lastRandom;
        lastRandom = lastRandom >> 8;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Fills a memory area with a random pattern.

    @param pArea        memory area to be filled

    @return void
**/
//-----------------------------------------------------------------------------
void MemFillPattern(void* pArea, uint32_t byteCount, MemFillModes_t modes, uint16_t pattern, uint32_t tag)
{
    uint32_t wordCount = byteCount / 2;
    uint16_t* pData     = (uint16_t*) pArea;
    uint32_t idx;

    for (idx = 0; idx < wordCount; idx++)
    {
        if (modes.b.pattern)
        {
            pData[idx] = pattern;
        }
        else if (modes.b.incremental)
        {
            pData[idx] = (uint16_t)idx;
        }
        else if (modes.b.random)
        {
            pData[idx] = (uint16_t)rand();
        }
    }

    if ((modes.b.tag) && (byteCount > 4))
    {
        const uint32_t dwordCount = byteCount / 4;
        uint32_t* pTagArea   = (uint32_t*) pArea;

        pTagArea[0] = tag;
        pTagArea[dwordCount / 2] = tag;
        pTagArea[dwordCount - 1] = tag;
    }
}
