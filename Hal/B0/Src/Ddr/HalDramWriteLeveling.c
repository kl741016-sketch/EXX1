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
* @file HalDramTraining.c
*
* The Dram training APIs source file.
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
#include "RegClockPll.h"
#include "RegUmctl2Mp.h"
#include "HalCpu.h"
#include "HalDram.h"
#include "HalDramWriteLeveling.h"
#include "HalDramCaTraining.h"
#include "MrvlGen.h"
#include "Debug.h"
#include "HwConfig.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define MAX_CK_LINE (4)

#define MAX_BYTES (8)
#define MAX_CK_DLY (0x7F)

#define SETUP_C2D_OFFSET (0)
#define HOLD_C2D_OFFSET (0)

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
static void DfiInitialSequence(void);
static void DfiRegisterDummyWrite(void);
static void DfiDllLockSequence(void);
static void EnterWriteLeveling(DramType_t ddrType);
static void ExitWriteLeveling(DramType_t ddrType);
static void BackupPllRegisters(uint32_t* origPll);
static void RestorePllRegisters(uint32_t const* origPll);
static void SwitchToLowFreq(DramType_t ddrType, uint32_t* origPll);
static void SwitchToHighFreq(DramType_t ddrType, uint32_t* origPll);
static void LevelCkDelay(uint32_t const* pClockByteLanes, uint32_t numClks, uint8_t alignQsClk);
static void LevelDqQsDqcQscDelays(uint32_t dq, uint32_t qs, uint32_t dqc, uint32_t qsc, uint32_t const* dqs_perbyte);
static void RemoveRedundantDelay(uint32_t const* pClockByteLanes, uint32_t numClks);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static uint32_t sMaxBytes = MAX_BYTES;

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
    @brief  DDR write leveling for training DQS-CLOCK.

    @param[in]  pClockByteLanes     data mapping associate with the clock signal
    @param[in]  numClks             number of clocks needs to training
    @param[in]  dqsPerByte          DQS per byte sequence

    @return     Error_t             return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_WriteLeveling(const uint32_t* pClockByteLanes, uint32_t numClks,const uint32_t* dqsPerByte, uint32_t caDelay)
{
    DramType_t ddrType;
    uint32_t byte, i;
    uint32_t mr2Value;
    uint32_t origPll[4];
    uint32_t delay = caDelay;

    if ((pClockByteLanes == NULL) || (numClks > MAX_CK_LINE))
    {
        return cEcInvalidParameter;
    }

    // According to initial setting to get DDR type
    if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0xB)
    {
        ddrType = cDramLpddr4;
    }
    else if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0x3)
    {
        ddrType = cDramDdr4;
    }
    else
    {
        return cEcInvalidParameter;
    }

    if (rUmctl2.ecccfg0.b.ECC_MODE == cDramEccDisable)
    {
        sMaxBytes = MAX_BYTES;
    }
    else
    {
        sMaxBytes = MAX_BYTES + 1;
    }

    //Qs and Qsc setting should be byte0-7 for 2502DDR and LPDDR4x
    for (byte = 0; byte < sMaxBytes - 1; byte++)
    {
        HalDram_SetQsDly(byte, 0);
        HalDram_SetQscDly(byte, 0);
    }

    // For DDR4 set all CA/CK/CS delay to '0'
    if (ddrType == cDramDdr4)
    {
        #if((_BOARD_TYPE_ == PS2)||(_BOARD_TYPE_ == PD2))
        rDfi.dphyCk0DlyCtrl[0].all = 0x0C0C0C0C;       // DPHY_CK0_DLY_CTRL
        #else
        rDfi.dphyCk0DlyCtrl[0].all = 0;
        #endif
        rDfi.dphyCk0DlyCtrl[1].all = 0;       // DPHY_CK1_DLY_CTRL
        rDfi.dphyAd0DlyCtrl.b.AD0_DLY = caDelay;
        rDfi.dphyAd0DlyCtrl.b.AD0C_DLY = caDelay;
        for (i = 0; i < 4; i++)
        {
            // rDfi.dphyCa0DlyCtrl[i].all = 0;   // DPHY_CA0_DLY_CTRL ~ DPHY_CA4_DLY_CTRL
            rDfi.dphyCa0DlyCtrl[i].b.CA_DLY = caDelay;
            rDfi.dphyCa0DlyCtrl[i].b.CAC_DLY = caDelay;
            rDfi.dphyCa0DlyCtrl[i].b.CA_DLY_NCA = caDelay;
            rDfi.dphyCa0DlyCtrl[i].b.CAC_DLY_NCA = caDelay;
        }
        rDfi.dphyCa0DlyCtrl[4].b.CA_DLY = caDelay;
        rDfi.dphyCa0DlyCtrl[4].b.CAC_DLY = caDelay;
        rDfi.dphyCa0DlyCtrl[4].b.CA_DLY_NCA = 0;
        rDfi.dphyCa0DlyCtrl[4].b.CAC_DLY_NCA = 0;
    }

    // Switch DDR clock to lower frequency
    SwitchToLowFreq(ddrType, origPll);

    // Step 2-6. Enter write leveling
    EnterWriteLeveling(ddrType);

    // Step 7. Give CLK extra delay to make sure DQS is earlier.
    // should only for board 2502 when enable ecc tuning
    #if((_BOARD_TYPE_ != PS2)||(_BOARD_TYPE_ != PD2)) 
    if ((ddrType == cDramDdr4) && (sMaxBytes == (MAX_BYTES + 1)))
    {
        LevelCkDelay(pClockByteLanes, numClks, 0);
    }
    else
    {
        LevelCkDelay(pClockByteLanes, numClks, 1);
    }
    #endif
    HalCpu_DelayUsec(250);

    // Step 9. - Level DQS to align the Edge with CLK
    LevelDqQsDqcQscDelays(SETUP_C2D_OFFSET, HOLD_C2D_OFFSET, SETUP_C2D_OFFSET, HOLD_C2D_OFFSET, dqsPerByte);

    ExitWriteLeveling(ddrType);
    // Switching back to previous DDR Clock Frequency
    SwitchToHighFreq(ddrType, origPll);

    EnterWriteLeveling(ddrType);

    // Step 7. Give CLK extra delay to make sure DQS is earlier.
    if (ddrType == cDramLpddr4)
    {
        LevelCkDelay(pClockByteLanes, numClks, 0);
    }
    HalCpu_DelayUsec(250);

    // Step 9. - Level DQS to align the Edge with CLK
    LevelDqQsDqcQscDelays(SETUP_C2D_OFFSET, HOLD_C2D_OFFSET, SETUP_C2D_OFFSET, HOLD_C2D_OFFSET, dqsPerByte);

    // Step 10-12. Exit write leveling
    ExitWriteLeveling(ddrType);

    // Step 13. Redundant Minimum Delay
    #if((_BOARD_TYPE_ != PS2)||(_BOARD_TYPE_ != PD2)) 
    RemoveRedundantDelay(pClockByteLanes, numClks);
    #endif

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save DQS register.

    @param[in]  pDqs        pointer to the memory to save the register

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDqsReg(uint32_t* pDqs)
{
    if (pDqs == NULL)
    {
        return cEcInvalidParameter;
    }

    pDqs[0] = rDfi.dphyQs0DlyCtrl[0].all;
    pDqs[1] = rDfi.dphyQs0DlyCtrl[1].all;
    pDqs[2] = rDfi.dphyQs0DlyCtrl[2].all;
    pDqs[3] = rDfi.dphyQs0DlyCtrl[3].all;
    pDqs[4] = rDfi.dphyQs0DlyCtrl[4].all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore DQS register.

    @param[in]  pDqs        pointer to the memory saved the register

    @return     Error_t     return error code
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDqsReg(uint32_t const* pDqs)
{
    if (pDqs == NULL)
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyQs0DlyCtrl[0].all = pDqs[0];
    rDfi.dphyQs0DlyCtrl[1].all = pDqs[1];
    rDfi.dphyQs0DlyCtrl[2].all = pDqs[2];
    rDfi.dphyQs0DlyCtrl[3].all = pDqs[3];
    rDfi.dphyQs0DlyCtrl[4].all = pDqs[4];

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  DQS register dumping.

    @param[in]  print       Call back of debug output

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_WriteLevelingDump(Printf_t print)
{
    volatile DphyQs0DlyCtrl_t *pDphyQs0DlyCtrl = NULL;

    print("QS0_DLY @0x%08x = 0x%08x\n", &rDfi.dphyQs0DlyCtrl[0], rDfi.dphyQs0DlyCtrl[0].all);
    print("QS1_DLY @0x%08x = 0x%08x\n", &rDfi.dphyQs0DlyCtrl[1], rDfi.dphyQs0DlyCtrl[1].all);
    print("QS2_DLY @0x%08x = 0x%08x\n", &rDfi.dphyQs0DlyCtrl[2], rDfi.dphyQs0DlyCtrl[2].all);
    print("QS3_DLY @0x%08x = 0x%08x\n", &rDfi.dphyQs0DlyCtrl[3], rDfi.dphyQs0DlyCtrl[3].all);
    print("QS4_DLY @0x%08x = 0x%08x\n", &rDfi.dphyQs0DlyCtrl[4], rDfi.dphyQs0DlyCtrl[4].all);
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief   Enter DDR write leveling mode.

    @param[in]  ddrType      DDR type

    @return     void
**/
//-----------------------------------------------------------------------------
static void EnterWriteLeveling(DramType_t ddrType)
{
    uint32_t mr2Value;

    // Step 2. Enable rDdrController write leveling.
    rDdrController.ddrTopTrainingCtrl.b.WRLVL_EN = 1;
    HalCpu_DelayLoop(50);

    if (ddrType == cDramLpddr4)
    {
        // Step 3. MR13_OP[7]=1 (FSP, no freq change), MR13_OP[3]=1 (Fast response (high current) mode)
        HalDram_WriteModeReg(13, 0x08, ddrType);
        // Step 3A. After tCKFSPE > max(7.5ns, 4nCK) switch clock frequency to 2133 MHz
        HalCpu_DelayUsec(250);
        // Step 3B. skip
        // Step 3C. skip
        // Step 3D. skip
        // Step 3E. After tCKFSPX > max(7.5ns, 4nCK), set MR13_OP[3]=0 to let VRCG to normal mode
        HalCpu_DelayUsec(250);
        HalDram_WriteModeReg(13, 0x00, ddrType);
    }

    // Step 4. Set DPHY_WL_CTRL0 [0] to enable Write Leveling
    rDfi.dphyWlCtrl0.b.WL_EN = 0x1;

    // Step 5. Set RFSHCTL3 [0] to disable REFRESH
    rUmctl2.rfshctl3.b.DIS_AUTO_REFRESH = 0x1;

    // Step 6. After tVRGCG_DISABLE < 100ns, set MR2_OP[7]=1 to enable write leveling training mode. Use WL "A"
    HalCpu_DelayUsec(250);
    if (ddrType == cDramLpddr4)
    {
        mr2Value = rUmctl2.init3[0].all & 0xFF;
        HalDram_WriteModeReg(2, (0x80 | mr2Value), ddrType);
    }
    else
    {
        mr2Value = rUmctl2.init3[0].all & 0xFFFF;
        HalDram_WriteModeReg(1, (0x80 | mr2Value), ddrType);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief   Exit DDR write leveling mode.

    @param[in]  ddrType      DDR type

    @return     void
**/
//-----------------------------------------------------------------------------
static void ExitWriteLeveling(DramType_t ddrType)
{
    uint32_t mr2Value;

    // Step 10. Set MR2_OP[7] = 0, Exit Write Leveling Mode
    if (ddrType == cDramLpddr4)
    {
        mr2Value = rUmctl2.init3[0].all & 0xFF;
        HalDram_WriteModeReg(2, mr2Value, ddrType);
    }
    else
    {
        mr2Value = rUmctl2.init3[0].all & 0xFFFF;
        HalDram_WriteModeReg(1, mr2Value, ddrType);
    }

    // Step 11. Enable Auto Rfresh
    rUmctl2.rfshctl3.b.DIS_AUTO_REFRESH = 0x0;

    // Step 12. Disable Write Leveling Mode
    rDfi.dphyWlCtrl0.b.WL_EN = 0x0;
    rDdrController.ddrTopTrainingCtrl.b.WRLVL_EN = 0;  //Enable TDI path
    HalCpu_DelayUsec(250);
}

//-----------------------------------------------------------------------------
/**
    @brief   Switch DDR clock to 800MHz and save the previous PLLA settings.

    @param[in]  ddrType      DDR type
    @param[in]  origPll      Point to the buffer to store PLL register

    @return     void
**/
//-----------------------------------------------------------------------------
static void SwitchToLowFreq(DramType_t ddrType, uint32_t* origPll)
{
    /// Backup PLLA settings
    BackupPllRegisters(origPll);

    if (ddrType == cDramDdr4)
    {
        HalDram_SelfRefresh(cSelfRefreshEnter);
    }

    /// DFI init sequence before frequency change
    DfiInitialSequence();

    /// PLL settings PLLA=1600MHz => DDR = 1600 Mtps = 800 MHz
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;           // PLLA_BYPASS_EN = 1
    rClockAndPll.pllaControl3.b.PLLA_RST = 1;                 // reset TBGA
    rClockAndPll.pllaControl1.b.PLLA_BW_SEL = 1;              // BW_SEL = 1
    #if (_BOARD_TYPE_ == PD1)
    rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL = 2;
    #else
    rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL = 5;   // DIVSEL_SE = 5
    #endif
    rClockAndPll.pllaControl1.b.PLLA_KVCO = 0x0C;             // KVCO  = 0xC
    rClockAndPll.pllaControl1.b.PLLA_FBDIV = 0x28;            // FBDIV = 40 (0x28)
    rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_EN = 0;      // PLLA_FREQ_OFFSET_EN = 0
    rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET = 0;
    rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_VALID = 0;
    rClockAndPll.pllaControl2.b.PLLA_FREQ_OFFSET_MODE_SEL = 0;
    rClockAndPll.pllaControl3.b.PLLA_PI_EN = 0;               // PLLA_PI_EN = 0
    rClockAndPll.pllaControl3.b.PLLA_PI_LOOP_MD = 0;          // PLLA_PI_LOOP_MD = 0
    rClockAndPll.pllaControl4.b.PLLA_SSC_CLK_EN = 0;          // PLLA_SSC_CLK_EN = 0;
    rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
    rClockAndPll.pllaControl3.b.PLLA_RST = 0;
    while (rClockAndPll.pllaControl1.b.PLLA_LOCK == 0);        // check PLLA_LOCK

    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;           // PLLA_BYPASS_EN = 0
    HalCpu_DelayUsec(1);

    DfiRegisterDummyWrite();    /// DFI dummy write
    DfiDllLockSequence();       /// DLL lock sequence

    if (ddrType == cDramDdr4)
    {
        HalDram_SelfRefresh(cSelfRefreshExit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief   Switch to the previous DDR clock settings.

    @param[in]  ddrType      DDR type
    @param[in]  origPll      Point to the buffer to store PLL register

    @return     void
**/
//-----------------------------------------------------------------------------
static void SwitchToHighFreq(DramType_t ddrType, uint32_t* origPll)
{
    if (ddrType == cDramDdr4)
    {
        HalDram_SelfRefresh(cSelfRefreshEnter);
    }

    /// DFI init sequence before frequency change
    DfiInitialSequence();

    // Restore previous PLL Registers
    RestorePllRegisters(origPll);
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 1;           // PLLA_BYPASS_EN = 1
    rClockAndPll.pllaControl3.b.PLLA_RST = 1;                 // reset TBGA

    rClockAndPll.clockSelectionControl.b.DDR_PHY_OSC_CLK_SEL = 1;
    rClockAndPll.pllaControl3.b.PLLA_RST = 0;                 // release TBGA reset
    while (rClockAndPll.pllaControl1.b.PLLA_LOCK == 0);        // check PLLA_LOCK
    rClockAndPll.pllaControl1.b.PLLA_BYPASS_EN = 0;           // PLLA_BYPASS_EN = 0
    HalCpu_DelayUsec(1);

    DfiRegisterDummyWrite();    /// DFI dummy write
    DfiDllLockSequence();       /// DLL lock sequence

    if (ddrType == cDramDdr4)
    {
        HalDram_SelfRefresh(cSelfRefreshExit);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief   Offset CA/CS Delay with largest CK Delta

    @param[in]  clockByteLanes      data mapping associate with the clock signal
    @param[in]  clock               clock number
    @param[in]  preCKLvl            delay before adjust clock
    @param[in]  postCKLvl           delay after adjust clock
    @param[in]  alignQsClk          align qs clk

    @return     void
**/
//-----------------------------------------------------------------------------
static uint32_t LevelCkByteLanes(uint32_t clockByteLanes, uint8_t clock, uint32_t const* preCKLvl, uint32_t* postCKLvl, uint8_t alignQsClk)
{
    uint8_t zeroCount = 0,count,maxCount = 8;
    uint8_t i = 0,byte;
    uint8_t consecutiveValues = 10;
    uint32_t regVal, val[0x7f];
    uint32_t ckDly = 0, ckcDly = 0,ckSet = 0;
    uint32_t prevClockValue = preCKLvl[clock];

    // Step 7B. Set QS Delay to corresponding CK delay value from CA Training
    if (alignQsClk) // v0.2
    {
        for (i = 0; i < sMaxBytes; i++)
        {
            if ((clockByteLanes >> i) & 1)
            {
                HalDram_SetQsDly(i, prevClockValue);
                HalDram_SetQscDly(i, prevClockValue);
            }
        }
    }

    if (clockByteLanes < (1 << (sMaxBytes)))
    {
        ckDly  = preCKLvl[clock];                  // Start at CK Delay from preCKLVL (CK dealay from CBT)
        ckcDly = preCKLvl[clock];

        while (1)
        {
            // Step 7C. Delay the CK0/1/2/3 and generate DQS pulse
            HalDram_SetCkDelay(clock, ckDly);
            HalDram_SetCkcDelay(clock, ckcDly);

            rDfi.dphyPhyUser0.b.WL_DQS_PULSE = 1;   // Generate DQS Pulse on PHY_Configuration
            if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0x3)
            { // DDR4
                HalCpu_DelayUsec(250);
            }

            // Step 7D. Check Byte feedback to be 0
            regVal = rDfi.dphyWlCtrl0.b.WL_DQ_OUT & clockByteLanes;

            count = 0;
            // D_PRINTF("[DRAM] CK delay:%x   ",ckDly);
            for (byte = 0; byte < sMaxBytes; byte++)
            {
                // D_PRINTF("%d",((regVal >> (sMaxBytes - byte - 1)) & 1));
                if (((regVal >> (sMaxBytes - byte - 1)) & 1)) count++;
            }
            // D_PRINTF("\n");
            val[ckcDly] = regVal;
            if(maxCount > count)
            {
                maxCount = count;
                ckSet = ckDly;
            }

            if (!regVal)
            { // Increase count when CLK Zero's Out
                zeroCount += 1;
            }
            else
            {
                zeroCount = 0;
            }

            if ((!regVal) & (zeroCount == consecutiveValues))
            { // Going back to First 0 of the Consecutive 0's
                ckDly = ckDly - (consecutiveValues - 1);
                ckcDly = ckcDly - (consecutiveValues - 1);
                HalDram_SetCkDelay(clock, ckDly);
                HalDram_SetCkcDelay(clock, ckcDly);
                postCKLvl[clock] = HalDram_GetCkcDelay(clock);

                return postCKLvl[clock];
            }
            else
            {
                ckDly++;
                ckcDly++;
                if ((ckDly > MAX_CK_DLY) || (ckcDly > MAX_CK_DLY))
                {
                    // postCKLvl[clock] = MAX_CK_DLY;

                    postCKLvl[clock] = ckSet;
                    HalDram_SetCkDelay(clock, ckSet);
                    HalDram_SetCkcDelay(clock, ckSet);
                    return postCKLvl[clock];
                }
            }
        }
    }

    postCKLvl[clock] = 0;

    return postCKLvl[clock];
}

//-----------------------------------------------------------------------------
/**
    @brief   Offset CA/CS Delay with largest CK Delta

    @param[in]  preCKLvl    delay before adjust clock
    @param[in]  postCKLvl   delay after adjust clock

    @return     void
**/
//-----------------------------------------------------------------------------
static void OffsetCaDelay(uint32_t preCKLvl, uint32_t postCKLvl)
{
    uint32_t i, deltaDelay, caDly, ad0Dly, caLineLoop;

    caLineLoop = 6;
    if (rDfi.dphyDfiCtrl0.b.DDR_TYPE == 0x3)
    {
        /// DDR4
        caLineLoop = 10;
    }

    if (postCKLvl > preCKLvl)
    {
        deltaDelay = postCKLvl - preCKLvl;
        for (i = 0; i < caLineLoop; i++)
        {
            caDly = HalDram_GetCaDelay(i);
            HalDram_SetCaDelay(i, (caDly + deltaDelay));
            HalDram_SetCacDelay(i, (caDly + deltaDelay));
        }

        ad0Dly = rDfi.dphyAd0DlyCtrl.b.AD0_DLY;
        rDfi.dphyAd0DlyCtrl.b.AD0_DLY = ad0Dly + deltaDelay;
        rDfi.dphyAd0DlyCtrl.b.AD0C_DLY = ad0Dly + deltaDelay;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief   Adjust All CK's and CA's to keep CBT relationship.

    @param[in]  preCKLvl    delay before adjust clock
    @param[in]  postCKLvl   delay after adjust clock
    @param[in]  deltaCK     delta of clock delay
    @param[in]  numClks     number of clocks needs to training

    @return     void
**/
//-----------------------------------------------------------------------------
static void LevelCkToCk(const uint32_t* preCKLvl, const uint32_t* postCKLvl, uint32_t* deltaCK, uint8_t numClks)
{
  uint32_t i = 0;
  uint32_t deltaLoc = 0;
  uint32_t largestDelta = 0;
  uint32_t offsetIncrement = 0;
  uint32_t currentClkDelay;

    // Step 8A. Find the Delta for each Pre/Post CK and record largest Delta
    for (i = 0; i < numClks; i++)
    {
        if(postCKLvl[i] >= preCKLvl[i])
        {
            deltaCK[i] = postCKLvl[i] - preCKLvl[i];
        }
        else
        {
            deltaCK[i] = 0;
        }

        if(largestDelta < deltaCK[i])
        {
            largestDelta = deltaCK[i];
            deltaLoc = i;
        }
    }

    // Step 8B. Offset each CK with largest CK Delta if applicable
    for (i = 0; i < numClks; i++)
    {
        if (deltaCK[i] < deltaCK[deltaLoc])
        {
            offsetIncrement = deltaCK[deltaLoc] - deltaCK[i];
            currentClkDelay = HalDram_GetCkcDelay(i);
            HalDram_SetCkDelay(i, (currentClkDelay + offsetIncrement));
            HalDram_SetCkcDelay(i, (currentClkDelay + offsetIncrement));
        }
    }

    // Step 8C. Offset CA/CS Delay with largest CK Delta
    OffsetCaDelay(preCKLvl[deltaLoc], postCKLvl[deltaLoc]);
}

//-----------------------------------------------------------------------------
/**
    @brief  Give CLK extra delay to make sure DQS is earlier.

    @param[in]  pClockByteLanes     data mapping associate with the clock signal
    @param[in]  numClks             number of clocks needs to training
    @param[in]  alignQsClk          align qs clk

    @return     void
**/
//-----------------------------------------------------------------------------
static void LevelCkDelay(uint32_t const* pClockByteLanes, uint32_t numClks, uint8_t alignQsClk)
{
    uint32_t preCKLvl[MAX_CK_LINE] = {0};
    uint32_t postCKLvl[MAX_CK_LINE] = {0};
    uint32_t deltaCK[MAX_CK_LINE];
    uint32_t i;

    //Step 7A. Store CK0/1/2/3 delay value from CA Training
    for (i = 0; i < numClks; i++)
    {
        preCKLvl[i] = HalDram_GetCkcDelay(i);
    }

    //Step 7B. Repeats Steps 7A. - 7D. For all CK0/1/2/3
    for (i = 0; i < numClks; i++)
    {
        if (pClockByteLanes[i])
        {
            LevelCkByteLanes(pClockByteLanes[i], i, preCKLvl, postCKLvl, alignQsClk);
        }
    }

    //Step 8. Adjust All CK's and CA's to keep CBT relationship
    LevelCkToCk(preCKLvl, postCKLvl, deltaCK, numClks);
}

//-----------------------------------------------------------------------------
/**
    @brief  Level DQS to align the edge with CLK.

    @param[in]  dq          DQ start of delay
    @param[in]  qs          QS start of delay
    @param[in]  dqc         DQC start of delay
    @param[in]  qsc         QSC start of delay
    @param[in]  dqsPerByte  dqs per byte sequence

    @return     void
**/
//-----------------------------------------------------------------------------
static void LevelDqQsDqcQscDelays(uint32_t dq, uint32_t qs, uint32_t dqc, uint32_t qsc, uint32_t const* dqsPerByte)
{
    uint32_t regVal;
    uint8_t count = 0, byte_levelled = 0, find_count = 0, flag = 0;
    uint8_t consecutiveValues = 10;

    while (1)
    {
        qs = HalDram_GetQsDly(dqsPerByte[byte_levelled]);
        qsc = HalDram_GetQscDly(dqsPerByte[byte_levelled]);
        // if(qs == 0x7f || qsc == 0x7f)
        // {
        //     HalDram_SetQsDly(dqsPerByte[byte_levelled], 0);
        //     HalDram_SetQscDly(dqsPerByte[byte_levelled], 0);
        // }

        while (1)
        {
            if ((dq > 0x7f) || (qs > 0x7f) || (dqc > 0x7f) || (qsc > 0x7f))
            {
                D_PRINTF("[DRAM] byte:%x , count:%x\n", dqsPerByte[byte_levelled], find_count);
                flag = 1;
                break;
            }

            // Step 9A. - Set QS with Delay Value
            HalDram_SetQsDly(dqsPerByte[byte_levelled], qs);
            HalDram_SetQscDly(dqsPerByte[byte_levelled], qsc);

            regVal = HalDram_DqsPulse(dqsPerByte[byte_levelled]);
            if (regVal)
            {
                count++;
                find_count++;
            }
            else
            {
                count = 0;
            }
            if (count == consecutiveValues)
            {
                break;
            }
            // Step 9D. - Incraese DQS delay step by 1 and repeat Step 9A. through Step 9C.
            qs++;
            qsc++;
        }

        // if((flag) && ((dqsPerByte[byte_levelled] == 3) || (dqsPerByte[byte_levelled] == 6)))
        // {
        //     HalDram_SetQsDly(dqsPerByte[byte_levelled], 0x7f);
        //     HalDram_SetQscDly(dqsPerByte[byte_levelled], 0x7f);
        // }
        // else
        {
            HalDram_SetQsDly(dqsPerByte[byte_levelled], (qs - (consecutiveValues - 1)));
            HalDram_SetQscDly(dqsPerByte[byte_levelled], (qsc - (consecutiveValues - 1)));
        }

        count = 0;
        find_count = 0;
        flag = 0;
        byte_levelled++;
        if (byte_levelled == sMaxBytes)
        {
            break;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief      Backup PLLA setting for switching lower DDR clock

    @param[in]  origPll     DQ start of delay

    @return     void
**/
//-----------------------------------------------------------------------------
static void BackupPllRegisters(uint32_t* origPll)
{
    origPll[0] = rClockAndPll.pllaControl1.all;
    origPll[1] = rClockAndPll.pllaControl2.all;
    origPll[2] = rClockAndPll.pllaControl3.all;
    origPll[3] = rClockAndPll.pllaControl4.all;
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore PLLA setting for switching higher DDR clock

    @param[in]  origPll      DQ start of delay

    @return     void
**/
//-----------------------------------------------------------------------------
static void RestorePllRegisters(uint32_t const* origPll)
{
    rClockAndPll.pllaControl1.all = origPll[0];
    rClockAndPll.pllaControl2.all = origPll[1];
    rClockAndPll.pllaControl3.all = origPll[2];
    rClockAndPll.pllaControl4.all = origPll[3];
}

//-----------------------------------------------------------------------------
/**
    @brief  Dfi init sequence before frequency change

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void DfiInitialSequence(void)
{
    rUmctl2.swctl.b.SW_DONE = 0;
    rDfi.dphyPhyUser0.b.DFI_INIT_ST_RST = 0;           // dfi init st rst = 0
    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);

    rUmctl2.dfimisc.b.DFI_INIT_START = 1;              // DFIMISC: dfi init start
    HalCpu_DelayUsec(1);
    while (rUmctl2.dfistat.b.DFI_INIT_COMPLETE == 0);   // DFISTAT: check if dfi init complete

    HalCpu_DelayUsec(1);
    rUmctl2.swctl.b.SW_DONE = 1;                       // SWCTL
    while (rUmctl2.stat.b.OPERATING_MODE == 0);         // STAT
}

//-----------------------------------------------------------------------------
/**
    @brief  Dfi DLL lock sequence

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void DfiDllLockSequence(void)
{
    rDfi.dphyDllCtrl0.b.DLL_FAST_LOCK = 1;

    rDfi.dphyDllCtrl0.b.DLL_RESET = 1;
    rDfi.dphyDllCtrl0.b.DLL_RESET = 0;
    HalCpu_DelayUsec(20);
    while (rDfi.dphyDllCtrl0.b.DLL_LOCK == 0);

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 1;
    HalCpu_DelayUsec(1);

    rDfi.dphyDllCtrl0.b.DLL_UPDT_EN = 0;
    HalCpu_DelayUsec(1);
}

//-----------------------------------------------------------------------------
/**
    @brief  Dfi register dummy write

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void DfiRegisterDummyWrite(void)
{
    uint8_t i;

    for (i = 0; i < 4; i++)
    {
        rDfi.rsvd74[0] = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Find Minimum clock Dqs delay

    @param[in]  clockByteLanes
    @param[in]  clock
    @param[in]  minimumDelay

    @return     void
**/
//-----------------------------------------------------------------------------
static void FindMinimumClockDqsDelay(uint32_t clockByteLanes, uint32_t clock, uint32_t* minimumDelay)
{
    uint8_t i;

    // CA Line
    if (*minimumDelay > HalDram_GetCkcDelay(clock))
    {
        *minimumDelay = (uint32_t)HalDram_GetCkcDelay(clock);
    }

    for (i = 0; i < sMaxBytes; i++)
    {
        if ((clockByteLanes >> i) & 1)
        {
            if (*minimumDelay > HalDram_GetQscDly(i))
            {
                *minimumDelay = (uint32_t)HalDram_GetQscDly(clock);
            }
        }
    }

    // CS Line
    if (*minimumDelay > rDfi.dphyAd0DlyCtrl.b.AD0_DLY)
    {
        *minimumDelay = rDfi.dphyAd0DlyCtrl.b.AD0_DLY;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Find Minimum address delay

    @param[in]  minimumDelay

    @return     void
**/
//-----------------------------------------------------------------------------
static void FindMinimumAddressDelay(uint32_t* minimumDelay)
{
    uint8_t i;

    for (i = 0; i <= 9; i++)
    {
        if (*minimumDelay > HalDram_GetCaDelay(i))
        {
            *minimumDelay = HalDram_GetCaDelay(i);
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  Reduce Clks/Qs/CA/CSS/ minimum delays

    @param[in]  minimumDelay

    @return     void
**/
//-----------------------------------------------------------------------------
static void ReduceMinimumDelays(uint32_t minimumDelay)
{
    uint8_t i;
    uint32_t tempValue;

    // Reduce Clks
    for (i = 0; i < 4; i++)
    {
        tempValue = (uint32_t)HalDram_GetCkcDelay(i);
        if (tempValue >= minimumDelay)
        {
            HalDram_SetCkDelay(i, (tempValue - minimumDelay));
            HalDram_SetCkcDelay(i, (tempValue - minimumDelay));
        }
    }

    // Reduce QS
    for (i = 0; i < sMaxBytes; i++)
    {
        tempValue = (uint32_t)HalDram_GetQsDly(i);
        if (tempValue >= minimumDelay)
        {
            HalDram_SetQsDly(i, (tempValue - minimumDelay));
            HalDram_SetQscDly(i, (tempValue - minimumDelay));
        }
    }

    // Reduce CA
    for (i = 0; i <= 9; i++)
    {
        tempValue = (uint32_t)HalDram_GetCaDelay(i);
        if (tempValue >= minimumDelay)
        {
            HalDram_SetCaDelay(i, (tempValue - minimumDelay));
            HalDram_SetCacDelay(i, (tempValue - minimumDelay));
        }
    }

    // Reduce CSS
    tempValue = rDfi.dphyAd0DlyCtrl.b.AD0_DLY;
    if (tempValue >= minimumDelay)
    {
        rDfi.dphyAd0DlyCtrl.b.AD0_DLY = tempValue - minimumDelay;
        rDfi.dphyAd0DlyCtrl.b.AD0C_DLY = tempValue - minimumDelay;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief  After DDR write leveling finish remove redundant delay

    @param[in]  pClockByteLanes     data mapping associate with the clock signal
    @param[in]  numClks             number of clocks needs to training

    @return     void
**/
//-----------------------------------------------------------------------------
static void RemoveRedundantDelay(uint32_t const* pClockByteLanes, uint32_t numClks)
{
    uint8_t i;
    uint32_t minimumDelay = 0x7F;

    for (i = 0; i < numClks; i++)
    {
        if (pClockByteLanes[i])
        {
            FindMinimumClockDqsDelay(pClockByteLanes[i], i, &minimumDelay);
        }
    }
    FindMinimumAddressDelay(&minimumDelay);
    ReduceMinimumDelays(minimumDelay);
}

uint32_t HalDram_GetPLLAClkDivSel()
{
    return rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL;
}

uint32_t HalDram_GetPLLAKVCO()
{
    return rClockAndPll.pllaControl1.b.PLLA_KVCO;
}
