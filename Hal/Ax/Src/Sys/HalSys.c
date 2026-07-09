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
* @file HalSys.c
*
* System Hardware & CPU Init Source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildPkg.h"
#include "MemorySection.h"

MODULE_SECTION_IDS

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
    Get a boot mode

    @param  void

    @return boot mode
**/
//-----------------------------------------------------------------------------
InitBootMode_t HalSys_GetInitBootMode(void)
{
    return cInitBootCold;
}

//-----------------------------------------------------------------------------
/**
    HAL pre-one time initialization before main() called.

    @param[in]  initMode        initialization mode

    @return error code
**/
//-----------------------------------------------------------------------------
Error_t HalSys_OneTimeInit(InitBootMode_t initMode)
{
    #if   (_CPU_FUNC_ == CPU_FUNC_HOST_MAIN)
    #elif (_CPU_FUNC_ == CPU_FUNC_DATA1_MAIN)
    #elif (_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN)
    #elif (_CPU_FUNC_ == CPU_FUNC_ADMIN_MAIN)
    #elif (_CPU_FUNC_ == CPU_FUNC_EXTRA_MAIN)
    #endif

    return(cEcNoError);
}
