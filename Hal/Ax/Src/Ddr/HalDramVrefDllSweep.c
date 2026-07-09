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
#include "HalDramVrefDllSweep.h"
#include "HalDramTrainTest.h"
#include "MemAlloc.h"
#include "Debug.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define DDR_TEST_ADDR (0x21000000)
#define DDR_TEST_SIZE (0x2000)

#define DLL_PHSEL_START (0x00)
#define DLL_PHSEL_END (0x3F)
#define DLL_PHSEL_STEP (0x2)
#define DLL_PHSEL_SIZE (64)

//LPDDR4 Vref range
#define LPDDR4_VREF_RANGE1_SWEEP_START (0x32)
#define LPDDR4_VREF_RANGE1_SWEEP_END (0x15)
#define LPDDR4_VREF_RANGE0_SWEEP_START (0x32)


//DDR4 Vref range
#define DDR4_VREF_RANGE1_SWEEP_START (0x32)
#define DDR4_VREF_RANGE1_SWEEP_END (0x1B)
#define DDR4_VREF_RANGE0_SWEEP_START (0x32)
#define DDR4_VREF_COUNT (0x33)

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
typedef struct DllSweep_t
{
    uint32_t size;
    uint32_t start;
    uint32_t end;
    uint32_t passWindowSize;
    uint32_t failWindowSize;
} DllSweep_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static DllSweep_t SweepDllPhase(uint32_t byte, DllSweepEdge_t edge, uint32_t vref);
static void BackupOriginalVdac(void);
static void RestoreOriginalVdac(void);
void ClearDllPhselWindow(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static uint32_t sOrigPhsel0, sOrigPhsel1;
static uint32_t regDphyVrefCtrl0, regDphyApbCtrl0, regDphyVrefCtrl3;
// uint8_t gDllPhselWindow[DLL_PHSEL_SIZE][DLL_PHSEL_SIZE];
uint8_t* gDllPhselWindow;
uint64_t* testAddr;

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
    @brief  DDR Vref-DLL training.

    @param[in]  edge        edge of training(positive, negative or both).

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_VrefDllSweep(DllSweepEdge_t edge, Dram_DllResult_t *dllResult)
{
    DramType_t ddrType;
    DllSweep_t dllWindow;
    VrefRange_t range = cVrefRange0;

    uint32_t byte, vrefRow, topWindow, btmWindow, leftWindow, rightWindow;
    int32_t vref, x, mid_x, mid_y; // For loop comparison with <0 invalid with uint32_t
    uint32_t maxDllWindStart = 0;
    uint32_t maxDllWindEnd = 0;
    uint32_t maxDllWindSize = 0;
    uint32_t maxDllWindVrefRow = 0;
    uint32_t minDllWindVrefRow = 0;
    uint32_t overallSmallestVrefRow = 0;

    uint32_t vrefDllSweepThreshold;
    uint32_t vrefRange1SweepStart, vrefRange1SweepEnd;
    uint32_t vrefRange0SweepStart;
    uint32_t dqsPerByte[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8}, byte_x[MAX_BYTES], byte_y[MAX_BYTES];

    /// According load dram initial setting to get ddr type
    if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0xB)
    {
        ddrType = cDramLpddr4;
        vrefRange1SweepStart = LPDDR4_VREF_RANGE1_SWEEP_START;
        vrefRange1SweepEnd   = LPDDR4_VREF_RANGE1_SWEEP_END;
        vrefRange0SweepStart = LPDDR4_VREF_RANGE0_SWEEP_START;
        vrefDllSweepThreshold = 30;   // Top 30 elements are from Range 1, Low 50 from Range 20
    }
    else if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0x3)
    {
        ddrType = cDramDdr4;
        vrefRange1SweepStart = DDR4_VREF_RANGE1_SWEEP_START;
        vrefRange1SweepEnd   = DDR4_VREF_RANGE1_SWEEP_END;
        vrefRange0SweepStart = DDR4_VREF_RANGE0_SWEEP_START;
        vrefDllSweepThreshold = 24;   // Top 25 elements are from Range 1, Low 50 from Range 2
        BackupOriginalVdac();
    }
    else
    { // ddrType = cDramNone;
        return cEcInvalidParameter;
    }

    /// Perform sweep for each byte.
    for (uint8_t dq = 0; dq < MAX_BYTES; dq++)
    {
        byte = dqsPerByte[dq];
        /// Save orign DLL Phase.
        HalDram_GetDll(byte, &sOrigPhsel0, &sOrigPhsel1);

        /// Write byte pattern.
        HalDram_TrainTestByte64(byte, (uint64_t*) DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestWrite);

        /// Reset max DLL window size and Vref row number to zero.
        maxDllWindSize = 0;
        maxDllWindVrefRow = 0;
        maxDllWindStart = 0;
        minDllWindVrefRow = 0;
        vrefRow = 0;

        /// Range-1
        ClearDllPhselWindow();
        D_PRINTF("=============================byte%x start=================================\n", byte);

        for (vref = vrefRange0SweepStart; vref >= 0; vref--)
        {
            // HalDram_SetSocVrefDac(((ddrType == cDramLpddr4)? cVrefRange1 : cVrefRange0), vref, ddrType);
            HalDram_SetSocVrefDac(range, vref, ddrType);
            dllWindow = SweepDllPhase(byte, edge, vref);
            if (dllWindow.size > maxDllWindSize)
            {
                maxDllWindSize = dllWindow.size;
                maxDllWindVrefRow = vrefRow;

                maxDllWindStart = dllWindow.start;
                maxDllWindEnd = dllWindow.end;
            }
            if (dllWindow.size != 0) minDllWindVrefRow = vref; 
            
            vrefRow++;
        }

        topWindow = 0;
        btmWindow = 64;
        leftWindow = 64;
        rightWindow = 0;

        for (vref = vrefRange1SweepStart; vref >= 0; vref--)
        {
            for (x = DLL_PHSEL_START; x <= DLL_PHSEL_END; x++)
            {
                if (gDllPhselWindow[x * DLL_PHSEL_END + vref] == 0)
                {
                    if (topWindow < vref) topWindow = vref;
                    if (btmWindow > vref) btmWindow = vref;
                }
            }
        }

        mid_y = (btmWindow + topWindow) / 2;
        for (x = DLL_PHSEL_START; x <= DLL_PHSEL_END; x++)
        {
            if (gDllPhselWindow[x * DLL_PHSEL_END + mid_y] == 0)
            {
                if (leftWindow > x) leftWindow = x;
                if (rightWindow < x) rightWindow = x;
            }
        }

        mid_x = (leftWindow + rightWindow) / 2;
        for (vref = vrefRange1SweepStart; vref >= 0; vref--)
        {
            D_PRINTF("[DRAM] Range:%x Vref:%x   |",range,vref);
            for (x = DLL_PHSEL_START; x <= DLL_PHSEL_END; x++)
            {
                if ((x == mid_x) && (vref == mid_y)) D_PRINTF("O");
                else if (gDllPhselWindow[x * DLL_PHSEL_END + vref] == 0) D_PRINTF(" ");
                else D_PRINTF("X");
            }
            D_PRINTF("|\n");
        }

        D_PRINTF("=============================byte%x end=================================\n", byte);

        if (maxDllWindVrefRow > overallSmallestVrefRow)
        {
            overallSmallestVrefRow = maxDllWindVrefRow;
        }
        byte_x[byte] = mid_x;

        ///  Reset the PHSEL0 and PHSEL1 to original values.
        HalDram_SetDll(byte, sOrigPhsel0, sOrigPhsel1);

        if (ddrType == cDramDdr4)
        {
            RestoreOriginalVdac();
        }

        dllResult->byteResult[byte].upper.phSel = (uint16_t) mid_x;
        dllResult->byteResult[byte].upper.vref  = (uint16_t) topWindow;

        dllResult->byteResult[byte].lower.phSel = (uint16_t) mid_x;
        dllResult->byteResult[byte].lower.vref  = (uint16_t) btmWindow;

        dllResult->byteResult[byte].left.phSel = (uint16_t) leftWindow;
        dllResult->byteResult[byte].left.vref  = (uint16_t) mid_y;

        dllResult->byteResult[byte].right.phSel = (uint16_t) rightWindow;
        dllResult->byteResult[byte].right.vref  = (uint16_t) mid_y;
    }

    HalDram_SetSocVrefDac(range, maxDllWindVrefRow, ddrType);
    for (byte = 0; byte < MAX_BYTES; byte++)
    {
        HalDram_SetDll(byte, byte_x[byte], byte_x[byte]);
    }
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Sets the Vref of SoC size.

    @param[in]  range       Vref range
    @param[in]  vref        Vref value
    @param[in]  ddrType     ddr Type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SetSocVrefDac(VrefRange_t range, uint32_t vref, DramType_t ddrType)
{
    rDfi.dphyVrefCtrl0.b.VREFINT_EN = 0;                    // VDAC provides variable VREF, VREF pad should be floating
    rDfi.dphyVrefCtrl0.b.VDAC_PU = 1;                       // VDAC_PU = 1
    rDfi.dphyVrefCtrl0.b.VDAC_REFBUF_TRI = 1;               // VDAC_REBUF_TRI = 1

    if (ddrType == cDramLpddr4)
    { // LPDDR4
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_SEL = 1;             // VDAC_VREF_SEL = 1, VDDO_DRV for LPDDR4x
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_RNGE_DRV = range;    // VDAC_VREF_RNGE_DRV, Set the Range
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL_DRV = vref;     // VDAC_VREF_CTRL_DRV, Set the Vref Value

        rDfi.dphyApbCtrl0.b.VDAC_VREF_CTRL_DRV1 = vref;     // PMVDAC1 VREF Control based on VDDO_DRV for LPDDR4X mode.
    }
    else
    { // DDR4
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_SEL = 0;             // VDAC_VREF_SEL = 0, VDDO_DRV for non-DDR4x
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_RNGE = range;        // VDAC_VREF_RNGE, Set the Range
        rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL = vref;         // VDAC_VREF_CTRL, Set the Vref Value

        rDfi.dphyApbCtrl0.b.VDAC_VREF_CTRL1 = vref;         // PMVDAC1 VREF Control based on VDDQ_DRV for non-LPDDR4X mode.
    }

    rDfi.dphyVrefCtrl3.b.VDAC_PU1 = 1;                      // PMVDAC1 Power Up.
    rDfi.dphyVrefCtrl3.b.VDAC_REFBUF_TRI1 = 1;              // PMVDAC1 Reference Buffer Enable

    if (ddrType == cDramLpddr4)
    { // LPDDR4
        rDfi.dphyVrefCtrl3.b.VDAC_VREF_SEL1 = 1;            // PMVDAC1 Source Voltage Select
        rDfi.dphyVrefCtrl3.b.VDAC_VREF_RNGE_DRV1 = range;   // PMVDAC1 VREF Range Based on VDDO_DRV for LPDDR4X mode.
    }
    else
    {
        rDfi.dphyVrefCtrl3.b.VDAC_VREF_SEL1 = 0;            // PMVDAC1 Source Voltage Select
        rDfi.dphyVrefCtrl3.b.VDAC_VREF_RNGE1 = range;       // PMVDAC1 VREF Range Based on VDDQ_DRV for non-LPDDR4X mode.
    }
    HalCpu_DelayUsec(100);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore the Vref setting of SoC size.

    @param[in]  range       pointer to Vref range
    @param[in]  vref        pointer to Vref value

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveSocVref(VrefRange_t* range, uint32_t* vref)
{
    if (range == NULL || vref == NULL)
    {
        return cEcInvalidParameter;
    }

    *range = rDfi.dphyVrefCtrl0.b.VDAC_VREF_RNGE;
    *vref = rDfi.dphyVrefCtrl0.b.VDAC_VREF_CTRL;
    
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save DLL registers.

    @param[in]  pDll        pointer to the memory to store DLL register date

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDllReg(uint32_t* pDll)
{
    if (pDll == NULL)
    {
        return cEcInvalidParameter;
    }
    if (rDfi.dphyDll0Ctrl[0].all == 0)
    {
        rDfi.dphyDll0Ctrl[0].all = 0x15151515;
        rDfi.dphyDll0Ctrl[1].all = 0x15151515;
        rDfi.dphyDll0Ctrl[2].all = 0x15151515;
        rDfi.dphyDll0Ctrl[3].all = 0x15151515;
    }

    pDll[0] = rDfi.dphyDll0Ctrl[0].all;
    pDll[1] = rDfi.dphyDll0Ctrl[1].all;
    pDll[2] = rDfi.dphyDll0Ctrl[2].all;
    pDll[3] = rDfi.dphyDll0Ctrl[3].all;
    pDll[4] = rDfi.dphyDll0Ctrl[4].all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore DLL registers.

    @param[in]  pDll        pointer to the memory to restore DLL register date

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDllReg(uint32_t const* pDll)
{
    if (pDll == NULL)
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyDll0Ctrl[0].all = pDll[0];
    rDfi.dphyDll0Ctrl[1].all = pDll[1];
    rDfi.dphyDll0Ctrl[2].all = pDll[2];
    rDfi.dphyDll0Ctrl[3].all = pDll[3];
    rDfi.dphyDll0Ctrl[4].all = pDll[4];

    HalDram_DllReset();
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump the registers releated to Vref-DLL training.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_VrefDllDump(Printf_t print)
{
    volatile DphyDll0Ctrl_t* pDphyDllCtrl = NULL;

    print("DPHY_VREF_CTRL0   @0x%x = 0x%x\n", &rDfi.dphyVrefCtrl0, rDfi.dphyVrefCtrl0.all);
    print("DPHY_APB_CTRL0    @0x%x = 0x%x\n", &rDfi.dphyApbCtrl0,  rDfi.dphyApbCtrl0.all);
    print("DPHY_VREF_CTRL3   @0x%x = 0x%x\n", &rDfi.dphyVrefCtrl3, rDfi.dphyVrefCtrl3.all);
    print("DPHY_DLL0_CTRL    @0x%x = 0x%x\n", &rDfi.dphyDll0Ctrl[0], rDfi.dphyDll0Ctrl[0].all);
    print("DPHY_DLL1_CTRL    @0x%x = 0x%x\n", &rDfi.dphyDll0Ctrl[1], rDfi.dphyDll0Ctrl[1].all);
    print("DPHY_DLL2_CTRL    @0x%x = 0x%x\n", &rDfi.dphyDll0Ctrl[2], rDfi.dphyDll0Ctrl[2].all);
    print("DPHY_DLL3_CTRL    @0x%x = 0x%x\n", &rDfi.dphyDll0Ctrl[3], rDfi.dphyDll0Ctrl[3].all);
    print("DPHY_DLL4_CTRL    @0x%x = 0x%x\n", &rDfi.dphyDll0Ctrl[4], rDfi.dphyDll0Ctrl[4].all);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Sweep DLL phase.

    @param[in]  byte    byte lane selection to sweep DLL
    @param[in]  edge    DLL sweeping edge

    @return     void
**/
//-----------------------------------------------------------------------------
static DllSweep_t SweepDllPhase(uint32_t byte, DllSweepEdge_t edge, uint8_t vref)
{
    DllSweep_t dllWindow;
    uint32_t phsel, testErr;
    uint32_t flag = 0, start = 0, end = 0;
    uint8_t dllStep;
    dllStep = (((edge == cDllSweepPositive) || (edge == cDllSweepNegative))? 2 : 1);

    /// Sweep the positive edge, phsel0 - Rising edge phase select
    // for (phsel = DLL_PHSEL_START; phsel <= DLL_PHSEL_END; phsel += DLL_PHSEL_STEP)
    for (phsel = DLL_PHSEL_START; phsel <= DLL_PHSEL_END; phsel += dllStep)
    {
        if (edge == cDllSweepPositive)
        {
            HalDram_SetDll(byte, phsel, sOrigPhsel1);
        }
        else if (edge == cDllSweepNegative)
        {
            HalDram_SetDll(byte, sOrigPhsel0, phsel);
        }
        else
        {
            HalDram_SetDll(byte, phsel, phsel);
        }

        testErr = HalDram_TrainTestByte64(byte, (uint64_t*) DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
        // testErr = HalDram_TrainTestByte64(byte, (uint64_t*)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
        if(testErr == 0)
        {
            if(flag == 0)
            {
                flag = 1;
                start = phsel;
            }
            end = phsel;
            gDllPhselWindow[phsel * DLL_PHSEL_END + vref] = 0;
        }
        else gDllPhselWindow[phsel * DLL_PHSEL_END + vref] = 1;
    }

    dllWindow.start = start;
    dllWindow.end = end;
    dllWindow.size = end - start;
    return dllWindow;
}

void BackupOriginalVdac(void)
{
    regDphyVrefCtrl0 = rDfi.dphyVrefCtrl0.all;
    regDphyApbCtrl0  = rDfi.dphyApbCtrl0.all;
    regDphyVrefCtrl3 = rDfi.dphyVrefCtrl3.all;
}

void RestoreOriginalVdac(void)
{
    rDfi.dphyVrefCtrl0.all = regDphyVrefCtrl0;
    rDfi.dphyApbCtrl0.all  = regDphyApbCtrl0;
    rDfi.dphyVrefCtrl3.all = regDphyVrefCtrl3;
}

void ClearDllPhselWindow(void)
{
    uint8_t byte, vref, phselx, phsely;

    for(phsely = 0; phsely < DLL_PHSEL_SIZE; phsely++)
    {
        for(phselx = 0; phselx < DLL_PHSEL_SIZE; phselx++)
        {
            // gDllPhselWindow[phsely][phselx] = 0;
            gDllPhselWindow[phselx * DLL_PHSEL_SIZE + phsely] = 0;
        }

    }
}
