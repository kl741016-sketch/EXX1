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
* @file Dram_MF1_2504_2503_Fx.c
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
#include "HalDramCaTraining.h"
#include "HalDramWriteLeveling.h"
#include "MemoryMapR8.h"
#include "FirmwareConfig.h"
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
//--------SOC to DRAM mapping on 1333 MF1_2504_F1 E1S-------
//            chA                     chB
//DRAM  13 12 11 10  9  8       29 28 27 26 25 24
//SOC   14 13 11 10  9  8       24 25 29 30 27 26
//DRAM  45 44 43 42 41 40       61 60 59 58 57 56
//SOC   44 45 41 47 46 40       56 57 59 61 58 63
const uint32_t E1s2504f1DqMapSoc2Dram[2][2][6] =
{
    /// DRAM 0
    {
        { 8,  9, 10, 11, 13, 14},
        {26, 27, 30, 29, 25, 24}
    },

    /// DRAM 1
    {
        {40, 46, 47, 41, 45, 44},
        {63, 58, 61, 59, 57, 56}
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
Error_t Dram_LPDDR4CaTraining_2503Fx_2504Fx(void)
{
    const uint32_t numClks = 2;
    uint32_t clkLine[2] = {0};
    uint32_t caMap[2][2][6];
    uint32_t caLine;

    /// CK3 - Lower 32, CK1 - Upper 32, CK2 - ECC
    clkLine[0] = 3;
    clkLine[1] = 1;

    /// CA[0:6] <--> DQ[8:13]
    for (caLine = 0; caLine < 6; caLine++)
    {
        caMap[0][0][caLine] = E1s2504f1DqMapSoc2Dram[0][0][caLine];
        caMap[0][1][caLine] = E1s2504f1DqMapSoc2Dram[0][1][caLine];
        caMap[1][0][caLine] = E1s2504f1DqMapSoc2Dram[1][0][caLine] - 32;
        caMap[1][1][caLine] = E1s2504f1DqMapSoc2Dram[1][1][caLine] - 32;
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
    @brief  LPDDRDDR4 Phy write level training.

    @param[in]  NULL

    @return     NULL
**/
//----------------------------------------------------------------------------------
Error_t Dram_WriteLevel_2503Fx_2504Fx(void)
{
    // const uint32_t maxClkNum = 4;
    // uint32_t clockByteLanes[4] = {0};
    // uint32_t dqsPerByte[9] = {0,1,2,3,4,5,6,7,8};   //Bytes 0-7 + ECC Bytlane = 9 Bytes

    // //EVB 2501F1
    // /// CK0 - Lower 32, CK1 - Upper 32, CK2 - ECC

    // /// Each bit represents a byte lane
    // clockByteLanes[1] = BIT(7) | BIT(6) | BIT(5) | BIT(4);
    // clockByteLanes[2] = BIT(8);
    // clockByteLanes[3] = BIT(3) | BIT(2) | BIT(1) | BIT(0);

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

