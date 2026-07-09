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
* @file MemoryEccM7.c
*
* The M7 Memory Ecc APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
MODULE_SECTION_DRAM

#include "HalCpu.h"
#include "Debug.h"
#include "MemoryEccM7.h"
#include "HalIrqNvic.h"
#include "HalCpuIfM7.h"
#include "HwConfig.h"
#include "SharedVarsSoc.h"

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
#define ITCM_BIT_ERR_SHIFT  (0)
#define D0TCM_BIT_ERR_SHIFT (8)
#define D1TCM_BIT_ERR_SHIFT (16)

#define BIT_ERR_MASK        (0x00000003)
#define One_BIT_ERR_MASK    (0x00000001)
#define Two_BIT_ERR_MASK    (0x00000002)

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                    *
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

void MemEcc_TcmIrqHandler(void)
{
    CoreId_t coreId = HalCpu_GetCoreId();
    uint32_t bitError = HalCpuIf_GetTcmEccErrorStatus(coreId);
    Debug_Log(cLogCommon, cLogInfo, ("MemEcc_TcmIrqHandler\n"));

    if ((bitError >> ITCM_BIT_ERR_SHIFT) & BIT_ERR_MASK) // ITCM
    {
        if ((bitError >> ITCM_BIT_ERR_SHIFT) & One_BIT_ERR_MASK) // Single bit error
        {
            smSram1bitErrorCnt++;
            Debug_Log(cLogCommon, cLogInfo, ("M7 ITCM 1-bit err, info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cInstructionTcm)));
        }
        else // Double bit error
        {
            smSram2bitErrorCnt++;
            //Debug_Log(cLogCommon, cLogInfo, ("M7 ITCM 2-bit error, error info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cInstructionTcm)));
            ASSERT(0);
        }

        HalCpuIf_ClrTcmEccErrorStatus(coreId, cInstructionTcm);
    }

    if ((bitError >> D0TCM_BIT_ERR_SHIFT) & BIT_ERR_MASK) // D0TCM
    {
        if ((bitError >> D0TCM_BIT_ERR_SHIFT) & One_BIT_ERR_MASK) // Single bit error
        {
            smSram1bitErrorCnt++;
            Debug_Log(cLogCommon, cLogInfo, ("M7 D0TCM 1-bit err, info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cM7DataTcm0)));
        }
        else // Double bit error
        {
            smSram2bitErrorCnt++;
            //Debug_Log(cLogCommon, cLogInfo, ("M7 D0TCM 2-bit err, info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cM7DataTcm0)));
            ASSERT(0);
        }

        HalCpuIf_ClrTcmEccErrorStatus(coreId, cM7DataTcm0);
    }

    if ((bitError >> D1TCM_BIT_ERR_SHIFT) & BIT_ERR_MASK) // D1TCM
    {
        if ((bitError >> D1TCM_BIT_ERR_SHIFT) & One_BIT_ERR_MASK) // Single bit error
        {
            smSram1bitErrorCnt++;
            Debug_Log(cLogCommon, cLogInfo, ("M7 D1TCM 1-bit err, info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cM7DataTcm1)));
        }
        else // Double bit error
        {
            smSram2bitErrorCnt++;
            //Debug_Log(cLogCommon, cLogInfo, ("M7 D1TCM 2-bit err, info = 0x%x\n", HalCpuIf_GetTcmEccErrorInfo(coreId, cM7DataTcm1)));
            ASSERT(0);
        }

        HalCpuIf_ClrTcmEccErrorStatus(coreId, cM7DataTcm1);
    }

    #if 0
    // Disable HW TCM ECC error injection
    if (HalCpuIf_CheckTcmEccErrorInjection(coreId) != 0)
    {
        HalCpuIf_TcmEccErrorInjection(coreId, cInstructionTcm, 0x0);
        HalCpuIf_TcmEccErrorInjection(coreId, cM7DataTcm0, 0x0);
        HalCpuIf_TcmEccErrorInjection(coreId, cM7DataTcm1, 0x0);
    }
    #endif

    //Debug_Log(cLogCommon, cLogInfo, ("TCM handler done. status = 0x%x\n", HalCpuIf_GetTcmEccErrorStatus(coreId)));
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
    HalIrqNvic_SetPriority(cIrqAxIpccInt2B0OneBitECC, cIrqPriorityLevel1);
    HalIrqNvic_Enable(cIrqAxIpccInt2B0OneBitECC);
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
    CoreId_t coreId = HalCpu_GetCoreId();

    // ITCM
    HalCpuIf_TcmReadModifyWriteEnable(TRUE, coreId, cInstructionTcm);
    HalCpuIf_TcmRetryEnable(TRUE, coreId, cInstructionTcm);
    HalCpu_EccErrorCheckingEnable(TRUE, cInstructionTcm);

    // DTCM
    HalCpu_EccErrorCheckingEnable(TRUE, cDataTcm);
    HalCpuIf_TcmReadModifyWriteEnable(TRUE, coreId, cDataTcm);
    HalCpuIf_TcmRetryEnable(TRUE, coreId, cDataTcm);

    HalCpuIf_ClrTcmEccErrorStatus(coreId, cInstructionTcm);
    HalCpuIf_ClrTcmEccErrorStatus(coreId, cM7DataTcm0);
    HalCpuIf_ClrTcmEccErrorStatus(coreId, cM7DataTcm1);

    MemEcc_EnableIrq();
#endif
}
