// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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

//=============================================================================
//!
//! @file   HalEla.c
//! @brief  The ELA module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "RegApb.h"
#include "RegCse600Vail.h"
#include "MrvlGen.h"
#include "HalEla.h"

//-----------------------------------------------------------------------------
//  Private Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
typedef struct ElaTrigReg_t
{
    Sigseln0_t sigSel;                                // 0x100 : SIGSEL
    Trigctrln0_t trigCtrl;                            // 0x104 : TRIGCTRL
    Nextstaten0_t nextState;                          // 0x108 : NEXTSTATE
    uint32_t action;                                  // 0x10C : ACTION
    Altnextstaten0_t altNextState;                    // 0x110 : ALTNEXTSTATE
    uint32_t altAction;                               // 0x114 : ALTACTION
    Compctrln0_t compCtrl;                            // 0x118 : COMPCTRL
    Altcompctrln0_t altCompCtrl;                      // 0x11C : ALTCOMPCTRL
    uint32_t countComp;                               // 0x120 : COUNTCOMP
    uint8_t rsvd124[4];                               // 0x124 : rsvd_124
    Twbseln0_t twbSel;                                // 0x128 : TWBSEL
    uint8_t rsvd12c[12];                              // 0x12C : rsvd_12c
    Qualmaskn0_t qualMask;                            // 0x138 : QUALMASK
    Qualcompn0_t qualComp;                            // 0x13C : QUALCOMP
    uint32_t sigMask[4];                              // 0x140 : SIGMASK
    uint8_t rsvd150[48];                              // 0x150 : rsvd_150
    uint32_t sigComp[4];                              // 0x180 : SIGCOMP
    uint8_t rsvd190[112];                             // 0x190 : rsvd_190
} ElaTrigReg_t;

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE volatile ElaTrigReg_t* GetRegistersOfTriggerState(TrigStateId_t stateId);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Function Definitions
//-----------------------------------------------------------------------------

Error_t HalEla_ConfigInterrupt(OutputId_t id, ElaIntr_t num)
{
    if ((num != cElaInt0) && (num != cElaInt1))
    {
        return cEcError;
    }

    BIT_SET(rApb.elaControlRegister.b.ELA_INT_SEL, BIT(id));

    if (num == cElaInt0)
    {
        BIT_SET(rApb.elaControlRegister.b.ELA_INT_TO_SPI125, BIT(id));
    }
    else
    {
        BIT_SET(rApb.elaControlRegister.b.ELA_INT_TO_SPI126, BIT(id));
    }

    return cEcNoError;
}

uint32_t HalEla_GetInterruptStatus(void)
{
    return rApb.elaOutputIntrStatus.b.ELA_INT_STAT30;
}

void HalEla_ClearInterruptStatus(OutputId_t id)
{
    BIT_SET(rApb.elaOutputIntrStatus.b.ELA_INT_STAT30, BIT(id));
}

void HalEla_EnableClk(SignalGroupId_t id, bool enable)
{
    if (enable == true)
    {
        BIT_SET(rApb.elaControlRegister.all, (id << 16));
    }
    else
    {
        BIT_CLR(rApb.elaControlRegister.all, (id << 16));
    }
}

void HalEla_Enable(bool enable)
{
    if (enable == true)
    {
        BIT_SET(rCse600Vail.ctrl, BIT(0));
    }
    else
    {
        BIT_CLR(rCse600Vail.ctrl, BIT(0));
        Mrvl_WaitUntil((rCse600Vail.ctrl & B_1) == 0, 5000, NULL);
    }
}

void HalEla_TimestampCtrl(bool enable, uint32_t interval)
{
    if (enable == true)
    {
        rCse600Vail.timectrl.b.RSVD_16 = 1;
        rCse600Vail.timectrl.b.RSVD_12_15 = interval;
    }
    else
    {
        rCse600Vail.timectrl.b.RSVD_16 = 0;
    }
}

void HalEla_ConfigPreTriggerAction(TrigAction_t action)
{
    rCse600Vail.ptaction.all = action;
}

void HalEla_ConfigAtbCtrl(uint32_t interval, uint32_t value)
{
    rCse600Vail.atbctrl.b.ASYNC_INTERVAL = interval;
    rCse600Vail.atbctrl.b.ATID_VALUE = value;
}

void HalEla_EnableLoopCountBreak(TrigStateId_t state, bool enable)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);

    pElaTrigReg->trigCtrl.b.COUNTBRK = (enable == true) ? 1 : 0;
}

void HalEla_EnableCountClear(TrigStateId_t state, bool enable)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);

    pElaTrigReg->trigCtrl.b.COUNTCLR = (enable == true) ? 1 : 0;
}

void HalEla_EnableCountReset(TrigStateId_t state, bool enable)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);

    pElaTrigReg->trigCtrl.b.WATCHRST = (enable == true) ? 1 : 0;
}

void HalEla_ConfigCountSrc(TrigStateId_t state, TrigCntSrc_t cntSrc)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);

    pElaTrigReg->trigCtrl.b.COUNTSRC = cntSrc;
}

void HalEla_ConfigTraceCtrl(TrigStateId_t state, TraceCtrl_t trace, uint32_t twbSel)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);

    pElaTrigReg->trigCtrl.b.TRACE = trace;
    pElaTrigReg->twbSel.b.BYTESEL = twbSel;
}

void HalEla_ConfigTriggerCondition(TrigConfig_t configParam, TrigStateId_t state)
{
    volatile ElaTrigReg_t *pElaTrigReg = GetRegistersOfTriggerState(state);
    uint32_t index = 0;

    ///< Trigger's signal group setting
    pElaTrigReg->sigSel.b.SIGSEL = configParam.sigGrpId;

    ///< Trigger condition setting
    pElaTrigReg->action = configParam.condition.action;
    pElaTrigReg->trigCtrl.b.COMPSEL = configParam.condition.compSel;
    pElaTrigReg->trigCtrl.b.COMP = configParam.condition.compType;
    pElaTrigReg->nextState.b.NEXTSTATE = configParam.condition.nextState;
    pElaTrigReg->compCtrl.all = configParam.condition.compCtrl.all;

    ///< Alternative trigger condition setting
    pElaTrigReg->altAction = configParam.altCondition.action;
    pElaTrigReg->trigCtrl.b.ALTCOMPSEL = configParam.altCondition.compSel;
    pElaTrigReg->trigCtrl.b.ALTCOMP = configParam.altCondition.compType;
    pElaTrigReg->altNextState.b.ALTNEXTSTATE = configParam.altCondition.nextState;
    pElaTrigReg->altCompCtrl.all = configParam.altCondition.compCtrl.all;

    ///< Signal mask & Signal compare value setting
    for (index = 0; index <= 3; index++)
    {
        pElaTrigReg->sigMask[index] = configParam.sigMask[index];
        pElaTrigReg->sigComp[index] = configParam.sigComp[index];
    }

    ///< Qualifier signal mask & Qualifier signal compare value setting
    pElaTrigReg->qualMask.b.SIGQUALMASK = configParam.qualMask;
    pElaTrigReg->qualComp.b.SIGQUALCOMP = configParam.qualComp;

    ///< Count compare value setting
    pElaTrigReg->countComp = configParam.cntComp;
}

Error_t HalEla_CheckArchInfo(void)
{
    if (rCse600Vail.devarch != 0x47710A75)
    {
        return cEcError;
    }
    else
    {
        return cEcNoError;
    }
}

Error_t HalEla_CheckDeviceType(void)
{
    if (rCse600Vail.devtype != 0x75)
    {
        return cEcError;
    }
    else
    {
        return cEcNoError;
    }
}

//-----------------------------------------------------------------------------
//  Private Function Definitions
//-----------------------------------------------------------------------------

/**
 *  @brief Get the ELA trigger state register per state ID.
 *
 *  @param[in]  stateId            The trigger state id (0~4)
 *  @return     ElaTrigReg_t*      Address pointer to the register address
 */
ATTR_ALWAYS_INLINE volatile ElaTrigReg_t* GetRegistersOfTriggerState(TrigStateId_t stateId)
{
    uint32_t baseAddr = (uint32_t)&rCse600Vail.sigseln0;
    return (volatile ElaTrigReg_t*)(baseAddr + sizeof(ElaTrigReg_t) * stateId);
}
