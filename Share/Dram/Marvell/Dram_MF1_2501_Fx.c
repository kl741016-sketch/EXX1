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
* @file Dram_MF1_2501_Fx.c
*
* The Dram module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "Dram.h"
#include "HalDram.h"
#include "HalClock.h"
#include "HalDramCaTraining.h"
#include "HalDramWriteLeveling.h"
#include "HalDramDqcSweep.h"
#include "HalDramVrefDllSweep.h"
#include "HalDramVrefDqcSweep.h"
#include "MemoryMapR8.h"
#include "FirmwareConfig.h"
#include "Debug.h"
#include "MemIo.h"
#include "DramTest.h"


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
//--------SOC to DRAM mapping on 1333 MF1_2501_F1 EVB-------
//            chA                     chB
//DRAM  13 12 11 10  9  8       29 28 27 26 25 24
//SOC    8 15 13 12 10  9       24 31 30 25 26 27
//DRAM  45 44 43 42 41 40       61 60 59 58 57 56
//SOC   41 47 44 45 40 42       57 58 56 62 59 60
const uint32_t Evb2501f1DqMapSoc2Dram[2][2][6] =
{
    /// DRAM 0
    {
        { 9, 10, 12, 13, 15,  8},
        {27, 26, 25, 30, 31, 24}
    },

    /// DRAM 1
    {
        {42, 40, 45, 44, 47, 41},
        {60, 59, 62, 56, 58, 57}
    },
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

//----------------------------------------------------------------------------------
/**
    @brief  LPDDRDDR4 Phy Ca training.

    @param[in]  NULL

    @return     NULL
**/
//----------------------------------------------------------------------------------
 Error_t Dram_LPDDR4CaTraining_2501Fx(void)

{
    const uint32_t numClks = 2;
    uint32_t clkLine[2] = {0};
    uint32_t caMap[2][2][6];
    uint32_t caLine;

    /// CK0 - Lower 32, CK1 - Upper 32, CK2 - ECC
    clkLine[0] = 0;
    clkLine[1] = 1;

    /// CA[0:6] <--> DQ[8:13]
    for (caLine = 0; caLine < 6; caLine++)
    {
        caMap[0][0][caLine] = Evb2501f1DqMapSoc2Dram[0][0][caLine];
        caMap[0][1][caLine] = Evb2501f1DqMapSoc2Dram[0][1][caLine];
        caMap[1][0][caLine] = Evb2501f1DqMapSoc2Dram[1][0][caLine] - 32;
        caMap[1][1][caLine] = Evb2501f1DqMapSoc2Dram[1][1][caLine] - 32;
    }

    HalDram_CaRegdump(Debug_Printf);
    Debug_Log(cLogDram, cLogInfo, ("##############  BEGIN CA TRAINING  ##############\n"));
    HalDram_CaTraining(clkLine, caMap, numClks, cDdrCbtTest);
    Debug_Log(cLogDram, cLogInfo, ("##############  END   CA TRAINING  ##############\n"));
    HalDram_CaRegdump(Debug_Printf);

    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief  LPDDR4 Phy write level training.

    @param[in]  NULL

    @return     NULL
**/
//----------------------------------------------------------------------------------
Error_t Dram_WriteLevel_2501Fx(void)
{
    // const uint32_t maxClkNum = 4;
    // uint32_t clockByteLanes[4] = {0};
    // uint32_t dqsPerByte[9] = {0,1,2,3,4,5,6,7,8};   //Bytes 0-7 + ECC Bytlane = 9 Bytes

    // //EVB 2501F1
    // /// CK0 - Lower 32, CK1 - Upper 32, CK2 - ECC

    // /// Each bit represents a byte lane
    // clockByteLanes[0] = BIT(3) | BIT(2) | BIT(1) | BIT(0);
    // clockByteLanes[1] = BIT(7) | BIT(6) | BIT(5) | BIT(4);
    // clockByteLanes[2] = BIT(8);

    // /// Write leveling
    // Debug_Log(cLogDram, cLogInfo, ("############## BEGIN WRITE LEVELING #############\n"));
    // HalDram_WriteLeveling(clockByteLanes, maxClkNum, dqsPerByte, 0x50);
    // Debug_Log(cLogDram, cLogInfo, ("############## END   WRITE LEVELING #############\n"));

    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

