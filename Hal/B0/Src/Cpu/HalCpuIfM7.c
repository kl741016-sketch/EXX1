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
//! @file   HalCpuIfM7.c
//! @brief  The M7 CPU Interface module APIs source file.
//!
//=============================================================================

//-----------------------------------------------------------------------------
//  Dependencies
//-----------------------------------------------------------------------------
#include "RegMcif.h"
#include "HalCpuIfM7.h"
#include "HalCpu.h"

//-----------------------------------------------------------------------------
//  Public Constant Definitions
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
//  Private Macros Definitions
//-----------------------------------------------------------------------------
#define TCM_ERR_STATUS_CLEAR    (BIT(1) | BIT(0))           ///<  (2BIT_ERROR_CLEAR) | (1BIT_ERROR_CLEAR)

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
void HalCpuIf_ControlCoreFeatureEnable(bool enable, CoreId_t coreId, McifControlCoreEn_t m7CoreFeature)
{
    if (enable == TRUE)
    {
        if (coreId == cCore0)
        {
            rMcif.cortexm7ControlCore0.all |= BIT(m7CoreFeature);
        }
        else if (coreId == cCore1)
        {
            rMcif.cortexm7ControlCore1.all |= BIT(m7CoreFeature);
        }
    }
    else
    {
        if (coreId == cCore0)
        {
            rMcif.cortexm7ControlCore0.all &= ~BIT(m7CoreFeature);
        }
        else if (coreId == cCore1)
        {
            rMcif.cortexm7ControlCore1.all &= ~BIT(m7CoreFeature);
        }
    }
}

void HalCpuIf_ControlCoreRamSetting(CoreId_t coreId, uint32_t m7RamSetting)
{
    if (coreId == cCore0)
    {
        rMcif.cortexm7ControlCore0.b.RAM_CTL = m7RamSetting & 0x0000FFFF;
    }
    else if (coreId == cCore1)
    {
        rMcif.cortexm7ControlCore1.b.RAM_CTL = m7RamSetting & 0x0000FFFF;
    }
}

void HalCpuIf_VectorOffsetCoreSetting(CoreId_t coreId, uint32_t vectorTableOffset)
{
    if (coreId == cCore0)
    {
        rMcif.cortexm7VectorOffsetCore0.b.INITVTOR = vectorTableOffset & 0x01FFFFFF;
    }
    else if (coreId == cCore1)
    {
        rMcif.vectorOffsetCore1.b.INITVTOR = vectorTableOffset & 0x01FFFFFF;
    }
}

void HalCpuIf_MemoryCfgCoreSize(CoreId_t coreId, McifM7MemoryType_t m7MemoryType, uint32_t m7MemorySize)
{
    if (coreId == cCore0)
    {
        if (m7MemoryType == cM7Itcm)
        {
            rMcif.cortexm7Control1Core0.b.CFGITCMSZ = m7MemorySize & 0x0000000F;
        }
        else if (m7MemoryType == cM7Dtcm)
        {
            rMcif.cortexm7Control1Core0.b.CFGDTCMSZ = m7MemorySize & 0x0000000F;
        }
        else if (m7MemoryType == cM7AHBP)
        {
            rMcif.cortexm7Control1Core0.b.CFGAHBPSZ = m7MemorySize & 0x00000007;
        }
    }
    else if (coreId == cCore1)
    {
        if (m7MemoryType == cM7Itcm)
        {
            rMcif.m7MemorySizeCfgCore1.b.CFGITCMSZ = m7MemorySize & 0x0000000F;
        }
        else if (m7MemoryType == cM7Dtcm)
        {
            rMcif.m7MemorySizeCfgCore1.b.CFGDTCMSZ = m7MemorySize & 0x0000000F;
        }
        else if (m7MemoryType == cM7AHBP)
        {
            rMcif.m7MemorySizeCfgCore1.b.CFGAHBPSZ = m7MemorySize & 0x00000007;
        }
    }
}

void HalCpuIf_MemoryCfgCoreEndian(bool enable, CoreId_t coreId)
{
    if (enable == TRUE)
    { // Big-endian
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control1Core0.b.CFGBIGEND = 1;
        }
        else if (coreId == cCore1)
        {
            rMcif.m7MemorySizeCfgCore1.b.CFGBIGEND = 1;
        }
    }
    else
    { // Little-endian
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control1Core0.b.CFGBIGEND = 0;   // Default
        }
        else if (coreId == cCore1)
        {
            rMcif.m7MemorySizeCfgCore1.b.CFGBIGEND = 0;    // Default
        }
    }
}

void HalCpuIf_SystemTimerCfg(CoreId_t coreId, uint32_t setSysTickTimer)
{
    if (coreId == cCore0)
    {
        rMcif.cortexM7Core0SystemTimerCfg = setSysTickTimer;
    }
    else if (coreId == cCore1)
    {
        rMcif.cortexM7Core1SystemTimerCfg = setSysTickTimer;
    }
}

void HalCpuIf_TempName1TimeConstraints(CoreId_t coreId, McifM7DccmControlType_t dccmInpType, uint32_t inputvalue)
{
    if (coreId == cCore0)
    {
        if (dccmInpType == cM7DccmInp)
        {
            rMcif.cortexm7Control2Core0.b.DCCMINP = inputvalue & 0x000000FF;
        }
        else if (dccmInpType == cM7DccmInp2)
        {
            rMcif.cortexm7Control2Core0.b.DCCMINP2 = inputvalue & 0x000000FF;
        }
    }
    else if (coreId == cCore1)
    {
        if (dccmInpType == cM7DccmInp)
        {
            rMcif.tempName1Core1.b.DCCMINP = inputvalue & 0x000000FF;
        }
        else if (dccmInpType == cM7DccmInp2)
        {
            rMcif.tempName1Core1.b.DCCMINP2 = inputvalue & 0x000000FF;
        }
    }
}

void HalCpuIf_TempName1DisablePPB(bool enable, CoreId_t coreId, McifM7CtrlRegisterType_t ctrlRegType)
{
    if (enable == TRUE)
    { // disable PPB (Private Peripheral Bus) write to below register
        if (coreId == cCore0)
        {
            BIT_SET(rMcif.cortexm7Control2Core0.b.CTLPPBLOCK, BIT(ctrlRegType));
        }
        else if (coreId == cCore1)
        {
            BIT_SET(rMcif.tempName1Core1.b.CTLPPBLOCK, BIT(ctrlRegType));
        }
    }
    else
    {
        if (coreId == cCore0)
        {
            BIT_CLR(rMcif.cortexm7Control2Core0.b.CTLPPBLOCK, BIT(ctrlRegType));
        }
        else if (coreId == cCore1)
        {
            BIT_CLR(rMcif.tempName1Core1.b.CTLPPBLOCK, BIT(ctrlRegType));
        }
    }
}

void HalCpuIf_TempName1TsClkChange(bool enable, CoreId_t coreId)
{
    if (enable == TRUE)
    { // Pluse high for one clock cycle if the ratio between clk and clock that generates timestamps is altered
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.TSCLKCHANGE = 1;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.TSCLKCHANGE = 1;
        }
    }
    else
    { // Tie low if TSVALURB is not used or generated from clk
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.TSCLKCHANGE = 0;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.TSCLKCHANGE = 0;
        }
    }
}

void HalCpuIf_TempName1WicEnReq(bool enable, CoreId_t coreId)
{
    if (enable == TRUE)
    {
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.WICENREQ = 1;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.WICENREQ = 1;
        }
    }
    else
    {
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.WICENREQ = 0;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.WICENREQ = 0;
        }
    }
}

void HalCpuIf_TempName1SleepHold(bool enable, CoreId_t coreId)
{
    if (enable == TRUE)
    {  // Request to extend the processor sleeping state. The processor remains idle even on receipt of a wake-up event
      // ARM recommends is driven LOW only when SLEEPINH is HIGH
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.SLEEPHOLDREQN = 0;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.SLEEPHOLDREQN = 0;
        }
    }
    else
    { // de-asserted (default)
        if (coreId == cCore0)
        {
            rMcif.cortexm7Control2Core0.b.SLEEPHOLDREQN = 1;
        }
        else if (coreId == cCore1)
        {
            rMcif.tempName1Core1.b.SLEEPHOLDREQN = 1;
        }
    }
}

uint32_t HalCpuIf_TempName1EcoRev(CoreId_t coreId, McifM7EcoVersionType_t mapping)
{
    if (coreId == cCore0)
    {
        if (mapping == cM7ECORev)
        {
            return rMcif.ecoRevNum1Core0.b.ECOREVNUM & 0x0F;
        }
        else
        {
            return (rMcif.ecoRevNum0Core0Ecorevnum >> (mapping * 4)) & 0x0F;
        }
    }
    else if (coreId == cCore1)
    {
        if (mapping == cM7ECORev)
        {
            return rMcif.ecoRevNum1Core1.b.ECOREVNUM & 0x0F;
        }
        else
        {
            return (rMcif.ecoRevNum0Core1Ecorevnum >> (mapping * 4)) & 0x0F;
        }
    }
    return 0;
}

uint32_t HalCpuIf_CacheStatusErrBank(CoreId_t coreId, McifM7MemoryType_t memoryType)
{
    if (coreId == cCore0)
    {
        if (memoryType == cM7Itcm)
        {
            return rMcif.m7IcacheStatusCore0.b.ICERR;
        }
        else if (memoryType == cM7Dtcm)
        {
            return rMcif.m7DcacheStatusCore0.b.DCERR;
        }
    }
    else if (coreId == cCore1)
    {
        if (memoryType == cM7Itcm)
        {
            return rMcif.m7IcacheStatusCore1.b.ICERR;
        }
        else if (memoryType == cM7Dtcm)
        {
            return rMcif.m7DcacheStatusCore1.b.DCERR;
        }
    }
    return 0;
}

uint32_t HalCpuIf_CacheStatusErrDection(CoreId_t coreId, McifM7MemoryType_t memoryType)
{
    if (coreId == cCore0)
    {
        if (memoryType == cM7Itcm)
        {
            return rMcif.m7IcacheStatusCore0.b.ICDET;
        }
        else if (memoryType == cM7Dtcm)
        {
            return rMcif.m7DcacheStatusCore0.b.DCDET;
        }
    }
    else if (coreId == cCore1)
    {
        if (memoryType == cM7Itcm)
        {
            return rMcif.m7IcacheStatusCore1.b.ICDET;
        }
        else if (memoryType == cM7Dtcm)
        {
            return rMcif.m7DcacheStatusCore1.b.DCDET;
        }
    }
    return 0;
}

uint32_t HalCpuIf_TempName2EventType(CoreId_t coreId, McifEventType_t m7eventType)
{
    if (coreId == cCore0)
    {
        switch (m7eventType)
        {
            case cMcifLockup:
                return rMcif.tempName2Core0.b.LOCKUP;
                break;
            case cMcifSleeping:
                return rMcif.tempName2Core0.b.SLEEPING;
                break;
            case cMcifSleepDeep:
                return rMcif.tempName2Core0.b.SLEEPDEEP;
                break;
            case cMcifSleepHoldAckn:
                return rMcif.tempName2Core0.b.SLEEPHOLDACKN;
                break;
            case cMcifGateHclk:
                return rMcif.tempName2Core0.b.GATEHCLK;
                break;
            case cMcifEtmPwrsupReq:
                return rMcif.tempName2Core0.b.ETMPWRUPREQ;
                break;
            case cMcifWicEnAck:
                return rMcif.tempName2Core0.b.WICENACK;
                break;
            case cMcifWakeup:
                return rMcif.tempName2Core0.b.WAKEUP;
                break;
            case cMcifTrcEna:
                return rMcif.tempName2Core0.b.TRCENA;
                break;
            default:
                break;
        }
    }
    else if (coreId == cCore1)
    {
        switch (m7eventType)
        {
            case cMcifLockup:
                return rMcif.tempName2Core1.b.LOCKUP;
                break;
            case cMcifSleeping:
                return rMcif.tempName2Core1.b.SLEEPING;
                break;
            case cMcifSleepDeep:
                return rMcif.tempName2Core1.b.SLEEPDEEP;
                break;
            case cMcifSleepHoldAckn:
                return rMcif.tempName2Core1.b.SLEEPHOLDACKN;
                break;
            case cMcifGateHclk:
                return rMcif.tempName2Core1.b.GATEHCLK;
                break;
            case cMcifEtmPwrsupReq:
                return rMcif.tempName2Core1.b.ETMPWRUPREQ;
                break;
            case cMcifWicEnAck:
                return rMcif.tempName2Core1.b.WICENACK;
                break;
            case cMcifWakeup:
                return rMcif.tempName2Core1.b.WAKEUP;
                break;
            case cMcifTrcEna:
                return rMcif.tempName2Core1.b.TRCENA;
                break;
            default:
                break;
        }
    }
    return 0;
}

void HalCpuIf_ExternalEventM7Enable(bool enable, CoreId_t coreId, McifExternalEventType_t selectCPU)
{
    if (enable == TRUE)
    {
        if (coreId == cCore0)
        {
            BIT_SET(rMcif.mcifCm7ExternalEventEnable1.b.EN, BIT(1 << selectCPU));
        }
        else if (coreId == cCore1)
        {
            BIT_SET(rMcif.mcifCm7ExternalEventEnable2.b.EN, BIT(1 << selectCPU));
        }
    }
    else
    {
        if (coreId == cCore0)
        {
            BIT_CLR(rMcif.mcifCm7ExternalEventEnable1.b.EN, BIT(1 << selectCPU));
        }
        else if (coreId == cCore1)
        {
            BIT_CLR(rMcif.mcifCm7ExternalEventEnable2.b.EN, BIT(1 << selectCPU));
        }
    }
}

Error_t HalCpuIf_TcmReadModifyWriteEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype)
{
    Error_t error = cEcNoError;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (enable)
            {
                rCortexM7PPB.accessCtrl.itcmcr.b.RMW = 1;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all |= BIT(cMcifInitRmwItcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all |= BIT(cMcifInitRmwItcmEn);
                }
            }
            #if 0
            else
            {
                rCortexM7PPB.accessCtrl.itcmcr.b.RMW = 0;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all &= ~BIT(cMcifInitRmwItcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all &= ~BIT(cMcifInitRmwItcmEn);
                }
            }
            #endif
            break;

        case cDataTcm:
            if (enable)
            {
                rCortexM7PPB.accessCtrl.dtcmcr.b.RMW = 1;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all |= BIT(cMcifInitRmwDtcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all |= BIT(cMcifInitRmwDtcmEn);
                }
            }
            #if 0
            else
            {
                rCortexM7PPB.accessCtrl.dtcmcr.b.RMW = 0;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all &= ~BIT(cMcifInitRmwDtcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all &= ~BIT(cMcifInitRmwDtcmEn);
                }
            }
            #endif
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

Error_t HalCpuIf_TcmRetryEnable(bool enable, CoreId_t coreId, TcmType_t tcmtype)
{
    Error_t error = cEcNoError;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (enable)
            {
                rCortexM7PPB.accessCtrl.itcmcr.b.RETEN = 1;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all |= BIT(cMcifInitRetryItcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all |= BIT(cMcifInitRetryItcmEn);
                }
            }
            #if 0
            else
            {
                rCortexM7PPB.accessCtrl.itcmcr.b.RETEN = 0;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all &= ~BIT(cMcifInitRetryItcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all &= ~BIT(cMcifInitRetryItcmEn);
                }
            }
            #endif
            break;

        case cDataTcm:
            if (enable)
            {
                rCortexM7PPB.accessCtrl.dtcmcr.b.RETEN = 1;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all |= BIT(cMcifInitRetryDtcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all |= BIT(cMcifInitRetryDtcmEn);
                }
            }
            #if 0
            else
            {
                rCortexM7PPB.accessCtrl.dtcmcr.b.RETEN = 0;

                if (coreId == cCore0)
                {
                    rMcif.cortexm7ControlCore0.all &= ~BIT(cMcifInitRetryDtcmEn);
                }
                else
                {
                    rMcif.cortexm7ControlCore1.all &= ~BIT(cMcifInitRetryDtcmEn);
                }
            }
            #endif
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

uint32_t HalCpuIf_GetTcmEccErrorInfo(CoreId_t coreId, TcmType_t tcmtype)
{
    uint32_t errorStatus = 0;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7ItcmEccStatus1.all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7ItcmEccStatus2.all;
            }
            break;

        case cM7DataTcm0:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7D0tcmEccStatus1[0].all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7D0tcmEccStatus2[0].all;
            }
            break;

        case cM7DataTcm1:
            if (coreId == cCore0)
            {
                errorStatus = rMcif.mcifCm7D0tcmEccStatus1[1].all;
            }
            else
            {   /// core 1
                errorStatus = rMcif.mcifCm7D0tcmEccStatus2[1].all;
            }
            break;

        default:
            break;
    }

    return errorStatus;
}

uint32_t HalCpuIf_GetTcmEccErrorStatus(CoreId_t coreId)
{
    uint32_t errorStatus = 0;

    if (coreId == cCore0)
    {
        errorStatus = rMcif.mcifCm7TcmErrStatus1.all;
    }
    else
    {
        errorStatus = rMcif.mcifCm7TcmErrStatus2.all;
    }

    return errorStatus;
}

Error_t HalCpuIf_ClrTcmEccErrorStatus(CoreId_t coreId, TcmType_t tcmtype)
{
    Error_t error = cEcNoError;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.ITCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.ITCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        case cM7DataTcm0:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.D0TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.D0TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        case cM7DataTcm1:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7TcmErrStatus1.b.D1TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            else
            {   /// core 1
                rMcif.mcifCm7TcmErrStatus2.b.D1TCM_ERR = TCM_ERR_STATUS_CLEAR;
            }
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}

#if 0
uint32_t HalCpuIf_CheckTcmEccErrorInjection(CoreId_t coreId)
{
    uint32_t status;

    if (coreId == cCore0)
    {
        status = rMcif.mcifCm7ErrorInjection1.all;
    }
    else
    {   /// core 1
        status = rMcif.mcifCm7ErrorInjection2.all;
    }

    return status;
}

Error_t HalCpuIf_TcmEccErrorInjection(CoreId_t coreId, TcmType_t tcmtype, uint8_t flipEccBit)
{
    Error_t error = cEcNoError;

    switch (tcmtype)
    {
        case cInstructionTcm:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7ErrorInjection1.b.ERRINJ_ITCM = flipEccBit;
            }
            else
            {   /// core 1
                rMcif.mcifCm7ErrorInjection2.b.ERRINJ_ITCM = flipEccBit;
            }
            break;

        case cM7DataTcm0:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7ErrorInjection1.b.ERRINJ_D0TCM = flipEccBit;
            }
            else
            {   /// core 1
                rMcif.mcifCm7ErrorInjection2.b.ERRINJ_D0TCM = flipEccBit;
            }
            break;

        case cM7DataTcm1:
            if (coreId == cCore0)
            {
                rMcif.mcifCm7ErrorInjection1.b.ERRINJ_D1TCM = flipEccBit;
            }
            else
            {   /// core 1
                rMcif.mcifCm7ErrorInjection2.b.ERRINJ_D1TCM = flipEccBit;
            }
            break;

        default:
            error = cEcInvalidParameter;
            break;
    }

    return error;
}
#endif
/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
