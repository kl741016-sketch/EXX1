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
//! @brief Gen5 LDPC Schduler O5 b.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "FclLibEcu.h"
#include "MemIo.h"
#include "AutoInit.h"
#include "MemorySection.h"
#include "Gen5SchedulerO5_b.h"
#include "Debug.h"

//-----------------------------------------------------------------------------
//  const staticants definitions
//-----------------------------------------------------------------------------
ATTR_SECTION(ldpc_data) const uint8_t  gLDPCSchCodeNameO5b[] = LDPC_SCHEDULER_STRING_O5;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchDecCodeO5b[] ATTR_ALIGNED(8) = O5_DEC_GEN5;
ATTR_SECTION(ldpc_data) const uint32_t gLDPCSchEncCodeO5b[] ATTR_ALIGNED(8) = O5_ENC_GEN5;
ATTR_SECTION(ldpc_data) const uint16_t gLDPCSchParitySizeO5b = O5_PARITY_SIZE;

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
static void LdpcSchO5bOneTimeInit(void)
{
    MEM_COPY((void *)gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pSchName, (void *)gLDPCSchCodeNameO5b, sizeof(gLDPCSchCodeNameO5b));
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pEncBuf = (uint32_t *)gLDPCSchEncCodeO5b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pDecBuf = (uint32_t *)gLDPCSchDecCodeO5b;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nParitySize = O5_PARITY_SIZE;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nEncSize = sizeof(gLDPCSchEncCodeO5b);
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nDecSize = sizeof(gLDPCSchDecCodeO5b);

    (gLdpcSchManager.index)++;
}

DEFINE_INIT_ENTRY(LdpcSchO5bOneTimeInit, ORDER_LDPC);
