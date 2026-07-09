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
#include "MemorySection.h"
#include "NvmeIrq.h"
#include "HalNvmeCent.h"
#include "ErrorCodes.h"
#include "Debug.h"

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
//-----------------------------------------------------------------------------
//  Data declaration: Private or Public
//-----------------------------------------------------------------------------
static IrqHandler_t gNvmeIrqHandler[cNumberOfNvmeIntr] = { NULL };

//-----------------------------------------------------------------------------
//  Imported data proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Imported function proto-type
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Public interface functions
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/**
    @brief NVMe module reset.

    @param[in]  resetMode       reset mode

    @return     Error_t         Error code
**/
//-----------------------------------------------------------------------------
Error_t Nvme_Reset(ResetMode_t resetMode)
{
    return cEcNoError;
}
//-----------------------------------------------------------------------------
/**
    @brief NVMe module ISR registeration.

    @param[in]  resetMode       reset mode

    @return     Error_t         Error code
**/
//-----------------------------------------------------------------------------
DRAM_CODE Error_t Nvme_RegisterIsr(NvmeIntrId_t intrId, IrqHandler_t irqHandler)
{
    if (intrId >= cNumberOfNvmeIntr)
    {
        return cEcOutOfRange;
    }
    gNvmeIrqHandler[intrId] = irqHandler;
    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief NVMe Interrupt service routine

    @param[in]  param       software interrupt handler table.

    @return     none
**/
//-----------------------------------------------------------------------------
void Nvme_Isr(IrqHandler_t irqHandler[])
{
    uint32_t centralCtrlModuleIntr;
    uint32_t centralIntrBitMask;

    while ((centralCtrlModuleIntr = HalNvme_CentralControlGetInterruptStatus() & ~(centralIntrBitMask = HalNvme_CentralControlGetInterruptMask())) != 0)
    {
        //rNvmeCentralCtrl.centralCtrlModuleIntr.all = centralCtrlModuleIntr.all & (~(0x7 | BIT(5))); // do Not clear CC.EN set/clear and shutdown
        Debug_Log(cLogNvme, cLogDebug, ("Nvme_Isr: INT STATUS:0x%8x\n", centralCtrlModuleIntr));

        if (centralCtrlModuleIntr & NVME_RESET_INTR) // Reset
        {
            if (NULL != gNvmeIrqHandler[cNvmeIntrReset])
            {
                gNvmeIrqHandler[cNvmeIntrReset](centralCtrlModuleIntr);
            }
        }

        if (centralCtrlModuleIntr & NVME_ERROR_INTR) // Error
        {
            if (NULL != gNvmeIrqHandler[cNvmeIntrError])
            {
                gNvmeIrqHandler[cNvmeIntrError](centralCtrlModuleIntr);
            }
        }

        if (centralCtrlModuleIntr & NVME_IO_CMD_IN_INTR) // command in (Io)
        {
            if (NULL != gNvmeIrqHandler[cNvmeIntrIoCmdIn])
            {
                gNvmeIrqHandler[cNvmeIntrIoCmdIn](centralCtrlModuleIntr);
            }
        }

        if (centralCtrlModuleIntr & NVME_MISC_INTR)
        {
            if (NULL != gNvmeIrqHandler[cNvmeIntrMisc])
            {
                gNvmeIrqHandler[cNvmeIntrMisc](centralCtrlModuleIntr);
            }
        }

        if (centralCtrlModuleIntr & NVME_MI_INTR)
        {
            if (NULL != gNvmeIrqHandler[cNvmeIntrMi])
            {
                gNvmeIrqHandler[cNvmeIntrMi](centralCtrlModuleIntr);
            }
        }
    }
}

