//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

/***********************************************************************************
*
* @file MemoryEccR8.c
*
* The R8 Memory Ecc APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "SysTypes.h"
#include "TargetRef.h"
#include "HalCpu.h"
#include "HalDram.h"
#include "MemoryMapR8.h"
#include "Debug.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "MemoryEccR8.h"
#include "HalIrqGic.h"
#include "Dram.h"
#include "HalCpuIfR8.h"
#include "HalIds.h"
#include "FirmwareConfig.h"
#include "HalApb.h"
#include "HwConfig.h"
#include "RegIds.h"
#include "RegDfi.h"
#include "RegUmctl2.h"
#include "HalClock.h"
#include "TraceLogRecord.h"

#if (LOADER  == DISABLE)
#include "SharedVarsSoc.h"
#include "DebugDump.h"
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
#define TCM_ERR_OCCUR      (BIT(0))
#define TCM_TWO_BIT_ERROR  (BIT(25))
#define TCM_ERR_ADDR       (BITS(19, 2))
#define SEC_OCCURRED_ID    (0x2700)
#define DRAM_HAL_AXI_START_ADDR (0x20000000)
#define DRAM_HAL_PHY_START_ADDR (0x1000000000)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/
extern ECC_OCCURRED_ADDR_t  smEccAddrRawData;

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                    *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief  handle IDS irq.

    @param[in]  irqId   ID of IDS IRQ

    @return     void
**/
//-----------------------------------------------------------------------------

static void MemEcc_HandleIdsIrq(uint32_t irqId)
{
    uint32_t irqStatus = HalIds_GetIntrStatus();
    Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, IDS-bit error, st|0x%x\n", irqId, irqStatus));


    if (irqStatus & BIT(0)) // Single bit error
    {
        Debug_Log(cLogCommon, cLogInfo, (" 1-bit ECC Log0|0x%x, Log1|0x%x, Cnt|0x%x\n",
                                        HalIds_GetEccErrorLog(cIdsSingleBitErr, 0), //R1010a080
                                        HalIds_GetEccErrorLog(cIdsSingleBitErr, 1), //R1010a084
                                        HalIds_GetEccErrorCount(cIdsSingleBitErr)));//R1010a090
        #if (LOADER  == DISABLE)
        smSram1bitErrorCnt++;

        ECC_OCCURRED_ADDR_t EccAddrRawData;
        EccAddrRawData.ECC_ADDR_TYPE = 1;
        EccAddrRawData.ECC_ERROR_TYPE = 0;
        EccAddrRawData.ECC_ADDR_HIGH = 0;
        EccAddrRawData.ECC_ADDR_LOW  = rIds.blockMemorySingleBitErrorLogRegister0.b.SINGLE_BIT_ERROR_ADDRESS;
        TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
        #endif

        HalIds_ClearEccErrorLog(cIdsSingleBitErr);//clear valid bit to record again
        HalIds_ClearIntrStatus(BIT(0));
    }

    if (irqStatus & BIT(1))    // double bit error
    {
        Debug_Log(cLogCommon, cLogInfo, (" 2-bit ECC Log0|0x%x, Cnt|0x%x\n",
                                        HalIds_GetEccErrorLog(cIdsDoubleBitsBitErr, 0), //R1010a0a0
                                        HalIds_GetEccErrorCount(cIdsDoubleBitsBitErr)));//R1010a0b0
        #if (LOADER  == DISABLE)
        smSram2bitErrorCnt++;

        ECC_OCCURRED_ADDR_t EccAddrRawData;
        EccAddrRawData.ECC_ADDR_TYPE = 1;
        EccAddrRawData.ECC_ERROR_TYPE = 1;
        EccAddrRawData.ECC_ADDR_HIGH = 0;
        EccAddrRawData.ECC_ADDR_LOW  = rIds.blockMemoryDoubleBitErrorLogRegister0.b.DOUBLE_BIT_ERROR_ADDRESS;
        TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
        MemEcc_StoreTrainingData();
        #endif

        HalIds_ClearEccErrorLog(cIdsDoubleBitsBitErr);//clear valid bit to record again
        HalIds_ClearIntrStatus(BIT(1));
        
        ASSERT(0);
    }
    irqStatus = HalIds_GetIntrStatus();
    //Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, ids st|%x, done!\n", irqId, irqStatus));
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable IDS irq.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------

static void MemEcc_EnableIdsIrq(void)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    if (coreId == cCore0)
    {
        HalIrqGic_SetTargetsAndPriority(cIrqIds, BIT(coreId), cIrqPriorityLevel0);
        HalIrqGic_SetTriggerMode(cIrqIds, cIrqTriggerEdge);
        HalIrqGic_RegisterHandler(cIrqIds, MemEcc_HandleIdsIrq, ENABLE);
        HalIds_EnableIntrrupt((BIT(0) | BIT(1)), TRUE);
    }

    return;
}

//-----------------------------------------------------------------------------
/**
    @brief  handle TCM irq.

    @param[in]  irqId   ID of TCM IRQ

    @return     void
**/
//-----------------------------------------------------------------------------
static void MemEcc_HandleTcmIrq(uint32_t irqId)
{
    uint32_t itcmEccInfo = HalCpuIntf_GetEccErrorInfo(cInstructionTcm);
    uint32_t dtcmEccInfo = HalCpuIntf_GetEccErrorInfo(cDataTcm);
    uint32_t M7Core0EccStatus = HalCpuIntf_GetM7TcmEccErrorStatus(cCore0);
    uint32_t M7Core1EccStatus = HalCpuIntf_GetM7TcmEccErrorStatus(cCore1);
    uint32_t getErrInfo = FALSE;

    //Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, TCM-bit error, I|0x%x, D|0x%X, M70|0x%X, M71|0x%X, st|0x%X, ss|0x%X\n", irqId, itcmEccInfo, dtcmEccInfo, M7Core0EccStatus, M7Core1EccStatus, HalCpuIntf_GetEccErrorStatus(), HalDram_GetSramEccErrorInfo()));

    if (itcmEccInfo & TCM_ERR_OCCUR) // R8 ITCM
    {
        if (itcmEccInfo & TCM_TWO_BIT_ERROR) // Double bit error
        {
            Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, ITCM 2-bit error, st|0x%x\n", irqId, itcmEccInfo));
            getErrInfo = TRUE;
            #if (LOADER  == DISABLE)
            smSram2bitErrorCnt++;

            ECC_OCCURRED_ADDR_t EccAddrRawData;
            EccAddrRawData.ECC_ADDR_TYPE = 1;
            EccAddrRawData.ECC_ERROR_TYPE = 1;
            EccAddrRawData.ECC_ADDR_HIGH = 0;
            EccAddrRawData.ECC_ADDR_LOW  = itcmEccInfo & TCM_ERR_ADDR;
            TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
            MemEcc_StoreTrainingData();
            #endif
            
            ASSERT(0);
        }
        else // Single bit error
        {
            Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, ITCM 1-bit error, st|0x%x\n", irqId, itcmEccInfo));
            getErrInfo = TRUE;
            #if (LOADER  == DISABLE)
            smSram1bitErrorCnt++;

            ECC_OCCURRED_ADDR_t EccAddrRawData;
            EccAddrRawData.ECC_ADDR_TYPE = 1;
            EccAddrRawData.ECC_ERROR_TYPE = 0;
            EccAddrRawData.ECC_ADDR_HIGH = 0;
            EccAddrRawData.ECC_ADDR_LOW  = itcmEccInfo & TCM_ERR_ADDR;
            TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
            #endif
        }

        HalCpuIntf_ClrEccErrorInfo(cInstructionTcm);
    }

    if (dtcmEccInfo & TCM_ERR_OCCUR) // R8 DTCM
    {
        if (dtcmEccInfo & TCM_TWO_BIT_ERROR) // Double bit error
        {
            Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, DTCM 2-bit error, st|0x%x\n", irqId, dtcmEccInfo));
            getErrInfo = TRUE;
            #if (LOADER  == DISABLE)
            smSram2bitErrorCnt++;

            ECC_OCCURRED_ADDR_t EccAddrRawData;
            EccAddrRawData.ECC_ERROR_TYPE = 1;
            EccAddrRawData.ECC_ADDR_TYPE = 1;
            EccAddrRawData.ECC_ADDR_HIGH = 0;
            EccAddrRawData.ECC_ADDR_LOW  = itcmEccInfo & TCM_ERR_ADDR;
            TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
            MemEcc_StoreTrainingData();
            #endif
          
            ASSERT(0);
        }
        else // Single bit error
        {
            Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, DTCM 1-bit error, st|0x%x\n", irqId, dtcmEccInfo));
            getErrInfo = TRUE;
            #if (LOADER  == DISABLE)
            smSram1bitErrorCnt++;

            ECC_OCCURRED_ADDR_t EccAddrRawData;
            EccAddrRawData.ECC_ERROR_TYPE = 0;
            EccAddrRawData.ECC_ADDR_TYPE = 1;
            EccAddrRawData.ECC_ADDR_HIGH = 0;
            EccAddrRawData.ECC_ADDR_LOW  = itcmEccInfo & TCM_ERR_ADDR;
            TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
            #endif
        }

        HalCpuIntf_ClrEccErrorInfo(cDataTcm);
    }

    HalCpuIntf_ClearEccErrorStatus();

    if (M7Core0EccStatus != 0) // M7 Core 0
    {
        Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, M7 core0 2-bit error, st|0x%x, I|0x%x, D0|0x%x, D1|0x%x\n", irqId, M7Core0EccStatus, HalCpuIntf_GetM7TcmEccErrorInfo(cCore0, cInstructionTcm), HalCpuIntf_GetM7TcmEccErrorInfo(cCore0, cM7DataTcm0), HalCpuIntf_GetM7TcmEccErrorInfo(cCore0, cM7DataTcm1)));
        getErrInfo = TRUE;
        #if (LOADER  == DISABLE)
        smSram2bitErrorCnt++;
        #endif

        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore0, cInstructionTcm);
        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore0, cM7DataTcm0);
        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore0, cM7DataTcm1);

        ASSERT(0);
    }

    if (M7Core1EccStatus != 0) // M7 Core 1
    {
        Debug_Log(cLogCommon, cLogInfo, ("IrqId %d, M7 core1 2-bit error, st|0x%x, I|0x%x, D0|0x%x, D1|0x%x\n", irqId, M7Core1EccStatus, HalCpuIntf_GetM7TcmEccErrorInfo(cCore1, cInstructionTcm), HalCpuIntf_GetM7TcmEccErrorInfo(cCore1, cM7DataTcm0), HalCpuIntf_GetM7TcmEccErrorInfo(cCore1, cM7DataTcm1)));
        getErrInfo = TRUE;
        #if (LOADER  == DISABLE)
        smSram2bitErrorCnt++;
        #endif

        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore1, cInstructionTcm);
        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore1, cM7DataTcm0);
        HalCpuIntf_ClrM7TcmEccErrorStatus(cCore1, cM7DataTcm1);

        ASSERT(0);
    }

    #if (_CORE_ == 0)
    if (getErrInfo != TRUE)
    {
        HalIrqGic_SoftGenerateIrq(cIrqSgiId1, cIrqTargetCore1|cIrqTargetCore2|cIrqTargetCore3, 0);
    }
    #endif
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable Tcm irq.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
static void MemEcc_EnableTcmIrq(void)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    HalCpuIntf_ClrEccErrorInfo(cInstructionTcm);
    HalCpuIntf_ClrEccErrorInfo(cDataTcm);
    HalCpuIntf_ClearEccErrorStatus();

    HalCpu_InsertDataSynchronizationBarrier();
    HalCpu_FlushPipeline();

    /////////// software interrupt //////////////
    #if (_CORE_ != 0)
    //cIrqSgiId1
    HalIrqGic_SetTargetsAndPriority(cIrqSgiId1, BIT(coreId), cIrqPriorityLevel1);
    HalIrqGic_RegisterHandler(cIrqSgiId1, MemEcc_HandleTcmIrq, ENABLE);
    #endif
    /////////////////////////////////////////////

    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    //cIrqRamErrCl0
    HalIrqGic_SetTargetsAndPriority(cIrqRamErrCl0, BIT(coreId), cIrqPriorityLevel1);
    HalIrqGic_SetTriggerMode(cIrqRamErrCl0, cIrqTriggerEdge);
    HalIrqGic_RegisterHandler(cIrqRamErrCl0, MemEcc_HandleTcmIrq, ENABLE);

    //cIrqAxResvB0FatalRamErrM7
    HalIrqGic_SetTargetsAndPriority(cIrqAxResvB0FatalRamErrM7, BIT(coreId), cIrqPriorityLevel0);
    HalIrqGic_SetTriggerMode(cIrqAxResvB0FatalRamErrM7, cIrqTriggerEdge);
    HalIrqGic_RegisterHandler(cIrqAxResvB0FatalRamErrM7, MemEcc_HandleTcmIrq, ENABLE);
    #endif

    #if (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    //cIrqRamErrCl1
    HalIrqGic_SetTargetsAndPriority(cIrqRamErrCl1, BIT(coreId), cIrqPriorityLevel1);
    HalIrqGic_SetTriggerMode(cIrqRamErrCl1, cIrqTriggerEdge);
    HalIrqGic_RegisterHandler(cIrqRamErrCl1, MemEcc_HandleTcmIrq, ENABLE);
    #endif

    Debug_BuffClear();  // Workaround, avoiding SRAM error during boot time.
    Debug_OneTimeInit(NULL, 0);

    Debug_Log(cLogCommon, cLogInfo, ("TCM IRQ Enabled\n"));
}

//-----------------------------------------------------------------------------
/**
    @brief  handle DDR irq.

    @param[in]  irqId   ID of DDR IRQ

    @return     void
**/
//-----------------------------------------------------------------------------

static void MemEcc_HandleDdrIrq(uint32_t irqId)
{
    D_PRINTF("[DRAM] DDR ECC Interrupt Handler\n");
    uint64_t decoded;
    if (HalDram_GetBitErrCnt(TRUE))
    {
        decoded = HalDram_BitDecode(TRUE);

        #if (LOADER  == DISABLE)
        smDram1bitErrorCnt += HalDram_GetBitErrCnt(TRUE);
        D_PRINTF("[DRAM] 1-bit Error , smDram1bitErrorCnt:%d\n",smDram1bitErrorCnt);

        ECC_OCCURRED_ADDR_t EccAddrRawData;
        EccAddrRawData.ECC_ERROR_TYPE = 0;
        EccAddrRawData.ECC_ADDR_TYPE = 0;
        EccAddrRawData.ECC_ADDR_HIGH = U64_TO_U32_H(decoded + DRAM_HAL_PHY_START_ADDR);
        EccAddrRawData.ECC_ADDR_LOW  = U64_TO_U32_L(decoded + DRAM_HAL_PHY_START_ADDR);
        TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
        #endif

        HalDram_ClrBitErrCnt(TRUE);
    }

    if (HalDram_GetBitErrCnt(FALSE))
    {
        decoded = HalDram_BitDecode(FALSE);
        
        #if (LOADER  == DISABLE)
        smDram2bitErrorCnt += HalDram_GetBitErrCnt(FALSE);

        #if (DEBUGDUMP_ENABLE == ENABLE)
        DebugDump_Trigger(MAIN_STOP_DOUBLE_MEMORY_ERROR, 0, 0, __FILE__, __LINE__);
        #endif
        
        D_PRINTF("[DRAM] 2-bit Error , smDram2bitErrorCnt:%d\n",smDram2bitErrorCnt);
        ECC_OCCURRED_ADDR_t EccAddrRawData;
        EccAddrRawData.ECC_ERROR_TYPE = 1;
        EccAddrRawData.ECC_ADDR_TYPE = 0;
        EccAddrRawData.ECC_ADDR_HIGH = U64_TO_U32_H(decoded + DRAM_HAL_PHY_START_ADDR);
        EccAddrRawData.ECC_ADDR_LOW  = U64_TO_U32_L(decoded + DRAM_HAL_PHY_START_ADDR);
        TRACELOG_RECORD_INFO(cTrEccOccurred, &EccAddrRawData, sizeof(ECC_OCCURRED_ADDR_t));
        MemEcc_StoreTrainingData();
        #endif

        HalDram_ClrBitErrCnt(FALSE);

        ASSERT(0);
    }

    // MEM_FreeBuffer((void*)pEccInfo);
    HalDram_EnableEcc(cDramEccEnableSecDec, FALSE, FALSE);
    HalDram_ResetEcc(FALSE);
    HalDram_EnableEcc(cDramEccEnableSecDec, TRUE, TRUE);
}

//-----------------------------------------------------------------------------
/**
    @brief  Enable DDR irq.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------

static void MemEcc_EnableDdrIrq(void)
{
    CoreId_t coreId = HalCpu_GetCoreId();

    if (coreId == cCore0)
    {
        Debug_Log(cLogCommon, cLogInfo, ("[DRAM] Enable Dram ECC irq\n"));

        #if (LOADER  == DISABLE)
        smDram1bitErrorCnt = 0;
        smDram2bitErrorCnt = 0;
        #endif

        HalDram_ClrBitErrCnt(TRUE);
        HalDram_ClrBitErrCnt(FALSE);

        HalIrqGic_SetTargetsAndPriority(cIrqDdr, BIT(coreId), cIrqPriorityLevel0);
        HalIrqGic_SetTriggerMode(cIrqDdr, cIrqTriggerLevel);
        HalIrqGic_RegisterHandler(cIrqDdr, MemEcc_HandleDdrIrq, ENABLE);
    }
}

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
    @brief  One time initialization for TCM region ecc prefill.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_TcmRegionPrefill(void)
{
#if (HW_SRAM_ECC_ENABLE == TRUE)
    uint64_t regionItcm[10][2] =
    {
        {ITCM_C0C0_ADDR, ITCM_C0C0_SIZE},     // R8C0C0
        {ITCM_C0C1_AXI_ADDR, ITCM_C0C1_SIZE}, // R8C0C1
        {ITCM_C0C2_AXI_ADDR, ITCM_C0C2_SIZE}, // R8C0C2
        {ITCM_C0C3_AXI_ADDR, ITCM_C0C3_SIZE}, // R8C0C3
        {ITCM_C1C0_AXI_ADDR, ITCM_C1C0_SIZE}, // R8C1C0
        {ITCM_C1C1_AXI_ADDR, ITCM_C1C1_SIZE}, // R8C1C1
        {ITCM_C1C2_AXI_ADDR, ITCM_C1C2_SIZE}, // R8C1C2
        {ITCM_C1C3_AXI_ADDR, ITCM_C1C3_SIZE}, // R8C1C3
        {ITCM_C2C0_FPP_ADDR, ITCM_C2C0_SIZE}, // M7C2C0
        {ITCM_C2C1_FPP_ADDR, ITCM_C2C1_SIZE}, // M7C2C1
    };

    uint32_t regionDtcm[10][2] =
    {
        {DTCM_C0C0_ADDR, DTCM_C0C0_SIZE},     // R8C0C0
        {DTCM_C0C1_AXI_ADDR, DTCM_C0C1_SIZE}, // R8C0C1
        {DTCM_C0C2_AXI_ADDR, DTCM_C0C2_SIZE}, // R8C0C2
        {DTCM_C0C3_AXI_ADDR, DTCM_C0C3_SIZE}, // R8C0C3
        {DTCM_C1C0_AXI_ADDR, DTCM_C1C0_SIZE}, // R8C1C0
        {DTCM_C1C1_AXI_ADDR, DTCM_C1C1_SIZE}, // R8C1C1
        {DTCM_C1C2_AXI_ADDR, DTCM_C1C2_SIZE}, // R8C1C2
        {DTCM_C1C3_AXI_ADDR, DTCM_C1C3_SIZE}, // R8C1C3
        {DTCM_C2C0_FPP_ADDR, DTCM_C2C0_SIZE}, // M7C2C0
        {DTCM_C2C1_FPP_ADDR, DTCM_C2C1_SIZE}, // M7C2C1
    };

    volatile uint64_t* address64 = 0;
    volatile uint32_t* address32 = 0;
    uint32_t pattern32 = 0x0;
    uint64_t pattern64 = 0x0;

    for (uint32_t regionIdx = 0; regionIdx < 10; regionIdx++)
    {
        for (address64 = (uint64_t*)(regionItcm[regionIdx][0]); (uint64_t)(address64) < (regionItcm[regionIdx][0] + regionItcm[regionIdx][1]); address64++)
        {
            *address64 = pattern64;
        }
    }

    for (uint32_t regionIdx = 0; regionIdx < 10; regionIdx++)
    {
        for (address32 = (uint32_t*)(regionDtcm[regionIdx][0]); (uint32_t)(address32) < (regionDtcm[regionIdx][0] + regionDtcm[regionIdx][1]); address32++)
        {
            *address32 = pattern32;
        }
    }
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief  Register and enable irq.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_EnableIrq(void)
{
#if (HW_SRAM_ECC_ENABLE == TRUE)
    if (HalApb_GetRevision() >= SOC_REV_B0)  // SoC Ax have TCM interrupt issues, only enable for SoC B0
    {
        MemEcc_EnableIdsIrq();
        MemEcc_EnableTcmIrq();
    }
#endif

#if (HW_DRAM_ECC_ENABLE == ENABLE)
    MemEcc_EnableDdrIrq();
#endif
}

//-----------------------------------------------------------------------------
/**
    @brief  One time initialization for memory ecc.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void MemEcc_OneTimeInit(void)
{
#if (HW_SRAM_ECC_ENABLE == TRUE)
    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    //Debug_Log(cLogCommon, cLogInfo, ("bit error --\n"));
    #if (LOADER  == DISABLE)
    smSram1bitErrorCnt = 0;
    smSram2bitErrorCnt = 0;
    #endif
    #endif

    HalCpu_EccErrorCheckingEnable(true, cInstructionTcm);
    HalCpuIntf_ClrEccErrorInfo(cInstructionTcm);

    HalCpu_EccErrorCheckingEnable(true, cDataTcm);
    HalCpuIntf_ClrEccErrorInfo(cDataTcm);

    #if (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    {
        if (HalApb_GetRevision() == SOC_REV_B0)
        {
            bool timeOut = false;
            uint32_t idsBlockBmp = 0;
            uint32_t idsBlockCount = 0;

            idsBlockBmp = 0x3FFFF;
            idsBlockCount = 0x11;

            // Temporary use HW_DDR_R8OTFDATA_ADDR
            // No need to clear buf before use because this region is cleared in loader.
            uint32_t* buf = (uint32_t *) (HW_DDR_R8OTFDATA_ADDR);

            MEM_COPY((void*)buf, (void*)HW_IDS_R8_ADDR, HW_IDS_SIZE);

            HalIds_EnableBlockMemoryEcc(idsBlockBmp, false);
            HalIds_EnableBlockMemoryEcc(idsBlockBmp, true);
            HalIds_ZeroizeBlockMemories(0u, idsBlockCount);

            Mrvl_WaitUntil((HalIds_IsZeroizeDone() == true), 5000 * 1000, &timeOut);
            if (timeOut)
            {
                Debug_Log(cLogCommon, cLogError,("IDS Zeronize timeout\n"));
            }

            MEM_COPY((void*)HW_IDS_R8_ADDR, (void*)buf, HW_IDS_SIZE);
        }
    }
    #endif

    //Debug_Log(cLogCommon, cLogInfo, ("Memory ECC init\n"));
#endif
}

void MemEcc_StoreTrainingData(void)
{
    FirmwareConfig_t* pFwCfg = FirmwareConfig_GetFirmwareConfigPtr(true);
    DED_TrainingData_t TrainingData;

    TrainingData.clock = HalClock_GetDdrClock();
    TrainingData.vendor = HalDram_GetVendor();
    TrainingData.size = pFwCfg->ddrInfo.size;
    TrainingData.timingmode = HalDram_GetTimingMode()+1;

    TrainingData.DPHY_QS0_DELAY = rDfi.dphyQs0DlyCtrl[0].all;
    TrainingData.DPHY_QS1_DELAY = rDfi.dphyQs0DlyCtrl[1].all;
    TrainingData.DPHY_QS2_DELAY = rDfi.dphyQs0DlyCtrl[2].all;
    TrainingData.DPHY_QS3_DELAY = rDfi.dphyQs0DlyCtrl[3].all;
    TrainingData.DPHY_QS4_DELAY = rDfi.dphyQs0DlyCtrl[4].all;

    TrainingData.DPHY_VERF_CTRL0 = rDfi.dphyVrefCtrl0.all;
    TrainingData.DPHY_VERF_CTRL3 = rDfi.dphyVrefCtrl3.all;
    TrainingData.DPHY_APB = rDfi.dphyApbCtrl0.all;

    TrainingData.DPHY_DLL0 = rDfi.dphyDll0Ctrl[0].all;
    TrainingData.DPHY_DLL1 = rDfi.dphyDll0Ctrl[1].all;
    TrainingData.DPHY_DLL2 = rDfi.dphyDll0Ctrl[2].all;
    TrainingData.DPHY_DLL3 = rDfi.dphyDll0Ctrl[3].all;
    TrainingData.DPHY_DLL4 = rDfi.dphyDll0Ctrl[4].all;
    
    for (uint32_t byte = 0; byte < MAX_BYTES + 1; byte++)
    {
        rDfi.dphyDqnByteSel.b.DQN_BYTE_SEL = byte;
        TrainingData.Byte_DQN_WDQ0[byte] = rDfi.dphyDqnWdq0Dly[0].all;
    }
    
    TrainingData.MSTR  = rUmctl2.mstr.all;
    TrainingData.INIT3 = rUmctl2.init3[0].all;
    TrainingData.INIT4 = rUmctl2.init3[1].all;
    TrainingData.INIT6 = rUmctl2.init6[0].all;
    TrainingData.DPHY_DQS_PAD_CTRL2 = rDfi.dphyDqPadCtrl2.all;
    TrainingData.DPHY_CK_PAD_CTRL2 = rDfi.dphyCkPadCtrl2.all;
    TrainingData.DPHY_ADCM_PAD_CTRL2 = rDfi.dphyAdcmPadCtrl2.all;
    TrainingData.DPHY_CK0_DELAY_CTRL = rDfi.dphyCk0DlyCtrl[0].all; 
    TRACELOG_RECORD_INFO(cTrDram2bitError, &TrainingData, sizeof(DED_TrainingData_t));
}