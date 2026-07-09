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
#include "RegMcif.h"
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

#define TCM_ERR_STATUS_CLEAR                   (BIT(1) | BIT(0))  ///<  (2BIT_ERROR_CLEAR) | (1BIT_ERROR_CLEAR)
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
    //ClusterId_t clusterId   = HalCpu_GetClusterId();
    uint32_t    errorStatus = 0;

    //clusterId = HalCpu_GetClusterId();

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
    else
    {
        errorStatus = U32_MAX;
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
    //ClusterId_t clusterId;

    //clusterId = HalCpu_GetClusterId();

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
    else
    {
        //Do nothing
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get R8 TCM ECC error status

    @param[in]  none

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  Any ECC error (1bit or 2bit) on any RAM
                            Bit[8]:  Core 0 Fatal ECC error (2bit) on any RAM
                            Bit[9]:  Core 1 Fatal ECC error (2bit) on any RAM
                            Bit[10]: Core 2 Fatal ECC error (2bit) on any RAM
                            Bit[11]: Core 3 Fatal ECC error (2bit) on any RAM
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetEccErrorStatus(void)
{
    ClusterId_t clusterId = HalCpu_GetClusterId();

    return rCpuif[clusterId].cr8RamErrStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear R8 TCM ECC error status

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClearEccErrorStatus(void)
{
    ClusterId_t clusterId = HalCpu_GetClusterId();

    rCpuif[clusterId].cr8RamErrStatus.b.RAMERR = 1;
    rCpuif[clusterId].cr8RamErrStatus.b.FATALRAMERR = 0xF;
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error information

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error data value
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetM7TcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype)
{
    uint32_t errorStatus = 0;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7ItcmEccStatus1.all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7ItcmEccStatus2.all;
            }
            break;

        case cM7DataTcm0:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7D0tcmEccStatus1[0].all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7D0tcmEccStatus2[0].all;
            }
            break;

        case cM7DataTcm1:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7D0tcmEccStatus1[1].all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7D0tcmEccStatus2[1].all;
            }
            break;

        default:
            break;
    }

    return errorStatus;
}

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1

    @return     uint32_t    The TCM ECC error status
                            Bit[0]:  ITCM 1 bit error happens
                            Bit[1]:  ITCM 2 bit error happens
                            Bit[8]:  DTCM0 1 bit error happens
                            Bit[9]:  DTCM0 2 bit error happens
                            Bit[16]: DTCM1 1 bit error happens
                            Bit[17]: DTCM1 2 bit error happens
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetM7TcmEccErrorStatus(CoreId_t coreId)
{
    uint32_t errorStatus = 0;

    if (coreId == cCore0)
    {
        errorStatus = rMcif.mcifCm7TcmErrStatus1.all;
    }
    else
    {
        errorStatus = rMcif.mcifCm7TcmErrStatus2.all;
    }

    return errorStatus;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIntf_ClrM7TcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype)
{
    Error_t error = cEcNoError;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.ITCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.ITCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        case cM7DataTcm0:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.D0TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.D0TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        case cM7DataTcm1:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.D1TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.D1TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
