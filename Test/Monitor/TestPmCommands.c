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
* @file TestPmCommands.c
*
* The power management test monitor command source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ModuleSectionFast.h"
#include "ErrorCodes.h"
#include "HalTimer.h"
#include "HalPm.h"
#include "Debug.h"
#include "Monitor.h"
#include "HostPm.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/
char CmdPmTestHelper[] = "Power Management Test Cases";
char CmdPmTestUsage[] = "Usage:  \r\n";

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
static void CmdPmTestCase(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[]);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
const MonCmdTbl_t monTestPmCmdList[] =
{
    { "PM",     CmdPmTestHelper, CmdPmTestUsage,    1,  ON,     OFF,   CmdPmTestCase},

    /// The last line (DON'T CHANGE BELOW).
    { "",       "",              "",                0,  OFF,    OFF,   NULL         }
};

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

//----------------------------------------------------------------------------------
/**
    @brief  Power Management Test Case handler.\n

    @param[in]  pCmdStr     Command string buffer pointer
    @param[in]  argc        Argument count if auto-decode is enabled
    @param[in]  argv        Argument values if auto-decode is enabled
                            argv[0] : nMode
                            argv[1] : nOption

    @return     void
**/
//----------------------------------------------------------------------------------
static void CmdPmTestCase(Cstr_t pCmdStr, uint32_t argc, const uint32_t argv[])
{
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
    DevicePowerMode_t powerMode;
#endif
#if (PM_DEVICE_DEEP_POWER_DOWN == FEATURE_SUPPORTED)
    Error_t result = cEcNoError;
#endif

    Debug_Log(cLogMonitor, cLogInfo, ("The Pm Test Case = %d %d\n", argv[0], argv[1]));
    HalTimer_DelayMsec(10);

#if (_HOST_ != HOST_NONE)
    switch (argv[0])
    {
#if (PM_IDLE_STATE_POWER_DOWN == FEATURE_SUPPORTED)
        case 1:
            /// Basic power down mode
            Debug_Log(cLogPowerManager, cLogInfo, ("[S2] enter.\n"));
            HalTimer_DelayMsec(2);

            powerMode = cDevicePmSleep0 + (argv[1] < 3 ? argv[1]:2);
            result = HostPm_SetNonOperationalPowerMode(powerMode);

            Debug_Log(cLogPowerManager, cLogInfo, ("[S2] exit %s.\n", result == cEcNoError ? "Ok":"error"));
            break;
#endif
        case 2:
#if (PM_DEVICE_DEEP_POWER_DOWN == FEATURE_SUPPORTED)
            /// Deep power down mode
            Debug_Log(cLogPowerManager, cLogInfo, ("[DP] enter.\n"));
            HalTimer_DelayMsec(2);

            result = HostPm_SetNonOperationalPowerMode(cDevicePmDeepSleep);

            Debug_Log(cLogPowerManager, cLogInfo, ("[DP] exit %s.\n", result == cEcNoError ? "Ok":"error"));
#endif
            break;

        case 3:
            /// Enter basis power down mode on idle task
            break;

        case 4:
            /// Enter S3 power down mode on idle task
            break;

        default:
            break;
    }

    /// Wait for UART log output.
    HalTimer_DelayUsec(2000);
#endif
}
