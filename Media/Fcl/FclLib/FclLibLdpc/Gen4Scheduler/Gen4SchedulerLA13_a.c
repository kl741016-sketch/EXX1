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
//! @brief Gen4 LDPC Schduler LA13 a.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "FclLibEcu.h"
#include "MemIo.h"
#include "AutoInit.h"
#include "MemorySection.h"
#include "Gen4SchedulerLA13_a.h"

//-----------------------------------------------------------------------------
//  const staticants definitions
//-----------------------------------------------------------------------------
ATTR_SECTION(ldpc_data) const static uint8_t  gLDPCSchCodeName[]  = LDPC_SCHEDULER_STRING_LA13;
ATTR_SECTION(ldpc_data) const static uint32_t gLDPCSchDecCode[] ATTR_ALIGNED(8) = LA13_DEC_GEN4;
ATTR_SECTION(ldpc_data) const static uint32_t gLDPCSchEncCode[] ATTR_ALIGNED(8) = LA13_ENC_GEN4;
ATTR_SECTION(ldpc_data) const static uint16_t gLDPCSchParitySize  = LA13_PARITY_SIZE;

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
static void LdpcSchLA13aOneTimeInit(void)
{
    MEM_COPY((void *)gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pSchName, (void *)gLDPCSchCodeName, sizeof(gLDPCSchCodeName));
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pEncBuf = (uint32_t *)gLDPCSchEncCode;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].pDecBuf = (uint32_t *)gLDPCSchDecCode;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nParitySize = LA13_PARITY_SIZE;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nEncSize = sizeof(gLDPCSchEncCode) / CVT_BYTE_TO_DWORD;
    gLdpcSchManager.pLdpcSchInfo[gLdpcSchManager.index].nDecSize = sizeof(gLDPCSchDecCode) / CVT_BYTE_TO_DWORD;

    (gLdpcSchManager.index)++;
}

DEFINE_INIT_ENTRY(LdpcSchLA13aOneTimeInit, ORDER_LDPC);
