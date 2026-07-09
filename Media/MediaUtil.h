// =================================================================================
//
//  Copyright (C) 2019 Marvell International Ltd.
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

#pragma once

//=============================================================================
//
//! @file MediaUtil.h
//! @brief Header file for Media Utility.
//!
//=============================================================================
#include "Fcl.h"

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define MAKE_PATTERN(CH,CE,LUN,BLOCKPLANE,WL,SUBPAGE,AU)  (((CH)<<28)|((CE)<<24)|((LUN)<<23)|((BLOCKPLANE)<<14)|((WL)<<4)|((SUBPAGE)<<2)|(AU))
#define GET_REMAINDER(NUM,DIV)                            ((NUM)-(DIV)*((NUM)/(DIV)))

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief Shift bit method
typedef enum
{
    cShiftChannelCeLunWl,                                 ///< channel->ce->lun->wl
    cShiftChannelLunCeWl                                  ///< channel->lun->ce->wl
} ShiftBitMethod_t;

/// @}
/// @brief NAND command mode
typedef enum
{
    cNandCmdNormal,                                        ///< Normal operation
    cNandCmdLong,                                          ///< Long(Raw) operation
    cNandCmdPageRegHost,                                   ///< Page register to/From Host
    cNandCmdModeEnd                                        ///< End of Cmd Mode
} NandCmdMode_t;

//-----------------------------------------------------------------------------
//  Exported variable reference
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Exported function reference
//-----------------------------------------------------------------------------
void Media_CalculatBitShift(uint32_t method, uint32_t channels, uint32_t ces, uint32_t luns, uint32_t wls, uint32_t subPages, uint32_t *pShift, uint32_t enDisableDebug);
void Media_FillBufferPattern(FclCmd_t const *pFclCmd, bool bUseRandomData);
#if 0
uint32_t Media_CompareBuffer(FclCmd_t const *pFclCmd);
#endif
void Media_BufferCompare(uint8_t *src,uint8_t *dest, uint32_t length);
Error_t Media_BufferCompareWithFixedPattern(uint32_t *src, uint32_t pattern, uint32_t dwLength);
