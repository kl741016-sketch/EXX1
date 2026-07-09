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
* @file PcieIrqLib.h
*
* The Pcie interrupt module APIs header file.
*
***********************************************************************************/
#pragma once

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "HalIrqNvic.h"
#include "HalPcieIrq.h"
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
#define PCIE_CII_INT_MATCH_0_REG_OFFSET 16  ///<//CII Int match 0 enable bit is bit 16

/***********************************************************************************
*                                                                                  *
* Public Data Type Definitions                                                     *
*                                                                                  *
***********************************************************************************/
///@brief  Pcie PERST# interrupt handler index
typedef enum
{
    cPerst0LevelHigh = 0,           ///< Pcie PERST# 0 level high interrupt index
    cPerst0RisingEdge,              ///< Pcie Port0 PERST# rising edge triggered interrupt index
    cPerst0FallingEdge,             ///< Pcie Port0 PERST# falling edge triggered interrupt index
    cPerst1LevelHigh,               ///< Pcie PERST# 1 level high interrupt index
    cPerst1RisingEdge,              ///< Pcie Port1 PERST# rising edge triggered interrupt index
    cPerst1FallingEdge,             ///< Pcie Port1 PERST# falling edge triggered interrupt index
    cClkReq0FallingEdge,            ///< Pcie Port0 CLKREQ# falling edge triggered interrupt index
    cClkReq1FallingEdge,            ///< Pcie Port1 CLKREQ# falling edge triggered interrupt index
    cFlrPf,                         ///< Function level reset physical function interrupt index
    cLinkReqRstNot,                 ///< LINK_REQ_RST_NOT Signal interrupt index
    cHotResetOrLinkDisable,         ///< Hot Reset or Link Disable, only valid for Vail 1333 B0
    cPmeTurnOffMessage,             ///< PME_TURNOFF MSG Received interrupt index
    cVpd,                           ///< Vital Product Data interrupt index
    cFlrVf,                         ///< Function level reset virtual function interrupt index
    cLtssmExitFromL1,               ///< LTSSM Exit from L1 interrupt index
    cLtssmTransitionToL1,           ///< LTSSM Transition to L1 interrupt index
    cPcieErrorMerged,               ///< Pcie Error Interrupt
///----------DO NOT change the order Start---------------//
    cPcieCiiIntMatch0,              ///< Pcie CII interrupt match 0 index
    cPcieCiiIntMatch1,              ///< Pcie CII interrupt match 1 index
    cPcieCiiIntMatch2,              ///< Pcie CII interrupt match 2 index
    cPcieCiiIntMatch3,              ///< Pcie CII interrupt match 3 index
    cPcieCiiIntMatch4,              ///< Pcie CII interrupt match 4 index
    cPcieCiiIntMatch5,              ///< Pcie CII interrupt match 5 index
    cPcieCiiIntMatch6,              ///< Pcie CII interrupt match 6 index
    cPcieCiiIntMatch7,              ///< Pcie CII interrupt match 7 index
///----------DO NOT change the order End---------------//
    cPcieIntrNum
}PcieIntrId_t;

///@brief  Pcie interrupt type
typedef enum
{
    cPciePerstIntr = 0,             ///< Pcie PERST# interrupt type
    cPciePort0Intr,                  ///< Pcie Port 0 interrupt type
    cPciePort1Intr                  ///< Pcie Port 1 interrupt type
}PcieIntrType_t;

/***********************************************************************************
*                                                                                  *
* Public Function Declarations                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Pcie ISR registeration.

    @param[in]  intrId       Pcie PERST# and Pcie interrupt id
    @param[in]  intrType     Pcie interrupt type
    @param[in]  irqHandler   interrupt service routine (ISR)

    @return     Error_t      cEcNoError      interrupt service routine register success
                             cEcOutOfRange   no such interrupt
**/
//-----------------------------------------------------------------------------
Error_t Pcie_IrqRegisterIsr(uint32_t intrId, PcieIntrType_t intrType, IrqHandler_t irqHandler, bool enable);

//-----------------------------------------------------------------------------
/**
    @brief Pcie cold boot Perst handle or not

    @param[in]  none

    @return     ture pcie perst handled, false pcie perst not handled
**/
//-----------------------------------------------------------------------------
bool Pcie_IrqIsColdBootPerstHandled(void);
void Pcie_SetIrqIsColdBootPerstHandled(void);

//-----------------------------------------------------------------------------
/**
    @brief PERST# interrupt handler

    @param[in] none

    @return     none
**/
//-----------------------------------------------------------------------------
void Pcie_IrqPerstIrqHandler(void);

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port 0 interrupt handler

    @param[in]  irqHandler     irqHandler  interrupt handler function address

    @return     none
**/
//-----------------------------------------------------------------------------
void Pcie_IrqPort0PcieIrqHandler(void);

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port1 interrupt handler

    @param[in]  portId    PCIe Port Id

    @return     none
**/
//-----------------------------------------------------------------------------

void Pcie_IrqPort1PcieIrqHandler(void);

