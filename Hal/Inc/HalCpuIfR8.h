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
* @file HalCpuIfR8.h
*
* The CPU Interface module APIs header file.
*
***********************************************************************************/
#pragma once

#ifdef __cplusplus
extern "C"
{
#endif
/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalCpu.h"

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

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
// @brief  CPU Interface reset types
typedef enum
{
    cCore = 0,              ///< CPU Core
    cETM,                   ///< CPU ETM
    cWatchDog,              ///< CPU WatchDog
    cDebug                  ///< CPU Debug
} CpuIntfResetModule_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Chapter 2.3.3 SoftReset Single Core Single module

    @param[in]  CoreId      Core ID within cluster
    @param[in]  ModuleId    Debug / WatchDog / ETM / Core

    @return     void
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SoftResetSingle(CoreId_t coreId, CpuIntfResetModule_t moduleId);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Chapter 2.3.3 SoftReset All Module (Besides Core module)

    @param[in]  clusterId       cluster ID

    @return     N/A
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSoftResetAllModule(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortLowAddress1 by current cluster

    @param[in]  none

    @return     Share Ram Abort Low Address 1
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortLowAddress1(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortHighAddress1 by current cluster

    @param[in]  none

    @return     Share Ram Abort High Address 1
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortHighAddress1(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortLowAddress2 by current cluster

    @param[in]  none

    @return     Share Ram Abort Low Address 2
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortLowAddress2(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortHighAddress2 by current cluster

    @param[in]  none

    @return     Share Ram Abort High Address 2
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortHighAddress2(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAbortSingleAddress by current cluster

    @param[in]  none

    @return     Share Ram Abort Single Address
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAbortSingleAddress(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAxiRdwtabt by current cluster

    @param[in]  none

    @return     Share Ram Axi read write abort
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAxiRdwtabt(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamAxiRdwtabt by current cluster

    @param[in]  value

    @return     none
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamAxiRdwtabt(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8SharedRamAxiWait by current cluster

    @param[in]  none

    @return     Share Ram Axi wait
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamAxiWait(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamAxiWait by current cluster

    @param[in]  none

    @return     Share Ram Axi wait
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamAxiWait(uint32_t value);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Set cortexr8SharedRamController by current cluster

    @param[in]  bits    Setting bits

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetSharedRamController(uint32_t bits);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Clear cortexr8SharedRamController by current cluster

    @param[in]  bits    Setting bits

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrSharedRamController(uint32_t bits);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 get cortexr8Status (Error Bank Empty) by current cluster

    @param[in]  none

    @return     Cortex R8 ECC Error Status
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetSharedRamStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 set intrPolarity bit by group

    @param[in]  irqId 0 ~ 127

    @return     Cortex R8 Interrup Polarity by group
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_SetInterruptPolarity(uint32_t intrPolarity);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 Clear intrPolarity bit by group

    @param[in]  irqId 0 ~ 127

    @return     Cortex R8 Interrup Polarity by group
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrInterruptPolarity(uint32_t intrPolarity);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 chapter 4.3.18 ECC Access Register, Table 4-38 Ram Access ECC Register (RAECCR) [6:0]

    @param[in]  ramType     cInstructionTcm(ITCM), cDataTcm(DTCM), cShareSram(SSRAM)

    @return     The RAM module(cInstructionTcm/cDataTcm/cShareSram) ECC error data value
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetEccErrorInfo(TcmType_t ramType);

//-----------------------------------------------------------------------------
/**
    @brief Cortex R8 chapter 4.3.19 ECC Error Register, Table 4-42 Error Status bit encoding

    @param[in]  ramType     cInstructionTcm(ITCM), cDataTcm(DTCM), cShareSram(SSRAM)

    @return     The RAM module(cInstructionTcm/cDataTcm/cShareSram) ECC error status
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClrEccErrorInfo(TcmType_t ramType);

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
uint32_t HalCpuIntf_GetEccErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear R8 TCM ECC error status

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_ClearEccErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Get M7 TCM ECC error information

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     uint32_t    The TCM module(cInstructionTcm/cM7DataTcm0/cM7DataTcm1) ECC error data value
**/
//-----------------------------------------------------------------------------
uint32_t HalCpuIntf_GetM7TcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype);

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
uint32_t HalCpuIntf_GetM7TcmEccErrorStatus(CoreId_t coreId);

//-----------------------------------------------------------------------------
/**
    @brief Clear M7 TCM ECC error status

    @param[in]  coreId      Select M7 Core 0 / Core 1
    @param[in]  tcmtype     cInstructionTcm(ITCM), cM7DataTcm0(DTCM0), cM7DataTcm1(DTCM1)

    @return     Error_t     cEcNoError: Clear TCM ECC error successfully.
                            cEcInvalidParameter: Invalid input parameter
**/
//-----------------------------------------------------------------------------
Error_t HalCpuIntf_ClrM7TcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype);

//-----------------------------------------------------------------------------
/**
    @brief B0 HW functional datasheet chapter C.1.2.3 warm reset poll sleeping status by current cluster

    @param[in]  none

    @return     None
**/
//-----------------------------------------------------------------------------
void HalCpuIntf_PollWarmResetSleepingStatus(void);

#ifdef __cplusplus
}
#endif
