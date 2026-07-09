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
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
/***********************************************************************************
*
* @file HalPae.h
*
* The PAE module APIs header file.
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
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalCpu.h"

/***********************************************************************************
*                                                                                  *
* Public Constant Definitions                                                      *
*                                                                                  *
***********************************************************************************/
#define DRAM_32GB_END_ADDRESS               (0x1800000000)
#define DRAM_16GB_END_ADDRESS               (0x1400000000)
#define DRAM_8GB_END_ADDRESS                (0x1200000000)
#define DRAM_PAE_SOC_START_ADDRESS          (0xA0000000)
#define DRAM_PAE_SOC_FOR32GB_START_ADDRESS  (0x60000000)
#define DRAM_PAE_SOC_END_ADDRESS            (0xE0000000)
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
/// @brief The definition of core selection for PAE page
typedef enum
{
    cPaeCore0 = 0,    ///< R8 core0 and M7 cores
    cPaeCore1,
    cPaeCore2,
    cPaeCore3,
    cPaeR8Acp         ///< R8 ACP port
}  PaePageCore_t;

/// @brief PAE page index definition
typedef enum
{
    cPaePage0 = 0,
    cPaePage1,
    cPaePage2,
    cPaePage3,
    cPaePage4,
    cPaePage5,
    cPaePage6,
    cPaePage7,
    cPaePage8,
    cPaePage9,
    cPaePage10,
    cPaePage11,
    cPaePage12,
    cPaePage13,
    cPaePage14,
    cPaePage15,
    cPaePageEnd,
} PaePageId_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Determine whether the specified PAE page is occupied by the core in the current CPU cluster.

    @param[in]  pageId    the index of PAE page

    @return     bool      TRUE: specified page is occupied or enabled
                          FALSE: specified page is not occupied or enabled
**/
//-----------------------------------------------------------------------------
bool HalPae_IsPageEnable(PaePageId_t pageId);

//-----------------------------------------------------------------------------
/**
    @brief Set up a PAE page.

    @param[in]  paeCore     Specify the PAE page to be valid for access to a core or ACP port, two M7 cores are 'cM7core'
    @param[in]  pageId      PAE page index
    @param[in]  startAddr   the start address of a core address range(top 8 bits) to be remapped a new address,
                            the address is 16MB alignment
                            for example:
                                startAddr = 0x40xxxxxx, physical start address is 0x40000000
    @param[in]  endAddr     the end address of a core address range(top 8 bits) to be remapped a new address,
                            the address is 16MB alignment and bigger than start address
    @param[in]  remapAddr   the 37-bit address is mapped physical address, aligned with 16MB

    @return     Error_t    cEcNoError: set up success
                           cEcInvalidParameter: inputed address not aligned with 16MB
**/
//-----------------------------------------------------------------------------
Error_t HalPae_SetupPage(PaePageCore_t paeCore, PaePageId_t pageId, uint32_t startAddr, uint32_t endAddr, uint64_t remapAddr);

//-----------------------------------------------------------------------------
/**
    @brief Enable a PAE page to be valid for the specified core of current cluster.
           Note: before calling this API, you should call "HalPae_SetupPage"

    @param[in]  paeCore   select a core or ACP of current cluster to be valid to specified PAE page
    @param[in]  pageId    the index of PAE page
    @param[in]  enable    TRUE: enable this page for specified core
                          FALSE: disable this page for specified core

    @return     Error_t   cEcError: before enabling, not setup specified page by calling "HalPae_SetupPage"
                          cEcInvalidParameter: 1. setting up core is not core0 when input coreId is 'cPaeR8Acp'
                                               2. setting up cluster is cluster2 when input coreId is 'cPaeR8Acp'
                          cEcNoError: enable/disable success
**/
//-----------------------------------------------------------------------------
Error_t HalPae_PageEnable(PaePageCore_t paeCore, PaePageId_t pageId, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Enable interrupt due to PAE page setup incorrectly.
           Note: each CPU cluster corresponds to a PAE, each M7 core corresponds to a PAE, If you need to enable interrupts
                 for each CPU, you need a core of each cluster to enable interrupts

    @param     enable    TRUE: enable interrupt when access lead to 2 or more matching from one CPU address
                         FALSE: disable interrupt

    @return    void
**/
//-----------------------------------------------------------------------------
void HalPae_EnablePaeInt(bool enable);

//-----------------------------------------------------------------------------
/**
    @brief  Determine whether there is an error access when core's accessing leads to 2
            or more matching from one CPU address.

    @param[in]  void

    @return     bool        TRUE: firmware setup the PAE page registers incorrectly
                            FALSE: firmware setup the PAE page registers correctly
**/
//-----------------------------------------------------------------------------
bool HalPae_IsErrorStatus(void);

//-----------------------------------------------------------------------------
/**
    @brief Clear PAE pending interrupt.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void HalPae_ClearIntStatus(void);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/

#ifdef __cplusplus
}
#endif
