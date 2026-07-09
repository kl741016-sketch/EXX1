// =================================================================================
//
// Copyright (C) 2020 Marvell International Ltd.
// All rights reserved.
//
// This file contains information that is confidential and proprietary to Marvell
// International Ltd. Commercial use of this code is subject to licensing terms
// and is permitted only on semiconductor devices manufactured by or on behalf of
// Marvell International Ltd or its affiliates. Distribution subject to written
// consent from Marvell International Ltd.
//
//
// =================================================================================
// =         C O M P A N Y      P R O P R I E T A R Y      M A T E R I A L         =
// =================================================================================
//=============================================================================
//!
//! @file   HalMbist.c
//! @brief  The Mbist module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "RegMbist.h"
#include "MrvlGen.h"
#include "HalMbist.h"
#include "HalClock.h"
#include "HalCpu.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------
// MBIST action select
typedef enum MbistOperation_t
{
    cMbistDelay   = 0x0,
    cMbistRead   = 0x1,
    cMbistWrite    = 0x2
} MbistOperation_t;

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------
static void MbistReset(uint32_t mbistReset);
static void MbistWrite(uint32_t mbistData);
static uint32_t MbistReadCmp(uint32_t mbistData, uint32_t mbistDataSize);

//-----------------------------------------------------------------------------
//  Private Variable Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Define
//-----------------------------------------------------------------------------
/**
    @brief  Reset tapcon.

    @param[in]  mbistReset, MBIST reset data

    @return  void
**/
void MbistReset(uint32_t mbistReset)
{
     rMbistControl.tapcon.b.TAP_RESET = mbistReset ;
}

/**
    @brief  Write MBIST pattern data.

    @param[in]  mbistData, MBIST data

    @return  void
**/
void MbistWrite(uint32_t mbistData)
{
      rMbistControl.cpu2tap.all =  mbistData ;
 }

/**
    @brief  Read back and compare MBIST result.

    @param[in]  mbistData, expect MBIST data
    @param[in]  mbistDataSize, MBIST data size

    @return  Test result
**/
uint32_t MbistReadCmp(uint32_t mbistData, uint32_t mbistDataSize)
{
      uint32_t testResult;
      testResult =  rMbistControl.cpu2tap.all;
      return ((testResult & mbistDataSize) == (mbistData & mbistDataSize));
}

/**
 *  @brief MBIST binary verify.
 *
 *  @param[in]  pData         the pointer of the MBIST table entry.
 *  @return     Error_t       cEcNoError: if verified success
 *                            cEcError: if verified failed
 *                            cEcInvalidParameter: Input pointer is null
 */
Error_t MbistVerifyChecksum(uint32_t *pData)
{
    if (pData == NULL)
    {
        return cEcInvalidParameter;
    }

    uint32_t i, len, checksum;
    uint32_t sum = 0;
    MbistConfigHeader_t* pHdr = NULL;
    uint8_t* pByte = (uint8_t*)pData;

    pHdr = (MbistConfigHeader_t*)pData;
    len = sizeof(MbistConfigHeader_t) + pHdr->len * sizeof(MbistConfigEntry_t);
    checksum = pHdr->checksum;
    pHdr->checksum = 0;

    for( i = 0; i < len; i++)
    {
        sum += *pByte++;
    }

    pHdr->checksum = checksum;
    if(checksum == sum)
    {
        return cEcNoError;
    }
    return cEcError;
}

//-----------------------------------------------------------------------------
//  Public Function Define
//-----------------------------------------------------------------------------
Error_t HalMbist_Run(MbistTable_t* pData)
{
    Error_t res = MbistVerifyChecksum((uint32_t*)pData);
    if(res == cEcNoError)
    {
        uint32_t entryIndex;
        uint32_t addr;
        for (entryIndex = 0; entryIndex < pData->hdr.len; entryIndex++)
        {
             addr = pData->entry[entryIndex].addr;

             switch ((MbistOperation_t)pData->entry[entryIndex].action)
            {
                 case cMbistDelay:       ///< Delay us
                    HalCpu_DelayUsec(pData->entry[entryIndex].data);
                    break;

                case cMbistRead:       ///< Read register and compare
                    if (!(MbistReadCmp(pData->entry[entryIndex].data, pData->entry[entryIndex].size)))
                    {
                        res = cEcError;
                    }
                    break;

                case cMbistWrite:      ///< Write register
                    if(addr == 0x1011a004)
                    {
                       MbistReset(pData->entry[entryIndex].data);
                    }
                    else
                    {
                       MbistWrite(pData->entry[entryIndex].data);
                    }
                    break;

                default:
                    return cEcInvalidParameter;
                    break;
              }
        }

    }
    return res;
}
