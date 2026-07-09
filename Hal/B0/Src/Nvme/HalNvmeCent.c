//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------

//=============================================================================
//!
//! @file   HalNvmeCtrl.c
//! @brief  NVMe central controller code
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "HalNvmeCent.h"
#include "NvmeSramData.h"
#include "HalNvmeStsm.h"
#include "RegNvmeCent.h"
#include "HalNvmeCreg.h"
#include "HalNvmeController.h"
#include "RegNvmeCmdf.h"
#include "RegNvmeCreg.h"
#include "HalNvmeCsrm.h"
#include "MrvlGen.h"
//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Data Type Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Function Declarations
//-----------------------------------------------------------------------------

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
//  Public Function Definitions
//-----------------------------------------------------------------------------
void HalNvme_CentralControlEnableDualPort(bool enable)
{
    if (enable)
    {
        rNvmeCent.centCfg.b.DUALPORTEN = 1; //Enable Dual Port
    }
    else
    {
        rNvmeCent.centCfg.b.DUALPORTEN = 0; //Disable Dual Port
    }
}

void HalNvme_CentralControlEnableMultiPf(bool enable)
{
   if (enable)
   {
       rNvmeCent.centCfg.b.PF32EN = 1; //Enable Multi_PF PF32En
   }
   else
   {
       rNvmeCent.centCfg.b.PF32EN = 0; //Disable Multi_PF PF32En
   }
}

void HalNvme_CentralControlModuleResetAll(void)
{
    CentRstCtrl_t ctrlReset;

    ctrlReset.all = 0;

    ctrlReset.b.PCIECORE0 = 1;
    ctrlReset.b.PCIECORE1 = 1;
    rNvmeCent.centRstCtrl.all = ctrlReset.all;  //0x80003737; // Soft reset all modules

    ctrlReset.b.CREG = 1;
    ctrlReset.b.CSRM = 1;
    ctrlReset.b.BSRM = 1;
    ctrlReset.b.DATM = 1;
    ctrlReset.b.CMDF = 1;
    ctrlReset.b.STSM = 1;
    ctrlReset.b.QARB = 1;
    ctrlReset.b.PKTM = 1;
    ctrlReset.b.PKTM1 = 1;
    ctrlReset.b.CENT = 1;
    ctrlReset.b.MI = 1;
    rNvmeCent.centRstCtrl.all = ctrlReset.all;  //0x80003737; // Soft reset all modules

    // Reset Release
    ctrlReset.all = 0;
    ctrlReset.b.PCIECORE0 = 1;
    ctrlReset.b.PCIECORE1 = 1;
    rNvmeCent.centRstCtrl.all = ctrlReset.all;  //0x80003737; // Soft reset all modules

    rNvmeCent.centRstCtrl.all = 0x0;
}

void HalNvme_CentralControlModuleReset(NvmeCentRstCtrl_t module)
{
    rNvmeCent.centRstCtrl.all |= module;
    rNvmeCent.centRstCtrl.all &= ~module;
}

uint32_t HalNvme_CentralControlGetInterruptStatus(void)
{
    return rNvmeCent.centIntp.all;
}

uint32_t HalNvme_CentralControlGetInterruptMask(void)
{
    return rNvmeCent.centIntpMskW1s.all;
}

void  HalNvme_CentralControlConfigureInterrupt(NvmeCentralInterrupt_t intrId, bool enable)
{
    if (enable)
    {
        rNvmeCent.centIntpMskW1c.all = intrId;
    }
    else
    {
        rNvmeCent.centIntpMskW1s.all = intrId;
    }
}

void HalNvme_CentralControlClearAllInterrupt(void)
{
    rNvmeCent.centIntp.all = U32_ALL_BIT_SET;
}

void HalNvme_CentralControlClearInterrupt(NvmeCentralInterrupt_t intrId)
{
    rNvmeCent.centIntp.all = intrId;
}

Error_t HalNvme_CentralControlNvmeHostInterruptSelect(NvmeCentralHostInterruptSel_t intrSrc)
{
    if (intrSrc >= cNvmeCentHostIntrSelInvalid)
    {
        return cEcInvalidParameter;
    }

    rNvmeCent.centIntpInfoSel.b.SELECT = intrSrc;

    return cEcNoError;
}

Error_t HalNvme_CentralControlCopyNvmeInterruptInfoData(uint32_t *pBuffer, uint32_t pInfoSize)
{
    CHECK_POINTER_VALUE(pBuffer, cEcError);
    if (pInfoSize > (NUMBER_OF_HW_FUNC + 31) / 32)
    {
        return cEcInvalidParameter;
    }

    uint32_t *pRegData = (uint32_t*)&rNvmeCent.centIntpInfoData0Data;
    Mrvl_MemCopyU32(pBuffer, pRegData, pInfoSize);

    return cEcNoError;
}

Error_t HalNvme_CentralControlSaveIntInfo(NvmeCentralHostInterruptSel_t intInfoSel, uint32_t *pInfoData, uint32_t pInfoSize)
{
    CHECK_POINTER_VALUE(pInfoData, cEcError);

    if (intInfoSel >= cNvmeCentHostIntrSelInvalid)
    {
        return cEcInvalidParameter;
    }

    //1. lock memory access
    HalNvme_CtrlRegLockMemoryAccess(true);
    //2. select cc en set
    HalNvme_CentralControlNvmeHostInterruptSelect(intInfoSel);
    //3. save interrupt info data for later processing
    HalNvme_CentralControlCopyNvmeInterruptInfoData(pInfoData, pInfoSize);
    //4. unlock memory access
    HalNvme_CtrlRegLockMemoryAccess(false);

    return cEcNoError;
}

Error_t HalNvme_CentralControlClearCcEnable(uint32_t funId)
{
    if (funId >= NUMBER_OF_HW_FUNC)
    {
        return cEcOutOfRange;
    }

    if (funId < 32)
    {
        rNvmeCent.centIntpCcenClr[0] = BIT(funId);
        rNvmeCent.centIntpCcenClr[1] = 0;
    }
    else
    {
        rNvmeCent.centIntpCcenClr[0] = 0;
        rNvmeCent.centIntpCcenClr[1] = BIT(funId - 32);
    }

    return cEcNoError;
}

void HalNvme_CentralControlResetFwscqe(bool enable)
{
    if (enable)
    {
        rNvmeCent.centRstCtrl.b.FWSCQE = 1;
    }
    else
    {
        rNvmeCent.centRstCtrl.b.FWSCQE = 0;
    }
}

void HalNvme_CentralControlEnableConsistentCmpl(bool enable)
{
    if (enable)
    {
        //Enable Consistent Completion Latency
        rNvmeCent.centMct.b.LATENCY_EN = 1;
        //Enable Time stamp
        rNvmeCent.centMct.b.TIMER_EN = 1;
        //SRAM Latency Timer Prescale Value.After the number of cycles specified by this field, the timer ticker sent to the Command SRAM changes by 0.
        rNvmeCent.centMct.b.INI_SCALE_VAL = 0;
    }
    else
    {
        //Disable Consistent Completion Latency
        rNvmeCent.centMct.b.LATENCY_EN = 0;
        //Disable Time stamp
        rNvmeCent.centMct.b.TIMER_EN = 0;
        //SRAM Latency Timer Prescale Value.After the number of cycles specified by this field, the timer ticker
        //sent to the Command SRAM changes by 1.For example, if this field is set to Ah, then, the timer ticker sent to
        //the Command SRAM changes by 1 after 10 clock cycles.
        rNvmeCent.centMct.b.INI_SCALE_VAL = 1;
    }
}

bool HalNvme_CentralControlIsConsistentCmplEnabled(void)
{
    return  rNvmeCent.centMct.b.LATENCY_EN;
}
