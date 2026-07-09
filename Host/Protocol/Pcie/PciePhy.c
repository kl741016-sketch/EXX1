//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file Pcie.c
//! @brief Pcie modules source file
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "MrvlGen.h"
#include "HalApb.h"
#include "HalPcieIrq.h"
#include "HalTimer.h"
#include "HalClock.h"
#include "Clock.h"
#include "Timer.h"
#include "Pcie.h"
#include "PciePhy.h"
#include "Debug.h"
#include "SharedVarsSoc.h"
//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
uint32_t IsPerstHighLevelStatusSet(PciePort_t portId);
static Error_t Enhance_CheckPerstReady(PciePort_t portId);
static Error_t CheckPerstReady(PciePort_t portId);
static Error_t CheckPerstLow(PciePort_t portId);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Pcie Phy init

    @param[in]    void

    @return       void
**/
//-----------------------------------------------------------------------------
void Pcie_PhyOneTimeInit(void)
{
    if(smPerstCheck)
    {
        bool bTimeout = FALSE;
        Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_ADMIN_MAIN), cInitBmpAdmPcieInt)), 160000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogInfo, ("Admin Pcie Init Timeout\n"));
        }
        bTimeout = FALSE;
        Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraMIDone)), 160000 * 1000, &bTimeout);
        if (bTimeout)
        {
            Debug_Log(cLogCommon, cLogInfo, ("Extra MI Init Timeout\n"));
        }
        return;
    }
    if (HW_TYPE == HW_TYPE_SOC)
    {
        PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
        PciePhyImageAttr_t PciePhyImageAttr;
        Error_t error = cEcNoError;

        Debug_Log(cLogHost, cLogInfo, ("Pcie port type is %s.\n", (pciePortType == cPcieSinglePort)? "Single Port":"Dual Port"));
        Debug_Log(cLogCommon, cLogInfo, ("pcie one time init\n"));

        PciePhyImageAttr.pcieImageContext[cPciePhyMcuFw] = (void* )gPciePhyMcuFw;
        PciePhyImageAttr.pcieImageContext[cPciePhyCommonXData] = (void* )gPciePhyCommonXData;
        PciePhyImageAttr.pcieImageContext[cPciePhyLaneXData] = (void* )gPciePhyLaneXData;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyMcuFw] = PCIE_PHY_MCU_FW_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyCommonXData] = PCIE_PHY_COMMON_XDATA_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyLaneXData] = PCIE_PHY_LANE_XDATA_SIZE;
        PciePhyImageAttr.pciePortType = pciePortType;
        PciePhyImageAttr.downloadFailRetryNum = 2;

        //For A1 it is enabled by hardware default
        
        #if 0
        if(HalApb_GetRevision() == SOC_REV_A0)
        {
            //Enable REFCLK#0 and REFCLK#1 check
            HalClock_ConfigPcieRefClock(cPciePort0);
            if (pciePortType == cPcieDualPort)
            {
                HalClock_ConfigPcieRefClock(cPciePort1);
            }
        }
        #endif

        //1.Check Pcie PERST# in
    #if (!CHK_FW_TYPE(FW_AGING))
        error = Clock_CheckPcieRefClkReady(cPciePort0);
        if (error!=cEcNoError)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie #%d phy reinitial fail by ref clock not exist\n", cPciePort0));
            return;
        }
        Debug_Log(cLogHost, cLogInfo, ("ref clock pass .\n"));

        error = CheckPerstReady(cPciePort0);
        if (error != cEcNoError)
        {
            return;
        }
        smPerstCheck = TRUE;
    #endif

        /*if (pciePortType == cPcieDualPort)
        {
            error = CheckPerstReady(cPciePort1);
            if (error != cEcNoError)
            {
                return;
            }
        }*/

    //    error = Clock_CheckPcieRefClkReady(cPciePort0);
    //    if (error != cEcNoError)
    //    {
    //        return;
    //    }

    //    if (pciePortType == cPcieDualPort)
    //    {
    //        error = Clock_CheckPcieRefClkReady(cPciePort1);
    //        if (error != cEcNoError)
    //        {
    //            return;
    //        }
    //    }

        HalPcie_PhySetupRefClk(cPciePort0);

        HalClock_PcieColdReset(cPciePort0);
        if (pciePortType == cPcieDualPort)
        {
            HalClock_PcieColdReset(cPciePort1);
        }

        HalPcie_PhyEnablePerstFwReset(TRUE, cPciePort0);

        //2.Initialize Pcie Phy
        if ((error = HalPcie_PhyOneTimeInit(&PciePhyImageAttr)) != cEcNoError)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie init fail.\n"));
        }
    #if (CHK_FW_TYPE(FW_AGING))
        error = CheckPerstReady(cPciePort0);
        if (error != cEcNoError)
        {
            return;
        }
    #endif
    }

    bool bTimeout = FALSE;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_ADMIN_MAIN), cInitBmpAdmPcieInt)), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Admin Pcie Init Timeout\n"));
    }
    bTimeout = FALSE;
    Mrvl_WaitUntil((CHK_INIT_BMP((CPU_FUNC_EXTRA_MAIN), cInitBmpExtraMIDone)), 160000 * 1000, &bTimeout);
    if (bTimeout)
    {
        Debug_Log(cLogCommon, cLogInfo, ("Extra MI Init Timeout\n"));
    }
    HalPcie_LinkStartLinkTraining(0);
    Debug_Log(cLogHost, cLogInfo, ("Pcie init Done.\n"));
}

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief Pcie Phy init

    @param[in]    void

    @return       void
**/
//-----------------------------------------------------------------------------
void Pcie_Enhance_PhyOneTimeInit(void)
{
    if (HW_TYPE == HW_TYPE_SOC)
    {
        PciePortType_t pciePortType = HalApb_GetGpioLatchInputValue(cPin7);
        PciePhyImageAttr_t PciePhyImageAttr;
        Error_t error = cEcNoError;

        Debug_Log(cLogHost, cLogInfo, ("Pcie port type is %s.\n", (pciePortType == cPcieSinglePort)? "Single Port":"Dual Port"));
        Debug_Log(cLogCommon, cLogInfo, ("Enhance pcie one time init\n"));

        PciePhyImageAttr.pcieImageContext[cPciePhyMcuFw] = (void* )gPciePhyMcuFw;
        PciePhyImageAttr.pcieImageContext[cPciePhyCommonXData] = (void* )gPciePhyCommonXData;
        PciePhyImageAttr.pcieImageContext[cPciePhyLaneXData] = (void* )gPciePhyLaneXData;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyMcuFw] = PCIE_PHY_MCU_FW_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyCommonXData] = PCIE_PHY_COMMON_XDATA_SIZE;
        PciePhyImageAttr.imageSizeInDwd[cPciePhyLaneXData] = PCIE_PHY_LANE_XDATA_SIZE;
        PciePhyImageAttr.pciePortType = pciePortType;
        PciePhyImageAttr.downloadFailRetryNum = 2;

        //1.Check Pcie PERST# in
        error = Clock_CheckPcieRefClkReady(cPciePort0);
        if (error!=cEcNoError)
        {
            Debug_Log(cLogHost, cLogError, ("Enhance Pcie #%d phy reinitial fail by ref clock not exist\n", cPciePort0));
            return;
        }
        Debug_Log(cLogHost, cLogInfo, ("ref clock pass .\n"));

        error = Enhance_CheckPerstReady(cPciePort0);
        if (error != cEcNoError)
        {
            return;
        }

        HalPcie_PhySetupRefClk(cPciePort0);

        HalClock_PcieColdReset(cPciePort0);
        if (pciePortType == cPcieDualPort)
        {
            HalClock_PcieColdReset(cPciePort1);
        }

        HalPcie_PhyEnablePerstFwReset(TRUE, cPciePort0);

        //2.Initialize Pcie Phy
        if ((error = HalPcie_PhyOneTimeInit(&PciePhyImageAttr)) != cEcNoError)
        {
            Debug_Log(cLogHost, cLogError, ("Pcie init fail.\n"));
        }
        
        HalPcie_LinkStartLinkTraining(0);
        Debug_Log(cLogHost, cLogError, ("Enhance Pcie LTSSM done.\n"));
        smPerstCheck = TRUE;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief check if PERST# High level status set

    @param[in]  portId                     Pcie port index

    @return     PERST# High Level signal   1:PERST# High Level status set
                                           0:PERST# High Level status set
**/
//-----------------------------------------------------------------------------
uint32_t IsPerstHighLevelStatusSet(PciePort_t portId)
{
    PciePerstInterrupt_t perstIntrStatus;
    uint32_t perstHighLevel;

    perstIntrStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
    perstHighLevel = (portId == cPciePort0)? perstIntrStatus.b.Perst0LevelHigh : perstIntrStatus.b.Perst1LevelHigh;
    Debug_Log(cLogCommon, cLogInfo, ("[Bert] low high %d ~\n",perstHighLevel));

    return perstHighLevel;
}

//-----------------------------------------------------------------------------
/**
    @brief check if PERST# in

    @param[in]  portId          Pcie port index

    @return     Error_t         cEcNoError   Pcie phy successfully init
                                cEcTimeOut   PERST signal not in
**/
//-----------------------------------------------------------------------------
static Error_t CheckPerstReady(PciePort_t portId)
{
    Error_t error = cEcNoError;

    const uint32_t timeOutUsec = 5000 * 1000;//50*100ms = 5s
    bool timeOut;

    //TODO : Perst handle check sdk 6.3
    Mrvl_WaitUntil(IsPerstHighLevelStatusSet(portId), timeOutUsec, &timeOut);
    if(timeOut)
    {
        Debug_Log(cLogHost, cLogError,("Wait PERST# High Level Timeout\n"));
        return cEcTimeOut;
    }

//    Mrvl_WaitUntil(HalClock_IsPcieRefCkRdy(portId), timeOutUsec, &timeOut);
//    if (timeOut)
//    {
//        Debug_Log(cLogHost, cLogError, ("Wait Ref ck Timeout\n"));
//        return cEcTimeOut;
//    }

    return error;
}

static Error_t Enhance_CheckPerstReady(PciePort_t portId)
{
    Error_t error = cEcNoError;

    const uint32_t timeOutUsec = 500 * 1000;//50*100ms = 0.5s
    bool timeOut;

    //TODO : Perst handle check sdk 6.3
    Mrvl_WaitUntil(IsPerstHighLevelStatusSet(portId), timeOutUsec, &timeOut);
    if(timeOut)
    {
        Debug_Log(cLogHost, cLogError,("Wait PERST# High Level Timeout\n"));
        return cEcTimeOut;
    }

    return error;
}

static Error_t CheckPerstLow(PciePort_t portId)
{
    Error_t error = cEcNoError;

    const uint32_t timeOutUsec = 1000 * 1000;//50*100ms = 5s
    bool timeOut;

    //TODO : Perst handle check sdk 6.3
    Mrvl_WaitUntil(!IsPerstHighLevelStatusSet(portId), timeOutUsec, &timeOut);
    if(timeOut)
    {
        Debug_Log(cLogHost, cLogError,("Wait PERST# Low Level Timeout\n"));
        return cEcTimeOut;
    }

//    Mrvl_WaitUntil(HalClock_IsPcieRefCkRdy(portId), timeOutUsec, &timeOut);
//    if (timeOut)
//    {
//        Debug_Log(cLogHost, cLogError, ("Wait Ref ck Timeout\n"));
//        return cEcTimeOut;
//    }

    return error;
}

//DEFINE_INIT_ENTRY(Pcie_PhyOneTimeInit, ORDER_PCIE)

