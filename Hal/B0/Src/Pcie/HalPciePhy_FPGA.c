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
* @file HalPciePhy_FPGA.c
*
* The Pcie Phy module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegApb.h"
#include "RegPmu.h"
#include "HalPciePhy.h"
#include "HalPcieLink.h"
#include "RegPhyWrapper.h"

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
    @brief Pcie phy one time init

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value

    @return     error code              cEcNoError: init success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_PhyOneTimeInit(const PciePhyImageAttr_t* pPciePhyImageAttr)
{
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Check if Pcie pclk output is enabled
           When pcie phy is inited call this function to check if Pcie PCLK output is enabled

    @param[in]  portId  Pcie port index

    @return     True: Pclk output is enabled. False: Pclk output is disabled
**/
//-----------------------------------------------------------------------------
bool HalPcie_PhyIsPclkEnabled(PciePort_t portId)
{
    return  true;
}

//-----------------------------------------------------------------------------
/**
    @brief KVCO calibration control
           On SOC environment, afterlink start training,this function should be called to turn
           off Kvco Calibration

    @param[in]  OnOff    Kvco Calibration on or off
                          True: Kvco Calibration on
                          False: Kvco Calibration off

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhyKvcoCalibrationControl(bool onOff)
{
}

//-----------------------------------------------------------------------------
/**
    @brief Check if FW control PCIe MAC Reset is enabled
           When PERST# Failing edge occur call this function to check if FW control PCIe MAC Reset is enabled

    @param[in]  portId  Pcie port index

    @return     True: PERST FW Reset is enabled. False: PERST FW Reset is disabled
**/
//-----------------------------------------------------------------------------
bool HalPcie_PhyIsPerstFwReset(PciePort_t portId)
{
    return TRUE;
}

//-----------------------------------------------------------------------------
/**
    @brief Enable FW control PCIe MAC Reset

    @param[in]  enable  true : Enable FW control PCIe MAC Reset
                        false: Enable HW control PCIe MAC Reset

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhyEnablePerstFwReset(bool enable)
{
    if (enable)
    {
        rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P0 = 1;
        rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P1 = 1;
    }
    else
    {
        rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P0 = 0;
        rPhyWrapper.miscCtrl1.b.PERST_N_DIS_P1 = 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get current Pcie L1 sub state
           When HalPcie_LinkGetLinkSts is called, this function is to help Pcie to check
           the current L1 sub state.

    @param[in]  portId           pcie port index

    @return     PcieLinkState_t  Pcie link state
                                 cPcieLinkL10            ///< L1.0
                                 cPcieLinkL1WCLKREQ      ///< L1 w/CLKREQ
                                 cPcieLinkL11            ///< L1.1
                                 cPcieLinkL12            ///< L1.2
**/
//-----------------------------------------------------------------------------
PcieLinkState_t GetPcieLinkL1SubState(PciePort_t portId)
{
    return 0;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie Phy power management state to help check the current Pcie link state
           When DisplayLinkState function is call , it will use this function to check the current
           pcie speed(Gen 1, Gen2, or Gen 3...)

    @param[in]  portId      pcie port index

    @return     Pcie Phy power management state
**/
//-----------------------------------------------------------------------------

uint8_t GetPciePhyPmState(PciePort_t portId)
{
    return 0;
}

