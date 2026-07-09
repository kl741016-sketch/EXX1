// =================================================================================
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

#pragma once

//=============================================================================
//
//! @file
//! @brief NVME module middle layer APIs
//!
//=============================================================================
#include "SysTypes.h"
#include "ErrorCodes.h"
#include "HalIrq.h"
#include "NvmeSramData.h"
#include "HalNvmeCmdf.h"

//-----------------------------------------------------------------------------
//  Constants definitions:
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//  Macros definitions:
//-----------------------------------------------------------------------------
#define NVME_RESET_INTR                     (cNvmeIntrCcEnClr | cNvmeIntrCcEnSet            \
                                            | cNvmeIntrCcShnSet | cNvmeIntrSubsystemRst)
#define NVME_ADMIN_CMD_INTR                (cNvmeIntrCsramNewAdminCmd | cNvmeIntrAdminCmdQueue \
                                            | cNvmeIntrAdminXferDone)
#define NVME_IO_CMD_IN_INTR                 (cNvmeIntrCsramNewIoCmd | cNvmeIntrIoCmdQueue)
#define NVME_IO_CMD_DONE_INTR               (cNvmeIntrBsramIoCmpl | cNvmeIntrStsmCcFifo     \
                                            | cNvmeIntrCsrmDtdFifo | cNvmeIntrCcDtdQueue)
#define NVME_ERROR_INTR                     (cNvmeIntrQueueError | cNvmeIntrCregError       \
                                            | cNvmeIntrCsramError | cNvmeIntrDatmError      \
                                            | cNvmeIntrCmdfError | cNvmeIntrStsmError       \
                                            | cNvmeIntrQarbError | cNvmeIntrPktmError       \
                                            | cNvmeIntrHwllError)
#define NVME_MISC_INTR                      (cNvmeIntrBprSelect | cNvmeIntrSqDb             \
                                            | cNvmeIntrPmrCtrl | cNvmeIntrBsramCiabmCirbm   \
                                            | cNvmeIntrHmbXferDone | cNvmeIntrManualReqestDone  \
                                            | cNvmeIntrCbcGsts)

#define NVME_MI_INTR                        (cNvmeIntrMsgIf)

//-----------------------------------------------------------------------------
//  Data type definitions: typedef, struct or class
//-----------------------------------------------------------------------------

/// @Brief NVMe module irq Id
typedef enum NvmeIntrId_t
{
    cNvmeIntrReset = 0,         ///< NVMe reset Interrupts, NVME_RESET_INTR
    cNvmeIntrAdminCmd,          ///< NVME_ADMIN_CMD_INTR
    cNvmeIntrIoCmdIn,           ///< NVME_IO_CMD_IN_INTR
    cNvmeIntrIoCmdDone,         ///< NVME_IO_CMD_DONE_INTR
    cNvmeIntrError,             ///< NVME_ERROR_INTR
    cNvmeIntrMisc,              ///< NVME_MISC_INTR
    cNvmeIntrMi,                ///< NVME_MI_INTR

    cNumberOfNvmeIntr
} NvmeIntrId_t;

/// @Brief Reset mode for NVMe module reset
typedef enum ResetMode_t
{
    cHardReset = 0,                             ///< power-on reset, PERSET, FLR reset
    cSoftReset,                                 ///< Reset exclude NVMe SRAM
    cWarmReset                                  ///< TBD
} ResetMode_t;

//-----------------------------------------------------------------------------
//  Interface functions:
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
/**
    @brief NVMe module reset.

    @param[in]  resetMode       reset mode

    @return     Error_t         Error code
**/
//-----------------------------------------------------------------------------
Error_t Nvme_Reset(ResetMode_t resetMode);

//-----------------------------------------------------------------------------
/**
    @brief NVMe module ISR registeration.

    @param[in]  resetMode       reset mode

    @return     Error_t         Error code
**/
//-----------------------------------------------------------------------------
Error_t Nvme_RegisterIsr(NvmeIntrId_t intrId, IrqHandler_t irqHandler);

//-----------------------------------------------------------------------------
/**
    @brief NVMe Interrupt service routine

    @param[in]  param       software interrupt handler table.

    @return     none
**/
//-----------------------------------------------------------------------------
void Nvme_Isr(IrqHandler_t irqHandler[]);

