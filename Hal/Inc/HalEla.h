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
//! @file   HalEla.h
//! @brief  The ELA module APIs header file.
//!
//=============================================================================
#pragma once
#ifdef __cplusplus
extern "C"
{
#endif

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "ErrorCodes.h"
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public Data Type Definitions
//-----------------------------------------------------------------------------

/// ELA output interrupt select
typedef enum OutputId_t
{
    cOutput0 = 0,           ///< Output 0
    cOutput1,               ///< Output 1
    cOutput2,               ///< Output 2
    cOutput3                ///< Output 3
} OutputId_t;

/// ELA signal group select
typedef enum SignalGroupId_t
{
    cGroup0 = BIT(0),       ///< The signal group 0
    cGroup1 = BIT(1),       ///< The signal group 1
    cGroup2 = BIT(2),       ///< The signal group 2
    cGroup3 = BIT(3),       ///< The signal group 3
    cGroup4 = BIT(4),       ///< The signal group 4
    cGroup5 = BIT(5),       ///< The signal group 5
    cGroup6 = BIT(6),       ///< The signal group 6
    cGroup7 = BIT(7),       ///< The signal group 7
    cGroup8 = BIT(8),       ///< The signal group 8
    cGroup9 = BIT(9),       ///< The signal group 9
    cGroup10 = BIT(10)      ///< The signal group 10
} SignalGroupId_t;

/// ELA trigger state id select
typedef enum TrigStateId_t
{
    cTrigState0 = 0,        ///< Trigger state 0
    cTrigState1,            ///< Trigger state 1
    cTrigState2,            ///< Trigger state 2
    cTrigState3,            ///< Trigger state 3
    cTrigState4             ///< Trigger state 4
} TrigStateId_t;

/// ELA next trigger state select
typedef enum NextState_t
{
    cFinalState = 0x0,      ///< Do not change state. This is final trigger state.  
    cState0 = BIT(0),       ///< State 0
    cState1 = BIT(1),       ///< State 1
    cState2 = BIT(2),       ///< State 2
    cState3 = BIT(3),       ///< State 3
    cState4 = BIT(4)        ///< State 4
} NextState_t;

/// ELA trigger comparison type select
typedef enum TrigCompType_t
{
    cCmpDis = 0,            ///< Comparison disable
    cEqual,                 ///< Equal
    cGreater,               ///< Greater than
    cGreaterOrEqual,        ///< Greater than or equal
    cNotEqual = 5,          ///< Not equal
    cLess,                  ///< Less than
    cLessOrEqual            ///< Less than or equal
} TrigCompType_t;

/// ELA trigger action setting
typedef enum TrigAction_t
{
    cDoNothing = 0,         ///< Do nothing
    cTraceOnly = 0x08,      ///< Trace only
    cOutputOnly = 0xF0,     ///< Output all ELA interrupt ids (0, 1, 2, and 3) only
    cTraceOutput0 = 0x18,   ///< Trace and output ELA interrupt id 0
    cTraceOutput1 = 0x28,   ///< Trace and output ELA interrupt id 1
    cTraceOutput2 = 0x48,   ///< Trace and output ELA interrupt id 2
    cTraceOutput3 = 0x88,   ///< Trace and output ELA interrupt id 3
    cTraceOutputAll = 0xF8  ///< Trace and output ELA all interrupt ids
} TrigAction_t;

/// ELA trace control setting, decide which condtion to record trace
typedef enum TraceCtrl_t
{
    cSigComp = 0,           ///< Signal compare match
    cCntComp,               ///< Counter compare match
    cElaClk,                ///< ELA clock
    cCntTrace               ///< Counter trace
} TraceCtrl_t;

/// ELA trigger counter source select
typedef enum TrigCntSrc_t
{
    cIncByClk = 0,          ///< Incremented every ELACLK cycle.
    cIncByCompMatch,        ///< Incremented when Trigger Signal Comparison matches.
} TrigCntSrc_t;

///  @brief ELA Comparator control
typedef union ElaCompCtrl_t
{
    uint32_t all;                              ///< All bits.
    struct
    {
        TrigCompType_t compTypeSigComp0 : 3;   ///< BIT [2:0] Compare type for Signal Compare[31:0]
        uint32_t andOrTypeSigComp0      : 1;   ///< BIT [3] AND/OR this comparison with others for Signal Compare[31:0]. 0: AND operator, 1: OR operator
        TrigCompType_t compTypeSigComp1 : 3;   ///< BIT [6:4] Compare type for Signal Compare[63:32]
        uint32_t andOrTypeSigComp1      : 1;   ///< BIT [7] AND/OR this comparison with others for Signal Compare[63:32]. 0: AND operator, 1: OR operator
        TrigCompType_t compTypeSigComp2 : 3;   ///< BIT [10:8] Compare type for Signal Compare[95:64]
        uint32_t andOrTypeSigComp2      : 1;   ///< BIT [11] AND/OR this comparison with others for Signal Compare[95:64]. 0: AND operator, 1: OR operator
        TrigCompType_t compTypeSigComp3 : 3;   ///< BIT [14:12] Compare type for Signal Compare[127:96]
        uint32_t andOrTypeSigComp3      : 1;   ///< BIT [15] AND/OR this comparison with others for Signal Compare[127:96]. 0: AND operator, 1: OR operator
        uint32_t rsvd                   :16;   ///< BIT [31:16] Reserved
    } b;
} ElaCompCtrl_t;

/// ELA trigger condition setting
typedef struct TrigCondition_t
{
    uint32_t compSel                 : 1;      ///< Comparison mode select, 0: Signal Comparison, 1: counter Comparison
    TrigCompType_t compType          : 3;      ///< Comparison type
    NextState_t nextState            : 5;      ///< Next state
    TrigAction_t action              : 8;      ///< Trigger action
    uint32_t rsvd                    :15;      ///< Reserved
    ElaCompCtrl_t compCtrl;                    ///< Comparator control, [3:0]: SigComp[31:0], [7:4]: SigComp[63:32], [11:8]: SigComp[95:64], [15:12]: SigComp[127:96]
} TrigCondition_t;
COMPILE_ASSERT((2 * 4) == sizeof(TrigCondition_t), "sizeof(TrigCondition_t) shall be (2 * 4) bytes!");

/// ELA trigger configuration
typedef struct TrigConfig_t
{
    TrigCondition_t condition;                 ///< Trigger condition setting
    TrigCondition_t altCondition;              ///< Alternative trigger condition setting
    uint32_t sigMask[4];                       ///< Signal mask
    uint32_t sigComp[4];                       ///< Compare value for signal
    uint32_t qualMask                : 4;      ///< Qualifier signal mask
    uint32_t qualComp                : 4;      ///< Compare value for qualifier signal
    SignalGroupId_t sigGrpId         :11;      ///< Signal group id
    uint32_t rsvd                    :13;      ///< Reserved
    uint32_t cntComp;                          ///< Counter compare value, used when Trigger Counter Comparison is selected
} TrigConfig_t;
COMPILE_ASSERT((14 * 4) == sizeof(TrigConfig_t), "sizeof(TrigConfig_t) shall be (14 * 4) bytes!");

/// ELA interrupt configuration
typedef enum
{
    cElaInt0    = 0x0,    ///< cIrqElaInt0
    cElaInt1    = 0x1,    ///< cIrqElaInt1

    cElaIntMax
} ElaIntr_t;

//-----------------------------------------------------------------------------
//  Public Function Declarations
//-----------------------------------------------------------------------------

/**
 *  @brief Configures ELA output interrupt.
 *
 *  @param[in]  id            The interrupt id to be output
 *  @param[in]  num           The GIC interrupt id. Note: only support cIrqElaInt0 & cIrqElaInt1
 *  @return     Error_t       cEcNoError: no error.
 *                            cEcError: input parameter error.
 */
Error_t HalEla_ConfigInterrupt(OutputId_t id, ElaIntr_t num);

/**
 *  @brief Gets ELA interrupt status.
 *
 *  @return     uint32_t      Value of the interrupt status.
 */
uint32_t HalEla_GetInterruptStatus(void);

/**
 *  @brief Clears ELA interrupt status.
 *
 *  @param[in]  id            The interrupt output id to be cleared.
 */
void HalEla_ClearInterruptStatus(OutputId_t id);

/**
 *  @brief Enables or disables ELA clock of the signal group.
 *
 *  @param[in]  id            The signal group id
 *  @param[in]  enable        Enable if true, disable if false.
 */
void HalEla_EnableClk(SignalGroupId_t id, bool enable);

/**
 *  @brief Enables or disables ELA.
 *
 *  @param[in]  enable        Enable ELA if true, disable ELA if false.
 */
void HalEla_Enable(bool enable);

/**
 *  @brief Enables or disables ELA timestamp.
 *
 *  @param[in]  enable        Enable ELA timestamp if true, disable ELA timestamp if false.
 *  @param[in]  interval      The interval that causes a timestamp packet to be requested.
 *                            The range is between 0 to 15.
 */
void HalEla_TimestampCtrl(bool enable, uint32_t interval);

/**
 *  @brief Configures ELA pre-trigger action.
 *  Sets a level on the Action outputs immediately after ELA is enabled, and before the first
 *  Trigger Condition has been met.
 *
 *  @param[in]  action        ELA pre-trigger action setting.
 */
void HalEla_ConfigPreTriggerAction(TrigAction_t action);

/**
 *  @brief Configures ELA ATB control.
 *
 *  @param[in]  interval        Sets the maximum interval between ASYNCs and also enables Delta compression.The range is between 0 to 255.
 *  @param[in]  value           Sets the value for ATB transactions ID. The range is between 0 to 127.
 */
void HalEla_ConfigAtbCtrl(uint32_t interval, uint32_t value);

/**
 *  @brief Enables or disables ELA break loop counter.
 *
 *  @param[in]  state         ELA trigger state id.
 *  @param[in]  enable        True: break trigger state loop and goto the final state. False: otherwise
 */
void HalEla_EnableLoopCountBreak(TrigStateId_t state, bool enable);

/**
 *  @brief Enables or disables ELA counter value clear when moving to nextstate.
 *
 *  @param[in]  state         ELA trigger state id.
 *  @param[in]  enable        True: Clear the counter value when moving to nextstate. False: otherwise
 */
void HalEla_EnableCountClear(TrigStateId_t state, bool enable);

/**
 *  @brief Enables or disables to reset the ELA counter after a trigger signal comparison match.
 *
 *  @param[in]  state         ELA trigger state id.
 *  @param[in]  enable        True: Reset the counter after a Trigger Signal comparison match. False: otherwise
 */
void HalEla_EnableCountReset(TrigStateId_t state, bool enable);

/**
 *  @brief Configures ELA counter source.
 *
 *  @param[in]  state         ELA trigger state id.
 *  @param[in]  cntSrc        Counter source select.
 */
void HalEla_ConfigCountSrc(TrigStateId_t state, TrigCntSrc_t cntSrc);

/**
 *  @brief Configures ELA trace control.
 *
 *  @param[in]  state         ELA trigger state id.
 *  @param[in]  trace         ELA trace control setting, decide which condtion to record trace
 *  @param[in]  twbSel        Trace write byte select (16 bits), decide which bit range should be written, [0]: 0-7 bits, [1]: 8-15 bits, ... , [15]: 120-127 bits
 */
void HalEla_ConfigTraceCtrl(TrigStateId_t state, TraceCtrl_t trace, uint32_t twbSel);

/**
 *  @brief Configures ELA trigger state condition.
 *
 *  @param[in]  configParam   ELA trigger condition's configuration parameters.
 *  @param[in]  state         ELA trigger state id.
 */
void HalEla_ConfigTriggerCondition(TrigConfig_t configParam, TrigStateId_t state);

/**
 *  @brief Checks ELA architecture information is correct or incorrect.
 *
 *  @return     Error_t       cEcNoError: correct
 *                            cEcError: incorrect
 */
Error_t HalEla_CheckArchInfo(void);

/**
 *  @brief Checks ELA device type is correct or incorrect.
 *
 *  @return     Error_t       cEcNoError: correct
 *                            cEcError: incorrect
 */
Error_t HalEla_CheckDeviceType(void);

//-----------------------------------------------------------------------------
//  Public Inline Function Definitions
//-----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif
