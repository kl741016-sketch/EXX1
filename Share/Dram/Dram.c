// =================================================================================
//
//? Copyright (C) 2019 Marvell International Ltd.
//? All rights reserved.
//
//? This? file contains information that is confidential and proprietary to Marvell
//? International Ltd.? Commercial? use of this code is subject to licensing terms
//? and? is permitted only on semiconductor devices manufactured by or on behalf of
//? Marvell International Ltd or its affiliates.? Distribution? subject to written
//? consent from Marvell International Ltd.
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file Dram.c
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
#include "RegClockPll.h"
#include "HalDramCaTraining.h"
#include "HalDramWriteLeveling.h"
#include "DramEccTraining.h"
#include "HalDramDqcSweep.h"
#include "HalDramVrefDllSweep.h"
#include "HalDramVrefDqcSweep.h"
#include "MemoryMapR8.h"
#include "FirmwareConfig.h"
#include "Debug.h"
#include "MemIo.h"
#include "DramTest.h"
#include "SerialFlash.h"
#include "BuildCommon.h"
#include "HwConfig.h"
#include "HalXorQueue.h"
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
#define DRAM_TEST_SIZE (8 * KBYTE)
#define DRAM_LARGE_TEST_SIZE (3 * GBYTE)

#if (_GENERATION_ == GENERATION_VAIL_B0)
    #if (_BOARD_TYPE_ == PS1)
        #define DRAM_CA_INIT_VALUE (0x1B)
    #else
        #define DRAM_CA_INIT_VALUE (0)
    #endif
#endif

#define DRAM_CA_ADJUSTED_VALUE (5)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
static DdrTrainResult_t sTrainResult;

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void Dram_SetupInfor(DramParamTable_t const* pData, uint32_t size);
static void Dram_SetupStatus(uint32_t status);
Error_t Dram_WriteLevelingTrainingTest(uint32_t caDelay);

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
//----------------------------------------------------------------------------------
/**
    @brief  One-time initialization of Dram

    @param[in]  pData       Dram initialization parameters

    @return     Error_t     cEcNoError: Dram init successful
                            cEcInvalidParameter: Input parameter is NULL
                            cEcHalDramInitFail:Dram init failure
**/
//----------------------------------------------------------------------------------
Error_t Dram_OneTimeInit(DramParamTable_t *pData, UartCtrlHandle uartHandle)
{
    Error_t error = cEcNoError;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    uint32_t ddrSizeTbl[] = {DRAM_32GB_TO_MB_SIZE, DRAM_16GB_TO_MB_SIZE, DRAM_8GB_TO_MB_SIZE, DRAM_4GB_TO_MB_SIZE};
    uint32_t rowAddressBitTbl[] = {0x00000F08, 0x00000F08, 0x00000F0F, 0x00000F0F, 0x00000F08}; //{32GB, 16GB, 8GB, 4GB, 32GB}
    uint32_t rankTbl[] = {0x43040410, 0x41040410, 0x41040410, 0x41040410, 0x43040410}; //{2, 1, 1, 1, 2}

    uint32_t NorAddr = SFH_ADDR(DRAMINFO);
    uint32_t index = (sizeof(ddrSizeTbl) / 4);
    uint8_t vregVal = 0, vregSel, vregSel1, vregSel2;

    if (pData == NULL)
    {
        return cEcInvalidParameter;
    }

    error = HalSflash_Read(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);
    // Debug_Log(cLogDram, cLogInfo, ("Down DDR Parameter: HalSflash_Read error=%X\n", error));

    error = HalDram_VerifyParam((uint32_t*) pData);
    if (error == cEcError)
    {
        Debug_Log(cLogDram, cLogInfo, ("DDR parameters binary checksum error!!!"));
        return cEcHalDramInitFail;
    }

    /// DDR parameters initializing handling
    if ((sTrainResult.ddrSizeTag == DRAM_INIT_SIZE_FAIL) || (sTrainResult.ddrSizeTag == DRAM_INIT_SIZE_GOOD))
    {
        for (index = 0; index < (sizeof(ddrSizeTbl) / 4); index++)
            if (ddrSizeTbl[index] == sTrainResult.trainDdrSize) break;
    }

    Debug_Log(cLogDram, cLogInfo, ("dram size index:%d\n", index));
    error = HalDram_ConfigurePhyAndCtrl(pData, rowAddressBitTbl[index], rankTbl[index]);

    // Set DLL Vreg for SVC
    if(pFwCfg->svcRtnSts.svcIdx == 1)        //SS
        vregVal = 6;
    else if (pFwCfg->svcRtnSts.svcIdx == 2)  //TT
        vregVal = 4;
    else if  (pFwCfg->svcRtnSts.svcIdx == 3) //FF
        vregVal = 2;

    if(vregVal != 0)
    {
        HalDram_SetDllVregSel(vregVal);
        HalDram_GetDllVregSel(&vregSel, &vregSel1, &vregSel2);
        if((vregVal == vregSel) && (vregVal == vregSel1) && (vregVal == vregSel2))
            Debug_Log(cLogCommon, cLogInfo, ("Set DLL_VREG_SEL to %d|%x\n", vregSel, MemReadU32(0x101280C8)));
    }

    if (error != cEcNoError)
    {
        Debug_Log(cLogDram, cLogInfo, ("DDR initialization failed\n"));
        return cEcHalDramInitFail;
    }

    // sTrainResult.ddrTag = 0; //this code use for purge NOR DDRtag purpose , please do not open this code if you don't want to re-train DRAM

    // #if (CHK_FW_TYPE(FW_MAF))
    if (sTrainResult.ddrTag != DRAM_INIT_INDICATOR_GOOD)
    {
        #if (DRAM_CA_TRAINING == TRUE)
            #if ((_BOARD_TYPE_ == PS1))
                sTrainResult.caStatus = cDDRTrainingCaNoneDo;
            #else
                sTrainResult.caStatus = cDDRTrainingCaDone;
            #endif
        #else
            sTrainResult.caStatus = cDDRTrainingCaDone;
        #endif

        sTrainResult.ddrSizeTag = 0;
        sTrainResult.trainDdrSize = ddrSizeTbl[0];
        sTrainResult.vendor = pData->hdr.vendor;

        #if (CHK_FW_TYPE(FW_NORMAL))
        if (uartHandle != NULL)
        {
            uartHandle(ENABLE);
        }
        #endif
        if (Dram_CommonTraining(cDDRTrainingWriteLeveling, TRUE) != cEcNoError)
            return cEcHalDramInitFail;

        Debug_Log(cLogDram, cLogInfo, ("DRAM Training successfully!\n"));
    }
    else
    // #endif
    {
        // Debug_Log(cLogDram, cLogInfo, ("Wake up Dram parameter\n"));
        if (Dram_RestoreTrainResult(&sTrainResult) != cEcNoError)
        {
            return cEcHalDramInitFail;
        }
        #if (DRAM_CA_TRAINING == TRUE)
        if (sTrainResult.caStatus != cDDRTrainingCaDone)
        {
            #if (CHK_FW_TYPE(FW_NORMAL))
            if (uartHandle != NULL)
            {
                uartHandle(ENABLE);
            }
            #endif
            sTrainResult.vendor = pData->hdr.vendor;
            if (Dram_CommonTraining(cDDRTrainingCaSetting, FALSE) != cEcNoError) return cEcHalDramInitFail;
        }
        #endif
    }

    // sTrainResult.ddrSizeTag = 0;
    // #if (CHK_FW_TYPE(FW_MAF))
    if (sTrainResult.ddrSizeTag != DRAM_INIT_SIZE_GOOD)
    // #endif
    {
        Debug_Log(cLogDram, cLogInfo, ("Dram size checking....\n"));
        if (Dram_DynamicGetSize(sTrainResult.trainDdrSize) == cEcNoError)
        {
            sTrainResult.ddrSizeTag = DRAM_INIT_SIZE_GOOD;
            Dram_SaveTrainResult(&sTrainResult, DRAM_INIT_INDICATOR_GOOD);
            Debug_Log(cLogDram, cLogInfo, ("Dram Get Size = %d pass\n", sTrainResult.trainDdrSize));
        }
        else
        {
            sTrainResult.ddrSizeTag = DRAM_INIT_SIZE_FAIL;
            Debug_Log(cLogDram, cLogInfo, ("Dram Get Size = %d failed\n", sTrainResult.trainDdrSize));
            sTrainResult.trainDdrSize /= 2;
            Dram_SaveTrainResult(&sTrainResult, DRAM_INIT_INDICATOR_GOOD);
            Debug_Log(cLogDram, cLogInfo, ("Dram check Size = %d next boot\n", sTrainResult.trainDdrSize));
            error = cEcHalDramInitFail;
        }
    }

    /// Setup the DDR information variable
    Dram_SetupInfor(pData, sTrainResult.trainDdrSize);

    /// DDR basic read and write test
    if (Dram_BasicTest() != cEcNoError)
    {
        return cEcHalDramInitFail;
    }

    #if (HW_DRAM_ECC_ENABLE == ENABLE)
        #if (CHK_FW_TYPE(FW_MAF))
            Debug_Log(cLogDram, cLogInfo, ("Detected MFG FW , disable dram ecc\n"));
            HalDram_EnableEcc(cDramEccDisable, false, false);
        #else
            if (sTrainResult.eccTag == DRAM_ECC_INIT_INDICATOR_GOOD)
            {
                __asm volatile("cpsid a");
                HalDram_EnableEcc(cDramEccEnableSecDec, TRUE, TRUE);
                HalDram_EnableEccScrub(true);
                // #if (_NAND_MODEL_ == NAND_TSB_BICS5_ETLC_512G)
                #if 0
                Debug_Log(cLogDram, cLogInfo, ("Dram ECC prefill start...\n"));

                if (cEcNoError != Dram_EccZeroFill(DRAM_PHYSICAL_ADDRESS, Dram_GetSize() + DRAM_PHYSICAL_ADDRESS, 0, 65536))
                {
                    Debug_Log(cLogDram, cLogInfo, ("Dram ECC prefill failed!\n"));
                }
                else
                {
                    Debug_Log(cLogDram, cLogInfo, ("Dram ECC prefill end\n"));
                }
                #endif
            }
        #endif
    #endif

    Dram_SetupStatus(DRAM_INIT_INDICATOR_GOOD);

    if (sTrainResult.caStatus != cDDRTrainingCaDoing)
    {
        Debug_Log(cLogDram, cLogInfo, ("DDR initialization done\n"));
        // Debug_Log(cLogDram, cLogInfo, ("DDR informations: \n"));
        Debug_Log(cLogDram, cLogInfo, ("Type:%s\n",pData->hdr.type));
        Debug_Log(cLogDram, cLogInfo, ("Name:%s\n",pData->hdr.name));
        Debug_Log(cLogDram, cLogInfo, ("Vendor:%s\n",pData->hdr.vender));
        if (sTrainResult.ddrSizeTag == DRAM_INIT_SIZE_GOOD) Debug_Log(cLogDram, cLogInfo, ("Sz:%dMB\n",sTrainResult.trainDdrSize));
        // else Debug_Log(cLogDram, cLogInfo, ("Sz:8192 MB (Default)\n"));
        Debug_Log(cLogDram, cLogInfo, ("Freq:%dMHz\n",pData->hdr.freq));
    }

    HalDram_SetRefreshRate(cDramRefreshFixed_2x);

    return error;
}

Error_t Dram_WriteLevelingTrainingTest(uint32_t caDelay)
{
    Error_t error = cEcNoError;
    uint32_t maxClkNum = 1;
    uint32_t clockByteLanes[4] = {0};
    // uint32_t dqsPerByte[9] = {7,5,1,2,0,4,3,6,8};   //Bytes 0-7 + ECC Bytlane = 9 Bytes
    // uint32_t dqsPerByte[9] = {8,7,5,1,2,0,4,3,6};   //Bytes 0-7 + ECC Bytlane = 9 Bytes
    uint32_t dqsPerByte[9] = {0, 1, 2, 3, 4, 5, 6, 7, 8};   //Bytes 0-7 + ECC Bytlane = 9 Bytes
    #if (_DRAM_SIZE_ == DRAM_32GB_TO_MB_SIZE)
    maxClkNum = 2;
    clockByteLanes[0] = BIT(6) | BIT(3) | BIT(4) | BIT(0);
    clockByteLanes[1] = BIT(7) | BIT(5) | BIT(1) | BIT(2);
    #else
    maxClkNum = 1;
    clockByteLanes[0] = BIT(7) | BIT(6) | BIT(5) | BIT(4) | BIT(3) | BIT(2) | BIT(1) | BIT(0);
    #endif

    #if (HW_DRAM_ECC_ENABLE == ENABLE)
    {
        Debug_Log(cLogDram, cLogInfo, ("Detected ECC Enable , start training\n"));
        clockByteLanes[0] |= BIT(8);
        //enable ecc but disable interrupts
        HalDram_EnableEcc(cDramEccEnableSecDec, false, false);
        HalDram_EnableEccScrub(true);
    }
    #endif

    HalDram_WriteLeveling(clockByteLanes, maxClkNum, dqsPerByte, caDelay);

    #if (HW_DRAM_ECC_ENABLE == ENABLE)
    {
        HalDram_EnableEcc(cDramEccDisable, false, false);
    }
    #endif

    return error;
}

//----------------------------------------------------------------------------------
/**
    @brief The basic writing and reding test for Ddr.

    @param[in]  void

    @return     Error_t  cEcNoError: if pass the test
                         cEcHalDramInitFail: if test faield
**/
//----------------------------------------------------------------------------------
Error_t Dram_BasicTest(void)
{
    uint32_t ddrSize = 0;
    uint32_t loop = 0;
    uint32_t pTestAddr = DIRECT_DRAM_ADDR;
    uint32_t errorCount = 0;

    ddrSize = (uint32_t)(Dram_GetSize() > (3 * GBYTE) ? (3 * GBYTE) : Dram_GetSize());

    if (ddrSize <= GBYTE)
    {
        pTestAddr = DIRECT_DRAM_ADDR;
        errorCount += MemTest_CpuRandTest(pTestAddr, DRAM_TEST_SIZE, 0x00112233, 4);

        pTestAddr  = DIRECT_DRAM_ADDR + ddrSize - DRAM_TEST_SIZE;
        errorCount += MemTest_CpuRandTest(pTestAddr, DRAM_TEST_SIZE, 0x11223344, 4);
    }
    else
    {
        loop = ddrSize / GBYTE;
        for (uint32_t i = 0; i < loop; i++)
        {
            pTestAddr = DIRECT_DRAM_ADDR + i * GBYTE;
            errorCount += MemTest_CpuRandTest(pTestAddr, DRAM_TEST_SIZE, 0x00112233, 4);

            pTestAddr = pTestAddr + GBYTE - DRAM_TEST_SIZE;
            errorCount += MemTest_CpuRandTest(pTestAddr, DRAM_TEST_SIZE, 0x11223344, 4);
        }
    }

    if (errorCount != 0)
    {
        Debug_Log(cLogDram, cLogInfo, ("DDR initializaiton test failed, the error count is 0x%X.\n", errorCount));
        return cEcHalDramInitFail;
    }
    return cEcNoError;
}

Error_t Dram_CommonTraining(DDRTrainingStep_t startStep, uint8_t completeTrainTag)
{
    Error_t error = cEcNoError;
    DDRTrainingStep_t step;
    uint32_t error_byte = 0, caDelay = DRAM_CA_INIT_VALUE;

    for (step = startStep; step < cDDRTrainingStepCount; step++)
    {
        switch (step)
        {
             #if (DRAM_CA_TRAINING == TRUE)
            case cDDRTrainingCaSetting:
            {
                if ((sTrainResult.upperCaStatus == cDDRTrainingCaDone) && (sTrainResult.lowerCaStatus == cDDRTrainingCaDone))
                {
                    completeTrainTag = TRUE;
                    sTrainResult.caStatus = cDDRTrainingCaDone;
                    caDelay = (sTrainResult.upperCaValue + sTrainResult.lowerCaValue) / 2;
                    Debug_Log(cLogDram, cLogInfo, ("DDR Ca Training Setting [%x , %x] , mid:%x\n", sTrainResult.lowerCaValue, sTrainResult.upperCaValue,caDelay));
                }
                else if (sTrainResult.upperCaStatus == cDDRTrainingCaDoing)
                {
                    sTrainResult.upperCaValue = sTrainResult.upperCaValue + sTrainResult.adjustValue;
                    caDelay = sTrainResult.upperCaValue;
                    if (caDelay == 0x7f) sTrainResult.upperCaStatus = cDDRTrainingCaDone;
                }
                else if (sTrainResult.lowerCaStatus == cDDRTrainingCaDoing)
                {
                    sTrainResult.lowerCaValue = sTrainResult.lowerCaValue + sTrainResult.adjustValue;
                    caDelay = sTrainResult.lowerCaValue;
                    if (caDelay == 0) sTrainResult.lowerCaStatus = cDDRTrainingCaDone;
                }

                break;
            }
            #endif
            case cDDRTrainingWriteLeveling:
            {
                error = Dram_WriteLevelingTrainingTest(caDelay);
                break;
            }
            case cDDRTrainingDqcSweep:
            {
                if (HalDram_DqcSweep() != 0)
                {
                    Debug_Log(cLogDram, cLogInfo, ("DDR Ca Training Setting [%x , %x] fail\n", sTrainResult.lowerCaValue, sTrainResult.upperCaValue));
                    if (sTrainResult.upperCaStatus == cDDRTrainingCaNoneDo) return cEcHalDramInitFail;
                    else if (sTrainResult.upperCaStatus == cDDRTrainingCaDoing)
                    {
                        if (sTrainResult.adjustValue != -1) sTrainResult.adjustValue = -1;
                    }
                    else if (sTrainResult.lowerCaStatus == cDDRTrainingCaDoing)
                    {
                        if (sTrainResult.adjustValue != 1) sTrainResult.adjustValue = 1;
                    }
                    // return cEcError;
                }
                else if (sTrainResult.caStatus == cDDRTrainingCaDoing)
                {
                    Debug_Log(cLogDram, cLogInfo, ("DDR Ca Training Setting [%x , %x] pass\n", sTrainResult.lowerCaValue, sTrainResult.upperCaValue));
                    if (sTrainResult.upperCaStatus == cDDRTrainingCaDoing)
                    {
                        if (sTrainResult.adjustValue == -1) sTrainResult.upperCaStatus = cDDRTrainingCaDone;
                    }
                    else if (sTrainResult.lowerCaStatus == cDDRTrainingCaDoing)
                    {
                        if (sTrainResult.adjustValue == 1) sTrainResult.lowerCaStatus = cDDRTrainingCaDone;
                    }
                }
                if (!completeTrainTag) step = cDDRTrainingSaveTrainResult - 1;
                break;
            }
            case cDDRTrainingVrefDllSweep:
            {
                error = HalDram_VrefDllSweep(cDllSweepDiagonal, &sTrainResult.dllResult);
                break;
            }
            case cDDRTrainingVrefDqcSweep:
            {
                error = HalDram_VrefDqcSweep();
                break;
            }
            case cDDRTrainingEccDllSweep:
            {
                #if (HW_DRAM_ECC_ENABLE == ENABLE)
                {
                    Debug_Log(cLogDram, cLogInfo, ("Dll Sweep\n"));
                    if (sTrainResult.eccTag != DRAM_ECC_INIT_INDICATOR_GOOD)
                    {
                        error = Dram_DllDqDqcSweepEcc(cDllSweepDiagonal, 8);
                        if (error == cEcNoError) sTrainResult.eccTag = DRAM_ECC_INIT_INDICATOR_GOOD;
                    }
                }
                #endif
                break;
            }
            case cDDRTrainingSaveTrainResult:
            {
                Dram_SaveTrainResult(&sTrainResult, DRAM_INIT_INDICATOR_GOOD);
                // Dram_DumpAllTrainData();
                error = Dram_RestoreTrainResult(&sTrainResult);
                break;
            }
            default:
                break;
        }
        // Dram_DumpAllTrainData();
        if (error != cEcNoError) return error;
    }
    return cEcNoError;
}

//----------------------------------------------------------------------------------
/**
    @brief  Save the DDR Phy timing training result.

    @param[in]  pResult  Pointer of DDR training result.

    @return     void
**/
//----------------------------------------------------------------------------------
void Dram_SaveTrainResult(DdrTrainResult_t* pResult, uint32_t tag)
{
    Error_t error = cEcNoError;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr = SFH_ADDR(DRAMINFO), numberOfBytes, sum = 0, maxByte = MAX_BYTES, byte;
    if (pResult == NULL)
    {
        return;
    }
    maxByte = maxByte + 1;

    sTrainResult.ddrTag = tag;
    /// Save CA training result.
    HalDram_SaveCaReg(pResult->caReg);
    HalDram_SaveCsReg(&pResult->csReg);
    HalDram_SaveCkReg(pResult->ckReg);
    /// Save write leveling result.
    HalDram_SaveDqsReg(pResult->dqsReg);
    /// Save Vref-DLL training result.
    HalDram_SaveSocVref(&pResult->socVrefRange, &pResult->socVref);
    HalDram_SaveDllReg(pResult->dllReg);
    /// Save Vref-DQC training result.
    HalDram_SaveDdrVref(&pResult->ddrVrefRange, &pResult->ddrVref);

    for (byte = 0; byte < maxByte; byte++)
    {
        HalDram_SaveDqcDmReg(byte, pResult->dqcReg[byte], &pResult->dmReg[byte]);
    }

    #if (_GENERATION_ == GENERATION_VAIL_B0)
        if ((pResult->caStatus != cDDRTrainingCaDoing) && (pResult->caStatus != cDDRTrainingCaDone))
        {
            pResult->caStatus = cDDRTrainingCaDoing;
            pResult->upperCaStatus = cDDRTrainingCaDoing;
            pResult->lowerCaStatus = cDDRTrainingCaDoing;
            pResult->upperCaValue = DRAM_CA_INIT_VALUE + DRAM_CA_ADJUSTED_VALUE;
            pResult->lowerCaValue = DRAM_CA_INIT_VALUE - DRAM_CA_ADJUSTED_VALUE;
            pResult->adjustValue = 1;
        }
    #else
        sTrainResult.caStatus = cDDRTrainingCaDone;
    #endif

    uint8_t* pByte = (uint8_t*)pResult;
    for (uint32_t idx = 0; idx < sizeof(DdrTrainResult_t) - sizeof(uint32_t); idx++)
    {
        sum += *pByte++;
    }
    pResult->checksum = sum;
    // Debug_DumpMemU8((uint32_t)pResult,sizeof(DdrTrainResult_t));
    // Store DDR para on NOR
    error = HalSflash_EraseSector(deviceId, NorAddr, SFH_SECTOR_CNT(DRAMINFO), 3, pSfDevices);
    error = HalSflash_Program(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);
    Debug_Log(cLogDram, cLogInfo, ("Save DDR Parameter: HalSflash_Program error=%X\n", error));
}

//----------------------------------------------------------------------------------
/**
    @brief  Restore the DDR Phy timing training result.

    @param[in]  pResult  Pointer of DDR training result.

    @return     void
**/
//----------------------------------------------------------------------------------
Error_t Dram_RestoreTrainResult(const DdrTrainResult_t* pResult)
{
    uint32_t sum = 0, maxByte = MAX_BYTES;
    if (pResult == NULL)
    {
        return cEcHalDramInitFail;
    }
    maxByte = maxByte + 1;

    /// Save CA training result.
    HalDram_RestoreCaReg(pResult->caReg);
    HalDram_RestoreCsReg(pResult->csReg);
    HalDram_RestoreCkReg(pResult->ckReg);

    /// Save write leveling result.
    HalDram_RestoreDqsReg(pResult->dqsReg);

    /// Save Vref-DLL training result.
    HalDram_SetSocVrefDac(pResult->socVrefRange, pResult->socVref, pResult->ddrType);
    HalDram_RestoreDllReg(pResult->dllReg);

    /// Save Vref-DQC training result.
    HalDram_SetDdrVref(pResult->ddrVrefRange, pResult->ddrVref, pResult->ddrType);

    for (uint32_t byte = 0; byte < maxByte; byte++)
    {
        HalDram_RestoreDqcDmReg(byte, pResult->dqcReg[byte], pResult->dmReg[byte]);
    }
    uint8_t* pByte = (uint8_t*)pResult;
    for (uint32_t idx = 0; idx < sizeof(DdrTrainResult_t) - sizeof(uint32_t); idx++)
    {
        sum += *pByte++;
    }

    if (sum != pResult->checksum)
    {
        Debug_Log(cLogDram, cLogInfo, ("DRAM Check sum Fail %x != %x\n", sum, pResult->checksum));
        return cEcHalDramInitFail;
    }
    return cEcNoError;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------
/**
    @brief Update DDR informations to firmware configuration.

    @param[in]  pData       DDR paramter header pointer

    @return     Error_t     always return cEcNoError
**/
//----------------------------------------------------------------------------------
static void Dram_SetupInfor(DramParamTable_t const* pData, uint32_t size)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    ASSERT(pFwCfg != NULL);

    Mrvl_MemCopy(pFwCfg->ddrInfo.name, pData->hdr.name, 8);
    Mrvl_MemCopy(pFwCfg->ddrInfo.vendor, pData->hdr.vender, 8);
    if (MEM_CMP(pData->hdr.type, "LPDDR4", sizeof("LPDDR4")))
    {
        pFwCfg->ddrInfo.type = cDramLpddr4;
    }
    else if (MEM_CMP(pData->hdr.type, "LPDDR4x", sizeof("LPDDR4x")))
    {
        pFwCfg->ddrInfo.type = cDramLpddr4x;
    }
    else if (MEM_CMP(pData->hdr.type, "DDR4", sizeof("DDR4")))
    {
        pFwCfg->ddrInfo.type = cDramDdr4;
    }
    else
    {
        pFwCfg->ddrInfo.type = cDramNone;
    }
    pFwCfg->ddrInfo.speed = pData->hdr.freq;
    pFwCfg->ddrInfo.size = size;
    if (size == DRAM_32GB_TO_MB_SIZE) //only 32GB DRAM use 2 ranks
        pFwCfg->ddrInfo.numCS = 2;
    else
        pFwCfg->ddrInfo.numCS = 1;
    
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

//----------------------------------------------------------------------------------
/**
    @brief Update DDR status to firmware configuration.

    @param[in]  status  DDR init status

    @return     void
**/
//----------------------------------------------------------------------------------
static void Dram_SetupStatus(uint32_t status)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);

    ASSERT(pFwCfg != NULL);

    pFwCfg->ddrInfo.status = status;
    pFwCfg->checksum = Mrvl_CalcChecksum8((uint8_t*)pFwCfg, sizeof(FirmwareConfig_t) - 1);
}

void Dram_DumpAllTrainData(void)
{
    Error_t error = cEcNoError;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr = SFH_ADDR(DRAMINFO);
    uint32_t vendor = 0;
    error = HalSflash_Read(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);

    Debug_Log(cLogDram, cLogInfo, ("Dram clock:%d\n", HalClock_GetDdrClock()));
    vendor = HalDram_GetVendor();
    Debug_Log(cLogDram, cLogInfo, ("Dram Size: %d MB\n", Dram_GetTotalSize()));

    //MICRON = 1, HYNIX = 2, SAMSUNG = 3,
    switch (vendor)
    {
        case 0:
        {
            Debug_Log(cLogDram, cLogInfo, ("Dram vendor: Nanya\n"));
            break;
        }
        case 1:
        {
            Debug_Log(cLogDram, cLogInfo, ("Dram vendor: Micron\n"));
            break;
        }
        case 2:
        {
            Debug_Log(cLogDram, cLogInfo, ("Dram vendor: Hynix\n"));
            break;
        }
        case 3:
        {
            Debug_Log(cLogDram, cLogInfo, ("Dram vendor: Samsung\n"));
            break;
        }
        default:
            Debug_Log(cLogDram, cLogInfo, ("Dram vendor: error!!!\n"));
            break;
    }

    Debug_Log(cLogDram, cLogInfo, ("Dram Timing mode: %dT\n", HalDram_GetTimingMode()+1));

    #if (_GENERATION_ == GENERATION_VAIL_B0)
        Debug_Log(cLogDram, cLogInfo, ("CA windows [%x , %x]\n", sTrainResult.lowerCaValue, sTrainResult.upperCaValue));
    #endif

    // HalDram_CaRegdump(Debug_Printf);
    HalDram_WriteLevelingDump(Debug_Printf);
    HalDram_VrefDllDump(Debug_Printf);
    HalDram_DqcDump(Debug_Printf);
    Debug_Log(cLogDram, cLogInfo, ("0x11000000:%x\n", MemReadU32(0x11000000)));
    Debug_Log(cLogDram, cLogInfo, ("0x110000DC:%x\n", MemReadU32(0x110000DC)));
    Debug_Log(cLogDram, cLogInfo, ("0x110000E0:%x\n", MemReadU32(0x110000E0)));
    Debug_Log(cLogDram, cLogInfo, ("0x110000E8:%x\n", MemReadU32(0x110000E8)));

    Debug_Log(cLogDram, cLogInfo, ("0x10128014:%x\n", MemReadU32(0x10128014)));
    Debug_Log(cLogDram, cLogInfo, ("0x10128024:%x\n", MemReadU32(0x10128024)));
    Debug_Log(cLogDram, cLogInfo, ("0x10128034:%x\n", MemReadU32(0x10128034)));

    Debug_Log(cLogDram, cLogInfo, ("0x10128230:%x\n", MemReadU32(0x10128230)));
    
    Debug_Log(cLogDram, cLogInfo, ("0x101280C8:%x\n", MemReadU32(0x101280C8)));
    Debug_Log(cLogDram, cLogInfo, ("0x10128130:%x\n", MemReadU32(0x10128130)));


}

Error_t Dram_AgingTest_Access(uint32_t startAddress,uint32_t size)
{
    Error_t error=cEcNoError;
    AgingDramTestStep_t step=cZebraPatternTest;
    tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo;

//     Debug_Log(cLogDram, cLogInfo, ("Aging Dram Test Size:%x , start Address:%x\n",size,startAddress));

    for(step = cBurstPatternTest; step < cAgingDramTestCount; step++)
    {
        error = Dram_AgingTest(size, step, 0xff, NULL, agingDramScreeningErrorInfo, cDramActionCount, 0);
    }

    error = Dram_AgingTest(size, step, 0xf, NULL, agingDramScreeningErrorInfo, cDramActionWrite, 0);
    if(error != cEcNoError) return error;
    HalDram_SelfRefresh(cSelfRefreshEnter);
    HalTimer_DelayMsec(200);
    HalDram_SelfRefresh(cSelfRefreshExit);
    error = Dram_AgingTest(size, step, 0xf, NULL, agingDramScreeningErrorInfo, cDramActionRead, 0);

    return error;
}

uint32_t Dram_GetVendor()
{
    return HalDram_GetVendor();
}

Error_t Dram_PatternFill(uint64_t startAddr,uint64_t endAddr,uint32_t pattern,uint32_t byteCount)
{
    return Dram_EccZeroFill(startAddr,endAddr,pattern,byteCount);
}

Error_t FX1_Dram_Diagnose(tMF_Dram_Diagnose_Hdr *DramMfg, uint32_t ddrSize)
{
    return Dram_Diagnose(DramMfg, ddrSize);
}

Error_t FX1_Dram_Refresh_Diagnose(tMF_Dram_SelfRefresh_Hdr *dramRefrMfg, uint32_t ddrSize)
{
    Error_t error = cEcNoError;
    uint32_t waitTime, item;
    waitTime = (dramRefrMfg != NULL) ? dramRefrMfg->waitTime: 1;

    for (item = 0; item < 4; item++)
    {
        error = Dram_Refresh_Diagnose(dramRefrMfg, ddrSize, item, cRefreshMode_write);
        // Debug_Log(cLogDram, cLogInfo, ("self Refresh start\n"));
        HalDram_SelfRefresh(cSelfRefreshEnter);

        HalTimer_DelayMsec(waitTime * 1000);

        HalDram_SelfRefresh(cSelfRefreshExit);
        // Debug_Log(cLogDram, cLogInfo, ("self Refresh end\n"));
        error = Dram_Refresh_Diagnose(dramRefrMfg, ddrSize, item, cRefreshMode_read);
    }
    return error;
}

Error_t FX1_Dram_ReadDramMarginData(tMF_Dram_DllResp_Hdr *dramDllMfg)
{
    Error_t error = cEcNoError;
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr = SFH_ADDR(DRAMINFO);
    error = HalSflash_Read(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);
    // Debug_Log(cLogDram, cLogInfo, ("Down DDR Parameter: HalSflash_Read error=%X\n", error));

    for (uint8_t i = 0; i < 8; i++)
    {
        dramDllMfg->byteLane[i].point[0].phsel = sTrainResult.dllResult.byteResult[i].upper.phSel;
        dramDllMfg->byteLane[i].point[0].vref  = sTrainResult.dllResult.byteResult[i].upper.vref;

        dramDllMfg->byteLane[i].point[1].phsel = sTrainResult.dllResult.byteResult[i].lower.phSel;
        dramDllMfg->byteLane[i].point[1].vref  = sTrainResult.dllResult.byteResult[i].lower.vref;

        dramDllMfg->byteLane[i].point[2].phsel = sTrainResult.dllResult.byteResult[i].left.phSel;
        dramDllMfg->byteLane[i].point[2].vref  = sTrainResult.dllResult.byteResult[i].left.vref;

        dramDllMfg->byteLane[i].point[3].phsel = sTrainResult.dllResult.byteResult[i].right.phSel;
        dramDllMfg->byteLane[i].point[3].vref  = sTrainResult.dllResult.byteResult[i].right.vref;
    }

    return error;
}

uint32_t Dram_GetSizeStatus()
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr = SFH_ADDR(DRAMINFO);
    HalSflash_Read(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);
    return sTrainResult.ddrSizeTag;
}

uint32_t Dram_GetTotalSize()
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    return pFwCfg->ddrInfo.size;
}

uint32_t Dram_GetCaTrainingStatus()
{
    SfDeviceIndex_t deviceId = cSfDeviceIndex0;
    SfDeviceCmdAndAttrTable_t *pSfDevices = SerailFlash_GetDeviceTable();
    uint32_t NorAddr = SFH_ADDR(DRAMINFO);
    HalSflash_Read(deviceId, &sTrainResult, NorAddr, sizeof(DdrTrainResult_t), pSfDevices);
    return sTrainResult.caStatus;
}

uint32_t Dram_GetPLLAKVCO()
{
    return rClockAndPll.pllaControl1.b.PLLA_CLKOUT_SE_DIV_SEL;
}

uint32_t Dram_GetPLLAClkDivSel()
{
    return rClockAndPll.pllaControl1.b.PLLA_KVCO;
}

Error_t Dram_EccZeroFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount)
{
    XorPatternFillCommand_t patternFillCmd;
    uint32_t count=0;
    uint64_t tempAddr;
    bool bTimeout = false;

    MEM_CLR((void *)&patternFillCmd,sizeof(patternFillCmd));

    patternFillCmd.pattern = pattern;

    patternFillCmd.addrMode = 1;
    patternFillCmd.byteCount = byteCount;
    patternFillCmd.blockCount = 1;

    tempAddr = startAddr;
    while (tempAddr < endAddr)
    {
        patternFillCmd.address.dest = tempAddr;
        HalXor_StartPatternFill(&patternFillCmd);
        Mrvl_WaitUntil((HalXor_GetCommandStatus() == cEcNoError), 100000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogDram, cLogInfo, ("\ncount:%x Xor fill failed @0x%2x%8x with status 0x%8x.\n",
                                        count, (uint32_t)(tempAddr >> 32), (uint32_t)tempAddr, HalXor_GetCommandStatus()));
            return cEcError;
        }
        tempAddr += (uint64_t)byteCount;

        count++;
    }

    return cEcNoError;
}
