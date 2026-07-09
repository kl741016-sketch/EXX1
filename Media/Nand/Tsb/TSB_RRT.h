/*

* **********************************************************

* (c) Copyright Kioxia Corporation 2023 All Rights Reserved.

* Confidential.

* **********************************************************

*/
//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#pragma once
#include "SysTypes.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

#define MAX_1BRETRY_ROW         21
#define MAX_1BRETRY_COL        (3 + 1) //TLC+SLC
#define GET_RETRY_VOLTAGE_STAGE(V, I)    ((uint32_t) gVoltageStageList[V][I])

// Soft Read Level
#define MAX_2BRETRY_SOFT_ROW    (2)
#define MAX_2BRETRY_SOFT_COL    (9)

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------
extern uint32_t gVoltageStageList[MAX_1BRETRY_ROW][MAX_1BRETRY_COL];

extern U8       gVoltageSoftLevel_TLC[MAX_2BRETRY_SOFT_ROW][MAX_2BRETRY_SOFT_COL];
extern U8       gDlaOfst_General[3][3];
extern U8       gDlaOfst_LAYER_55_111[3][3];

