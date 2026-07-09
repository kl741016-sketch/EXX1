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
* @file TestDram.h
*
* The DRAM test APIs header file.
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

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define FX1_DRAM_TEST_START_ADDRESS 0x20000000 
#define DRAM_PHYSICAL_START_ADDRESS 0x1000000000
#define DRAM_PHYSICAL_PAE_START_ADDRESS 0x10C0000000
#define DRAM_TEST_ADDRESS 0xa0000000
/***********************************************************************************
*                                                                                  *
* Public Macros Definitions                                                        *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
typedef enum MemTestPattn_t
{
    cMemPattn_0x00000000,
    cMemPattn_0xFFFFFFFF,
    cMemPattn_0x55555555,
    cMemPattn_0xAAAAAAAA,
    cMemPattn_AddrPattn
} MemTestPattn_t;

typedef enum AgingDramTestStep_t
{
    cZebraPatternTest=1,
    cMarchPatternTest,
    cBurstPatternTest,
    cSelfRefreshTest,
    cAgingDramTestCount,
} AgingDramTestStep_t;

typedef enum AgingDramTestBurstStep_t
{
    cBurstSecondPattern=0,
    cBurstThirdPattern,
    cBurstForthPattern,
    cBurstFifthPattern,
    cBurstSixthPattern,
    cBurstSeventhPattern,
    cBurstEightPattern,
    cBurstNighthPattern,
    cBurstRandomPattern,
    cBurstPatternCount,
} AgingDramTestBurstStep_t;

typedef enum AgingDramActionStepAction_t
{
    cDramActionWrite=0,
    cDramActionRead,
    cDramActionCount
} AgingDramActionStepAction_t;

typedef enum RefreshMode_t
{
    cRefreshMode_non = 0,
    cRefreshMode_write,
    cRefreshMode_read
}RefreshMode_t;

typedef struct ATTR_PACKED
{
    uint8_t status;
    uint8_t subStatus;
    uint32_t length;
    uint8_t reserved[2];
} tMF_RES_Dram_Hdr;

typedef struct
{
    tMF_RES_Dram_Hdr pCmd;
    union
    {
        uint8_t all[12];
        struct
        {
            uint32_t comparedDataErrorCount;//08h
            uint32_t expectedData;          //0Ch
            uint32_t dramErrorAddress;      //10h
        } WiringInspectionErrorInformation;
    };
    uint32_t dramErrorAddress[2];           //14h
} tMF_Dram_Diagnose_Hdr;

typedef struct
{
    tMF_RES_Dram_Hdr pCmd;                 //00h
    uint16_t testPattern;                  //08h
    uint16_t waitTime;                     //0Ah
    uint32_t reserved;                     //0Ch
    uint32_t errorData;                    //10h
    uint32_t expectedData;                 //14h
    union
    {
        uint8_t all[12];
        struct
        {
            uint32_t dramErrorAddress;     //18h
            uint32_t dramErrorPhysicalUpperAddress;  //1Ch
            uint32_t dramErrorPhysicalLowerAddress;  //20h
        } AddressError;
    };
    // uint16_t reserved2;
    union
    {
        uint8_t allErrorArea[1024];
        struct
        {
            uint32_t dramErrorPhysicalUpperAddress;  //24h
            uint32_t dramErrorPhysicalLowerAddress;  //28h
        } errorDataArea[128];
    };
} tMF_Dram_SelfRefresh_Hdr;

typedef struct
{
    tMF_RES_Dram_Hdr pCmd;
    uint8_t Reserved2[8];
    struct 
    {
        struct 
        {
            uint16_t phsel;
            uint16_t vref;
            
        } point[4];
        
    } byteLane[8];
    
} tMF_Dram_DllResp_Hdr;
typedef struct
{
    uint32_t dram_cyc_num;
    uint32_t dram_timeout;
    uint32_t led_blinking_pattern_dram;

    uint32_t dataSet_march_dram;
    uint32_t dataSet_zebra_dram;
    uint32_t dataSet_burst_dram;
    uint32_t dataSet_selfRefresh_dram;
    uint32_t dram_TWMTest_max;
    uint32_t dram_TWMTest_min;
    
    uint32_t dram_VWM_max;
    uint32_t dram_VWM_min;
} tScreening_Parameter_Dram_Hdr;

typedef struct
{
    uint32_t Access_Pattern_No;
    uint32_t Data1;
    uint32_t Data2;
    uint8_t Temp_Inf;
    uint8_t Reserved13[3];
    uint32_t Loop_Count;
    uint32_t Error_Time;
    uint32_t Error_Address;
    uint32_t Read_Data;
    uint32_t Expected_Data;
    uint8_t Reserved36[28];
    uint32_t Read_Data_Burst[512];
    uint32_t Expected_Data_Burst[512];
} tScreening_Parameter_DramErrorLog_Entry;

typedef struct 
{
    uint32_t dramScreeningErrorLogOffset;
    uint32_t dramScreeningErrorLogSize;
    tScreening_Parameter_DramErrorLog_Entry dramScreeningErrorLog;
} tScreening_Parameter_DramErrorLog_Hdr;
/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//----------------------------------------------------------------------------------------
/**
    MemTest_AxiAccessTest - Axi access memory test.
                            Memory size for test should be aligned to 1024 bytes

    @param[in]  startAddr   start address of memory
    @param[in]  endAddr     end address of memory
    @param[in]  pattn       test pattern

    @return     Error_t     return cEcNoError if the test passed, otherwise return cEcError.
**/
//---------------------------------------------------------------------------------------
Error_t MemTest_AxiAccessTest(uint64_t startAddr, uint64_t endAddr, uint32_t pattn);

//----------------------------------------------------------------------------------------
/**
    MemTest_CpuAccessTest - CPU access memory test.

    @param[in]  startAddr   start address of memory
    @param[in]  endAddr     end address of memory
    @param[in]  pattn       test pattern

    @return     Error_t     return cEcNoError if the test passed, otherwise return cEcError.
**/
//---------------------------------------------------------------------------------------
Error_t MemTest_CpuAccessTest(uint32_t startAddr, uint32_t endAddr, MemTestPattn_t pattn);

//-----------------------------------------------------------------------------
/**
    MemTest_CpuRandTest - Test memories with random pattern (32bit)

    @param[in]  memory      start address of memory
    @param[in]  size        size of memory in byte count
    @param[in]  seed        random seed
    @param[in]  maxErr      maximum number of error

    @return     Error_t
**/
//-----------------------------------------------------------------------------
Error_t MemTest_CpuRandTest(uint32_t memory, uint32_t size, uint32_t seed, uint32_t maxErr);
Error_t Dram_FullTest(uint32_t dramStartAddr, uint64_t testAddr,uint32_t loop);
Error_t Dram_Diagnose(tMF_Dram_Diagnose_Hdr *DramMfg, uint32_t ddrSize);
Error_t Dram_Refresh_Diagnose(tMF_Dram_SelfRefresh_Hdr *dramRefrMfg, uint32_t ddrSize,uint32_t item,RefreshMode_t mode);
Error_t Dram_AgingSelfRefrshTest(uint32_t startAddress,uint32_t size,AgingDramActionStepAction_t action);
Error_t Dram_AgingTest(uint32_t ddrSize, AgingDramTestStep_t step, uint32_t patternSet, uint8_t *pBurstPattern,tScreening_Parameter_DramErrorLog_Hdr *agingDramScreeningErrorInfo,AgingDramActionStepAction_t selfRefreshAction,int32_t temperature);
Error_t Dram_MemoryDataCompare(uint32_t addr,uint32_t size,uint32_t pattern);
Error_t Dram_PatternFill(uint64_t startAddr, uint64_t endAddr, uint32_t pattern,uint32_t byteCount);
Error_t Dram_PatternCompare(uint64_t sourceStartAddr, uint64_t sourceEndAddr, uint64_t destAddr ,uint32_t byteCount);
Error_t Dram_MemSelfCheck(uint64_t startAddr, uint64_t endAddr, uint32_t pattern, uint32_t byteCount);
Error_t Dram_MemCopy(uint64_t sourceAddr, uint64_t destAddr_start, uint64_t destAddr_end, uint32_t byteCount);
Error_t Dram_DynamicGetSize(uint32_t checkCase);
/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

