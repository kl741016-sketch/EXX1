//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "CacheInc.h"
//#include "HldNvme.h"
//#include "HostPartition.h"
#include "HostProtocol.h"
#if 0 //(HOST_NVME_FEATURE_WRITE_ZEROES == FEATURE_SUPPORTED)
include "HostStatistics.h"
#endif
#include "NvmeIoCommands.h"
#include "NvmeStatusCodes.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------
/// @brief NVMe I/O Command structure - Write Zeroes
typedef struct
{
    IoCommandCommon_t DW9_0;    ///< DW9..0

    uint64_t SLBA;          ///< Starting LBA (DW11..10)

    uint32_t NLB:16;        ///< Number of Logical Blocks (DW12 bits[15:00])
    uint32_t reserved12:10; ///< Reserved (DW12 bits[25:16])
    uint32_t PRINFO:4;      ///< Protection Information Field (DW12 bits[29:26])
    uint32_t FUA:1;         ///< Force Unit Access (DW12 bits[30])
    uint32_t LR:1;          ///< Limited Retry (DW12 bits[31])

    uint32_t reserved13;    ///< Reserved  (DW13)

    uint32_t ILBRT;         ///< Initial Logical Block Reference Tag (DW14)

    uint32_t LBAT:16;       ///< Logical Block Application Tag (DW15 bits[15:0])
    uint32_t LBATM:16;      ///< Logical Block Application Tag Mask (DW15 bits[31:16])

} NvmeIoWriteZeroesCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoWriteZeroesCommand_t)==64, "Nvme Io Write Zeroes command size shall be 64");

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
#if 0 //(HOST_NVME_FEATURE_WRITE_ZEROES == FEATURE_SUPPORTED)
ATTR_ALWAYS_INLINE static void MediaWriteRequest(HostCmd_t* pHostCmd);
ATTR_ALWAYS_INLINE static void OnMediaWriteRequestDone(HostCmd_t* pHostCmd);
#endif

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-tpye
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Codes
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    Write zeros command - I/O 08h

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_WriteZeroes(HostCmd_t* pHostCmd)
{
    #if 0 //(HOST_NVME_FEATURE_WRITE_ZEROES == FEATURE_SUPPORTED)

    switch (Cache_ZeroDataWriteRequest(pHostCmd))
    {
        case cCacheMediaRequest:    // Write thru
            MediaWriteRequest(pHostCmd);
            break;

        case cCacheWriteBack:
            if (pHostCmd->error == cEcInvalidParameter)
            {
                pHostCmd->error = MK_NVME_ERROR_CODE(cInvalidFieldIncommand, cGenericCommandStatus, cNoMoreStatusInformation, cDoNotRetry);
            }
            else
            {
                // Send EoC to host
                NvmeCmd_Complete(pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error, true, pHostCmd->ctx.attr.b.xferEoC == cXferEocImmediate);
            }

            break;

        case cCacheOutOfResources:
            HostPartition_SetHostCommandState(pHostCmd, cHcsResourceWait);
            break;

        case cCacheCollision:
            HostPartition_SetHostCommandState(pHostCmd, cHcsOrderWait);
            break;

        case cCacheFullHit:
        case cCacheRequestServiced:
        default:
            HALT();
    }
    #endif

    Debug_Log(cLogHostNonRw, cLogDebug , ("%s\n", __FUNCTION__));
}

#if 0 //(HOST_NVME_FEATURE_WRITE_ZEROES == FEATURE_SUPPORTED)
/**
 * Requests a media data write.
 *
 * @param[in]   pHostCmd      Host command queue pointer
 */
void MediaWriteRequest(HostCmd_t* pHostCmd)
{
    SetHcmdHandler(pHostCmd, OnMediaWriteRequestDone);

    if (Cache_MediaWriteRequest(pHostCmd) == cEcOutOfResources)
    {
        // No resources available to submit the request, try again later.
        SetHcmdHandler(pHostCmd, MediaWriteRequest);
        HostPartition_SetHostCommandState(pHostCmd, cHcsResourceWait);
    }
}

/**
 * Media write request done call-back function.
 *
 * @param[in]   pHostCmd      Host command queue pointer
 */
void OnMediaWriteRequestDone(HostCmd_t* pHostCmd)
{
    Cache_OnMediaWriteRequestDone(pHostCmd);

    if (pHostCmd->error == cEcNoError)
    {
        // Send EoC to host
        NvmeCmd_Complete(pHostCmd->ctx.cmdId, &pHostCmd->sdb, pHostCmd->ctx.error, true, pHostCmd->ctx.attr.b.xferEoC == cXferEocImmediate);
    }
    else
    {
        NvmeCmd_MediaError(pHostCmd);
    }

    HostStatistics_MediaWriteDone(pHostCmd);
}
#endif
