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
//! @file MediaUtil.c
//! @brief Source file for Media Utility.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files
//-----------------------------------------------------------------------------
#include "BuildPkg.h"

#include "Media.h"
#include "Fcl.h"
#include "NandPkg.h"
#include "MediaUtil.h"
#include "MemorySection.h"
#include "MemIo.h"
#include "HalTimer.h"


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

//-----------------------------------------------------------------------------
//  Imported data proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type without header include
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public function definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Calculate bit shift.\n

    @param[in] method               method to shift
    @param[in] channels             # of channel
    @param[in] ces                  # of ce
    @param[in] luns                 # of lun
    @param[in] wls                  # of wl
    @param[in] subPages             # of subpage
    @param[out] pShift              shift pointer
    @param[in] enDisableDebug       enable or disable debug(0:Disable, 1:Enable)

    @return none
**/
//-----------------------------------------------------------------------------
void Media_CalculatBitShift(uint32_t method, uint32_t channels, uint32_t ces, uint32_t luns, uint32_t wls, uint32_t subPages, uint32_t *pShift, uint32_t enDisableDebug)
{
    uint32_t channelsBits = 0;
    uint32_t channelsShift = 0;
    uint32_t cesBits = 0;
    uint32_t cesShift = 0;
    uint32_t lunsBits = 0;
    uint32_t lunsShift = 0;
    uint32_t wlsBits = 0;
    uint32_t wlsShift = 0;
    uint32_t subPagesBits = 0;
    uint32_t subPagesShift = 0;

    if (channels>1)
    {
        channelsBits = LOG2(channels-1)+1;
    }
    if (ces>1)
    {
        cesBits = LOG2(ces-1)+1;
    }
    if (luns>1)
    {
        lunsBits = LOG2(luns-1)+1;
    }
    if (wls>1)
    {
        wlsBits = LOG2(wls-1)+1;
    }
    if (subPages>1)
    {
        subPagesBits = LOG2(subPages-1)+1;
    }

    switch (method)
    {
        case cShiftChannelCeLunWl:
            // channel->ce->lun->wl->subPage
            channelsShift = 0;
            cesShift      = channelsBits;
            lunsShift     = channelsBits+cesBits;
            wlsShift      = channelsBits+cesBits+lunsBits;
            subPagesShift = channelsBits+cesBits+lunsBits+wlsBits;
            break;
        case cShiftChannelLunCeWl:
            // channel->lun->ce->wl->subPage
            channelsShift = 0;
            lunsShift     = channelsBits;
            cesShift      = channelsBits+lunsBits;
            wlsShift      = channelsBits+cesBits+lunsBits;
            subPagesShift = channelsBits+cesBits+lunsBits+wlsBits;
            break;
        default:
            break;
    }

    pShift[0] = channelsShift;
    pShift[1] = cesShift;
    pShift[2] = lunsShift;
    pShift[3] = wlsShift;
    pShift[4] = subPagesShift;
    pShift[5] = channelsBits+cesBits+lunsBits+wlsBits+subPagesBits;

    if (enDisableDebug == ENABLE)
    {
        Debug_Log(cLogMedia, cLogDebug, ("BitShift METHOD:%d CH:%d(%d) CE:%d(%d) LUN:%d(%d) WL:%d(%d) SUBPAGE:%d(%d) BLOCKPLANE:%d\n"
                 , method
                 , pShift[0]
                 , channelsBits
                 , pShift[1]
                 , cesBits
                 , pShift[2]
                 , lunsBits
                 , pShift[3]
                 , wlsBits
                 , pShift[4]
                 , subPagesBits
                 , pShift[5]));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Fill buffer with .\n

    @param[in] pFclCmd                 Pointer to the availabe FCL command
    @param[in] bUseRandomData          Using the random data or not
                                       TRUE: Using the random data
                                       FALSE: Not using the random data

    @return none
**/
//-----------------------------------------------------------------------------
void Media_FillBufferPattern(FclCmd_t const *pFclCmd, bool bUseRandomData)
{
    uint32_t channel = pFclCmd->pMediaCtx->u.l2p.fields.channel;
    uint32_t ce = pFclCmd->pMediaCtx->u.l2p.fields.ce;
    uint32_t lun = pFclCmd->pMediaCtx->u.l2p.fields.lun;
    uint32_t blockPlane = SET_L2P_BLOCKPLANE(pFclCmd->pMediaCtx->u.l2p.fields.block, pFclCmd->pMediaCtx->u.l2p.fields.plane);
    uint32_t wl = pFclCmd->pMediaCtx->u.l2p.fields.page;
    uint32_t subPage = 0;
    uint32_t hostCmdIdx = pFclCmd->pMediaCtx->hostCmdIndex;
    uint32_t auFormatIdx = pFclCmd->pMediaCtx->dataFormat;
    uint32_t *pBuffer = (uint32_t *)pFclCmd->pMediaCtx->pBuffer;
    uint32_t hlbaLocation;
    uint32_t planeCount;
    uint32_t plane;
    uint32_t subPageCount;
    uint32_t correlatedPageCount;
    uint32_t correlatedPage;
    uint32_t auCount = 0;
    uint32_t au = 0;
    uint32_t pattern;
    uint32_t transferSize = 0;
    uint32_t size;

    if (pFclCmd->pMediaCtx->xlcMode == cNonSlcMode)
    {
        wl = pFclCmd->pMediaCtx->u.l2p.fields.page / NAND_BITS_PER_CELL;
        subPage = pFclCmd->pMediaCtx->u.l2p.fields.page % NAND_BITS_PER_CELL;
    }

    ///< Read operation
    if (pFclCmd->pMediaCtx->ioOpCode == cIoRead)
    {
        ASSERT(pFclCmd->pMediaCtx->auCount);

        auCount = pFclCmd->pMediaCtx->auCount;
        au = 0;

        if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
        {
            do
            {
                transferSize = NAND_PAGE_SIZE / NAND_AUS_PER_PAGE;

                ASSERT(transferSize);

                MemFillU32(pBuffer, 0xDEADBEEF, (transferSize));
                au++;
                pBuffer += (transferSize / sizeof(uint32_t));
            }
            while (--auCount);
        }
        else
        {
            do
            {
                MemFillU32(pBuffer, 0xDEADBEEF, (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize));
                au++;
                pBuffer += (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize)/sizeof(uint32_t);
            }
            while (--auCount);
        }

        return;
    }

    ///< Write operation
    ///< For SLC mode
    if ((pFclCmd->pMediaCtx->xlcMode == cSlcMode) || (pFclCmd->attributes.bits.nandCmdMode == cNandCmdPageRegHost))
    {
        planeCount = pFclCmd->pMediaCtx->planeCount;
        plane = 0;
        do
        {
            auCount = NAND_AUS_PER_PAGE;
            au = 0;
            do
            {
                uint32_t auSize;

                if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
                {
                    auSize = NAND_PAGE_SIZE / NAND_AUS_PER_PAGE;
                }
                else
                {
                    auSize = (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize) / sizeof(uint32_t);
                }

                do
                {
                    if (!bUseRandomData)
                    {
                        pattern = MAKE_PATTERN(channel, ce, lun, blockPlane+plane, wl, subPage, au);
                    }
                    else
                    {
                        SRAND(HalTimer_ReadGlobalTimerTick());
                        pattern = RAND();
                    }

                    ///< Data buffer
                    MemFillU32(pBuffer, pattern, sizeof(uint32_t));
                    pBuffer++;
                }
                while (--auSize);
                au++;
            }
            while (--auCount);
            plane++;
        }
        while (--planeCount);
        return;
    }

    ///< For TLC mode
    subPageCount = NAND_SUBPAGES_PER_WL;
    correlatedPageCount = NandPkg_GetPageType(wl * cTlcPage + subPage);
    correlatedPage = 0;
    do
    {
        planeCount = pFclCmd->pMediaCtx->planeCount;
        plane = 0;
        do
        {
            auCount = NAND_AUS_PER_PAGE;
            au = 0;
            do
            {
                uint32_t auSize;

                if (pFclCmd->attributes.bits.nandCmdMode == cNandCmdLong)
                {
                    auSize = NAND_PAGE_SIZE / NAND_AUS_PER_PAGE;
                }
                else
                {
                    auSize = (gFcl.flcEcuAuFmtInfo[auFormatIdx].ecuFmtHlbuSize) / sizeof(uint32_t);
                }

                do
                {
                    if (!bUseRandomData)
                    {
                        if (subPageCount == 1)
                        {
                            pattern = MAKE_PATTERN(channel, ce, lun, blockPlane+plane, wl+correlatedPage, 0, au);
                        }
                        else
                        {
                            pattern = MAKE_PATTERN(channel, ce, lun, blockPlane+plane, wl, subPage+correlatedPage, au);
                            // pattern = (plane << 16) | (correlatedPage << 8) | au;
                        }
                    }
                    else
                    {
                        SRAND(HalTimer_ReadGlobalTimerTick());
                        pattern = RAND();
                    }

                    MemFillU32(pBuffer, pattern, sizeof(uint32_t));
                    pBuffer++;
                } while (--auSize);
                au++;
            }
            while (--auCount);
            plane++;
        }
        while (--planeCount);
        correlatedPage++;
    }
    while (--correlatedPageCount);
}

//-----------------------------------------------------------------------------
/**
    @brief Compare buffer between different memory.\n

    @param[in] src                 Pointer to the source address
    @param[in] dest                Pointer to the destination address
    @param[in] length              The compare buffer length(Bytes)
    @return none
**/
//-----------------------------------------------------------------------------
void Media_BufferCompare(uint8_t *src,uint8_t *dest, uint32_t length)
{
    uint32_t miscompareCount = 0;
    uint32_t maxErrorCount = 4;
    uint32_t count = 0;
    ASSERT((src != NULL) && (dest != NULL));

    while (length--)
    {
        if (*src != *dest)
        {
            Debug_Log(cLogMediaEcu, cLogError,("MISCOMPARE (0x%X vs 0x%X) at byte%d (0x%X != 0x%X)\n", src, dest, count, *src, *dest));
            miscompareCount++;
        }

        if (miscompareCount >= maxErrorCount)
        {
            break;
        }
        src++;
        dest++;
        count++;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Compare buffer With Fixed Pattern.\n

    @param[in] src                 Pointer to the source address
    @param[in] pattern             Fixed Pattern
    @param[in] dwLength            The compare buffer length(DW)
    @return none
**/
//-----------------------------------------------------------------------------
Error_t Media_BufferCompareWithFixedPattern(uint32_t *src,uint32_t pattern, uint32_t dwLength)
{
    ASSERT((src != NULL));
    uint32_t readDword = 0;
    uint32_t miscompareCount = 0;

    do
    {
        readDword = *src++;
        if(readDword != pattern)
        {
            Debug_Log(cLogMediaEcu, cLogError,("MISCOMPARE (0x%x) at DW %d (0x%x != 0x%x)\n", src, miscompareCount, *src, pattern));
            miscompareCount++;
            return cEcMisCompare;
        }
    }
    while(--dwLength);
    return cEcNoError;
}
//  Private function definitions
//-----------------------------------------------------------------------------
