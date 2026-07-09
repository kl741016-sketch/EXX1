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
//! @brief
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "MemorySection.h"
MODULE_SECTION_ITCM

#include "CacheInc.h"
#include "HldHost.h"
#include "HldNvme.h"
#include "HostLbaFormat.h"
#include "HostProtocol.h"
#include "MemAlloc.h"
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
/// @brief NVMe I/O Command structure - Compare
typedef struct
{
    IoCommandCommon_t DW9_0;    ///< DW9..0

    uint64_t SLBA;          ///< Starting LBA (DW11..10)

    uint32_t NLB:16;        ///< Number of Logical Blocks (DW12[15:0])
    uint32_t reserved12:10; ///< Reserved (DW12[25:16])
    uint32_t PRINFO:4;      ///< Protection Information Field (DW12[29:26])
    uint32_t FUA:1;         ///< Force Unit Access (DW12[30])
    uint32_t LR:1;          ///< Limited Retry (DW12[31])

    uint32_t reserved13;    ///< DW13

    uint32_t EILBRT;        ///< Expected Initial Logical Block Reference Tag (DW14)
    uint32_t ELBAT:16;      ///< Expected Logical Block Application Tag (DW15[15:0])
    uint32_t ELBATM:16;     ///< Expected Logical Block Application Tag Mask (DW15[31:16])

} NvmeIoCompareCommand_t;
COMPILE_ASSERT(sizeof(NvmeIoCompareCommand_t)==64, "NVMe command size shall be 64");

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------

static void OnDataTransferDone(HostCmd_t* pHostCmd);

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

    @param[in]  pHostCmd   Host command queue pointer
**/
//-----------------------------------------------------------------------------
void NvmeCmd_Compare(HostCmd_t* pHostCmd)
{
#if 0
    uint32_t hlbuDataSize   = HostLbaFormat_GetLbuDataSize(gNvmeIfMgr.ns[pHostCmd->addrInfo.flags.bits.nsId0].LBAF);
    uint32_t transferSize   = pHostCmd->addrInfo.flags.bits.nb * hlbuDataSize;
    void*    pCompareBuffer = MEM_AllocBuffer(transferSize, 4);

    Debug_Log(cLogHostNonRw, cLogDebug,("%s\n", __FUNCTION__));
  #if (((_SOC_ == 1098) || ((_SOC_ == 1320) || (_SOC_ == 1321) || (_SOC_ == 1322)) || (_SOC_ == 1084) || (_SOC_ == 1100)) && FIX_DATA_UNIT_COMPARE_COMMAND_SSDD9704 == ENABLE)
    pHostCmd->attr.b.DuSizeSetByFw = 1;
  #endif
    HostProtocol_TransferWholeData(pHostCmd, pCompareBuffer, transferSize, cAutoFreeBuffer, &OnDataTransferDone);
#endif
}

//-----------------------------------------------------------------------------
//  Private functions
//-----------------------------------------------------------------------------

/**
 *  Called when the data transfer completed.
 *
 *  @param[in ] pHostCmd  the command
 */
void OnDataTransferDone(HostCmd_t* pHostCmd)
{
    if (pHostCmd->error == cEcNoError)
    {
#if (OVER4G_RAMDRIVE_SUPPORT != ENABLE)
        if (Cache_Compare(pHostCmd, (void*)pHostCmd->bufDesc.bufferAddress) != cEcNoError)
#else
        if (Cache_Compare(pHostCmd, pHostCmd->bufDesc.bufferAddress) != cEcNoError)
#endif

        {
            pHostCmd->error = MK_NVME_ERROR_CODE(cCompareFailure, cMediaErrors, cNoMoreStatusInformation, cDoNotRetry);
        }
    }
}
