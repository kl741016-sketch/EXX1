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

/***********************************************************************************
*
* @file HalDramTrainTest.c
*
* The Dram training test APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "HalDramTrainTest.h"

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
/// @brief Patterns
#define PTTN_ANALOG              (0)
#define PTTN_CONSTANT            (1)
#define PTTN_COMPLEMENT          (2)
#define PTTN_DECREMENT           (3)
#define PTTN_INCREMENT           (4)
#define PTTN_INCREMENTB          (5)
#define PTTN_MILLER_EFFECT       (6)
#define PTTN_WALKING_ONES        (7)
#define PTTN_WALKING_ZEROS       (8)
#define PTTN_FREQ_SWEEP          (9)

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
static uint32_t GeneratePatternByte64(uint32_t byte, uint64_t* pSrcAddr, uint32_t size, uint64_t pttnType, uint64_t pttn, uint32_t chk);
static uint32_t GeneratePattern(uint32_t * pSrcAddr, uint32_t pttnType, uint32_t size, uint32_t pttn, uint32_t chk);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static const uint64_t sStartPattern64[10] =
{
    0xa5a5a5a5a5a5a5a5,
    0x0123456701234567,
    0x2d2d2d2d2d2d2d2d,
    0x5a5a5a5a5a5a5a5a,
    0x89abcdef89abcdef,
    0xD2D2D2D2D2D2D2D2,
    0x0101010101010101,
    0xECA86420ECA86420,
    0x0000000000000000,
    0xFFFFFFFFFFFFFFFF
};

static const uint32_t sStartPattern[10]=
{
    0xa5a5a5a5,
    0x01234567,
    0x2d2d2d2d,
    0x5a5a5a5a,
    0x89abcdef,
    0xD2D2D2D2,
    0x01010101,
    0xECA86420,
    0x00000000,
    0xFFFFFFFF
};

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
    @brief  DDR memory 64-bits access testing for a specific byte.

    @param[in]  byte        byte number of 64-bits data
    @param[in]  pTestBase   test base address
    @param[in]  size        test size
    @param[in]  rw          read or write test

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t HalDram_TrainTestByte64(uint32_t byte, uint64_t* pTestBase, uint32_t size, TrainTestType_t rw)
{
    uint32_t i, fails = 0;
    uint64_t* pTestStartAddr;
    uint64_t startPttn;

    /// MPU is not set at this stage, so memory is uncached by default
    for(i = PTTN_ANALOG; i <= PTTN_FREQ_SWEEP; i++)
    {
        pTestStartAddr = pTestBase + ((i * size) / sizeof(uint64_t));
        startPttn = sStartPattern64[i];

        if(rw == cDramTrainTestWrite)       ///< Write pattern
        {
            fails += GeneratePatternByte64(byte, pTestStartAddr, (size / sizeof(uint64_t)), i, startPttn, 0);
            if(fails)
            {
                /// return as soon as failure encountered
                return fails;
            }
        }
        else if(rw == cDramTrainTestRead)   ///< Read pattern
        {
            fails += GeneratePatternByte64(byte, pTestStartAddr, (size / sizeof(uint64_t)), i, startPttn, 1);
            if(fails)
            {
                /// return as soon as failure encountered
                return fails;
            }
        }
    }

    return fails;
}

//-----------------------------------------------------------------------------
/**
    @brief  DDR memory 32-bits access testing for a specific byte.

    @param[in]  pTestBase   test base address
    @param[in]  size        test size
    @param[in]  rw          read or write test

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t HalDram_TrainTest(uint32_t* pTestBase, uint32_t size, TrainTestType_t rw)
{
    uint32_t i, fails = 0;
    uint32_t* pTestStartAddr;
    uint32_t startPttn;

    /// Size = Transaction Size
    /// MMU or MPU is not set at this stage, so memory is uncached by default
    for(i = PTTN_ANALOG; i <= PTTN_FREQ_SWEEP; i++)
    {
        pTestStartAddr = pTestBase + ((i * size) / sizeof(uint32_t));
        startPttn = sStartPattern[i];

        if(rw == cDramTrainTestWrite)       ///< Write pattern
        {
            fails += GeneratePattern(pTestStartAddr, i, (size / sizeof(uint32_t)), startPttn, 0);
            if(fails)
            {
                /// return as soon as failure encountered
                return fails;
            }
        }
        else if(rw == cDramTrainTestRead)   ///< Read pattern
        {
            fails += GeneratePattern(pTestStartAddr, i, (size / sizeof(uint32_t)), startPttn, 1);
            if(fails)
            {
                /// return as soon as failure encountered
                return fails;
            }
        }
    }

    return fails;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Generate or verify 64-bits patterns.

    @param[in]  byte        byte number of 64-bits data
    @param[in]  pSrcAddr    test base address
    @param[in]  size        test size
    @param[in]  pttnType    pattern type
    @param[in]  pttn        test pattern
    @param[in]  chk         generate or verify patterns, 0 - generate, 1 - verify

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t GeneratePatternByte64(uint32_t byte, uint64_t* pSrcAddr, uint32_t size, uint64_t pttnType, uint64_t pttn, uint32_t chk)
{
    uint64_t mask, expected, temp;
    uint64_t i = 0, j = 0, k = 0;
    const uint64_t cZero = 0x00000000;
    uint64_t tempPttn;
    uint32_t fails = 0;

    /// Calculates the mask bits.
    mask = 0xFFllu << (byte * 8);

    switch(pttnType)
    {
        case PTTN_ANALOG:
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = 0xffffffffffffffff;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }

                    i++;

                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = ~0xffffffffffffffff;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = 0xffffffffffffffff;
                    i++;
                    *(volatile uint64_t *)(pSrcAddr + i) = ~0xffffffffffffffff;
                }
            }
            break;

        case PTTN_CONSTANT:
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = pttn;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = pttn;
                }
            }
            break;

        case PTTN_COMPLEMENT:
            for(i = 0;i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = pttn;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = pttn;
                }

                i++;

                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = (~pttn);
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = ~pttn;
                }
            }
            break;

        case PTTN_DECREMENT:
            pttn = 0xFFFFFFFFFFFFFFFF;
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = pttn << (byte * 8);
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = pttn << (byte * 8);
                }

                if (pttn == 0 )
                {
                    pttn = 0xFFFFFFFFFFFFFFFF;
                }
                else
                {
                    pttn--;
                }
            }
            break;

        case PTTN_INCREMENT:
            pttn = 0x0000000000000000;
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = pttn << (byte * 8);
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = pttn << (byte * 8);
                }

                if (pttn == 0xFFFFFFFFFFFFFFFF )
                {
                    pttn = 0x0000000000000000;
                }
                else
                {
                    pttn++;
                }
            }
            break;

        case PTTN_INCREMENTB:
            tempPttn = pttn;
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = tempPttn;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = tempPttn;
                }

                tempPttn += 0x0404040404040404;
                if ((tempPttn & 0xFF) == 0)
                {
                    tempPttn = pttn;
                }
            }
            break;

        case PTTN_MILLER_EFFECT:
            tempPttn = 0x5555555555555555;
            for(i = 0; i < size; i++)
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = tempPttn;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = tempPttn;
                }

                i++;

                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + i);
                    expected = ~tempPttn;
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + i) = ~tempPttn;
                }
            }
            break;

        case PTTN_WALKING_ONES:
            i = 0;
            for(j = 0;j < size; j++ )
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + j);
                    expected = ((uint64_t)(1 << i)) << (byte * 8);
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + j) = ((uint64_t)(1 << i)) << (byte * 8);
                }

                i++;
                if(i >= 8)
                {
                    i = 0;
                }
            }
            break;

        case PTTN_WALKING_ZEROS:
            i = 0;
            for(j = 0; j < size; j++ )
            {
                if(chk)
                {
                    temp = *(volatile uint64_t *)(pSrcAddr + j);
                    expected = ((uint64_t)(~(1 << i))) << (byte * 8);
                    if((temp & mask) != (expected & mask))
                    {
                        fails++;
                        return fails;
                    }
                }
                else
                {
                    *(volatile uint64_t *)(pSrcAddr + j) = ((uint64_t)(~(1 << i))) << (byte * 8);
                }

                i++;
                if(i >= 8)
                {
                    i=0;
                }
            }
            break;

        case PTTN_FREQ_SWEEP:
            i = 0;
            for(j = 1; j < size / 2; j++)
            {
                tempPttn = cZero;
                k = 0;
                while(k < j)
                {
                    if(chk)
                    {
                        temp = *(volatile uint64_t *)(pSrcAddr + i);
                        expected = tempPttn;
                        if((temp & mask) != (expected & mask))
                        {
                            fails++;
                            return fails;
                        }
                    }
                    else
                    {
                        *(volatile uint64_t *)(pSrcAddr + i) = tempPttn;
                    }

                    k++;
                    i++;
                    if(i >= size)
                    {
                        break;
                    }
                }
                if(i >= size)
                {
                    break;
                }

                tempPttn = ~cZero;
                k = 0;
                while(k < j)
                {
                    if(chk)
                    {
                        temp = *(volatile uint64_t *)(pSrcAddr + i);
                        expected = tempPttn;
                        if((temp & mask) != (expected & mask))
                        {
                            fails++;
                            return fails;
                        }
                    }
                    else
                    {
                        *(volatile uint64_t *)(pSrcAddr + i) = tempPttn;
                    }

                    k++;
                    i++;
                    if(i >= size)
                    {
                        break;
                    }
                }

                if(i >= size)
                {
                    break;
                }
            }
            break;

        default:
            break;
    }

    return fails;
}

//-----------------------------------------------------------------------------
/**
    @brief  Generate or verify 32-bits patterns.

    @param[in]  pSrcAddr    test base address
    @param[in]  size        test size
    @param[in]  pttnType    pattern type
    @param[in]  pttn        test pattern
    @param[in]  chk         generate or verify patterns, 0 - generate, 1 - verify

    @return     uint32_t    return number of error
**/
//-----------------------------------------------------------------------------
uint32_t GeneratePattern(uint32_t * pSrcAddr, uint32_t pttnType, uint32_t size, uint32_t pttn, uint32_t chk)
{
    const uint32_t cZero = 0x00000000;
    uint32_t tempPttn;
    uint32_t i = 0, j = 0, k = 0;
    uint32_t temp, fails = 0;

    switch (pttnType)
    {
        case PTTN_ANALOG:
            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t*) (pSrcAddr + i);
                    if (temp != 0xffffffff)
                    {
                        fails++;
                    }

                    i++;

                    temp = *(volatile uint32_t*)(pSrcAddr + i);
                    if (temp != ~(0xffffffff))
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t*)(pSrcAddr + i) = 0xffffffff;
                    i++;
                    *(volatile uint32_t*)(pSrcAddr + i) = ~0xffffffff;
                }
            }

            break;

        case PTTN_CONSTANT:
            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t*)(pSrcAddr + i);
                    if (temp != pttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = pttn;
                }
            }

            break;

        case PTTN_COMPLEMENT:
            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != pttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = pttn;
                }

                i++;

                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != ~pttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = ~pttn;
                }
            }

            break;

        case PTTN_DECREMENT:
            pttn = 0xF0F0F0F0;

            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != pttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = pttn;
                }

                if (pttn == 0)
                {
                    pttn = 0xF0F0F0F0;
                }
                else
                {
                    pttn--;
                }
            }

            break;

        case PTTN_INCREMENT:
            pttn = 0;

            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != pttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = pttn;
                }

                if (pttn == 0xFFFFFFFF)
                {
                    pttn = 0x0;
                }
                else
                {
                    pttn++;
                }
            }

            break;

        case PTTN_INCREMENTB:
            tempPttn = pttn;

            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != tempPttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = tempPttn;
                }

                tempPttn += 0x04040404;

                if ((tempPttn & 0xFF) == 0)
                {
                    tempPttn = pttn;
                }
            }

            break;

        case PTTN_MILLER_EFFECT:
            tempPttn = 0x55555555;

            for (i = 0; i < size; i++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != tempPttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = tempPttn;
                }

                i++;

                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + i);
                    if (temp != ~tempPttn)
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + i) = ~tempPttn;
                }
            }

            break;

        case PTTN_WALKING_ONES:
            i = 0;

            for (j = 0; j < size; j++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + j);
                    if (temp != (1 << i))
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + j) = (uint32_t)(1 << i);
                }

                i++;

                if (i >= 32)
                {
                    i = 0;
                }
            }

            break;

        case PTTN_WALKING_ZEROS:
            i = 0;

            for (j = 0; j < size; j++)
            {
                if (chk)
                {
                    temp = *(volatile uint32_t *) (pSrcAddr + j);
                    if (temp != ~(1 << i))
                    {
                        fails++;
                    }
                }
                else
                {
                    *(volatile uint32_t *) (pSrcAddr + j) = (uint32_t) ~(1 << i);
                }

                i++;
                if (i >= 32)
                {
                    i = 0;
                }
            }

            break;

        case PTTN_FREQ_SWEEP:
            i = 0;

            for (j = 1; j < size / 2; j++)
            {
                tempPttn = cZero;
                k = 0;

                while (k < j)
                {
                    if (chk)
                    {
                        temp = *(volatile uint32_t *) (pSrcAddr + i);
                        if (temp != tempPttn)
                        {
                            fails++;
                        }
                    }
                    else
                    {
                        *(volatile uint32_t *) (pSrcAddr + i) = tempPttn;
                    }

                    k++;
                    i++;

                    if (i >= size)
                    {
                        break;
                    }
                }

                if (i >= size)
                {
                    break;
                }

                tempPttn = ~cZero;
                k = 0;

                while (k < j)
                {
                    if (chk)
                    {
                        temp = *(volatile uint32_t *) (pSrcAddr + i);
                        if (temp != tempPttn)
                        {
                            fails++;
                        }
                    }
                    else
                    {
                        *(volatile uint32_t *) (pSrcAddr + i) = tempPttn;
                    }

                    k++;
                    i++;

                    if (i >= size)
                    {
                        break;
                    }
                }

                if (i >= size)
                {
                    break;
                }
            }

            break;

        default:
            break;
    }

    return fails;
}
