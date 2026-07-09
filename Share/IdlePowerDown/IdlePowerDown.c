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
* @file IdlePowerDown.c
*
* The IdlePowerDown module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "BuildCommon.h"
#include "SharedVarsSoc.h"
#include "IdlePowerDown.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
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
void PowerDown_CoreIdleEntry(void)
{
    if (smIdlePwrDnRdy[CPU_FUNC_EXTRA_MAIN])
    {
        smIdlePwrDn[_CPU_FUNC_] = true;
        smIdlePwrDnRdy[_CPU_FUNC_] = true;
    }
    else
    {
        smIdlePwrDnRdy[_CPU_FUNC_] = true;
    }
}

void PowerDown_FunctionDisable(void)
{
    smIdlePwrDnDisable = true;
    D_PRINTF("PD disabled\n");
}

void PowerDown_FunctionEnable(void)
{
    smIdlePwrDnDisable = false;
    D_PRINTF("PD enabled\n");
}

