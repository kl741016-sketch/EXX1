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
//! @file   Ela.h
//! @brief  The ELA module routines head file.
//!
//=============================================================================
#pragma once

//-----------------------------------------------------------------------------
// Dependencies
//-----------------------------------------------------------------------------
#include "HalEla.h"

//-----------------------------------------------------------------------------
// Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Public Data Type Definitions
//-----------------------------------------------------------------------------

/// ELA trigger setting
typedef struct ElaSetting_t
{
    TrigConfig_t configParam;    ///< Trigger condition parameter
    TraceCtrl_t trace;           ///< Trace control
    uint32_t twbSel;             ///< Trace write byte select
    TrigCntSrc_t cntSrc;         ///< Counter source
    bool loopCntBrk;             ///< Loop counter break
    bool cntClr;                 ///< Counter clear
    bool cntRst;                 ///< Counter reset
} ElaSetting_t;

/// Dram operation select
typedef enum DramOp_t
{
    cElaDramClear = 0,           ///< Clear dram data
    cElaDramDump                 ///< Dump dram data
} DramOp_t;

/// ELA operation select
typedef enum ElaOp_t
{
    cPreCtrl = 0,            ///< ELA control setting
    cStateCtrl,              ///< Trigger state control setting
    cStateCondition,         ///< Trigger state condition setting
    cStateMask               ///< Trigger state mask setting
} ElaOp_t;

/// ELA operation structure
typedef union ElaOperation_t
{
    struct
    {
        uint32_t para0;      ///< Input parameter 0
        uint32_t para1;      ///< Input parameter 1
        uint32_t para2;      ///< Input parameter 2
        uint32_t para3;      ///< Input parameter 3
        uint32_t para4;      ///< Input parameter 4
        uint32_t para5;      ///< Input parameter 5
        uint32_t para6;      ///< Input parameter 6
        uint32_t para7;      ///< Input parameter 7
        uint32_t para8;      ///< Input parameter 8
        uint32_t para9;      ///< Input parameter 9
    } InputParam;

    struct
    {
        uint32_t preAction;  ///< ELA pre-trigger action
        uint32_t interval;   ///< Set for ATB interval
        uint32_t value;      ///< Set for ATB transactions ID
        uint32_t rserved0;   ///< Reserved 0
        uint32_t rserved1;   ///< Reserved 1
        uint32_t rserved2;   ///< Reserved 2
        uint32_t rserved3;   ///< Reserved 3
        uint32_t rserved4;   ///< Reserved 4
        uint32_t rserved5;   ///< Reserved 5
        uint32_t rserved6;   ///< Reserved 6
    } PreCtrl;

    struct
    {
        uint32_t stateId;    ///< Trigger state Id
        uint32_t sigGrpId;   ///< Signal group Id
        uint32_t trace;      ///< Trace control
        uint32_t cntSrc;     ///< Counter source
        uint32_t cntComp;    ///< Counter value used for comparison
        uint32_t twbSel;     ///< Trace write byte select
        uint32_t rserved0;   ///< Reserved 0
        uint32_t rserved1;   ///< Reserved 1
        uint32_t rserved2;   ///< Reserved 2
        uint32_t rserved3;   ///< Reserved 3
    } StateCtrl;

    struct
    {
        uint32_t stateId;       ///< Trigger state Id
        uint32_t altCondition;  ///< Alternative condition or not. 0: not alternative condition; 1: alternative condition
        uint32_t compSel;       ///< Comparison mode select
        uint32_t compType;      ///< Comparison type
        uint32_t nextState;     ///< Next trigger state
        uint32_t action;        ///< Trigger action
        uint32_t compCtrl;      ///< Comparator control
        uint32_t rserved0;      ///< Reserved 0
        uint32_t rserved1;      ///< Reserved 1
        uint32_t rserved2;      ///< Reserved 2
    } StateCondition;

    struct
    {
        uint32_t stateId;     ///< Trigger state Id
        uint32_t sigMask0;    ///< Signal mask used for [31:0]
        uint32_t sigMask1;    ///< Signal mask used for [63:32]
        uint32_t sigMask2;    ///< Signal mask used for [95:64]
        uint32_t sigMask3;    ///< Signal mask used for [127:96]
        uint32_t sigComp0;    ///< Signal compare value used for [31:0]
        uint32_t sigComp1;    ///< Signal compare value used for [63:32]
        uint32_t sigComp2;    ///< Signal compare value used for [95:64]
        uint32_t sigComp3;    ///< Signal compare value used for [127:96]
        uint32_t qual;        ///< Signal qualifier. [3:0]: used for qualifier mask; [7:4]: used for qualifier compare value
    } StateMask;
} ElaOperation_t;

//-----------------------------------------------------------------------------
// Public interface functions
//-----------------------------------------------------------------------------

/**
 *  @brief Enables or disalbes ELA
 *
 *  @param[in]  enable     Enable ELA if '1', disable ELA if '0'.
 */
void Ela_Enable(bool enable);

/**
 *  @brief configure ELA operation setting.
 *
 *  @param[in]  operation  ELA operation select.
 *  @param[in]  elaOp      ELA operation input parameters.
 */
void Ela_Configuration(uint32_t operation, ElaOperation_t elaOp);

/**
 *  @brief Process DRAM operation.
 *
 *  @param[in]  operation       DRAM operation select.
 *  @param[in]  startAddress    Start address.
 *  @param[in]  testSize        test length. (unit: BYTE) 
 */
void Ela_ProcessDramOp(uint32_t operation, uint32_t startAddress, uint32_t testSize);

//-----------------------------------------------------------------------------
// Inline functions
//-----------------------------------------------------------------------------
