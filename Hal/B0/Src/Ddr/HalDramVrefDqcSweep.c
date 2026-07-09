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
* @file HalDramDqcSweep.c
*
* The Dram DQC sweeping APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "RegDdr.h"
#include "HalCpu.h"
#include "HalDram.h"
#include "HalDramVrefDqcSweep.h"
#include "HalDramTrainTest.h"
#include "Debug.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define DQC_DELAY_START                      (0x00)
#define DQC_DELAY_END                        (0x7F)
#define DQC_DELAY_STEP                       (0x1)

//For LPDDR4
#define LPDDR4_VREF_RANGE1_DQC_SWEEP_START   (0x32)   // From 42.00% to 30.04%
#define LPDDR4_VREF_RANGE1_DQC_SWEEP_END     (0x15)
#define LPDDR4_VREF_RANGE0_DQC_SWEEP_START   (0x32)   // From 30.00% to 10.0.%

//For DDR4
#define DDR4_VREF_RANGE1_DQC_SWEEP_START     (0x32)   // From 92.50% to 77.55%
#define DDR4_VREF_RANGE1_DQC_SWEEP_END       (0x1B)
#define DDR4_VREF_RANGE0_DQC_SWEEP_START     (0x32)   // From 77.55% to 45.00%, range0 follow LPDDR4 define

#define DDR_TEST_ADDR                        (0x21000000)
#define DDR_TEST_SIZE                        (0x2000)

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
typedef struct DqcSweep_t
{
    uint32_t size;

    uint32_t start;
    uint32_t end;
} DqcSweep_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static DqcSweep_t SweepDqcDelay(uint32_t byte);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// Steps of 0.60
static const char sVrefPctString[][7] =
{
    "62.90%", "62.30%", "61.70%", "61.10%", "60.50%", "59.90%", "59.30%", "58.70%",
    "58.10%", "57.50%", "56.90%", "56.30%", "55.70%", "55.10%", "54.50%", "53.90%",
    "53.30%", "52.70%", "52.10%", "51.50%", "50.90%", "50.30%", "49.70%", "49.10%",
    "48.50%", "47.90%", "47.30%", "46.70%", "46.10%", "45.50%", "44.90%", "44.30%",
    "43.70%", "43.10%", "42.50%", "41.90%", "41.30%", "40.70%", "40.10%", "39.50%",
    "38.90%", "38.30%", "37.70%", "37.10%", "36.50%", "35.90%", "35.30%", "34.70%",
    "34.10%", "33.50%", "32.90%", "32.30%", "31.70%", "31.10%", "30.50%", "29.90%",
    "29.30%", "28.70%", "28.10%", "27.50%", "26.90%", "26.30%", "25.70%", "25.10%",
    "24.60%", "24.00%", "23.40%", "22.80%", "22.20%", "21.60%", "21.00%", "20.40%",
    "19.80%", "19.20%", "18.60%", "18.00%", "17.40%", "16.80%", "16.20%", "15.60%",
    "15.00%"
};

static VrefRange_t sDdrVrefRange;
static uint32_t sDdrVref;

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
    @brief  DDR side Vref-DQ training.

    @param[in]  void

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_VrefDqcSweep(void)
{
    VrefRange_t range;
    DqcSweep_t dqcWindow;
    uint32_t byte, vref, origDq, origDqc, mrAddress, maxWindSize, maxWindVrefRow[MAX_BYTES], maxWindStart, maxRow, maxWindVrefAllRow[MAX_BYTES];

    sDdrVref = 0;
    mrAddress = 0x06;
    for(byte = 0; byte < MAX_BYTES; byte++)
    {
        origDq = HalDram_GetDq(byte);
        origDqc = HalDram_GetDqc(byte);

        maxWindSize = 0;
        maxWindVrefRow[byte] = 0;
        maxWindStart = 0;
        maxRow = DDR4_VREF_RANGE0_DQC_SWEEP_START - DDR4_VREF_RANGE1_DQC_SWEEP_END + DDR4_VREF_RANGE1_DQC_SWEEP_START + 1;
        // vrefRow = 0;
        range = cVrefRange0;

        D_PRINTF("======================== byte %1x start ======================================\n", byte);
        for (vref = DDR4_VREF_RANGE0_DQC_SWEEP_START; vref > DDR4_VREF_RANGE1_DQC_SWEEP_END; vref--, maxRow--)
        {
            D_PRINTF("RG:%1d ,vref:0x%2x  |", range, vref);
            HalDram_WriteModeReg(mrAddress, (0x1000 | 0x0080 | (range << 6) | vref), cDramDdr4);
            dqcWindow = SweepDqcDelay(byte);
            if(dqcWindow.size > maxWindSize)
            {
                maxWindSize = dqcWindow.size;
                maxWindVrefAllRow[byte] = maxRow;
            }
            D_PRINTF("|\n");
        }

        range = cVrefRange1;
        for (vref = DDR4_VREF_RANGE1_DQC_SWEEP_START; vref >= 0; vref--, maxRow--)
        {
            D_PRINTF("RG:%1d ,vref:0x%2x  |", range, vref);

            HalDram_WriteModeReg(mrAddress, (0x1000 | 0x0080 | (range << 6) | vref), cDramDdr4);
            dqcWindow = SweepDqcDelay(byte);
            if(dqcWindow.size > maxWindSize)
            {
                maxWindSize = dqcWindow.size;
                maxWindVrefAllRow[byte] = maxRow;
            }
            D_PRINTF("|\n");
            if(vref == 0) break;
        }
        D_PRINTF("======================== byte %1x end ======================================\n", byte);

        HalDram_SetDq(byte, origDq);
        HalDram_SetDqc(byte, origDqc);
        sDdrVref += maxWindVrefAllRow[byte];
    }

    sDdrVref = sDdrVref / MAX_BYTES;
    if(sDdrVref > 0x32)
    {
        sDdrVref = sDdrVref - 0x32 + DDR4_VREF_RANGE1_DQC_SWEEP_END;
        sDdrVrefRange = cVrefRange0;
    }
    else
    {
        sDdrVrefRange = cVrefRange1;
    }
    HalDram_WriteModeReg(mrAddress, (0x1000 | 0x0080 | (sDdrVrefRange << 6) | sDdrVref), cDramDdr4);
    
    D_PRINTF("RG:%1d ,vref:0x%2x\n", sDdrVrefRange, sDdrVref);
    for(byte = 0; byte < MAX_BYTES; byte++)
    {
        D_PRINTF("byte:%d  |", byte);
        dqcWindow = SweepDqcDelay(byte);
        HalDram_SetDq(byte, ((dqcWindow.start + dqcWindow.end) / 2));
        HalDram_SetDqc(byte, ((dqcWindow.start + dqcWindow.end) / 2));
        D_PRINTF("|\n");
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Set DDR side Vref value.

    @param[in]  range       Vref range
    @param[in]  vref        Vref value
    @param[in]  ddrType     ddr Type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SetDdrVref(VrefRange_t range, uint32_t vref, DramType_t ddrType)
{
    if (ddrType == cDramLpddr4)
    { /// LPDDR4
        HalDram_WriteModeReg(0x0E, ((range << 6) | vref), cDramLpddr4);
    }
    else
    { /// DDR4
        HalDram_WriteModeReg(0x06, (0x1000 | 0x0080 | (range << 6) | vref), cDramDdr4);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save  DDR side Vref value.

    @param[in]  range       pointer of the memory used to save Vref range
    @param[in]  vref        pointer of the memory used to save Vref value

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDdrVref(VrefRange_t* range, uint32_t* vref)
{
    if((range == NULL) || (vref == NULL))
    {
        return cEcInvalidParameter;
    }

    *range = sDdrVrefRange;
    *vref = sDdrVref;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump Vref-DQC training result registers.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_VrefDqcDump(Printf_t print)
{
    uint32_t byte;

    for(byte = 0; byte <= MAX_BYTES; byte++)
    {
        rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

        print("----------------# Byte - %d #----------------\n", byte);
        print("DPHY_DQN_WDQ0_DLY @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[0], rDfi.dphyDqnWdq0Dly[0].all);
        print("DPHY_DQN_WDQ2_DLY @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[1], rDfi.dphyDqnWdq0Dly[1].all);
        print("DPHY_DQN_WDQ4_DLY @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[2], rDfi.dphyDqnWdq0Dly[2].all);
        print("DPHY_DQN_WDQ6_DLY @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[3], rDfi.dphyDqnWdq0Dly[3].all);
        print("DPHY_DQN_WDM_DLY  @0x%x = 0x%x\n", &rDfi.dphyDqnWdmDly, rDfi.dphyDqnWdmDly.all);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Sweep DQC delay.

    @param[in]  byte            the byte lane to sweep DQC delay

    @return     DqcSweep_t      DQC window
**/
//-----------------------------------------------------------------------------
static DqcSweep_t SweepDqcDelay(uint32_t byte)
{
    DqcSweep_t dqcWindow;
    uint32_t dqc, dq;
    uint32_t testErr, flag = 0, start = 0, end = 0;

    for (dqc = DQC_DELAY_START; dqc <= DQC_DELAY_END; dqc += DQC_DELAY_STEP)
    {
        dq = dqc;
        HalDram_SetDq(byte, dq);
        HalDram_SetDqc(byte, dqc);

        HalDram_TrainTestByte64(byte, (uint64_t*)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestWrite);
        testErr = HalDram_TrainTestByte64(byte, (uint64_t*)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
        if(testErr == 0)
        {
            if(flag == 0)
            {
                flag = 1;
                start = dqc;
            }
            end = dqc;
            D_PRINTF(" ");
        }
        else
        {
            D_PRINTF("X");
        }
    }

    dqcWindow.start = start;
    dqcWindow.end = end;
    dqcWindow.size = end - start;

    return dqcWindow;
}

