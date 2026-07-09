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
* @file HalPcieIrq.c
*
* The Pcie interrupt module APIs source file.
*
***********************************************************************************/

/***********************************************************************************
*                                                                                  *
* Dependencies                                                                     *
*                                                                                  *
***********************************************************************************/
#include "RegPcie.h"
#include "RegPciePfX2.h"
#include "RegPcieX4Assist.h"
#include "RegPcieX2Assist.h"
#include "RegPmu.h"
#include "RegClockPll.h"
#include "HalPcieIrq.h"
#include "HalClock.h"
#include "NvmeSramData.h"
#include "MrvlGen.h"
#include "Debug.h"
#include <string.h>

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
#define PCIE_FLR_TIME_OUT_US (500 * 1000)   ///< FLR Time out

/// @brief Check whether the specified PF Number for PF is valid.
#define CHECK_PCIE_PF_RANGE(portId, pfNum, error)    \
if (portId == cPciePort0)                            \
{                                                    \
    CHECK_PCIE_PORT0_PF_RANGE(pfNum, error);         \
}                                                    \
else                                                 \
{                                                    \
    CHECK_PCIE_PORT1_PF_RANGE(pfNum, error);         \
}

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

/***********************************************************************************
*                                                                                  *
* Private Variable Definitions                                                     *
*                                                                                  *
***********************************************************************************/
DRAM_DATA uint8_t pcieVpdData[256] = {0};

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
DRAM_CODE void HalPcie_InitVpdData(void)
{
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t chksum = 0;

    if (pcieVpdData[i])
        return;

    // Large Resource Type ID String Tag (02h) 82h “Product Name”
    pcieVpdData[i++] = 0x82;
    // Length 0003h
    pcieVpdData[i++] = 0x03;
    pcieVpdData[i++] = 0x00;
    // Data “EJ5”
    strcpy((char*)&pcieVpdData[i], "EJ5");
    i += strlen("EJ5");
    Debug_Log(cLogHost, cLogInfo, ("[Product Name] i=%d\n", i));

    // Large Resource Type VPD-R Tag (10h) 90h
    pcieVpdData[i++] = 0x90;
    // Length 0077h
    pcieVpdData[i++] = 0x77;
    pcieVpdData[i++] = 0x00;

    // VPD Keyword “SN”
    strcpy((char*)&pcieVpdData[i], "SN");
    i += strlen("SN");
    // Length 11h
    pcieVpdData[i++] = 0x11;
    // Data “Evaluation Sample”
    strcpy((char*)&pcieVpdData[i], "Evaluation Sample");
    i += strlen("Evaluation Sample");
    Debug_Log(cLogHost, cLogInfo, ("[SN] i=%d\n", i));

    // VPD Keyword “PN”
    strcpy((char*)&pcieVpdData[i], "PN");
    i += strlen("PN");
    // Length 25h
    pcieVpdData[i++] = 0x24;
    // Data “SSSTC CONTROLLER MODEL NUMBER SAMPLE”
    strcpy((char*)&pcieVpdData[i], "SSSTC CONTROLLER MODEL NUMBER SAMPLE");
    i += strlen("SSSTC CONTROLLER MODEL NUMBER SAMPLE");
    Debug_Log(cLogHost, cLogInfo, ("[PN] i=%d\n", i));

    // VPD Keyword “MN”
    strcpy((char*)&pcieVpdData[i], "MN");
    i += strlen("MN");
    // Length 06h
    pcieVpdData[i++] = 0x05;
    // Data “SSSTC”
    strcpy((char*)&pcieVpdData[i], "SSSTC");
    i += strlen("SSSTC");
    Debug_Log(cLogHost, cLogInfo, ("[MN] i=%d\n", i));

    // VPD Keyword “RV”
    strcpy((char*)&pcieVpdData[i], "RV");
    i += strlen("RV");
    // Length 2fh
    pcieVpdData[i++] = 0x2f;
    // Data Checksum
    for (j = 0; j < i; j++)
    {
        chksum += pcieVpdData[j];
    }
    pcieVpdData[i++] = (~chksum + 1);
    // Data Reserved (00h)
    memset(&pcieVpdData[i], 0, 0x2e);
    i += 0x2e;
    Debug_Log(cLogHost, cLogInfo, ("[RV] i=%d\n", i));

    // Large Resource Type VPD-W Tag (11h) 91h
    pcieVpdData[i++] = 0x91;

    #if 1
    // Length 0000h
    pcieVpdData[i++] = 0x00;
    pcieVpdData[i++] = 0x00;
    #else
    // Length 007Ch
    pcieVpdData[i++] = 0x7c;
    pcieVpdData[i++] = 0x00;

    // VPD Keyword “RW”
    strcpy((char*)&pcieVpdData[i], "RW");
    i += strlen("RW");
    // Length 79h
    pcieVpdData[i++] = 0x79;
    // Data Reserved (00h)
    memset(&pcieVpdData[i], 0, 0x79);
    i += 0x79;
    #endif

    // Small Resource Type End Tag (0Fh) 78h
    pcieVpdData[i] = 0x78;
}

/***********************************************************************************
*                                                                                  *
* Public Function Definitions                                                      *
*                                                                                  *
***********************************************************************************/
//-----------------------------------------------------------------------------
/**
    @brief Config Pcie PERST# rising edge and falling edge interrput
           When device power up, this function must be called to initialize
           the PERST# interrupt setting to help device detect PERST# rising edge interrupt

    @param[in]  enable          true: enable interrupt false:disable interrupt
    @param[in]  pciePerstIntr   PERST# interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigPciePerstInterrupt(bool enable, PciePerstInterrupt_t pciePerstIntr)
{
    if(enable)
    {
        rPmu.pcieClkreqAndSmbusIntrEnable.all |= pciePerstIntr.all;
    }
    else
    {
        rPmu.pcieClkreqAndSmbusIntrEnable.all &= ~pciePerstIntr.all;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Config Pcie interrupt
           After init Pcie PERST# interrupt, this function should be called to init Pcie interrupt

    @param[in]  enable            true: enable interrupt false:disable interrupt

    @param[in]  pcieIntr          Pcie interrupt referred to PcieInterrupt_t

    @param[in]  portId            Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigPcieInterrupt(bool enable, PcieInterrupt_t pcieIntr, PciePort_t portId)
{
//    if(!HalPcie_PhyIsPclkEnabled(portId))
//    {
//        return;
//    }

    if(portId == cPciePort0)
    {
        if(enable)
        {
            rPcieAssistX4.pcieX4AssistPcieCoreIntrEnable.all |= pcieIntr.all;
        }
        else
        {
            rPcieAssistX4.pcieX4AssistPcieCoreIntrEnable.all &= ~pcieIntr.all;
        }
    }
    else
    {
        if(enable)
        {
            rPcieAssistX2.pcieX2AssistPcieCoreIntrEnable.all |= pcieIntr.all;
        }
        else
        {
            rPcieAssistX2.pcieX2AssistPcieCoreIntrEnable.all &= ~ pcieIntr.all;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Config PCIe error interrupt status

    @param[in]  enable            true: enable interrupt false:disable interrupt

    @param[in]  pcieIntr          PCIe Error interrupt status

    @param[in]  portId            Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigPcieErrorInterrupt(bool enable, PcieErrorStatusIntrEnable_t pcieIntr, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        if(enable)
        {
            rPcieAssistX4.pcieX4AssistErrorStatusIntrEnable.all |= pcieIntr.all;
        }
        else
        {
            rPcieAssistX4.pcieX4AssistErrorStatusIntrEnable.all &= ~pcieIntr.all;
        }
    }
    else
    {
        if(enable)
        {
            rPcieAssistX2.pcieX2AssistErrorStatusIntrEnable.all |= pcieIntr.all;
        }
        else
        {
            rPcieAssistX2.pcieX2AssistErrorStatusIntrEnable.all &= ~pcieIntr.all;
        }
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Get PCIe error interrupt status

    @param[in]  portId            Pcie port index

    @return     PCIe Error interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPcieErrorInterrupt(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        return rPcieAssistX4.pcieX4AssistErrorStatus.all;
    }
    else
    {
        return rPcieAssistX2.pcieX2AssistErrorStatus.all;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Clear Pcie error interrupt status

    @param[in]  pcieIntr  PCIe Error interrupt status
    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPcieErrorInterrupt(uint32_t errorIntr, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistErrorStatus.all = errorIntr;
    }
    else
    {
        rPcieAssistX2.pcieX2AssistErrorStatus.all = errorIntr;
    }
}
//-----------------------------------------------------------------------------
/**
    @brief Get PERST# interrupt status
    This function is called when enter interrupt handler to help check which
    interrupt triggered

    @param[in]  none

    @return     PERST# interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPciePerstIntrStatus(void)
{
    return rPmu.pcieSmbusPowerControlStatus.all;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Pcie interrupt status
    This function is called when enter interrupt handler to help check which
    interrupt triggered

    @param[in]  portId    Pcie port index

    @return     Pcie interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetPcieIntrStatus(PciePort_t portId)
{
    uint32_t pcieIntrStatus = 0;

    if(portId == cPciePort0)
    {
        pcieIntrStatus = rPcieAssistX4.pcieX4AssistPcieCoreIntrStatus.all;
    }
    else
    {
        pcieIntrStatus = rPcieAssistX2.pcieX2AssistPcieCoreIntrStatus.all;
    }

    return pcieIntrStatus;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear PERST# interrupt status

    @param[in]  pciePerstIntr  PERST# interrupt

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPciePerstIntrStatus(PciePerstInterrupt_t pciePerstIntr)
{
    rPmu.pcieSmbusPowerControlStatus.all = pciePerstIntr.all; //W1C
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Pcie interrupt status

    @param[in]  pcieIntr  Pcie interrupt
    @param[in]  portId    Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrPcieIntrStatus(PcieInterrupt_t pcieIntr, PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreIntrStatus.all = pcieIntr.all; //w1c
    }
    else
    {
        rPcieAssistX2.pcieX2AssistPcieCoreIntrStatus.all = pcieIntr.all; //w1c
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Config function level(FLR) physical function(PF) interrupt to
           enable/disable corresponding FLR PF interrupt
           This function is called when firmware want to enable or disable physical function
           flr interrupt

    @param[in]  pfBitmap    FLR PF interrupt config bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigFlrPfIntr(uint64_t pfBitmap)
{
    rPcieAssistX4.flrPfActiveIntrEnableForPf031FlrPfActiveIntEnPf031 = GET_B31_00(pfBitmap);
    rPcieAssistX4.flrPfActiveIntrEnableForPf3263FlrPfActiveIntEnPf3263 = GET_B63_32(pfBitmap);
}

//-----------------------------------------------------------------------------
/**
    @brief Config function level(FLR) virtual function(VF) interrupt to
           enable/disable corresponding FLR VF interrupt
           This function is called when firmware want to enable or disable virtual function
           flr interrupt

    @param[in]  vfBitmap    FLR VF interrupt config bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqConfigFlrVfIntr(uint32_t vfBitmap)
{
    rPcieAssistX4.flrVfActiveStatusIntrEnable310 = vfBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief Config Vital Product Data(VPD)  physical function(PF) interrupt to
           enable/disable corresponding VPD PF interrupt
           This function is called when firmware want to enable or disable physical function
           VPD interrupt

    @param[in]  pfBitmap    VPD PF interrupt config bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalPcie_IrqConfigVpdPfIntr(uint64_t pfBitmap)
{
    rPcieAssistX4.vpdIntrEnableForPf031CfgVpdIntEnPf031 = GET_B31_00(pfBitmap);
    rPcieAssistX4.vpdIntrEnableForPf3263CfgVpdIntEnPf3263 = GET_B63_32(pfBitmap);
}

//-----------------------------------------------------------------------------
/**
    @brief Get function level reset(FLR) physical function interruot status
           This function is called when function level reset physical function interrupt
           triggered to help to check which index of PF FLR is triggered

    @param[in]  None

    @return     flr physical function interrupt status
**/
//-----------------------------------------------------------------------------
uint64_t HalPcie_IrqGetFlrPfIntrStatus(void)
{
    return MAKE_U64(rPcieAssistX4.flrPfActiveIntrStatusForPf3263FlrPfActiveIntStatusPf3263, rPcieAssistX4.flrPfActiveIntrStatusForPf031FlrPfActiveIntStatusPf031);
}

//-----------------------------------------------------------------------------
/**
    @brief Get function level reset(FLR) virutal function interruot status
           This function is called when function level reset virtual function interrupt
           triggered to help to check which index of VF FLR is triggered

    @param[in]  None

    @return     flr virtual function interrupt status
**/
//-----------------------------------------------------------------------------
uint32_t HalPcie_IrqGetFlrVfIntrStatus(void)
{
    return rPcieAssistX4.flrVfIntr310;
}

//-----------------------------------------------------------------------------
/**
    @brief Get Vital Product Data(VPD) physical function interruot status
           This function is called when function level reset physical function interrupt
           triggered to help to check which index of PF VPD is triggered

    @param[in]  None

    @return     VPD physical function interrupt status
**/
//-----------------------------------------------------------------------------
DRAM_CODE uint64_t HalPcie_IrqGetVpdPfIntrStatus(void)
{
    return MAKE_U64(rPcieAssistX4.vpdIntrStatusForPf3263CfgVpdIntStatusPf3263, rPcieAssistX4.vpdIntrStatusForPf031CfgVpdIntStatusPf031);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear function level(FLR) physical function(PF) interrupt status
           This function is called after handle a PF interrupt

    @param[in]  pfBitmap  FLR PF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrFlrPfIntrStatus(uint64_t pfBitmap)
{
    rPcieAssistX4.flrPfActiveIntrStatusForPf031FlrPfActiveIntStatusPf031 = GET_B31_00(pfBitmap);
    rPcieAssistX4.flrPfActiveIntrStatusForPf3263FlrPfActiveIntStatusPf3263 = GET_B63_32(pfBitmap);
}

//-----------------------------------------------------------------------------
/**
    @brief Clear function level(FLR) virtual function(VF) interrupt status
           This function is called after handle a VF interrupt

    @param[in]  vfBitmap  FLR VF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqClrFlrVfIntrStatus(uint32_t vfBitmap)
{
    rPcieAssistX4.flrVfIntr310 = vfBitmap;
}

//-----------------------------------------------------------------------------
/**
    @brief Clear Vital Product Data(VPD) physical function(PF) interrupt status
           This function is called after handle a PF interrupt

    @param[in]  pfBitmap  VPD PF interrupt clear bitmap

    @return     none
**/
//-----------------------------------------------------------------------------
DRAM_CODE void HalPcie_IrqClrVpdPfIntrStatus(uint64_t pfBitmap)
{
    rPcieAssistX4.vpdIntrStatusForPf031CfgVpdIntStatusPf031 = GET_B31_00(pfBitmap);
    rPcieAssistX4.vpdIntrStatusForPf3263CfgVpdIntStatusPf3263 = GET_B63_32(pfBitmap);
}

//-----------------------------------------------------------------------------
/**
    @brief Enable/Disable function level(FLR) virtual function(VF) interrupt

    @param[in]  enable  true:enable, false:disable
    @param[in]  funId   function ID

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqEnFlrVfIntr(bool enable, uint32_t funId)
{
    if (!enable)
    {
        rPcieAssistX4.flrVfActiveStatusIntrEnable310 &= ~BIT(funId);
    }
    else
    {
        rPcieAssistX4.flrVfActiveStatusIntrEnable310 |= BIT(funId);
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Set PERST# debouce Time threshold, only available for 1333 B0

    @param[in]  portId                      Pcie port index
    @param[in]  perstLowDbThrInNs           PERST# low debouncing threshold in nanosecond
    @param[in]  perstHighDbThrInNs          PERST# high debouncing threshold in nanosecond

    @return     Error_t                     cEcNoError: PERST# Debounce Threshold time set success
                                            cEcError: OSC frequency is Zero or more than 1 GHZ
                                            cEcOutOfRange: perstLowDbThrInNs or perstHighDbThrInNs value is
                                            more than more than ((1<<20)-1) * OSCTickToNanoSecond)
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_IrqSetPerstDebounceThreshold(PciePort_t portId, uint32_t perstLowDbThrInNs, uint32_t perstHighDbThrInNs)
{
    uint32_t oscFreqMhz = HalClock_GetOscClock();
    if(oscFreqMhz == 0)
    {
        return cEcError;
    }

    uint32_t timePerThresholdInNs = (1000000000) / (oscFreqMhz * MHZ);
    if(timePerThresholdInNs == 0)
    {
        return cEcError;
    }

    uint32_t maxThresholdValue= ((1 << 20) - 1);
    uint32_t perstLowDebounceThreshold = perstLowDbThrInNs / timePerThresholdInNs;
    uint32_t perstHighDebounceThreshold = perstHighDbThrInNs / timePerThresholdInNs;

    if ((perstLowDebounceThreshold > maxThresholdValue) || (perstHighDebounceThreshold > maxThresholdValue))
    {
        return cEcOutOfRange;
    }

    if(portId == cPciePort0)
    {
        rPmu.perstDebouncingControlRegister.b.PERST0_DB_IN_BLK = 1;
        rPmu.perst0DebouncingLowThr.b.PERST0_DB_L_TRHD = perstLowDebounceThreshold & 0xfffff;
        rPmu.perst0DebouncingHighThr.b.PERST0_DB_H_TRHD = perstHighDebounceThreshold & 0xfffff;
        rPmu.perstDebouncingControlRegister.b.PERST0_DB_RST = 1;
        rPmu.perstDebouncingControlRegister.b.PERST0_DB_RST = 0;
        rPmu.perstDebouncingControlRegister.b.PERST0_DB_IN_BLK = 0;
    }
    else    // (portId == cPciePort1)
    {
        rPmu.perstDebouncingControlRegister.b.PERST1_DB_IN_BLK = 1;
        rPmu.perst1DebouncingLowThr.b.PERST0_DB_L_TRHD = perstLowDebounceThreshold & 0xfffff;
        rPmu.perst1DebouncingHighThr.b.PERST0_DB_H_TRHD = perstHighDebounceThreshold & 0xfffff;
        rPmu.perstDebouncingControlRegister.b.PERST1_DB_RST = 1;
        rPmu.perstDebouncingControlRegister.b.PERST1_DB_RST = 0;
        rPmu.perstDebouncingControlRegister.b.PERST1_DB_IN_BLK = 0;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Control Np bridge
           This function should called first when a falling edge PERST# interrupt is
           triggered to reset Np bridge

    @param[in]  ctrl        Npbridge control
                            true；Reset Np bridge
                            false: release reset Np bridge

    @param[in]  portId      Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqCtrlNpBridge(bool ctrl, PciePort_t portId)
{
    volatile uint32_t* pNpBridge;
    pNpBridge = (volatile uint32_t*)0x101152E0;

    if(ctrl)
    {
        *pNpBridge = *pNpBridge & (~BIT((uint32_t)portId));
        *pNpBridge = *pNpBridge | BIT((uint32_t)portId);
    }
    else
    {
        *pNpBridge = *pNpBridge & (~BIT((uint32_t)portId));
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Handle Ltssm Exit From L1 or Ltssm enter L1 interrupt request
           When Ltssm Exit From L1 or Ltssm enter L1 interrupt generated, firmware should
           call this function to handle the two interrupt.This function is only valid when
           Pcie REFCLK auto detection mode is enabled

    @param[in]  portId              Pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqHandleLtssmL1EnterAndExitIrq(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        rPcieAssistX4.pcieX4AssistPcieCoreReferenceClockRx.b.REFCLK_RX_OFFSET_EN = (rPcieAssistX4.pcieX4AssistPcieCoreGlobal0.b.SMLH_LTSSM_STATE == 0x14) ? 1 : 0;
    }
    else //(portId == cPciePort1)
    {
        rPcieAssistX2.pcieX2AssistPcieCoreReferenceClockRx.b.REFCLK_RX_OFFSET_EN = (rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.SMLH_LTSSM_STATE == 0x14) ? 1 : 0;
    }
}

//-----------------------------------------------------------------------------
/**
    @brief Do function level reset physical function
           This function used to set physical function functional level reset complete.

    @param[in]  funId         Physical function index
    @param[in]  portId        pcie port index

    @return     Error_t       cEcOutOfRange     Physical function index is invalid
                              cEcTimeOut        Wait Physical function active status reset done time out
                              cEcNoError        Function level reset Physical function success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_SetPfFlrDone(uint32_t funId, PciePort_t portId)
{
    CHECK_PCIE_PF_RANGE(portId, funId, cEcOutOfRange);

    if (portId == cPciePort0)
    {
        volatile uint32_t* pFlrPfDone = NULL;
        volatile uint32_t* pFlrPfActiveStatus = NULL;
        if(funId <= 31)
        {
            pFlrPfDone = &rPcieAssistX4.flrPfDoneForPf031FlrPfDonePf031;
            pFlrPfActiveStatus = &rPcieAssistX4.flrPfActiveStatusForPf031FlrPfActivePf031;
        }
        else
        {
            pFlrPfDone = &rPcieAssistX4.flrPfDoneForPf3263FlrPfDonePf3263;
            pFlrPfActiveStatus = &rPcieAssistX4.flrPfActiveStatusForPf3263FlrPfActivePf3263;
        }

        *pFlrPfDone |= BIT(funId);
        // wait until PF active status reflects reset done
        if (Mrvl_WaitValueU32((uint32_t)pFlrPfActiveStatus, 0, BIT(funId), PCIE_FLR_TIME_OUT_US) != cEcNoError)
        {
            return cEcTimeOut;
        }

        //De-assert FLR done
        *pFlrPfDone &= ~ BIT(funId);
    }
    else //(portId == cPciePort1)
    {
        // Assert PF FLR done
         rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_FLR_PF_DONE = 1;

        // wait until PF active status reflects reset done
        if (Mrvl_WaitValueU32((uint32_t)&rPcieAssistX2.pcieX2AssistPcieCoreCfg, 0, BIT(30), PCIE_FLR_TIME_OUT_US) != cEcNoError)
        {
            return cEcTimeOut;
        }
        // clear FLR done
        rPcieAssistX2.pcieX2AssistPcieCoreGlobal0.b.APP_FLR_PF_DONE = 0;
    }

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Do function level reset virtual physical
           This function is used to set virtual function functional level reset complete.

    @param[in]  funId    virtual function index

    @return     Error_t  cEcOutOfRange    virtual function index is invalid
                         cEcTimeOut       wait VF active status reset done time out
                         cEcNoError       function level reset virtual function success
**/
//-----------------------------------------------------------------------------
Error_t HalPcie_SetVfFlrDone(uint32_t funId)
{
    CHECK_PCIE_VF_RANGE(funId, cEcOutOfRange);

    rPcieAssistX4.flrVfDoneFromPcieCore |= BIT(funId - 1);

    // wait until VF active status reflects reset done
    if (Mrvl_WaitValueU32((uint32_t)&rPcieAssistX4.flrVfActiveStatusFromPcieCore310, 0, BIT(funId - 1), PCIE_FLR_TIME_OUT_US) != cEcNoError)
    {
        return cEcTimeOut;
    }

    rPcieAssistX4.flrVfDoneFromPcieCore &= ~BIT(funId - 1);

    return cEcNoError;
}

//-----------------------------------------------------------------------------
/**
    @brief Set VPD flag
           This function is called when handle VPD interrupt

    @param[in]  portId    pcie port index

    @return     none
**/
//-----------------------------------------------------------------------------
void HalPcie_IrqSetVpdFlag(PciePort_t portId)
{
    if(portId == cPciePort0)
    {
        /* Return data: needs firmware to prepare data structure*/
        /* host will set address and firmware needs to return data to*/
        /* R100000D4 and set VPD_FLAG_P0 to "1"*/
        Debug_Log(cLogHost, cLogInfo, ("[VPD] ADDRESS=%d Size=%d\n", rPciePfX4.pciePfX4VpdBase.b.VPD_ADDRESS, sizeof(pcieVpdData)));

        uint32_t i = rPciePfX4.pciePfX4VpdBase.b.VPD_ADDRESS;
        if (i < sizeof(pcieVpdData))
        {
            i = (i/4) * 4;
            rPciePfX4.pciePfX4DataVpdData = (pcieVpdData[i+3] << 24) | (pcieVpdData[i+2] << 16) | (pcieVpdData[i+1] << 8) | (pcieVpdData[i]);
        }
        rPciePfX4.pciePfX4VpdBase.b.VPD_FLAG = 1;
    }
    else //(portId == cPciePort1)
    {
        /* Return data: needs firmware to prepare data structure*/
        /* host will set address and firmware needs to return data to*/
        /* R100000D4 and set VPD_FLAG_P0 to "1"*/
        Debug_Log(cLogHost, cLogInfo, ("[VPD] ADDRESS=%d Size=%d\n", rPciePfX2.pciePfX2VpdBase.b.VPD_ADDRESS, sizeof(pcieVpdData)));

        uint32_t i = rPciePfX2.pciePfX2VpdBase.b.VPD_ADDRESS;
        if (i < sizeof(pcieVpdData))
        {
            i = (i/4) * 4;
            rPciePfX2.pciePfX2DataVpdData = (pcieVpdData[i+3] << 24) | (pcieVpdData[i+2] << 16) | (pcieVpdData[i+1] << 8) | (pcieVpdData[i]);
        }
        rPciePfX2.pciePfX2VpdBase.b.VPD_FLAG = 1;
    }
}

/***********************************************************************************
*                                                                                  *
* Private Function Definitions                                                     *
*                                                                                  *
***********************************************************************************/
