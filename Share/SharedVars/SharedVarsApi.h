#pragma once
// ====================================================================================
//
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
/*
    This computer program contains confidential and proprietary information, and may
    NOT be reproduced or transmitted, in whole or in part, in any form, or by any means
    electronic, mechanical, photo-optical, or otherwise, and may NOT be translated
    into another language without the express written permission from Solid State
    Storage Technology Corporation, SSSTC.
*/
// == Copyright (c) Solid State Storage Technology Corporation - All rights reserved ==
//
//=====================================================================================

//=============================================================================
//
/*
//! @file
//! @brief Shared variables declaration
//!
    FILE:   SharedVarsApi.h

    BRIEF:  SSSTC MODIFIED dedicated version for VAIL
            Shared variables declaration

    STRUCTURE

*/
//
//=============================================================================
#include "SharedVarsSoc.h"


//-----------------------------------------------------------------------------
//  constant definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void SharedVarsApi_OneTimeInit(void);
void SharedVarApi_ThermalThrottlingDisable (bool disable);
void SharedVarApi_SetLedPattern(uint32_t PatternIdx);
/* End of File */
