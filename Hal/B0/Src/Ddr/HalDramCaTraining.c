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
* @file HalDramCaTraining.c
*
* The Dram command bus training APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "RegDdr.h"
#include "BuildCommon.h"
#include "HalDramCaTraining.h"

#if _LOADER_NAME_ == LOADER_IceLoader
#include "HalCpu.h"
#include "HalDram.h"
#include "HalDramTrainTest.h"
#endif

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
#if _LOADER_NAME_ == LOADER_IceLoader
#define MAX_CK_LINE         (4)             ///< Max number of clock signals
#define MAX_CA_LINE         (6)             ///< CA bus width

#define MAX_CK_DLY          (0x7F)
#define MAX_AD_DLY          (0x7F)
#define MAX_CA_DLY          (0x7F)

#define CA_TRAIN_PATTN_R    (0x3F)          ///< CA training pattern

#define DDR_TEST_ADDR       0x21000000      ///< DDR test start address
#define DDR_TEST_SIZE       0x2000          ///< DDR test unit

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
typedef struct SweepMargin_t
{
    uint32_t setup;
    uint32_t hold;
} SweepMargin_t;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static SweepMargin_t SweepCs(uint32_t ckLine, uint32_t cabitMap[2][6], uint32_t ckBytesLane, uint32_t type);
static SweepMargin_t SweepCa(uint32_t ckLine, uint32_t cabitMap[2][6], uint32_t ckBytesLane, uint32_t type);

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
    @brief  DDR CA bus training.

    @param[in]  ckMap       clock signal mapping
    @param[in]  caBitMap    CA to DQ signal mapping
    @param[in]  numClks     number of clocks needs to training
    @param[in]  type        DDR type

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_CaTraining(const uint32_t * ckMap,CaBitMapArray_t *const pCaBitMapArray, uint32_t numClks, DdrTestMode_t type)
{
    SweepMargin_t margin;
    uint32_t i, j;
    uint32_t origCk, origCs, origCa;
    uint32_t c2dOffset = 0;
    uint32_t csTmpOffset[MAX_CK_LINE] = {0};
    uint32_t sumCsTmpOffset = 0;
    uint32_t flagCsNeedsMove = 0;
    uint32_t finalCs = 0;
    uint32_t caTmpOffset[MAX_CK_LINE] = {0};
    uint32_t sumCaTmpOffset = 0;
    uint32_t flagCaNeedsMove = 0;
    uint32_t finalCa = 0;

    if ((ckMap == NULL) || (pCaBitMapArray == NULL) || (numClks > MAX_CK_LINE))
    {
        return cEcInvalidParameter;
    }

    /// Save the orign CS and CA delay
    origCs = HalDram_GetAdDelay(0);     ///< AD holds CS delay
    origCa = HalDram_GetCaDelay(5);     ///< Assumes all CAs are equal

    /// Step 1. Training CS-CKs
    for (i = 0; i < numClks; i++)
    {
        margin = SweepCs(ckMap[i], pCaBitMapArray[i], i, type);
        if(margin.setup > margin.hold)
        {
            if((margin.setup - margin.hold) > 6)
            {
                csTmpOffset[ckMap[i]] = (margin.setup - margin.hold) / 2;
                sumCsTmpOffset += csTmpOffset[ckMap[i]];
                flagCsNeedsMove++;
            }
        }
        else if(margin.hold > margin.setup)
        {
            /// Center all CKs to CS for which hold is greater.
            if((margin.hold - margin.setup) > 6)
            {
                origCk = HalDram_GetCkDelay(ckMap[i]);
                HalDram_SetCkcDelay(ckMap[i], (origCk + ((margin.hold - margin.setup) / 2)));
                HalDram_SetCkDelay(ckMap[i], (origCk + c2dOffset + ((margin.hold - margin.setup) / 2)));
            }
        }
    }

    if(flagCsNeedsMove)
    {
        /// If CS setup > hold, needs moving CS for all CLKs
        finalCs = sumCsTmpOffset / flagCsNeedsMove;
        HalDram_SetAdcDelay(0, (origCs + finalCs));
        HalDram_SetAdDelay(0, (origCs + c2dOffset + finalCs));

        /// Move rest of the CKs additional offset due to CS moving
        for(i = 0; i < numClks; i++)
        {
            if(csTmpOffset[ckMap[i]] == 0)
            {
                origCk = HalDram_GetCkDelay(ckMap[i]);
                HalDram_SetCkcDelay(ckMap[i], (origCk + finalCs));
                HalDram_SetCkDelay(ckMap[i], (origCk + c2dOffset + finalCs));
            }
        }
    }

    /// Setp 2. Training CA-CKs
    for(i = 0; i < numClks; i++)
    {
        margin = SweepCa(ckMap[i], pCaBitMapArray[i], i, type);
        if(margin.setup > margin.hold)
        {
            if((margin.setup - margin.hold) > 6)
            {
                caTmpOffset[ckMap[i]] = (margin.setup - margin.hold) / 2;
                sumCaTmpOffset += caTmpOffset[ckMap[i]];
                flagCaNeedsMove++;
            }
        }
        else if(margin.hold > margin.setup)
        {
            /// Hold margin > setup mergin, needs to delay CLKs and CS
            if((margin.hold-margin.setup) > 6)
            {
                uint32_t caCkHold = (margin.hold - margin.setup) / 2;

                /// Move CK
                for(j = 0; j < numClks; j++)
                {
                    origCk = HalDram_GetCkDelay(ckMap[j]);
                    HalDram_SetCkcDelay(ckMap[j], (origCk + caCkHold));
                    HalDram_SetCkDelay(ckMap[j], (origCk + c2dOffset + caCkHold));
                }

                /// Move CS with CK
                HalDram_SetAdcDelay(0, (origCs + caCkHold));
                HalDram_SetAdDelay(0, (origCs + c2dOffset + caCkHold));
            }
        }
    }

    if(flagCaNeedsMove)
    {
        /// Move CA
        finalCa = sumCaTmpOffset / flagCaNeedsMove;
        for(i = 0; i < MAX_CA_LINE; i++)
        {
            HalDram_SetCacDelay(i, (origCa + finalCa));
            HalDram_SetCaDelay(i, (origCa + c2dOffset + finalCa));
        }

        /// Move rest of the CKs additional offset due to CA
        for(i = 0; i < numClks; i++)
        {
            if(caTmpOffset[ckMap[i]] == 0)
            {
                origCk = HalDram_GetCkDelay(ckMap[i]);
                HalDram_SetCkcDelay(ckMap[i], (origCk + finalCa));
                HalDram_SetCkDelay(ckMap[i], (origCk + c2dOffset + finalCa));
            }
        }
    }

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  Set up DDR enter into CA training mode.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void EnterCaTrain(void)
{
    rUmctl2.rfshctl3.b.DIS_AUTO_REFRESH = 0x1;                      // Disable auto-refresh
    HalCpu_DelayUsec(50);                                           // Wait tVREFca_Long {<=250ns}

    rDfi.dphyCatCtrl0.b.CA_TRAIN_PATTERN_R = CA_TRAIN_PATTN_R;      // CA_TRAIN_PATTERN_R = 0x3F, R101280D0h[9:0]
    rDfi.dphyCatCtrl0.b.CA_TRAIN_CSN = 0x1;                         // CA_TRAIN_CSN = 0x1, R101280D0h[12]
    rDdrController.ddrTopTrainingCtrl.b.WRLVL_EN = 1;               // Enable for TDO path
    rDfi.dphyCatCtrl0.b.CA_TRAIN_EN = 1;                            // CA_TRAIN_EN = 0x1, R101280D0h[31]

    rUmctl2.mrctrl0.b.MR_TYPE = 0;                                  // Set to 0 for MR Write
    rUmctl2.mrctrl1.b.MR_DATA = 0x0D01;                             // MR Address (For LPDDR 2/3/4) Bits[15:8], Data (Val=MR_Data & 0xFF)
    rUmctl2.mrctrl0.b.MR_RANK = 0x5;                                // Rank
    rUmctl2.mrctrl0.b.MR_WR = 0x1;                                  // Initiate MRR
    while(rUmctl2.mrstat.b.MR_WR_BUSY == 1);                        // MR_WR_BUSY, 1=Busy, 0=SOC can initiate Mode Register Write

    rDdrController.axiDctrlControlReset.b.CKE_PAD_RESET = 0x1;      // CKE low
    HalCpu_DelayUsec(50);
}

//-----------------------------------------------------------------------------
/**
    @brief  Set up DDR exit CA training mode.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void ExitCaTrain(void)
{
    rUmctl2.rfshctl3.b.DIS_AUTO_REFRESH = 0x0;                      // Enable auto-refresh
    HalCpu_DelayUsec(50);                                           // Wait tVREFca_Long {<=250ns}

    rDdrController.ddrTopTrainingCtrl.b.WRLVL_EN = 0;               // Disable for TDO path
    rDfi.dphyCatCtrl0.b.CA_TRAIN_EN = 0;                            // CA_TRAIN_EN = 0, R101280D0h[31]

    // Disable CBT
    rUmctl2.mrctrl0.b.MR_TYPE = 0;                                  // Set to 0 for MR Write
    rUmctl2.mrctrl1.b.MR_DATA = 0x0D00;                             // MR Address (For LPDDR 2/3/4) Bits[15:8], Data (Val=MR_Data & 0xFF)
    rUmctl2.mrctrl0.b.MR_RANK = 0x5;                                // Rank
    rUmctl2.mrctrl0.b.MR_WR = 0x1;                                  // Initiate MRR
    while(rUmctl2.mrstat.b.MR_WR_BUSY == 1);                        // MR_WR_BUSY, 1=Busy, 0=SOC can initiate Mode Register Write

    rDdrController.axiDctrlControlReset.b.CKE_PAD_RESET = 0x0;      // CKE low
    HalCpu_DelayUsec(50);
}

//-----------------------------------------------------------------------------
/**
    @brief  DDR CA training command bus pattern testing.

    @param[in]  index       DQ data byte lane
    @param[in]  caBitMap    DQ to CA bus mapping

    @return     uint32_t    return true if test pattern matched.
**/
//-----------------------------------------------------------------------------
static uint32_t CbtPatternTest(uint32_t index, uint32_t caBitMap[2][6])
{
    uint32_t caLine, dqStatus, caPatternBitVal, chBitValA, chBitValB;
    uint32_t cmpStatusA[MAX_CA_LINE] = {0};
    uint32_t cmpStatusB[MAX_CA_LINE] = {0};
    uint32_t sumRetPerCa = 1, sumRetAllca = 1;

    /// 1. Send CA pattern to DRAM.
    rDfi.dphyPhyUser0.b.CA_TRAIN_PULSE = 1;
    HalCpu_DelayUsec(50);   /// Wait tADR {<=20ns}

    /// 2. Read the CA pattern from DQ bus.
    if(index == 0)
    {
        dqStatus = rDfi.dphyCatStat0[0].all;
    }
    else if(index == 1)
    {
        dqStatus = rDfi.dphyCatStat0[1].all;
    }
    else
    {
        dqStatus = rDfi.dphyCatStat4.b.DQ_STAT4;
    }

    /// 3. Compare value with CA_TRAIN_PATTERN_R and record result.
    for (caLine = 0; caLine < MAX_CA_LINE; caLine++)
    {
        caPatternBitVal = (CA_TRAIN_PATTN_R & (1 << caLine)) >> caLine;

        chBitValA = (dqStatus & (1 << caBitMap[0][caLine])) >> caBitMap[0][caLine];
        if(chBitValA == caPatternBitVal)
        {
            cmpStatusA[caLine] = 1;
        }

        chBitValB = (dqStatus & (1 << caBitMap[1][caLine])) >> caBitMap[1][caLine];
        if(chBitValB == caPatternBitVal)
        {
            cmpStatusB[caLine] = 1;
        }
    }
    for (caLine = 0; caLine < MAX_CA_LINE; caLine++)
    {
        sumRetPerCa = cmpStatusA[caLine] & cmpStatusB[caLine];
        sumRetAllca &= sumRetPerCa;
    }

    return sumRetAllca;
}

//-----------------------------------------------------------------------------
/**
    @brief  Sweeping CS bus delay value for a specific clock signal.

    @param[in]  ckLine              clock signal number
    @param[in]  cabitMap            DQ to CA mapping
    @param[in]  ckBytesLane         byte lane of the clock signal
    @param[in]  type                DDR type

    @return     SweepMargin_t       return the CS margin for a specific clock signal
**/
//-----------------------------------------------------------------------------
static SweepMargin_t SweepCs(uint32_t ckLine, uint32_t cabitMap[2][6], uint32_t ckBytesLane, DdrTestMode_t type)
{
    uint32_t regCk[2], regCs0, regCa[5];
    uint32_t origCk, origCs, origCa;
    uint32_t c2dOffset = 0;
    uint32_t retVal = 0;
    SweepMargin_t margin = {.setup = 0, .hold = 0};

    /// Save orign CA-CS-CK delay registers
    HalDram_SaveCkReg(regCk);
    HalDram_SaveCsReg(&regCs0);
    HalDram_SaveCaReg(regCa);

    origCk = HalDram_GetCkDelay(ckLine);
    origCs = HalDram_GetAdDelay(0);
    origCa = HalDram_GetCaDelay(5);     // Get CA5

    if(type == cDdrCbtTest)
    {
        EnterCaTrain();
    }

    /// Step 1. Sweeping CS/CSC delay to check CS setup time.
    uint32_t adcDly = 0, adDly = 0;
    for (adcDly = 0; adcDly <= MAX_CA_DLY - origCs; adcDly++)
    {
        adDly = adcDly + c2dOffset;                 // Offset for launching flop
        if(adDly > MAX_CA_DLY)
        {
            adDly = MAX_CA_DLY;
            break;
        }

        HalDram_SetAdDelay(0, adDly + origCs);      // Sweep CS, keep original CA
        HalDram_SetAdcDelay(0, adcDly + origCs);

        if(type == cDdrCbtTest)
        {
            retVal = CbtPatternTest(ckBytesLane, cabitMap);
        }
        else
        {
            HalDram_TrainTest((uint32_t *)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestWrite);
            retVal = HalDram_TrainTest((uint32_t *)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
        }
        if(retVal == 0)
        {
            margin.setup = adcDly - 1;
            break;
        }
    }

    /// Restore CA-CS-CK delay registers
    HalDram_RestoreCkReg(regCk);
    HalDram_RestoreCsReg(regCs0);
    HalDram_RestoreCaReg(regCa);

    /// Step 2. Sweeping CK/CKC delay while AD/ADC = orig to check hold time.
    uint32_t ckcDly=0, ckDly=0;
    for (ckcDly = 0; ckcDly <= MAX_CK_DLY - origCk; ckcDly++)
    {
        ckDly = ckcDly + c2dOffset;     // Offset for launching flop
        if(ckDly > MAX_CK_DLY)
        {
            ckDly = MAX_CK_DLY;
            break;
        }

        HalDram_SetCkDelay(ckLine, ckDly + origCk);
        HalDram_SetCkcDelay(ckLine, ckcDly + origCk);

        uint32_t caLine = 0;
        for(caLine = 0; caLine < MAX_CA_LINE; caLine++)   // LPDDR4 CA[5:0], DDR4 CA[9:0]
        {
            HalDram_SetCaDelay(caLine, ckDly + origCa);
            HalDram_SetCacDelay(caLine, ckcDly + origCa);
        }

        if(type == cDdrCbtTest)
        {
            retVal = CbtPatternTest(ckBytesLane, cabitMap);
        }
        else
        {
            HalDram_TrainTest((uint32_t *)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestWrite);
            retVal = HalDram_TrainTest((uint32_t *)DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
        }
        if(retVal == 0)
        {
            margin.hold = ckcDly - 1;
            break;
        }
    }

    if(type == cDdrCbtTest)
    {
        ExitCaTrain();
    }

    /// Restore CA-CS-CK delay registers
    HalDram_RestoreCkReg(regCk);
    HalDram_RestoreCsReg(regCs0);
    HalDram_RestoreCaReg(regCa);

    return margin;
}

//-----------------------------------------------------------------------------
/**
    @brief  Sweeping CA bus delay value for a specific clock signal.

    @param[in]  ckLine              clock signal number
    @param[in]  cabitMap            DQ to CA mapping
    @param[in]  ckBytesLane         byte lane of the clock signal
    @param[in]  type                DDR type

    @return     SweepMargin_t       return the CA margin for a specific clock signal
**/
//-----------------------------------------------------------------------------
static SweepMargin_t SweepCa(uint32_t ckLine, uint32_t cabitMap[2][6], uint32_t ckBytesLane, DdrTestMode_t type)
{
    uint32_t regCk[2], regCs0, regCa[5];
    uint32_t origCk, origCs, origCa;
    uint32_t c2dOffset = 0;
    uint32_t retVal = 0;
    SweepMargin_t margin = {.setup = 0, .hold = 0};

    /// Save orign CA-CS-CK delay registers
    HalDram_SaveCkReg(regCk);
    HalDram_SaveCsReg(&regCs0);
    HalDram_SaveCaReg(regCa);

    origCk = HalDram_GetCkDelay(ckLine);
    origCs = HalDram_GetAdDelay(0);
    origCa = HalDram_GetCaDelay(5);         // Get CA5

    if(type == cDdrCbtTest)
    {
        EnterCaTrain();
    }

    /// Step 1. Sweeping CA/CAC delay to check setup margin
    uint32_t cacDly = 0, caDly = 0, adcDly = 0, adDly = 0;
    for (cacDly = 0x0; cacDly <= MAX_CA_DLY - origCa; cacDly++)
    {
        caDly = cacDly + c2dOffset;                     /// Offset for launching flop
        if(caDly > MAX_CA_DLY)
        {
            caDly = MAX_CA_DLY;
        }

        uint32_t caLine = 0;
        for(caLine = 0; caLine < MAX_CA_LINE; caLine++) /// LPDDR4 CA[5:0], DDR4 CA[9:0]
        {
            HalDram_SetCaDelay(caLine, caDly + origCa);
            HalDram_SetCacDelay(caLine, cacDly + origCa);
        }

        //retVal = test(type, ckLine);
        if(type == cDdrCbtTest)
        {
            retVal = CbtPatternTest(ckBytesLane, cabitMap);
        }
        else
        {
            /// TODO
        }
        if(retVal == 0)
        {
            margin.setup = cacDly - 1;
            break;
        }
    }

    /// Restore CA-CS-CK delay registers
    HalDram_RestoreCkReg(regCk);
    HalDram_RestoreCsReg(regCs0);
    HalDram_RestoreCaReg(regCa);

    /// Step 2. Sweeping CK/CKC delay while CA/CAC = 0 to check hold margin
    uint32_t ckcDly = 0, ckDly = 0;
    for (ckcDly = 0; ckcDly <= MAX_CK_DLY - origCk; ckcDly++)
    {
        ckDly = ckcDly + c2dOffset;                                    //Offset for launching flop
        if(ckDly > MAX_CK_DLY)
        {
            ckDly = MAX_CK_DLY;
        }

        adcDly = origCs + ckcDly;
        adDly = adcDly + c2dOffset;
        if(adcDly > MAX_AD_DLY)
        {
            break;
        }

        /// Sweepnig CK and CS together, while keeping original CA
        HalDram_SetCkcDelay(ckLine, ckcDly + origCk);
        HalDram_SetCkDelay(ckLine, ckDly + origCk);
        HalDram_SetAdcDelay(0, adcDly);
        HalDram_SetAdDelay(0, adDly);

        //retVal = test(type, ckLine);
        if(type == cDdrCbtTest)
        {
            retVal = CbtPatternTest(ckBytesLane, cabitMap);
        }
        else
        {
            /// TODO
        }
        if(retVal == 0)
        {
            margin.hold = ckcDly - 1;
            break;
        }
    }

    if( type == cDdrCbtTest)
    {
        ExitCaTrain();
    }

    /// Restore CA-CS-CK delay registers
    HalDram_RestoreCkReg(regCk);
    HalDram_RestoreCsReg(regCs0);
    HalDram_RestoreCaReg(regCa);

    return margin;
}
#endif //#if _LOADER_NAME_ == LOADER_IceLoader end

//-----------------------------------------------------------------------------
/**
    @brief  Save CA delay configuration register.

    @param[in]  pCa         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCaReg(uint32_t* pCa)
{
    if(pCa == NULL)
    {
        return cEcInvalidParameter;
    }

    pCa[0] = rDfi.dphyCa0DlyCtrl[0].all;
    pCa[1] = rDfi.dphyCa0DlyCtrl[1].all;
    pCa[2] = rDfi.dphyCa0DlyCtrl[2].all;
    pCa[3] = rDfi.dphyCa0DlyCtrl[3].all;
    pCa[4] = rDfi.dphyCa0DlyCtrl[4].all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save CS delay configuration register.

    @param[in]  pCs         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCsReg(uint32_t* pCs)
{
    if(pCs == NULL)
    {
        return cEcInvalidParameter;
    }

    *pCs = rDfi.dphyAd0DlyCtrl.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save clock signal delay configuration register.

    @param[in]  pCk         pointer memory uses to save the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveCkReg(uint32_t* pCk)
{
    if(pCk == NULL)
    {
        return cEcInvalidParameter;
    }

    pCk[0] = rDfi.dphyCk0DlyCtrl[0].all;
    pCk[1] = rDfi.dphyCk0DlyCtrl[1].all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Resotre CA bus signal delay configuration register.

    @param[in]  pCa         pointer memory saved the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCaReg(uint32_t const* pCa)
{
    if(pCa == NULL)
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyCa0DlyCtrl[0].all = pCa[0];
    rDfi.dphyCa0DlyCtrl[1].all = pCa[1];
    rDfi.dphyCa0DlyCtrl[2].all = pCa[2];
    rDfi.dphyCa0DlyCtrl[3].all = pCa[3];
    rDfi.dphyCa0DlyCtrl[4].all = pCa[4];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Resotre CS signal delay configuration register.

    @param[in]  cs          CS delay vlaue

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCsReg(uint32_t cs)
{
    rDfi.dphyAd0DlyCtrl.all = cs;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Resotre clock signal delay configuration register.

    @param[in]  pCk         pointer memory saved the data

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreCkReg(uint32_t const* pCk)
{
    if(pCk == NULL)
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyCk0DlyCtrl[0].all = pCk[0];
    rDfi.dphyCk0DlyCtrl[1].all = pCk[1];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump DDR CA training registers.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
// void HalDram_CaRegdump(Printf_t print)
// {
//     print("DPHY_CK0_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCk0DlyCtrl[0], rDfi.dphyCk0DlyCtrl[0].all);
//     print("DPHY_CK1_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCk0DlyCtrl[1], rDfi.dphyCk0DlyCtrl[1].all);

//     print("DPHY_AD0_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyAd0DlyCtrl, rDfi.dphyAd0DlyCtrl.all);

//     print("DPHY_CA0_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCa0DlyCtrl[0], rDfi.dphyCa0DlyCtrl[0].all);
//     print("DPHY_CA1_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCa0DlyCtrl[1], rDfi.dphyCa0DlyCtrl[1].all);
//     print("DPHY_CA2_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCa0DlyCtrl[2], rDfi.dphyCa0DlyCtrl[2].all);
//     print("DPHY_CA3_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCa0DlyCtrl[3], rDfi.dphyCa0DlyCtrl[3].all);
//     print("DPHY_CA4_DLY_CTRL   @0x%x = 0x%x\n", &rDfi.dphyCa0DlyCtrl[4], rDfi.dphyCa0DlyCtrl[4].all);
// }
