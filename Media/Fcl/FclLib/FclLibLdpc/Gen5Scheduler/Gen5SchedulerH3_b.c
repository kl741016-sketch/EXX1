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
//! @brief Gen5 LDPC Schduler H3 b.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "FclLibEcu.h"
#include "MemIo.h"
#include "AutoInit.h"
#include "MemorySection.h"
#include "Gen5SchedulerH3_b.h"
#include "Debug.h"

//-----------------------------------------------------------------------------
//  const staticants definitions
//-----------------------------------------------------------------------------
ATTR_SECTION(ldpc_data) const uint8_t  gLDPCSchCodeNameH3b[] = LDPC_SCHEDULER_STRING_H3;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchDecCodeH3b[] ATTR_ALIGNED(8) = H3_DEC_GEN5;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchEncCodeH3b[] ATTR_ALIGNED(8) = H3_ENC_GEN5;
ATTR_SECTION(ldpc_data) const uint16_t gLDPCSchParitySizeH3b = H3_PARITY_SIZE;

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
static void LdpcSchH3bOneTimeInit(void)
{
    MEM_COPY((void *)gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pSchName, (void *)gLDPCSchCodeNameH3b, sizeof(gLDPCSchCodeNameH3b));
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pEncBuf = (uint32_t *)gLDPCSchEncCodeH3b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pDecBuf = (uint32_t *)gLDPCSchDecCodeH3b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nParitySize = H3_PARITY_SIZE;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nEncSize = sizeof(gLDPCSchEncCodeH3b);
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nDecSize = sizeof(gLDPCSchDecCodeH3b);

    (gLdpcSchManager.index)++;
}

DEFINE_INIT_ENTRY(LdpcSchH3bOneTimeInit, ORDER_LDPC);
