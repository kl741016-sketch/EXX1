// =================================================================================
//
//  Copyright (C) 2022 Marvell International Ltd.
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
/***********************************************************************************
*
* @file PcieVdmIrq.c
*
* The PCIe VDM module interrupt source file. Only available for 1333 B0.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "MemorySection.h"
#include "HalNvmeMi.h"
#include "HalNvmeCent.h"

/***********************************************************************************
*                                                                                  *
* Private Constant Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Macros Definitions                                                       *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Data Type Definitions                                                    *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Private Function Declarations                                                    *
*                                                                                  *
***********************************************************************************/
static void InboundErrIrqHandler(void);

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported data proto-type without header include                                  *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Imported function proto-type without header include                              *
*                                                                                  *
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Init MCTP over PCIe VDM Interrupt

    @param[in]
    @param[in]

    @return
**/
//-----------------------------------------------------------------------------
DRAM_CODE void PcieVdmIrq_Init(void)
{
    /// Close all interrupt
    HalNvmeMi_EnIntr(cIntPcieVdmAll, DISABLE);

    /// Clear all interrupt
    HalNvmeMi_ClearIntrStatus(cIntPcieVdmAll);

    /// Enable PCIe VDM inbound error message interrupt
    HalNvmeMi_EnIntr(cIntIbError, ENABLE);

    /// Enable PCIe VDM inbound normal message interrupt
    HalNvmeMi_EnIntr(cIntIbP0ReceivedMsg, ENABLE);

    /// Enable MI bit mask to get interrupt
    HalNvme_CentralControlConfigureInterrupt(cNvmeIntrMsgIf, TRUE);
}

