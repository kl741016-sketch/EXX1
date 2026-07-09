//-----------------------------------------------------------------------------
//
// Copyright (c) 2020-2022 Marvell. All rights reserved.
// The following file is subject to the limited use license agreement by and
// between Marvell and you, your employer or other entity on behalf of whom
// you act. In the absence of such license agreement the following file is
// subject to Marvell's standard Limited Use License Agreement.
//
//-----------------------------------------------------------------------------
/***********************************************************************************
*
* @file PcieIrq.c
*
* Pcie interrupt module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "PcieIrq.h"
#include "MemorySection.h"
#include "Debug.h"
#include "HalApb.h"
#include "Host.h"
#include "HalAxiMonitor.h"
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
#define PCIE_PHYSICAL_FUNCTION_ID    0xFFFF
#define PCIE_VIRTUAL_FUNCTION_ID     0xFFFFFFFF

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
static Error_t configPciePerstInterrupt(uint32_t intrId, bool enable);
static Error_t configPcieInterrupt(uint32_t intrId, bool enable, PciePort_t portId);
static void PcieIrqHandler(PciePort_t portId);
static bool PcieFallingGlitch(void);
static bool PcieRisingGlitch(void);
/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
static IrqHandler_t sPcieIrqHandler[cPcieIntrNum];
static bool sIsColdBootPerstHandled = false;
static uint32_t isPerstGlitchDetected ;
static uint32_t isPerstFallingDetected ;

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
    @brief Pcie Falling glitch detection.

    @param[in]  none

    @return     bool      true      glitch happen
**/
//-----------------------------------------------------------------------------
DTCM_CODE bool PcieFallingGlitch(void)
{
    PciePerstInterrupt_t interruptStatus;
    isPerstGlitchDetected = 0;
    if (isPerstFallingDetected)
    {
        Debug_Log(cLogHost, cLogInfo, ("FDET:perst due to glitch has been detect\r\n"));
        return true;
    }
    HalCpu_DelayUsec(2);
    //Check if PERST is high
    interruptStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
    if (interruptStatus.b.Perst0LevelHigh == 1)
    {
        HalCpu_DelayUsec(1);
        interruptStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
        if (interruptStatus.b.Perst0LevelHigh == 1)
        {
            isPerstGlitchDetected = 1;
            Debug_Log(cLogHost, cLogInfo, ("FDET:perst due to glitch\r\n"));
        }
        else
        {
            isPerstGlitchDetected = 0;
        }
    }
    else
    {
        isPerstGlitchDetected = 0;
    }

    if (isPerstGlitchDetected)
    {
        Debug_Log(cLogHost, cLogInfo, ("FDET:perst due to glitch has detect\r\n"));
        return true;
    }
    isPerstFallingDetected = 1;
    return false;
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Rising glitch detection.

    @param[in]  none

    @return     bool      true      glitch happen
**/
//-----------------------------------------------------------------------------
DTCM_CODE bool PcieRisingGlitch(void)
{
    PciePerstInterrupt_t interruptStatus;

    interruptStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
    if (isPerstGlitchDetected && (sIsColdBootPerstHandled == false))
    {
        Debug_Log(cLogHost, cLogInfo,("glitch detected in falling edge\r\n"));
        isPerstGlitchDetected = 0;
        return true;
    }
    if (isPerstFallingDetected || (sIsColdBootPerstHandled == true))
    {
        HalCpu_DelayUsec(2);
        //Check if PERST is low
        if (interruptStatus.b.Perst0LevelHigh == 0)
        {
            HalCpu_DelayUsec(1);
            interruptStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
            if (interruptStatus.b.Perst0LevelHigh == 0)
            {
                Debug_Log(cLogHost, cLogInfo,("RDET:perst due to glitch\r\n"));
                return true;
            }
        }

        isPerstFallingDetected = 0;
        return false;
    }
    Debug_Log(cLogHost, cLogInfo,("RDET:perst due to short glitch\r\n"));
    return true;
}
//-----------------------------------------------------------------------------
/**
    @brief Pcie ISR registeration.

    @param[in]  intrId       Pcie PERST# and Pcie interrupt id
    @param[in]  intrType     Pcie interrupt type
    @param[in]  irqHandler   interrupt service routine (ISR)
    @param[in]  enable       enable or disable ISR
                             True:Enable ISR False:disable ISR

    @return     Error_t      cEcNoError      interrupt service routine register success
                             cEcOutOfRange   no such interrupt
**/
//-----------------------------------------------------------------------------
DTCM_CODE Error_t Pcie_IrqRegisterIsr(uint32_t intrId, PcieIntrType_t intrType, IrqHandler_t irqHandler, bool enable)
{
    Error_t result = cEcNoError;

    if (intrId >= cPcieIntrNum)
    {
        return cEcOutOfRange;
    }

    if (intrType == cPciePerstIntr)
    {
        result = configPciePerstInterrupt(intrId, enable);
    }
    else if (intrType == cPciePort0Intr)
    {
        result = configPcieInterrupt(intrId, enable, cPciePort0);
    }
    else
    {
        result = configPcieInterrupt(intrId, enable, cPciePort1);
    }

    sPcieIrqHandler[intrId] = irqHandler;

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief PERST# interrupt handler

    @param[in]  irqHandler  interrupt handler function address

    @return     none
**/
//-----------------------------------------------------------------------------
void Pcie_IrqPerstIrqHandler(void)
{
    PciePerstInterrupt_t interruptStatus;
    PciePerstInterrupt_t perstIntrStatus;

    interruptStatus.all = HalPcie_IrqGetPciePerstIntrStatus();
    Debug_Log(cLogHost, cLogInfo, ("%s %x\n", __FUNCTION__, interruptStatus.all));

    if (interruptStatus.b.Perst0FDetAon)
    {
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst0FDetAon = 1;
        perstIntrStatus.b.Perst0FDetPclk = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if (SOC_WORKAROUND_PERST_GLITCH_DETECTION)
        {
             if (PcieFallingGlitch())
             {
                return;
             }
        }

        if(sPcieIrqHandler[cPerst0FallingEdge])
        {
            sPcieIrqHandler[cPerst0FallingEdge](cPciePort0);
        }
    }

    if (interruptStatus.b.Perst1FDetAon)
    {
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst1FDetAon = 1;
        perstIntrStatus.b.Perst1FDetPclk = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if(sPcieIrqHandler[cPerst1FallingEdge])
        {
            sPcieIrqHandler[cPerst1FallingEdge](cPciePort1);
        }
    }

    if (interruptStatus.b.Perst0RDetAon)
    {
        sIsColdBootPerstHandled = true;
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst0LevelHigh = 1;
        perstIntrStatus.b.Perst0RDetAon = 1;
        perstIntrStatus.b.Perst0RDetPclk = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if (SOC_WORKAROUND_PERST_GLITCH_DETECTION)
        {
            if (PcieRisingGlitch())
            {
                return;
            }
        }
        if(sPcieIrqHandler[cPerst0RisingEdge])
        {
            sPcieIrqHandler[cPerst0RisingEdge](cPciePort0);
        }
    }

    if (!sIsColdBootPerstHandled && interruptStatus.b.Perst0LevelHigh)
    {
        sIsColdBootPerstHandled = true;
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst0LevelHigh = 1;
        perstIntrStatus.b.Perst0RDetAon = 1;
        perstIntrStatus.b.Perst0RDetPclk = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if(sPcieIrqHandler[cPerst0LevelHigh])
        {
            sPcieIrqHandler[cPerst0LevelHigh](cPciePort0);
        }
    }

    if (interruptStatus.b.Perst1LevelHigh)
    {
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst1LevelHigh = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if(sPcieIrqHandler[cPerst1LevelHigh])
        {
            sPcieIrqHandler[cPerst1LevelHigh](cPciePort1);
        }
    }

    if (interruptStatus.b.Perst1RDetAon)
    {
        perstIntrStatus.all = 0;
        perstIntrStatus.b.Perst1RDetAon = 1;
        perstIntrStatus.b.Perst1RDetPclk = 1;
        HalPcie_IrqClrPciePerstIntrStatus(perstIntrStatus);

        if(sPcieIrqHandler[cPerst1RisingEdge])
        {
            sPcieIrqHandler[cPerst1RisingEdge](cPciePort1);

        }
    }

}

//-----------------------------------------------------------------------------
/**
    @brief Pcie cold boot Perst handle or not

    @param[in]  none

    @return     ture pcie perst handled, false pcie perst not handled
**/
//-----------------------------------------------------------------------------
DTCM_CODE bool Pcie_IrqIsColdBootPerstHandled(void)
{
    return sIsColdBootPerstHandled;
}

DTCM_CODE void Pcie_SetIrqIsColdBootPerstHandled(void)
{
    sIsColdBootPerstHandled = true;
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port0 interrupt handler

    @param[in]  portId    PCIe Port Id

    @return     none
**/
//-----------------------------------------------------------------------------

void Pcie_IrqPort0PcieIrqHandler(void)
{
    PcieIrqHandler(cPciePort0);
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port1 interrupt handler

    @param[in]  portId    PCIe Port Id

    @return     none
**/
//-----------------------------------------------------------------------------

void Pcie_IrqPort1PcieIrqHandler(void)
{
    PcieIrqHandler(cPciePort1);
}

//-----------------------------------------------------------------------------
/**
    @brief Pcie Port interrupt handler

    @param[in]  portId    PCIe Port Id

    @return     none
**/
//-----------------------------------------------------------------------------
void PcieIrqHandler(PciePort_t portId)
{
    PcieInterrupt_t interruptStatus;
    interruptStatus.all = HalPcie_IrqGetPcieIntrStatus((PciePort_t)portId);
    //Debug_Log(cLogHost, cLogInfo, ("%s:Port%d %x\n", __FUNCTION__, portId, interruptStatus.all));

    if (interruptStatus.b.FlrPf)
    {
        sPcieIrqHandler[cFlrPf](portId);
    }

    if (interruptStatus.b.LinkReqRstNot)
    {
        if(sPcieIrqHandler[cLinkReqRstNot])
        {
            sPcieIrqHandler[cLinkReqRstNot](portId);
        }
    }

    if(interruptStatus.b.LtssmHrDbDet)
    {
        if(sPcieIrqHandler[cHotResetOrLinkDisable])
        {
            sPcieIrqHandler[cHotResetOrLinkDisable](portId);
        }
    }

    if (interruptStatus.b.FlrVf)
    {
        if (sPcieIrqHandler[cFlrVf])
        {
            sPcieIrqHandler[cFlrVf](portId);
        }
    }

    if (interruptStatus.b.Vpd)
    {
        if (sPcieIrqHandler[cVpd])
        {
            sPcieIrqHandler[cVpd](portId);
        }
    }

    if (interruptStatus.b.LtssmExitFromL1)
    {
        if (sPcieIrqHandler[cLtssmExitFromL1])
        {
            sPcieIrqHandler[cLtssmExitFromL1](portId);
        }
    }

    if (interruptStatus.b.LtssmTransitionToL1)
    {
        if (sPcieIrqHandler[cLtssmTransitionToL1])
        {
            sPcieIrqHandler[cLtssmTransitionToL1](portId);
        }
    }

    if (interruptStatus.b.PmeTurnOffMessage)
    {
        if (sPcieIrqHandler[cPmeTurnOffMessage])
        {
            sPcieIrqHandler[cPmeTurnOffMessage](portId);
        }
    }

    if (interruptStatus.b.PcieErrorMerged)
    {
        if (sPcieIrqHandler[cPcieErrorMerged])
        {
            sPcieIrqHandler[cPcieErrorMerged](portId);
        }
    }

    for(PcieIntrId_t intrId = cPcieCiiIntMatch0; intrId <= cPcieCiiIntMatch7; intrId++)
    {
        if(interruptStatus.all & BIT(PCIE_CII_INT_MATCH_0_REG_OFFSET + (intrId - cPcieCiiIntMatch0)))
        {
            sPcieIrqHandler[intrId](intrId);
        }
    }

}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Config PERST# Interrupt

    @param[in]  intrId          Pcie PERST# interrupt id
    @param[in]  enable          enable or disable interrupt
                                True:Enable interrupt False:disable interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static Error_t configPciePerstInterrupt(uint32_t intrId, bool enable)
{
    Error_t result = cEcNoError;
    PciePerstInterrupt_t configPerstIntr;
    configPerstIntr.all = 0;

    switch(intrId)
    {
        case cPerst0LevelHigh:
            configPerstIntr.b.Perst0LevelHigh = 1;
            break;

        case cPerst0RisingEdge:
            configPerstIntr.b.Perst0RDetAon = 1;
#if (_SOC_REV_ < 0x00B0)  //SOC_REV_B0
            configPerstIntr.b.Perst0RDetPclk = 1;
#endif
            break;

        case cPerst0FallingEdge:
            configPerstIntr.b.Perst0FDetAon = 1;
#if (_SOC_REV_ < 0x00B0)  //SOC_REV_B0
            configPerstIntr.b.Perst0FDetPclk = 1;
#endif
            break;

        case cPerst1RisingEdge:
#if (_SOC_REV_ < 0x00B0)  //SOC_REV_B0
            configPerstIntr.b.Perst1RDetAon = 1;
#endif
            configPerstIntr.b.Perst1RDetPclk = 1;
            break;

        case cPerst1FallingEdge:
#if (_SOC_REV_ < 0x00B0)  //SOC_REV_B0
            configPerstIntr.b.Perst1RDetAon = 1;
#endif
            configPerstIntr.b.Perst1RDetPclk =1;
            break;

        case cClkReq0FallingEdge:
            configPerstIntr.b.ClkReq0FDetPclk = 1;
            break;

        case cClkReq1FallingEdge:
            configPerstIntr.b.ClkReq1FDetPclk = 1;
            break;

        default:
            result = cEcError;
            break;
    }

    if(result != cEcNoError)
    {
        return result;
    }

    HalPcie_IrqConfigPciePerstInterrupt(enable, configPerstIntr);

    return result;
}

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie Interrupt

    @param[in]  intrId          Pcie interrupt id
    @param[in]  enable          enable or disable interrupt
                                True:Enable interrupt False:disable interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
DTCM_CODE static Error_t configPcieInterrupt(uint32_t intrId, bool enable, PciePort_t portId)
{
    Error_t result = cEcNoError;
    PcieInterrupt_t configPcieIntr;
    uint64_t pfBitmap = 0;
    uint32_t socRevision = HalApb_GetRevision();
    PcieErrorStatusIntrEnable_t configPcieErrIntr;
    configPcieIntr.all = 0;
    configPcieErrIntr = (PcieErrorStatusIntrEnable_t)
    {
        .b =
        {
            .BAD_DLLP_EN         = 1,
            .BAD_TLP_EN          = 1,
            .RCV_ERR_EN          = 1,
            .REPLAY_TIMEOUT_EN   = 1,
            .REPLAY_ROLLOVER_EN  = 1,
            .FC_PROT_EN          = 1,
            .DLLP_PROT_EN        = 1,
            .CPL_TIMEOUT_EN      = 1,
            .QOVERFLOW_EN        = 1,
            .UNEXP_CPL_EN        = 1,
            .CPL_UR_EN           = 1,
            .CPL_CA_EN           = 1,
            .RCVD_REQ_CA_EN      = 1,
            //.RCVD_REQ_UR_EN      = 1,
            .ECRC_EN             = 1,
            .MALFORMED_TLP_EN    = 1,
            .CPL_POISONED_EN     = 1,
            .WREQ_POISONED_EN    = 1,
            .SLV_DP_ERR_EN       = 1,
            .MSTR_DP_ERR_EN      = 1,
            .APP_PARITY_ERR_EN   = 7
        }
    };

    switch(intrId)
    {
        case cFlrPf:
            configPcieIntr.b.FlrPf = 1;
            if(socRevision == SOC_REV_B0)
            {
                pfBitmap = U64_ALL_BIT_SET;
            }
            else
            {
                pfBitmap = U16_ALL_BIT_SET;
            }
            if(portId == cPciePort0)
            {
                HalPcie_IrqConfigFlrPfIntr(pfBitmap);
            }
            break;

        case cLinkReqRstNot:
            configPcieIntr.b.LinkReqRstNot = 1;
            break;

        case cHotResetOrLinkDisable:
            configPcieIntr.b.LtssmHrDbDet = 1;
            break;

        case cPmeTurnOffMessage:
            configPcieIntr.b.PmeTurnOffMessage = 1;
            break;

        case cVpd:
            configPcieIntr.b.Vpd = 1;
            if(socRevision == SOC_REV_B0)
            {
                pfBitmap = U64_ALL_BIT_SET;
            }
            else
            {
                pfBitmap = U16_ALL_BIT_SET;
            }
            if(portId == cPciePort0)
            {
                HalPcie_IrqConfigVpdPfIntr(pfBitmap);
            }
            break;

        case cFlrVf:
            configPcieIntr.b.FlrVf = 1;
            if(portId == cPciePort0)
            {
                HalPcie_IrqConfigFlrVfIntr(PCIE_VIRTUAL_FUNCTION_ID);
            }
            break;

        case cLtssmExitFromL1:
            configPcieIntr.b.LtssmExitFromL1 = 1;
            break;

        case cLtssmTransitionToL1:
            configPcieIntr.b.LtssmTransitionToL1 = 1;
            break;

        case cPcieErrorMerged:
            configPcieIntr.b.PcieErrorMerged = 1;
            if (SOC_REV_B0 == socRevision)
            {
                configPcieErrIntr.b.ADV_ERR_EN = 1;
            }
            HalPcie_IrqConfigPcieErrorInterrupt(enable, configPcieErrIntr, portId);
            break;

        case cPcieCiiIntMatch0:
        case cPcieCiiIntMatch1:
        case cPcieCiiIntMatch2:
        case cPcieCiiIntMatch3:
        case cPcieCiiIntMatch4:
        case cPcieCiiIntMatch5:
        case cPcieCiiIntMatch6:
        case cPcieCiiIntMatch7:
            configPcieIntr.all |= BIT(PCIE_CII_INT_MATCH_0_REG_OFFSET + (intrId - cPcieCiiIntMatch0));    //CII Int match 0 enable bit is bit 16
            break;

        default:
            result = cEcError;
            break;

    }

    if(result != cEcNoError)
    {
        return result;
    }

    HalPcie_IrqConfigPcieInterrupt(enable, configPcieIntr, portId);

    return result;
}
