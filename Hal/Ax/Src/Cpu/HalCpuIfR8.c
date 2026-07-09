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
* @file HalCpuIfR8.c
*
* The CPU Interface module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegCpuIntf.h"
#include "HalCpuIfR8.h"
#include "HalCpu.h"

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
    @brief Cortex R8 Chapter 2.3.3 SoftReset Single Core Single module

    @param[in]  CoreId          Core ID within cluster
    @param[in]  ModuleId        Debug / WatchDog / ETM / Core

    @return     void
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SoftResetSingle(CoreId_t coreId, CpuIntfResetModule_t moduleId)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    if(clusterId < cCluster2)
    {
        // Write 0 to reset corresponding module
        BIT_CLR(rCpuif[clusterId].cortexr8Softreset.all, BIT((1 << (4 * moduleId)) << coreId));

        // Write 1 to release reset control
        BIT_SET(rCpuif[clusterId].cortexr8Softreset.all, BIT((1 << (4 * moduleId)) << coreId));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Chapter 2.3.3 SoftReset All Module (Besides Core module)

    @param[in]  N/A

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSoftResetAllModule(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();
    if(clusterId < cCluster2)
    {
        // Write 0 to reset corresponding module
        rCpuif[clusterId].cortexr8Softreset.all = 0x0000000F;

        // Write 1 to release reset control
        rCpuif[clusterId].cortexr8Softreset.all = 0x0000FFFF;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortLowAddress1 by current cluster

    @param[in]  none

    @return     Share Ram Abort Low Address 1
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortLowAddress1(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAbortLowAddress1;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortHighAddress1 by current cluster

    @param[in]  none

    @return     Share Ram Abort High Address 1
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortHighAddress1(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAbortHighAddress1;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortLowAddress2 by current cluster

    @param[in]  none

    @return     Share Ram Abort Low Address 2
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortLowAddress2(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAbortLowAddress2;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortHighAddress2 by current cluster

    @param[in]  none

    @return     Share Ram Abort High Address 2
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortHighAddress2(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAbortHighAddress2;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortSingleAddress by current cluster

    @param[in]  none

    @return     Share Ram Abort Single Address
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortSingleAddress(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAbortSingleAddress;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAxiRdwtabt by current cluster

    @param[in]  none

    @return     Share Ram Axi read write abort
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAxiRdwtabt(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAxiRdwtabt;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamAxiRdwtabt by current cluster

    @param[in]  none

    @return     Share Ram Axi read write abort
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamAxiRdwtabt(uint32_t value)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    rCpuif[clusterId].cortexr8SharedRamAxiRdwtabt = value;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAxiWait by current cluster

    @param[in]  none

    @return     Share Ram Axi wait
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAxiWait(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8SharedRamAxiWait;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamAxiWait by current cluster

    @param[in]  value

    @return     none
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamAxiWait(uint32_t value)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    rCpuif[clusterId].cortexr8SharedRamAxiWait = value;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamController by current cluster

    @param[in]  bits    Setting bits

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamController(uint32_t bits)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    BIT_SET(rCpuif[clusterId].cortexr8SharedRamController.all, BIT(bits));
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Clear cortexr8SharedRamController by current cluster

    @param[in]  bits    Setting bits

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrSharedRamController(uint32_t bits)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    BIT_CLR(rCpuif[clusterId].cortexr8SharedRamController.all, BIT(bits));
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8Status (Error Bank Empty) by current cluster

    @param[in]  none

    @return     Cortex R8 ECC Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamStatus(void)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cortexr8Status.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 set intrPolarity bit by group

    @param[in]  irqId 0 ~ 127

    @return     Cortex R8 Interrup Polarity by group
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetInterruptPolarity(uint32_t irqId)
{
    ClusterId_t clusterId;
    uint32_t    group, bits;

    clusterId = HalCpu_GetClusterId();
    group     = irqId / 32;
    bits      = irqId % 32;

    BIT_SET(rCpuif[clusterId].intrPolarity[group], BIT(bits));
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Clear intrPolarity bit by group

    @param[in]  irqId 0 ~ 127

    @return     Cortex R8 Interrup Polarity by group
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrInterruptPolarity(uint32_t irqId)
{
    ClusterId_t clusterId;
    uint32_t    group, bits;

    clusterId = HalCpu_GetClusterId();
    group     = irqId / 32;
    bits      = irqId % 32;

    BIT_CLR(rCpuif[clusterId].intrPolarity[group], BIT(bits));
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 chapter 4.3.19 ECC Error Register, Table 4-42 Error Status bit encoding

    @param[in]  ramType     cInstructionTcm(ITCM), cDataTcm(DTCM), cShareSram(SSRAM)

    @return     The RAM module(cInstructionTcm/cDataTcm/cShareSram) ECC error status
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetEccErrorInfo(TcmType_t ramType)
{
    ClusterId_t clusterId   = HalCpu_GetClusterId();
    uint32_t    errorStatus = 0;

    if(ramType == cInstructionTcm)
    {
        __asm volatile(
            "MRC p15, 0, %[errorStatus], c15, c5, 0      \n"
            : [errorStatus] "=r" (errorStatus)
        );
    }
    else if (ramType == cDataTcm)
    {
        __asm volatile(
            "MRC p15, 0, %[errorStatus], c15, c4, 0      \n"
            : [errorStatus] "=r" (errorStatus)
        );
    }
    else if(ramType == cShareSram)
    {
        errorStatus = rCpuif[clusterId].eccErrStatus.all;
    }
    
    return errorStatus;
}

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 chapter 4.3.19 ECC Error Register, Table 4-42 Error Status bit encoding

    @param[in]  ramType     cInstructionTcm(ITCM), cDataTcm(DTCM), cShareSram(SSRAM)

    @return     The RAM module(cInstructionTcm/cDataTcm/cShareSram) ECC error status
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrEccErrorInfo(TcmType_t ramType)
{
    ClusterId_t clusterId;

    clusterId = HalCpu_GetClusterId();

    if(ramType == cInstructionTcm)
    {
        __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MOV     r0, #0                     \n"
        "DSB                                \n"
        "MCR     p15, 0, r0, c15, c5, 0     \n"     ///< clear itcm
        );
    }
    else if (ramType == cDataTcm)
    {
        __asm volatile(
        ".eabi_attribute   Tag_ABI_align_preserved, 1   \n"
        ".balign 4                                      \n"
        ".arm                                           \n"

        "MOV     r0, #0                     \n"
        "DSB                                \n"
        "MCR     p15, 0, r0, c15, c4, 0     \n"     ///< clear dtcm
        );
    }
    else if (ramType == cShareSram)
    {
        rCpuif[clusterId].eccErrStatus.all = 3; // (W1C) Write 1 Clear
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
