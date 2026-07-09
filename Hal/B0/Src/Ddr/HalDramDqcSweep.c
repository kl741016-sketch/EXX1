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
#include "HalDramDqcSweep.h"
#include "HalDramTrainTest.h"
#include "Debug.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
#define MAX_CK_LINE (4)

#define MAX_BYTES (8)
#define MAX_DQC_DLY (0x7F)

#define DDR_TEST_ADDR (0x21000000)
#define DDR_TEST_SIZE (0x2000)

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
    @brief  Sweep DQC register to get a optimum DQC delay.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
uint16_t HalDram_DqcSweep(void)
{
    uint16_t error_byte = 0;
    uint32_t origDqc[4], origDm;
    uint32_t byte, dqc;
    uint32_t testErr, flag = 0, start = 0, end = 0;
    uint32_t mid[MAX_BYTES];

    /// Sweep all bytes.

    for (byte = 0; byte < MAX_BYTES; byte++)
    {
        /// Save DQ/QS.
        HalDram_SaveDqcDmReg(byte, origDqc, &origDm);

        flag = 0;
        start = 0;
        end = 0;
        D_PRINTF("byte:%d [", byte);

        for (dqc = 0x0; dqc <= MAX_DQC_DLY; dqc++)
        {
            HalDram_SetDq(byte, dqc);
            HalDram_SetDqc(byte, dqc);

            HalDram_TrainTestByte64(byte, (uint64_t*) DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestWrite);
            testErr = HalDram_TrainTestByte64(byte, (uint64_t*) DDR_TEST_ADDR, DDR_TEST_SIZE, cDramTrainTestRead);
            if (testErr == 0)
            {
                D_PRINTF(" ");
                if (flag == 0)
                {
                    flag = 1;
                    start = dqc;
                }
                end = dqc;
            }
            else
            {
                D_PRINTF("X");
            }
            
        }
        D_PRINTF("]\n");

        if (flag != 1) 
        {
            error_byte |= (1  << byte);
        }

        /// Calculate the mid value of window.
        mid[byte] = (start + end) / 2;

        /// Restore DQ/QS.
        HalDram_RestoreDqcDmReg(byte, origDqc, origDm);
    }

    /// Setup the new DQ delay.
    for (byte = 0; byte < MAX_BYTES; byte++)
    {
        HalDram_SetDq(byte, mid[byte]);
        HalDram_SetDqc(byte, mid[byte]);
    }

    return error_byte;
}

//-----------------------------------------------------------------------------
/**
    @brief  Save DQ and DM register for a specific byte lane.

    @param[in]  byte        byte lane of selected the DQ bus
    @param[in]  dq          pointer of the memory stored DQ register data
    @param[in]  dm          pointer of the memory stored DM regsiter data

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t HalDram_SaveDqcDmReg(uint32_t byte, uint32_t* dq, uint32_t* dm)
{
    if ((byte > MAX_BYTES) || (dq == NULL) || (dm == NULL))
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

    dq[0] = rDfi.dphyDqnWdq0Dly[0].all;   // bit0-1 delay
    dq[1] = rDfi.dphyDqnWdq0Dly[1].all;   // bit2-3 delay
    dq[2] = rDfi.dphyDqnWdq0Dly[2].all;   // bit4-5 delay
    dq[3] = rDfi.dphyDqnWdq0Dly[3].all;   // bit6-7 delay

    *dm = rDfi.dphyDqnWdmDly.all;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Restore DQ and DM register for a specific byte lane.

    @param[in]  byte        byte lane of selected the DQ bus
    @param[in]  dq          pointer of the memory stored DQ register
    @param[in]  dm          DM regsiter data

    @return     void
**/
//-----------------------------------------------------------------------------
Error_t HalDram_RestoreDqcDmReg(uint32_t byte, uint32_t const* dq, uint32_t dm)
{
    if ((byte > MAX_BYTES) || (dq == NULL))
    {
        return cEcInvalidParameter;
    }

    rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

    rDfi.dphyDqnWdq0Dly[0].all = dq[0];   // bit0-1 delay
    rDfi.dphyDqnWdq0Dly[1].all = dq[1];   // bit2-3 delay
    rDfi.dphyDqnWdq0Dly[2].all = dq[2];   // bit4-5 delay
    rDfi.dphyDqnWdq0Dly[3].all = dq[3];   // bit6-7 delay

    rDfi.dphyDqnWdmDly.all = dm;

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief  Dump DQ and DM register.

    @param[in]  print       Call back function of debug log

    @return     void
**/
//-----------------------------------------------------------------------------
void HalDram_DqcDump(Printf_t print)
{
    uint32_t byte;

    for (byte = 0; byte < (MAX_BYTES + 1); byte++)
    {
        rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;

        print("----------------# Byte - %d #----------------\n", byte);
        print("DQN_WDQ0 @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[0], rDfi.dphyDqnWdq0Dly[0].all);
        print("DQN_WDQ2 @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[1], rDfi.dphyDqnWdq0Dly[1].all);
        print("DQN_WDQ4 @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[2], rDfi.dphyDqnWdq0Dly[2].all);
        print("DQN_WDQ6 @0x%x = 0x%x\n", &rDfi.dphyDqnWdq0Dly[3], rDfi.dphyDqnWdq0Dly[3].all);
        print("DQN_WDM @0x%x = 0x%x\n", &rDfi.dphyDqnWdmDly, rDfi.dphyDqnWdmDly.all);
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/

