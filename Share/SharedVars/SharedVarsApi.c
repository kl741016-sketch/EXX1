// ============================================================================
//
//     Copyright (c) Marvell Corporation 2000-2012  -  All rights reserved
//
//  This computer program contains confidential and proprietary information,
//  and  may NOT  be reproduced or transmitted, in whole or in part,  in any
//  form,  or by any means electronic, mechanical, photo-optical, or  other-
//  wise, and  may NOT  be translated  into  another  language  without  the
//  express written permission from Marvell Corporation.
//
// ============================================================================
// =      C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L       =
// ============================================================================
//
//! @file
//! @brief Shared variables declaration
//!
//=============================================================================

// #pragma import(__use_no_semihosting)
// #pragma import(__use_no_heap_region)
//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "AutoInit.h"
#include "SharedVarsApi.h"
#include "FwConfig.h"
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
//  Private function prototype definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
void SharedVarsApi_OneTimeInit(void)
{
    #if (LOADER  == DISABLE)
    #if (_CLUSTER_ == 0 && _CORE_ == 0)

    smFlagInitCache = false;

    // // Init IDS variable
    smHoldCpuX = FALSE;
    smDramC0FtlFragTblAddr  = 0;
    smDramC0FtlRootTblAddr  = 0;
    smDramC0FtlRootIdxAddr  = 0;
    smLutDramSporInfo       = 0;//Init SPor Addr
    smTTDisable             = 0;
    smPerstCheck            = FALSE;
    smResetWaitMcodCheckCnt = 0;
    #endif
    #endif
}

#if (THERMAL_THROTTLING_CONTROL == true)
void SharedVarApi_ThermalThrottlingDisable (bool disable)
{
    smTTDisable = disable;
}
#endif

DRAM_CODE void SharedVarApi_SetLedPattern(uint32_t PatternIdx)
{
    smLedBlinkInfo.BlinkPatternIdx = PatternIdx;
    smLedBlinkInfo.BlinkByteIdx    = 0;
    smLedBlinkInfo.BlinkCnt        = 0;
}
/* End of File */
