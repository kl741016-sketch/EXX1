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

//=============================================================================
//
//! @file
//! @brief Gen5 LDPC Schduler I4 b.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "FclLibEcu.h"
#include "MemIo.h"
#include "AutoInit.h"
#include "MemorySection.h"
#include "Gen5SchedulerI4_b.h"
#include "Debug.h"

//-----------------------------------------------------------------------------
//  const staticants definitions
//-----------------------------------------------------------------------------
ATTR_SECTION(ldpc_data) const uint8_t  gLDPCSchCodeNameI4b[] = LDPC_SCHEDULER_STRING_I4;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchDecCodeI4b[] ATTR_ALIGNED(8) = I4_DEC_GEN5;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchEncCodeI4b[] ATTR_ALIGNED(8) = I4_ENC_GEN5;
ATTR_SECTION(ldpc_data) const uint16_t gLDPCSchParitySizeI4b = I4_PARITY_SIZE;

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------
#define CVT_BYTE_TO_DWORD           (4)                       ///< Convert BYTE to DWORD
//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------
extern FclLibEcuLdpcSchManager_t gLdpcSchManager;

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    LDPC Scheduler File Onetime Init, Mainly get the information, for example,\
LDPC Scheduler file name, encoder codes, decoders codes, parity.

    @return error code
**/
//-----------------------------------------------------------------------------
static void LdpcSchI4bOneTimeInit(void)
{
    MEM_COPY((void *)gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pSchName, (void *)gLDPCSchCodeNameI4b, sizeof(gLDPCSchCodeNameI4b));
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pEncBuf = (uint32_t *)gLDPCSchEncCodeI4b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pDecBuf = (uint32_t *)gLDPCSchDecCodeI4b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nParitySize = I4_PARITY_SIZE;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nEncSize = sizeof(gLDPCSchEncCodeI4b);
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nDecSize = sizeof(gLDPCSchDecCodeI4b);

    (gLdpcSchManager.index)++;
}

DEFINE_INIT_ENTRY(LdpcSchI4bOneTimeInit, ORDER_LDPC);
