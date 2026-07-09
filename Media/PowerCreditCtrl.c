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
 * @file PowerCreditCtrl.h
 *
 * The Power Credit Control APIs source file.
 *
 ***********************************************************************************/

/***********************************************************************************
 *                                                                                  *
 * Dependencies                                                                     *
 *                                                                                  *
 ***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_ITCM
#include "SysTypes.h"
#include "HalDsm.h"
#include "HalNfid.h"
#include "PowerCreditCtrl.h"
#include "Debug.h"
#include "MediaTest.h"

/***********************************************************************************
 *                                                                                  *
 * Private Macros Definitions                                                       *
 *                                                                                  *
 ***********************************************************************************/

#if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
DRAM_CODE static void FctPcc_DumpPowerCredit(void);

DRAM_CODE static bool gPowerCreditEnabled = false;

DRAM_CODE static void setCredits(FctPowerCreditParam_t *pPccConfig)
{
    Error_t error = cEcNoError;
    uint32_t ch, setNum, pcrNum, time;
    uint16_t pcrVal = pPccConfig->field.param4;

    // Power credit global configuration
    HalDsm_SetMaxGlobalPowerCredit(pPccConfig->field.param1);

    if (pcrVal != PCC_CREDIT_DISABLE_PCR)
    {
        gPowerCreditEnabled = true;
    }
    else
    {
        gPowerCreditEnabled = false;
    }

    // Power credit channel configuration
    for (ch = 0; ch < PCC_MAX_DSM_CHN_NUM; ch++)
    {
        error = HalDsm_SetMaxPowerCreditPerChannel(ch, pPccConfig->field.param2);
        ASSERT(error == cEcNoError);
    }

    // Power credit isolate set configuration
    for (setNum = 0; setNum < PCC_MAX_ISOLATLION_SET_NUM; setNum++)
    {
        error = HalDsm_SetMaxPowerCreditPerIsolation(setNum, pPccConfig->field.param3);
        ASSERT(error == cEcNoError);
    }

    // Power credit configuration
    error = HalDsm_ConfigurePowerCredit(0, (uint16_t)PCC_CREDIT_GRANULARITY);   // read
    error |= HalDsm_ConfigurePowerCredit(1, (uint16_t)pPccConfig->field.param4); // write
    error |= HalDsm_ConfigurePowerCredit(2, (uint16_t)pPccConfig->field.param5); // erase
    ASSERT(error == cEcNoError);
    for (pcrNum = 3; pcrNum < PCC_POWER_CREDIT_REG_NUM; pcrNum++)
    {
        error = HalDsm_ConfigurePowerCredit(pcrNum, (uint16_t)pcrVal);
        ASSERT(error == cEcNoError);
    }
    for (ch = 0; ch < PCC_MAX_DSM_CHN_NUM; ch++)
    {
        HalNfid_ConfigurePowerCreditWaitTime(ch, 0x8, 0x2EE);
        time = HalNfid_GetConfigurePowerCreditWaitTime(ch);
        Debug_Log(cLogMedia, cLogInfo, ("Set wait time Ch_%1x RWT.RLMT|%1x.%3x\n", ch, (time & 0xF), (time >> 4)));
    }
}

DRAM_CODE void FctPcc_Configure(FctPowerCreditParam_t *pPccConfig)
{
    uint32_t globalCredit, ch, time;

    if (NULL == pPccConfig)
    {
        return;
    }
    switch (pPccConfig->field.funcId)
    {
    case cPccUseDefaultLevel:   // Perf Level
        // globalCredit = NAND_CHANNELS * NAND_CES * NAND_LUNS * PCC_CREDIT_WRITE_OP; // Suggestion from HALFW-3398 // ??
        // pPccConfig->field.param1 = globalCredit / PCC_CREDIT_HIGH_PERF * pPccConfig->field.param1 + globalCredit;// ??
        pPccConfig->field.param1 = PCC_DEFAULT_GLOBAL_MAX_CREDIT;
        pPccConfig->field.param2 = PCC_DEFAULT_CHANNEL_POWER_CREDIT;
        pPccConfig->field.param3 = PCC_DEFAULT_GLOBAL_MAX_CREDIT * 2; // PCC_DEFAULT_ISOLATION_POWER_CREDIT; // Make sure iso set not be bounded
        pPccConfig->field.param4 = PCC_CREDIT_WRITE_OP;
        pPccConfig->field.param5 = PCC_CREDIT_ERASE_OP;
        setCredits(pPccConfig);
        Debug_Log(cLogMedia, cLogInfo, ("Set All Power Credit Perf Level\n"));
        Debug_Log(cLogMedia, cLogInfo, ("Glo: %x, Ch: %x, Iso: %x, Reg: W[%x], E[%x]\n", pPccConfig->field.param1, pPccConfig->field.param2, pPccConfig->field.param3, pPccConfig->field.param4, pPccConfig->field.param5));
        break;
    case cPccSetGloCredit:
        HalDsm_SetMaxGlobalPowerCredit(pPccConfig->field.param1);
        Debug_Log(cLogMedia, cLogInfo, ("Set Max Global Power Credit: %x\n", HalDsm_GetMaxGlobalPowerCredit()));
        break;
    case cPccSetChCredit:   // Set Channel max credit
        HalDsm_SetMaxPowerCreditPerChannel(pPccConfig->field.param1, pPccConfig->field.param2);
        Debug_Log(cLogMedia, cLogInfo, ("Set Max Ch_%1x Power Credit: %x\n", pPccConfig->field.param1, HalDsm_GetMaxChannelPowerCredit(pPccConfig->field.param1)));
        break;
    case cPccSetIsoCredit:  // Set isolate max credit
        HalDsm_SetMaxPowerCreditPerIsolation(pPccConfig->field.param1, pPccConfig->field.param2);
        Debug_Log(cLogMedia, cLogInfo, ("Set Max Iso_%2x Power Credit: %x\n", pPccConfig->field.param1, HalDsm_GetMaxIsolationPowerCredit(pPccConfig->field.param1)));
        break;
    case cPccSetPcr:        // Set power credit config register
        HalDsm_ConfigurePowerCredit(pPccConfig->field.param1, (uint16_t)pPccConfig->field.param2);
        Debug_Log(cLogMedia, cLogInfo, ("Set Max PCR_%1x Power Credit: %x\n", pPccConfig->field.param1, HalDsm_GetConfigurePowerCredit(pPccConfig->field.param1)));
        break;
    case cPccSetLjpAccTime: // Set re-submit wait time, re-submit limit time
        for (ch = 0; ch < PCC_MAX_DSM_CHN_NUM; ch++)
        {
            HalNfid_ConfigurePowerCreditWaitTime(ch, pPccConfig->field.param1, pPccConfig->field.param2);
            time = HalNfid_GetConfigurePowerCreditWaitTime(ch);
            Debug_Log(cLogMedia, cLogInfo, ("Set wait time Ch_%1x RWT.RLMT|%1x.%3x\n", ch, (time & 0xF), (time >> 4)));
        }
        break;
    case cPccDumpPowerCredit:
        FctPcc_DumpPowerCredit();
        break;
    default:
        pPccConfig->field.funcId = cPccMaxFunId; // Invalid setting parameter
        break;
    }

    if (pPccConfig->field.funcId == cPccMaxFunId)
    {
        Debug_Log(cLogMedia, cLogInfo, ("The Pcc Parameters invalid"));
        return;
    }
    // else
    // {
    //     Debug_Log(cLogMedia, cLogInfo, ("FId: %x, p1: %x, p2: %x, p3: %x, p4: %x, p5: %x\n", pPccConfig->field.funcId, pPccConfig->field.param1, pPccConfig->field.param2, pPccConfig->field.param3, pPccConfig->field.param4, pPccConfig->field.param5));
    // }
}

DRAM_CODE static void FctPcc_DumpPowerCredit(void)
{
    uint32_t ch, setNum, pcrNum, time;

    Debug_Log(cLogMedia, cLogInfo, ("Dump Power Credit Info.\n"));
    Debug_Log(cLogMedia, cLogInfo, ("Global Max.Cur|%x.%x\n", HalDsm_GetMaxGlobalPowerCredit(), HalDsm_GetPowerCreditGlobalValue()));

    for (ch = 0; ch < PCC_MAX_DSM_CHN_NUM; ch++)
    {
        Debug_Log(cLogMedia, cLogInfo, ("CH_%1x   Max.Cur|%x.%x\n", ch, HalDsm_GetMaxChannelPowerCredit(ch), HalDsm_GetPowerCreditChannelValue(ch)));
    }
    for (setNum = 0; setNum < PCC_MAX_ISOLATLION_SET_NUM; setNum++)
    {
        Debug_Log(cLogMedia, cLogInfo, ("ISO_%2x Max.Cur|%x.%x\n", setNum, HalDsm_GetMaxIsolationPowerCredit(setNum), HalDsm_GetPowerCreditIsolationSetValue(setNum)));
    }
    for (pcrNum = 0; pcrNum < PCC_POWER_CREDIT_REG_NUM; pcrNum++)
    {
        Debug_Log(cLogMedia, cLogInfo, ("PCR_%1x  Val|%x\n", pcrNum, HalDsm_GetConfigurePowerCredit(pcrNum)));
    }
    for (ch = 0; ch < PCC_MAX_DSM_CHN_NUM; ch++)
    {
        time = HalNfid_GetConfigurePowerCreditWaitTime(ch);
        Debug_Log(cLogMedia, cLogInfo, ("Wait time Ch_%1x RWT.RLMT|%1x.%3x\n", ch, (time & 0xF), (time >> 4)));
    }
}

#else

DRAM_CODE void FctPcc_Configure(FctPowerCreditParam_t *pPccConfig)
{
    Debug_Log(cLogMedia, cLogInfo, ("Msg:No Power Credit Control API is handled by this core!\n"));
}
#endif
