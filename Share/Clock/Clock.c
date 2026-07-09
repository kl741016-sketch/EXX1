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
* @file Clock.c
*
* The Clock module source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "Clock.h"
#include "MrvlGen.h"
#include "Debug.h"
#include "HalApb.h"
#include "MemorySection.h"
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

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief One-time initialization of clock.

    @param[in]  void

    @return     void
**/
//-----------------------------------------------------------------------------
void Clock_OneTimeInit(void)
{
    Debug_Log(cLogClock, cLogDebug, ("PLL clock one-time initialization.\n"));

    if (HW_TYPE == HW_TYPE_SOC)
    {
        /// Clock Hal layer init.
        HalClock_OneTimeInit(OSC_FREQ_MHZ);

        /// Set DDR clock
        HalClock_SetDdrClock(cDdrClockFreq600Mhz);

        /// Set R8 clock
        if (HalApb_GetRevision() >= SOC_REV_B0)
        {
            HalClock_SetR8Clock(cR8ClockFreq1200MhzB0);
        }
        else
        {
            HalClock_SetR8Clock(cR8ClockFreq1000Mhz);
        }

        /// Set SysAxi clock
        HalClock_SetSysClock(cSysClockFreq600Mhz);

        /// Set Flash clock(NAND PHY clock)
        HalClock_SetNandPhyClock(cNandPhyClockFreq800Mhz);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief check if Pcie REFCLK# is set

    @param[in]  portId                     Pcie port index

    @return     Error code                 cEcNoError:REFCLK# set successfully
                                           cEcTimeOut:REFCLK# not set
**/
//-----------------------------------------------------------------------------
Error_t Clock_CheckPcieRefClkReady(PciePort_t portId)
{
    Error_t error = cEcNoError;
    const uint32_t timeOutUsec = 100 * 1000;//100ms
    bool timeOut;

    Mrvl_WaitUntil(HalClock_IsPcieRefCkRdy(portId), timeOutUsec, &timeOut);
    if (timeOut)
    {
        Debug_Log(cLogHost, cLogError, ("Wait Port %d Ref clk Timeout\n", portId));
        return cEcTimeOut;
    }

    return error;
}

void Clock_DumpClockFreq(void)
{
    /*
        PBGA => DDR
        PBGB => R8, ECC, coreSight
        PBGC => R8, trace, bcm, dsm, mcu, ldpc, nvme, pciaxi, systemaxi, uart, timer
        PBGD => NandPhy
    */
    Debug_Log(cLogMonitor, cLogInfo, ("clock Unit:Mhz\n"));
    Debug_Log(cLogMonitor, cLogInfo, ("PBGA  | 3200/%d\n", GetPllFreq(cClockTbgA)));
    Debug_Log(cLogMonitor, cLogInfo, ("PBGB  | 1000/%d\n", GetPllFreq(cClockTbgB)));
    Debug_Log(cLogMonitor, cLogInfo, ("PBGC  | 1200/%d\n", GetPllFreq(cClockTbgC)));
    Debug_Log(cLogMonitor, cLogInfo, ("PBGD  | 2400/%d\n", GetPllFreq(cClockTbgD)));
    Debug_Log(cLogMonitor, cLogInfo, ("OSC   | 40/%d\n",   GetPllFreq(cClockOsc)));

    Debug_Log(cLogMonitor, cLogInfo, ("DDR   | 3200/%d\n", HalClock_GetDdrClock()));

    if (HalApb_GetRevision() >= SOC_REV_B0)
    {
        Debug_Log(cLogMonitor, cLogInfo, ("R8C0  | 1200/%d\n", HalClock_GetR8Cluster0Clock()));
        Debug_Log(cLogMonitor, cLogInfo, ("R8C1  | 1200/%d\n", HalClock_GetR8Cluster1Clock()));
    }
    else
    {
        Debug_Log(cLogMonitor, cLogInfo, ("R8C0  | 1000/%d\n", HalClock_GetR8Cluster0Clock()));
        Debug_Log(cLogMonitor, cLogInfo, ("R8C1  | 1000/%d\n", HalClock_GetR8Cluster1Clock()));
    }

    //Debug_Log(cLogMonitor, cLogInfo, ("ECC  | 500/%d\n", ));
    //Debug_Log(cLogMonitor, cLogInfo, ("DSM  | 400/%d\n", ));
    //Debug_Log(cLogMonitor, cLogInfo, ("MCU  | 400/%d\n", ));
    //Debug_Log(cLogMonitor, cLogInfo, ("LDPC | 600/%d\n", ));
    Debug_Log(cLogMonitor, cLogInfo, ("Nvme  | 600/%d\n", HalClock_GetNvmeClock()));
    //Debug_Log(cLogMonitor, cLogInfo, ("PCIAXI| 600/%d\n", ));
    Debug_Log(cLogMonitor, cLogInfo, ("SysAxi| 600/%d\n", HalClock_GetSysClock()));
    Debug_Log(cLogMonitor, cLogInfo, ("Uart  | 600/%d\n", HalClock_GetUartClock()));
    Debug_Log(cLogMonitor, cLogInfo, ("Timer | 300/%d\n", HalClock_GetTimerClock()/MHZ));
    //Debug_Log(cLogMonitor, cLogInfo, ("NANDPHY| 2400/%d\n", ));
}

