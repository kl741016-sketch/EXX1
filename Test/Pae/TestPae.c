// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
* @file TestPae.c
*
* The memory protect module test routines.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "SysTypes.h"
#include "Debug.h"
#include "HalPae.h"
#include "CharIo.h"
#include "HalCpu.h"
#include "MemIo.h"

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
    @brief  PAE module mapping page setup.

    @param[in]  pageId        PAE page index
    @param[in]  pageBaseAddr  the base address of a core address range to be remapped a new range space, aligned with 16MB
    @param[in]  pageSize      the PAE page window size, aligned with 16MB
    @param[in]  remapAddr     the 37-bit address is mapped physical address, aligned with 16MB

    @return     Error_t     returns a error code
                            cEcError: setup fail
                            cEcNoError: setup passed
**/
//-----------------------------------------------------------------------------
Error_t Test_PaePageSetup(PaePageId_t pageId, uint32_t pageBaseAddr, uint32_t pageSize, uint64_t remapAddr)
{
    if (pageBaseAddr >= remapAddr)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input page base address bigger than remap base address.\n"));

        return cEcError;
    }

    Error_t error;
    PaePageCore_t paeCore;

    ///< 1.Set up PAE page
    if (HalCpu_GetClusterId() == cCluster2)
    {
        paeCore = cPaeCore0;
    }
    else
    {
        paeCore = (PaePageCore_t)HalCpu_GetCoreId();
    }

    /// 1. Page setup
    HalCpu_InsertDataSynchronizationBarrier();

    error = HalPae_SetupPage(paeCore, pageId, pageBaseAddr, (pageBaseAddr + pageSize), remapAddr);
    if (error == cEcInvalidParameter)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: Input 'pageBaseAddr', 'remapAddr' and 'pageSize' are not aligned with 16MB.\n"));

        return cEcError;
    }

    ///< 2.Enable PAE page
    error = HalPae_PageEnable(paeCore, pageId, TRUE);
    if (error != cEcNoError)
    {
        Debug_Log(cLogCommon, cLogError, ("Error: command executes error.\n"));

        return cEcError;
    }
    HalCpu_InsertDataSynchronizationBarrier();

    Debug_Log(cLogCommon, cLogInfo, ("PAE page setup completely.\n"));

    return cEcNoError;
}
