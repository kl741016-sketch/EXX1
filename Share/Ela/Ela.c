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

//=============================================================================
//!
//! @file   Ela.c
//! @brief  The ELA module routines.
//!
//=============================================================================
//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "Ela.h"
#include "MemIo.h"
#include "Debug.h"
//-----------------------------------------------------------------------------
// Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Private Function Declarations
//-----------------------------------------------------------------------------
static void ProcessElaSetting(ElaSetting_t sel, uint32_t trigger_state);
static void SetElaCtrl(ElaOperation_t elaOp);
static void SetElaStateCtrl(ElaOperation_t elaOp);
static void SetElaStateMask(ElaOperation_t elaOp);
static void SetElaStateCondition(ElaOperation_t elaOp);

//-----------------------------------------------------------------------------
// Private Variable Definitions
//-----------------------------------------------------------------------------
ElaSetting_t elaSate;

//-----------------------------------------------------------------------------
// Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Function Definitions
//-----------------------------------------------------------------------------

void Ela_Enable(bool enable)
{
    HalEla_Enable(enable);
}

void Ela_ProcessDramOp(uint32_t operation, uint32_t startAddress, uint32_t testSize)
{
    uint32_t count;
    volatile uint32_t* pCurrentAddress;

    count = testSize / sizeof(uint32_t);
    pCurrentAddress = (volatile uint32_t *)startAddress;

    switch (operation)
    {
        case cElaDramClear:
            Debug_Log(cLogMonitor, cLogInfo, ("Clear DRAM Space 0x%x to 0x%x\n",startAddress, (startAddress + testSize)));
            while (count > 0)
            {
              *pCurrentAddress = 0;
              pCurrentAddress++;
              count--;
            }
            break;

        case cElaDramDump:
            Debug_Log(cLogMonitor, cLogInfo, ("Dump DRAM Space 0x%x to 0x%x\n",startAddress, (startAddress + testSize)));
            Debug_DumpMemU32(startAddress, testSize);
            break;

        default:
            Debug_Log(cLogMonitor, cLogError, ("Input operation error!\n"));
            break;
    }
}

void Ela_Configuration(uint32_t operation, ElaOperation_t elaOp)
{
    switch (operation)
    {
        case cPreCtrl:
            Debug_Log(cLogMonitor, cLogInfo, ("Configure ELA pre control\n"));
            SetElaCtrl(elaOp);
            break;

        case cStateCtrl:
            Debug_Log(cLogMonitor, cLogInfo, ("Configure trigger state control, state_Id: %d\n", elaOp.StateCtrl.stateId));
            SetElaStateCtrl(elaOp);
            break;

        case cStateCondition:
            Debug_Log(cLogMonitor, cLogInfo, ("Configure trigger state condition, state_Id: %d\n", elaOp.StateCondition.stateId));
            SetElaStateCondition(elaOp);
            break;

        case cStateMask:
            Debug_Log(cLogMonitor, cLogInfo, ("Configure trigger state mask, state_Id: %d\n", elaOp.StateMask.stateId));
            SetElaStateMask(elaOp);
            break;

        default:
            Debug_Log(cLogMonitor, cLogInfo, ("Input operation error!\n"));
            break;
    }
}

//-----------------------------------------------------------------------------
// Private Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Configure input's ELA settings to register.
 *
 *  @param[in]  state     Trigger state id.
 */
void ProcessElaSetting(ElaSetting_t sel, uint32_t state)
{
    HalEla_ConfigTriggerCondition(sel.configParam, state);
    HalEla_EnableLoopCountBreak(state, false);
    HalEla_EnableCountClear(state, false);
    HalEla_EnableCountReset(state, false);
    HalEla_ConfigCountSrc(state, sel.cntSrc);
    HalEla_ConfigTraceCtrl(state, sel.trace, sel.twbSel);
}

/**
 *  @brief Configure ELA control
 *
 *  @param[in]  elaOp         The input parameters of ELA pre-control.
 */
void SetElaCtrl(ElaOperation_t elaOp)
{
    HalEla_ConfigPreTriggerAction(elaOp.PreCtrl.preAction);
    HalEla_ConfigAtbCtrl(elaOp.PreCtrl.interval, elaOp.PreCtrl.value);
}

/**
 *  @brief Configure Ela trigger state control
 *
 *  @param[in]  elaOp         The input parameters of ELA trigger state control.
 */
void SetElaStateCtrl(ElaOperation_t elaOp)
{
    MEM_CLR(&elaSate, sizeof(ElaSetting_t));

    elaSate.configParam.sigGrpId = elaOp.StateCtrl.sigGrpId;
    elaSate.trace = elaOp.StateCtrl.trace;
    elaSate.cntSrc = elaOp.StateCtrl.cntSrc;
    elaSate.configParam.cntComp	= elaOp.StateCtrl.cntComp;
    elaSate.twbSel = elaOp.StateCtrl.twbSel;
}

/**
 *  @brief Configure ELA trigger state mask.
 *
 *  @param[in]  elaOp         The input parameters of ELA trigger state mask.
 */
void SetElaStateMask(ElaOperation_t elaOp)
{
    elaSate.configParam.sigMask[3] = elaOp.StateMask.sigMask3;
    elaSate.configParam.sigMask[2] = elaOp.StateMask.sigMask2;
    elaSate.configParam.sigMask[1] = elaOp.StateMask.sigMask1;
    elaSate.configParam.sigMask[0] = elaOp.StateMask.sigMask0;
    elaSate.configParam.sigComp[3] = elaOp.StateMask.sigComp3;
    elaSate.configParam.sigComp[2] = elaOp.StateMask.sigComp2;
    elaSate.configParam.sigComp[1] = elaOp.StateMask.sigComp1;
    elaSate.configParam.sigComp[0] = elaOp.StateMask.sigComp0;
    elaSate.configParam.qualMask  = elaOp.StateMask.qual & 0xF;
    elaSate.configParam.qualComp  = (elaOp.StateMask.qual >> 4) & 0xF;

    ProcessElaSetting(elaSate, elaOp.StateMask.stateId);

    //Enable clock group
    HalEla_EnableClk(elaSate.configParam.sigGrpId, true);
}

/**
 *  @brief Configure ELA trigger state condition.
 *
 *  @param[in]  elaOp         The input parameters of ELA trigger state condition.
 */
void SetElaStateCondition(ElaOperation_t elaOp)
{
    if (elaOp.StateCondition.altCondition)
    {
        elaSate.configParam.altCondition.compSel = elaOp.StateCondition.compSel;
        elaSate.configParam.altCondition.compType = elaOp.StateCondition.compType;
        elaSate.configParam.altCondition.nextState = elaOp.StateCondition.nextState;
        elaSate.configParam.altCondition.action = elaOp.StateCondition.action;
        elaSate.configParam.altCondition.compCtrl.all = elaOp.StateCondition.compCtrl;
    }
    else
    {
        elaSate.configParam.condition.compSel = elaOp.StateCondition.compSel;
        elaSate.configParam.condition.compType = elaOp.StateCondition.compType;
        elaSate.configParam.condition.nextState = elaOp.StateCondition.nextState;
        elaSate.configParam.condition.action = elaOp.StateCondition.action;
        elaSate.configParam.condition.compCtrl.all = elaOp.StateCondition.compCtrl;
    }
}
