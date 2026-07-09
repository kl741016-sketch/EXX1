//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
#pragma once
/***********************************************************************************
*
* @file Pcie.h
*
* Pcie module APIs Header files
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "ErrorCodes.h"
#include "HalPciePhy.h"
#include "MemorySection.h"

/**********************************************************************************
* *                                                                               *
* Constant Definitions *                                                          *
* *                                                                               *
***********************************************************************************/

/**********************************************************************************
* *                                                                               *
* Macros Definitions *                                                            *
* *                                                                               *
***********************************************************************************/
#define PCIE_PHY_MCU_FW_SIZE            16384
#define PCIE_PHY_COMMON_XDATA_SIZE      512
#define PCIE_PHY_LANE_XDATA_SIZE        1024

/*******************************************************************************
* *                                                                            *
* Data type definitions: typedef, struct or class *                            *
* *                                                                            *
*******************************************************************************/

/*******************************************************************************
* *                                                                            *
* Exported variable reference *                                                *
* *                                                                            *
*******************************************************************************/
extern uint32_t gPciePhyMcuFw[PCIE_PHY_MCU_FW_SIZE];
extern uint32_t gPciePhyCommonXData[PCIE_PHY_COMMON_XDATA_SIZE];
extern uint32_t gPciePhyLaneXData[PCIE_PHY_LANE_XDATA_SIZE];

/*******************************************************************************
* *                                                                            *
* Exported function reference *                                                *
* *                                                                            *
*******************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Pcie Phy init

    @param[in]    void

    @return       void
**/
//-----------------------------------------------------------------------------
void Pcie_PhyOneTimeInit(void);
void Pcie_Enhance_PhyOneTimeInit(void);
uint32_t IsPerstHighLevelStatusSet(PciePort_t portId);