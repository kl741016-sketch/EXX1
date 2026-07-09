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
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file Dram.h
*
* The Dram module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalDram.h"
#include "DramTest.h"
#include "MemoryMapShared.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/
#define DRAM_INIT_INDICATOR_GOOD            0x474F4F44      //"GOOD"
#define DRAM_INIT_INDICATOR_BAD             0x2A424144      //"*BAD"
#define DRAM_ECC_INIT_INDICATOR_GOOD        0xECCF199E      //"GOOD"
#define DRAM_INIT_SIZE_GOOD                 0xC1474F4F      //"GOOD"
#define DRAM_INIT_SIZE_FAIL                 0xFA11C62E      //"BAD"

#define DRAM_4GB_TO_MB_SIZE                 (4096)
#define DRAM_8GB_TO_MB_SIZE                 (8192)
#define DRAM_16GB_TO_MB_SIZE                (16384)
#define DRAM_32GB_TO_MB_SIZE                (32768)
/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
/// @brief PCB type
typedef enum PcbType_t
{
    cPcb2501F1 = 0,      ///< Evb MF1_2501_F1_A1, LPDDR4
    cPcb2501F2,          ///< Evb MF1_2501_F2_A1, LPDDR4
    cPcb2502F1,          ///< Evb MF1_2502_F1_A1,   DDR4
    cPcb2502F2,         ///< Evb MF1_2502_F2_A1,   DDR4
    cPcb2503F1,         ///< Evb MF1_2503_F1_A1, LPDDR4
    cPcb2504F1           ///< Evb MF1_2504_F1_A1, LPDDR4
} PcbType_t;

typedef enum DDRTrainingStep_t
{
    cDDRTrainingCaSetting = 0,
    cDDRTrainingWriteLeveling,
    cDDRTrainingDqcSweep,
    cDDRTrainingVrefDllSweep,
    cDDRTrainingVrefDqcSweep,
    cDDRTrainingEccDllSweep,
    cDDRTrainingSaveTrainResult,
    cDDRTrainingStepCount
} DDRTrainingStep_t;

typedef enum DDRCaTrainingStep_t
{
    cDDRTrainingCaNoneDo = 0,
    cDDRTrainingCaDoing,
    cDDRTrainingCaDone
} DDRCaTrainingStep_t;

/// @brief DDR training result structure.
typedef struct DdrTrainResult_t
{
    uint32_t ddrType;

    uint32_t csReg;
    uint32_t ckReg[2];
    uint32_t caReg[5];

    uint32_t dqsReg[5];

    uint32_t socVrefRange;
    uint32_t socVref;
    uint32_t dllReg[5];

    uint32_t ddrVrefRange;
    uint32_t ddrVref;
    uint32_t dqcReg[9][4];
    uint32_t dmReg[9];
    uint32_t vendor;
    Dram_DllResult_t dllResult;
    uint32_t eccTag;
    uint32_t caStatus;
    uint16_t upperCaStatus;
    uint16_t lowerCaStatus;
    uint32_t upperCaValue;
    uint32_t lowerCaValue;
    int32_t  adjustValue;
    uint32_t ddrTag;
    uint32_t ddrSizeTag;
    uint32_t trainDdrSize;
    uint32_t checksum;
} DdrTrainResult_t;
COMPILE_ASSERT(sizeof(DdrTrainResult_t) <= 4096, "DdrTrainResult_t size ERROR");

typedef void (*UartCtrlHandle)(uint8_t);

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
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
// Error_t Dram_OneTimeInit(DramParamTable_t* pData);
Error_t Dram_OneTimeInit(DramParamTable_t *pData, UartCtrlHandle uartHandle);
//----------------------------------------------------------------------------------
/**
    @brief The basic writing and reding test for Ddr.

    @param[in]  void

    @return     Error_t  cEcNoError: if pass the test
                         cEcHalDramInitFail: if test faield
**/
//----------------------------------------------------------------------------------
Error_t Dram_BasicTest(void);

//----------------------------------------------------------------------------------
/**
    @brief  Save the DDR Phy timing training result.

    @param[in]  pResult  Pointer of DDR training result.

    @return     void
**/
//----------------------------------------------------------------------------------
void Dram_SaveTrainResult(DdrTrainResult_t* pResult, uint32_t tag);

//----------------------------------------------------------------------------------
/**
    @brief  Restore the DDR Phy timing training result.

    @param[in]  pResult  Pointer of DDR training result.

    @return     void
**/
//----------------------------------------------------------------------------------
Error_t Dram_RestoreTrainResult(const DdrTrainResult_t* pResult);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
Error_t Dram_CommonTraining(DDRTrainingStep_t startStep, uint8_t completeTrainTag);
Error_t Dram_AgingTest_Access(uint32_t startAddress,uint32_t size);
Error_t Dram_PatternFill(uint64_t startAddr,uint64_t endAddr,uint32_t pattern,uint32_t byteCount);
Error_t Dram_EccZeroFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount);
Error_t FX1_Dram_Diagnose(tMF_Dram_Diagnose_Hdr *DramMfg, uint32_t ddrSize);
Error_t FX1_Dram_Refresh_Diagnose(tMF_Dram_SelfRefresh_Hdr *dramRefrMfg, uint32_t ddrSize);
Error_t FX1_Dram_ReadDramMarginData(tMF_Dram_DllResp_Hdr *dramDllMfg);
uint32_t Dram_GetVendor();
uint32_t Dram_GetSizeStatus();
uint32_t Dram_GetTotalSize();
uint32_t Dram_GetCaTrainingStatus();
uint32_t Dram_GetPLLAKVCO();
uint32_t Dram_GetPLLAClkDivSel();
void Dram_DumpAllTrainData(void);
