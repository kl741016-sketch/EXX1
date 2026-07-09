//-----------------------------------------------------------------------------
//
// Copyright (c) 2000-2016 Marvell International Ltd. and its affiliates.
// All rights reserved.
//
//-----------------------------------------------------------------------------

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Include files:
//-----------------------------------------------------------------------------
#include "BuildPkg.h"


#include "NvmeFetchCmd.h"
#include "HalNvmeDatm.h"
#include "DeviceDataFormat.h"
#include "NvmeSramData.h"
#include "HalNvmeController.h"
#include "HalNvmeCent.h"
#include "HalNvmeCsrm.h"
#include "ArmIntrinsics.h"

#include "NvmeFwia.h"
#include "MemIo.h"
#include "MemAlloc.h"
#include "NvmeCmds.h"
#include "NvmeIoCmds.h"
#include "NvmeAdminCommands.h"


//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private function proto-type definitions:
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeCmdId_t PopAdminCommandFromFwCq(NvmeFwAdmCmd_t** pFwAdmin, HalFwQueueMgr_t *pQueueInfo);
ATTR_ALWAYS_INLINE static NvmeCmdId_t PopAdminCommandFromFwFifo(NvmeFwAdmCmd_t** pFwAdmin);

//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static uint8_t gFwIoCmdDwCnt;
static NvmeFwIoCmdFmtExt_t gFwIoCmd = {0};
static NvmeFwAdmCmd_t gFwAdminCmd = {0};

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------
extern HalFwQueueMgr_t* gNvmeFwiaCq[]; //On R8 C1C0, it's for IO command. On M7 C0, it's for Admin command
//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief Get a Mdl command id and base address of an FW admin command from Command FIFO or Command CQ

    @param[in] pFwAdmin    pointer of FW admin command base address

     @return    Mdl   Mdl command Id
**/
//-----------------------------------------------------------------------------
NvmeCmdId_t Nvme_PopAdminCommand(NvmeFwAdmCmd_t** pFwAdmin)
{
    NvmeCmdId_t mdlCmdId = INVALID_NVME_CID;
    if (FWIA_EN)
    {
        ASSERT(gNvmeFwiaCq[cNvmeFwiaAdminCmdCq] != NULL);
        mdlCmdId = PopAdminCommandFromFwCq(pFwAdmin, gNvmeFwiaCq[cNvmeFwiaAdminCmdCq]);
    }
    else
    {
        mdlCmdId = PopAdminCommandFromFwFifo(pFwAdmin);
    }
    return mdlCmdId;
}

//-----------------------------------------------------------------------------
/**
    @brief NVMe Fetch module initialization

    @param[in]  mode         the command format mode
    @param[in]  entrySize    the structure size of the FW IO Command entry,in Dws unit
    @param[in]  fdbm         CMDF fetch DW bitmap in Mixed Format Mode

    @return     N/A
**/
//-----------------------------------------------------------------------------
void Nvme_InitFetchMode(NvmeCmdfCmdFmtMode_t mode, uint8_t entrySize, uint32_t fdbm)
{
    gFwIoCmdDwCnt = entrySize;
    MEM_CLR((void*)&gFwIoCmd, sizeof(gFwIoCmd));
    HalNvme_CmdfSetCmdFmtMode(mode, entrySize, fdbm);
}

/***********************************************************************************
* *                                                                                *
* Private Function Definitions *                                                    *
* *                                                                                *
***********************************************************************************/

//-----------------------------------------------------------------------------
/**
    @brief Get a admin command data block from Command Tcm.

    @param[in] pCdbBuf      CDB buffer pointer
    @param[in] wholeCdb     copy whole CDB or partial for speed

    @return    HldCmdId_t   HLD command Id
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeCmdId_t PopAdminCommandFromFwCq(NvmeFwAdmCmd_t** pFwAdmin, HalFwQueueMgr_t *pQueueInfo)
{
    uint16_t functionId;

    *pFwAdmin = REINTERPRET_CAST(NvmeFwAdmCmd_t*, HalNvme_FwiaPopStandaloneCqEntry(pQueueInfo, sizeof(NvmeFwAdmCmd_t) / 4));
    if (*pFwAdmin == NULL)
    {
        return INVALID_NVME_CID;
    }

    /// restore command Id
    functionId = (uint16_t)((REINTERPRET_CAST(NvmeFwAdmCmd_t*, *pFwAdmin))->DW0.b.FID);

    /// Retrun a cmdIndex, a function id and an admin mark.
    return (NvmeCmdId_t) ((functionId << cFunctionIndexShiftBit));
}

//-----------------------------------------------------------------------------
/**
    @brief Get a Mdl command id and base address of an FW admin command from Command CQ.

    @param[in] pFwAdmin    pointer of FW admin command base address

    @return    Mdl command Id
**/
//-----------------------------------------------------------------------------
ATTR_ALWAYS_INLINE static NvmeCmdId_t PopAdminCommandFromFwFifo(NvmeFwAdmCmd_t** pFwAdmin)
{
    if (0 == HalNvme_CsrmGetAdminFifoCount())
    {
        return INVALID_NVME_CID; // Return INVALID_NVME_CID(-1) if no slot is available.
    }

    HalNvme_CsrmPopAdminCmdFromFwFifo(REINTERPRET_CAST(uint32_t*, &gFwAdminCmd));

    *pFwAdmin = REINTERPRET_CAST(NvmeFwAdmCmd_t*, &gFwAdminCmd);
    //Save phase bit, in cq mode phase bit is bit25, in legacy mode phase bit is bit28
    //TODO need confirm the phase bit is still in legacy mode
    //gFwAdminCmd.DW0.b.phaseBit = !!(gFwAdminCmd.DW0.all & NVME_CMD_FIFO_PHASE_BIT);
    /// restore command Id

    /// Retrun a cmdIndex, a function id and an admin mark.
    return (NvmeCmdId_t) (((gFwAdminCmd.DW0.b.FID) << cFunctionIndexShiftBit));
}
