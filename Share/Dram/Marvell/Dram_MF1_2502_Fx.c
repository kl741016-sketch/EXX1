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
* @file Dram_MF1_2502_Fx.c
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
    @brief  DDR4 Phy write level training.

    @param[in]  NULL

    @return     NULL
**/
//----------------------------------------------------------------------------------
Error_t Dram_WriteLevel_2502Fx(PcbType_t pcbType)
{
    // const uint32_t maxClkNum = 4;
    // uint32_t clockByteLanes[4] = {0};
    // uint32_t dqsPerByte[9] = {0,1,2,3,4,5,6,7,8};   //Bytes 0-7 + ECC Bytlane = 9 Bytes
    // clockByteLanes[0] = BIT(7) | BIT(6) | BIT(5) | BIT(4) | BIT(3) | BIT(2) | BIT(1) | BIT(0);
    // // 2502F1 EVB workaround
    // if (pcbType == cPcb2502F1)
    // {
    //     dqsPerByte[2] = 3;
    //     dqsPerByte[3] = 2;
    // }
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

