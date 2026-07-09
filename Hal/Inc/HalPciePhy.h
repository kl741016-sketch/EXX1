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
* @file HalPciePhy.h
*
* The Pcie Phy module APIs header file.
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
/// @brief Pcie port
typedef enum
{
    cPciePort0  = 0,      ///< Pcie port 0 (x4)
    cPciePort1  = 1,      ///< Pcie port 1 (x2)
    cPciePortNum
}PciePort_t;

/// @brief Pcie Iamge
typedef enum
{
    cPciePhyMcuFw = 0,
    cPciePhyCommonXData = 1,
    cPciePhyLaneXData = 2,
    cPcieImageNum
}PciePhyImageType_t;

/// @brief Pcie Port type
typedef enum
{
    cPcieDualPort = 0,
    cPcieSinglePort = 1,
    cPciePortTypeInvalid
}PciePortType_t;

/// @brief Pcie Iamge attribute
typedef struct
{
    void* pcieImageContext[cPcieImageNum];
    uint32_t imageSizeInDwd[cPcieImageNum];
    uint32_t downloadFailRetryNum;
    PciePortType_t pciePortType;
}PciePhyImageAttr_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
/**
 *   @brief Pcie dual port  phy one time init
 *
 *   @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value
 *
 *   @return     error code           cEcNoError: Pcie phy one time init success
 *                                    cEcError: Pcie phy one time init fail
 */
Error_t HalPcie_Phyx2OnetimeInit(int phy, const PciePhyImageAttr_t* pPciePhyImageAttr);

//-----------------------------------------------------------------------------
/**
    @brief Pcie phy one time init

    @param[in]  pPciePhyImageAttr       pointer to pcie phy image attribute value

    @return     error code           cEcNoError: Pcie phy one time init success
                                     cEcError: Pcie phy one time init fail
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_PhyOneTimeInit(const PciePhyImageAttr_t* pPciePhyImageAttr);

//-----------------------------------------------------------------------------
/**
    @brief Check if Pcie pclk output is enabled
           When pcie phy is inited call this function to check if Pcie PCLK output is enabled

    @param[in]  portId  Pcie port index

    @return     True: Pclk output is enabled. False: Pclk output is disabled
**/
//-----------------------------------------------------------------------------
bool HalPcie_PhyIsPclkEnabled(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Check if FW control PCIe MAC Reset is enabled
           When PERST# Failing edge occur call this function to check if FW control PCIe MAC Reset is enabled

    @param[in]  portId  Pcie port index

    @return     True: PERST FW Reset is enabled. False: PERST FW Reset is disabled
**/
//-----------------------------------------------------------------------------
bool HalPcie_PhyIsPerstFwReset(PciePort_t portId);

//-----------------------------------------------------------------------------
/**
    @brief Enable FW control PCIe MAC Reset

    @param[in]  enable  true : Enable FW control PCIe MAC Reset
                        false: Enable HW control PCIe MAC Reset

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhyEnablePerstFwReset(bool enable, PciePort_t portId);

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
void HalPcie_PhyKvcoCalibrationControl(bool onOff);

//-----------------------------------------------------------------------------
/**
    @brief Setup Pcie reference clock

    @param[in]  none

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_PhySetupRefClk(PciePort_t portId);

/***********************************************************************************
*                                                                                  *
* Public Inline Function Definitions                                               *
*                                                                                  *
***********************************************************************************/
void HalPcie_PhyLaneSwitch(uint32_t pciePhy, uint32_t pcieLane);


#ifdef __cplusplus
}
#endif
