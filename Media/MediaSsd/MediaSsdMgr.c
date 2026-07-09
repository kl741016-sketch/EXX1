// =================================================================================
//
//  Copyright (C) 2020 Marvell International Ltd.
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
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"
#include "MemIo.h"
#include "SharedVarsSoc.h"
#include "MediaSsdMgr.h"
#include "Media.h"
#include "Fio.h"

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Constants definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

// SSD

IDS_CLU_SHARED_DATA    FlcSsdEntry_t*  smMediaSSD;
//-----------------------------------------------------------------------------
/**
    Media init SSD Entry
**/
//-----------------------------------------------------------------------------
DRAM_CODE void MediaSsdMgr_OneTimeInit(void)
{
#if ((_CPU_FUNC_ == CPU_FUNC_MEDIA_MAIN) || (LOADER == ENABLE))
    smMediaSSD  = MEM_AllocSids(SSD_MEMORY_SIZE, sizeof(uint32_t));
    MEM_CLR(&smMediaSSD[0], SSD_MEMORY_SIZE);

    D_PRINTF("[MEDA] SSD BASE|%X\n", smMediaSSD);
#endif
}

//-----------------------------------------------------------------------------
/**
    Init Media Ssd lin list

    @param[in]  Pointer of Ssd
    @param[in]  numberOfSsd     number of SSD entries

**/
//-----------------------------------------------------------------------------
void MediaSsdMgr_InitSsd(FlcSsdEntry_t* pSsd, uint16_t numberOfSsd)
{
    uint16_t idx, startIdx = GET_MSSD_INDEX_FROM_PTR(pSsd);

    for (idx = 0; idx < numberOfSsd; idx++)
    {
        if (idx == (numberOfSsd - 1))
        {
            pSsd->NEXTSSD_INDEX = startIdx;
        }
        else
        {
            pSsd->NEXTSSD_INDEX = startIdx + (idx + 1);
        }
        pSsd = GET_MSSD_PTR_FROM_INDEX(pSsd->NEXTSSD_INDEX);
    }
}

//-----------------------------------------------------------------------------
/**
    Init Media Ssd lin list

    @param[in]  Pointer of Ssd
    @param[in]  startAddr
    @param[in]  endAddr
**/
//-----------------------------------------------------------------------------
inline void MediaSsdMgr_SetSsd(FlcSsdEntry_t* pSsd, uint64_t startAddr, uint64_t endAddr)
{
    NvmeSsd_t* pSsdTable = (NvmeSsd_t*)pSsd;
    NvmeSsd_t  tempSsdTable;

    startAddr = startAddr >> SSD_ADDR_SHIFT;
    endAddr = endAddr >> SSD_ADDR_SHIFT;

    tempSsdTable.startAddress         = U64_TO_U32_L(startAddr);
    tempSsdTable.endAddress           = U64_TO_U32_L(endAddr);
    tempSsdTable.w3.SUBSEG_STARTADDR1 = U64_TO_U32_H(startAddr);
    tempSsdTable.w3.SUBSEG_ENDADDR1   = U64_TO_U32_H(endAddr);

    MEM_COPY(&(pSsdTable->word3_all16), &(tempSsdTable.word3_all16), (sizeof(NvmeSsd_t) - sizeof(uint16_t)));

    // pSsd->SUBSEG_STARTADDR1 = (U64_TO_U32_H(startAddr));
    // pSsd->SUBSEG_STARTADDR0 = (U64_TO_U32_L(startAddr));
    // pSsd->SUBSEG_ENDADDR1 = (U64_TO_U32_H(endAddr));
    // pSsd->SUBSEG_ENDADDR0 = (U64_TO_U32_L(endAddr)); // HW always works in Word(4 bytes) mode
}

/***********************************************************************************
*                                                                                  *
* Private Functions                                                                *
*                                                                                  *
***********************************************************************************/
