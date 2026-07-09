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
* @file FclLibFctInit.c
*
* <Middle Layer Initialization of FCT>
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "AutoInit.h"
#include "HalCpu.h"
#include "NandPkg.h"
#include "RegBds.h"
#include "RegFct.h"
#include "MediaTest.h"

#if (LOADER  == DISABLE)
#include "MediaIpc.h"
#endif

#include "Media.h"

#include "FclLibDsm.h"
#include "FclLibEcu.h"
#include "FclLibBds.h"
#include "FclLibFctInit.h"
#include "FclMgr.h"
#include "Cpu.h"
#include "FirmwareConfig.h"
#include "SharedVarsSoc.h"
/***********************************************************************************
*                                                                                  *
* Constant Definitions                                                             *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Macros Definitions                                                               *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Proto-type Definitions                                          *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Data declaration: Private or Public                                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Data Proto-type Without Header Include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported Function Proto-type Without Header Include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
void FclLibFctInit(void)
{
    bool bTimeout = false;
    // Initialize IPCC Queues on each Backend core

    #if(LOADER == DISABLE)
    MediaIpc_InitQueue();
    SET_INIT_BMP(cInitBmpMediaIpc);
    #endif

    #if (LOADER == DISABLE)
    // Soft Reset FCT
    FclLib_FctSoftReset();
    SET_INIT_BMP(cInitBmpMediaFctSoftReset);
    #endif

    //wait until IPCC is enabled
    #if (LOADER == DISABLE)
    do
    {
        Mrvl_WaitUntil((HalIpcc_IsEnabled()), 5000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogError, ("IPCC init Timeout\n"));
            SharedVarsSoc_Dump();
        }
    } while (bTimeout);
    #endif

    // DSM Initialization
    FclLib_DsmInit();
    SET_INIT_BMP(cInitBmpMediaDsmInit);

    // Initialize DSM Queues on each Backend Core
    BEGIN_MULTI_CS(cSpinLockMediaInit)
    FclLib_DsmInitQueue();
    END_MULTI_CS(cSpinLockMediaInit)
    SET_INIT_BMP(cInitBmpMediaDsmInitQueue);

    #if (LOADER == DISABLE)
    FclFctIntrInit();
    SET_INIT_BMP(cInitBmpMediaFclFctInt);
    #endif

    // NFID Initialization
    FclLib_NfidInit();
    SET_INIT_BMP(cInitBmpMediaNfid);

    // ECU AU format Initialization
    FclLib_EcuInit();
    SET_INIT_BMP(cInitBmpMediaECU);

    // FLC Initialization
    FclLib_FlcInit();
    SET_INIT_BMP(cInitBmpMediaFclLib_Flc);

    // BDS Initialization
    FclLib_BdsInit();
    SET_INIT_BMP(cInitBmpMediaFclLib_Bds);

    // FCT Initialization
    FclLib_FctInit();
    SET_INIT_BMP(cInitBmpMediaFclLib_Fct);

    // Init Descriptor
    NandPkg_DescOneTimeInit();
    SET_INIT_BMP(cInitBmpMediaNandPkg_Desc);

    // Nand Discover and set up Flow
    FclLib_NandPkgInit();
}
